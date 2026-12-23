# MSI ESP — Matrix-style native build

**Status:** source builds and offline math tests are checked locally. Live game reads have **not** been tested yet.

## Architecture

- `MsiEspLoader.exe`: external native menu, ADB module-base lookup, standard `LoadLibraryW` injection.
- `MsiEsp.dll`: injected into `HD-Player.exe`, briefly hooks `PGMPhysRead` to capture the VM handle, then unhooks.
- Game reads use `PGMPhysGCPtr2GCPhys` + `PGMPhysRead`, like Matrix.
- ESP only: no game writes, aimbot, login relay, proxy, server, driver, chams, or packet tools.

## Current support

- Free Fire Normal, package `com.dts.freefireth`
- 32-bit game profile, Matrix build `2019121489`
- BlueStacks 5 / MSI App Player running `HD-Player.exe` and `BstkVMM.dll`
- Android root and working `HD-Adb.exe` are required for automatic base lookup.

Do **not** use this profile on MAX, another package, a 64-bit game, or a different build. Wrong offsets produce no ESP or invalid reads.

## Build

Run `build.cmd`. It locates Visual Studio C++ x64 tools, builds both binaries, and runs offline math tests.

## Try on a test account

1. Start MSI/BlueStacks with Android root enabled.
2. Open the matching Free Fire Normal 32-bit build and enter a match.
3. Keep `MsiEspLoader.exe` and `MsiEsp.dll` together.
4. Run the loader as Administrator and click **Find game + inject ESP DLL**.
5. Close the loader to stop the ESP. The worker removes the overlay and self-unloads the DLL after cleanup. If injection was interrupted, restart the emulator before retrying.

## Detection reality

There is no guaranteed “undetectable” cheat. This design avoids game writes, but injection, the temporary MinHook patch, process handles, threads, and the overlay can still be observed. Use a test account and expect game/emulator updates to break offsets and VM internals.

## References

- Matrix analysis in `files/MATRIX-Analysis` for offsets, traversal, and rendering logic.
- Falcon-x64 Android Emulator Hypervisor Memory Hook for the brief `PGMPhysRead` capture technique and MinHook sources.
- TAPRO clean analysis for the 32-bit transform and dictionary layout.

See `THIRD_PARTY_NOTICES.md`.
