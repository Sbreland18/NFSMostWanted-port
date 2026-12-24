# Phase 2 wrap-up

Dev PC, RTX 5090, 1280x720. Details and commands: `phase2-first-frame.md`.

| Item | State | Where |
| :--- | :--- | :--- |
| Title screen, menus, career opening, first race, Custom Race on D3D12 | done | `runtime/gpu/` |
| The same on Vulkan | first race and Custom Race match D3D12 by eye | `Backend = vulkan` |
| Sky, shadow map, exposure, glow, ground shader | fixed | `command_processor_draw.cpp`, XenosRecomp fork |
| Speed | races 60 fps; heaviest cutscene shots about 52 | open item |
| Cutscene clock and hitches | fixed; longest frame 73 ms | `patches/nfsmw/cutscene_clock.cpp`, `d3d12_device.cpp` |
| Render tests (title, race on both backends) | pass | `runtime/nfsmw_runtime.cmake` |
| `--gpu-validation`, D3D12 | only the five start-up ID 989 messages | `phase2-first-frame.md` |

**Not done**

* Vulkan with its validation layer: the layer is not built here, so "0 validation messages" is unproven on Vulkan.
* Nothing was compared with a console.
* Free roam with traffic and police: the downtown tracks are locked on a new save, so this needs a later save.
* Logged gaps: resolve copy command 3 (clears only), a write to 0xC0000100.

**Questions for the owner**

* Do the crashes in the opening cutscene still sound early?
* Is there a save from further into the career that can be used for testing?
