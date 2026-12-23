#pragma once

#include <cstdint>
#include "shared/Shared.h"

namespace reader {

constexpr uint32_t OFF_GAMEFACADE_TYPEINFO = 0xA3E7334;
constexpr uint32_t OFF_INITBASE = 0xA986E9C;
constexpr uint32_t OFF_STATIC_FIELDS = 0x5C;
constexpr uint32_t OFF_CURRENT_MATCH = 0x50;
constexpr uint32_t OFF_MATCH_STATUS = 0x8C;
constexpr uint32_t OFF_LOCAL_PLAYER = 0x94;
constexpr uint32_t OFF_OBSERVER = 0xB4;
constexpr uint32_t OFF_OBSERVER_PLAYER = 0x28;
constexpr uint32_t OFF_DICTIONARY_ENTITIES = 0x6C;
constexpr uint32_t OFF_FOLLOW_CAMERA = 0x4D4;
constexpr uint32_t OFF_CAMERA = 0x18;
constexpr uint32_t OFF_NATIVE_CAMERA = 0x08;
constexpr uint32_t OFF_VIEW_MATRIX = 0xE0;

constexpr uint32_t OFF_PLAYER_NAME = 0x35C;
constexpr uint32_t OFF_PLAYER_IS_DEAD = 0x50;
constexpr uint32_t OFF_PLAYER_AVATAR_MANAGER = 0x544;
constexpr uint32_t OFF_AVATAR_INFO = 0xA8;
constexpr uint32_t OFF_AVATAR_IS_VISIBLE = 0x99;
constexpr uint32_t OFF_AVATAR_DATA = 0x14;
constexpr uint32_t OFF_AVATAR_IS_TEAM = 0x59;
constexpr uint32_t OFF_PLAYER_SHADOW_BASE = 0x1DB8;
constexpr uint32_t OFF_SHADOW_XPOSE = 0x78;
constexpr uint32_t OFF_PLAYER_DATA = 0x48;
constexpr uint32_t OFF_REPLICATION_DATAS = 0x08;
constexpr uint32_t OFF_REPLICATION_DATA_VALUE = 0x10;
constexpr uint32_t OFF_WEAPON_INVENTORY = 0x52C;
constexpr uint32_t OFF_IS_COMBINE_WEAPON = 0xEC;
constexpr uint32_t OFF_WEAPON_ON_HAND = 0x54;
constexpr uint32_t OFF_COMBINE_WEAPON_ON_HAND = 0x58;
constexpr uint32_t OFF_WEAPON_DATA = 0x64;
constexpr uint32_t OFF_WEAPON_ID = 0x3C;
constexpr uint32_t OFF_LOCKED_AIMING_COLLIDER = 0x54;
constexpr uint32_t OFF_HEAD_COLLIDER = 0x528;

constexpr uint32_t BONE_OFFSETS[ffx::MAX_BONE_POINTS] = {
    0x4DC, 0x4E0, 0x4E4, 0x4EC, 0x4F0, 0x4F8, 0x4FC, 0x500,
    0x504, 0x508, 0x510, 0x514, 0x518, 0x51C, 0x520, 0x524,
};

constexpr uint32_t SCAN_START = 0x10000000;
constexpr uint32_t SCAN_END = 0xF0000000;

struct BoneTransform {
    ffx::Vec3 position;
    float pad1;
    float rotation[4];
    ffx::Vec3 scale;
    float pad2;
};
static_assert(sizeof(BoneTransform) == 0x30, "Unity Transform layout");

}
