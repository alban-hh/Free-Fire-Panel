# Bani Regedit — notes index

External Free Fire panel for **MSI App Player** (`BlueStacks_msi5` 5.22, instance `Pie64`).
Game build: `1.135.1` / `2019121489`, 32-bit ARM (`armeabi-v7a`) inside x86-64 Android.

## Components
- `BaniRegedit.exe` — native ImGui (`imgui-menu` shell) menu + GDI click-through overlay ESP + injection + shared-memory client.
- `FFReader.dll` — runs inside `HD-Player.exe` (the emulator process, never injected into Free Fire directly). Reads/writes Android guest memory via `BstkVMM.dll` physical functions.
- `FFBridge.dll` — injected into `svchost.exe` via `LoadLibraryW` remote thread, then injects `FFReader.dll` into `HD-Player.exe` and unloads itself.

## Build / run rules
- Build from Git Bash: `MSYS_NO_PATHCONV=1 cmd.exe /c build.cmd`.
- MSVC vcvars path: `C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat`.
- Locked running files (`BaniRegedit.exe`, `FFReader.dll` mapped in `HD-Player.exe`) cannot be overwritten by linker, **but CAN be renamed** on the same volume. Move them to Temp before building.
- `build.cmd` wipes `build/` every run — never store restart scripts in `build/`.
- `Stop-Process` from medium-IL shell fails on elevated processes -> kill via elevated `taskkill` (`Start-Process cmd.exe -Verb RunAs`).
- Never run `Write`/`Edit` and a `Bash` that depends on that file in the same parallel tool block (races).
- Git branch is `master` (there is no `main` on GitHub). Repo: `alban-hh/Free-Fire-Panel`.

## Notes files
- `notes/blue-stacks-and-injection.md`
- `notes/vmm-memory-and-crash.md`
- `notes/esp-and-player-chain.md`
- `notes/aimbot-and-rage.md`
- `notes/menu-and-ui.md`
