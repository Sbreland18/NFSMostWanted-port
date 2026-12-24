# Phase 5: ray tracing, path tracing, neural rendering, Photo Mode

Dev PC, RTX 5090, 3440x1440, `RenderResolution = 1440`, scripted presses, scratch folders. Scene: Quick Race, Lexus IS 300,
daytime forest highway, unless named. Frame rates are single runs in that race and move by a few fps between runs; the game is
limited by the processor. Everything here is off until chosen (`Preset = custom`).

## Scene geometry

`runtime/gpu/scene_capture.h`, `runtime/rt/rt_scene.cpp`. Each frame's draws give the triangles; still geometry is kept in a
static cache (`RtStaticCache`). `--rt-view` and `--scene-view` line up with the raster picture in the race and the main menu.
A race logs no `[RT` line with every effect off.

## Lights

`patches/nfsmw/scene_camera.cpp` names the registers of the title's `world.fx` constant table: `LightDirVec` c36, `DiffuseColour`
c37, `AmbientColour` c44, four `Lights` from c5 with `ActiveAuxiliaryLight0` to 3 at c21.

Lamps: `sub_8221BAB8` loads "LightPack" chunks (`0x80135000`; lights of 96 bytes in `0x00135003`):

    lis r9,-32749
    ori r8,r9,20480        0x80135000
    cmplw cr6,r11,r8

None was loaded in this race (logged at that function), and none was found in `TRACKS\STREAML2RA.BUN` or `L2RA.BUN`. The file
holds `JDLZ` members, which were unpacked, and `HUFF` members, which were not, so the search is not complete. The lamp code has not
been seen working: no scene so far has had one lit.

## Milestone 3: shadows, occlusion, reflections

| Effect | What it does here | Race |
| :--- | :--- | :--- |
| `RtShadows` | the sun, traced in the current frame; applied after a band's solid draws. Cars use their own `ShadowColour` | 86 fps, 104 without |
| `RtSoftShadows` | the sun's real size, SIGMA denoiser | in the runs below |
| `RtAo` | weakens the sky's part of the light only | clean |
| `RtReflections` | car paint. Rays step through the car's own body, up to 8 times | 81 fps alone |

Leaf textures are sampled at a 2 cm footprint, so light passes between leaves. The main menu keeps the title's own lighting: its
shiny floor is an upside-down car behind a see-through floor, which traced light cannot tell from a real one.

Estimates, not values from the title: 0.35 for the vertices' usual shade (it gives the darkness and tint of the title's own road
shadow), 0.35 for the share of reflections in car paint, 0.6 for how much of the light occlusion can take.

## Bounce light, ReSTIR, path tracing

| Settings | fps |
| :--- | :--- |
| Bounce light, ReSTIR on / off | 84.4 / 84.4, near-identical pictures |
| Path tracing, 1 / 3 / 8 bounces, with shadows and occlusion | 79.8 / 84.4 / 78.7 |
| Path tracing with reflections too, D3D12 | 81.6 |

1 and 8 bounces look nearly the same in this daylight scene.

## Denoisers, DXR 1.2, neural rendering

Each added to path tracing (84.4 fps):

| Feature | Result |
| :--- | :--- |
| NRD off | 86.6 fps, slightly more grain on the bumper |
| DLSS Ray Reconstruction, native | 75.9 fps, clean |
| FSR Ray Regeneration | not run: needs an AMD GPU |
| SER and opacity micromaps | 79.1 fps: slower, off by default and in no preset |
| Neural Radiance Cache | 75.3 fps, no better picture: off by default and in no preset |
| SM 6.10 LinAlg | `rt_linalg` passes; the installed driver does not offer it, so it does not run. The page says so |
| DLSS 5 | own-files slot only; "No files" |

## Neural Texture Compression

`.ntc` files in `mods\materials`. Nine tinted test replacements packed with `ntc_pack` (about 36 dB) showed in the race, 95 fps, 0
errors. `ntc_pack` takes 32-bit RGBA `.dds`, not block-compressed ones.

## Material overrides, DirectStorage

Replacements in `mods\materials` are named by texture identity; `--dump-textures DIR` lists them. The neural texture test above is
the only run of them in this phase.

## Neural Radiance Cache: tuning

`RtNrcRadiance` and `RtNrcFeatureSize` apply when the cache is next made. Only the defaults (1 and 0.05) have been compared in a picture.

## Vulkan

The same path-traced race with reflections looks as on D3D12, 0 errors in 2 runs. One run spent 2.2 s building 57 compute pipelines
the first time. The log gives no frame rate on Vulkan, so its speed is not known.

## Photo Mode

F9 or Back + right stick click. `patches/nfsmw/photo_view.cpp` replaces the view matrix in `sub_8243EAC0`; `frame_rate.cpp` makes a
frame last 0 ms in `sub_823AFE20` while the clocks are stopped, because the title measures time with `mftb`. That function takes the
frame's milliseconds in r3 (`extsw r11,r3`, `std r11,80(r1)`, `lfd f0,80(r1)`, `fcfid f13,f0`). The mirror is hidden
with the HUD in `sub_8245CA98`, the hook that also fits its picture to its frame on ultrawide. Checked with a simulated controller
and keys: move, turn, zoom, depth of field, HUD, and leaving at the same moment, from a race, the pause menu and the main menu.

## Presets

Picked in PC Settings > Graphics during the race:

| Preset | Upscaler | Ray tracing | fps |
| :--- | :--- | :--- | :--- |
| Ultra (Auto on the RTX 5090) | DLSS quality | all, path tracing, Ray Reconstruction | 75.8 |
| High | DLSS quality | all but path tracing, Ray Reconstruction | 74.5 |
| Medium | DLSS balanced | hard shadows, occlusion | 78.4 |
| Low | DLSS performance | none | 88.5 |

Without a preset or upscaler the race ran at 100.2. Only `auto` is applied from `graphics.ini`; the levels must be picked in the
game, and the file says so. Other GPUs' choices are covered by the `graphics_preset` unit test, not by running on them.

## Settings page

Every changeable Ray Tracing row was switched and put back over the main menu and over a paused race: each saved, 0 errors.
`FSR Ray Regeneration` stays greyed out here. A setting written by hand as `1` or `true` was shown as "1" and greyed out the rows
that depend on it; the page now reads it as On (`runtime/kernel/pc_settings.cpp`).

## Debug markers

`NFSMW_GPU_MARKER_LOG=1`, a race with path tracing, reflections, soft shadows and Ray Reconstruction: every command inside a marker
but one, an upload at frame 0 while the renderer starts.

## Limits

* A small, faint darker patch at the lower right of the IS 300's bumper whenever shadows are traced.
* Shadows of things never yet on screen are missing.
* Only one daytime race and the main menu have been looked at: no night, rain at length, city or police.
* D3D12 debug layer: 1477 (an unused depth format on flat 2D draws) and 989 only.
