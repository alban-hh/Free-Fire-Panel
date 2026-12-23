# How Matrix gets into BlueStacks

I read the files without running them.

- **PROVEN**: seen in machine code or in the file itself
- **STRONG**: the names and texts in their code show it, but I did not see the exact code
- **UNKNOWN**: could not tell

## The big picture

```
svchost.exe  (Python menu, outside BlueStacks)
   |
   |-- 1. edits HD-Player.exe memory from outside ... old-style headshot, no recoil
   |
   |-- 2. puts DLLs inside HD-Player.exe
   |        Mtx.dll ........ ESP + aimbot ("External")
   |        chams DLLs ..... coloured players
   |
   |-- 3. root inside Android (HD-Adb + BlueStacks' own su)
            finds the game, installs the certificate, sets the proxy
```

No kernel driver was found in the files. The "Kernel Handshake Protocol" text is only a status message.

## Step by step: from opening the game to boxes on screen

### Before the match (STRONG)

1. You open BlueStacks and Free Fire, then press Start in Matrix.
2. Matrix asks Android, through ADB with root, where `libil2cpp.so` (the game's code) is loaded. This **base address** can change every launch, so it can't be hardcoded.
3. It checks the game version and picks the matching offsets.
4. It loads `Mtx.dll` into `HD-Player.exe` and sends it the base address and game version.

### Where the first address comes from

Every jump needs a starting point. It is made of two parts:

```
start address = base address     + fixed offset
                (new each launch)  (same for one game version)
```

**Part 1: the base address.** Android keeps a list for every running program of which file is loaded where: `/proc/<pid>/maps`. Matrix reads it through ADB with root:

1. `pidof` with the game's package name gives the game's process number.
2. It searches that process's `maps` for `libil2cpp.so`. The line looks like this (made-up numbers):
   `8a000000-94800000 r-xp ... /lib/arm/libil2cpp.so`
3. The first number is the base address.
4. The folder name in the same line (`arm` or `arm64`) tells it 32-bit or 64-bit.
5. The menu sends the address to `Mtx.dll` with the `base_module` command.

Root is needed because Android doesn't let normal programs read another program's list. (STRONG: the shell command is in their Python code as text)

**Part 2: the fixed offset.** `GameFacadeTypeInfoOffset` from their JSON, picked by game version. For build 2019121489, 32-bit, it is `0xA3E7334`.

**Where do they get that number?** Matrix doesn't work it out while running. It is typed into their JSON, or LIKELY sent by their server. The makers must have found it earlier by studying the game's files. How they did it is not in the program, so this is the usual way, LIKELY theirs too:

1. The game is made in Unity. Its C# code is turned into machine code (IL2CPP) and stored in `libil2cpp.so`.
2. The class and field names are not lost. Unity needs them, so they are in a second file, `global-metadata.dat`.
3. Public tools such as Il2CppDumper combine the two files and list every class, its fields and their offsets.
4. In that list they look up `GameFacade`. The name in Matrix's JSON, `GameFacadeTypeInfoOffset`, fits how these tools name things: `..._TypeInfo`.

After a game update, the file is built again and things move, so they have to repeat this.

**What is that number for?** There are two kinds of offsets:

| | `0xA3E7334` | `0x4DC` (head) |
|---|---|---|
| Counted from | The start of the game's code file | The start of one player object |
| Points to | The `GameFacade` class | That player's head bone |
| How many exist | One in the whole game | One per player |
| Answers | "Where do I start?" | "Where in this player is the head?" |

`0xA3E7334` knows nothing about players. It is the front door. Players are created during a match at new places every time, so their addresses can't be typed in. `GameFacade` is always at the same spot in the file, and it leads to them.

In C# terms, it works like a static class:

```csharp
static class GameFacade { public static Game CurrentGame; }   // always findable
class Player { public Bone Head; public bool IsDead; }        // many, anywhere in memory
```

**How does it know who is who?** The game already keeps track, Matrix only reads it:

| Question | Where it looks |
|---|---|
| Which one is me? | `LocalPlayer` in the match |
| Who else is there? | `DictionaryEntities`, the list of players. It skips the one that is you |
| Friend or enemy? | `Avatar_Data_IsTeam`, a yes/no on each player |
| Dead? | `Player_IsDead`, a yes/no |
| What name? | `Player_Name` |

**Together, with the made-up base:**

```
0x8A000000 + 0xA3E7334 = 0x943E7334
```

At that spot is a pointer to `GameFacade`. From there the jumps below begin.

**TAPRO does it differently:** it doesn't ask Android. It searches the emulator's memory for `libil2cpp.so`, then adds its own fixed offset. If that offset is wrong, it can search for a new one.

### Finding everything

Example: 32-bit, `com.dts.freefireth`, build 2019121489. Every step reads a pointer, then goes there.

| Step | Read at | Name in their JSON | Gets |
|---|---|---|---|
| 1 | base + `0xA3E7334` | `GameFacadeTypeInfoOffset` | GameFacade, the main address |
| 2 | + `0x5C` | `Il2CppStaticFields` | Its static fields |
| 3 | + `0x0` | `CurrentGame` | Current game |
| 4 | + `0x50` | `CurrentMatch` | Current match |
| 5 | match + `0x94` | `LocalPlayer` | Your player |
| 6 | game + `0x6C` | `DictionaryEntities` | List of all players |

- In C# terms: `GameFacade.CurrentGame.CurrentMatch.LocalPlayer`. Each dot is one pointer read.
- Between steps 4 and 5 it checks that `MatchStatus` is 1.
- If there is no local player, it uses `CurrentObserver`, then `ObserverPlayer`: the player you are watching.
- The offsets and the order of the names are PROVEN (`0x38D000` and `0x38CED0` in `Mtx.dll`). Adding the base in step 1 and starting from "game" in step 6 are LIKELY.

### The whole arrow: from the front door to an enemy's head

32-bit, build 2019121489. **The offsets are real. The addresses are made up**, because they are different every launch.

| # | Name | Offset | Read at | Finds there |
|---|---|---|---|---|
| 1 | `GameFacadeTypeInfoOffset` | `0xA3E7334` | `0x8A000000` + offset = `0x943E7334` | `0xB1000000` = GameFacade |
| 2 | `Il2CppStaticFields` | `0x5C` | `0xB100005C` | `0xB2000000` = static fields |
| 3 | `CurrentGame` | `0x0` | `0xB2000000` | `0xB3000000` = current game |
| 4 | `DictionaryEntities` | `0x6C` | `0xB300006C` | `0xB4000000` = player list |
| 5 | (one entry of the list) | - | inside the list | `0xC5000000` = one enemy |
| 6 | `Head` | `0x4DC` | `0xC50004DC` | `0xC6000000` = head bone |
| 7 | `TransformAccess` | `0x1C` | `0xC600001C` | position data, which gives X, Y, Z |

The rule is always the same: **address + offset, read what is there, and that is the next address.**

Steps 5 to 7 are repeated for every player. For another body part, only step 6 changes: `Neck` is `0x4E4`, `Hip` is `0x4E0`.

Starting step 4 from "game" is LIKELY. Step 7 is shortened: the real function (`0x398360`) also uses `TransformOffset` (`0x18`) and does some math to get the final position.

### The loop

1. Read the camera's view matrix: your player, `FollowCamera`, `Camera`, `ViewMatrix`.
2. For each player, read name, health, team, weapon and bones.
3. Turn 3D positions into 2D screen points with the matrix.
4. Draw boxes, lines and names on a see-through window on top.
5. Start again.

If a step gives 0, for example in the lobby, it stops there and tries again later.

### Where PGM comes in

PGM is the part of BlueStacks' VM engine that manages Android's memory. It is **not a dump**. Each step above is a tiny read, often 4 or 8 bytes:

1. Matrix asks what is at an Android address.
2. `PGMPhysGCPtr2GCPhys` finds where that is in the VM's physical memory.
3. `PGMPhysRead` copies just those bytes.

PGM doesn't know what a player is. The offsets give the bytes meaning.

The same flow as readable C#: `code\MatrixReader.cs`.

## Way 1: from outside

- Uses `pymem`, a public Python library, to open `HD-Player.exe` and search it for byte patterns. (STRONG)
- Writes new values over the matches: headshot, no recoil, fast weapon switch, speed. (STRONG)
- `MatrixMem.dll` (`tcl.bin`) is a tiny helper with one job: `ZwWriteVirtualMemory`, called **directly** instead of through Windows' normal function. (PROVEN)
  - It looks the call up by a scrambled number, `0x1d8ef0e9`. I ran the same formula over Windows' own function names and got that one match.
  - LIKELY reason: security tools and anti-cheats often watch the normal function. This skips it.

## Way 2: DLL inside BlueStacks (the main one)

1. Copies three files under new names: `cimgui.dll`, `Qt5CoreInit.dll`, `Qt5CoreUi.dll`. The last one is LIKELY `Mtx.dll`. (STRONG)
2. Loads them into `HD-Player.exe`. The bundled `pymem` has the classic method: `VirtualAllocEx`, `WriteProcessMemory`, `CreateRemoteThread`, `LoadLibrary`. (STRONG)
3. `Qt5CoreInit.dll` starts a thread at `0x180001000`. It finds `Qt5CoreUi.dll` and calls its `ImportInt` function. That starts the cheat. (PROVEN)
4. `Mtx.dll` uses functions from `BstkVMM.dll`, **BlueStacks' own virtual machine engine**. (PROVEN that it lists them)

| Function | Job |
|---|---|
| `VMMGetCpuById` | Get the virtual CPU |
| `PGMPhysGCPtr2GCPhys` | Turn an Android address into a physical one |
| `PGMPhysRead` | Read game memory |
| `PGMPhysSimpleWriteGCPhys` | Write game memory |

**This is the same trick TAPRO uses.** TAPRO briefly hooks `PGMPhysRead` to get the VM handle. How Matrix gets the handle is UNKNOWN.

**How many are used at a time?** 4 in total, but not all at once:

- **ESP**: translate the address, then read. 2 functions for each read.
- **Aimbot and speed**: the same, plus translate and write.
- `VMMGetCpuById` gets the virtual CPU that the translation needs.

They are not an official API for other programs. They are internal functions BlueStacks uses to run Android.

### Calling or hooking?

People say "hook" for everything, but these are two different things:

| | Calling | Hooking |
|---|---|---|
| What it is | You use a function | You change a function, so your code runs when **someone else** calls it |
| Everyday example | You phone someone | You tap their phone line |
| In C# | `File.ReadAllBytes(path)` | Like replacing `ReadAllBytes` with your own version for the whole program |
| Changes the original code? | No | Yes, usually its first bytes |

How a hook usually works:

1. Save the first bytes of the function.
2. Replace them with a jump to your own code.
3. When the program calls the function, your code runs first and sees everything passed to it.
4. Your code runs the original, so nothing seems wrong.
5. To unhook, put the saved bytes back.

**Who does what here:**

- **Matrix calls** the 4 functions. I saw no hook on them. How it gets the VM handle is UNKNOWN, so a hook there can't be ruled out.
- **TAPRO does both.** The functions need a handle that says which VM to use, and TAPRO doesn't have it. So it hooks `PGMPhysRead`, waits until BlueStacks calls it, copies the handle, and removes the hook. After that it only calls.

**Injection is a third thing**: getting the DLL into `HD-Player.exe` in the first place. The order is inject, get the handle, then call.

### How the menu talks to the DLL

The menu connects to the DLL over a local network socket and sends commands starting with `MTX1`. Examples: `espbox true`, `aimxbot true`, `fov_distance`, `speedvalue`. The menu side is encrypted by a function named `enc_dec_external`. (STRONG, port UNKNOWN)

### What the DLL does

These method names are still in the file (PROVEN that they exist):

- `FindClosestTarget`, `WorldToScreen`, `DrawFovCircle`, `DrawCorneredBox`
- `AimAtTargetUsingHeadxCollider`, `AimAtTargetBrutal`
- `SetPlayerSpeedHack`, `SetNoRecoil`, `SetIgnoreKnocked`, `SetWeaponEspMode`
- `SetStreamerEsp` with `SetWindowDisplayAffinity`: hides the overlay from recordings

## Way 3: root inside Android

- Uses BlueStacks' `HD-Adb.exe` and its built-in `su`. (STRONG)
- Reads `/proc/<pid>/maps` to find where `libil2cpp.so`, the game's code, is loaded. (STRONG)
- Reads the game's version so it can pick the right offsets. (STRONG)
- The "emulator bypass" also installs the certificate and proxy. See `REPORT.md`, section 2.

## Where the offsets come from

- **Built in**, as plain JSON inside `Mtx.dll`: 4 game builds, 32-bit and 64-bit, 114 names each. Full list in `OFFSETS.md`. (PROVEN)
- **The server can probably replace them.** The Python code has `external_offset_response` and `override_offsets`, and the first is also in the login code. (STRONG)

So after a game update they may only need to change their server. TAPRO has to upload a new DLL.

## TAPRO or Matrix?

| | TAPRO | Matrix |
|---|---|---|
| Menu | C++ | Python |
| ESP DLL | C++ | C# (NativeAOT) |
| Reads the game through | `BstkVMM.dll` | `BstkVMM.dll` |
| Offsets | Built in | Built in, server can LIKELY replace them |
| Finds the game's code | Searches memory | Asks Android as root |
| Outside writes | Normal calls | Also a direct system call |

## Not checked

- Most `Mtx.dll` functions. I followed the main read loop, but not the aimbot or drawing code line by line.
- The exact Python code. Nuitka turned it into machine code.
- Nothing was tested in a running BlueStacks
