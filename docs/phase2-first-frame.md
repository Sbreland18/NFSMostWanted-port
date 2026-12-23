# Phase 2: first frame (in progress)

2026-12-23, dev PC (RTX 5090, driver 621.47), Direct3D 12, 1280x720, no title patches. Run with `--mute`,
`UnlockFrameRate = off`, scratch save / mods / config folders and scripted presses.

**Seen in captures:** the title screen, alias prompt, main menu with its 3D garage, career menu, loading
screen, the police-camera intro, and the opening city scenes with both cars. No crash, 0 stubs hit.

**Measured:** main menu 60 fps. The career opening ran at 34 to 51 fps with GPU time not yet broken down.

**Not verified yet**

* Driving: no HUD or player control was seen; the scripted run ended during the opening scenes.
* Correctness: nothing was compared with an Xbox 360 or Xenia. The city scenes look dark.
* A capture 22 s after the window opened, during the intro movies, is plain white.
* Two logged gaps: "Resolve from colour target 1 is not supported yet" and "write to unallocated physical
  0xC0000100".
* Vulkan, `--gpu-validation`, audio and the render tests have not been run.
