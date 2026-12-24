# Phase 0 wrap-up

| Item | State | Where |
| :--- | :--- | :--- |
| Dump hashed, unpacked, headers read | done | `phase0.md`, `dump-sha256.txt`, `disc-sha256.txt` |
| Recompiler and shader translator forks, branch `nfsmw` | done | `tools/XenonRecomp`, `tools/XenosRecomp` |
| Analysis counts | all 0 (first count was wrong, corrected) | `recomp-status.md` |
| Full and Windows host-only builds, tests | 0 warnings, all pass | `recomp-status.md` |

**Not done**

* Linux host-only build: needs a cloud container with access to the repository. Phase 0 is not complete without it.
* `xex_unpack.py` was not compared with XexTool for this title.
