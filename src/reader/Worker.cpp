#include "Worker.h"
#include "Aimbot.h"
#include "GameReader.h"
#include "Log.h"
#include "Memory.h"
#include "Offsets.h"
#include "SharedWriter.h"

#include <windows.h>
#include <process.h>

namespace {

void ReportMemoryError(reader::SharedWriter& shared, reader::MemoryInitError error) {
    switch (error) {
    case reader::MemoryInitError::VmmModuleMissing:
        shared.SetStatus(ffx::STATE_ERROR, "Waiting for BstkVMM.dll in HD-Player.exe...", 1);
        break;
    case reader::MemoryInitError::ExportsMissing:
        shared.SetStatus(ffx::STATE_ERROR, "Waiting for BstkVMM exports...", 2);
        break;
    case reader::MemoryInitError::HookFailed:
        shared.SetStatus(ffx::STATE_ERROR, "Could not install VM-read hook; retrying...", 3);
        break;
    case reader::MemoryInitError::VmTimeout:
        shared.SetStatus(ffx::STATE_ERROR, "Timed out waiting for PGMPhysRead; retrying...", 4);
        break;
    case reader::MemoryInitError::NoCpus:
        shared.SetStatus(ffx::STATE_ERROR, "Waiting for VM CPUs...", 5);
        break;
    default:
        break;
    }
}

}

namespace reader {
namespace {

unsigned __stdcall RunWorkerBody() {
    Logf("FFReader starting in pid %lu", GetCurrentProcessId());
    SharedWriter shared;
    if (!shared.Create()) return 0;

    GuestMemory memory;
    for (;;) {
        const MemoryInitError result = memory.LoadExports();
        if (result == MemoryInitError::None) break;
        ReportMemoryError(shared, result);
        Sleep(500);
    }

    GameReader game(memory);
    Aimbot aimbot(memory);
    ffx::PlayerSnapshot players[ffx::MAX_PLAYERS]{};

    bool recaptureVm = true;
    for (;;) {
        if (recaptureVm) {
            for (;;) {
                memory.ResetVm();
                shared.SetStatus(ffx::STATE_WAITING_VM, "Waiting for BstkVMM to hand us the VM handle...");
                const MemoryInitError result = memory.CaptureVm();
                if (result == MemoryInitError::None && memory.CollectCpus()) break;
                ReportMemoryError(shared, result == MemoryInitError::None ? MemoryInitError::NoCpus : result);
                Sleep(1500);
            }
            shared.SetVmInfo(memory.vmHandle(), memory.firstCpuHandle(), static_cast<uint32_t>(memory.cpuCount()));
            Logf("captured pVM=0x%llX", static_cast<unsigned long long>(memory.vmHandle()));
        }

        while (!memory.IsVmReady()) {
            aimbot.Reset();
            shared.SetStatus(ffx::STATE_WAITING_VM, "VM is not running - waiting for emulator...");
            Sleep(500);
        }

        bool found = false;
        while (memory.IsVmReady()) {
            memory.BeginFrame();
            shared.SetStatus(ffx::STATE_SCANNING, "Walking the game's page tables for libil2cpp.so...");
            if (game.FindGame()) {
                found = true;
                break;
            }
            Logf("page-table scan did not find the game chain; retrying");
            shared.TouchHeartbeat();
            Sleep(500);
        }
        if (!found) {
            recaptureVm = true;
            continue;
        }

        shared.SetGameInfo(game.addresses(), static_cast<uint32_t>(memory.preferredCpu()));
        Logf("game chain ready: variant=%d base=0x%llX",
             game.addresses().chainVariant, static_cast<unsigned long long>(game.addresses().base));

        int playerCount = 0;
        int chainFailures = 0;
        int dataFailures = 0;
        bool vmLost = false;
        bool rescanGame = false;
        uint64_t lastKeepAlive = 0;

        while (!vmLost && !rescanGame) {
            const uint64_t frameStart = GetTickCount64();
            auto keepAlive = [&]() {
                if (GetTickCount64() - lastKeepAlive >= 150) {
                    lastKeepAlive = GetTickCount64();
                    shared.TouchHeartbeat();
                }
            };
            auto pauseMatch = [&](uint32_t state, const char* text, int sleepMs) {
                playerCount = 0;
                aimbot.Reset();
                shared.PublishEmpty(state, text, game.addresses());
                if (sleepMs > 0) Sleep(sleepMs);
            };

            memory.BeginFrame();
            if (!memory.IsVmReady()) {
                playerCount = 0;
                aimbot.Reset();
                shared.PublishEmpty(ffx::STATE_WAITING_VM, "VM stopped - reader paused", game.addresses());
                vmLost = true;
                break;
            }

            if (!game.ReadChain()) {
                ++chainFailures;
                if (chainFailures % 30 == 0) memory.ClearPageCache();
                if (chainFailures >= 200) {
                    shared.PublishEmpty(ffx::STATE_SCANNING, "Game closed or reloading - rescanning...",
                                        game.addresses());
                    game.InvalidateChain();
                    rescanGame = true;
                    break;
                }
                keepAlive();
                if (chainFailures >= 40) pauseMatch(ffx::STATE_SCANNING, "Reconnecting to game...", 20);
                else Sleep(4);
                continue;
            }
            chainFailures = 0;

            if (game.matchAddress() == 0) {
                dataFailures = 0;
                pauseMatch(ffx::STATE_IN_LOBBY, "Lobby - waiting for a match", 100);
                continue;
            }

            uint32_t local = 0;
            const MatchPlayerResult playerResult = game.ReadMatchPlayer(local);
            if (playerResult == MatchPlayerResult::Lobby) {
                dataFailures = 0;
                pauseMatch(ffx::STATE_IN_LOBBY, "Lobby - waiting for a match", 100);
                continue;
            }
            if (playerResult != MatchPlayerResult::Ready) {
                ++dataFailures;
                if (dataFailures >= 600) { game.InvalidateChain(); rescanGame = true; break; }
                keepAlive();
                if (dataFailures >= 40) pauseMatch(ffx::STATE_IN_LOBBY, "Match loading - waiting...", 25);
                else Sleep(5);
                continue;
            }

            float view[16]{};
            if (!game.ReadView(local, view)) {
                ++dataFailures;
                if (dataFailures >= 600) { game.InvalidateChain(); rescanGame = true; break; }
                keepAlive();
                if (dataFailures >= 40) pauseMatch(ffx::STATE_IN_LOBBY, "Waiting for match camera...", 25);
                else Sleep(4);
                continue;
            }

            const int count = game.BuildPlayers(local, view, static_cast<int>(shared.data()->maxDistance), players);
            if (count < 0) {
                ++dataFailures;
                if (dataFailures >= 600) { game.InvalidateChain(); rescanGame = true; break; }
                keepAlive();
                if (dataFailures >= 40) pauseMatch(ffx::STATE_IN_LOBBY, "Match data loading...", 25);
                else Sleep(5);
                continue;
            }

            dataFailures = 0;
            playerCount = count;
            aimbot.Service(*shared.data(), game.matchAddress(), players, playerCount);

            int enemies = 0;
            for (int i = 0; i < count; ++i)
                if ((players[i].flags & ffx::FLAG_TEAMMATE) == 0 &&
                    (players[i].flags & ffx::FLAG_DEAD) == 0) ++enemies;
            shared.PublishMatch(local, count, enemies, view, players, game.addresses());

            const uint64_t elapsed = GetTickCount64() - frameStart;
            if (elapsed < 16) Sleep(static_cast<DWORD>(16 - elapsed));
            else SwitchToThread();
        }

        aimbot.Reset();
        playerCount = 0;
        recaptureVm = vmLost;
        if (!vmLost) memory.ClearPageCache();
        if (rescanGame || vmLost)
            shared.PublishEmpty(vmLost ? ffx::STATE_WAITING_VM : ffx::STATE_SCANNING,
                                vmLost ? "VM not running - waiting..." : "Game reloading - scanning...",
                                game.addresses());
    }
}

}

unsigned __stdcall WorkerThread(void*) {
    for (;;) {
        try {
            return RunWorkerBody();
        } catch (...) {
            Logf("worker exception caught; retrying without unloading host");
            Sleep(5000);
        }
    }
}

}
