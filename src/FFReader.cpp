// FFReader.dll - MSI App Player / BlueStacks 5 bridge and aimbot helper.
//
// The Windows overlay (FFMenu.exe) reads SharedState from shared memory. This
// DLL captures BlueStacks' pVM by briefly hooking PGMPhysRead, then uses
// BstkVMM's own address translation to read the game. The optional aimbot
// swaps one enemy collider pointer while RMB is held and restores it.
// Built for Free Fire 1.135.1, build 2019121489, armeabi-v7a.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <cmath>
#include <atomic>
#include <process.h>

#include "Shared.h"
#include "MinHook.h"

using namespace ffx;

namespace {

constexpr uint32_t OFF_GAMEFACADE_TYPEINFO = 0xA3E7334;
constexpr uint32_t OFF_INITBASE = 0xA986E9C;
constexpr uint32_t OFF_STATIC_FIELDS = 0x5C;
constexpr uint32_t OFF_CURRENT_MATCH = 0x50;
constexpr uint32_t OFF_MATCH_STATUS = 0x8C;
constexpr uint32_t OFF_LOCAL_PLAYER = 0x94;
constexpr uint32_t OFF_OBSERVER = 0xB4;
constexpr uint32_t OFF_OBSERVER_PLAYER = 0x28;
constexpr uint32_t OFF_DICTIONARY_ENTITIES = 0x6C;
constexpr uint32_t OFF_FOLLOW_CAMERA = 0x4D4;
constexpr uint32_t OFF_CAMERA = 0x18;
constexpr uint32_t OFF_NATIVE_CAMERA = 0x08;
constexpr uint32_t OFF_VIEW_MATRIX = 0xE0;

constexpr uint32_t OFF_PLAYER_NAME = 0x35C;
constexpr uint32_t OFF_PLAYER_IS_DEAD = 0x50;
constexpr uint32_t OFF_PLAYER_AVATAR_MANAGER = 0x544;
constexpr uint32_t OFF_AVATAR_INFO = 0xA8;
constexpr uint32_t OFF_AVATAR_IS_VISIBLE = 0x99;
constexpr uint32_t OFF_AVATAR_DATA = 0x14;
constexpr uint32_t OFF_AVATAR_IS_TEAM = 0x59;
constexpr uint32_t OFF_PLAYER_SHADOW_BASE = 0x1DB8;
constexpr uint32_t OFF_SHADOW_XPOSE = 0x78;
constexpr uint32_t OFF_PLAYER_DATA = 0x48;
constexpr uint32_t OFF_REPLICATION_DATAS = 0x08;
constexpr uint32_t OFF_REPLICATION_DATA_VALUE = 0x10;
constexpr uint32_t OFF_WEAPON_INVENTORY = 0x52C;
constexpr uint32_t OFF_IS_COMBINE_WEAPON = 0xEC;
constexpr uint32_t OFF_WEAPON_ON_HAND = 0x54;
constexpr uint32_t OFF_COMBINE_WEAPON_ON_HAND = 0x58;
constexpr uint32_t OFF_WEAPON_DATA = 0x64;
constexpr uint32_t OFF_WEAPON_ID = 0x3C;
constexpr uint32_t OFF_LOCKED_AIMING_COLLIDER = 0x54;
constexpr uint32_t OFF_HEAD_COLLIDER = 0x528;

constexpr uint32_t BONE_OFFSETS[MAX_BONE_POINTS] = {
    0x4DC, 0x4E0, 0x4E4, 0x4EC, 0x4F0, 0x4F8, 0x4FC, 0x500,
    0x504, 0x508, 0x510, 0x514, 0x518, 0x51C, 0x520, 0x524,
};

constexpr uint32_t SCAN_START = 0x10000000;
constexpr uint32_t SCAN_END = 0xF0000000;

using PGMPhysReadFn = int (__cdecl *)(void *, uint64_t, void *, size_t);
using PGMPhysGCPtr2GCPhysFn = int (__cdecl *)(void *, uint64_t, uint64_t *);
using PGMPhysSimpleWriteGCPhysFn = int (__cdecl *)(void *, uint64_t, void *, size_t);
using VMMGetCpuByIdFn = void *(__cdecl *)(void *, int);
using CPUMGetGuestCR3Fn = uint64_t (__cdecl *)(void *);

HMODULE g_hModule = nullptr;
HMODULE g_vmm = nullptr;
SharedState *g_shared = nullptr;
HANDLE g_mapping = nullptr;

PGMPhysReadFn g_pgmRead = nullptr;
PGMPhysSimpleWriteGCPhysFn g_pgmWrite = nullptr;
PGMPhysGCPtr2GCPhysFn g_gcToPhys = nullptr;
VMMGetCpuByIdFn g_getCpuById = nullptr;
CPUMGetGuestCR3Fn g_getGuestCr3 = nullptr;
PGMPhysReadFn g_trampolineRead = nullptr;
std::atomic<void *> g_vm{nullptr};
void *g_cpus[16]{};
int g_cpuCount = 0;
int g_preferredCpu = 0;
uint64_t g_guestCr3 = 0;
bool g_useCr3 = false;

struct PageCacheEntry {
    uint64_t virtualPage;
    uint64_t physicalPage;
};
PageCacheEntry g_pageCache[8192]{};

uint64_t g_base = 0;
int g_chainVariant = -1;
uint64_t g_gameFacade = 0;
uint64_t g_game = 0;
uint64_t g_match = 0;
uint64_t g_localPlayer = 0;
int g_lastState = -1;

PlayerSnapshot g_scratch[MAX_PLAYERS]{};
int g_currentPlayerCount = 0;

struct BoneTransform {
    Vec3 position;
    float pad1;
    float rotation[4]; // x, y, z, w
    Vec3 scale;
    float pad2;
};
static_assert(sizeof(BoneTransform) == 0x30, "Unity Transform layout");

wchar_t g_logPath[MAX_PATH]{};

void BuildLogPath(HMODULE module) {
    if (!GetModuleFileNameW(module, g_logPath, MAX_PATH)) {
        g_logPath[0] = 0;
        return;
    }
    wchar_t *slash = wcsrchr(g_logPath, L'\\');
    if (!slash) {
        g_logPath[0] = 0;
        return;
    }
    const size_t used = static_cast<size_t>(slash - g_logPath) + 1;
    const wchar_t suffix[] = L"ffreader.log";
    const size_t suffixLength = (sizeof(suffix) / sizeof(suffix[0])) - 1;
    if (used + suffixLength >= MAX_PATH) {
        g_logPath[0] = 0;
        return;
    }
    memcpy(g_logPath + used, suffix, (suffixLength + 1) * sizeof(wchar_t));
}

void Trace(const char *text) {
    HANDLE file = CreateFileW(
        g_logPath[0] ? g_logPath : L"ffreader.log",
        FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
        OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    size_t length = 0;
    while (text[length]) ++length;
    DWORD written = 0;
    WriteFile(file, text, static_cast<DWORD>(length), &written, nullptr);
    WriteFile(file, "\n", 1, &written, nullptr);
    CloseHandle(file);
}

void Logf(const char *format, ...) {
    char buffer[1536]{};
    int prefix = snprintf(buffer, sizeof(buffer), "[%llu] ",
                          static_cast<unsigned long long>(GetTickCount64()));
    if (prefix < 0) return;
    if (prefix >= static_cast<int>(sizeof(buffer))) prefix = static_cast<int>(sizeof(buffer)) - 1;
    va_list args;
    va_start(args, format);
    vsnprintf(buffer + prefix, sizeof(buffer) - static_cast<size_t>(prefix), format, args);
    va_end(args);
    Trace(buffer);
}

void BeginWrite() {
    InterlockedIncrement(reinterpret_cast<volatile LONG *>(&g_shared->sequence));
}

void EndWrite() {
    InterlockedIncrement(reinterpret_cast<volatile LONG *>(&g_shared->sequence));
}

void SetStatus(uint32_t state, const char *text, uint32_t error = 0) {
    if (g_shared) {
        BeginWrite();
        g_shared->state = state;
        g_shared->errorCode = error;
        g_shared->pid = GetCurrentProcessId();
        strncpy_s(g_shared->status, text, _TRUNCATE);
        g_shared->heartbeatCounter = GetTickCount64();
        EndWrite();
    }
    if (state != g_lastState) Logf("state=%u error=%u: %s", state, error, text);
    g_lastState = static_cast<int>(state);
}

int __cdecl DetourPgmPhysRead(void *pVM, uint64_t phys, void *buffer, size_t count) {
    void *expected = nullptr;
    if (g_vm.load(std::memory_order_relaxed) == nullptr)
        g_vm.compare_exchange_strong(expected, pVM, std::memory_order_release);
    return g_trampolineRead ? g_trampolineRead(pVM, phys, buffer, count) : -1;
}

bool ReadWithCpu(int cpuIndex, uint64_t address, void *buffer, size_t length) {
    auto *out = static_cast<uint8_t *>(buffer);
    while (length > 0) {
        const uint32_t inPage = static_cast<uint32_t>(address) & 0xFFF;
        const size_t chunk = (length < (0x1000u - inPage)) ? length : (0x1000u - inPage);
        uint64_t phys = 0;
        if (g_gcToPhys(g_cpus[cpuIndex], address, &phys) != 0 || phys == 0)
            return false;
        if (g_pgmRead(g_vm.load(std::memory_order_acquire), phys, out, chunk) != 0)
            return false;
        address += chunk;
        out += chunk;
        length -= chunk;
    }
    return true;
}

bool ReadPhysical64(uint64_t address, uint64_t &value) {
    return g_pgmRead(g_vm.load(std::memory_order_acquire), address, &value, sizeof(value)) == 0;
}

bool TranslateWithCr3(uint64_t pageAddress, uint64_t &physicalPage) {
    if (!g_useCr3 || !g_guestCr3) return false;
    uint64_t table = g_guestCr3 & 0x000FFFFFFFFFF000ULL;
    const int shifts[4] = {39, 30, 21, 12};
    for (int level = 0; level < 4; ++level) {
        const uint64_t index = (pageAddress >> shifts[level]) & 0x1FFULL;
        uint64_t entry = 0;
        if (!ReadPhysical64(table + index * 8, entry) || (entry & 1ULL) == 0)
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

size_t PageCacheSlot(uint64_t pageAddress) {
    return static_cast<size_t>(((pageAddress >> 12) * 0x9E3779B97F4A7C15ULL) >> 51);
}

bool ReadCr3(uint64_t address, void *buffer, size_t length) {
    auto *output = static_cast<uint8_t *>(buffer);
    while (length > 0) {
        const uint64_t virtualPage = address & ~0xFFFULL;
        const uint32_t inPage = static_cast<uint32_t>(address) & 0xFFF;
        const size_t chunk = (length < (0x1000u - inPage)) ? length : (0x1000u - inPage);
        PageCacheEntry &cached = g_pageCache[PageCacheSlot(virtualPage)];
        uint64_t physicalPage = 0;
        if (cached.virtualPage != virtualPage || cached.physicalPage == 0) {
            if (!TranslateWithCr3(virtualPage, physicalPage)) return false;
            cached.virtualPage = virtualPage;
            cached.physicalPage = physicalPage;
        } else {
            physicalPage = cached.physicalPage;
        }
        if (g_pgmRead(g_vm.load(std::memory_order_acquire), physicalPage + inPage, output, chunk) != 0) {
            cached.virtualPage = 0;
            cached.physicalPage = 0;
            return false;
        }
        address += chunk;
        output += chunk;
        length -= chunk;
    }
    return true;
}

bool WriteU32Cr3(uint64_t address, uint32_t value) {
    if (!g_useCr3 || !g_pgmWrite) return false;
    uint64_t physicalPage = 0;
    const uint64_t virtualPage = address & ~0xFFFULL;
    if (!TranslateWithCr3(virtualPage, physicalPage)) return false;
    return g_pgmWrite(g_vm.load(std::memory_order_acquire),
                      physicalPage + (address & 0xFFFULL), &value, sizeof(value)) == 0;
}

bool ReadAny(uint64_t address, void *buffer, size_t length) {
    if (g_useCr3) return ReadCr3(address, buffer, length);
    if (g_cpuCount <= 0) return false;
    for (int attempt = 0; attempt < g_cpuCount; ++attempt) {
        const int cpu = (g_preferredCpu + attempt) % g_cpuCount;
        if (ReadWithCpu(cpu, address, buffer, length)) {
            g_preferredCpu = cpu;
            return true;
        }
    }
    return false;
}

bool ReadU32(uint64_t address, uint32_t &value) {
    return ReadAny(address, &value, sizeof(value));
}

bool ReadI32(uint64_t address, int32_t &value) {
    return ReadAny(address, &value, sizeof(value));
}

bool IsUserPointer(uint32_t value) {
    return value >= 0x10000u && value < 0xFFFFF000u && (value & 3u) == 0;
}

bool ReadPointer(uint64_t address, uint32_t &value) {
    return ReadU32(address, value) && IsUserPointer(value);
}

bool ReadFloat(uint64_t address, float &value) {
    return ReadAny(address, &value, sizeof(value)) && std::isfinite(value);
}

bool TryChainWithCpu(int cpu, uint64_t base, int variant, uint32_t &facade,
                     uint32_t &statics, uint32_t &game, uint32_t &match) {
    facade = statics = game = match = 0;
    bool ok = false;
    if (variant == 0) {
        ok = ReadWithCpu(cpu, base + OFF_GAMEFACADE_TYPEINFO, &facade, 4);
    } else if (variant == 1) {
        uint32_t first = 0;
        ok = ReadWithCpu(cpu, base + OFF_INITBASE, &first, 4) &&
             ReadWithCpu(cpu, first, &facade, 4);
    } else {
        ok = ReadWithCpu(cpu, base + OFF_INITBASE, &facade, 4);
    }
    if (!ok || !IsUserPointer(facade)) return false;
    if (!ReadWithCpu(cpu, facade + OFF_STATIC_FIELDS, &statics, 4) || !IsUserPointer(statics))
        return false;
    if (!ReadWithCpu(cpu, statics, &game, 4) || !IsUserPointer(game))
        return false;
    ReadWithCpu(cpu, static_cast<uint64_t>(game) + OFF_CURRENT_MATCH, &match, 4);
    return true;
}

bool TryAllChains(int cpu, uint64_t base, int &variant, uint32_t &facade,
                  uint32_t &statics, uint32_t &game, uint32_t &match) {
    uint32_t a = 0, b = 0, c = 0, d = 0;
    bool any = false;
    for (int v = 0; v < 3; ++v) {
        uint32_t vf = 0, vs = 0, vg = 0, vm = 0;
        if (!TryChainWithCpu(cpu, base, v, vf, vs, vg, vm)) continue;
        Logf("chain%d base=0x%llX facade=0x%X statics=0x%X game=0x%X match=0x%X",
             v, static_cast<unsigned long long>(base), vf, vs, vg, vm);
        if (!any) {
            variant = v; a = vf; b = vs; c = vg; d = vm; any = true;
        }
        if (vm != 0) {
            variant = v; a = vf; b = vs; c = vg; d = vm;
            // Prefer a variant that actually has a match object.
            break;
        }
    }
    facade = a; statics = b; game = c; match = d;
    return any;
}

bool TryChainWithCr3(uint64_t base, int variant, uint32_t &facade, uint32_t &statics,
                     uint32_t &game, uint32_t &match) {
    facade = statics = game = match = 0;
    if (variant == 0) {
        if (!ReadU32(base + OFF_GAMEFACADE_TYPEINFO, facade)) return false;
    } else if (variant == 1) {
        uint32_t first = 0;
        if (!ReadU32(base + OFF_INITBASE, first) || !ReadU32(first, facade)) return false;
    } else {
        if (!ReadU32(base + OFF_INITBASE, facade)) return false;
    }
    if (!IsUserPointer(facade)) return false;
    if (!ReadU32(static_cast<uint64_t>(facade) + OFF_STATIC_FIELDS, statics) ||
        !IsUserPointer(statics))
        return false;
    if (!ReadU32(statics, game) || !IsUserPointer(game)) return false;
    if (!ReadU32(static_cast<uint64_t>(game) + OFF_CURRENT_MATCH, match)) return false;
    return true;
}

bool CaptureGameCr3() {
    if (!g_getGuestCr3) {
        Logf("CPUMGetGuestCR3 export is missing; falling back to vCPU translation");
        return false;
    }
    for (int attempt = 0; attempt < 200; ++attempt) {
        for (int cpu = 0; cpu < g_cpuCount; ++cpu) {
            const uint64_t cr3 = g_getGuestCr3(g_cpus[cpu]);
            if (!cr3 || (cr3 & 0xFFFULL) != 0) continue;
            g_guestCr3 = cr3;
            g_useCr3 = true;
            memset(g_pageCache, 0, sizeof(g_pageCache));
            uint32_t facade = 0, statics = 0, game = 0, match = 0;
            if (TryChainWithCr3(g_base, g_chainVariant, facade, statics, game, match) &&
                facade == static_cast<uint32_t>(g_gameFacade) &&
                game == static_cast<uint32_t>(g_game)) {
                g_gameFacade = facade;
                g_game = game;
                g_match = match;
                g_preferredCpu = cpu;
                Logf("fixed CR3 captured: 0x%llX via CPU %d", static_cast<unsigned long long>(cr3), cpu);
                return true;
            }
        }
        Sleep(5);
    }
    g_useCr3 = false;
    g_guestCr3 = 0;
    memset(g_pageCache, 0, sizeof(g_pageCache));
    return false;
}

bool AcceptElfCandidate(uint64_t base) {
    uint8_t header[64]{};
    if (!ReadCr3(base, header, sizeof(header))) return false;
    if (header[0] != 0x7F || header[1] != 'E' || header[2] != 'L' || header[3] != 'F' ||
        header[4] != 1 || header[5] != 1 || header[6] != 1)
        return false;
    const uint16_t type = *reinterpret_cast<uint16_t *>(header + 16);
    const uint16_t machine = *reinterpret_cast<uint16_t *>(header + 18);
    if (type != 3 || machine != 40) return false;
    Logf("ARM32 ELF candidate base=0x%llX CR3=0x%llX",
         static_cast<unsigned long long>(base),
         static_cast<unsigned long long>(g_guestCr3));
    for (int variant = 0; variant < 3; ++variant) {
        uint32_t facade = 0, statics = 0, game = 0, match = 0;
        if (!TryChainWithCr3(base, variant, facade, statics, game, match)) continue;
        Logf("CR3 chain%d base=0x%llX facade=0x%X game=0x%X match=0x%X",
             variant, static_cast<unsigned long long>(base), facade, game, match);
        g_base = base;
        g_chainVariant = variant;
        g_gameFacade = facade;
        g_game = game;
        g_match = match;
        g_useCr3 = true;
        memset(g_pageCache, 0, sizeof(g_pageCache));
        return true;
    }
    return false;
}

bool ScanCr3ForGame() {
    uint64_t pml4 = g_guestCr3 & 0x000FFFFFFFFFF000ULL;
    uint64_t pml4e = 0;
    // A 32-bit guest virtual address uses PML4 entry 0 on a 4-level x86-64 guest.
    if (!ReadPhysical64(pml4, pml4e) || (pml4e & 1ULL) == 0) return false;
    const uint64_t pdpt = pml4e & 0x000FFFFFFFFFF000ULL;
    for (uint32_t i3 = 0; i3 < 4; ++i3) {
        uint64_t pdpte = 0;
        if (!ReadPhysical64(pdpt + static_cast<uint64_t>(i3) * 8, pdpte) ||
            (pdpte & 1ULL) == 0)
            continue;
        if (pdpte & 0x80ULL) {
            // 1 GB page.
            const uint64_t base = (pdpte & 0x000FFFFFC0000000ULL) | (static_cast<uint64_t>(i3) << 30);
            for (uint32_t i2 = 0; i2 < 512; ++i2) {
                for (uint32_t i1 = 0; i1 < 512; ++i1) {
                    const uint64_t va = (static_cast<uint64_t>(i3) << 30) |
                                        (static_cast<uint64_t>(i2) << 21) |
                                        (static_cast<uint64_t>(i1) << 12);
                    if (va < SCAN_START || va >= SCAN_END) continue;
                    const uint64_t phys = base | (va & 0x3FFFFFFFULL);
                    uint32_t magic = 0;
                    if (g_pgmRead(g_vm.load(std::memory_order_acquire), phys, &magic, 4) == 0 &&
                        magic == 0x464C457F && AcceptElfCandidate(va))
                        return true;
                }
            }
            continue;
        }
        const uint64_t pd = pdpte & 0x000FFFFFFFFFF000ULL;
        for (uint32_t i2 = 0; i2 < 512; ++i2) {
            uint64_t pde = 0;
            if (!ReadPhysical64(pd + static_cast<uint64_t>(i2) * 8, pde) || (pde & 1ULL) == 0)
                continue;
            if (pde & 0x80ULL) {
                // 2 MB page.
                const uint64_t base = pde & 0x000FFFFFFFE00000ULL;
                for (uint32_t i1 = 0; i1 < 512; ++i1) {
                    const uint64_t va = (static_cast<uint64_t>(i3) << 30) |
                                        (static_cast<uint64_t>(i2) << 21) |
                                        (static_cast<uint64_t>(i1) << 12);
                    if (va < SCAN_START || va >= SCAN_END) continue;
                    const uint64_t phys = base | (va & 0x1FFFFFULL);
                    uint32_t magic = 0;
                    if (g_pgmRead(g_vm.load(std::memory_order_acquire), phys, &magic, 4) == 0 &&
                        magic == 0x464C457F && AcceptElfCandidate(va))
                        return true;
                }
                continue;
            }
            const uint64_t pt = pde & 0x000FFFFFFFFFF000ULL;
            for (uint32_t i1 = 0; i1 < 512; ++i1) {
                uint64_t pte = 0;
                if (!ReadPhysical64(pt + static_cast<uint64_t>(i1) * 8, pte) ||
                    (pte & 1ULL) == 0)
                    continue;
                const uint64_t va = (static_cast<uint64_t>(i3) << 30) |
                                    (static_cast<uint64_t>(i2) << 21) |
                                    (static_cast<uint64_t>(i1) << 12);
                if (va < SCAN_START || va >= SCAN_END) continue;
                const uint64_t phys = pte & 0x000FFFFFFFFFF000ULL;
                uint32_t magic = 0;
                if (g_pgmRead(g_vm.load(std::memory_order_acquire), phys, &magic, 4) == 0 &&
                    magic == 0x464C457F && AcceptElfCandidate(va))
                    return true;
            }
        }
    }
    return false;
}

bool FindGameThroughCr3() {
    if (!g_getGuestCr3) return false;
    uint64_t tried[32]{};
    int triedCount = 0;
    SetStatus(STATE_SCANNING, "Walking the game's page tables for libil2cpp.so...");
    for (int round = 0; round < 160; ++round) {
        for (int cpu = 0; cpu < g_cpuCount; ++cpu) {
            const uint64_t cr3 = g_getGuestCr3(g_cpus[cpu]) & 0x000FFFFFFFFFF000ULL;
            if (!cr3) continue;
            bool already = false;
            for (int i = 0; i < triedCount; ++i)
                if (tried[i] == cr3) { already = true; break; }
            if (already) continue;
            if (triedCount >= static_cast<int>(sizeof(tried) / sizeof(tried[0]))) break;
            tried[triedCount++] = cr3;
            g_guestCr3 = cr3;
            g_useCr3 = true;
            g_preferredCpu = cpu;
            memset(g_pageCache, 0, sizeof(g_pageCache));
            Logf("trying guest CR3=0x%llX from CPU %d", static_cast<unsigned long long>(cr3), cpu);
            if (ScanCr3ForGame()) {
                Logf("game found via CR3=0x%llX base=0x%llX variant=%d",
                     static_cast<unsigned long long>(cr3),
                     static_cast<unsigned long long>(g_base), g_chainVariant);
                return true;
            }
        }
        Sleep(30);
    }
    g_useCr3 = false;
    return false;
}

bool FindIl2cppBase() {
    SetStatus(STATE_SCANNING, "Scanning Android virtual memory for libil2cpp.so...");
    const uint32_t steps[] = {0x10000, 0x1000};
    for (uint32_t step : steps) {
        for (int cpu = 0; cpu < g_cpuCount; ++cpu) {
            for (uint64_t address = SCAN_START; address < SCAN_END; address += step) {
                uint64_t phys = 0;
                if (g_gcToPhys(g_cpus[cpu], address, &phys) != 0 || phys == 0)
                    continue;
                uint8_t header[64]{};
                if (g_pgmRead(g_vm.load(std::memory_order_acquire), phys, header, sizeof(header)) != 0)
                    continue;
                if (header[0] != 0x7F || header[1] != 'E' || header[2] != 'L' || header[3] != 'F')
                    continue;
                if (header[4] != 1 || header[5] != 1 || header[6] != 1)
                    continue;
                const uint16_t type = *reinterpret_cast<uint16_t *>(header + 16);
                const uint16_t machine = *reinterpret_cast<uint16_t *>(header + 18);
                if (type != 3 || machine != 40)
                    continue;
                Logf("ARM32 ELF candidate base=0x%llX cpu=%d step=0x%X",
                     static_cast<unsigned long long>(address), cpu, step);
                uint32_t facade = 0, statics = 0, game = 0, match = 0;
                int variant = -1;
                if (TryAllChains(cpu, address, variant, facade, statics, game, match)) {
                    g_base = address;
                    g_preferredCpu = cpu;
                    g_chainVariant = variant;
                    g_gameFacade = facade;
                    g_game = game;
                    g_match = match;
                    Logf("using libil2cpp base=0x%llX variant=%d cpu=%d",
                         static_cast<unsigned long long>(g_base), variant, cpu);
                    return true;
                }
            }
        }
    }
    return false;
}

bool ReadGameChain() {
    const uint32_t base = static_cast<uint32_t>(g_base);
    uint32_t facade = 0, statics = 0, game = 0, match = 0;
    if (g_useCr3) {
        if (!TryChainWithCr3(base, g_chainVariant, facade, statics, game, match))
            return false;
        g_gameFacade = facade;
        g_game = game;
        g_match = match;
        return true;
    }
    if (!TryChainWithCpu(g_preferredCpu, base, g_chainVariant, facade, statics, game, match)) {
        // The vCPU we were using may have switched away from the game process.
        for (int attempt = 0; attempt < g_cpuCount; ++attempt) {
            const int cpu = (g_preferredCpu + 1 + attempt) % g_cpuCount;
            if (TryChainWithCpu(cpu, base, g_chainVariant, facade, statics, game, match)) {
                g_preferredCpu = cpu;
                break;
            }
        }
        if (facade == 0 || game == 0) return false;
    }
    g_gameFacade = facade;
    g_game = game;
    g_match = match;
    return true;
}

Vec3 RotateByQuaternion(const float q[4], const Vec3 &v) {
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    return {
        v.x * (1 - 2 * (y * y + z * z)) + v.y * 2 * (x * y - w * z) + v.z * 2 * (x * z + w * y),
        v.x * 2 * (x * y + w * z) + v.y * (1 - 2 * (x * x + z * z)) + v.z * 2 * (y * z - w * x),
        v.x * 2 * (x * z - w * y) + v.y * 2 * (y * z + w * x) + v.z * (1 - 2 * (x * x + y * y)),
    };
}

bool ReadBoneWorldLegacy(uint32_t player, uint32_t boneOffset, Vec3 &result) {
    uint32_t bone = 0, native = 0, data = 0, transforms = 0, parents = 0;
    int32_t index = -1, parent = -1;
    if (!ReadPointer(static_cast<uint64_t>(player) + boneOffset, bone) ||
        !ReadPointer(static_cast<uint64_t>(bone) + 0x08, native) ||
        !ReadU32(static_cast<uint64_t>(native) + 0x1C, data) || data == 0 ||
        !ReadI32(static_cast<uint64_t>(native) + 0x20, index) || index < 0)
        return false;
    if (!ReadU32(static_cast<uint64_t>(data) + 0x18, transforms) ||
        !ReadU32(static_cast<uint64_t>(data) + 0x1C, parents) || !transforms || !parents)
        return false;
    BoneTransform current{};
    if (!ReadAny(static_cast<uint64_t>(transforms) + static_cast<uint64_t>(index) * 0x30,
                 &current, sizeof(current)) ||
        !ReadI32(static_cast<uint64_t>(parents) + static_cast<uint64_t>(index) * 4, parent))
        return false;
    Vec3 position = current.position;
    for (int iteration = 0; parent >= 0 && iteration < 49; ++iteration) {
        BoneTransform parentTransform{};
        if (!ReadAny(static_cast<uint64_t>(transforms) + static_cast<uint64_t>(parent) * 0x30,
                     &parentTransform, sizeof(parentTransform)))
            return false;
        const Vec3 scaled = {
            position.x * parentTransform.scale.x,
            position.y * parentTransform.scale.y,
            position.z * parentTransform.scale.z,
        };
        const Vec3 rotated = RotateByQuaternion(parentTransform.rotation, scaled);
        position = {
            parentTransform.position.x + rotated.x,
            parentTransform.position.y + rotated.y,
            parentTransform.position.z + rotated.z,
        };
        if (!ReadI32(static_cast<uint64_t>(parents) + static_cast<uint64_t>(parent) * 4, parent))
            return false;
    }
    if (!std::isfinite(position.x) || !std::isfinite(position.y) || !std::isfinite(position.z))
        return false;
    if (std::fabs(position.x) > 1000000.0f || std::fabs(position.y) > 1000000.0f ||
        std::fabs(position.z) > 1000000.0f)
        return false;
    result = position;
    return true;
}

bool ReadBoneFromManager(uint32_t matrixManager, int32_t index, Vec3 &result) {
    if (!IsUserPointer(matrixManager) || index < 0 || index > 1000000) return false;
    uint32_t transforms = 0, parents = 0;
    if (!ReadU32(static_cast<uint64_t>(matrixManager) + 0x18, transforms) ||
        !ReadU32(static_cast<uint64_t>(matrixManager) + 0x1C, parents) ||
        !transforms || !parents)
        return false;
    int32_t parent = -1;
    BoneTransform current{};
    if (!ReadAny(static_cast<uint64_t>(transforms) + static_cast<uint64_t>(index) * 0x30,
                 &current, sizeof(current)) ||
        !ReadI32(static_cast<uint64_t>(parents) + static_cast<uint64_t>(index) * 4, parent))
        return false;
    Vec3 position = current.position;
    for (int iteration = 0; parent >= 0 && iteration < 49; ++iteration) {
        BoneTransform parentTransform{};
        if (!ReadAny(static_cast<uint64_t>(transforms) + static_cast<uint64_t>(parent) * 0x30,
                     &parentTransform, sizeof(parentTransform)))
            return false;
        const Vec3 scaled = {
            position.x * parentTransform.scale.x,
            position.y * parentTransform.scale.y,
            position.z * parentTransform.scale.z,
        };
        const Vec3 rotated = RotateByQuaternion(parentTransform.rotation, scaled);
        position = {
            parentTransform.position.x + rotated.x,
            parentTransform.position.y + rotated.y,
            parentTransform.position.z + rotated.z,
        };
        if (!ReadI32(static_cast<uint64_t>(parents) + static_cast<uint64_t>(parent) * 4, parent))
            return false;
    }
    if (!std::isfinite(position.x) || !std::isfinite(position.y) || !std::isfinite(position.z) ||
        std::fabs(position.x) > 1000000.0f || std::fabs(position.y) > 1000000.0f ||
        std::fabs(position.z) > 1000000.0f)
        return false;
    result = position;
    return true;
}

bool ReadBoneWorld(uint32_t player, uint32_t boneOffset, Vec3 &result) {
    // Free Fire 1.135.1 (armeabi-v7a): managed Transform -> native Transform ->
    // internal transform data -> matrix manager + matrix slot index.
    uint32_t bone = 0, tfm = 0, object = 0, matrixManager = 0;
    int32_t index = -1;
    if (ReadPointer(static_cast<uint64_t>(player) + boneOffset, bone) &&
        ReadPointer(static_cast<uint64_t>(bone) + 0x08, tfm) &&
        ReadPointer(static_cast<uint64_t>(tfm) + 0x08, object)) {
        if (ReadU32(static_cast<uint64_t>(object) + 0x1C, matrixManager) &&
            ReadI32(static_cast<uint64_t>(object) + 0x20, index) &&
            ReadBoneFromManager(matrixManager, index, result))
            return true;
        // Previous layout guess; cheap fallback for other minor builds.
        if (ReadU32(static_cast<uint64_t>(object) + 0x20, matrixManager) &&
            ReadI32(static_cast<uint64_t>(object) + 0x24, index) &&
            ReadBoneFromManager(matrixManager, index, result))
            return true;
    }
    return ReadBoneWorldLegacy(player, boneOffset, result);
}

uint32_t ReadHealth(uint32_t player) {
    // This follows the TAPRO V7A reading order. If a game update changes it,
    // the ESP remains usable; the reader simply leaves health at zero.
    uint32_t a = 0, b = 0, c = 0;
    if (!ReadPointer(static_cast<uint64_t>(player) + OFF_PLAYER_DATA, a) ||
        !ReadPointer(static_cast<uint64_t>(a) + OFF_REPLICATION_DATAS, b) ||
        !ReadU32(static_cast<uint64_t>(b) + 0x10, c) || !c)
        return 0;
    uint32_t value = 0;
    if (!ReadAny(static_cast<uint64_t>(c) + OFF_REPLICATION_DATA_VALUE, &value, 2))
        return 0;
    value &= 0xFFFFu;
    return value <= 1000 ? value : 0;
}

uint32_t ReadWeaponId(uint32_t player) {
    uint32_t inventory = 0, weapon = 0, data = 0;
    uint8_t combined = 0;
    if (!ReadPointer(static_cast<uint64_t>(player) + OFF_WEAPON_INVENTORY, inventory) ||
        !ReadAny(static_cast<uint64_t>(inventory) + OFF_IS_COMBINE_WEAPON, &combined, 1) ||
        !ReadPointer(static_cast<uint64_t>(inventory) +
                         (combined ? OFF_COMBINE_WEAPON_ON_HAND : OFF_WEAPON_ON_HAND), weapon) ||
        !ReadPointer(static_cast<uint64_t>(weapon) + OFF_WEAPON_DATA, data))
        return 0;
    uint32_t id = 0;
    return ReadU32(static_cast<uint64_t>(data) + OFF_WEAPON_ID, id) ? id : 0;
}

void ReadPlayerName(uint32_t player, char out[NAME_LENGTH]) {
    out[0] = 0;
    uint32_t stringObject = 0;
    int32_t length = 0;
    if (!ReadPointer(static_cast<uint64_t>(player) + OFF_PLAYER_NAME, stringObject) ||
        !ReadI32(static_cast<uint64_t>(stringObject) + 0x08, length) || length <= 0 || length > 100)
        return;
    if (length > NAME_LENGTH - 1) length = NAME_LENGTH - 1;
    wchar_t wide[NAME_LENGTH]{};
    if (!ReadAny(static_cast<uint64_t>(stringObject) + 0x0C, wide,
                 static_cast<size_t>(length) * sizeof(wchar_t)))
        return;
    const int converted = WideCharToMultiByte(CP_UTF8, 0, wide, length, out, NAME_LENGTH - 1, nullptr, nullptr);
    if (converted > 0) out[converted < NAME_LENGTH ? converted : NAME_LENGTH - 1] = 0;
}

void PublishEmpty(uint32_t state, const char *status) {
    BeginWrite();
    g_shared->state = state;
    g_shared->pid = GetCurrentProcessId();
    g_shared->libil2cppBase = g_base;
    g_shared->gameFacade = g_gameFacade;
    g_shared->game = g_game;
    g_shared->match = g_match;
    g_shared->localPlayer = 0;
    g_shared->matchStatus = 0;
    g_shared->playerCount = 0;
    g_shared->enemyCount = 0;
    g_currentPlayerCount = 0;
    g_shared->heartbeatCounter = GetTickCount64();
    strncpy_s(g_shared->status, status, _TRUNCATE);
    EndWrite();
    if (state != static_cast<uint32_t>(g_lastState)) Logf("publish state=%u: %s", state, status);
    g_lastState = static_cast<int>(state);
}

bool ReadViewAndPlayers(uint32_t local, float view[16]) {
    uint32_t followCamera = 0, camera = 0, nativeCamera = 0;
    if (!ReadPointer(static_cast<uint64_t>(local) + OFF_FOLLOW_CAMERA, followCamera) ||
        !ReadPointer(static_cast<uint64_t>(followCamera) + OFF_CAMERA, camera) ||
        !ReadPointer(static_cast<uint64_t>(camera) + OFF_NATIVE_CAMERA, nativeCamera) ||
        !ReadAny(static_cast<uint64_t>(nativeCamera) + OFF_VIEW_MATRIX, view, 16 * sizeof(float)))
        return false;
    for (int i = 0; i < 16; ++i)
        if (!std::isfinite(view[i])) return false;
    return true;
}

int g_boneDiagCount = 0;

void DiagnoseBoneRead(uint32_t player, const PlayerSnapshot &snapshot) {
    if (g_boneDiagCount >= 3) return;
    ++g_boneDiagCount;
    uint32_t bone = 0, native = 0, data = 0, transforms = 0, parents = 0;
    int32_t index = -1;
    const bool gotBone = ReadPointer(static_cast<uint64_t>(player) + 0x4DC, bone);
    ReadU32(static_cast<uint64_t>(bone) + 0x08, native);
    ReadU32(static_cast<uint64_t>(native) + 0x1C, data);
    ReadI32(static_cast<uint64_t>(native) + 0x20, index);
    ReadU32(static_cast<uint64_t>(data) + 0x18, transforms);
    ReadU32(static_cast<uint64_t>(data) + 0x1C, parents);
    Logf("BONEDIAG player=0x%X name=%s gotBone=%d bone=0x%X native=0x%X data=0x%X "
         "index=%d transforms=0x%X parents=0x%X",
         player, snapshot.name, gotBone ? 1 : 0, bone, native, data,
         index, transforms, parents);
    if (bone) {
        uint32_t words[12]{};
        if (ReadAny(bone, words, sizeof(words))) {
            Logf("BONEDIAG bone+00: %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X",
                 words[0], words[1], words[2], words[3], words[4], words[5],
                 words[6], words[7], words[8], words[9], words[10], words[11]);
        }
    if (bone) {
        uint32_t tfm = 0, object = 0, matrixManager = 0, transforms = 0, parents = 0;
        int32_t index = -1;
        ReadU32(static_cast<uint64_t>(bone) + 0x08, tfm);
        ReadU32(static_cast<uint64_t>(tfm) + 0x08, object);
        ReadU32(static_cast<uint64_t>(object) + 0x20, matrixManager);
        ReadI32(static_cast<uint64_t>(object) + 0x24, index);
        ReadU32(static_cast<uint64_t>(matrixManager) + 0x18, transforms);
        ReadU32(static_cast<uint64_t>(matrixManager) + 0x1C, parents);
        Logf("BONEDIAG-nested tfm=0x%X object=0x%X matrix=0x%X index=%d list=0x%X parents=0x%X",
             tfm, object, matrixManager, index, transforms, parents);
        if (IsUserPointer(object)) {
            uint32_t words[32]{};
            if (ReadAny(object, words, sizeof(words))) {
                for (int line = 0; line < 2; ++line) {
                    const uint32_t *w = words + line * 16;
                    Logf("BONEDIAG object+%02X: %08X %08X %08X %08X %08X %08X %08X %08X "
                         "%08X %08X %08X %08X %08X %08X %08X %08X",
                         line * 0x40, w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7],
                         w[8], w[9], w[10], w[11], w[12], w[13], w[14], w[15]);
                }
            }
            for (int offset = 0; offset < 0x100; offset += 4) {
                uint32_t candidate = 0, list = 0, indices = 0;
                if (!ReadU32(static_cast<uint64_t>(object) + offset, candidate) ||
                    !IsUserPointer(candidate))
                    continue;
                if (ReadU32(static_cast<uint64_t>(candidate) + 0x18, list) &&
                    ReadU32(static_cast<uint64_t>(candidate) + 0x1C, indices) &&
                    IsUserPointer(list) && IsUserPointer(indices))
                    Logf("BONEDIAG candidate object+0x%X -> 0x%X list=0x%X parents=0x%X",
                         offset, candidate, list, indices);
            }
        }
    }
    }
    if (native) {
        uint32_t words[12]{};
        if (ReadAny(native, words, sizeof(words))) {
            Logf("BONEDIAG native+00: %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X",
                 words[0], words[1], words[2], words[3], words[4], words[5],
                 words[6], words[7], words[8], words[9], words[10], words[11]);
        }
    }
}

int BuildPlayers(uint32_t local, const float view[16]) {
    uint32_t dictionary = 0, entries = 0, count = 0;
    if (!ReadPointer(g_game + OFF_DICTIONARY_ENTITIES, dictionary) ||
        !ReadU32(static_cast<uint64_t>(dictionary) + 0x0C, entries) ||
        !ReadU32(static_cast<uint64_t>(dictionary) + 0x10, count) ||
        entries == 0 || count == 0 || count > 1000)
        return -1;
    Vec3 localHead{};
    const bool haveLocalHead = ReadBoneWorld(local, 0x4DC, localHead);
    int output = 0;
    for (uint32_t i = 0; i < count && output < MAX_PLAYERS; ++i) {
        const uint64_t entry = static_cast<uint64_t>(entries) + 0x10 + static_cast<uint64_t>(i) * 0x10;
        int32_t hash = 0;
        uint32_t player = 0;
        if (!ReadI32(entry, hash) || hash < 0) continue;
        if (!ReadPointer(entry + 0x0C, player) || player == local) continue;
        PlayerSnapshot &p = g_scratch[output];
        memset(&p, 0, sizeof(p));
        p.address = player;
        uint8_t dead = 0;
        if (ReadAny(static_cast<uint64_t>(player) + OFF_PLAYER_IS_DEAD, &dead, 1) && dead) p.flags |= FLAG_DEAD;
        uint32_t avatar = 0, avatarInfo = 0;
        if (ReadPointer(static_cast<uint64_t>(player) + OFF_PLAYER_AVATAR_MANAGER, avatar) &&
            ReadPointer(static_cast<uint64_t>(avatar) + OFF_AVATAR_INFO, avatarInfo)) {
            uint8_t visible = 0;
            if (ReadAny(static_cast<uint64_t>(avatarInfo) + OFF_AVATAR_IS_VISIBLE, &visible, 1) && visible)
                p.flags |= FLAG_VISIBLE;
            uint32_t teamData = 0;
            if (ReadPointer(static_cast<uint64_t>(avatarInfo) + OFF_AVATAR_DATA, teamData)) {
                uint8_t team = 0;
                if (ReadAny(static_cast<uint64_t>(teamData) + OFF_AVATAR_IS_TEAM, &team, 1) && team)
                    p.flags |= FLAG_TEAMMATE;
            }
        }
        uint32_t shadow = 0;
        int32_t xpose = 0;
        if (ReadPointer(static_cast<uint64_t>(player) + OFF_PLAYER_SHADOW_BASE, shadow) &&
            ReadI32(static_cast<uint64_t>(shadow) + OFF_SHADOW_XPOSE, xpose) && xpose == 8)
            p.flags |= FLAG_KNOCKED;
        p.health = ReadHealth(player);
        ReadPlayerName(player, p.name);
        if (p.name[0]) p.flags |= FLAG_NAME_READ;
        p.weaponId = ReadWeaponId(player);
        if (p.weaponId) p.flags |= FLAG_WEAPON_READ;
        int bones = 0;
        for (int b = 0; b < MAX_BONE_POINTS; ++b) {
            if (ReadBoneWorld(player, BONE_OFFSETS[b], p.bones[b])) ++bones;
        }
        if (bones >= 2) p.flags |= FLAG_SKELETON_VALID;
        static bool boneSuccessLogged = false;
        if (bones >= 2 && !boneSuccessLogged) {
            boneSuccessLogged = true;
            Logf("BONE SUCCESS name=%s points=%d head=(%.2f, %.2f, %.2f)",
                 p.name, bones, p.bones[BONE_HEAD].x, p.bones[BONE_HEAD].y, p.bones[BONE_HEAD].z);
        }
        if (bones == 0 && (p.flags & FLAG_NAME_READ) && !(p.flags & FLAG_DEAD))
            DiagnoseBoneRead(player, p);
        if (haveLocalHead && bones) {
            const Vec3 &h = p.bones[BONE_HEAD];
            const float dx = h.x - localHead.x, dy = h.y - localHead.y, dz = h.z - localHead.z;
            p.distance = std::sqrt(dx * dx + dy * dy + dz * dz);
        }
        ++output;
    }
    return output;
}

void PublishMatch(uint32_t local, int count, int enemyCount, const float view[16]) {
    BeginWrite();
    g_shared->state = STATE_IN_MATCH;
    g_shared->pid = GetCurrentProcessId();
    g_shared->libil2cppBase = g_base;
    g_shared->gameFacade = g_gameFacade;
    g_shared->game = g_game;
    g_shared->match = g_match;
    g_shared->localPlayer = local;
    g_shared->matchStatus = 1;
    g_shared->playerCount = static_cast<uint32_t>(count);
    g_shared->enemyCount = static_cast<uint32_t>(enemyCount);
    g_currentPlayerCount = count;
    memcpy(g_shared->view, view, 16 * sizeof(float));
    if (count > 0) memcpy(g_shared->players, g_scratch, static_cast<size_t>(count) * sizeof(PlayerSnapshot));
    g_shared->heartbeatCounter = GetTickCount64();
    ++g_shared->frameCounter;
    strncpy_s(g_shared->status, "In match", _TRUNCATE);
    EndWrite();
    g_lastState = STATE_IN_MATCH;
}

struct AimSwapState {
    uint32_t target = 0;
    uint32_t original = 0;
    uint32_t head = 0;
    bool applied = false;
    bool seen = false;
};

AimSwapState g_aimSwaps[MAX_PLAYERS]{};
int g_aimSwapCount = 0;

bool RestoreAimSwap(AimSwapState &state) {
    if (!state.applied) return true;
    uint32_t current = 0;
    if (!ReadU32(static_cast<uint64_t>(state.target) + OFF_LOCKED_AIMING_COLLIDER, current))
        return false;
    if (current == state.head &&
        !WriteU32Cr3(static_cast<uint64_t>(state.target) + OFF_LOCKED_AIMING_COLLIDER,
                     state.original))
        return false;
    state = {};
    return true;
}

void RestoreAllAimSwaps() {
    const int previous = g_aimSwapCount;
    for (int i = 0; i < g_aimSwapCount;) {
        if (RestoreAimSwap(g_aimSwaps[i]))
            g_aimSwaps[i] = g_aimSwaps[--g_aimSwapCount];
        else
            ++i;
    }
    if (previous > 0 && g_aimSwapCount == 0) Logf("aimbot restored all enemy colliders");
}

void ServiceAimbotSwap() {
    const uint32_t held = g_shared ? g_shared->aim.held : 0;
    const uint64_t tick = g_shared ? g_shared->aim.requestTick : 0;
    const bool active = held != 0 && tick != 0 &&
                        GetTickCount64() - tick <= 500 &&
                        g_match != 0 && g_currentPlayerCount > 0;
    if (!active) {
        RestoreAllAimSwaps();
        return;
    }
    for (int i = 0; i < g_aimSwapCount; ++i) g_aimSwaps[i].seen = false;
    for (int i = 0; i < g_currentPlayerCount; ++i) {
        const PlayerSnapshot &p = g_scratch[i];
        if (p.flags & (FLAG_DEAD | FLAG_TEAMMATE | FLAG_KNOCKED)) continue;
        const uint32_t target = static_cast<uint32_t>(p.address);
        bool found = false;
        for (int j = 0; j < g_aimSwapCount; ++j) {
            if (g_aimSwaps[j].target == target) {
                g_aimSwaps[j].seen = true;
                found = true;
                break;
            }
        }
        if (found || g_aimSwapCount >= MAX_PLAYERS) continue;
        uint32_t head = 0, original = 0;
        if (!ReadU32(static_cast<uint64_t>(target) + OFF_HEAD_COLLIDER, head) ||
            !ReadU32(static_cast<uint64_t>(target) + OFF_LOCKED_AIMING_COLLIDER, original) ||
            head == 0)
            continue;
        AimSwapState &state = g_aimSwaps[g_aimSwapCount++];
        state = {};
        state.target = target;
        state.original = original;
        state.head = head;
        state.seen = true;
    }
    for (int i = 0; i < g_aimSwapCount;) {
        AimSwapState &state = g_aimSwaps[i];
        if (!state.seen) {
            if (RestoreAimSwap(state))
                g_aimSwaps[i] = g_aimSwaps[--g_aimSwapCount];
            else
                ++i;
            continue;
        }
        uint32_t current = 0;
        if (ReadU32(static_cast<uint64_t>(state.target) + OFF_LOCKED_AIMING_COLLIDER,
                    current) &&
            current != state.head) {
            if (WriteU32Cr3(static_cast<uint64_t>(state.target) + OFF_LOCKED_AIMING_COLLIDER,
                            state.head)) {
                if (!state.applied) {
                    state.applied = true;
                    Logf("aimbot swap ON target=0x%X old=0x%X head=0x%X",
                         state.target, state.original, state.head);
                }
            }
        }
        ++i;
    }
}

unsigned __stdcall WorkerThread(void *) {
    Trace("worker-enter");
    Logf("FFReader starting in pid %lu", GetCurrentProcessId());
    Trace("worker-after-log");
    g_mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                                   sizeof(SharedState), SHARED_NAME);
    if (!g_mapping) {
        Logf("CreateFileMapping failed: %lu", GetLastError());
        return 0;
    }
    g_shared = static_cast<SharedState *>(MapViewOfFile(g_mapping, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(SharedState)));
    if (!g_shared) {
        Logf("MapViewOfFile failed: %lu", GetLastError());
        return 0;
    }
    g_shared->magic = SHARED_MAGIC;
    g_shared->version = SHARED_VERSION;
    g_shared->sequence = 0;
    g_shared->pid = GetCurrentProcessId();
    SetStatus(STATE_STARTING, "FFReader started");

    g_vmm = GetModuleHandleW(L"BstkVMM.dll");
    if (!g_vmm) {
        SetStatus(STATE_ERROR, "BstkVMM.dll is not loaded in HD-Player.exe", 1);
        return 0;
    }
    g_pgmRead = reinterpret_cast<PGMPhysReadFn>(GetProcAddress(g_vmm, "PGMPhysRead"));
    g_pgmWrite = reinterpret_cast<PGMPhysSimpleWriteGCPhysFn>(
        GetProcAddress(g_vmm, "PGMPhysSimpleWriteGCPhys"));
    g_gcToPhys = reinterpret_cast<PGMPhysGCPtr2GCPhysFn>(GetProcAddress(g_vmm, "PGMPhysGCPtr2GCPhys"));
    g_getCpuById = reinterpret_cast<VMMGetCpuByIdFn>(GetProcAddress(g_vmm, "VMMGetCpuById"));
    if (!g_pgmRead || !g_pgmWrite || !g_gcToPhys || !g_getCpuById) {
        SetStatus(STATE_ERROR, "BstkVMM exports are missing", 2);
        return 0;
    }
    if (MH_Initialize() != MH_OK ||
        MH_CreateHook(reinterpret_cast<LPVOID>(g_pgmRead), reinterpret_cast<LPVOID>(&DetourPgmPhysRead),
                      reinterpret_cast<LPVOID *>(&g_trampolineRead)) != MH_OK ||
        MH_EnableHook(reinterpret_cast<LPVOID>(g_pgmRead)) != MH_OK) {
        SetStatus(STATE_ERROR, "Could not install the VM-read hook", 3);
        return 0;
    }
    SetStatus(STATE_WAITING_VM, "Waiting for BstkVMM to hand us the VM handle...");
    for (int i = 0; i < 3000 && g_vm.load(std::memory_order_acquire) == nullptr; ++i)
        Sleep(10);
    if (g_vm.load(std::memory_order_acquire) == nullptr) {
        SetStatus(STATE_ERROR, "Timed out waiting for PGMPhysRead (is the game running?)", 4);
        return 0;
    }
    const uint64_t pVM = reinterpret_cast<uint64_t>(g_vm.load());
    // Restore the original BstkVMM code as soon as the handle is captured.
    MH_DisableHook(reinterpret_cast<LPVOID>(g_pgmRead));
    MH_RemoveHook(reinterpret_cast<LPVOID>(g_pgmRead));
    MH_Uninitialize();
    Logf("captured pVM=0x%llX", static_cast<unsigned long long>(pVM));
    for (int i = 0; i < 16; ++i) {
        void *cpu = g_getCpuById(reinterpret_cast<void *>(pVM), i);
        if (cpu) g_cpus[g_cpuCount++] = cpu;
    }
    Logf("CPU count=%d", g_cpuCount);
    if (g_cpuCount == 0) {
        SetStatus(STATE_ERROR, "VMMGetCpuById returned no CPU", 5);
        return 0;
    }
    g_shared->pVM = pVM;
    g_shared->pVCpu = reinterpret_cast<uint64_t>(g_cpus[0]);
    g_shared->cpuCount = static_cast<uint32_t>(g_cpuCount);
    g_getGuestCr3 = reinterpret_cast<CPUMGetGuestCR3Fn>(
        GetProcAddress(g_vmm, "CPUMGetGuestCR3"));

    while (!FindGameThroughCr3()) {
        Logf("page-table scan did not find the game chain; retrying");
        Sleep(1000);
    }
    g_shared->libil2cppBase = g_base;
    g_shared->gameFacade = g_gameFacade;
    g_shared->game = g_game;
    g_shared->match = g_match;
    g_shared->cpuId = static_cast<uint32_t>(g_preferredCpu);
    Logf("game chain ready: variant=%d base=0x%llX", g_chainVariant,
         static_cast<unsigned long long>(g_base));

    for (;;) {
        ServiceAimbotSwap();
        if (!ReadGameChain()) {
            Sleep(5);
            continue;
        }
        if (g_match == 0) {
            PublishEmpty(STATE_IN_LOBBY, "Lobby - waiting for a match");
            Sleep(100);
            continue;
        }
        uint32_t local = 0, status = 0;
        if (!ReadU32(g_match + OFF_LOCAL_PLAYER, local)) {
            Sleep(5);
            continue;
        }
        if (!local) {
            uint32_t observer = 0;
            if (ReadPointer(g_match + OFF_OBSERVER, observer))
                ReadPointer(static_cast<uint64_t>(observer) + OFF_OBSERVER_PLAYER, local);
        }
        if (!ReadU32(g_match + OFF_MATCH_STATUS, status)) {
            Sleep(5);
            continue;
        }
        if (status != 1) {
            PublishEmpty(STATE_IN_LOBBY, "Lobby - waiting for a match");
            Sleep(100);
            continue;
        }
        if (!local) {
            Sleep(5);
            continue;
        }
        g_localPlayer = local;
        float view[16]{};
        if (!ReadViewAndPlayers(local, view)) {
            Sleep(5);
            continue;
        }
        const int count = BuildPlayers(local, view);
        if (count < 0) {
            Sleep(5);
            continue;
        }
        int enemies = 0;
        for (int i = 0; i < count; ++i)
            if ((g_scratch[i].flags & FLAG_TEAMMATE) == 0) ++enemies;
        PublishMatch(local, count, enemies, view);
        memset(g_pageCache, 0, sizeof(g_pageCache));
        Sleep(35);
    }
}

} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_hModule = module;
        BuildLogPath(module);
        Trace("dllmain-enter");
        DisableThreadLibraryCalls(module);
        uintptr_t thread = _beginthreadex(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
        if (thread) CloseHandle(reinterpret_cast<HANDLE>(thread));
    }
    return TRUE;
}
