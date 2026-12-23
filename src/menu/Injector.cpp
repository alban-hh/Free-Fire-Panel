#include "Injector.h"

#include <psapi.h>
#include <tlhelp32.h>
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

namespace {

bool InjectViaSvchostBridge(const wchar_t* bridgePath) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;

    const size_t bridgeBytes = (std::wcslen(bridgePath) + 1) * sizeof(wchar_t);
    HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
    auto loadLibrary = reinterpret_cast<LPTHREAD_START_ROUTINE>(
        GetProcAddress(kernel32, "LoadLibraryW"));

    bool launched = false;
    PROCESSENTRY32W pe{sizeof(pe)};
    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, L"svchost.exe") != 0) continue;
            HANDLE h = OpenProcess(PROCESS_CREATE_THREAD | PROCESS_VM_OPERATION | PROCESS_VM_WRITE |
                                   PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, pe.th32ProcessID);
            if (!h) continue;

            void* testMem = VirtualAllocEx(h, nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            if (!testMem) {
                CloseHandle(h);
                continue;
            }
            VirtualFreeEx(h, testMem, 0, MEM_RELEASE);

            void* remotePath = VirtualAllocEx(h, nullptr, bridgeBytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            if (remotePath) {
                if (WriteProcessMemory(h, remotePath, bridgePath, bridgeBytes, nullptr)) {
                    HANDLE thread = CreateRemoteThread(h, nullptr, 0, loadLibrary, remotePath, 0, nullptr);
                    if (thread) {
                        WaitForSingleObject(thread, 10000);
                        DWORD exitCode = 0;
                        GetExitCodeThread(thread, &exitCode);
                        launched = exitCode != 0;
                        CloseHandle(thread);
                    }
                }
                VirtualFreeEx(h, remotePath, 0, MEM_RELEASE);
            }
            CloseHandle(h);
            if (launched) break;
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return launched;
}

bool EnableDebugPrivilege() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token))
        return false;
    LUID luid{};
    bool ok = LookupPrivilegeValueW(nullptr, L"SeDebugPrivilege", &luid) != 0;
    if (ok) {
        TOKEN_PRIVILEGES tp{};
        tp.PrivilegeCount = 1;
        tp.Privileges[0].Luid = luid;
        tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
        ok = AdjustTokenPrivileges(token, FALSE, &tp, sizeof(tp), nullptr, nullptr) != 0 &&
             GetLastError() == ERROR_SUCCESS;
    }
    CloseHandle(token);
    return ok;
}

}

namespace menu {

bool InjectLibrary(DWORD processId, const wchar_t* dllPath, DWORD& errorCode, int& stage) {
    errorCode = 0;
    stage = 0;
    if (!dllPath || !dllPath[0] || GetFileAttributesW(dllPath) == INVALID_FILE_ATTRIBUTES) {
        stage = 0;
        errorCode = ERROR_FILE_NOT_FOUND;
        return false;
    }
    EnableDebugPrivilege();
    HANDLE process = OpenProcess(PROCESS_CREATE_THREAD | PROCESS_VM_OPERATION | PROCESS_VM_WRITE |
                                 PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, processId);
    if (!process) {
        stage = 1;
        errorCode = GetLastError();
        wchar_t bridgePath[MAX_PATH]{};
        wcsncpy_s(bridgePath, dllPath, _TRUNCATE);
        if (wchar_t* slash = wcsrchr(bridgePath, L'\\')) {
            slash[1] = L'\0';
            wcsncat_s(bridgePath, L"FFBridge.dll", _TRUNCATE);
            if (GetFileAttributesW(bridgePath) != INVALID_FILE_ATTRIBUTES &&
                InjectViaSvchostBridge(bridgePath)) {
                return true;
            }
        }
        return false;
    }

    bool ok = false;
    const size_t pathBytes = (std::wcslen(dllPath) + 1) * sizeof(wchar_t);
    void* remotePath = VirtualAllocEx(process, nullptr, pathBytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remotePath) {
        stage = 2;
        errorCode = GetLastError();
    } else {
        uintptr_t remoteKernel32 = 0;
        HMODULE localKernel32 = GetModuleHandleW(L"kernel32.dll");
        if (!WriteProcessMemory(process, remotePath, dllPath, pathBytes, nullptr)) {
            stage = 3;
            errorCode = GetLastError();
        } else if (!localKernel32 || !FindModuleBase(process, L"KERNEL32.DLL", remoteKernel32)) {
            stage = 4;
            errorCode = GetLastError();
            if (!errorCode) errorCode = ERROR_MOD_NOT_FOUND;
        } else {
            const uintptr_t localBase = reinterpret_cast<uintptr_t>(localKernel32);
            const uintptr_t loadLibrary = reinterpret_cast<uintptr_t>(
                GetProcAddress(localKernel32, "LoadLibraryW"));
            const auto remoteLoadLibrary = reinterpret_cast<LPTHREAD_START_ROUTINE>(
                remoteKernel32 + (loadLibrary - localBase));
            HANDLE thread = CreateRemoteThread(process, nullptr, 0, remoteLoadLibrary, remotePath, 0, nullptr);
            if (!thread) {
                stage = 5;
                errorCode = GetLastError();
            } else {
                WaitForSingleObject(thread, 10000);
                DWORD exitCode = 0;
                GetExitCodeThread(thread, &exitCode);
                ok = exitCode != 0 && exitCode != STILL_ACTIVE;
                if (!ok) {
                    stage = 6;
                    errorCode = ERROR_DLL_INIT_FAILED;
                }
                CloseHandle(thread);
            }
        }
    }
    if (remotePath) VirtualFreeEx(process, remotePath, 0, MEM_RELEASE);
    CloseHandle(process);

    if (!ok) {
        wchar_t bridgePath[MAX_PATH]{};
        wcsncpy_s(bridgePath, dllPath, _TRUNCATE);
        if (wchar_t* slash = wcsrchr(bridgePath, L'\\')) {
            slash[1] = L'\0';
            wcsncat_s(bridgePath, L"FFBridge.dll", _TRUNCATE);
            if (GetFileAttributesW(bridgePath) != INVALID_FILE_ATTRIBUTES &&
                InjectViaSvchostBridge(bridgePath)) {
                return true;
            }
        }
    }
    return ok;
}

}
