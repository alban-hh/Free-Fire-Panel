#include "Aimbot.h"
#include "Log.h"
#include "Offsets.h"

#include <cstring>

namespace reader {

Aimbot::~Aimbot() {
    RestoreAll();
}

Aimbot::SwapState* Aimbot::Find(uint32_t target) {
    for (int i = 0; i < count_; ++i)
        if (swaps_[i].target == target) return &swaps_[i];
    return nullptr;
}

bool Aimbot::Restore(SwapState& state) {
    if (!state.applied) return true;
    uint32_t current = 0;
    if (!memory_.ReadU32(static_cast<uint64_t>(state.target) + OFF_LOCKED_AIMING_COLLIDER, current) ||
        (current == state.head &&
         !memory_.WriteU32(static_cast<uint64_t>(state.target) + OFF_LOCKED_AIMING_COLLIDER,
                           state.original))) {
        ++state.failures;
        return false;
    }
    state = {};
    return true;
}

void Aimbot::RestoreAll() {
    const int previous = count_;
    for (int i = 0; i < count_;) {
        if (Restore(swaps_[i]) || swaps_[i].failures >= 15) swaps_[i] = swaps_[--count_];
        else ++i;
    }
    if (previous > 0 && count_ == 0) Logf("aimbot restored all enemy colliders");
}

void Aimbot::Reset() {
    RestoreAll();
    count_ = 0;
    memset(swaps_, 0, sizeof(swaps_));
}

void Aimbot::Service(const ffx::SharedState& shared, uint64_t matchAddress,
                     const ffx::PlayerSnapshot* players, int playerCount) {
    const uint32_t held = shared.aim.held;
    const uint64_t tick = shared.aim.requestTick;
    const bool active = held != 0 && tick != 0 && GetTickCount64() - tick <= 500 &&
                        matchAddress != 0 && playerCount > 0;
    if (!active) {
        RestoreAll();
        return;
    }

    for (int i = 0; i < count_; ++i) swaps_[i].seen = false;
    for (int i = 0; i < playerCount && i < ffx::MAX_PLAYERS; ++i) {
        const ffx::PlayerSnapshot& player = players[i];
        if (player.flags & (ffx::FLAG_DEAD | ffx::FLAG_TEAMMATE | ffx::FLAG_KNOCKED)) continue;
        const uint32_t target = static_cast<uint32_t>(player.address);
        if (SwapState* existing = Find(target)) {
            existing->seen = true;
            continue;
        }
        if (count_ >= ffx::MAX_PLAYERS) continue;
        uint32_t head = 0, original = 0;
        if (!memory_.ReadU32(static_cast<uint64_t>(target) + OFF_HEAD_COLLIDER, head) ||
            !memory_.ReadU32(static_cast<uint64_t>(target) + OFF_LOCKED_AIMING_COLLIDER, original) ||
            head == 0)
            continue;
        SwapState& state = swaps_[count_++];
        state = {};
        state.target = target;
        state.original = original;
        state.head = head;
        state.seen = true;
    }

    for (int i = 0; i < count_;) {
        SwapState& state = swaps_[i];
        if (!state.seen) {
            if (Restore(state)) swaps_[i] = swaps_[--count_];
            else ++i;
            continue;
        }
        uint32_t current = 0;
        if (memory_.ReadU32(static_cast<uint64_t>(state.target) + OFF_LOCKED_AIMING_COLLIDER, current) &&
            current != state.head &&
            memory_.WriteU32(static_cast<uint64_t>(state.target) + OFF_LOCKED_AIMING_COLLIDER, state.head) &&
            !state.applied) {
            state.applied = true;
            Logf("aimbot swap ON target=0x%X old=0x%X head=0x%X",
                 state.target, state.original, state.head);
        }
        ++i;
    }
}

}
