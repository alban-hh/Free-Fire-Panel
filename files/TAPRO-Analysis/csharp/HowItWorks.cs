// TAPRO V.3 explained as C#.
//
// This is a READING version, not the original source and not a working cheat:
//  - names are mine, because the compiled C++ lost the real ones
//  - IGuestMemory has no implementation, so nothing here can touch a game
//  - parts that change the game are described in comments only
//
// Addresses in comments are from TEJASV7A.dll unless another file is named.
// The fake lag tool was written in C#, so its near-original code is in
// ..\decompiled\RuntimeBroker_FakeLag\

using System;
using System.Collections.Generic;

namespace TaproExplained
{
    // ---------------------------------------------------------------
    // 1. READING THE GAME'S MEMORY
    // ---------------------------------------------------------------

    // Stands in for the functions the DLL borrows from BstkVMM.dll.
    public interface IGuestMemory
    {
        // PGMPhysGCPtr2GCPhys: Android address -> VM physical address
        bool TryTranslate(ulong virtualAddress, out ulong physicalAddress);

        // PGMPhysRead: read VM physical memory
        bool TryReadPhysical(ulong physicalAddress, byte[] buffer, int offset, int count);
    }

    public class GuestReader
    {
        private const int PageSize = 0x1000;
        private readonly IGuestMemory memory;

        public GuestReader(IGuestMemory memory) { this.memory = memory; }

        // The same pattern appears all over the DLL, for example 0x180010670.
        // Memory pages (4 KB) can sit in different places, so a read that
        // crosses a page border is split and each part translated separately.
        public bool TryRead(ulong address, byte[] result)
        {
            int done = 0;
            while (done < result.Length)
            {
                ulong current = address + (ulong)done;
                int leftInPage = PageSize - (int)(current & 0xFFF);
                int count = Math.Min(leftInPage, result.Length - done);

                ulong physical;
                if (!memory.TryTranslate(current, out physical) || physical == 0) return false;
                if (!memory.TryReadPhysical(physical, result, done, count)) return false;
                done += count;
            }
            return true;
        }

        // V7A = 32-bit game, so a pointer is 4 bytes. 0 means "failed".
        public uint ReadPointer(ulong address)
        {
            byte[] b = new byte[4];
            return TryRead(address, b) ? BitConverter.ToUInt32(b, 0) : 0;
        }

        public bool ReadBool(ulong address)
        {
            byte[] b = new byte[1];
            return TryRead(address, b) && b[0] != 0;
        }

        public short ReadShort(ulong address)
        {
            byte[] b = new byte[2];
            return TryRead(address, b) ? BitConverter.ToInt16(b, 0) : (short)0;
        }

        // How it recognises libil2cpp.so: every Linux binary starts with 7F 45 4C 46.
        public bool IsElf(ulong address)
        {
            byte[] b = new byte[4];
            return TryRead(address, b) && BitConverter.ToUInt32(b, 0) == 0x464C457F;
        }
    }

    // How it gets the VM handle (0x1800022d0):
    //   1. hook PGMPhysRead and PGMPhysSimpleWriteGCPhys
    //   2. BlueStacks calls one of them; argument 1 is the VM handle, so save it
    //   3. remove both hooks (it waits 3 seconds at most)

    // ---------------------------------------------------------------
    // 2. V8A ONLY: DOING THE ADDRESS TRANSLATION ITSELF
    // ---------------------------------------------------------------

    // TEJASV8A.dll 0x180002df0. Standard x64 page tables:
    // four lookup tables, each indexed by 9 bits of the address.
    public static class PageWalker
    {
        private const ulong AddressMask = 0xFFFFFFFFFF000;

        public static ulong Translate(Func<ulong, ulong> readPhysical64, ulong cr3, ulong address)
        {
            ulong table = cr3 & AddressMask;
            int[] shifts = { 39, 30, 21, 12 };

            foreach (int shift in shifts)
            {
                ulong index = (address >> shift) & 0x1FF;
                ulong entry = readPhysical64(table + index * 8);
                if ((entry & 1) == 0) return 0;               // not present

                bool largePage = (entry & 0x80) != 0;
                if (shift == 30 && largePage)                 // 1 GB page
                    return (entry & 0xFFFFFC0000000) | (address & 0x3FFFFFFF);
                if (shift == 21 && largePage)                 // 2 MB page
                    return (entry & 0xFFFFFFFE00000) | (address & 0x1FFFFF);

                table = entry & AddressMask;
            }
            return table | (address & 0xFFF);
        }
    }

    // ---------------------------------------------------------------
    // 3. THE HARDCODED OFFSETS (0x180001e20). Full list: 02-OFFSETS.md
    // ---------------------------------------------------------------

    public enum Edition { Normal = 0, MaxIndia = 1, MaxGlobal = 2 }

    public class Offsets
    {
        public uint InitBase;
        public uint Knocked;

        public const uint StaticData = 0x5C;
        public const uint CurrentMatch = 0x50;
        public const uint LocalPlayer = 0x94;
        public const uint PlayerList = 0x6C;
        public const uint IsBot = 0x364;
        public const uint IsDead = 0x50;
        public const uint HealthData = 0x48;

        public static Offsets For(Edition edition)
        {
            switch (edition)
            {
                case Edition.MaxIndia:  return new Offsets { InitBase = 0xA278514, Knocked = 0xDB0 };
                case Edition.MaxGlobal: return new Offsets { InitBase = 0xA27CC8C, Knocked = 0xDB0 };
                default:                return new Offsets { InitBase = 0xA150120, Knocked = 0xDA8 };
            }
        }
    }

    // ---------------------------------------------------------------
    // 4. THE MAIN LOOP (0x18000ce40), simplified
    // ---------------------------------------------------------------

    public class Player
    {
        public uint Address;
        public bool IsBot;
        public bool IsDead;
        public bool IsKnocked;
        public short Health;
    }

    public class PlayerScanner
    {
        private readonly GuestReader reader;
        private readonly Offsets offsets;

        public PlayerScanner(GuestReader reader, Offsets offsets)
        {
            this.reader = reader;
            this.offsets = offsets;
        }

        public List<Player> Scan(ulong il2cppBase)
        {
            var players = new List<Player>();

            // Follow the pointers. Any 0 means "not in a match, try later".
            uint gameClass = reader.ReadPointer(il2cppBase + offsets.InitBase);
            if (gameClass == 0) return players;
            uint staticData = reader.ReadPointer((ulong)gameClass + Offsets.StaticData);
            if (staticData == 0) return players;
            uint game = reader.ReadPointer(staticData);
            if (game == 0) return players;
            uint match = reader.ReadPointer((ulong)game + Offsets.CurrentMatch);
            if (match == 0) return players;
            uint me = reader.ReadPointer((ulong)match + Offsets.LocalPlayer);

            // The player list is a normal C# Dictionary, because the game is Unity.
            uint dictionary = reader.ReadPointer((ulong)game + Offsets.PlayerList);
            if (dictionary == 0) return players;
            uint count = reader.ReadPointer((ulong)dictionary + 0x10);
            uint entries = reader.ReadPointer((ulong)dictionary + 0x0C);
            if (entries == 0 || count == 0 || count > 1000) return players;

            for (uint i = 0; i < count; i++)
            {
                ulong entry = (ulong)entries + 0x10 + i * 0x10;   // skip the array header
                uint hash = reader.ReadPointer(entry);
                uint address = reader.ReadPointer(entry + 0x0C);
                if ((hash & 0x80000000) != 0) continue;           // empty slot
                if (address == 0 || address == me) continue;

                players.Add(new Player
                {
                    Address = address,
                    IsBot = reader.ReadBool((ulong)address + Offsets.IsBot),
                    IsDead = reader.ReadBool((ulong)address + Offsets.IsDead),
                    // The DLL combines this with bone heights to be sure.
                    IsKnocked = reader.ReadShort((ulong)address + offsets.Knocked) != 0,
                    Health = ReadHealth(address)
                });
            }
            return players;
            // After this the DLL also reads bones, team and the camera matrix,
            // then draws lines, boxes and skeletons on its overlay window.
        }

        private short ReadHealth(uint player)
        {
            uint a = reader.ReadPointer((ulong)player + Offsets.HealthData);
            if (a == 0) return 0;
            uint b = reader.ReadPointer((ulong)a + 0x08);
            if (b == 0) return 0;
            uint c = reader.ReadPointer((ulong)b + 0x10);
            if (c == 0) return 0;
            return reader.ReadShort((ulong)c + 0x10);
        }
    }

    // ---------------------------------------------------------------
    // 5. WHAT IT CHANGES IN THE GAME (description only)
    // ---------------------------------------------------------------
    //
    // Hitbox swap  0x180004310  Reads the "hips" and "head" pointers next to each
    //                           other and swaps them. Put back when switched off.
    // Aim method 1 0x180009620  While you shoot: overwrite one pointer in the nearest
    //                           enemy, remember the old value, restore it afterwards.
    // Aim method 2 0x18000a490  Check the numbers are valid, normalise the rotation,
    //                           write 16 bytes over your player's aim rotation.
    // Brazil logo  0x18000c530  Overwrite 4 game functions with "return N;".
    // Ghost        0x180004950  See below.

    public static class GhostHack
    {
        // Runs inside hooked sendto / WSASendTo / WSASend.
        // true = drop the packet but tell the game it was sent.
        public static bool ShouldDrop(bool ghostOn, bool isUdp, bool isLocal, int port,
                                      int size, long millisecondsSinceStart)
        {
            if (!ghostOn || !isUdp || isLocal || port == 53) return false;

            // Every 2.5 s there is a 0.7 s window where small packets get through.
            bool window = millisecondsSinceStart % 2500 >= 1800;
            bool smallPacket = size >= 1 && size <= 36;
            return !(window && smallPacket);
        }
    }

    // ---------------------------------------------------------------
    // 6. THE FAKE FPS COUNTER (zzz.dll 0x1800011e0 and 0x1800015d0)
    // ---------------------------------------------------------------

    public class FakeFps
    {
        private readonly Random random = new Random();
        private readonly int target;

        public FakeFps(int cpuThreads, int ramGigabytes)
        {
            if (cpuThreads < 5) target = ramGigabytes >= 8 ? 185 : 168;
            else if (cpuThreads < 9) target = ramGigabytes >= 16 ? 280 : 240;
            else target = 354;
        }

        // Runs every time BlueStacks formats a text containing "FPS".
        public string Format()
        {
            // Mostly a small wobble, sometimes a bigger dip, so it looks real.
            // (The original has its own random function; 85% is my reading of it.)
            int fps = random.Next(100) < 85
                ? target - random.Next(4)
                : target - random.Next(7) - 6;
            return string.Format("FPS {0,3}", fps);
        }
    }

    // ---------------------------------------------------------------
    // 7. THE HARDWARE ID (loader.exe 0x14004f2e0)
    // ---------------------------------------------------------------

    public static class HardwareId
    {
        // Input is built from the PC name and the C: drive serial number.
        // The hash is FNV-1a, 64-bit.
        public static string Hash(string input)
        {
            ulong hash = 0xCBF29CE484222325;
            foreach (char c in input)
            {
                unchecked { hash = (hash ^ (byte)c) * 0x100000001B3; }
            }
            return hash.ToString("x16");
        }
    }
}
