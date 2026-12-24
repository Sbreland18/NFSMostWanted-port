# Phase 6 wrap-up

Details: `phase6-vulkan.md`.

| Item | State | Where |
| :--- | :--- | :--- |
| Linux host-only build and tests | passed at 059b060 | `phase6-vulkan.md` |
| Patches, runners and game main compiled in host-only builds | done on Windows; Linux to be checked | `runtime/CMakeLists.txt` |
| `xex_unpack.py` | matches XenonRecomp's own reader | `tools/xex_unpack.py` |
| Vulkan with the validation layer | 0 errors in two races | `tools/build_vulkan_layers.py` |
| Steam Deck preset, 1280x800 | done on the dev PC with a simulated Deck GPU | `runtime/kernel/port_config.cpp` |

**Not done**

* The game on Linux or a Steam Deck: no such machine here. That covers SDL audio, `memfd` memory, the signal crash handler, present
  wait and HDR10 there.
* A comparison with XexTool itself.
* NRD on Linux: needs CMake 3.30. Upscalers on Linux: the pinned SDKs are Windows only.
* Dynamic resolution and frame generation on Vulkan.

**Question for the owner**

* Is a Linux PC or Steam Deck available for a first run of the game?
