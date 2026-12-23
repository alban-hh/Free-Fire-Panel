# TAPRO V.3: full report

Everything here comes from reading the files (static analysis). I did not run the loader or any DLL.
You ran the loader yourself, and I checked what it left behind.

Addresses are the ones Ghidra shows. The loader starts at `0x140000000`, DLLs at `0x180000000`.

---

## 1. Who does what

```
loader.exe  (menu, login, downloads, simple aimbot)
  |
  |-- reads/writes HD-Player.exe memory from outside
  |-- injects TEJASV7A.dll or TEJASV8A.dll     -> ESP + stronger aimbot
  |-- injects ChamsController.dll / Chams.dll  -> coloured players
  |-- injects zzz.dll                          -> "FPS boost"
  |-- drops opengl32.dll next to HD-Player.exe -> ReShade
  |-- runs RuntimeBroker.exe as admin          -> fake lag
  |-- can replace the BlueStacks kernel driver
```

| File | Built | What it is |
|---|---|---|
| `loader.exe` | 2026-12-22 | C++ and ImGui menu. Project name `STRIKE HUB` |
| `TEJASV7A.dll` | 2026-12-22 | ESP for 32-bit games |
| `TEJASV8A.dll` | 2026-12-22 | ESP for 64-bit games |
| `ChamsController.dll` | 2025-10-01 | Chams. Internal name `FFHDR` |
| `Chams.dll` | 2024-02-04 | Older chams, by someone using the name `D0NN3T` |
| `opengl32.dll` | 2025-02-20 | Unsigned build of ReShade |
| `RuntimeBroker.exe` | date is fake (2103) | C# lag tool, internal name `FakeLagConsole` |
| `zzz.dll` | 2026-11-15 | "FPS boost", internal name `STKFPSBOOSTER` |

Build dates come from the file headers and can be faked.

---

## 2. What it downloads and when

All from `github.com/a67467337-create/paid/releases/download/1.0/`

| File | When | Saved to |
|---|---|---|
| `update.txt`, `TEJASV7A.dll`, `TEJASV8A.dll` | At startup | `%APPDATA%\ESPBYTA` |
| `WELCOME.wav`, `AIMBOT.wav` | At startup | `%APPDATA%\TejasSound` |
| `opengl32.dll`, `Chams.dll` | Chams install | Emulator folder |
| `ChamsController.dll` | Chams START | Emulator folder |
| `zzz.dll` | FPS boost | Emulator folder |
| `RuntimeBroker.exe` | Fake lag | Temp folder |

The first two rows were confirmed on your VM. The two DLLs there were identical to the ones analysed.

The menu also links to game and emulator downloads on MediaFire. I did not download those.

---

## 3. How it hooks BlueStacks

### 3a. Simple aimbot: outside, no DLL (PROVEN)

| Step | Where |
|---|---|
| Find `HD-Player.exe`, open it with rights `0x438` (read, write, query) | `FUN_140058200` |
| List readable memory regions with `NtQueryVirtualMemory` | `FUN_1400556a0` |
| Read 256 KB chunks with `NtReadVirtualMemory`, search a byte pattern | `FUN_140055840` |
| Swap two 4-byte values at each match | `FUN_140054180` |
| Write patched bytes for the sniper scope and switch mods | `FUN_14005a370` |

**In plain words:** each player has a "head hitbox" and a "hips hitbox" pointer. Swap them, and a body shot counts as a headshot. (The swap is PROVEN, the meaning is LIKELY. The names come from the cheat's own config: `HeadNormal`, `HipsNormal`.)

The menu has the same kind of pattern patches for camera, wall hack, speed hack and gun skins.

### 3b. DLL injection (PROVEN)

`FUN_14006b8b0` in the loader. The classic method:

1. `OpenProcess` with full access
2. `VirtualAllocEx`: make space in the emulator
3. `WriteProcessMemory`: write the DLL path there
4. `CreateRemoteThread` on `LoadLibraryA`: the emulator loads the DLL itself

### 3c. ESP: reading the game through the VM engine (PROVEN)

The game runs inside a virtual machine, so its addresses mean nothing to Windows.
The DLL solves that by calling BlueStacks' own VM engine, `BstkVMM.dll`.
It also looks for `VBoxVMM.dll`, `MEmuHPV.dll` and `MuMuVMMVMM.dll`, so other emulators were considered too.

| Function it borrows | Job |
|---|---|
| `VMMGetCpuById` | Get a virtual CPU |
| `PGMPhysGCPtr2GCPhys` | Android address to physical address |
| `PGMPhysRead` | Read VM memory |
| `PGMPhysSimpleWriteGCPhys` | Write VM memory |
| `CPUMGetGuestCR3` (V8A only) | Get the page table address |

Steps in V7A:

1. `FUN_180002100` finds those functions.
2. `FUN_1800022d0` hooks `PGMPhysRead` and the write function for up to 3 seconds. The first call hands over the **VM handle**. Then both hooks are removed.
3. `FUN_180003280` tries up to 16 virtual CPUs until `libil2cpp.so` is visible. It checks for the bytes `7F 45 4C 46`, the start of every Linux program.
4. `FUN_18000ce40` is the main loop. It follows pointers from `InitBase` to every player.

V8A also walks the page tables itself in `FUN_180002df0` (4 levels, with large page support). BlueStacks' function is the backup.

### 3d. What the main loop reads

```
libil2cpp.so + InitBase
  -> game class -> static data -> game object -> current match
       -> your player   -> camera matrix, position, "is firing"
  -> player list
       -> each player   -> team, dead, bot, knocked, health, bones
```

Then it turns 3D positions into screen positions and draws on a transparent window (`TejasEspOverlay`).
Streamer mode calls `SetWindowDisplayAffinity`, which hides the overlay from screen capture.

### 3e. The ESP DLL also changes the game (PROVEN)

| Menu name | What it writes | Where (V7A) |
|---|---|---|
| AIMBOT - HEX | Swaps or replaces the hitbox pointers | `FUN_180004310` |
| AIMBOT - VISIBLE / RAGE | Two methods, below | `FUN_180009620`, `FUN_18000a7a0` |
| BRAZIL LOGO | Patches 4 game functions to return a fixed number, and sets two values to 2 | `FUN_18000c530` |
| GHOST - HACK | Drops outgoing network packets | `FUN_180005090`, `FUN_180004950` |

- **Aim method 1:** points one object of the nearest enemy at another while you shoot, then restores it.
- **Aim method 2:** writes 16 bytes over your player's aim rotation.
- Which of the two is VISIBLE and which is RAGE: UNKNOWN.
- **Brazil logo:** LIKELY makes the game think you are in the Brazil region.
- **Ghost:** hooks `sendto`, `WSASendTo` and `WSASend`, and tells the game the packets were sent. Small packets still pass during part of each 2.5 second cycle, LIKELY to keep the connection alive. DNS and local traffic are left alone.

### 3f. How the menu talks to the DLL (PROVEN)

Shared memory `Local\StrikeEspMemoryBridge`, 280 bytes, starts with the number `0x5350454D`.

| Offset | Meaning |
|---|---|
| `+0x08` | Game edition |
| `+0x0C` | Command: 1 = hook, 2 = unhook |
| `+0x14` | Status text |
| `+0x94` / `+0x95` / `+0x96` | Line / box / fill box |
| `+0xE6` / `+0x98` | Skeleton / health |
| `+0x99` | Streamer mode |
| `+0x9C` | Max distance |
| `+0xD0` | Heartbeat from the menu. No change for 3 seconds = the DLL turns off |
| `+0xD8`, `+0x107`, `+0x10C`, `+0x10D`, `+0x10E` | Aimbot and ghost switches |
| `+0x108` | Aim FOV |
| `+0x113` | Hitbox choice (0 to 2) |
| `+0x117` | Brazil logo |

### 3g. Chams (PROVEN)

`ChamsController.dll` hooks `glDrawElements`, `glUseProgram` and `glBindTexture` (`FUN_1800013f0`, `FUN_1800094c0`).
Every object the game draws passes through it, so it can recolour players or draw them through walls.
It takes commands over the pipe `\\.\pipe\ChamsControll`.

`Chams.dll` is the older one, with its own small menu ("CHAMS", "GLOW HACK"). Its draw function is `FUN_180056080`:

- It only touches big models (10,000 or more indices) whose shader has a setting called `_AlphaMask`. LIKELY that is how it picks out players.
- It draws those with a changed depth range (`glDepthRange`), LIKELY so they show through walls.

---

## 4. Kernel drivers: why are they there?

**Neither one is used to hook the game or read its memory.**
The loader and the ESP, chams and boost DLLs contain no `DeviceIoControl` call at all, which is how a program normally talks to a driver.
The menu text "RING-0 ANTI-CHEAT / Hypervisor kernel shield" has nothing behind it that I could find.

### BlueStacks driver (`BstkDrv_nxt.sys`, `BstkDrv_msi5.sys`)

- Both have a **valid Microsoft signature**, version `6.1.36.156792`. They are BlueStacks' own files.
- `FUN_140074300` compares your driver's SHA-256 with the bundled one.
- Different? It closes BlueStacks, stops the driver service, overwrites the file and starts it again.
- **Why:** LIKELY to force one version the cheat was tested with. The code does not say, so the real reason is UNKNOWN.
- On your VM: BlueStacks was not in its usual folders, so there was nothing to replace.

### WinDivert (`WinDivert64.sys`)

- A known network driver with a valid signature (Nemea Mjukvaruutveckling AB). It is packed inside `RuntimeBroker.exe`.
- Only used for fake lag.
- Unpacked to `%LOCALAPPDATA%\StrikeHub\FakeLagCache`. That folder was not on your VM.

---

## 5. The extra tools

### Fake lag: `RuntimeBroker.exe`

Hold left click, and incoming UDP packets from ports 10011 to 10019 are held for up to 1 second.
It uses the name of a real Windows process and hides its window.

### "FPS boost": `zzz.dll`

**The number is fake (PROVEN).** `FUN_1800015d0` hooks the Windows text formatting function. When BlueStacks prints "FPS", it swaps in a random number near a target:

| CPU threads | Target | With more RAM |
|---|---|---|
| under 5 | 168 | 185 (8 GB or more) |
| 5 to 8 | 240 | 280 (16 GB or more) |
| 9 or more | 354 | 354 |

It also runs real commands as soon as it is loaded (`FUN_1800011e0`):

- stops Windows Update, BITS, Search, SysMain and telemetry services
- deletes what it can in your Temp folder
- changes registry, network, power plan and boot (`bcdedit`) settings
- closes OneDrive

There was no sign of these changes on your VM.

---

## 6. What it sends out

| Where | What |
|---|---|
| `strikestore.pythonanywhere.com` `/login`, `/verify` | Username and password you type in, hardware ID, PC name |
| same server, `/api/dll/verify` | License key and hardware ID |
| same server, `/api/chat/...` | Support chat, with username, PC name, hardware ID |
| Discord app on your PC | "Playing Free Fire" status |

- **Hardware ID** = a hash of your C: drive serial number and PC name (`FUN_14004f2e0`).
- `Chams.dll` contains a second license system (KeyAuth). **Its key check can never run (PROVEN).** At `0x180059D41` the code only goes there if a value is 1, then at `0x180059ECE` it skips the check unless the same value is 0. Whether someone cracked it or it is just sloppy code: UNKNOWN.
- Its KeyAuth start-up code (`sessionid`, "Initialized") is still reachable, so it LIKELY still contacts `keyauth.win` when loaded.
- **Do not reuse a real password in that login.**

---

## 7. Protection

- No packing or encryption on the code. Text, links and offsets are readable.
- Debugger checks: `FUN_140053190`. Tool name check: `FUN_140053340`.
- It also looks for unknown DLLs inside its own process and closes itself.
- License replies are signed, so the server cannot easily be faked.

---

## 8. Your questions

**Why are several games listed?**
It is one game in three editions: Free Fire, MAX India, MAX Global. Each is a different build with different addresses, so the cheat needs a separate set for each. 32-bit and 64-bit double that.

**Is it vibecoded?** Cannot be proven from compiled files. Evidence of a glued-together product:

- three brand names, and at least three different developer PCs in the debug paths
- two chams DLLs, from 2024 and 2025
- leftover test popup: `SNIPER SCAN - TEST ... Is this working?`
- a fake FPS counter, and "RING-0" marketing text
- a dead license check left inside `Chams.dll`

The VM memory reading is real engineering, or was taken from someone who did it.

---

## 9. What I did not check

- What the login and license servers really do with your data
- The MediaFire downloads
- The bundled drivers' code, beyond signature and version
- Every function in every file: I read the important ones, not all of the roughly 6,000
- `opengl32.dll` beyond identifying it as ReShade: it is unsigned, so I cannot prove it is unmodified
- `Chams.dll`: I read the draw function and the license parts, not the rest
- What is inside `login.dat` (7 bytes): LIKELY the saved login
