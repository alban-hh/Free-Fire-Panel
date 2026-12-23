#include "vm_memory.h"

#include <Windows.h>
#include <MinHook.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <cstdio>

namespace {

using PgmPhysRead = int(__cdecl*)(void*, std::uintptr_t, void*, std::size_t);
using PgmTranslate = int(__cdecl*)(void*, std::uintptr_t, std::uintptr_t*);
using VmmGetCpuById = void*(__cdecl*)(void*, std::uint32_t);

PgmPhysRead g_read = nullptr;
PgmPhysRead g_originalRead = nullptr;
PgmTranslate g_translate = nullptr;
VmmGetCpuById g_getCpu = nullptr;
std::atomic<void*> g_capturedVm{};
std::mutex g_translationMutex;
std::unordered_map<std::uint64_t, std::uint64_t> g_pageCache;

int __cdecl HookedRead(void* vm, std::uintptr_t physical, void* buffer, std::size_t size) {
    void* expected = nullptr;
    g_capturedVm.compare_exchange_strong(expected, vm, std::memory_order_release);
    return g_originalRead ? g_originalRead(vm, physical, buffer, size) : -1;
}

} // namespace

VmMemory::~VmMemory() { Shutdown(); }

bool VmMemory::Ready() const { return vm_ && g_read && g_translate && !cpus_.empty(); }

void VmMemory::ClearCache() {
    std::lock_guard lock(g_translationMutex);
    g_pageCache.clear();
}

bool VmMemory::BindToModule(std::uint32_t moduleBase, std::string& error) {
    if (!Ready()) { error = "VM reader is not ready"; return false; }
    for (int attempt = 0; attempt < 200; ++attempt) {
        char detail[256]{};
        std::snprintf(detail, sizeof(detail), "base=0x%08llX CPUs=%zu attempt=%d; ",
            static_cast<unsigned long long>(moduleBase), cpus_.size(), attempt + 1);
        error = detail;
        for (std::size_t index = 0; index < cpus_.size(); ++index) {
            void* cpu = cpus_[index];
            std::uintptr_t physical = 0;
            const int translateStatus = g_translate(cpu, moduleBase, &physical);
            std::snprintf(detail, sizeof(detail), "cpu%zu translate=%d phys=0x%llX; ", index,
                translateStatus, static_cast<unsigned long long>(physical));
            error += detail;
            if (translateStatus != 0 || !physical) continue;
            std::uint8_t elf[4]{};
            const int readStatus = g_read(vm_, physical, elf, sizeof(elf));
            std::snprintf(detail, sizeof(detail), "cpu%zu read=%d magic=%02X%02X%02X%02X; ", index,
                readStatus, elf[0], elf[1], elf[2], elf[3]);
            error += detail;
            if (readStatus == 0 && elf[0] == 0x7F && elf[1] == 'E' && elf[2] == 'L' && elf[3] == 'F') {
                cpu_ = cpu;
                ClearCache();
                return true;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    return false;
}

bool VmMemory::Initialize(std::string& error) {
    if (Ready()) return true;

    HMODULE vmm = GetModuleHandleW(L"BstkVMM.dll");
    if (!vmm) {
        error = "BstkVMM.dll is not loaded";
        return false;
    }

    g_read = reinterpret_cast<PgmPhysRead>(GetProcAddress(vmm, "PGMPhysRead"));
    g_translate = reinterpret_cast<PgmTranslate>(GetProcAddress(vmm, "PGMPhysGCPtr2GCPhys"));
    g_getCpu = reinterpret_cast<VmmGetCpuById>(GetProcAddress(vmm, "VMMGetCpuById"));
    if (!g_read || !g_translate || !g_getCpu) {
        error = "Required BstkVMM exports were not found";
        return false;
    }

    if (MH_Initialize() != MH_OK) {
        error = "MinHook initialization failed";
        return false;
    }
    if (MH_CreateHook(g_read, &HookedRead, reinterpret_cast<void**>(&g_originalRead)) != MH_OK ||
        MH_EnableHook(g_read) != MH_OK) {
        error = "Could not briefly hook PGMPhysRead";
        MH_Uninitialize();
        return false;
    }

    for (int i = 0; i < 60 && !g_capturedVm.load(std::memory_order_acquire); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    MH_DisableHook(g_read);
    std::this_thread::sleep_for(std::chrono::milliseconds(250));
    MH_RemoveHook(g_read);
    MH_Uninitialize();

    vm_ = g_capturedVm.load(std::memory_order_acquire);
    if (!vm_) {
        error = "Timed out waiting for the BlueStacks VM handle";
        return false;
    }

    for (std::uint32_t i = 0; i < 16; ++i) {
        if (void* cpu = g_getCpu(vm_, i)) cpus_.push_back(cpu);
    }
    if (cpus_.empty()) {
        error = "No virtual CPU was available";
        vm_ = nullptr;
        return false;
    }
    return true;
}

void VmMemory::Shutdown() {
    std::lock_guard lock(g_translationMutex);
    g_pageCache.clear();
    cpus_.clear();
    cpu_ = nullptr;
    vm_ = nullptr;
}

bool VmMemory::Translate(std::uint64_t guestAddress, std::uint64_t& physical) {
    const std::uint64_t page = guestAddress & ~0xFFFULL;
    {
        std::lock_guard lock(g_translationMutex);
        if (g_pageCache.size() > 65536) g_pageCache.clear();
        const auto it = g_pageCache.find(page);
        if (it != g_pageCache.end()) {
            physical = it->second | (guestAddress & 0xFFFULL);
            return true;
        }
    }

    if (!cpu_) return false;
    std::uintptr_t translated = 0;
    if (g_translate(cpu_, static_cast<std::uintptr_t>(guestAddress), &translated) == 0 && translated) {
        const std::uint64_t physicalPage = static_cast<std::uint64_t>(translated) & ~0xFFFULL;
        {
            std::lock_guard lock(g_translationMutex);
            g_pageCache[page] = physicalPage;
        }
        physical = translated;
        return true;
    }
    return false;
}

bool VmMemory::ReadBytes(std::uint64_t guestAddress, void* output, std::size_t size) {
    if (!Ready() || !cpu_ || !output || !size || guestAddress < 0x10000) return false;

    auto* bytes = static_cast<std::uint8_t*>(output);
    std::size_t copied = 0;
    while (copied < size) {
        const std::uint64_t current = guestAddress + copied;
        const std::size_t amount = (std::min)(size - copied,
            static_cast<std::size_t>(0x1000ULL - (current & 0xFFFULL)));
        std::uint64_t physical = 0;
        if (!Translate(current, physical)) return false;
        if (g_read(vm_, static_cast<std::uintptr_t>(physical), bytes + copied, amount) != 0) return false;
        copied += amount;
    }
    return true;
}
