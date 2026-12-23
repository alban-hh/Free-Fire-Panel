#include "Memory.h"
#include "Log.h"

#include <atomic>
#include <cstring>
#include "MinHook.h"

namespace {

using PhysReadFn = int (__cdecl*)(void*, uint64_t, void*, size_t);

std::atomic<void*> g_capturedVm{nullptr};
PhysReadFn g_trampolineRead = nullptr;

int __cdecl DetourPgmPhysRead(void* pVM, uint64_t phys, void* buffer, size_t count) {
    void* expected = nullptr;
    g_capturedVm.compare_exchange_strong(expected, pVM, std::memory_order_release);
    return g_trampolineRead(pVM, phys, buffer, count);
}

bool IsUserPointer(uint32_t value) {
    return value >= 0x10000u && value < 0xFFFFF000u && (value & 3u) == 0;
}

}

namespace reader {

MemoryInitError GuestMemory::LoadExports() {
    vmm_ = GetModuleHandleW(L"BstkVMM.dll");
    if (!vmm_) return MemoryInitError::VmmModuleMissing;
    pgmRead_ = reinterpret_cast<PgmPhysReadFn>(GetProcAddress(vmm_, "PGMPhysRead"));
    pgmWrite_ = reinterpret_cast<PgmPhysWriteFn>(GetProcAddress(vmm_, "PGMPhysSimpleWriteGCPhys"));
    getCpuById_ = reinterpret_cast<VmmGetCpuByIdFn>(GetProcAddress(vmm_, "VMMGetCpuById"));
    getGuestCr3_ = reinterpret_cast<CpumGetGuestCr3Fn>(GetProcAddress(vmm_, "CPUMGetGuestCR3"));
    if (!pgmRead_ || !pgmWrite_ || !getCpuById_ || !getGuestCr3_)
        return MemoryInitError::ExportsMissing;
    return MemoryInitError::None;
}

MemoryInitError GuestMemory::CaptureVm() {
    g_capturedVm.store(nullptr, std::memory_order_release);
    g_trampolineRead = nullptr;
    if (MH_Initialize() != MH_OK) return MemoryInitError::HookFailed;

    const bool created = MH_CreateHook(reinterpret_cast<LPVOID>(pgmRead_),
                                       reinterpret_cast<LPVOID>(&DetourPgmPhysRead),
                                       reinterpret_cast<LPVOID*>(&g_trampolineRead)) == MH_OK;
    const bool enabled = created && MH_EnableHook(reinterpret_cast<LPVOID>(pgmRead_)) == MH_OK;
    if (enabled) {
        for (int i = 0; i < 3000 && !g_capturedVm.load(std::memory_order_acquire); ++i)
            Sleep(10);
    }

    if (enabled) MH_DisableHook(reinterpret_cast<LPVOID>(pgmRead_));
    if (created) MH_RemoveHook(reinterpret_cast<LPVOID>(pgmRead_));
    MH_Uninitialize();

    if (!enabled) return MemoryInitError::HookFailed;
    vm_ = g_capturedVm.load(std::memory_order_acquire);
    return vm_ ? MemoryInitError::None : MemoryInitError::VmTimeout;
}

bool GuestMemory::CollectCpus() {
    cpuCount_ = 0;
    for (int i = 0; i < 16; ++i) {
        void* cpu = getCpuById_(vm_, i);
        if (cpu) cpus_[cpuCount_++] = cpu;
    }
    Logf("CPU count=%d", cpuCount_);
    return cpuCount_ > 0;
}

bool GuestMemory::ReadPhysical(uint64_t address, void* buffer, size_t length) const {
    return vm_ && pgmRead_(vm_, address, buffer, length) == 0;
}

bool GuestMemory::ReadPhysical64(uint64_t address, uint64_t& value) const {
    return ReadPhysical(address, &value, sizeof(value));
}

bool GuestMemory::TranslatePage(uint64_t pageAddress, uint64_t& physicalPage) const {
    if (!guestCr3_) return false;
    uint64_t table = guestCr3_ & 0x000FFFFFFFFFF000ULL;
    const int shifts[4] = {39, 30, 21, 12};
    for (int level = 0; level < 4; ++level) {
        const uint64_t index = (pageAddress >> shifts[level]) & 0x1FFULL;
        uint64_t entry = 0;
        if (!ReadPhysical64(table + index * 8, entry) || !(entry & 1ULL))
            return false;
        if (level == 1 && (entry & 0x80ULL)) {
            physicalPage = (entry & 0x000FFFFFC0000000ULL) | (pageAddress & 0x3FFFFFFFULL);
            return true;
        }
        if (level == 2 && (entry & 0x80ULL)) {
            physicalPage = (entry & 0x000FFFFFFFE00000ULL) | (pageAddress & 0x1FFFFFULL);
            return true;
        }
        if (level == 3) {
            physicalPage = (entry & 0x000FFFFFFFFFF000ULL) | (pageAddress & 0xFFFULL);
            return true;
        }
        table = entry & 0x000FFFFFFFFFF000ULL;
    }
    return false;
}

size_t GuestMemory::PageCacheSlot(uint64_t pageAddress) const {
    return static_cast<size_t>(((pageAddress >> 12) * 0x9E3779B97F4A7C15ULL) >> 51);
}

bool GuestMemory::Read(uint64_t address, void* buffer, size_t length) {
    if (!vm_ || !guestCr3_ || length == 0) return false;
    auto* output = static_cast<uint8_t*>(buffer);
    while (length > 0) {
        const uint64_t virtualPage = address & ~0xFFFULL;
        const uint32_t inPage = static_cast<uint32_t>(address) & 0xFFFu;
        const size_t pageLeft = 0x1000u - inPage;
        const size_t chunk = length < pageLeft ? length : pageLeft;
        PageCacheEntry& cached = pageCache_[PageCacheSlot(virtualPage)];
        if (cached.virtualPage != virtualPage || cached.physicalPage == 0) {
            uint64_t physicalPage = 0;
            if (!TranslatePage(virtualPage, physicalPage)) return false;
            cached = {virtualPage, physicalPage};
        }
        if (!ReadPhysical(cached.physicalPage + inPage, output, chunk)) {
            cached = {};
            return false;
        }
        address += chunk;
        output += chunk;
        length -= chunk;
    }
    return true;
}

bool GuestMemory::WriteU32(uint64_t address, uint32_t value) {
    if (!vm_ || !pgmWrite_ || !guestCr3_) return false;
    uint64_t physicalPage = 0;
    if (!TranslatePage(address & ~0xFFFULL, physicalPage)) return false;
    return pgmWrite_(vm_, physicalPage + (address & 0xFFFULL), &value, sizeof(value)) == 0;
}

bool GuestMemory::ReadU32(uint64_t address, uint32_t& value) {
    return Read(address, &value, sizeof(value));
}

bool GuestMemory::ReadI32(uint64_t address, int32_t& value) {
    return Read(address, &value, sizeof(value));
}

bool GuestMemory::ReadPointer(uint64_t address, uint32_t& value) {
    return ReadU32(address, value) && IsUserPointer(value);
}

void GuestMemory::SetCr3(uint64_t cr3) {
    guestCr3_ = cr3 & 0x000FFFFFFFFFF000ULL;
    ClearPageCache();
}

void GuestMemory::ClearPageCache() {
    std::memset(pageCache_, 0, sizeof(pageCache_));
}

uint64_t GuestMemory::Cr3ForCpu(int cpu) const {
    if (!getGuestCr3_ || cpu < 0 || cpu >= cpuCount_) return 0;
    return getGuestCr3_(cpus_[cpu]) & 0x000FFFFFFFFFF000ULL;
}

}
