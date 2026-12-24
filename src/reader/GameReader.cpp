#include "GameReader.h"
#include "Log.h"
#include "Offsets.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace reader {
namespace {

bool IsUserPointer(uint32_t value) {
    return value >= 0x10000u && value < 0xFFFFF000u && (value & 3u) == 0;
}

ffx::Vec3 RotateByQuaternion(const float q[4], const ffx::Vec3& v) {
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    const float tx = 2.0f * (y * v.z - z * v.y);
    const float ty = 2.0f * (z * v.x - x * v.z);
    const float tz = 2.0f * (x * v.y - y * v.x);
    return {
        v.x + w * tx + (y * tz - z * ty),
        v.y + w * ty + (z * tx - x * tz),
        v.z + w * tz + (x * ty - y * tx),
    };
}

bool IsNearView(const float m[16], const ffx::Vec3& point) {
    const float cx = point.x * m[0] + point.y * m[4] + point.z * m[8] + m[12];
    const float cy = point.x * m[1] + point.y * m[5] + point.z * m[9] + m[13];
    const float cw = point.x * m[3] + point.y * m[7] + point.z * m[11] + m[15];
    if (!std::isfinite(cw) || cw < 0.001f) return false;
    const float nx = cx / cw, ny = cy / cw;
    return std::isfinite(nx) && std::isfinite(ny) &&
           nx >= -1.5f && nx <= 1.5f && ny >= -1.5f && ny <= 1.5f;
}

constexpr int32_t MAX_BONE_INDEX = 32768;

bool AccumulateHierarchy(reader::GuestMemory& memory, uint32_t transforms, uint32_t parents,
                         int32_t index, ffx::Vec3& result) {
    if (!IsUserPointer(transforms) || !IsUserPointer(parents) || index < 0 || index > MAX_BONE_INDEX)
        return false;
    reader::BoneTransform current{};
    int32_t parent = -1;
    if (!memory.Read(static_cast<uint64_t>(transforms) + static_cast<uint64_t>(index) * 0x30,
                     &current, sizeof(current)) ||
        !memory.ReadI32(static_cast<uint64_t>(parents) + static_cast<uint64_t>(index) * 4, parent))
        return false;

    ffx::Vec3 position = current.position;
    for (int iteration = 0; parent >= 0 && iteration < 32; ++iteration) {
        if (parent > MAX_BONE_INDEX) return false;
        reader::BoneTransform parentTransform{};
        if (!memory.Read(static_cast<uint64_t>(transforms) + static_cast<uint64_t>(parent) * 0x30,
                         &parentTransform, sizeof(parentTransform)))
            return false;
        const ffx::Vec3 scaled{
            position.x * parentTransform.scale.x,
            position.y * parentTransform.scale.y,
            position.z * parentTransform.scale.z,
        };
        const ffx::Vec3 rotated = RotateByQuaternion(parentTransform.rotation, scaled);
        position = {
            parentTransform.position.x + rotated.x,
            parentTransform.position.y + rotated.y,
            parentTransform.position.z + rotated.z,
        };
        const int32_t currentIndex = parent;
        if (!memory.ReadI32(static_cast<uint64_t>(parents) + static_cast<uint64_t>(parent) * 4, parent) ||
            parent == currentIndex || parent < -1)
            return false;
    }

    if (parent >= 0) return false;
    if (!std::isfinite(position.x) || !std::isfinite(position.y) || !std::isfinite(position.z) ||
        std::fabs(position.x) > 1000000.0f || std::fabs(position.y) > 1000000.0f ||
        std::fabs(position.z) > 1000000.0f)
        return false;
    result = position;
    return true;
}

bool ReadBoneFromManager(reader::GuestMemory& memory, uint32_t matrixManager,
                         int32_t index, ffx::Vec3& result) {
    if (!IsUserPointer(matrixManager) || index < 0 || index > MAX_BONE_INDEX) return false;
    uint32_t transforms = 0, parents = 0;
    if (!memory.ReadU32(static_cast<uint64_t>(matrixManager) + 0x18, transforms) ||
        !memory.ReadU32(static_cast<uint64_t>(matrixManager) + 0x1C, parents))
        return false;
    return AccumulateHierarchy(memory, transforms, parents, index, result);
}

bool ReadBoneLegacy(reader::GuestMemory& memory, uint32_t player, uint32_t boneOffset, ffx::Vec3& result) {
    uint32_t bone = 0, native = 0, data = 0, transforms = 0, parents = 0;
    int32_t index = -1;
    if (!memory.ReadPointer(static_cast<uint64_t>(player) + boneOffset, bone) ||
        !memory.ReadPointer(static_cast<uint64_t>(bone) + 0x08, native) ||
        !memory.ReadU32(static_cast<uint64_t>(native) + 0x1C, data) || !data ||
        !memory.ReadI32(static_cast<uint64_t>(native) + 0x20, index))
        return false;
    if (!memory.ReadU32(static_cast<uint64_t>(data) + 0x18, transforms) ||
        !memory.ReadU32(static_cast<uint64_t>(data) + 0x1C, parents))
        return false;
    return AccumulateHierarchy(memory, transforms, parents, index, result);
}

bool ReadBoneWorld(reader::GuestMemory& memory, uint32_t player, uint32_t boneOffset, ffx::Vec3& result) {
    uint32_t bone = 0, tfm = 0, object = 0, matrixManager = 0;
    int32_t index = -1;
    if (memory.ReadPointer(static_cast<uint64_t>(player) + boneOffset, bone) &&
        memory.ReadPointer(static_cast<uint64_t>(bone) + 0x08, tfm) &&
        memory.ReadPointer(static_cast<uint64_t>(tfm) + 0x08, object)) {
        if (memory.ReadU32(static_cast<uint64_t>(object) + 0x1C, matrixManager) &&
            memory.ReadI32(static_cast<uint64_t>(object) + 0x20, index) &&
            ReadBoneFromManager(memory, matrixManager, index, result))
            return true;
        if (memory.ReadU32(static_cast<uint64_t>(object) + 0x20, matrixManager) &&
            memory.ReadI32(static_cast<uint64_t>(object) + 0x24, index) &&
            ReadBoneFromManager(memory, matrixManager, index, result))
            return true;
    }
    return ReadBoneLegacy(memory, player, boneOffset, result);
}

uint32_t ReadHealth(reader::GuestMemory& memory, uint32_t player) {
    uint32_t playerData = 0, replicationDatas = 0, valueAddress = 0;
    if (!memory.ReadPointer(static_cast<uint64_t>(player) + OFF_PLAYER_DATA, playerData) ||
        !memory.ReadPointer(static_cast<uint64_t>(playerData) + OFF_REPLICATION_DATAS, replicationDatas) ||
        !memory.ReadU32(static_cast<uint64_t>(replicationDatas) + 0x10, valueAddress) || !valueAddress)
        return 0;
    uint16_t value = 0;
    if (!memory.Read(static_cast<uint64_t>(valueAddress) + OFF_REPLICATION_DATA_VALUE,
                     &value, sizeof(value)))
        return 0;
    return value <= 1000 ? value : 0;
}

uint32_t ReadWeaponId(reader::GuestMemory& memory, uint32_t player) {
    uint32_t inventory = 0, weapon = 0, data = 0;
    uint8_t combined = 0;
    if (!memory.ReadPointer(static_cast<uint64_t>(player) + OFF_WEAPON_INVENTORY, inventory) ||
        !memory.Read(static_cast<uint64_t>(inventory) + OFF_IS_COMBINE_WEAPON, &combined, 1) ||
        !memory.ReadPointer(static_cast<uint64_t>(inventory) +
                            (combined ? OFF_COMBINE_WEAPON_ON_HAND : OFF_WEAPON_ON_HAND), weapon) ||
        !memory.ReadPointer(static_cast<uint64_t>(weapon) + OFF_WEAPON_DATA, data))
        return 0;
    uint32_t id = 0;
    return memory.ReadU32(static_cast<uint64_t>(data) + OFF_WEAPON_ID, id) ? id : 0;
}

void ReadPlayerNameRaw(reader::GuestMemory& memory, uint32_t player, char out[ffx::NAME_LENGTH]) {
    out[0] = 0;
    uint32_t stringObject = 0;
    int32_t length = 0;
    if (!memory.ReadPointer(static_cast<uint64_t>(player) + OFF_PLAYER_NAME, stringObject) ||
        !memory.ReadI32(static_cast<uint64_t>(stringObject) + 0x08, length) || length <= 0 || length > 100)
        return;
    length = std::min<int32_t>(length, ffx::NAME_LENGTH - 1);
    wchar_t wide[ffx::NAME_LENGTH]{};
    if (!memory.Read(static_cast<uint64_t>(stringObject) + 0x0C, wide,
                     static_cast<size_t>(length) * sizeof(wchar_t)))
        return;
    const int converted = WideCharToMultiByte(CP_UTF8, 0, wide, length,
                                              out, ffx::NAME_LENGTH - 1, nullptr, nullptr);
    if (converted > 0) out[std::min(converted, ffx::NAME_LENGTH - 1)] = 0;
}

}


bool GameReader::TryChain(uint32_t base, int variant, uint32_t& facade,
                          uint32_t& statics, uint32_t& game, uint32_t& match) const {
    facade = statics = game = match = 0;
    bool ok = false;
    if (variant == 0) {
        ok = memory_.ReadU32(base + OFF_GAMEFACADE_TYPEINFO, facade);
    } else if (variant == 1) {
        uint32_t first = 0;
        ok = memory_.ReadU32(base + OFF_INITBASE, first) && memory_.ReadU32(first, facade);
    } else {
        ok = memory_.ReadU32(base + OFF_INITBASE, facade);
    }
    if (!ok || !IsUserPointer(facade)) return false;
    if (!memory_.ReadU32(static_cast<uint64_t>(facade) + OFF_STATIC_FIELDS, statics) ||
        !IsUserPointer(statics))
        return false;
    if (!memory_.ReadU32(statics, game) || !IsUserPointer(game)) return false;
    return memory_.ReadU32(static_cast<uint64_t>(game) + OFF_CURRENT_MATCH, match);
}



bool GameReader::ReadChain() {
    uint32_t facade = 0, statics = 0, game = 0, match = 0;
    const uint32_t base = static_cast<uint32_t>(addresses_.base);
    if (!TryChain(base, addresses_.chainVariant, facade, statics, game, match)) {
        InvalidateChain();
        return false;
    }
    addresses_.gameFacade = facade;
    addresses_.game = game;
    addresses_.match = match;
    return true;
}

bool GameReader::AcceptElfCandidate(uint64_t base) {
    uint8_t header[64]{};
    if (!memory_.Read(base, header, sizeof(header))) return false;
    if (header[0] != 0x7F || header[1] != 'E' || header[2] != 'L' || header[3] != 'F' ||
        header[4] != 1 || header[5] != 1 || header[6] != 1)
        return false;
    uint16_t type = 0, machine = 0;
    std::memcpy(&type, header + 16, sizeof(type));
    std::memcpy(&machine, header + 18, sizeof(machine));
    if (type != 3 || machine != 40) return false;

    Logf("ARM32 ELF candidate base=0x%llX CR3=0x%llX",
         static_cast<unsigned long long>(base), static_cast<unsigned long long>(memory_.guestCr3()));

    for (int variant = 0; variant < 3; ++variant) {
        uint32_t facade = 0, statics = 0, game = 0, match = 0;
        if (!TryChain(static_cast<uint32_t>(base), variant, facade, statics, game, match)) continue;
        Logf("CR3 chain%d accepted base=0x%llX facade=0x%X game=0x%X match=0x%X",
             variant, static_cast<unsigned long long>(base), facade, game, match);
        addresses_ = {base, facade, game, match, variant};
        return true;
    }
    return false;
}

bool GameReader::ScanCr3ForGame() {
    uint64_t pml4e = 0;
    const uint64_t pml4 = memory_.guestCr3() & 0x000FFFFFFFFFF000ULL;
    if (!memory_.ReadPhysical(pml4, &pml4e, sizeof(pml4e)) || !(pml4e & 1ULL)) return false;
    const uint64_t pdpt = pml4e & 0x000FFFFFFFFFF000ULL;

    auto tryVirtual = [&](uint64_t va, uint64_t phys) {
        if (va < SCAN_START || va >= SCAN_END) return false;
        uint32_t magic = 0;
        return memory_.ReadPhysical(phys, &magic, sizeof(magic)) &&
               magic == 0x464C457F && AcceptElfCandidate(va);
    };

    for (uint32_t i3 = 0; i3 < 4; ++i3) {
        uint64_t pdpte = 0;
        if (!memory_.ReadPhysical(pdpt + static_cast<uint64_t>(i3) * 8, &pdpte, sizeof(pdpte)) ||
            !(pdpte & 1ULL))
            continue;
        if (pdpte & 0x80ULL) {
            const uint64_t physBase = pdpte & 0x000FFFFFC0000000ULL;
            for (uint32_t i2 = 0; i2 < 512; ++i2) {
                for (uint32_t i1 = 0; i1 < 512; ++i1) {
                    const uint64_t va = (static_cast<uint64_t>(i3) << 30) |
                                        (static_cast<uint64_t>(i2) << 21) |
                                        (static_cast<uint64_t>(i1) << 12);
                    if (tryVirtual(va, physBase | (va & 0x3FFFFFFFULL))) return true;
                }
            }
            continue;
        }

        const uint64_t pd = pdpte & 0x000FFFFFFFFFF000ULL;
        for (uint32_t i2 = 0; i2 < 512; ++i2) {
            uint64_t pde = 0;
            if (!memory_.ReadPhysical(pd + static_cast<uint64_t>(i2) * 8, &pde, sizeof(pde)) ||
                !(pde & 1ULL))
                continue;
            if (pde & 0x80ULL) {
                const uint64_t physBase = pde & 0x000FFFFFFFE00000ULL;
                for (uint32_t i1 = 0; i1 < 512; ++i1) {
                    const uint64_t va = (static_cast<uint64_t>(i3) << 30) |
                                        (static_cast<uint64_t>(i2) << 21) |
                                        (static_cast<uint64_t>(i1) << 12);
                    if (tryVirtual(va, physBase | (va & 0x1FFFFFULL))) return true;
                }
                continue;
            }

            const uint64_t pt = pde & 0x000FFFFFFFFFF000ULL;
            for (uint32_t i1 = 0; i1 < 512; ++i1) {
                uint64_t pte = 0;
                if (!memory_.ReadPhysical(pt + static_cast<uint64_t>(i1) * 8, &pte, sizeof(pte)) ||
                    !(pte & 1ULL))
                    continue;
                const uint64_t va = (static_cast<uint64_t>(i3) << 30) |
                                    (static_cast<uint64_t>(i2) << 21) |
                                    (static_cast<uint64_t>(i1) << 12);
                if (tryVirtual(va, pte & 0x000FFFFFFFFFF000ULL)) return true;
            }
        }
    }
    return false;
}

bool GameReader::FindGame() {
    std::memset(nameCache_, 0, sizeof(nameCache_));
    uint64_t tried[32]{};
    int triedCount = 0;
    for (int round = 0; round < 12; ++round) {
        for (int cpu = 0; cpu < memory_.cpuCount(); ++cpu) {
            const uint64_t cr3 = memory_.Cr3ForCpu(cpu);
            if (!cr3) continue;
            bool alreadyTried = false;
            for (int i = 0; i < triedCount; ++i) {
                if (tried[i] == cr3) {
                    alreadyTried = true;
                    break;
                }
            }
            if (alreadyTried) continue;
            if (triedCount >= 32) break;
            tried[triedCount++] = cr3;
            memory_.SetCr3(cr3);
            memory_.SetPreferredCpu(cpu);
            Logf("trying guest CR3=0x%llX from CPU %d", static_cast<unsigned long long>(cr3), cpu);
            if (ScanCr3ForGame()) {
                Logf("game found via CR3=0x%llX base=0x%llX variant=%d",
                     static_cast<unsigned long long>(cr3),
                     static_cast<unsigned long long>(addresses_.base), addresses_.chainVariant);
                return true;
            }
        }
        Sleep(30);
    }
    return false;
}

MatchPlayerResult GameReader::ReadMatchPlayer(uint32_t& local) const {
    local = 0;
    if (!memory_.ReadU32(addresses_.match + OFF_LOCAL_PLAYER, local)) return MatchPlayerResult::Retry;
    if (!local) {
        uint32_t observer = 0;
        if (memory_.ReadPointer(addresses_.match + OFF_OBSERVER, observer))
            memory_.ReadPointer(static_cast<uint64_t>(observer) + OFF_OBSERVER_PLAYER, local);
    }
    uint32_t status = 0;
    if (!memory_.ReadU32(addresses_.match + OFF_MATCH_STATUS, status)) return MatchPlayerResult::Retry;
    if (status != 1) return MatchPlayerResult::Lobby;
    return local ? MatchPlayerResult::Ready : MatchPlayerResult::Retry;
}

bool GameReader::ReadView(uint32_t local, float view[16]) const {
    uint32_t followCamera = 0, camera = 0, nativeCamera = 0;
    if (!memory_.ReadPointer(static_cast<uint64_t>(local) + OFF_FOLLOW_CAMERA, followCamera) ||
        !memory_.ReadPointer(static_cast<uint64_t>(followCamera) + OFF_CAMERA, camera) ||
        !memory_.ReadPointer(static_cast<uint64_t>(camera) + OFF_NATIVE_CAMERA, nativeCamera) ||
        !memory_.Read(static_cast<uint64_t>(nativeCamera) + OFF_VIEW_MATRIX, view, 16 * sizeof(float)))
        return false;
    for (int i = 0; i < 16; ++i)
        if (!std::isfinite(view[i])) return false;
    return true;
}

void GameReader::ReadCachedName(uint32_t player, char out[ffx::NAME_LENGTH]) const {
    out[0] = 0;
    NameCacheEntry& entry = nameCache_[(player * 2654435761u) >> 25];
    const uint64_t now = GetTickCount64();
    if (entry.player == player && now - entry.readAt < 2000) {
        std::memcpy(out, entry.name, ffx::NAME_LENGTH);
        return;
    }
    ReadPlayerNameRaw(memory_, player, entry.name);
    entry.player = player;
    entry.readAt = now;
    std::memcpy(out, entry.name, ffx::NAME_LENGTH);
}

namespace {

bool TestDictForLocal(GuestMemory& memory, uint32_t dict, uint32_t local,
                      uint32_t& strideOut, uint32_t& valOffOut, int& scoreOut, int& playerLikeOut) {
    if (!IsUserPointer(dict)) return false;
    uint32_t entries = 0, count = 0;
    if (!memory.ReadU32(dict + 0x0C, entries) || !IsUserPointer(entries)) return false;
    if (!memory.ReadU32(dict + 0x10, count) || count < 2 || count > 200) return false;

    uint32_t words[220 * 6]{};
    if (!memory.Read(entries + 0x10, words, static_cast<size_t>(count) * 0x18))
        return false;

    scoreOut = 0;
    playerLikeOut = 0;
    bool found = false;
    const uint32_t strides[] = {0x10, 0x18, 0x14};
    const uint32_t valOffsets[] = {0x0C, 0x08, 0x04};
    for (uint32_t stride : strides) {
        for (uint32_t valOff : valOffsets) {
            int foundIndex = -1, populated = 0;
            uint32_t samples[24]{};
            int sampleCount = 0;
            for (uint32_t i = 0; i < count; ++i) {
                int32_t hash = 0;
                uint32_t val = 0;
                const size_t off = i * stride;
                std::memcpy(&hash, reinterpret_cast<const uint8_t*>(words) + off, 4);
                std::memcpy(&val, reinterpret_cast<const uint8_t*>(words) + off + valOff, 4);
                if (hash < 0 || !IsUserPointer(val)) continue;
                if (sampleCount < 24) samples[sampleCount++] = val;
                ++populated;
                if (val == local && foundIndex < 0) foundIndex = static_cast<int>(i);
            }
            if (foundIndex < 0 || populated < 3) continue;

            int playerLike = 0;
            for (int s = 0; s < sampleCount; ++s) {
                uint32_t bone = 0, avatar = 0;
                if (memory.ReadU32(samples[s] + BONE_OFFSETS[ffx::BONE_HEAD], bone) && IsUserPointer(bone))
                    ++playerLike;
                else if (memory.ReadU32(samples[s] + OFF_PLAYER_AVATAR_MANAGER, avatar) && IsUserPointer(avatar))
                    ++playerLike;
            }
            int score = playerLike * 100 + populated;
            if (stride == 0x10) score += 50;
            if (valOff == 0x0C) score += 50;
            if (!found || score > scoreOut) {
                found = true;
                scoreOut = score;
                playerLikeOut = playerLike;
                strideOut = stride;
                valOffOut = valOff;
            }
        }
    }
    return found;
}

const char* RootName(int kind) {
    return kind == 0 ? "game" : (kind == 1 ? "match" : "statics");
}

uint32_t RootAddrForKind(GuestMemory& memory, const GameAddresses& a, int kind) {
    if (kind == 0) return static_cast<uint32_t>(a.game);
    if (kind == 1) return static_cast<uint32_t>(a.match);
    uint32_t statics = 0;
    memory.ReadU32(a.gameFacade + OFF_STATIC_FIELDS, statics);
    return statics;
}

}

bool GameReader::FollowDictPath(uint32_t local, uint32_t& dictionary) const {
    uint32_t cur = RootAddrForKind(memory_, addresses_, dictRootKind_);
    if (!IsUserPointer(cur)) return false;
    for (int k = 0; k < dictPathLen_; ++k) {
        if (!memory_.ReadPointer(static_cast<uint64_t>(cur) + dictPath_[k], cur))
            return false;
    }
    dictionary = cur;
    uint32_t entries = 0, count = 0;
    return memory_.ReadU32(cur + 0x0C, entries) && IsUserPointer(entries) &&
           memory_.ReadU32(cur + 0x10, count) && count >= 2 && count <= 200;
}

bool GameReader::ResolvePlayerDictionary(uint32_t local, uint32_t& dictionary) const {
    if (dictPathLen_ > 0 && FollowDictPath(local, dictionary)) return true;

    const uint64_t now = GetTickCount64();
    if (now - lastDictSearchAt_ < 3000) return false;
    lastDictSearchAt_ = now;
    dictPathLen_ = 0;

    struct Parent { int rootKind; uint32_t off; uint32_t obj; };
    Parent parents[1800]{};
    int parentCount = 0;

    int bestScore = 0, bestKind = -1, bestPathLen = 0, bestPlayerLike = 0;
    uint32_t bestOff1 = 0, bestOff2 = 0, bestStride = 0x10, bestValOff = 0x0C;

    for (int kind = 0; kind < 3; ++kind) {
        uint32_t root = RootAddrForKind(memory_, addresses_, kind);
        if (!IsUserPointer(root)) continue;
        for (uint32_t off = 0; off <= 0x800; off += 4) {
            uint32_t child = 0;
            if (!memory_.ReadPointer(static_cast<uint64_t>(root) + off, child)) continue;
            uint32_t stride = 0, valOff = 0;
            int score = 0, playerLike = 0;
            if (TestDictForLocal(memory_, child, local, stride, valOff, score, playerLike) && score > bestScore) {
                bestScore = score;
                bestKind = kind;
                bestPathLen = 1;
                bestOff1 = off;
                bestStride = stride;
                bestValOff = valOff;
                bestPlayerLike = playerLike;
            }
            if (IsUserPointer(child) && parentCount < 1800)
                parents[parentCount++] = {kind, off, child};
        }
    }

    if (bestPlayerLike < 8) {
        for (int i = 0; i < parentCount; ++i) {
            uint8_t buf[0x400]{};
            if (!memory_.Read(parents[i].obj, buf, sizeof(buf))) continue;
            for (uint32_t off2 = 0; off2 <= 0x400 - 4; off2 += 4) {
                uint32_t child = 0;
                std::memcpy(&child, buf + off2, 4);
                if (!IsUserPointer(child)) continue;
                uint32_t stride = 0, valOff = 0;
                int score = 0, playerLike = 0;
                if (TestDictForLocal(memory_, child, local, stride, valOff, score, playerLike) && score > bestScore) {
                    bestScore = score;
                    bestKind = parents[i].rootKind;
                    bestPathLen = 2;
                    bestOff1 = parents[i].off;
                    bestOff2 = off2;
                    bestStride = stride;
                    bestValOff = valOff;
                    bestPlayerLike = playerLike;
                }
            }
            if (bestPlayerLike >= 8) break;
        }
    }

    if (bestKind < 0) {
        Logf("PlayerDict search did not find dict containing local=0x%X", local);
        return false;
    }

    dictRootKind_ = bestKind;
    dictPath_[0] = bestOff1;
    dictPath_[1] = bestOff2;
    dictPathLen_ = bestPathLen;
    dictStride_ = bestStride;
    dictValOff_ = bestValOff;
    if (!FollowDictPath(local, dictionary)) { dictPathLen_ = 0; return false; }
    Logf("PlayerDict SELECTED root=%s pathLen=%d [0x%X, 0x%X] stride=0x%X valOff=0x%X score=%d playerLike=%d/%d",
         RootName(bestKind), bestPathLen, bestOff1, bestOff2, bestStride, bestValOff, bestScore, bestPlayerLike, 24);
    return true;
}

int GameReader::BuildPlayers(uint32_t local, const float view[16], int maxDistance,
                             ffx::PlayerSnapshot out[ffx::MAX_PLAYERS]) const {
    uint32_t dictionary = 0, entries = 0, count = 0;
    if (!ResolvePlayerDictionary(local, dictionary)) return -1;
    if (!memory_.ReadU32(static_cast<uint64_t>(dictionary) + 0x0C, entries) ||
        !memory_.ReadU32(static_cast<uint64_t>(dictionary) + 0x10, count) ||
        !IsUserPointer(entries) || count == 0 || count > 200)
        return -1;

    ffx::Vec3 localHead{};
    bool haveLocalHead = ReadBoneWorld(memory_, local, BONE_OFFSETS[ffx::BONE_HEAD], localHead);
    const uint64_t now = GetTickCount64();
    if (haveLocalHead) {
        lastLocalHead_ = localHead;
        lastLocalHeadAt_ = now;
    } else if (now - lastLocalHeadAt_ < 500) {
        localHead = lastLocalHead_;
        haveLocalHead = true;
    }
    int output = 0;
    const uint32_t stride = dictStride_;
    const uint32_t valOff = dictValOff_;
    for (uint32_t i = 0; i < count && output < ffx::MAX_PLAYERS; ++i) {
        const uint64_t entry = static_cast<uint64_t>(entries) + 0x10 + static_cast<uint64_t>(i) * stride;
        int32_t hash = 0;
        uint32_t player = 0;
        if (!memory_.ReadI32(entry, hash) || hash < 0) continue;
        if (!memory_.ReadPointer(entry + valOff, player) || player == local) continue;

        uint8_t isDeadByte = 0;
        if (memory_.Read(static_cast<uint64_t>(player) + OFF_PLAYER_IS_DEAD, &isDeadByte, 1) && isDeadByte)
            continue;

        ffx::PlayerSnapshot& p = out[output];
        p = {};
        p.address = player;
        uint8_t dead = isDeadByte;
        if (dead) p.flags |= ffx::FLAG_DEAD;

        uint32_t avatar = 0, avatarInfo = 0;
        if (memory_.ReadPointer(static_cast<uint64_t>(player) + OFF_PLAYER_AVATAR_MANAGER, avatar) &&
            memory_.ReadPointer(static_cast<uint64_t>(avatar) + OFF_AVATAR_INFO, avatarInfo)) {
            uint8_t visible = 0;
            if (memory_.Read(static_cast<uint64_t>(avatarInfo) + OFF_AVATAR_IS_VISIBLE, &visible, 1) && visible)
                p.flags |= ffx::FLAG_VISIBLE;
            uint32_t teamData = 0;
            if (memory_.ReadPointer(static_cast<uint64_t>(avatarInfo) + OFF_AVATAR_DATA, teamData)) {
                uint8_t team = 0;
                if (memory_.Read(static_cast<uint64_t>(teamData) + OFF_AVATAR_IS_TEAM, &team, 1) && team)
                    p.flags |= ffx::FLAG_TEAMMATE;
            }
        }

        if (p.flags & ffx::FLAG_DEAD) {
            ++output;
            continue;
        }

        uint32_t shadow = 0;
        int32_t xpose = 0;
        if (memory_.ReadPointer(static_cast<uint64_t>(player) + OFF_PLAYER_SHADOW_BASE, shadow) &&
            memory_.ReadI32(static_cast<uint64_t>(shadow) + OFF_SHADOW_XPOSE, xpose) && xpose == 8)
            p.flags |= ffx::FLAG_KNOCKED;

        p.health = ReadHealth(memory_, player);
        ReadCachedName(player, p.name);
        if (p.name[0]) p.flags |= ffx::FLAG_NAME_READ;
        p.weaponId = ReadWeaponId(memory_, player);
        if (p.weaponId) p.flags |= ffx::FLAG_WEAPON_READ;

        bool liveHead = ReadBoneWorld(memory_, player, BONE_OFFSETS[ffx::BONE_HEAD],
                                      p.bones[ffx::BONE_HEAD]);
        HeadCacheEntry& hc = headCache_[(player * 2654435761u) >> 25];
        bool headValid = liveHead;
        if (liveHead) {
            hc.player = player;
            hc.head = p.bones[ffx::BONE_HEAD];
            hc.readAt = now;
        } else if (hc.player == player && now - hc.readAt < 250) {
            p.bones[ffx::BONE_HEAD] = hc.head;
            headValid = true;
        }
        bool needBones = headValid && IsNearView(view, p.bones[ffx::BONE_HEAD]);
        if (haveLocalHead && headValid) {
            const ffx::Vec3& head = p.bones[ffx::BONE_HEAD];
            const float dx = head.x - localHead.x, dy = head.y - localHead.y, dz = head.z - localHead.z;
            p.distance = std::sqrt(dx * dx + dy * dy + dz * dz);
            if (maxDistance > 0 && p.distance > static_cast<float>(maxDistance)) needBones = false;
        }

        int boneCount = liveHead ? 1 : 0;
        if (needBones) {
            for (int b = 1; b < ffx::MAX_BONE_POINTS; ++b)
                if (ReadBoneWorld(memory_, player, BONE_OFFSETS[b], p.bones[b])) ++boneCount;
        }
        if (boneCount >= 2) p.flags |= ffx::FLAG_SKELETON_VALID;
        ++output;
    }
    return output;
}

}
