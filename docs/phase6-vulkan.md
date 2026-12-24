# Phase 6: Vulkan, Linux and Steam Deck

Dev PC, RTX 5090, Windows 11, 3440x1440, scratch folders, Quick Race with the IS 300. **The game has not been run on Linux or on a
Steam Deck.** Linux results are from the project's Linux thread, in a cloud container without a GPU.

## Linux host-only build

Commit 059b060, before this phase's changes. Ubuntu 24.04.5, clang 18.1.3, CMake 3.28.3, SDKs 25 of 25: 0 warnings, 14 of 15 tests
passed, `xex_unpack_nfsmw` skipped (needs game data). With `-Wall -Wextra` 159 first-party warnings, as in Phase 0. NRD is left out
(needs CMake 3.30), and FSR, XeSS and Streamline (Windows only).

A host-only build now also compiles the patches, the runners and `game_main.cpp` (`NFSMWCompileCheck` in `runtime/CMakeLists.txt`),
with stand-in headers in place of the recompiled ones. They are not linked. On Windows: 0 warnings. Linux: 0 warnings, all 13 objects, at 5a1eaf2. Before
this, the Linux thread's `-fsyntax-only` pass over them, without `runner.cpp`, gave none.

The plan's Linux pitfalls: per-component paths, SDK archives, skipping NRD on an older CMake and finding `libdxcompiler.so` are
covered by that build and its tests (`vfs_mods`, `present_shaders` and the SDK fetch).

## `xex_unpack.py`

XexTool is not on the dev PC. The unpacked image was compared with the one XenonRecomp's own XEX reader (`XenonUtils/xex.cpp`) makes
from the same `default.xex`: 13,434,880 bytes each, equal but for the 366 import entries (`0x82000600` to `0x82000BBC`) and the
353 call stubs (`0x828A9A0C` to `0x828AB01C`), which that reader fills in itself.

## Validation layers

`python tools/build_vulkan_layers.py` builds the layer into `build/vulkan-layers/`. `Backend = vulkan --gpu-validation`, one race
without ray tracing and one with shadows, occlusion, reflections, bounce light and path tracing: 0 errors. The only warning is
"Vertex attribute ... not consumed by vertex shader", a hint.

## Speed

The log has a "Frame rate" line every 10 s on Vulkan too. The race without ray tracing ran at 70 to 86 fps, against about 100 on
D3D12 (one run each).

## Steam Deck preset

`Preset = auto --simulate-gpu steamdeck`: chosen by itself; Vulkan, borderless, 60 fps limit, no ray tracing. The race held 59.5 to
60 fps on the RTX 5090 with FSR, which says nothing about the Deck's speed. On Linux the preset has no upscaler.
`RenderResolution = 800`, `AspectRatio = 16:10`, no upscaler: drawn at 1280x800; menu, start line and driving look right.

Dynamic resolution needs the GPU's frame time, which the Vulkan backend does not report, so the preset's `DynamicResolution = 60` has
no effect on Vulkan.
