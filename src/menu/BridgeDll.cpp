#include <windows.h>
#include <tlhelp32.h>
#include <process.h>
#include <cwchar>

static HMODULE g_module = nullptr;

static DWORD FindPlayerPid() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W pe{sizeof(pe)};
    DWORD pid = 0;
    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, L"HD-Player.exe") == 0) {
                pid = pe.th32ProcessID;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return pid;
}

static DWORD WINAPI BridgeWorker(LPVOID) {
    wchar_t readerPath[MAX_PATH]{};
    if (GetModuleFileNameW(g_module, readerPath, MAX_PATH)) {
        if (wchar_t* slash = wcsrchr(readerPath, L'\\')) {
            slash[1] = L'\0';
            wcsncat_s(readerPath, L"FFReader.dll", _TRUNCATE);
        }
    }

    const DWORD targetPid = FindPlayerPid();
    if (targetPid && readerPath[0]) {
        HANDLE process = OpenProcess(PROCESS_CREATE_THREAD | PROCESS_VM_OPERATION | PROCESS_VM_WRITE |
                                     PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, targetPid);
        if (process) {
            const size_t bytes = (wcslen(readerPath) + 1) * sizeof(wchar_t);
            void* remotePath = VirtualAllocEx(process, nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            if (remotePath) {
                HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
                if (WriteProcessMemory(process, remotePath, readerPath, bytes, nullptr) && kernel32) {
                    HANDLE thread = CreateRemoteThread(
                        process, nullptr, 0,
                        reinterpret_cast<LPTHREAD_START_ROUTINE>(GetProcAddress(kernel32, "LoadLibraryW")),
                        remotePath, 0, nullptr);
                    if (thread) {
                        WaitForSingleObject(thread, 10000);
                        CloseHandle(thread);
                    }
                }
                VirtualFreeEx(process, remotePath, 0, MEM_RELEASE);
            }
            CloseHandle(process);
        }
    }

    FreeLibraryAndExitThread(g_module, 0);
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        DisableThreadLibraryCalls(module);
        HANDLE thread = CreateThread(nullptr, 0, BridgeWorker, nullptr, 0, nullptr);
        if (thread) CloseHandle(thread);
    }
    return TRUE;
}
