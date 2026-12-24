# BlueStacks / MSI App Player & injection notes

## Driver protection (`BstkDrv_msi5.sys`)
- Driver registers `ObRegisterCallbacks` protection on `HD-Player.exe`.
- Direct `OpenProcess` from our exe returns a handle with VM access stripped (`VirtualAllocEx` / `RPM` fail err 5). Module Toolhelp snapshot also fails err 5.
- Protection becomes strict **after boot (~1 min in)**. Early after emulator process start, injection works.
- Driver strings reference `\System32\svchost.exe`, `\explorer.exe`, `HD-Player.exe`, etc., but after protection arms we measured `OpenProcess` err 5 even inside `svchost` and `explorer`. So bridge injection should happen **early after emulator start**.

## What worked
- `InjectLibrary` enables `SeDebugPrivilege`, tries direct `LoadLibraryW` injection, falls back to `FFBridge.dll` via a writable `svchost.exe` (`src/menu/Injector.cpp`, `src/menu/BridgeDll.cpp`).
- Bridge finds `FFReader.dll` next to itself and `LoadLibraryW`s it into `HD-Player.exe`, then `FreeLibraryAndExitThread`.
- Menu auto-injects in `ConnectionTick` when window `"MSI App Player"` on `HD-Player.exe` appears.

## Gotchas hit
1. **UAC prompts spammed user on RDP**: user clicks/cancels prompts over RDP -> minimize elevated relaunches, batch them in a single `.cmd`.
2. **LoadLibrary same-name collision**: injecting a second different DLL also named `FFReader.dll` from another folder made Windows return the ALREADY-loaded `FFReader.dll` handle instead of running our new `DllMain`. Always use a distinct module name for side test DLLs.
3. **Loader cannot replace `FFReader.dll` in running emulator**: `LoadLibraryW` bumps refcount; `DllMain` does not run again. Every new reader DLL requires **restarting MSI App Player** to actually load it.
4. **Stale shared mapping after emulator restart**: menu held `Local\FFX_ExternalShared_v1` open, so `shared_.Open()` kept succeeding on a dead reader's mapping and skipped injection. Fixed in v1.1.4:
   - Menu checks `state.pid == targetPid_` on shared memory, and heartbeat freshness (`<=3000 ms`) for ALL states.
   - Wrong pid / dead mapping -> close mapping and reconnect.
   - Cooldown 3s before retry, 12s after successful injection so reader has time to initialize.

## Graceful close/lobby handling (v1.1.4)
- Reader checks VM running before reads/writes; on VM stop publishes `STATE_WAITING_VM`, clears page cache, re-captures VM handle on recovery.
- On chain failure rescan after 200 failures; rescan aborts quickly if VM stops (`Cr3ForCpu` / `ReadPhysical` return 0/false when VM not ready).
- Lobby (`match == 0` or `MatchStatus != 1`) publishes `STATE_IN_LOBBY` with `playerCount = 0` and resets aimbot swaps.
