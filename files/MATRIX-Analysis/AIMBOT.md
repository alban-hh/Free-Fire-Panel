# How the Matrix aimbot works

Traced in `Mtx.dll` without running it. Explained in words only, with no aimbot code.

- **PROVEN**: seen in the machine code
- **LIKELY**: fits the code and names, but not fully confirmed

## Short version

It never moves your mouse. It changes values **in the game's memory**, in one of two ways:

1. **Trick the game's own aim lock** into using the head.
2. **Overwrite your aim direction** so you look at the target.

## Step 1: wait for the key (`0x389110`, PROVEN)

A loop checks that the aimbot is on, the aim key is held and the camera data is ready. If not, it waits and checks again.

## Step 2: pick a target (`0x389500`, PROVEN)

It goes through the players the ESP already found and skips:

- the dead (LIKELY meaning of that flag)
- knocked players, if that option is on (LIKELY meaning of that flag)
- anyone off screen
- anyone further away than the distance limit
- anyone outside the FOV circle

From the rest, it takes the one **closest to the middle of your screen**, not the closest in the game world.

## Step 3: aim

The loop picks a method by a short text code.

| Code | Function | What it does |
|---|---|---|
| `c` | `0x3898B0` | Collider swap |
| `c_new` | `0x38A050` | Collider swap, repeated while the key is held |
| `s_n_c`, `s_a_c` | `0x3899F0`, `0x389D80` | Bone swap plus collider swap |
| `s` | `0x38A230` | Bone swap only, with the bone you choose |
| `b_s` | `0x38A710` | Aim direction, smooth |
| `b_s_s_n` | `0x38AB20` | Bone swap first, then aim direction |
| `rage` | `0x38A3D0` | Aim direction, instant |
| `b_t` | none | Recognised, but does nothing here |

### Way A: collider swap

A collider is an invisible shape the game uses to detect hits.

1. Each enemy has a `HeadCollider`: the head's hit shape.
2. The same enemy has a `LockedAimingCollider`. LIKELY: the shape the game's aim assist locks onto, normally the body.
3. Matrix reads the first and **writes it over the second**. (PROVEN)

So the game's own aim assist pulls to the head. It is one pointer changed on the enemy, not on you.

```
Normal:   LockedAimingCollider -> body   -> aim pulls to body   (LIKELY)
Matrix:   LockedAimingCollider -> head   -> aim pulls to head
```

It doesn't catch the game in the act. It overwrites the pointer while the key is held, and some modes keep rewriting it. The game then reads it as usual and does the aiming itself.

### The offsets it uses

The names and numbers are from their own JSON (PROVEN). They only fit the game builds listed in `OFFSETS.md`.

| Name | On whose object | 32-bit | 64-bit | 64-bit MAX |
|---|---|---|---|---|
| `HeadCollider` | Enemy | `0x528` | `0x7B8` | `0x7C0` |
| `LockedAimingCollider` (gets overwritten) | Enemy | `0x54` | `0x80` | `0x80` |
| `AimRotation` (gets overwritten in way B) | You | `0x480` | `0x68C` | `0x694` |
| `Head` bone | Enemy | `0x4DC` | `0x720` | `0x728` |
| `Neck` bone | Enemy | `0x4E4` | `0x730` | `0x738` |
| `Hip` bone | Enemy | `0x4E0` | `0x728` | `0x730` |

- There is **no "body collider"** in their list. This method doesn't need one: it only reads the head and writes it over the locked one.
- **Collider**: the shape used for hits and aim lock. Way A uses it.
- **Bone**: a position on the skeleton. Used for drawing the ESP and for working out where to turn your view.

### Bone swap

The trick: the player object has a `Hip` slot that points to the hip bone. Matrix puts a **different bone** in that slot. So when the game asks "where is the hip?", it gets, for example, the head. (PROVEN swap. LIKELY reason: the game's aim assist aims at the hip.)

| Mode | What goes into the `Hip` slot |
|---|---|
| `s` | The bone you choose in the menu, such as head, neck or a shoulder |
| `s_n_c` | Neck |
| `s_a_c` | **Left ankle**, although the method name says "Arm" |
| `b_s_s_n` | Neck |

Mode `s` in detail (`0x394B50`, PROVEN):

1. If the target changed, undo the old swap first.
2. Wait for the delay set in the menu.
3. Read the hip, root and chosen bone. If one is missing, stop.
4. Remember the original pointers.
5. Put the chosen bone in the hip slot, and the hip in the chosen bone's slot. For the head, only the hip slot changes.
6. Check that each write worked. If not, undo it.
7. Put the originals back when you let go of the key or the target is lost (`0x394E40`).

### Way B: aim direction

All three work out the rotation from you to the target (`0x3923C0`) and write it over your `AimRotation`. (PROVEN) They differ in how:

**`rage`: instant.** Writes the full rotation at once, if the target is within 35 pixels left or right of the middle of the screen. It lowers the aim point if you chose neck or chest.

**`b_s`: smooth.** It reads your current rotation and only moves part of the way each time:

| Target's distance from the middle | Each step moves |
|---|---|
| 300 pixels | 1/30 of the way |
| 100 pixels | 1/10 of the way |
| 10 pixels or less | All the way |

So it starts slowly and locks on when close. LIKELY to look more human. If you didn't choose the head, it aims 10% (neck) or 20% (other) of the way towards a second body point.

**`b_s_s_n`: two stages.**

1. While the target is outside the FOV circle, keep the neck in the hip slot.
2. Once inside, put the bones back and write the full rotation again and again for a short time, LIKELY about one second. It only does this when two of the target's points are almost lined up.

It is not smooth, despite the `s` in its name.
## The other aimbot, in the Python menu

The older "headshot" buttons don't use `Mtx.dll`. They search `HD-Player.exe` memory from outside and overwrite the values they find. (STRONG, from names and texts)

### Its headshot functions

About 17 function names. Only the names are PROVEN. I did not trace them, and a name does not mean the button still works.

| Group | Names in their code |
|---|---|
| 100% / 80% | `mem_hs100`, `mem_hs80` |
| 100% / 80%, all emulators | `mem_hs100_all`, `mem_hs80_all` |
| 100% / 80%, 64-bit | `mem_hs100_64bit`, `mem_hs80_64bit` |
| In-game, by bits | `mem_ingameHs_32`, `mem_ingameHs_64`, `mem_ingameHs100_32`, `mem_ingameHs100_64` |
| In-game, newer | `mem_ingame_headshot`, `mem_ingame_headshot_v3`, `mem_ingame_headshot_experimental`, `mem_ingame_headshot_experimental_2` |
| Login | `mem_login_headshot_v3` |
| Advanced loaders | `mem_advanced_headshot_load`, `mem_advanced_headshot_load_2` |

How they work, from the names and texts around them (STRONG):

1. Search the emulator's memory for a byte pattern that marks a player.
2. Filter out false matches and dead players.
3. Remember the original values.
4. Write new values over the head, hip or collider fields.
5. Some versions put the originals back when you let go of the left mouse button, or when the enemy dies.

"100%" and "80%" are their labels. Nothing I found proves those hit rates.

## Compared with TAPRO

TAPRO's "aim method 1" uses the same two fields, at the same 32-bit offsets: `0x528` and `0x54`.

## Not checked

- Which body point `b_s` leans towards when you don't choose the head
- What each menu button sets
- Nothing was tested in a running game
