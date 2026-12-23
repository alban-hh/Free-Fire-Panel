#include <windows.h>
#include <process.h>
#include "Log.h"
#include "Worker.h"

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        reader::InitLog(module);
        DisableThreadLibraryCalls(module);
        const uintptr_t thread = _beginthreadex(nullptr, 0, reader::WorkerThread, nullptr, 0, nullptr);
        if (thread) CloseHandle(reinterpret_cast<HANDLE>(thread));
    }
    return TRUE;
}
