# Phase 5 wrap-up

Dev PC, RTX 5090, 3440x1440. Details and numbers: `phase5-rt.md`.

| Item | State | Where |
| :--- | :--- | :--- |
| Scene geometry, sun and sky light | done | `runtime/gpu/scene_capture.h`, `patches/nfsmw/scene_camera.cpp` |
| Lamps | code in, never seen lit | `patches/nfsmw/scene_camera.cpp` |
| Shadows, occlusion, reflections, bounce light, ReSTIR | done | `runtime/rt/` |
| Path tracing, 1 to 8 bounces | done | `runtime/rt/rt_scene.cpp` |
| NRD, DLSS Ray Reconstruction | done | `runtime/rt/rt_denoiser.cpp`, `runtime/gpu/d3d12/` |
| SER, opacity micromaps, Neural Radiance Cache | run; slower here, so off | `runtime/rt/` |
| Neural textures | done with test replacements | `runtime/gpu/d3d12/d3d12_ntc.cpp` |
| SM 6.10 LinAlg | unit test only; the driver does not offer it | `runtime/rt/rt_linalg.cpp` |
| Photo Mode | done | `patches/nfsmw/photo_view.cpp` |
| Presets | done; Auto, Ultra, High, Medium and Low run | `runtime/gpu/graphics_preset.cpp` |
| Ray Tracing page, main menu and pause menu | done | `runtime/kernel/pc_settings.cpp` |
| Ray tracing on Vulkan | same picture, speed not measured | `runtime/gpu/vulkan/` |

**Not done**

* FSR Ray Regeneration: needs an AMD GPU. DLSS 5: no files.
* Lamps, night, city and police scenes: need a later save.
* The main menu keeps the title's own lighting.
* A faint darker patch on one bumper with traced shadows.
* The Linux build has not been checked since d018a6e.
* The Vulkan validation layer is not built.

**Questions for the owner**

* Is there a save from further into the career?
* Is AI for player 2 in Split Screen wanted?
