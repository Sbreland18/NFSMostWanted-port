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
limit is on the CPU side; the race ran at 36 to 49 fps. The cause is not known yet.

**Not verified yet**

* Driving: controls other than the accelerator.
* Correctness: nothing was compared with an Xbox 360 or Xenia. The intro's city scenes look dark, with a black sky;
  the race has its sky.
* The title's gamma ramp (`sub_82458C20`: `65535 * (i / 255) ^ 0.81`, then the D3D library's BT.709 conversion) is not
  applied to the presented picture. It maps 32 to 32, 64 to 68 and 128 to 134 of 255: a small lift in the midtones.
* A capture 22 s after the window opened, during the intro movies, is plain white.
* Two logged gaps: "Resolve from colour target 1 is not supported yet" and "write to unallocated physical
  0xC0000100".
* Vulkan, `--gpu-validation`, audio and the render tests have not been run.
