# Phase 1: headless boot

First run 2026-12-23, dev PC, with no title patches (`patches/nfsmw/` is empty).

* The title opens `NFS\\ZDIR.BIN` and its ten `ZZDATA` archives, plays the three logo movies, then
  the attract movie from about 20 s to 82 s. It then loads `CARS\\BMWM3GTRE46` and `Tracks\\StreamL2RA`.
* It presents about 30 frames a second: 300 swaps after 11.5 s, 2,400 after 84 s.
* An 85 s run hit 0 distinct stubs. Menus and gameplay have not been reached or audited.
* The title asks for each loose file first and reads its archives when that is missing, so
  `--exit-on-open` now counts the request as well as a successful open (`runtime/kernel/kernel_io.cpp`).

**Tests:** `nfsmw_boot_reaches_main_loop` (300 swaps, 11.6 s) and `nfsmw_boot_reaches_front_end` (Start skips
the attract movie, then the car model is requested, 24.2 s). Both use their own scratch save folder.
Full build: 18 of 18 tests passed, 0 warnings.

**Limits:** headless means no picture was drawn or checked. That is Phase 2.
