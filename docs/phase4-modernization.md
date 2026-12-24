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

Opponents and timers, the player's car standing still in the same Custom Race, two runs at 60 fps and two unlocked: the race
clock gains 9.99 to 10.02 s per 10 s in all four. The leader was 4,032 ft ahead at 37.31 s at 60 fps (the one run where it
could be read), and 4,596 ft at 40.98 s and 4,544 ft at 41.03 s unlocked, the same pace.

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

## Resolution and picture shape

What it does: the picture is drawn at the display's lines (`RenderResolution = auto`, or 720 to 4320) and shape
(`AspectRatio = auto`). Wider than 16:9 shows more to the sides, taller shows more above and below; the HUD, menus, movies and
the mirror keep their shape in the middle.

How:

* The title keeps its own 1280x720 screen. `CommandProcessor::SurfaceScale` draws its 1280 and 640 pixel wide surfaces
  larger. The bloom (320, 160, 80), cube map (280) and exposure (64) surfaces keep their size; the cube maps are read
  back through guest memory.
* `patches/nfsmw/widescreen.cpp` (the title's instructions are quoted there): `sub_8243EAC0` builds each camera's
  projection, and its culling planes from it. The players' cameras (views 1, 2, 4, 5) and the road reflection (17) are
  widened before the planes are taken. `sub_82440D80` is the HUD's and menus' matrix, `sub_82448110` the mirror's picture.
* The title parks items just outside its screen (text, 100 white squares). `sub_824457B0` and `sub_82445198` write them; those
  wholly past the extended edge are shrunk to nothing.
* A movie is a draw that samples three one-byte planes, two of them half size (`VideoPlanesBound`).

Verified on an RTX 5090, Custom Race with the menus, a movie, the title screen and the pause menu captured, no ERROR lines:
16:9 at 720 and 1440 lines; 21:9 at 1080 (D3D12) and 1440 (D3D12, Vulkan); 16:10 at 1080 and 2160; 32:9 at 1440. Unlocked race:
105 to 114 fps at 2560x1440, 102 at 16:10 with 2160 lines (GPU 2.0 ms), 92 at 32:9 with 1440 lines. `ctest`: 21 of 21.

Limits:

* Split screen and the career's cutscenes were not looked at in other shapes than 16:9.
* An item that slides in from outside the screen appears once part of it is inside the 16:9 area.
* The D3D12 debug layer at 21:9 reports only ID 989 (an older feature query). Not run with the Vulkan validation layer yet.

## Fullscreen, HDR10 and variable refresh rate

Checked on the owner's 3440x1440 display with Windows HDR on (RTX 5090), D3D12 and Vulkan: borderless fullscreen (`Borderless`,
Alt+Enter, F11) at 3440x1440; HDR10 output (`HDR = on`, off by default) with paper white 240 nits (Windows' SDR brightness) and
peak 400 nits (the display's). Captured frames decode to 402 nits at most, the same on both. With `VSync = off` frames are
presented with tearing allowed, which is what G-Sync and FreeSync need; the display's own refresh rate cannot be read here.

## PC Settings and Achievements in the title's menus

What it does: Options (main menu and pause) and the pause menu have PC Settings and Achievements entries, with icons of the
title's. The pages are drawn in the look of the title's lists. Controls is a page of PC Settings and lists the owner's controls
by what they do. `PcSettingsInOptions` and `AchievementsInPauseMenu` turn the entries off.

How (`patches/nfsmw/menu_entries.cpp`, instructions quoted there): `sub_822E00B8` adds an entry to a menu, and the hook adds the
new ones after Controls (`sub_8223C300`) and after the pause menu's Options (`sub_82241AC8`). `sub_822BCE58` turns a label number
into text and answers for the new labels. While a new entry is selected, the next press of A opens the page and is kept from
the title (`Kernel::TakeNextAccept`): a screen that has seen A hides its icons and takes no more input.

Verified (scripted runs at 3440x1440 and 1280x720): both entries open from both menus and the menus go on afterwards; every page
seen; tabs, values and a key binding changed by mouse; a test unlock (`--test-achievement`) shows its pop-up in a race and is
in `achievements.json`. Not verified: an unlock by the title itself, which needs a later career save.

## Language

`Language` (Effects page) now reaches the title: `sub_822BCBC8` loads a language's text and the title always asks for
English first (`patches/nfsmw/language.cpp`). Ten languages are on the disc; German and Polish were looked at in the menus.
Speech and movies are English.

## Effect switches

`MotionBlur`, `Bloom`, `DepthOfField` and `CameraShake` (Effects page) act at once (`patches/nfsmw/effects.cpp`, instructions
quoted there). The title has no letterbox bars in its opening cutscene, so that row is gone.

* Motion blur (`sub_82223D40`): off gives the blur no reach, as the title does when paused. Its strength follows the car's speed
  and is the same at 60 fps and unlocked (0.0010 to 0.0011 at 30 m/s).
* Depth of field (`sub_82224240`): off sends a focus range of 0. Compared in the opening cutscene at the same moments.
* Bloom (`sub_82224380`): off sets `g_fBloomScale` to 0 for the final pass (4 by default). At 10 times the scale only the sky's
  edge changed: the title keeps only what is brighter than 0.5 (its own constant at 0x82062DCC), so the glow is faint by day.
  How strong it looks on a console was not compared.
* Camera shake (`sub_823B6718`): in a crash the camera's matrix changes with the switch on and stays the same with it off.

`--trace-draws` now lists eight textures and the pixel shader's first 16 constants.
