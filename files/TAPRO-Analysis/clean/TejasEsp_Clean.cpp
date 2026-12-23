// TEJASV7A.dll (32-bit game), reading side, cleaned up by hand.
//
// What it might have looked like before compiling. NOT the real source:
// the logic and numbers come from the DLL, the names and layout are mine.
//
// Left out on purpose, so this is for reading and not a working cheat:
//   - getting the VM handle, and the hooks
//   - everything that writes to the game (aimbot, Brazil logo, ghost)
// Those are described in 01-FULL-REPORT.md, section 3.
//
// "was FUN_..." tells you which function in decompiled\TEJASV7A.c it came from.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

struct Vector2 { float x, y; };
struct Vector3 { float x, y, z; };
struct Quaternion { float x, y, z, w; };

static bool IsZero(const Vector3& v) { return v.x == 0 && v.y == 0 && v.z == 0; }
static Vector3 Add(Vector3 a, Vector3 b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
static Vector3 Sub(Vector3 a, Vector3 b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
static Vector3 Scale(Vector3 a, float s) { return { a.x * s, a.y * s, a.z * s }; }

// ------------------------------------------------------------------
// Offsets, was FUN_180001e20
// ------------------------------------------------------------------

namespace Offsets
{
    // These three depend on the edition. Values shown: Free Fire Normal.
    uint32_t InitBase      = 0xA150120;
    uint32_t LocalPosition = 0x2C8;
    uint32_t Knocked       = 0xDA8;

    // From the game class to the players
    const uint32_t StaticFields = 0x5C;
    const uint32_t Match        = 0x50;
    const uint32_t LocalPlayer  = 0x94;
    const uint32_t PlayerList   = 0x6C;

    // Camera
    const uint32_t Camera       = 0x4D4;
    const uint32_t CameraStep   = 0x18;
    const uint32_t ViewMatrix   = 0xE0;

    // Player
    const uint32_t IsDead       = 0x50;
    const uint32_t Health       = 0x48;
    const uint32_t IsBot        = 0x364;
    const uint32_t Avatar       = 0x544;
    const uint32_t AvatarStep   = 0xA8;
    const uint32_t IsVisible    = 0x99;
    const uint32_t TeamStep     = 0x14;
    const uint32_t IsTeammate   = 0x59;

    // Bones. Side A and side B are left and right, but I can't tell which.
    const uint32_t Head         = 0x4DC;
    const uint32_t LowerBody    = 0x4F0;
    const uint32_t Hips         = 0x4EC;
    const uint32_t ShoulderA    = 0x510;
    const uint32_t ShoulderB    = 0x514;
    const uint32_t ElbowA       = 0x524;
    const uint32_t ElbowB       = 0x520;
    const uint32_t HandA        = 0x51C;
    const uint32_t HandB        = 0x518;
    const uint32_t KneeA        = 0x4F8;
    const uint32_t KneeB        = 0x4FC;
    const uint32_t FootA        = 0x500;
    const uint32_t FootB        = 0x504;
}

// ------------------------------------------------------------------
// Reading memory
// ------------------------------------------------------------------

// Reads from the Android game through BstkVMM.dll. It translates the address
// (PGMPhysGCPtr2GCPhys), then reads it (PGMPhysRead), 4 KB page by page.
// The compiler pasted this in everywhere, which is most of the gibberish.
// Declared only. The logic is in csharp\HowItWorks.cs, class GuestReader.
bool ReadMemory(uint64_t address, void* buffer, size_t size);

template <typename T>
T Read(uint64_t address)
{
    T value{};
    ReadMemory(address, &value, sizeof(T));
    return value;
}

// ------------------------------------------------------------------
// Bone position, was FUN_180003910
// ------------------------------------------------------------------

// How Unity stores one transform: 0x30 bytes
struct BoneTransform
{
    Vector3    position; float pad1;
    Quaternion rotation;
    Vector3    scale;    float pad2;
};

static Vector3 Rotate(const Quaternion& q, const Vector3& v)
{
    return {
        v.x * (1 - 2 * (q.y * q.y + q.z * q.z)) + v.y * 2 * (q.x * q.y - q.w * q.z) + v.z * 2 * (q.x * q.z + q.w * q.y),
        v.x * 2 * (q.x * q.y + q.w * q.z) + v.y * (1 - 2 * (q.x * q.x + q.z * q.z)) + v.z * 2 * (q.y * q.z - q.w * q.x),
        v.x * 2 * (q.x * q.z - q.w * q.y) + v.y * 2 * (q.y * q.z + q.w * q.x) + v.z * (1 - 2 * (q.x * q.x + q.y * q.y))
    };
}

// A bone only knows its position relative to its parent (hand -> elbow -> ...),
// so this walks up the parents to get the position in the world.
Vector3 GetBonePosition(uint32_t bone)
{
    uint32_t native = Read<uint32_t>(bone + 0x08);
    if (!native) return {};

    uint32_t data  = Read<uint32_t>(native + 0x1C);
    int32_t  index = Read<int32_t>(native + 0x20);
    if (!data) return {};

    uint32_t transforms = Read<uint32_t>(data + 0x18);
    uint32_t parents    = Read<uint32_t>(data + 0x1C);
    if (!transforms || !parents) return {};

    Vector3 position = Read<Vector3>(transforms + index * sizeof(BoneTransform));
    int32_t parent   = Read<int32_t>(parents + index * 4);

    for (int i = 0; parent >= 0 && i < 49; i++)
    {
        BoneTransform t = Read<BoneTransform>(transforms + parent * sizeof(BoneTransform));
        Vector3 scaled = { position.x * t.scale.x, position.y * t.scale.y, position.z * t.scale.z };
        position = Add(t.position, Rotate(t.rotation, scaled));
        parent = Read<int32_t>(parents + parent * 4);
    }
    return position;
}

// ------------------------------------------------------------------
// 3D position to 2D screen position, was FUN_180005510
// ------------------------------------------------------------------

struct Matrix { float m[16]; };

Vector2 WorldToScreen(const Matrix& view, const Vector3& p, int width, int height)
{
    const float* m = view.m;
    float w = p.x * m[3] + p.y * m[7] + p.z * m[11] + m[15];
    if (w < 0.001f) return { -1, -1 };                       // behind the camera

    float x = p.x * m[0] + p.y * m[4] + p.z * m[8] + m[12];
    float y = p.x * m[1] + p.y * m[5] + p.z * m[9] + m[13];
    float halfW = width * 0.5f;
    float halfH = height * 0.5f;
    return { halfW + x * halfW / w, halfH - y * halfH / w };
}

// ------------------------------------------------------------------
// Main loop, was FUN_18000ce40 (1352 lines in the Ghidra output)
// ------------------------------------------------------------------

struct Player
{
    uint32_t address;
    bool     isDead, isBot, isKnocked;
    int16_t  health;
    Vector3  head, lowerBody, hips;
    Vector3  shoulderA, elbowA, handA, kneeA, footA;
    Vector3  shoulderB, elbowB, handB, kneeB, footB;
};

struct GameState
{
    uint32_t            localPlayer = 0;
    Matrix              view{};
    std::vector<Player> enemies;
};

static Vector3 ReadBone(uint32_t player, uint32_t offset)
{
    uint32_t bone = Read<uint32_t>(player + offset);
    return bone ? GetBonePosition(bone) : Vector3{};
}

static int16_t ReadHealth(uint32_t player)
{
    uint32_t a = Read<uint32_t>(player + Offsets::Health);
    uint32_t b = a ? Read<uint32_t>(a + 0x08) : 0;
    uint32_t c = b ? Read<uint32_t>(b + 0x10) : 0;
    return c ? Read<int16_t>(c + 0x10) : 0;
}

static bool IsVisibleEnemy(uint32_t player)
{
    uint32_t avatar = Read<uint32_t>(player + Offsets::Avatar);
    uint32_t info   = avatar ? Read<uint32_t>(avatar + Offsets::AvatarStep) : 0;
    if (!info || !Read<uint8_t>(info + Offsets::IsVisible)) return false;

    uint32_t team = Read<uint32_t>(info + Offsets::TeamStep);
    return team && Read<uint8_t>(team + Offsets::IsTeammate) == 0;
}

static Player ReadPlayer(uint32_t address)
{
    Player p{};
    p.address   = address;
    p.isDead    = Read<uint8_t>(address + Offsets::IsDead) != 0;
    p.isBot     = Read<uint8_t>(address + Offsets::IsBot) != 0;
    p.isKnocked = Read<int16_t>(address + Offsets::Knocked) != 0;  // the DLL also checks bone heights
    p.health    = ReadHealth(address);

    p.head      = ReadBone(address, Offsets::Head);
    p.lowerBody = ReadBone(address, Offsets::LowerBody);
    p.hips      = ReadBone(address, Offsets::Hips);
    p.shoulderA = ReadBone(address, Offsets::ShoulderA);
    p.shoulderB = ReadBone(address, Offsets::ShoulderB);
    p.elbowA    = ReadBone(address, Offsets::ElbowA);
    p.elbowB    = ReadBone(address, Offsets::ElbowB);
    p.handA     = ReadBone(address, Offsets::HandA);
    p.handB     = ReadBone(address, Offsets::HandB);
    p.kneeA     = ReadBone(address, Offsets::KneeA);
    p.kneeB     = ReadBone(address, Offsets::KneeB);
    p.footA     = ReadBone(address, Offsets::FootA);
    p.footB     = ReadBone(address, Offsets::FootB);
    return p;
}

bool UpdateGameState(uint64_t il2cpp, GameState& state)
{
    state.enemies.clear();

    // Game class -> static fields -> game -> match -> you
    uint32_t gameClass = Read<uint32_t>(il2cpp + Offsets::InitBase);
    if (!gameClass) return false;
    uint32_t statics = Read<uint32_t>(gameClass + Offsets::StaticFields);
    if (!statics) return false;
    uint32_t game = Read<uint32_t>(statics);
    if (!game) return false;
    uint32_t match = Read<uint32_t>(game + Offsets::Match);
    if (!match) return false;                                // not in a match
    state.localPlayer = Read<uint32_t>(match + Offsets::LocalPlayer);
    if (!state.localPlayer) return false;

    // Camera
    uint32_t camera = Read<uint32_t>(state.localPlayer + Offsets::Camera);
    camera = camera ? Read<uint32_t>(camera + Offsets::CameraStep) : 0;
    camera = camera ? Read<uint32_t>(camera + 0x08) : 0;
    if (!camera) return false;
    state.view = Read<Matrix>(camera + Offsets::ViewMatrix);

    // The players are in a normal C# Dictionary, because the game is made in Unity
    uint32_t list    = Read<uint32_t>(game + Offsets::PlayerList);
    uint32_t entries = list ? Read<uint32_t>(list + 0x0C) : 0;
    uint32_t count   = list ? Read<uint32_t>(list + 0x10) : 0;
    if (!entries || count > 1000) return false;

    for (uint32_t i = 0; i < count; i++)
    {
        uint32_t entry = entries + 0x10 + i * 0x10;
        if (Read<int32_t>(entry) < 0) continue;              // empty slot
        uint32_t player = Read<uint32_t>(entry + 0x0C);

        if (!player || player == state.localPlayer) continue;
        if (!IsVisibleEnemy(player)) continue;
        state.enemies.push_back(ReadPlayer(player));
    }
    return true;
}

// ------------------------------------------------------------------
// Skeleton, was FUN_180005d80
// ------------------------------------------------------------------

void DrawLine(Vector2 from, Vector2 to);                     // ImGui in the DLL

// Draws a chain of joints. The DLL has two versions of this:
// FUN_180005b20 for arms and FUN_180005930 for legs.
static void DrawLimb(const GameState& state, int width, int height,
                     Vector2 from, std::initializer_list<Vector3> joints)
{
    for (const Vector3& joint : joints)
    {
        if (IsZero(joint)) return;
        Vector2 to = WorldToScreen(state.view, joint, width, height);
        if (to.x < 1 || to.y < 1) return;
        DrawLine(from, to);
        from = to;
    }
}

void DrawSkeleton(const GameState& state, const Player& p, int width, int height)
{
    if (IsZero(p.shoulderA) || IsZero(p.shoulderB) || IsZero(p.hips)) return;

    // There is no neck bone, so it uses the middle of the shoulders.
    // Same trick for the hip joints: 30% of the shoulder width to each side.
    Vector3 neck    = Scale(Add(p.shoulderA, p.shoulderB), 0.5f);
    Vector3 side    = Scale(Sub(p.shoulderB, p.shoulderA), 0.3f);
    Vector3 hipA    = Sub(p.hips, side);
    Vector3 hipB    = Add(p.hips, side);

    Vector2 head2D = WorldToScreen(state.view, p.head, width, height);
    Vector2 neck2D = WorldToScreen(state.view, neck, width, height);
    Vector2 hips2D = WorldToScreen(state.view, p.hips, width, height);
    if (neck2D.x < 1 || neck2D.y < 1 || hips2D.x < 1 || hips2D.y < 1) return;

    DrawLine(head2D, neck2D);
    DrawLine(neck2D, hips2D);
    DrawLimb(state, width, height, neck2D, { p.shoulderA, p.elbowA, p.handA });
    DrawLimb(state, width, height, neck2D, { p.shoulderB, p.elbowB, p.handB });
    DrawLimb(state, width, height, hips2D, { hipA, p.kneeA, p.footA });
    DrawLimb(state, width, height, hips2D, { hipB, p.kneeB, p.footB });
}

// ------------------------------------------------------------------
// One frame, was FUN_180006b20
// ------------------------------------------------------------------

void DrawFrame(const GameState& state, Vector3 myPosition, float maxDistance, int width, int height)
{
    for (const Player& p : state.enemies)
    {
        if (p.isDead || p.health <= 0) continue;
        if (IsZero(p.head) || IsZero(p.lowerBody)) continue;

        Vector3 d = Sub(myPosition, p.head);
        if (std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z) > maxDistance) continue;

        DrawSkeleton(state, p, width, height);
        // The DLL also draws the line, box, fill box and health bar here.
        // Bots and knocked players each get their own colour.
    }
}
