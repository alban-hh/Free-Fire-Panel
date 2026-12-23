#include "vm_memory.h"

#include <Windows.h>
#include <MinHook.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <mutex>
#include <thread>
#include <unordered_map>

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

    for (void* cpu : cpus_) {
        std::uintptr_t translated = 0;
        if (g_translate(cpu, static_cast<std::uintptr_t>(guestAddress), &translated) == 0 && translated) {
            const std::uint64_t physicalPage = static_cast<std::uint64_t>(translated) & ~0xFFFULL;
            {
                std::lock_guard lock(g_translationMutex);
                g_pageCache[page] = physicalPage;
            }
            physical = translated;
            return true;
        }
    }
    return false;
}

bool VmMemory::ReadBytes(std::uint64_t guestAddress, void* output, std::size_t size) {
    if (!Ready() || !output || !size || guestAddress < 0x10000) return false;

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
