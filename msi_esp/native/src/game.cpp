#include "game.h"

namespace offsets {
// Matrix: com.dts.freefireth build 2019121489, 32-bit.
constexpr std::uint32_t gameFacade = 0xA3E7334;
constexpr std::uint32_t staticFields = 0x5C;
constexpr std::uint32_t currentMatch = 0x50;
constexpr std::uint32_t matchStatus = 0x8C;
constexpr std::uint32_t localPlayer = 0x94;
constexpr std::uint32_t currentObserver = 0xB4;
constexpr std::uint32_t observerPlayer = 0x28;
constexpr std::uint32_t dictionaryEntities = 0x6C;
constexpr std::uint32_t playerDead = 0x50;
constexpr std::uint32_t playerBot = 0x364;
constexpr std::uint32_t playerData = 0x48;
constexpr std::uint32_t replicationDatas = 0x8;
constexpr std::uint32_t replicationDataValue = 0x10;
constexpr std::uint32_t avatarManager = 0x544;
constexpr std::uint32_t avatar = 0xA8;
constexpr std::uint32_t avatarVisible = 0x99;
constexpr std::uint32_t avatarData = 0x14;
constexpr std::uint32_t avatarIsTeam = 0x59;
constexpr std::uint32_t followCamera = 0x4D4;
constexpr std::uint32_t camera = 0x18;
constexpr std::uint32_t viewMatrix = 0xE0;
constexpr std::uint32_t transformAccess = 0x1C;
constexpr std::uint32_t transformOffset = 0x18;
constexpr std::uint32_t transformParents = 0x1C;

constexpr std::array<std::uint32_t, BoneCount> bones = {
    0x4DC, 0x4E4, 0x4E0, 0x4F0,
    0x510, 0x514, 0x524, 0x520,
    0x51C, 0x518, 0x4F8, 0x4FC,
    0x500, 0x504
};
} // namespace offsets

namespace {

struct BoneTransform {
    Vec3 position;
    float pad1;
    Quaternion rotation;
    Vec3 scale;
    float pad2;
};
static_assert(sizeof(BoneTransform) == 0x30);

} // namespace

Vec3 GameReader::ReadBonePosition(std::uint32_t bone) {
    const std::uint32_t native = memory_.ReadPointer32(bone + 0x08);
    if (!native) return {};

    const std::uint32_t data = memory_.ReadPointer32(native + offsets::transformAccess);
    const std::int32_t index = memory_.Read<std::int32_t>(native + 0x20);
    if (!data || index < 0 || index > 100000) return {};

    const std::uint32_t transforms = memory_.ReadPointer32(data + offsets::transformOffset);
    const std::uint32_t parents = memory_.ReadPointer32(data + offsets::transformParents);
    if (!transforms || !parents) return {};

    const std::uint64_t transformAddress = static_cast<std::uint64_t>(transforms) +
        static_cast<std::uint64_t>(index) * sizeof(BoneTransform);
    const std::uint64_t parentAddress = static_cast<std::uint64_t>(parents) +
        static_cast<std::uint64_t>(index) * sizeof(std::int32_t);
    if (transformAddress > 0xFFFFFFFFULL || parentAddress > 0xFFFFFFFFULL) return {};

    Vec3 position{};
    std::int32_t parent = 0;
    if (!memory_.Read(transformAddress, position) || !memory_.Read(parentAddress, parent)) return {};

    for (int depth = 0; parent >= 0 && depth < 50; ++depth) {
        if (parent > 100000) return {};
        const std::uint64_t currentTransform = static_cast<std::uint64_t>(transforms) +
            static_cast<std::uint64_t>(parent) * sizeof(BoneTransform);
        const std::uint64_t currentParent = static_cast<std::uint64_t>(parents) +
            static_cast<std::uint64_t>(parent) * sizeof(std::int32_t);
        if (currentTransform > 0xFFFFFFFFULL || currentParent > 0xFFFFFFFFULL) return {};

        BoneTransform transform{};
        std::int32_t nextParent = 0;
        if (!memory_.Read(currentTransform, transform) || !memory_.Read(currentParent, nextParent)) return {};
        const Vec3 scaled{position.x * transform.scale.x,
                          position.y * transform.scale.y,
                          position.z * transform.scale.z};
        position = transform.position + Rotate(transform.rotation, scaled);
        if (!IsFinite(position)) return {};
        parent = nextParent;
    }
    return IsFinite(position) ? position : Vec3{};
}

Vec3 GameReader::ReadPlayerBone(std::uint32_t player, std::uint32_t offset) {
    const std::uint32_t bone = memory_.ReadPointer32(player + offset);
    return bone ? ReadBonePosition(bone) : Vec3{};
}

std::int32_t GameReader::ReadHealth(std::uint32_t player) {
    const std::uint32_t data = memory_.ReadPointer32(player + offsets::playerData);
    const std::uint32_t list = data ? memory_.ReadPointer32(data + offsets::replicationDatas) : 0;
    // Matrix names health replication index 4; the cleaned 32-bit TAPRO
    // traversal resolves that item through ReplicationDatas + 0x10.
    const std::uint32_t item = list ? memory_.ReadPointer32(list + 0x10 + 4 * sizeof(std::uint32_t)) : 0;
    return item ? memory_.Read<std::int16_t>(item + offsets::replicationDataValue) : 0;
}

PlayerState GameReader::ReadPlayer(std::uint32_t player) {
    PlayerState result{};
    result.address = player;
    result.dead = memory_.Read<std::uint8_t>(player + offsets::playerDead) != 0;
    result.bot = memory_.Read<std::uint8_t>(player + offsets::playerBot) != 0;
    result.health = ReadHealth(player);

    const std::uint32_t manager = memory_.ReadPointer32(player + offsets::avatarManager);
    const std::uint32_t avatar = manager ? memory_.ReadPointer32(manager + offsets::avatar) : 0;
    if (avatar) {
        result.visible = memory_.Read<std::uint8_t>(avatar + offsets::avatarVisible) != 0;
        const std::uint32_t data = memory_.ReadPointer32(avatar + offsets::avatarData);
        result.teammate = data && memory_.Read<std::uint8_t>(data + offsets::avatarIsTeam) != 0;
    }

    for (std::size_t i = 0; i < BoneCount; ++i) {
        result.bones[i] = ReadPlayerBone(player, offsets::bones[i]);
    }
    return result;
}

bool GameReader::ReadSnapshot(GameSnapshot& snapshot) {
    snapshot = {};
    memory_.ClearCache(); // do not reuse guest translations across frames/process remaps

    const std::uint32_t facade = memory_.ReadPointer32(il2cppBase_ + offsets::gameFacade);
    const std::uint32_t statics = facade ? memory_.ReadPointer32(facade + offsets::staticFields) : 0;
    const std::uint32_t game = statics ? memory_.ReadPointer32(statics) : 0;
    const std::uint32_t match = game ? memory_.ReadPointer32(game + offsets::currentMatch) : 0;
    if (!match || memory_.Read<std::int32_t>(match + offsets::matchStatus) != 1) return false;

    std::uint32_t me = memory_.ReadPointer32(match + offsets::localPlayer);
    if (!me) {
        const std::uint32_t observer = memory_.ReadPointer32(match + offsets::currentObserver);
        me = observer ? memory_.ReadPointer32(observer + offsets::observerPlayer) : 0;
    }
    if (!me) return false;

    const std::uint32_t follow = memory_.ReadPointer32(me + offsets::followCamera);
    const std::uint32_t camera = follow ? memory_.ReadPointer32(follow + offsets::camera) : 0;
    const std::uint32_t nativeCamera = camera ? memory_.ReadPointer32(camera + 0x08) : 0;
    if (!nativeCamera || !memory_.Read(nativeCamera + offsets::viewMatrix, snapshot.view)) return false;

    snapshot.localRoot = ReadPlayerBone(me, offsets::bones[Root]);

    const std::uint32_t dictionary = memory_.ReadPointer32(game + offsets::dictionaryEntities);
    const std::uint32_t entries = dictionary ? memory_.ReadPointer32(dictionary + 0x0C) : 0;
    const std::int32_t count = dictionary ? memory_.Read<std::int32_t>(dictionary + 0x10) : 0;
    if (!entries || count <= 0 || count > 256) return false;

    for (std::int32_t i = 0; i < count; ++i) {
        const std::uint32_t entry = entries + 0x10 + static_cast<std::uint32_t>(i) * 0x10;
        if (memory_.Read<std::int32_t>(entry) < 0) continue;
        const std::uint32_t player = memory_.ReadPointer32(entry + 0x0C);
        if (!player || player == me) continue;
        PlayerState state = ReadPlayer(player);
        if (!state.teammate) snapshot.players.push_back(std::move(state));
    }
    return true;
}
