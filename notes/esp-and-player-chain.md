# ESP, offsets & player-chain notes

## Chain & field offsets (verified working in build 2019121489)
Source: `src/reader/Offsets.h`, cross-checked with git history `files/MATRIX-Analysis` & `TAPRO-Analysis` (deleted in `2752f11` but retrievable from git).

- `GameFacadeTypeInfo` = `libil2cppBase + 0xA3E7334` (one pointer read -> `Il2CppClass*`).
- `static_fields` = `facade + 0x5C`; `CurrentGame` = `*(statics)` (offset `0`); `CurrentMatch` = `game + 0x50`.
- `MatchStatus` = `match + 0x8C` (must be `1` for match); `LocalPlayer` = `match + 0x94`; observer fallback `match + 0xB4 -> +0x28`.
- Camera: `local + 0x4D4` -> `+0x18` -> `+0x08` (native camera) -> view matrix `+0xE0` (16 floats).
- Player: `IsDead` byte `+0x50`, `Name` il2cpp string `+0x35C` (length `+8`, UTF-16 chars `+0xC`), `AvatarManager` `+0x544` -> `Avatar` `+0xA8` -> `Avatar_IsVisible` `+0x99`, `Avatar_Data` `+0x14` -> `IsTeam` `+0x59`.
- Head bone pointer `+0x4DC`. Bone world position chain that works: `bone -> +0x08 tfm -> +0x08 object`, then `object + 0x1C` matrixManager / `+0x20` index (or fallback legacy `native+0x1C` data / `+0x20` index). `BoneTransform` stride `0x30`.

## Root cause of ranked not working (mode-dependent list offset)
- Original hardcoded list `game + 0x6C` (`OFF_DICTIONARY_ENTITIES`) worked in **Training** and **Clash Squad**, failed in **Ranked BR**.
- Live diagnostic (v1.1.9/v1.2.0) proved:
  - `local` player object was 100% healthy in ranked: name `'banesito.xit'`, valid head bone world pos, avatar present, view matrix valid.
  - `game + 0x6C` in ranked held a dictionary with `count = 244` whose entries were 232-byte (`0xE8` stride) structs with `dead` byte = 160, no avatar, no bone ptr — a non-player entity collection.
  - Real ranked player list was on `match` (log found `match + 0xD8` with standard `stride=0x10`, value offset `0xC`).
- Why naive "contains `local`" finder first flickered:
  - First version accepted the FIRST candidate with `local` and `populated >= 3` — locked onto a tiny false list (`match+0xC8`, `stride=0x18 valOff=0x8`, only 2 players -> only 1 guy drawn), then later found real `match+0xD8`, then cache check dropped it -> flicker between 1 guy and real list.
- Fix in v1.2.1:
  - `TestDictForLocal` scores candidates by how many sampled values have a valid head-bone ptr (`+0x4DC`) or avatar ptr (`+0x544`), with bonus for standard `stride=0x10` / `valOff=0xC`.
  - `ResolvePlayerDictionary` searches depth 1 and depth 2 fields on `game`, `match`, and `statics` and picks the **highest-scoring** list containing `local`.
  - `FollowDictPath` cache check only validates `entries`/`count` header each frame (no re-search/drop on transient `local` change).
- Also skip `FLAG_DEAD` players in `BuildPlayers` so dead bodies don't eat the 48 `MAX_PLAYERS` slots.

## Visibility vs line-of-sight (important)
- `FLAG_VISIBLE` from `avatarInfo + 0x99` is **model active / shown**, NOT line-of-sight. It stays true behind walls (Matrix & TAPRO ESPs intentionally draw behind walls using this flag).
- So Rage targeting with `FLAG_VISIBLE` also picks enemies behind walls. Finding a real LOS byte requires sampling behind-wall vs open bytes on players/avatars.

## ESP flicker fixes
1. Bone gate `IsNearView` caused skeleton pop at screen edges -> widened margin to `-1.5..1.5` NDC for bone reading, and `DrawPlayer` draws independent bone segments (no all-or-nothing `FLAG_SKELETON_VALID` requirement).
2. `Worker.cpp` v1.1.4 `pauseMatch` ran on **every single** `ReadChain` / `ReadView` / `BuildPlayers` failure -> cleared `playerCount` and hid overlay for 1 frame. Now tolerates brief failures (`keepAlive` + small sleep, keeps last published snapshot) until 40 consecutive failures, and hard rescan at 200 / 600 failures. Real lobby (`match==0` or `MatchPlayerResult::Lobby`) still pauses immediately.
3. Short 250 ms head-position cache in `BuildPlayers` keeps boxes/lines from blinking out when one frame's head bone read fails.

## Distance & counter decisions
- `maxDistance` slider removed -> menu always calls `SetMaxDistance(0)` (unlimited).
- Boxes / lines / names / health / skeleton draw **on-screen only** (lines from top-middle of screen to box top, clamped inside screen edges).
- Tried 360 off-screen arrows + lines from top-middle to arrows: user found lines messy -> removed arrows/lines. Current rule: only `Enemies: X` counter is 360 (all directions, `distance <= 200 m`, non-teammate, non-dead, valid head pos); boxes/lines on-screen only.

## Features present
- Snaplines (top-middle -> box top), enemy counter, boxes, skeletons, names, green health bar (fixed `RGB(55,225,105)` regardless of ESP color), team toggle, hide from capture (`WDA_EXCLUDEFROMCAPTURE`), F8 ESP toggle.
- ESP color swatches: red (default), purple, cyan, yellow, orange, white -> applies to boxes/skeletons/lines/enemy names. Team = green, knocked = orange.
