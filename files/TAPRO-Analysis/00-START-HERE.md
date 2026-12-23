# TAPRO V.3: start here

**What it is:** a paid Free Fire cheat for BlueStacks / MSI App Player.
Names inside it: Tejas Army, Strike Hub, Marco Xiters.

## The 60-second version

1. `loader.exe` is the menu. It asks for admin, logs in, and downloads DLLs from GitHub.
2. The simple aimbot edits emulator memory **from outside** (no DLL).
3. The ESP is a **DLL inside `HD-Player.exe`**. It uses BlueStacks' own VM engine to read the game.
4. Chams are a DLL that hooks **OpenGL** draw calls.
5. Kernel drivers are **not** used for hooking.
6. The "FPS boost" **fakes the FPS number**.

## Is it malware?

I found no password stealer, wallet stealer or remote control code.
That is not a guarantee: see "What I did not check" in the full report.

It is still risky: it runs as admin, runs downloaded files, and the author can swap those files at any time.

## Files here

| File | What |
|---|---|
| `01-FULL-REPORT.md` | How everything works, with addresses |
| `02-OFFSETS.md` | All game offsets, for V7A and V8A |
| `csharp\HowItWorks.cs` | The logic as readable C# |
| `clean\TejasEsp_Clean.cpp` | The ESP's reading and skeleton code, rewritten as short clean C++ |
| `decompiled\` | Raw Ghidra C output, plus the real C# of the lag tool |

## Labels used

- **PROVEN**: seen directly in the code
- **LIKELY**: fits the code, but I am inferring the meaning
- **UNKNOWN**: I could not tell
