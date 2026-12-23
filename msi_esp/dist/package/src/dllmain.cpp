#include "game.h"
#include "overlay.h"
#include "shared.h"

#include <Windows.h>

#include <chrono>
#include <string>
#include <thread>

namespace {
shared::Bridge* g_bridge = nullptr;
HANDLE g_mapping = nullptr;

void Cleanup() {
    if (g_bridge) UnmapViewOfFile(g_bridge);
    if (g_mapping) CloseHandle(g_mapping);
    g_bridge = nullptr;
    g_mapping = nullptr;
}

struct BridgeGuard { ~BridgeGuard() { Cleanup(); } };

void Worker() {
    BridgeGuard guard;
    g_mapping = OpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, shared::kBridgeName);
    if (!g_mapping) return;
    g_bridge = static_cast<shared::Bridge*>(MapViewOfFile(g_mapping, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(shared::Bridge)));
    if (!g_bridge || g_bridge->magic != shared::kMagic || g_bridge->version != shared::kVersion ||
        g_bridge->profile != shared::kProfileNormal32) return;

    g_bridge->stage = shared::stageWaitingForVm;
    Overlay overlay;
    if (!overlay.Create()) {
        g_bridge->stage = shared::stageError;
        return;
    }

    VmMemory memory;
    std::string error;
    if (!memory.Initialize(error)) {
        g_bridge->stage = shared::stageError;
        return;
    }
    g_bridge->readerReady = 1;
    g_bridge->stage = shared::stageReaderReady;

    GameReader reader(memory, static_cast<std::uint32_t>(g_bridge->il2cppBase));
    auto nextRead = std::chrono::steady_clock::now();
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
            if (reader.ReadSnapshot(snapshot)) {
                g_bridge->stage = shared::stageReading;
                g_bridge->playersRead = static_cast<std::uint32_t>(snapshot.players.size());
                overlay.Render(snapshot, *g_bridge);
            } else {
                g_bridge->playersRead = 0;
                overlay.Clear();
            }
            nextRead = now + std::chrono::milliseconds(33);
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(3));
        }
    }
    overlay.Clear();
    memory.Shutdown();
}

} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        if (HANDLE thread = CreateThread(nullptr, 0,
            [](LPVOID) -> DWORD { Worker(); return 0; }, nullptr, 0, nullptr)) CloseHandle(thread);
    } else if (reason == DLL_PROCESS_DETACH) {
        Cleanup();
    }
    return TRUE;
}
