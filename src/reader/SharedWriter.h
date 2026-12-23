#pragma once

#include <windows.h>
#include "GameReader.h"
#include "shared/Shared.h"

namespace reader {

class SharedWriter {
public:
    ~SharedWriter();

    bool Create();
    void SetStatus(uint32_t state, const char* text, uint32_t error = 0);
    void TouchHeartbeat();
    void SetVmInfo(uint64_t pVM, uint64_t pVCpu, uint32_t cpuCount);
    void SetGameInfo(const GameAddresses& addresses, uint32_t cpuId);
    void PublishEmpty(uint32_t state, const char* status, const GameAddresses& addresses);
    void PublishMatch(uint32_t local, int count, int enemyCount, const float view[16],
                      const ffx::PlayerSnapshot* players, const GameAddresses& addresses);

    const ffx::SharedState* data() const { return view_; }

private:
    void BeginWrite();
    void EndWrite();

    HANDLE mapping_ = nullptr;
    ffx::SharedState* view_ = nullptr;
    uint32_t lastState_ = 0xFFFFFFFFu;
};

}
