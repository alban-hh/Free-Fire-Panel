#pragma once

#include <windows.h>
#include <cstddef>
#include <cstdint>

namespace reader {

enum class MemoryInitError {
    None,
    VmmModuleMissing,
    ExportsMissing,
    HookFailed,
    VmTimeout,
    NoCpus,
};

class GuestMemory {
public:
    MemoryInitError LoadExports();
    MemoryInitError CaptureVm();
    bool CollectCpus();

    bool ReadPhysical(uint64_t address, void* buffer, size_t length) const;
    bool Read(uint64_t address, void* buffer, size_t length);
    bool WriteU32(uint64_t address, uint32_t value);
    bool ReadU32(uint64_t address, uint32_t& value);
    bool ReadI32(uint64_t address, int32_t& value);
    bool ReadPointer(uint64_t address, uint32_t& value);

    void SetCr3(uint64_t cr3);
    void SetPreferredCpu(int cpu) { preferredCpu_ = cpu; }
    void ClearPageCache();
    uint64_t Cr3ForCpu(int cpu) const;

    uint64_t vmHandle() const { return reinterpret_cast<uint64_t>(vm_); }
    uint64_t firstCpuHandle() const { return reinterpret_cast<uint64_t>(cpus_[0]); }
    uint64_t guestCr3() const { return guestCr3_; }
    int cpuCount() const { return cpuCount_; }
    int preferredCpu() const { return preferredCpu_; }

private:
    using PgmPhysReadFn = int (__cdecl*)(void*, uint64_t, void*, size_t);
    using PgmPhysWriteFn = int (__cdecl*)(void*, uint64_t, void*, size_t);
    using VmmGetCpuByIdFn = void* (__cdecl*)(void*, int);
    using CpumGetGuestCr3Fn = uint64_t (__cdecl*)(void*);

    struct PageCacheEntry {
        uint64_t virtualPage;
        uint64_t physicalPage;
    };

    bool TranslatePage(uint64_t pageAddress, uint64_t& physicalPage) const;
    bool ReadPhysical64(uint64_t address, uint64_t& value) const;
    size_t PageCacheSlot(uint64_t pageAddress) const;

    HMODULE vmm_ = nullptr;
    PgmPhysReadFn pgmRead_ = nullptr;
    PgmPhysWriteFn pgmWrite_ = nullptr;
    VmmGetCpuByIdFn getCpuById_ = nullptr;
    CpumGetGuestCr3Fn getGuestCr3_ = nullptr;

    void* vm_ = nullptr;
    void* cpus_[16]{};
    int cpuCount_ = 0;
    int preferredCpu_ = 0;
    uint64_t guestCr3_ = 0;
    PageCacheEntry pageCache_[8192]{};
};

}
