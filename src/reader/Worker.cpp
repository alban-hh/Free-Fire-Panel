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

    for (;;) {
        shared.SetStatus(ffx::STATE_WAITING_VM, "Waiting for BstkVMM to hand us the VM handle...");
        const MemoryInitError result = memory.CaptureVm();
        if (result != MemoryInitError::None) {
            ReportMemoryError(shared, result);
            Sleep(1500);
            continue;
        }
        if (!memory.CollectCpus()) {
            ReportMemoryError(shared, MemoryInitError::NoCpus);
            Sleep(500);
            continue;
        }
        break;
    }

    shared.SetVmInfo(memory.vmHandle(), memory.firstCpuHandle(), static_cast<uint32_t>(memory.cpuCount()));
    Logf("captured pVM=0x%llX", static_cast<unsigned long long>(memory.vmHandle()));

    GameReader game(memory);
    auto scanForGame = [&]() {
        shared.SetStatus(ffx::STATE_SCANNING, "Walking the game's page tables for libil2cpp.so...");
        for (;;) {
            memory.BeginFrame();
            if (game.FindGame()) {
                shared.SetGameInfo(game.addresses(), static_cast<uint32_t>(memory.preferredCpu()));
                return;
            }
            Logf("page-table scan did not find the game chain; retrying");
            shared.TouchHeartbeat();
            Sleep(250);
        }
    };
    scanForGame();
    Logf("game chain ready: variant=%d base=0x%llX",
         game.addresses().chainVariant, static_cast<unsigned long long>(game.addresses().base));

    ffx::PlayerSnapshot players[ffx::MAX_PLAYERS]{};
    int playerCount = 0;
    int chainFailures = 0;
    Aimbot aimbot(memory);
    uint64_t lastKeepAlive = 0;

    for (;;) {
        const uint64_t frameStart = GetTickCount64();
        auto keepAlive = [&]() {
            if (frameStart - lastKeepAlive >= 150) {
                lastKeepAlive = frameStart;
                shared.TouchHeartbeat();
            }
        };

        memory.BeginFrame();
        aimbot.Service(*shared.data(), game.matchAddress(), players, playerCount);
        if (!game.ReadChain()) {
            keepAlive();
            if (++chainFailures >= 300) {
                aimbot.Reset();
                playerCount = 0;
                scanForGame();
                chainFailures = 0;
            }
            Sleep(5);
            continue;
        }
        chainFailures = 0;

        if (game.matchAddress() == 0) {
            playerCount = 0;
            shared.PublishEmpty(ffx::STATE_IN_LOBBY, "Lobby - waiting for a match", game.addresses());
            Sleep(100);
            continue;
        }

        uint32_t local = 0;
        const MatchPlayerResult playerResult = game.ReadMatchPlayer(local);
        if (playerResult == MatchPlayerResult::Lobby) {
            playerCount = 0;
            shared.PublishEmpty(ffx::STATE_IN_LOBBY, "Lobby - waiting for a match", game.addresses());
            Sleep(100);
            continue;
        }
        if (playerResult != MatchPlayerResult::Ready) {
            keepAlive();
            Sleep(5);
            continue;
        }

        float view[16]{};
        if (!game.ReadView(local, view)) {
            keepAlive();
            Sleep(5);
            continue;
        }
        const int count = game.BuildPlayers(local, view, static_cast<int>(shared.data()->maxDistance), players);
        if (count < 0) {
            keepAlive();
            Sleep(5);
            continue;
        }
        playerCount = count;
        int enemies = 0;
        for (int i = 0; i < count; ++i)
            if ((players[i].flags & ffx::FLAG_TEAMMATE) == 0) ++enemies;
        shared.PublishMatch(local, count, enemies, view, players, game.addresses());

        const uint64_t elapsed = GetTickCount64() - frameStart;
        if (elapsed < 16) Sleep(static_cast<DWORD>(16 - elapsed));
        else SwitchToThread();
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
