#include "SharedWriter.h"
#include "Log.h"

#include <algorithm>
#include <cstring>

namespace reader {

SharedWriter::~SharedWriter() {
    if (view_) UnmapViewOfFile(view_);
    if (mapping_) CloseHandle(mapping_);
}

bool SharedWriter::Create() {
    mapping_ = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE,
                                  0, sizeof(ffx::SharedState), ffx::SHARED_NAME);
    if (!mapping_) {
        Logf("CreateFileMapping failed: %lu", GetLastError());
        return false;
    }
    view_ = static_cast<ffx::SharedState*>(
        MapViewOfFile(mapping_, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(ffx::SharedState)));
    if (!view_) {
        Logf("MapViewOfFile failed: %lu", GetLastError());
        CloseHandle(mapping_);
        mapping_ = nullptr;
        return false;
    }
    std::memset(view_, 0, sizeof(ffx::SharedState));
    view_->magic = ffx::SHARED_MAGIC;
    view_->version = ffx::SHARED_VERSION;
    view_->pid = GetCurrentProcessId();
    view_->maxDistance = 350;
    SetStatus(ffx::STATE_STARTING, "FFReader started");
    return true;
}

void SharedWriter::BeginWrite() {
    InterlockedIncrement(reinterpret_cast<volatile LONG*>(&view_->sequence));
}

void SharedWriter::EndWrite() {
    InterlockedIncrement(reinterpret_cast<volatile LONG*>(&view_->sequence));
}

void SharedWriter::SetStatus(uint32_t state, const char* text, uint32_t error) {
    if (!view_) return;
    BeginWrite();
    view_->state = state;
    view_->errorCode = error;
    view_->pid = GetCurrentProcessId();
    strncpy_s(view_->status, text, _TRUNCATE);
    view_->heartbeatCounter = GetTickCount64();
    EndWrite();
    if (state != lastState_) Logf("state=%u error=%u: %s", state, error, text);
    lastState_ = state;
}

void SharedWriter::TouchHeartbeat() {
    if (!view_) return;
    BeginWrite();
    view_->heartbeatCounter = GetTickCount64();
    EndWrite();
}

void SharedWriter::SetVmInfo(uint64_t pVM, uint64_t pVCpu, uint32_t cpuCount) {
    BeginWrite();
    view_->pVM = pVM;
    view_->pVCpu = pVCpu;
    view_->cpuCount = cpuCount;
    EndWrite();
}

void SharedWriter::SetGameInfo(const GameAddresses& addresses, uint32_t cpuId) {
    BeginWrite();
    view_->libil2cppBase = addresses.base;
    view_->gameFacade = addresses.gameFacade;
    view_->game = addresses.game;
    view_->match = addresses.match;
    view_->cpuId = cpuId;
    EndWrite();
}

void SharedWriter::PublishEmpty(uint32_t state, const char* status, const GameAddresses& addresses) {
    BeginWrite();
    view_->state = state;
    view_->errorCode = 0;
    view_->pid = GetCurrentProcessId();
    view_->libil2cppBase = addresses.base;
    view_->gameFacade = addresses.gameFacade;
    view_->game = addresses.game;
    view_->match = addresses.match;
    view_->localPlayer = 0;
    view_->matchStatus = 0;
    view_->playerCount = 0;
    view_->enemyCount = 0;
    view_->heartbeatCounter = GetTickCount64();
    strncpy_s(view_->status, status, _TRUNCATE);
    EndWrite();
    if (state != lastState_) Logf("publish state=%u: %s", state, status);
    lastState_ = state;
}

void SharedWriter::PublishMatch(uint32_t local, int count, int enemyCount, const float view[16],
                                const ffx::PlayerSnapshot* players, const GameAddresses& addresses) {
    const int safeCount = std::min<int>(count, ffx::MAX_PLAYERS);
    BeginWrite();
    view_->state = ffx::STATE_IN_MATCH;
    view_->errorCode = 0;
    view_->pid = GetCurrentProcessId();
    view_->libil2cppBase = addresses.base;
    view_->gameFacade = addresses.gameFacade;
    view_->game = addresses.game;
    view_->match = addresses.match;
    view_->localPlayer = local;
    view_->matchStatus = 1;
    view_->playerCount = static_cast<uint32_t>(safeCount);
    view_->enemyCount = static_cast<uint32_t>(enemyCount);
    std::memcpy(view_->view, view, sizeof(view_->view));
    if (safeCount > 0)
        std::memcpy(view_->players, players, static_cast<size_t>(safeCount) * sizeof(ffx::PlayerSnapshot));
    view_->heartbeatCounter = GetTickCount64();
    ++view_->frameCounter;
    strncpy_s(view_->status, "In match", _TRUNCATE);
    EndWrite();
    if (lastState_ != ffx::STATE_IN_MATCH) {
        Logf("enter match: players=%d enemies=%d local=0x%X match=0x%llX game=0x%llX",
             safeCount, enemyCount, local,
             static_cast<unsigned long long>(addresses.match),
             static_cast<unsigned long long>(addresses.game));
    }
    lastState_ = ffx::STATE_IN_MATCH;
}

}
