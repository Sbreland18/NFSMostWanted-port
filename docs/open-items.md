# Open items

* **Controls:** the defaults follow the owner's list. Still to check in the running game: rear view (the list
  says "LB or Y"), manual shifting on the right stick, and that `MouseAim` does not shift gears, since the
  mouse drives the same stick.
* **Linux host-only build:** not run yet. It runs in a cloud container, which needs the repository on GitHub.
* **Launcher:** not copied from TheRoyaltyBox yet; it comes with its new manifest and theme in Phase 7.
* **Imports:** 114 of the 366 imports are logged stubs (88 xam, 26 xboxkrnl); audit as they are hit.
* **`xex_unpack.py`:** output for this title has not been compared with XexTool's.
* **Carried-over guest facts to re-derive:** the button prompt texture hashes in
  `runtime/gpu/button_glyphs.cpp` belong to earlier games.
* **Archive format:** the ZDIR checksum and the compression of `ZZDATA` members other than `JDLZ`.
