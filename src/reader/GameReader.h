#pragma once

#include <cstdint>
#include "Memory.h"
#include "shared/Shared.h"

namespace reader {

struct GameAddresses {
    uint64_t base = 0;
    uint64_t gameFacade = 0;
    uint64_t game = 0;
    uint64_t match = 0;
    int chainVariant = -1;
};

enum class MatchPlayerResult {
    Retry,
    Lobby,
    Ready,
};

class GameReader {
public:
    explicit GameReader(GuestMemory& memory) : memory_(memory) {}

    bool FindGame();
    bool ReadChain();
    MatchPlayerResult ReadMatchPlayer(uint32_t& local) const;
    bool ReadView(uint32_t local, float view[16]) const;
    int BuildPlayers(uint32_t local, const float view[16], int maxDistance,
                     ffx::PlayerSnapshot out[ffx::MAX_PLAYERS]) const;

    uint64_t matchAddress() const { return addresses_.match; }
    const GameAddresses& addresses() const { return addresses_; }
    void InvalidateChain() { addresses_.match = 0; addresses_.game = 0; addresses_.gameFacade = 0; lastLocalHeadAt_ = 0; dictPathLen_ = 0; }

private:
    bool TryChain(uint32_t base, int variant, uint32_t& facade,
                  uint32_t& statics, uint32_t& game, uint32_t& match) const;
    bool AcceptElfCandidate(uint64_t base);
    bool ScanCr3ForGame();
    void ReadCachedName(uint32_t player, char out[ffx::NAME_LENGTH]) const;
    bool ResolvePlayerDictionary(uint32_t local, uint32_t& dictionary) const;
    bool FollowDictPath(uint32_t local, uint32_t& dictionary) const;

    struct NameCacheEntry {
        uint32_t player = 0;
        uint64_t readAt = 0;
        char name[ffx::NAME_LENGTH]{};
    };

    GuestMemory& memory_;
    GameAddresses addresses_{};
    mutable NameCacheEntry nameCache_[128]{};
    mutable ffx::Vec3 lastLocalHead_{};
    mutable uint64_t lastLocalHeadAt_ = 0;
    struct HeadCacheEntry {
        uint32_t player = 0;
        uint64_t readAt = 0;
        ffx::Vec3 head{};
    };
    mutable HeadCacheEntry headCache_[128]{};
    mutable int dictRootKind_ = 0;
    mutable uint32_t dictPath_[3]{};
    mutable int dictPathLen_ = 0;
    mutable uint32_t dictStride_ = 0x10;
    mutable uint32_t dictValOff_ = 0x0C;
    mutable uint64_t lastDictSearchAt_ = 0;
};

}
