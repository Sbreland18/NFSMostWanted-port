# Phase 4 wrap-up

Dev PC, RTX 5090, 3440x1440. Details and commands: `phase4-modernization.md`.

| Item | State | Where |
| :--- | :--- | :--- |
| Unlocked frame rate, limits, pause on focus loss | done | `patches/nfsmw/` (frame rate), `phase4-modernization.md` |
| Drawing speed | 97 to 137 fps, from 66 to 77 | `runtime/gpu/` |
| Resolution, ultrawide, 32:9, 16:10 | done | `patches/nfsmw/widescreen.cpp` |
| Borderless, HDR10, tearing for variable refresh | done on D3D12 and Vulkan | `runtime/gpu/` |
| PC Settings, Controls, Achievements in both menus, with mouse | done | `patches/nfsmw/menu_entries.cpp` |
| Achievements: list, pop-up, store | done; checked with a test unlock | `runtime/kernel/achievements.cpp` |
| Language | done; ten languages | `patches/nfsmw/language.cpp` |
| Motion blur, bloom, depth of field, camera shake | done | `patches/nfsmw/effects.cpp` |
| DLSS, FSR, XeSS | done; FSR also on Vulkan | `patches/nfsmw/scene_camera.cpp`, `runtime/gpu/` |
| Frame generation, dynamic resolution, Reflex | done on D3D12 | `runtime/gpu/d3d12/` |
| Mip levels, anisotropic filtering | done | `runtime/gpu/command_processor_draw.cpp` |
| Shader prebuild | done; 346 variants, 0 failed | `runtime/gpu/shader_prebuild.cpp` |
| PlayStation prompts, colour filters | done | `runtime/gpu/button_glyphs.cpp` |

Linux check at d018a6e, reported by the project's Linux thread (Ubuntu 24.04.5, clang 18.1.3, CMake 3.28.3, host-only): 0 warnings,
14 of 15 tests passed, `xex_unpack_nfsmw` skipped (needs game data). FSR, XeSS and Streamline (Windows only) and NRD (needs CMake
3.30) are left out. `-Wall -Wextra` on first-party code: 159 warnings, as in Phase 0 (155 missing `pNext` initialisers in
`vulkan_device.cpp`, 4 unused names in `imports.cpp`). Compiling and unit tests only: no game code, GPU or window.

**Not done**

* An achievement unlocked by the title itself, and the open city: both need a later save.
* Subtitle size: no hook looked for yet. Hold or toggle: the port has not looked for an action it would suit.
* Upscalers in Split Screen, and career cutscenes and Split Screen outside 16:9, have not been looked at.
* The Vulkan validation layer is not built.
* FSR frame generation shows a faint ghost of the exhaust pipe below the car.
* How strong the glow and the tyre smoke look has not been compared with a console.
* Many comments in the shared renderer and kernel code still name earlier games.

**Questions for the owner**

* Is there a save from further into the career?
* Is AI for player 2 in Split Screen wanted? Answered 2026-12-24: skip it.
