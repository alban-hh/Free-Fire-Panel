#pragma once

#include <cstdint>

namespace ffx {

constexpr uint32_t SHARED_MAGIC = 0x46584550; // "FXEP" in memory
constexpr uint32_t SHARED_VERSION = 3;
constexpr wchar_t SHARED_NAME[] = L"Local\\FFX_ExternalShared_v1";
constexpr int MAX_PLAYERS = 48;
constexpr int MAX_BONE_POINTS = 16;
constexpr int NAME_LENGTH = 32;

enum ReaderState : uint32_t {
    STATE_STARTING = 0,
    STATE_WAITING_VM = 1,
    STATE_SCANNING = 2,
    STATE_IN_LOBBY = 3,
    STATE_IN_MATCH = 4,
    STATE_ERROR = 5,
};

enum PlayerFlags : uint32_t {
    FLAG_DEAD = 1u << 0,
    FLAG_TEAMMATE = 1u << 1,
    FLAG_VISIBLE = 1u << 2,
    FLAG_KNOCKED = 1u << 3,
    FLAG_WEAPON_READ = 1u << 4,
    FLAG_NAME_READ = 1u << 5,
    FLAG_SKELETON_VALID = 1u << 6,
};

// Bone order follows the documented 2019121489 32-bit offsets. A and B are
// opposite sides; the original analysis could not tell which is left/right.
enum BonePoint : int {
    BONE_HEAD = 0,
    BONE_HIP,              // 0x4E0 (Matrix's Hip)
    BONE_NECK,             // 0x4E4
    BONE_HIPS,             // 0x4EC (TAPRO's central Hips)
    BONE_ROOT,             // 0x4F0
    BONE_KNEE_A,           // 0x4F8 (Matrix calls it LeftAnkle)
    BONE_KNEE_B,           // 0x4FC (Matrix calls it RightAnkle)
    BONE_FOOT_A,           // 0x500 (Matrix calls it LeftToe)
    BONE_FOOT_B,           // 0x504 (Matrix calls it RightToe)
    BONE_HAND_WEAPON,      // 0x508
    BONE_SHOULDER_A,       // 0x510
    BONE_SHOULDER_B,       // 0x514
    BONE_HAND_B,           // 0x518
    BONE_HAND_A,           // 0x51C
    BONE_ELBOW_B,          // 0x520
    BONE_ELBOW_A,          // 0x524
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct PlayerSnapshot {
    uint64_t address;
    uint32_t flags;
    uint32_t health;
    uint32_t weaponId;
    uint32_t reserved;
    float distance;
    char name[NAME_LENGTH];
    Vec3 bones[MAX_BONE_POINTS];
};

struct AimCommand {
    uint32_t held;
    uint32_t reserved;
    uint64_t requestTick;
};

// Written by FFReader.dll (inside HD-Player.exe) and read by FFMenu.exe.
// sequence is incremented to an odd number before a snapshot update and to
// an even number afterwards, so readers can retry instead of seeing torn data.
struct SharedState {
    uint32_t magic;
    uint32_t version;
    uint32_t sequence;
    uint32_t pid;
    uint32_t state;
    uint32_t errorCode;
    uint64_t pVM;
    uint64_t pVCpu;
    uint64_t libil2cppBase;
    uint64_t gameFacade;
    uint64_t game;
    uint64_t match;
    uint64_t localPlayer;
    int32_t matchStatus;
    uint32_t cpuCount;
    uint32_t cpuId;
    uint32_t playerCount;
    uint32_t enemyCount;
    uint32_t maxDistance;
    float view[16];
    uint64_t heartbeatCounter;
    uint64_t frameCounter;
    char status[128];
    PlayerSnapshot players[MAX_PLAYERS];
    AimCommand aim;
};

} // namespace ffx
