# Offsets

**Hardcoded** in the ESP DLLs, function `FUN_180001e20` in both files.
The numbers are PROVEN. The meanings come from how the code uses them, and are LIKELY unless marked.

An offset is just "how many bytes into the object is this field".
The game changes them with updates, so expect these to go stale.

## InitBase (inside `libil2cpp.so`)

| Edition | V7A | V8A |
|---|---|---|
| Normal | `0xA150120` | found while running |
| MAX India | `0xA278514` | found while running |
| MAX Global | `0xA27CC8C` | found while running |

- V8A stores a placeholder, `0xABCD`. It gets the real value by reading the game's own code (`FUN_1800031b0`, `FUN_180002fe0`).
- V7A can do the same as a backup (`FUN_180002d70`).
- Edition order is taken from the DLL's own error text.

## Same for every edition

| Meaning | V7A | V8A |
|---|---|---|
| Class to static data | `0x5C` | `0xB8` |
| Game object to current match | `0x50` | `0x90` |
| Match to your player | `0x94` | `0xD8` |
| Backup route to your player | `0xB4`, then `0x28` | `0x100`, then `0x30` |
| Game object to player list | `0x6C` | `0xC8` |
| Camera step | `0x18` | `0x30` |
| Camera matrix (64 bytes) | `0xE0` | `0x100` |
| Avatar step | `0xA8` | `0x138` |
| Is visible (PROVEN as a yes/no) | `0x99` | `0x109` |
| Team step | `0x14` | `0x28` |
| Is teammate | `0x59` | `0x81` |
| Is dead | `0x50` | `0x7C` |
| Health data | `0x48` | `0x70` |
| Bone: transform data | `0x1C` | `0x38` |
| Bone: index | `0x20` | `0x40` |
| Bone: position list | `0x18` | `0x18` |
| Bone: parent list | `0x1C` | `0x20` |
| Aim method 1: field that gets overwritten | `0x54` | `0x80` |

## Player fields

| Meaning | V7A (all) | V8A Normal | V8A MAX |
|---|---|---|---|
| Camera object | `0x4D4` | `0x710` | `0x718` |
| Avatar object | `0x544` | `0x7F0` | `0x7F8` |
| Is bot | `0x364` | `0x518` | `0x520` |
| Is firing | `0x5CC` | `0x8C8` | `0x8D0` |
| Aim method 1: source object | `0x528` | `0x7B8` | `0x7C0` |
| Hitbox A, "hips" | `0x4E0` | `0x720` | `0x728` |
| Hitbox B, "head" | `0x4E4` | `0x728` | `0x730` |
| Bone: head | `0x4DC` | `0x720` | `0x728` |
| Bone: lower body reference | `0x4F0` | `0x748` | `0x750` |

## Player fields that differ by edition

| Meaning | V7A Normal | V7A MAX | V8A Normal | V8A MAX |
|---|---|---|---|---|
| Your position source | `0x2C8` | `0x2CC` | `0x460` | `0x468` |
| Knocked state | `0xDA8` | `0xDB0` | `0xB3D`, `0x10C9` | `0xB45`, `0x10E1` |
| Aim rotation (16 bytes) | `0x141C` | `0x1424` | `0x1C9C` | `0x1CB4` |

## Skeleton: the other 11 bones

Names worked out from the lines the DLL draws between them (`FUN_180005d80` in V7A, `FUN_180006d70` in V8A).
Which bones are joined is PROVEN. The limb names are LIKELY.
A and B are the two sides of the body. Which one is left is UNKNOWN.

| Bone | V7A | V8A Normal | V8A MAX |
|---|---|---|---|
| Hips | `0x4EC` | `0x740` | `0x748` |
| Shoulder A | `0x510` | `0x788` | `0x790` |
| Shoulder B | `0x514` | `0x790` | `0x798` |
| Elbow A | `0x524` | `0x7B0` | `0x7B8` |
| Elbow B | `0x520` | `0x7A8` | `0x7B0` |
| Hand A | `0x51C` | `0x7A0` | `0x7A8` |
| Hand B | `0x518` | `0x798` | `0x7A0` |
| Knee A | `0x4F8` | `0x758` | `0x760` |
| Knee B | `0x4FC` | `0x760` | `0x768` |
| Foot A | `0x500` | `0x768` | `0x770` |
| Foot B | `0x504` | `0x770` | `0x778` |

How the lines go:

```
head - neck - hips
neck - shoulder - elbow - hand
hips - hip joint - knee - foot
```

There is no neck or hip joint bone. The DLL calculates those from the shoulders.
The two shoulders are also the alternative hitboxes in the menu ("LDrag" and "RDrag" in the loader's config).

## "Brazil logo" function patches (inside `libil2cpp.so`)

Each function is overwritten with "return this number". The original bytes are saved and put back when you switch it off.

| Returns | V7A Normal | V7A MAX India | V8A Normal | V8A MAX India | V8A MAX Global |
|---|---|---|---|---|---|
| 0 | `0x69FDF4C` | `0x6EA1D9C` | `0x74003A0` | `0x7807470` | `0x780C274` |
| 2 | `0x69FDEA0` | `0x6EA1CF0` | `0x740030C` | `0x78073DC` | `0x780C1E0` |
| 2 | `0x69FDD58` | `0x6EA1BA8` | `0x740020C` | `0x78072DC` | `0x780C0E0` |
| 1 | `0x69FE104` | `0x6EA1F54` | `0x7400504` | `0x78075D4` | `0x780C3D8` |

V7A MAX Global has all four set to 0, so the patches are off there.

## Loader aimbot (`loader.exe`)

Used after a byte pattern match. An `aimbot_config.ini` next to the loader can override them.

| Name in their config | Address in loader | Default |
|---|---|---|
| `HipsMax` / `HipsNormal` | `0x14034AE44` / `0x14034AE3C` | `0x4E0` |
| `HeadMax` / `HeadNormal` | `0x14034AE40` / `0x14034ADC4` | `0x4E4` |
| `LDragMax` | `0x14034AE38` | `0x514` |
| `RDragMax` | `0x14034ADC8` | `0x510` |
| `LDragNormal` | `0x14034ADCC` | `0x510` |
| `RDragNormal` | `0x14034AE34` | `0x514` |

Left and right are swapped between Max and Normal. That could be a bug in their code.

## Useful addresses inside `TEJASV7A.dll`

| Address | What |
|---|---|
| `0x18008A938` | VM handle |
| `0x18008A940` | Virtual CPU in use |
| `0x18008A740` | Where `libil2cpp.so` was found |
| `0x18008A768` | InitBase |
| `0x18008A7C8` | Your player |
| `0x18008A800` | Camera matrix |
| `0x18008A950` | Pointer to `PGMPhysRead` |
| `0x18008A968` | Pointer to `PGMPhysGCPtr2GCPhys` |
| `0x18008A970` | Pointer to the VM write function |

## Cross-check with Matrix (added later)

Another cheat, Matrix, has its own names for the same 32-bit numbers. They are the cheat makers' names, so they are strong hints, not proof.

| Offset | My name | Matrix's name |
|---|---|---|
| `0x4DC` | Head | `Head` |
| `0x4E0` | Hitbox A, "hips" | `Hip` |
| `0x4E4` | Hitbox B, "head" | `Neck` |
| `0x4F0` | Lower body reference | `Root` |
| `0x4F8` / `0x4FC` | Knee A / B | `LeftAnkle` / `RightAnkle` |
| `0x500` / `0x504` | Foot A / B | `LeftToe` / `RightToe` |
| `0x510` / `0x514` | Shoulder A / B | `LeftShoulder` / `RightShoulder` |
| `0x524` / `0x520` | Elbow A / B | `LeftForeArm` / `RightForeArm` |
| `0x51C` / `0x518` | Hand A / B | `LeftHand` / `RightHand` |
| `0x528` | Aim method 1: source object | `HeadCollider` |

- **Side A is left, side B is right.**
- My "knee" and "foot" are probably ankle and toe.
- `0x4EC`, which I called hips, has no name in Matrix. Matrix puts the hip at `0x4E0`, so treat my name for `0x4EC` as a guess.