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
        shared.SetStatus(ffx::STATE_ERROR, "BstkVMM.dll is not loaded in HD-Player.exe", 1);
        break;
    case reader::MemoryInitError::ExportsMissing:
        shared.SetStatus(ffx::STATE_ERROR, "BstkVMM exports are missing", 2);
        break;
    case reader::MemoryInitError::HookFailed:
        shared.SetStatus(ffx::STATE_ERROR, "Could not install the VM-read hook", 3);
        break;
    case reader::MemoryInitError::VmTimeout:
        shared.SetStatus(ffx::STATE_ERROR, "Timed out waiting for PGMPhysRead (is the game running?)", 4);
        break;
    case reader::MemoryInitError::NoCpus:
        shared.SetStatus(ffx::STATE_ERROR, "VMMGetCpuById returned no CPU", 5);
        break;
    default:
        break;
    }
}

}

namespace reader {

unsigned __stdcall WorkerThread(void*) {
    Logf("FFReader starting in pid %lu", GetCurrentProcessId());
    SharedWriter shared;
    if (!shared.Create()) return 0;

    GuestMemory memory;
    const MemoryInitError exportResult = memory.LoadExports();
    if (exportResult != MemoryInitError::None) {
        ReportMemoryError(shared, exportResult);
        return 0;
    }

    shared.SetStatus(ffx::STATE_WAITING_VM, "Waiting for BstkVMM to hand us the VM handle...");
    const MemoryInitError captureResult = memory.CaptureVm();
    if (captureResult != MemoryInitError::None) {
        ReportMemoryError(shared, captureResult);
        return 0;
    }
    if (!memory.CollectCpus()) {
        ReportMemoryError(shared, MemoryInitError::NoCpus);
        return 0;
    }

    shared.SetVmInfo(memory.vmHandle(), memory.firstCpuHandle(), static_cast<uint32_t>(memory.cpuCount()));
    Logf("captured pVM=0x%llX", static_cast<unsigned long long>(memory.vmHandle()));

    GameReader game(memory);
    for (;;) {
        shared.SetStatus(ffx::STATE_SCANNING, "Walking the game's page tables for libil2cpp.so...");
        if (game.FindGame()) break;
        Logf("page-table scan did not find the game chain; retrying");
        Sleep(1000);
    }
    shared.SetGameInfo(game.addresses(), static_cast<uint32_t>(memory.preferredCpu()));
    Logf("game chain ready: variant=%d base=0x%llX",
         game.addresses().chainVariant, static_cast<unsigned long long>(game.addresses().base));

    ffx::PlayerSnapshot players[ffx::MAX_PLAYERS]{};
    int playerCount = 0;
    Aimbot aimbot(memory);

    for (;;) {
        aimbot.Service(*shared.data(), game.matchAddress(), players, playerCount);
        if (!game.ReadChain()) {
            Sleep(5);
            continue;
        }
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
            Sleep(5);
            continue;
        }

        float view[16]{};
        if (!game.ReadView(local, view)) {
            Sleep(5);
            continue;
        }
        const int count = game.BuildPlayers(local, players);
        if (count < 0) {
            Sleep(5);
            continue;
        }
        playerCount = count;
        int enemies = 0;
        for (int i = 0; i < count; ++i)
            if ((players[i].flags & ffx::FLAG_TEAMMATE) == 0) ++enemies;
        shared.PublishMatch(local, count, enemies, view, players, game.addresses());
        memory.ClearPageCache();
        Sleep(35);
    }
}

}
