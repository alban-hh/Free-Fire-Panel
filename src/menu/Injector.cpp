#include "Injector.h"

#include <psapi.h>
#include <cwchar>

namespace {

bool FindModuleBase(HANDLE process, const wchar_t* moduleName, uintptr_t& base) {
    HMODULE modules[2048]{};
    DWORD needed = 0;
    if (!EnumProcessModulesEx(process, modules, sizeof(modules), &needed, LIST_MODULES_ALL))
        return false;
    const DWORD count = needed / sizeof(HMODULE);
    for (DWORD i = 0; i < count; ++i) {
        wchar_t name[260]{};
        if (GetModuleBaseNameW(process, modules[i], name, 260) &&
            _wcsicmp(name, moduleName) == 0) {
            base = reinterpret_cast<uintptr_t>(modules[i]);
            return true;
        }
    }
    return false;
}

}

namespace menu {

bool InjectLibrary(DWORD processId, const wchar_t* dllPath) {
    if (!dllPath || !dllPath[0] || GetFileAttributesW(dllPath) == INVALID_FILE_ATTRIBUTES)
        return false;
    HANDLE process = OpenProcess(PROCESS_CREATE_THREAD | PROCESS_VM_OPERATION | PROCESS_VM_WRITE |
                                 PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, processId);
    if (!process) return false;

    bool ok = false;
    const size_t pathBytes = (std::wcslen(dllPath) + 1) * sizeof(wchar_t);
    void* remotePath = VirtualAllocEx(process, nullptr, pathBytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (remotePath) {
        uintptr_t remoteKernel32 = 0;
        HMODULE localKernel32 = GetModuleHandleW(L"kernel32.dll");
        if (WriteProcessMemory(process, remotePath, dllPath, pathBytes, nullptr) &&
            localKernel32 && FindModuleBase(process, L"KERNEL32.DLL", remoteKernel32)) {
            const uintptr_t localBase = reinterpret_cast<uintptr_t>(localKernel32);
            const uintptr_t loadLibrary = reinterpret_cast<uintptr_t>(
                GetProcAddress(localKernel32, "LoadLibraryW"));
            const auto remoteLoadLibrary = reinterpret_cast<LPTHREAD_START_ROUTINE>(
                remoteKernel32 + (loadLibrary - localBase));
            HANDLE thread = CreateRemoteThread(process, nullptr, 0, remoteLoadLibrary, remotePath, 0, nullptr);
            if (thread) {
                WaitForSingleObject(thread, 5000);
                DWORD exitCode = 0;
                GetExitCodeThread(thread, &exitCode);
                ok = exitCode != 0;
                CloseHandle(thread);
            }
        }
        VirtualFreeEx(process, remotePath, 0, MEM_RELEASE);
    }
    CloseHandle(process);
    return ok;
}

}
