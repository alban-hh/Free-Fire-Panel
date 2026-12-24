# Aimbot notes (current + lessons)

## Current aimbot — safe collider swap ONLY (v1.5.0)
- Only method kept: swaps `LockedAimingCollider` (`target + 0x54`) to `HeadCollider` (`target + 0x528`) on alive non-team non-knocked enemies while active. **Game's own aim-assist** aims — we never write player rotation/camera.
- Restores originals on stop / toggle off / unfocus / lobby. `failures` cap (15 failed restore tries) drops dead/unreachable targets instead of hammering them forever.
- Menu conditions (`UpdateAimbotCommand`): ESP on, `Aimbot (auto)` on, `STATE_IN_MATCH`, `playerCount > 0`, `snapshot_.pid == targetPid_`, game window visible & not minimized, foreground is game or menu pid. Reader `requestTick` freshness window = 500 ms.
- No 360 auto-aim: game's own aim-assist only locks inside its normal cone.

## Retired in v1.5.0: Rage rotation write (`AimRotation` at `local + 0x480`) — SHADOW BAN RISK
- History:
  - v1.4.0 rotation write snapped cleanly but aimed at ground because `camPos` formula didn't divide by view-row squared lengths (`|R|²≈0.535`, `|U|²≈3.0`).
  - v1.4.2 swap-based Rage (`LockedAimingCollider` + `Hip` slot `0x4E0` swap) worked safely but user found it too close to normal aimbot.
  - v1.4.3 fixed `camPos` with row-scale normalization + verified unit quaternion layout at runtime (matched basis axis via `RotVec(q, basis)` dot camera forward `F=(view[3],view[7],view[11])` >= 0.85) -> **head lock worked reliably**. Later v1.4.5 added degree FOV cone (`5..360°`, 3D `dot(camFwd, dir)` vs `cos(deg/2)`).
  - Known wall issue: used `FLAG_VISIBLE` (`avatarInfo + 0x99`) which is model-active, NOT line-of-sight -> also locked behind walls. Never finished LOS byte sampling (sampler added v1.4.4, removed v1.5.0).
- **Outcome: right after testing rotation Rage, account stopped getting matchmaking games for 5+ min across all modes (user judged it a shadow ban / silent queue restriction).**
- Lesson: writing local `AimRotation` 60x/sec produces impossible instant snap telemetry on the player's own aim stream — high server-side detection signal compared to collider swap where game itself generates aim. Keep rotation writes OUT of product.

## Detection notes for future decisions
- `FFReader.dll` itself lives inside `HD-Player.exe` and writes guest memory via `PGMPhysSimpleWriteGCPhys` / `PGMR3PhysWriteExternal`. Nothing can be guaranteed ban-proof — even collider swap writes game state and host DLL exists in emulator process.
- If testing fresh accounts: test without Rage; if fresh account also gets shadow-queued quickly with safe swap alone, suspect host module detection or emulator/IP flag rather than aim telemetry.
- Shadow queue on an already-flagged account typically does not clear just by turning features off — test with fresh account when checking if a method is clean.
- `SHARED_VERSION = 5` in v1.5.0 with clean pre-Rage `AimCommand` (`held`, `reserved`, `requestTick`) — bump version on any struct layout change.
