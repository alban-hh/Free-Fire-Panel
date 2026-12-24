#include "Memory.h"
#include "Log.h"

#include <atomic>
#include <cstring>
#include "MinHook.h"

namespace {

using PhysReadFn = int (__cdecl*)(void*, uint64_t, void*, size_t);

std::atomic<void*> g_capturedVm{nullptr};
std::atomic<HANDLE> g_captureEvent{nullptr};
PhysReadFn g_trampolineRead = nullptr;

int __cdecl DetourPgmPhysRead(void* pVM, uint64_t phys, void* buffer, size_t count) {
    void* expected = nullptr;
    if (g_capturedVm.compare_exchange_strong(expected, pVM, std::memory_order_release)) {
        HANDLE event = g_captureEvent.load(std::memory_order_acquire);
        if (event) SetEvent(event);
    }
    return g_trampolineRead(pVM, phys, buffer, count);
}

bool IsUserPointer(uint32_t value) {
    return value >= 0x10000u && value < 0xFFFFF000u && (value & 3u) == 0;
}

bool SafePhysRead(reader::GuestMemory::PgmPhysReadFn fn, void* vm, uint64_t address, void* buffer, size_t length) {
    __try {
        return fn(vm, address, buffer, length) == 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool SafePhysWrite(reader::GuestMemory::PgmPhysWriteFn fn, void* vm, uint64_t address, const void* buffer, size_t length) {
    __try {
        return fn(vm, address, const_cast<void*>(buffer), length) == 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

void* SafeGetCpu(reader::GuestMemory::VmmGetCpuByIdFn fn, void* vm, int index) {
    __try {
        return fn(vm, index);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

uint64_t SafeGetCr3(reader::GuestMemory::CpumGetGuestCr3Fn fn, void* cpu) {
    __try {
        return fn(cpu);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}

bool SafeVmRunning(reader::GuestMemory::VmGetStateFn getState, reader::GuestMemory::VmGetStateNameFn getStateName, void* vm) {
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(vm, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT ||
        (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0)
        return false;
    __try {
        const int state = getState(vm);
        if (state < 0 || state > 31) return false;
        if (!getStateName) return state == 3;
        const char* name = getStateName(state);
        if (!name) return false;
        const char target[] = "Running";
        for (int i = 0; i <= 7; ++i)
            if (name[i] != target[i]) return false;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

}

namespace reader {

MemoryInitError GuestMemory::LoadExports() {
    vmm_ = GetModuleHandleW(L"BstkVMM.dll");
    if (!vmm_) return MemoryInitError::VmmModuleMissing;
    pgmRead_ = reinterpret_cast<PgmPhysReadFn>(GetProcAddress(vmm_, "PGMPhysRead"));
    pgmWrite_ = reinterpret_cast<PgmPhysWriteFn>(GetProcAddress(vmm_, "PGMPhysSimpleWriteGCPhys"));
    pgmReadExt_ = reinterpret_cast<PgmPhysReadFn>(GetProcAddress(vmm_, "PGMR3PhysReadExternal"));
    pgmWriteExt_ = reinterpret_cast<PgmPhysWriteFn>(GetProcAddress(vmm_, "PGMR3PhysWriteExternal"));
    getCpuById_ = reinterpret_cast<VmmGetCpuByIdFn>(GetProcAddress(vmm_, "VMMGetCpuById"));
    getGuestCr3_ = reinterpret_cast<CpumGetGuestCr3Fn>(GetProcAddress(vmm_, "CPUMGetGuestCR3"));
    vmGetState_ = reinterpret_cast<VmGetStateFn>(GetProcAddress(vmm_, "VMR3GetState"));
    vmGetStateName_ = reinterpret_cast<VmGetStateNameFn>(GetProcAddress(vmm_, "VMR3GetStateName"));
    if (!pgmRead_ || !pgmWrite_ || !getCpuById_ || !getGuestCr3_)
        return MemoryInitError::ExportsMissing;
    return MemoryInitError::None;
}

MemoryInitError GuestMemory::CaptureVm() {
    g_capturedVm.store(nullptr, std::memory_order_release);
    g_trampolineRead = nullptr;
    HANDLE event = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_captureEvent.store(event, std::memory_order_release);

    if (MH_Initialize() != MH_OK) {
        g_captureEvent.store(nullptr, std::memory_order_release);
        if (event) CloseHandle(event);
        return MemoryInitError::HookFailed;
    }

    const bool created = MH_CreateHook(reinterpret_cast<LPVOID>(pgmRead_),
                                       reinterpret_cast<LPVOID>(&DetourPgmPhysRead),
                                       reinterpret_cast<LPVOID*>(&g_trampolineRead)) == MH_OK;
    const bool enabled = created && MH_EnableHook(reinterpret_cast<LPVOID>(pgmRead_)) == MH_OK;
    if (enabled) {
        if (event) {
            WaitForSingleObject(event, 5000);
        } else {
            for (int i = 0; i < 500 && !g_capturedVm.load(std::memory_order_acquire); ++i)
                Sleep(10);
        }
    }

    if (enabled) MH_DisableHook(reinterpret_cast<LPVOID>(pgmRead_));
    if (created) MH_RemoveHook(reinterpret_cast<LPVOID>(pgmRead_));
    MH_Uninitialize();

    g_captureEvent.store(nullptr, std::memory_order_release);
    if (event) CloseHandle(event);
    if (!enabled) return MemoryInitError::HookFailed;
    vm_ = g_capturedVm.load(std::memory_order_acquire);
    vmReady_ = false;
    vmStateCheckedAt_ = 0;
    ClearPageCache();
    return vm_ ? MemoryInitError::None : MemoryInitError::VmTimeout;
}

bool GuestMemory::CollectCpus() {
    cpuCount_ = 0;
    memset(cpus_, 0, sizeof(cpus_));
    if (!vm_ || !getCpuById_) return false;
    for (int i = 0; i < 16; ++i) {
        void* cpu = SafeGetCpu(getCpuById_, vm_, i);
        if (cpu) cpus_[cpuCount_++] = cpu;
    }
    Logf("CPU count=%d", cpuCount_);
    return cpuCount_ > 0;
}

void GuestMemory::ResetVm() {
    vm_ = nullptr;
    cpuCount_ = 0;
    memset(cpus_, 0, sizeof(cpus_));
    guestCr3_ = 0;
    vmReady_ = false;
    vmStateCheckedAt_ = 0;
    ClearPageCache();
}

bool GuestMemory::IsVmReady() const {
    if (!vm_) return false;
    const uint64_t now = GetTickCount64();
    if (vmStateCheckedAt_ != 0 && now - vmStateCheckedAt_ < 200) return vmReady_;
    vmStateCheckedAt_ = now;
    const bool ready = vmGetState_ && SafeVmRunning(vmGetState_, vmGetStateName_, vm_);
    if (ready != vmReady_) {
        Logf("VM running state changed: %d", ready ? 1 : 0);
        if (!ready) ClearPageCache();
    }
    vmReady_ = ready;
    return vmReady_;
}

bool GuestMemory::ReadPhysical(uint64_t address, void* buffer, size_t length) const {
    if (!vm_ || !pgmRead_ || length == 0 || !IsVmReady()) return false;
    PgmPhysReadFn fn = pgmReadExt_ ? pgmReadExt_ : pgmRead_;
    return SafePhysRead(fn, vm_, address, buffer, length);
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
    return static_cast<size_t>(((pageAddress >> 12) * 0x9E3779B97F4A7C15ULL) >> 50);
}

GuestMemory::PageCacheEntry* GuestMemory::FindPage(uint64_t virtualPage) {
    PageCacheEntry* entry = &pageCache_[PageCacheSlot(virtualPage)];
    if (entry->virtualPage == virtualPage && entry->frameId == frameId_) return entry;
    const uint64_t now = GetTickCount64();
    if (entry->virtualPage != virtualPage || entry->physicalPage == 0 ||
        now - entry->translatedAt > kTranslationTtlMs) {
        uint64_t physicalPage = 0;
        if (!TranslatePage(virtualPage, physicalPage)) {
            entry->virtualPage = virtualPage;
            entry->physicalPage = 0;
            entry->translatedAt = now;
            entry->frameId = frameId_;
            return entry;
        }
        entry->virtualPage = virtualPage;
        entry->physicalPage = physicalPage;
        entry->translatedAt = now;
    }
    entry->frameId = 0;
    return entry;
}

bool GuestMemory::Read(uint64_t address, void* buffer, size_t length) {
    if (!vm_ || !guestCr3_ || length == 0) return false;
    auto* output = static_cast<uint8_t*>(buffer);
    while (length > 0) {
        const uint64_t virtualPage = address & ~0xFFFULL;
        const uint32_t inPage = static_cast<uint32_t>(address) & 0xFFFu;
        const size_t pageLeft = 0x1000u - inPage;
        const size_t chunk = length < pageLeft ? length : pageLeft;

        PageCacheEntry* entry = FindPage(virtualPage);
        if (!entry || !entry->physicalPage) return false;
        if (entry->frameId != frameId_) {
            if (!ReadPhysical(entry->physicalPage, entry->data, sizeof(entry->data))) {
                entry->virtualPage = 0;
                entry->physicalPage = 0;
                entry->frameId = 0;
                entry = FindPage(virtualPage);
                if (!entry || !entry->physicalPage ||
                    !ReadPhysical(entry->physicalPage, entry->data, sizeof(entry->data))) {
                    if (entry) {
                        entry->virtualPage = virtualPage;
                        entry->physicalPage = 0;
                        entry->frameId = frameId_;
                    }
                    return false;
                }
            }
            entry->frameId = frameId_;
        }
        std::memcpy(output, entry->data + inPage, chunk);
        address += chunk;
        output += chunk;
        length -= chunk;
    }
    return true;
}

bool GuestMemory::WriteU32(uint64_t address, uint32_t value) {
    if (!vm_ || !pgmWrite_ || !guestCr3_ || !IsVmReady()) return false;
    PageCacheEntry* entry = FindPage(address & ~0xFFFULL);
    if (!entry || !entry->physicalPage) return false;
    if (entry->frameId == frameId_ &&
        std::memcmp(entry->data + (address & 0xFFFu), &value, sizeof(value)) == 0)
        return true;
    PgmPhysWriteFn fn = pgmWriteExt_ ? pgmWriteExt_ : pgmWrite_;
    if (!SafePhysWrite(fn, vm_, entry->physicalPage + (address & 0xFFFu), &value, sizeof(value))) {
        entry->physicalPage = 0;
        entry->frameId = 0;
        return false;
    }
    entry->frameId = 0;
    return true;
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

void GuestMemory::BeginFrame() {
    ++frameId_;
    if (frameId_ == 0) {
        ClearPageCache();
        frameId_ = 1;
    }
}

void GuestMemory::SetCr3(uint64_t cr3) {
    const uint64_t normalized = cr3 & 0x000FFFFFFFFFF000ULL;
    if (guestCr3_ != normalized) {
        guestCr3_ = normalized;
        ClearPageCache();
    }
}

void GuestMemory::ClearPageCache() const {
    for (PageCacheEntry& entry : pageCache_) {
        entry.virtualPage = 0;
        entry.physicalPage = 0;
        entry.translatedAt = 0;
        entry.frameId = 0;
    }
}

uint64_t GuestMemory::Cr3ForCpu(int cpu) const {
    if (!getGuestCr3_ || cpu < 0 || cpu >= cpuCount_ || !IsVmReady()) return 0;
    return SafeGetCr3(getGuestCr3_, cpus_[cpu]) & 0x000FFFFFFFFFF000ULL;
}

}
