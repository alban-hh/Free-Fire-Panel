#include "game.h"
#include "overlay.h"
#include "shared.h"

#include <Windows.h>

#include <chrono>
#include <string>
#include <thread>

namespace {
HMODULE g_module = nullptr;
shared::Bridge* g_bridge = nullptr;
HANDLE g_mapping = nullptr;

void Log(const std::string& message) {
    char temp[MAX_PATH]{};
    if (!GetTempPathA(MAX_PATH, temp)) return;
    const std::string path = std::string(temp) + "MsiEsp_debug.log";
    HANDLE file = CreateFileA(path.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    const std::string line = message + "\r\n";
    DWORD written = 0;
    WriteFile(file, line.data(), static_cast<DWORD>(line.size()), &written, nullptr);
    CloseHandle(file);
}

int ExceptionFilter(unsigned int code) {
    char buffer[64]{};
    wsprintfA(buffer, "Worker SEH exception: 0x%08lX", code);
    Log(buffer);
    return EXCEPTION_EXECUTE_HANDLER;
}

void Cleanup() {
    if (g_bridge) UnmapViewOfFile(g_bridge);
    if (g_mapping) CloseHandle(g_mapping);
    g_bridge = nullptr;
    g_mapping = nullptr;
}

struct BridgeGuard { ~BridgeGuard() { Cleanup(); } };

void Worker() {
    BridgeGuard guard;
    Log("Worker started");
    g_mapping = OpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, shared::kBridgeName);
    if (!g_mapping) return;
    g_bridge = static_cast<shared::Bridge*>(MapViewOfFile(g_mapping, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(shared::Bridge)));
    if (!g_bridge || g_bridge->magic != shared::kMagic || g_bridge->version != shared::kVersion ||
        g_bridge->profile != shared::kProfileNormal32) return;

    g_bridge->stage = shared::stageWaitingForVm;
    Log("Bridge valid; initializing VM reader");

    VmMemory memory;
    std::string error;
    if (!memory.Initialize(error)) {
        g_bridge->stage = shared::stageError;
        Log("VM initialization failed: " + error);
        return;
    }
    Log("VM reader initialized with " + std::to_string(memory.cpuCount()) + " CPUs");
    const std::uint32_t moduleBase = static_cast<std::uint32_t>(g_bridge->il2cppBase);
    if (!memory.BindToModule(moduleBase, error)) {
        g_bridge->stage = shared::stageError;
        Log("libil2cpp validation failed: " + error);
        return;
    }
    Log("libil2cpp ELF validated; entering ESP loop");
    g_bridge->readerReady = 1;
    g_bridge->stage = shared::stageReaderReady;

    Overlay overlay;
    if (!overlay.Create()) {
        g_bridge->stage = shared::stageError;
        Log("Overlay creation failed");
        return;
    }
    Log("Overlay created");

    GameReader reader(memory, moduleBase);
    auto nextRead = std::chrono::steady_clock::now();
    bool loggedFirstRead = false;
    while (!g_bridge->exitRequested) {
        overlay.ProcessMessages();
        if (GetTickCount64() - g_bridge->heartbeatMs > 3000) break;

        if (!g_bridge->espEnabled) {
            overlay.Clear();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }

        const auto now = std::chrono::steady_clock::now();
        if (now >= nextRead) {
            GameSnapshot snapshot;
            if (!loggedFirstRead) Log("First game snapshot started");
            if (reader.ReadSnapshot(snapshot)) {
                g_bridge->stage = shared::stageReading;
                g_bridge->playersRead = static_cast<std::uint32_t>(snapshot.players.size());
                overlay.Render(snapshot, *g_bridge);
            } else {
                g_bridge->playersRead = 0;
                overlay.Clear();
            }
            if (!loggedFirstRead) {
                Log("First game snapshot completed");
                loggedFirstRead = true;
            }
            nextRead = now + std::chrono::milliseconds(33);
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(3));
        }
    }
    overlay.Clear();
    memory.Shutdown();
    Log("Worker stopped cleanly");
}

} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        DisableThreadLibraryCalls(module);
        if (HANDLE thread = CreateThread(nullptr, 0,
            [](LPVOID) -> DWORD {
                __try { Worker(); }
                __except (ExceptionFilter(GetExceptionCode())) {}
                FreeLibraryAndExitThread(g_module, 0);
            }, nullptr, 0, nullptr)) CloseHandle(thread);
    } else if (reason == DLL_PROCESS_DETACH) {
        Cleanup();
    }
    return TRUE;
}
