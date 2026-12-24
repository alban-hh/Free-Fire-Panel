#pragma once

#include "Memory.h"
#include "shared/Shared.h"

namespace reader {

class Aimbot {
public:
    explicit Aimbot(GuestMemory& memory) : memory_(memory) {}
    ~Aimbot();

    void Service(const ffx::SharedState& shared, uint64_t matchAddress,
                 const ffx::PlayerSnapshot* players, int playerCount);
    void Reset() { RestoreAll(); }

private:
    struct SwapState {
        uint32_t target = 0;
        uint32_t original = 0;
        uint32_t head = 0;
        int failures = 0;
        bool applied = false;
        bool seen = false;
    };

    bool Restore(SwapState& state);
    void RestoreAll();
    SwapState* Find(uint32_t target);

    GuestMemory& memory_;
    SwapState swaps_[ffx::MAX_PLAYERS]{};
    int count_ = 0;
};

}
