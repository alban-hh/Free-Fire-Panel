# How the Matrix ESP draws

Traced in `Mtx.dll` without running it.

- **PROVEN**: seen in the machine code
- **LIKELY**: fits the code and names, but not fully confirmed

## Why it is fast

1. **Reading and drawing are separate.** The read loop (`0x38D000`) saves the players in a shared list. The drawing function (`0x38EE10`) takes them from that list. LIKELY on separate threads, so drawing doesn't wait for the slower reads. (PROVEN: two functions, shared list)
2. **It runs inside BlueStacks.** Each read is a direct function call in the same process. Reading from another program would need a trip through Windows every time.
3. **It reads very little.** A few small values per player, not the whole memory.
4. **The graphics card draws it.** It uses ImGui and Direct3D 11. A few hundred lines is almost nothing for a GPU. (PROVEN that it uses them)
5. **It can rest.** After each round, the read loop can sleep for a set time. LIKELY the "Cpu uses" setting in the menu. (PROVEN sleep)

It also skips players that are too far away.

## How it reads Android from the outside

Root is not what makes it fast. Root and ADB are used at the start, to find where the game's code is loaded and which version it is. (STRONG)

Android's "RAM" is a part of your PC's own RAM that BlueStacks hands to Android:

```
Your PC's RAM
 └─ BlueStacks (HD-Player.exe)   <- Matrix's DLL sits here
     └─ Android's memory
         └─ Free Fire's data
```

Matrix sits in the program that owns that memory, so it doesn't have to ask Android for anything.

**How fast?** Not measured. These are rough estimates:

| What | Time |
|---|---|
| One small read | Probably around a microsecond or less |
| All players, maybe a few thousand reads | Probably a few milliseconds |
| One game frame at 60 FPS | About 16.7 ms |

**Does it get data the moment it arrives?** No. Nothing tells Matrix that data changed. It checks again and again, which is called polling, so it can be slightly behind. It also can't be ahead of the game: enemy positions come from the game server, so with lag the ESP shows the same late positions.

## Why it is right from every angle

The game has a **view matrix**: 16 numbers that describe where the camera is, where it looks and how wide it sees. The game needs it to draw its own 3D world.

Matrix reads the same 16 numbers and does the same math, so its points land where the game draws the player. When you turn, the matrix changes, and the next round uses the new one.

The function is `0x3989A0`, and the math and numbers below are PROVEN. This is the standard formula from 3D graphics, as readable C#:

```csharp
// m = the 16 numbers of the view matrix, p = a 3D position in the game
static Vector2 WorldToScreen(float[] m, Vector3 p, int width, int height)
{
    float x = p.X * m[0] + p.Y * m[4] + p.Z * m[8]  + m[12];
    float y = p.X * m[1] + p.Y * m[5] + p.Z * m[9]  + m[13];
    float w = p.X * m[3] + p.Y * m[7] + p.Z * m[11] + m[15];   // depth: how far in front

    if (w < 0.001f)                      // behind the camera
        return new Vector2(-1, -1);      // means "don't draw"

    float halfW = width / 2f;
    float halfH = height / 2f;
    return new Vector2(halfW + halfW * x / w,
                       halfH - halfH * y / w);   // minus, because screen Y goes down
}
```

- **Dividing by `w`** makes far things small and moves them to the middle. That is perspective.
- The result is a pixel on the screen.

### What if the enemy gets closer, or is above you?

There is no special code for it in the math. New positions go in, new pixels come out.

**Closer:** `w` (the depth) gets smaller. Dividing by a smaller number gives a bigger result, so head and feet land further apart and the box grows. Example numbers, for a player 1.8 m tall:

| Distance (`w`) | Box height |
|---|---|
| 100 m | about 11 pixels |
| 20 m | 54 pixels |
| 5 m | 216 pixels |

Half the distance = double the box.

**Above you (roof, jump):** the enemy's height in the game world (Y) is higher, so the pixel is higher on the screen.

- You look straight ahead: the pixel can land above the top edge, so you see no box.
- You look up: the view matrix changes, and the pixel moves back into view.

**Exactly above or below you:** you see the enemy from the feet or the top of the head, so head and feet land on almost the same pixel. A box made from only those two points gets very small. This is a weak spot of simple box ESPs. The skeleton still works, because every bone gets its own pixel. How Matrix's own box handles this was not checked.

## How a bone becomes X, Y, Z

This happens before the screen math. The function is `0x398360`.

Unity stores bones as a family tree. A bone only knows its place **compared to its parent**: the head compared to the neck, the neck compared to the spine, up to the whole player. So the head doesn't contain a finished world position.

To get one, walk up the tree:

1. From the bone, get its number in the list, the list of positions and the list of parents.
2. Start with the bone's own small position, for example "0.2 above my parent".
3. Go to the parent. Apply its size (scale), turn by its rotation, and add its position.
4. Repeat with the parent's parent, until there is no parent left.
5. The result is the real X, Y, Z in the game world.

Simple example, without rotation (made-up numbers, height only):

| Bone | Compared to its parent | World height so far |
|---|---|---|
| Player | 5.0 | 5.0 |
| Hip | + 1.0 | 6.0 |
| Neck | + 0.5 | 6.5 |
| Head | + 0.2 | 6.7 |

**Why rotation matters:** if the player leans, "0.2 above the neck" is no longer straight up. Each parent's rotation turns everything below it.

**Why games do this:** move the arm, and the hand comes along by itself.

What is PROVEN: the function uses `TransformAccess` and `TransformOffset`, and repeats a step with a limit of 50, LIKELY so it can't get stuck. The tree itself is how Unity works, and TAPRO reads the same kind of lists. I did not go through Matrix's version line by line.

## What it draws

1. Turn the player's bones into screen points.
2. Box around the player, lines between the bones, name, weapon and health.
3. The FOV circle for the aimbot.

It draws on a see-through window on top of BlueStacks. "Streamer" mode hides that window from recordings with `SetWindowDisplayAffinity`.

### The drawing code, simplified

They use two public libraries: **ClickableTransparentOverlay** (the see-through window) and **ImGui** (the drawing). (PROVEN that both are inside)

This is my simplified version, not their exact code. The names `Render`, `DrawCorneredBox` and `DrawFovCircle` are theirs.

```csharp
// The library calls this again for every frame
protected override void Render()
{
    var draw = ImGui.GetBackgroundDrawList();       // an empty, see-through page

    foreach (var player in players)                 // the list the read loop fills
    {
        Vector2 head = WorldToScreen(matrix, player.Head, width, height);
        Vector2 feet = WorldToScreen(matrix, player.Feet, width, height);
        if (head.X < 0 || feet.X < 0) continue;     // behind the camera

        float h = feet.Y - head.Y;                  // far away = small = small box
        float w = h / 2;

        draw.AddRect(new Vector2(head.X - w / 2, head.Y),
                     new Vector2(head.X + w / 2, feet.Y), color);
        draw.AddText(new Vector2(head.X, head.Y - 15), color, player.Name);
    }
}
```

### Why it looks smooth

1. **Nothing is moved.** Each frame starts empty and everything is drawn again at its new place, like a flipbook.
2. **You never see a half-finished frame.** The new picture is drawn out of sight and then swapped in. Direct3D calls this a swap chain. (PROVEN that it uses one)
3. **The GPU does the drawing.** `AddRect` only adds a shape to a list. The whole list goes to the graphics card together.
4. **ImGui can soften the edges** of lines, so they look less jagged.

I saw no code that predicts or smooths player movement, but I did not read every line of the drawing function.

## Why it shows people behind walls

The game keeps those players' positions in memory even when a wall hides them. The ESP window is on top of the game and knows nothing about walls.

## When it can still look wrong

If a player or the camera moves between the read and the draw, the box is a tiny bit behind. That is the "floating" you sometimes see on fast turns.

## Not checked

- Exact frames per second or read speed
- Every line of the drawing function
- Nothing was tested in a running game
