# Phase 2: first frame (in progress)

2026-12-23, dev PC (RTX 5090, driver 621.47), Direct3D 12, 1280x720, no title patches. Run with `--mute`,
`UnlockFrameRate = off`, scratch save / mods / config folders and scripted presses.

**Seen in captures:** the title screen, alias prompt, main menu with its 3D garage, career menu, loading
screen, the police-camera intro, the opening city scenes with both cars, and the first race with its HUD, map,
mirror and sky, through to "Six Days Ago...". No crash, 0 stubs hit.

**Crash in the owner's first drive, fixed:** the game closed when the race took over from the intro. The recompiler
had left breakpoints for instructions it only partly knew (docs/recomp-status.md, "Correction"). A 140 s run with
the fix passed that point (90.8 s) and went on to the next scene. It held only the accelerator, so steering, the
brakes and the other controls are not covered by it.

**Diagnostic:** `--census-registers` logs each distinct colour target, resolve and texture format, exponent bias and
gamma ramp once. In that run every exponent bias was 0, so a missed bias does not explain the dark picture.

**Measured:** main menu 60 fps. The career opening ran at 34 to 51 fps with GPU time of 0.6 to 2.7 ms a frame, so the
limit is on the CPU side; the race ran at 36 to 49 fps.

**Speed, first round:** sampling the busy threads in the race showed the thread that translates draw commands fully
used (99.6 % executing, about 3300 draws a frame). Byte-swapping a word at a time, no text formatting for repeated
warnings, fewer hashes per small draw, whole-block texture unpacking, and `/Ob2` for `runtime/` (CMake's
RelWithDebInfo default, `/Ob1`, does not inline ordinary functions) took a draw from 5.2 us to 3.3 us. Race alone on
the PC, RTX 5090: 53.7 and 58.5 fps in two 10 s windows (100 to 115 s); the city before it 44 to 50 fps. That thread
is still the limit.

**Gamma ramp:** the title's ramp (`sub_82458C20`: `65535 * (i / 255) ^ 0.81`, then the D3D library's BT.709
conversion) is applied when the frame is presented, on D3D12 and in the Vulkan code (Vulkan not run). It maps 32 to
32, 64 to 68 and 128 to 134 of 255: a small lift in the midtones.

**Controls, checked in the first race** with scripted input on a virtual pad and through the keyboard bindings, from
frames 0.25 to 1 s apart: accelerate, brake, steering both ways, handbrake, nitrous, Speedbreaker, camera, rear
view (LB / Q and Y / C both look back), pause and resume, and gears on the right stick / R and F (they shift in
automatic too). Camera and rear view were only seen working from the keyboard run. Not checked: a physical gamepad, reset car (Back), the D-pad actions, and the menu-only buttons.

**Mouse shifted gears, fixed:** mouse movement drove the right stick, so a nudge in any direction changed gear.
`MouseShift` (bindings.ini, off by default, with a PC Settings row) now decides that; an older file's
`MouseAim = stick` no longer has an effect here. Repeated with that older file: third gear held through four nudges.

**Sound:** `--check-audio 100:20` over the race: RMS -20.4 dBFS, every frame heard, all six channels carry signal;
the centre channel reaches full scale in 0.02 % of samples. This shows sound is produced, not that it sounds right.

**Black sky and dark cutscene, fixed** (found by comparing `--trace-draws` of a cutscene frame and a race frame):

* The cutscene's final pass (PS `ED7D7EEA75715D08`) blends in a blurred 640x360 copy of the scene by depth. The draw
  that makes the copy (VS `22E7351748CB2D37`) was rejected: it fetches nine texture coordinates from a 24-byte
  vertex and uses the first. Elements hanging over the end of the buffer now read as zeros.
* The shadow map is a 1600x1600 surface, and was drawn into the shared 1280x720 target, so the rest of it was lost
  and what it lights was in shadow. A surface that does not fit now gets a target of its own (`SelectSurface`).

Captured before and after on D3D12, RTX 5090, 92 to 105 s: sky, sunlight, smoke and cast shadows are now there. Not
compared with a console.

The plain white capture at 22 s is not a fault: captured once a second, the attract movie cuts between white flashes
(20, 22, 24 s) and car shots.

**Vulkan:** `Backend = vulkan` runs the same route to the first race; eight captures (movies, main menu, cutscene, race)
show the same picture as D3D12 by eye, fixes included.

**D3D12 debug layer** (`--gpu-validation`, same route, 112 s): only ID 989 (CheckFeatureSupport is superseded),
reported at start-up; no other message.

**Cutscene clock** (`patches/nfsmw/cutscene_clock.cpp`): the title drops time on slow frames in two places, while the
cutscene's soundtrack plays on. `sub_823C6500` caps a frame at 7/60 s in a cutscene (4/60 s while driving), and
`sub_823A20C0` runs at most 6 steps of 1/60 s a frame. In a cutscene the hooks raise the first limit to 30/60 s and run the
steps left over; driving is unchanged. Checked on the career opening (RTX 5090, D3D12):

* Before: the last crash was heard about 1.2 to 1.9 s before its picture, more when the frame rate was lower.
* After: 0.07 s dropped in 47.8 s, 62 steps caught up, normal limits back when the race starts.
* The crash is still heard roughly 0.8 s before the explosion is seen. The soundtrack is 48 kHz by its header, and the
  scene's slow motion follows a curve in its own data, so this may be how the scene was made. It was not compared with a
  console.

**Hitches at camera cuts** (`CreatePooledBuffer`, D3D12): each cached guest vertex or index buffer was a committed
resource, 0.16 ms to make and 0.08 ms to release. A cut makes up to about 2,200 and the cleanup every 60 frames drops up to
2,500, so frames of 50 to 400 ms followed. They are now placed in shared 32 MB heaps and reused. Vulkan already
sub-allocates (VMA). Same route, RTX 5090, frames over 50 ms during the cutscene: about 45 before, 2 after (52 and 57 ms in the
log; the game's own longest frame 73 ms), and no steps to catch up. The log's "Long frame" lines show what such a frame did.
The pool passed 512 MB in the cutscene and is not trimmed. With `--gpu-validation` the cutscene gave only the ID 989
messages already seen at start-up.

**Render thread speed:** three changes that give the same results as before. `PhysicalToGuest` remembers the allocations it
found (until any allocation or free; covered by `guest_memory_test`), guest bytes are hashed with AVX2 when the CPU has it
(`fast_hash_avx2.cpp`), and shader hashes are remembered (`ShaderHash`). Cutscene, 10 s averages, one run before and two
after: 48.6 to 52.4 and 52.3 fps in the heaviest stretch (about 9,000 draws a frame), 56.7 to 59.2 later, 60.0 at the end.

**Sound output:** new log lines every 10 s count output gaps and late decoding. A race with several wall hits and the
cutscene had no gaps; the first wall hit was heard within about 0.05 s of its picture.

**Not verified yet**

* Correctness: nothing was compared with an Xbox 360 or Xenia. A flat yellow-orange square stands on a barrel in the
  cutscene; it may be a warning light drawn wrongly.
* Two logged gaps: "Resolve from colour target 1 is not supported yet" and "write to unallocated physical
  0xC0000100".
* Vulkan was not run with its validation layer (not built here). The render tests are not written.
