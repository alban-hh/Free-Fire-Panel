#pragma once

#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <vector>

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
    GuestMemory() : pageCache_(kPageCacheSize) {}

    MemoryInitError LoadExports();
    MemoryInitError CaptureVm();
    bool CollectCpus();

    bool ReadPhysical(uint64_t address, void* buffer, size_t length) const;
    bool Read(uint64_t address, void* buffer, size_t length);
    bool WriteU32(uint64_t address, uint32_t value);
    bool ReadU32(uint64_t address, uint32_t& value);
    bool ReadI32(uint64_t address, int32_t& value);
    bool ReadPointer(uint64_t address, uint32_t& value);

    void BeginFrame();
    void SetCr3(uint64_t cr3);
    void SetPreferredCpu(int cpu) { preferredCpu_ = cpu; }
    void ClearPageCache() const;
    void ResetVm();
    bool IsVmReady() const;
    uint64_t Cr3ForCpu(int cpu) const;

    uint64_t vmHandle() const { return reinterpret_cast<uint64_t>(vm_); }
    uint64_t firstCpuHandle() const { return cpuCount_ > 0 ? reinterpret_cast<uint64_t>(cpus_[0]) : 0; }
    uint64_t guestCr3() const { return guestCr3_; }
    int cpuCount() const { return cpuCount_; }
    int preferredCpu() const { return preferredCpu_; }

    using PgmPhysReadFn = int (__cdecl*)(void*, uint64_t, void*, size_t);
    using PgmPhysWriteFn = int (__cdecl*)(void*, uint64_t, void*, size_t);
    using VmmGetCpuByIdFn = void* (__cdecl*)(void*, int);
    using CpumGetGuestCr3Fn = uint64_t (__cdecl*)(void*);
    using VmGetStateFn = int (__cdecl*)(void*);
    using VmGetStateNameFn = const char* (__cdecl*)(int);

private:

    static constexpr size_t kPageCacheSize = 16384;
    static constexpr uint64_t kTranslationTtlMs = 1500;

    struct PageCacheEntry {
        uint64_t virtualPage = 0;
        uint64_t physicalPage = 0;
        uint64_t translatedAt = 0;
        uint32_t frameId = 0;
        uint8_t data[4096];
    };

    PageCacheEntry* FindPage(uint64_t virtualPage);
    bool TranslatePage(uint64_t pageAddress, uint64_t& physicalPage) const;
    bool ReadPhysical64(uint64_t address, uint64_t& value) const;
    size_t PageCacheSlot(uint64_t pageAddress) const;

    HMODULE vmm_ = nullptr;
    PgmPhysReadFn pgmRead_ = nullptr;
    PgmPhysWriteFn pgmWrite_ = nullptr;
    PgmPhysReadFn pgmReadExt_ = nullptr;
    PgmPhysWriteFn pgmWriteExt_ = nullptr;
    VmmGetCpuByIdFn getCpuById_ = nullptr;
    CpumGetGuestCr3Fn getGuestCr3_ = nullptr;
    VmGetStateFn vmGetState_ = nullptr;
    VmGetStateNameFn vmGetStateName_ = nullptr;

    void* vm_ = nullptr;
    void* cpus_[16]{};
    int cpuCount_ = 0;
    int preferredCpu_ = 0;
    uint64_t guestCr3_ = 0;
    uint32_t frameId_ = 1;
    mutable bool vmReady_ = false;
    mutable uint64_t vmStateCheckedAt_ = 0;
    mutable std::vector<PageCacheEntry> pageCache_;
};

}
