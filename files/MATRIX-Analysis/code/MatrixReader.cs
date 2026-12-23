// How Matrix's ESP (Mtx.dll) reads the game. FOR READING, NOT A WORKING CHEAT.
//
// The order of reads and every offset NAME come from Mtx.dll itself.
// Class, method and variable names are mine. "was 0x..." is the real function.
//
// LEFT OUT on purpose: the code that gets into BlueStacks' memory, and
// everything that writes to the game (aimbot, speed, no recoil).
// IGameMemory below only describes that part.

using System.Collections.Generic;

namespace MatrixExplained
{
    // In Matrix this layer lives INSIDE HD-Player.exe and does, for each read:
    //   1. Android address -> physical address   (PGMPhysGCPtr2GCPhys)
    //   2. copy the bytes from physical memory   (PGMPhysRead)
    // Both functions belong to BstkVMM.dll, BlueStacks' own VM engine.
    public interface IGameMemory
    {
        bool Is64Bit { get; }
        ulong ReadPointer(ulong address);          // was 0x392120 (4 or 8 bytes). 0 = failed
        int ReadInt(ulong address);
        bool ReadBool(ulong address);
        string ReadGameString(ulong address);
        float[] ReadMatrix4x4(ulong address);
        float[] ReadBonePosition(ulong bone);      // was 0x398360 (uses TransformAccess, TransformOffset)
        List<ulong> ReadDictionaryValues(ulong dictionary);
        ulong ReadArrayItem(ulong array, uint index);
    }

    public class PlayerInfo
    {
        public ulong Address;
        public string Name;
        public int Health;
        public int WeaponId;
        public bool IsDead;
        public bool IsVisible;
        public bool IsTeammate;
        public Dictionary<string, float[]> Bones = new Dictionary<string, float[]>();
    }

    public class Snapshot
    {
        public float[] ViewMatrix;
        public List<PlayerInfo> Players = new List<PlayerInfo>();
    }

    public class MatrixReader
    {
        // Matrix keeps offsets in a dictionary and looks them up BY NAME.
        // It is filled from JSON: package -> game build -> 32/64 bit (was 0x38B0D0).
        private readonly Dictionary<string, uint> offsets;
        private readonly IGameMemory mem;

        private static readonly string[] BoneNames =
        {
            "Head", "Hip", "Neck", "Root",
            "LeftAnkle", "RightAnkle", "LeftToe", "RightToe", "LeftHandWeapon",
            "LeftShoulder", "RightShoulder", "RightHand", "LeftHand",
            "RightForeArm", "LeftForeArm"
        };

        public MatrixReader(IGameMemory memory, Dictionary<string, uint> offsetsForThisBuild)
        {
            mem = memory;
            offsets = offsetsForThisBuild;
        }

        // "Go to this object, step to this field, follow the pointer."
        private ulong Follow(ulong obj, string field)
        {
            return obj == 0 ? 0 : mem.ReadPointer(obj + offsets[field]);
        }

        // The main loop, was 0x38D000. If any step gives 0, Matrix stops and tries again later.
        public Snapshot ReadGame(ulong libil2cppBase)
        {
            // libil2cpp.so + start address = the GameFacade class.
            // LIKELY: I saw this offset loaded, but not the exact addition.
            ulong gameFacade = Follow(libil2cppBase, "GameFacadeTypeInfoOffset");

            ulong statics = Follow(gameFacade, "Il2CppStaticFields");
            ulong game = Follow(statics, "CurrentGame");
            ulong match = Follow(game, "CurrentMatch");
            if (match == 0) return null;

            if (mem.ReadInt(match + offsets["MatchStatus"]) != 1) return null;   // not in a match

            ulong me = FindLocalPlayer(match);
            if (me == 0) return null;

            // Camera: me -> FollowCamera -> Camera -> (one more pointer) -> ViewMatrix
            ulong followCamera = Follow(me, "FollowCamera");
            ulong camera = Follow(followCamera, "Camera");
            if (camera == 0) return null;
            ulong nativeCamera = mem.ReadPointer(camera + (mem.Is64Bit ? 0x10u : 0x8u));  // LIKELY sizes
            if (nativeCamera == 0) return null;

            Snapshot result = new Snapshot();
            result.ViewMatrix = mem.ReadMatrix4x4(nativeCamera + offsets["ViewMatrix"]);

            // LIKELY: the list hangs off "game", as it does in TAPRO
            ulong entities = Follow(game, "DictionaryEntities");
            if (entities == 0) return null;

            foreach (ulong player in mem.ReadDictionaryValues(entities))
            {
                if (player == 0 || player == me) continue;                       // skip yourself
                result.Players.Add(ReadPlayer(player));
            }
            return result;
        }

        // was 0x38CED0. If you are dead and spectating, it uses the player you are watching.
        private ulong FindLocalPlayer(ulong match)
        {
            ulong me = Follow(match, "LocalPlayer");
            if (me != 0) return me;

            ulong observer = Follow(match, "CurrentObserver");
            return Follow(observer, "ObserverPlayer");
        }

        // The per-player part of 0x38D000
        private PlayerInfo ReadPlayer(ulong player)
        {
            PlayerInfo info = new PlayerInfo();
            info.Address = player;

            // Visible and team
            ulong avatar = Follow(Follow(player, "AvatarManager"), "Avatar");
            if (avatar != 0)
            {
                info.IsVisible = mem.ReadBool(avatar + offsets["Avatar_IsVisible"]);
                ulong avatarData = Follow(avatar, "Avatar_Data");
                if (avatarData != 0)
                    info.IsTeammate = mem.ReadBool(avatarData + offsets["Avatar_Data_IsTeam"]);
            }

            info.IsDead = mem.ReadBool(player + offsets["Player_IsDead"]);

            // Knocked: Matrix compares XPose with 8. Meaning is LIKELY, not shown here as a field.
            // player -> Player_ShadowBase -> XPose

            ulong name = Follow(player, "Player_Name");
            if (name != 0) info.Name = mem.ReadGameString(name);

            info.WeaponId = ReadWeaponId(player);
            info.Health = ReadHealth(player);

            // Bones, was 0x3935B0
            foreach (string bone in BoneNames)
            {
                ulong address = Follow(player, bone);
                if (address != 0) info.Bones[bone] = mem.ReadBonePosition(address);
            }
            return info;
        }

        private int ReadWeaponId(ulong player)
        {
            ulong inventory = Follow(player, "InventoryManager");
            if (inventory == 0) return 0;

            bool combined = mem.ReadBool(inventory + offsets["IsCombineWeapon"]);
            ulong weapon = Follow(inventory, combined ? "CombineWeaponOnHand" : "WeaponOnHand");
            ulong data = Follow(weapon, "WeaponData");
            return data == 0 ? 0 : mem.ReadInt(data + offsets["WeaponID"]);
        }

        private int ReadHealth(ulong player)
        {
            ulong data = Follow(player, "Player_Data");
            ulong list = Follow(data, "ReplicationDatas");
            if (list == 0) return 0;

            ulong item = mem.ReadArrayItem(list, offsets["HealthReplicationDataIndex"]);
            return item == 0 ? 0 : mem.ReadInt(item + offsets["ReplicationDataValue"]);  // LIKELY an int
        }
    }
}
