# Phase 4: PC features (in progress)

Dev PC, RTX 5090, D3D12, 1280x720, scripted presses, scratch folders.

## Unlocked frame rate, limits, pause on focus loss

`patches/nfsmw/frame_rate.cpp`, `cutscene_clock.cpp`; graphics.ini `UnlockFrameRate` (on), `FrameRateLimit`,
`BackgroundFrameRate`, `PauseOnFocusLoss`. The files quote the instructions.

| What ties the title to 60 | Where | Hook |
| :--- | :--- | :--- |
| Wait for the vertical blank | `sub_82598670`, device + 13772 | shown `D3DPRESENT_INTERVAL_IMMEDIATE` |
| World steps of 1/60 s | `sub_823A1F60`, scheduler + 32 | 1/120 s |
| At most 6 steps a frame | `sub_823A20C0` | 12, the same 0.1 s |
| World clock counts at least one 60th a frame | `sub_823C66C8` | the extra count is taken back |

Verified:

* Custom Race (Ironwood Estates, IS 300): world time passes at 0.999 to 1.001 of real time and the world clock at 59.8 to 60.2
  a second, at 62 to 77 fps. Menus ran at 300 to 1,200 fps without VSync.
* Acceleration, full throttle from the start, speed read from the HUD against the race clock:

  | Steps a second | Runs | mph at 2.5 s | mph at about 4.8 s |
  | :--- | :--- | :--- | :--- |
  | 60 | 3 | 29 to 30 | 52 to 56 (at 4.96 s) |
  | 120 | 1 | 26 at 2.28 s, 32 at 2.77 s | 54 (at 4.78 s) |
  | 240 | 3 | 23 at 2.23 s, 27 at 2.72 s | 51 (at 4.72 s) |

  At 240 the start was slower every time, so 120 is used.
* Career opening: 0.13 s dropped in the 47.7 s cutscene, race after it at 87 to 102 fps.
* `FrameRateLimit = 75`: 75.0 fps in the menu. `BackgroundFrameRate = 30`: 30.0 fps while unfocused.
* `PauseOnFocusLoss`: no frame during 8 s without focus, and the race clock went on from where it stopped.

Limits:

* Above 120 fps some frames repeat the world's last step. Between 60 and 120 fps frames hold one or two steps, so motion is
  not perfectly even there.
* In menus at over 1,000 fps the title's world clock runs about 10% fast; nothing seen depends on it there.
* Opponents' pace and race timers were not compared yet.

## Drawing speed

Unlocked races are limited by the thread that translates the title's draws (5,200 a frame at a race start); the GPU needs
1.5 ms a frame. What was cut, in `runtime/gpu` and `runtime/kernel`:

* A quad, fan or rectangle draw read its whole vertex buffer. It now reads the vertices its indices reach.
* The command list was given its targets, viewport, pipeline, buffers and constants at every draw. Now only what differs.
* Guest address look-ups remember 1,024 blocks of 64 KB instead of 64 of 1 MB, so they rarely take the lock.
* Register reads and writes are inline, constants are written as a block, and the shader constants are read again only after
  a write to them.
* Full checks of unchanged textures and buffers run every 30 sixtieths of a second, not every 30 frames.

Verified: Custom Race, same presses (`--press RT@85:28`), VSync off, fps over each 10 s from log time 84 to 124:

| | 84 | 94 | 104 | 114 | 124 |
| :--- | :--- | :--- | :--- | :--- | :--- |
| Before | 66.0 | 73.3 | 70.6 | 77.1 | |
| After | 96.8 | 104.3 | 97.6 | 107.6 | 125.6 |

Nine captures from the menus and the race show no missing or wrong geometry; the title and level tests pass on D3D12, the
level test on Vulkan.
