# Open items

* **Controls:** the driving controls were checked with scripted input (docs/phase2-first-frame.md). Still to check:
  a physical gamepad, reset car (Back), and the D-pad actions in free roam.
* **Sound in crashes:** the owner heard good sound in their first run, "maybe like a tad off from when crashes
  happened", meaning cars hitting other cars in the opening cutscene. Two causes fixed (phase2-first-frame.md, Cutscene
  clock); the owner has not listened again yet.
* **Free roam:** speed with traffic and police is unmeasured; it needs a later save (downtown tracks are locked on a new one).
* **Vulkan:** slower than D3D12 (70 to 86 fps against about 100 in a race), and reports no GPU time, so no dynamic resolution.
* **Heaviest cutscene shots:** about 52 fps at around 9,000 draws a frame. The render thread is the limit and its time is
  spread thinly (hashing 7%, waiting for the game 13%, nothing else above 5%). Next: record draws on more than one thread.
* **Launcher:** works on Windows (docs/phase7-launcher.md). Still to try: Linux, a real Steam library, a controller, and
  Get source followed by a build on a PC without this checkout.
* **Imports:** 114 of the 366 imports are logged stubs (88 xam, 26 xboxkrnl); audit as they are hit.
* **`xex_unpack.py`:** matches XenonRecomp's own reader (docs/phase6-vulkan.md); not compared with XexTool's.
* **Comments that name earlier games:** in `runtime/gpu/` and `runtime/kernel/`; no text the player sees.
* **Tyre smoke and glow:** very bright at the start line; not compared with a console.
* **Archive format:** the ZDIR checksum and the compression of `ZZDATA` members other than `JDLZ`.
