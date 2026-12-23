#pragma once

#include "esp_math.h"
#include "vm_memory.h"

#include <array>
#include <cstdint>
#include <vector>

enum Bone : std::size_t {
    Head = 0, Neck, Hip, Root,
    LeftShoulder, RightShoulder, LeftElbow, RightElbow,
    LeftHand, RightHand, LeftAnkle, RightAnkle, LeftToe, RightToe,
    BoneCount
};

struct PlayerState {
    std::uint32_t address{};
    std::int32_t health{};
    bool dead{};
    bool bot{};
    bool visible{};
    bool teammate{};
    std::array<Vec3, BoneCount> bones{};
};

struct GameSnapshot {
    Matrix4 view{};
    Vec3 localRoot{};
    std::vector<PlayerState> players{};
};

class GameReader {
public:
    GameReader(VmMemory& memory, std::uint32_t il2cppBase) : memory_(memory), il2cppBase_(il2cppBase) {}
    bool ReadSnapshot(GameSnapshot& snapshot);

private:
    Vec3 ReadBonePosition(std::uint32_t bone);
    Vec3 ReadPlayerBone(std::uint32_t player, std::uint32_t offset);
    std::int32_t ReadHealth(std::uint32_t player);
    PlayerState ReadPlayer(std::uint32_t player);

    VmMemory& memory_;
    std::uint32_t il2cppBase_{};
};
