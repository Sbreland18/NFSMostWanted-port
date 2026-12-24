# Open items

* **Controls:** the driving controls were checked with scripted input (docs/phase2-first-frame.md). Still to check:
  a physical gamepad, reset car (Back), and the D-pad actions in free roam.
* **Sound in crashes:** the owner heard good sound in their first run, "maybe like a tad off from when crashes
  happened", meaning cars hitting other cars in the opening cutscene. Two causes fixed (phase2-first-frame.md, Cutscene
  clock); the owner has not listened again yet.
* **Warning lamp drawn as a square:** the lamp on a barrel in the opening cutscene (about 97 to 99 s on the scripted
  route) shows its whole square texture, without the round cut-out. Next: trace a frame that shows it.
* **Heaviest cutscene shots:** about 52 fps at around 9,000 draws a frame. The render thread is the limit and its time is
  spread thinly (hashing 7%, waiting for the game 13%, nothing else above 5%). Next: record draws on more than one thread.
* **Opening cutscene sound:** the last crash is still about 0.8 s ahead of the picture; needs a comparison with a console.
* **Linux host-only build:** not run yet. It runs in a cloud container, which needs the repository on GitHub.
* **Launcher:** not copied from TheRoyaltyBox yet; it comes with its new manifest and theme in Phase 7.
* **Imports:** 114 of the 366 imports are logged stubs (88 xam, 26 xboxkrnl); audit as they are hit.
* **`xex_unpack.py`:** output for this title has not been compared with XexTool's.
* **Carried-over guest facts to re-derive:** the button prompt texture hashes in
  `runtime/gpu/button_glyphs.cpp` belong to earlier games.
* **Archive format:** the ZDIR checksum and the compression of `ZZDATA` members other than `JDLZ`.
