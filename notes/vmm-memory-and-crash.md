# VMM memory, page cache & crash notes

## VMM crashes (`0x80000003` int3 in `BstkVMM.dll`)
- Calling raw `PGMPhysRead` / `PGMPhysSimpleWriteGCPhys` from our background worker thread caused `BstkVMM.dll` `int3` assertions and killed `HD-Player.exe` (dumps in `C:\ProgramData\BlueStacks_msi5\Dumps\HD-Player\`).
- Fix: switched physical reads to **`PGMR3PhysReadExternal`** (and had external write export available for fallback), which is VBox's thread-safe external API with proper locking. Also wrapped all VMM calls (`pgmRead`, `pgmWrite`, `VMMGetCpuById`, `CPUMGetGuestCR3`, `VMR3GetState`) in SEH `__try/__except` helpers (no C++ destructors inside `__try` functions).

## VM running check bug (broke mod after v1.1.4)
- Added `VMR3GetState` + `VMR3GetStateName` to check VM is running before touching memory.
- `VMR3GetStateName` in this build of `BstkVMM.dll` returns **UPPERCASE** strings (`"RUNNING"`, `"SUSPENDED"`, ...).
- First version compared against `"Running"` case-sensitively -> `IsVmReady()` always returned false -> menu stuck at `"VM is not running - waiting for emulator..."` while VM was running.
- Fixed in v1.1.6: case-insensitive compare of first 7 chars against `"RUNNING"` (accepts `"RUNNING"` and `"RUNNING_LS"`).
- `IsVmReady` result cached for 200 ms (`vmStateCheckedAt_`) so per-read overhead is tiny; cache cleared whenever VM leaves running state.

## Page tables & cache
- Guest is x86-64 paging (4 levels, shifts `{39, 30, 21, 12}`, 1GB at level 1 `0x80`, 2MB at level 2 `0x80`), CR3 masked by `0x000FFFFFFFFFF000`.
- `guestCr3_` is chosen per CPU via `CPUMGetGuestCR3` during `FindGame` scan and set with `SetCr3` (clears cache on CR3 change).
- **Page-cache negative poisoning bug**: v1.1.4 negative-cached failed page translations for the whole `frameId_`, and `FindGame()` ran all 12 scan rounds inside ONE frameId -> transient failures blacklisted pages for the entire scan, making string/class reads flaky. Reverted to not caching negative translations (`return nullptr` on failed translate; failed physical read clears `physicalPage` so next read retries).
- Page cache holds page data for one frame (`frameId_`), entries refreshed once per frame. Size reduced from 16384 to **4096** slots (~17 MB instead of ~67 MB inside emulator); hash slot shift must be `64 - log2(size)` (`>> 52` for 4096) to stay within bounds.

## Physical address safety
- `Read` checks `entry->physicalPage` before memcpy.
- `WriteU32` checks `!entry || !entry->physicalPage` (never write to physical address 0) and uses `SafePhysWrite` (`PGMPhysSimpleWriteGCPhys`).
