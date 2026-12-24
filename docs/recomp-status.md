# Recompilation status

Fork: `Sbreland18/XenonRecomp` branch `nfsmw`, from `bk-trilogy` at `92050e3`. `powershell tools/recomp.ps1`,
dev PC, 2026-12-23.

| Functions | Unsupported instr. | Traps in generated code | Switch errors | Missed jump tables | Split functions | `// ERROR` | XenonRecomp exit |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| 56,650 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

## Burn-down

| Step | Result |
| :--- | :--- |
| XenonAnalyse | 509 tables |
| First run | 56,793 functions, 1 unsupported instruction, 1,899 switch errors (2 tables), 1,900 `// ERROR` |
| Fork: `vpkswss128` handled as `vpkswss` | 0 unsupported |
| 2 tables read past their end (`0x825725B0`: 7 entries, `0x82576FD0`: 8) | 0 switch errors |
| 3 tables cut short, which nothing reported (`0x822C7720`: 10, `0x822C89F8`: 7, `0x822E7CE0`: 7) | corrected |
| 2 missed tables verified by their `cmplwi`, 17 that end exactly at their lowest case label | 0 missed |
| Halfword-offset table at `0x82063BA8` (18 entries, callers check `cmplwi r5,17`) | 0 reported |

### Correction: 27 traps the first count missed

The first "0 unsupported" was wrong. XenonRecomp knew four instructions only in part and wrote a breakpoint
(`__builtin_debugtrap`) for the forms it did not know, without reporting them. The owner's first drive reached one
and the game closed when the race took over from the intro (`sub_8245CA98`, `vpkd3d128 v10,v10,4,2,2`; Windows
Application Error 0x80000003 at +0x11348DA, nothing in the port's log).

| Instruction | Missing form | Places |
| :--- | :--- | ---: |
| `vpkd3d128` | type 4 (four signed shorts), type 3 (two half floats) | 7 |
| `vupkd3d128` | type 3 (two half floats) | 8 |
| `vcmpbfp`, `vcmpbfp128` | all (bounds compare) | 12 |

Also fixed: `vpkd3d128` type 5 (four half floats) wrote its result over its source while reading it, so the 8 places
that pack a register into itself got wrong numbers, silently.

All are in the fork. Each generated form was compared with a separate scalar reference on 400,000 random vectors
(NaNs, denormals and out-of-range values included): 0 differences. An unknown form is now printed as "Unsupported
instruction form", `tools/recomp.ps1` counts the traps in the generated code, and the crash handler reports one with
its guest function (`runtime/kernel/host_os.cpp`).

529 tables in total. `find_split_functions.py` lists two functions for review: `0x8236D650` ends in a call to
`exit` and `0x82885648` in a thread exit, so the code after each is a separate function.

setjmp `0x826BF180` and longjmp `0x826BCD30` are named in `tools/nfsmw/config.toml`; both use the same offsets.

## Builds

Dev PC, clang-cl 23.1.5, RelWithDebInfo, 2026-12-23.

| Build | Warnings | ctest |
| :--- | ---: | :--- |
| Full (`build/main`) | 0 | 21 of 21 passed |
| Windows host-only (`build/host`) | 0 | 16 of 16 passed |
| Linux host-only (cloud) | 0 | 15 of 16 passed, 1 skipped (`xex_unpack_nfsmw`, needs the game data) |

Linux host-only: commit `3068985`, Ubuntu 24.04.5, clang 18.1.3, CMake 3.28.3, Ninja 1.11.1, no source changes. All
submodules and 25 of 25 SDKs in place (5 Windows-only ones skipped). The Vulkan backend is built; FSR, XeSS and
Streamline are left out (Windows binaries only), and so is NRD (needs CMake 3.30). Compiled and unit-tested only: no
game code, GPU or window. With `-Wall -Wextra` the first-party code gives 159 warnings: 155
`-Wmissing-field-initializers` in `runtime/gpu/vulkan/vulkan_device.cpp` and 4 unused names in
`runtime/kernel/imports.cpp`.

The full build adds the two boot tests (docs/phase1-boot.md) and three render tests (docs/phase2-first-frame.md).

## Phase 4

Linux check at d018a6e, reported by the project's Linux thread (Ubuntu 24.04.5, clang 18.1.3, CMake 3.28.3, host-only): 0 warnings,
14 of 15 tests passed, `xex_unpack_nfsmw` skipped (needs game data). FSR, XeSS and Streamline (Windows only) and NRD (needs CMake
3.30) are left out. `-Wall -Wextra` on first-party code: 159 warnings, as in Phase 0 (155 missing `pNext` initialisers in
`vulkan_device.cpp`, 4 unused names in `imports.cpp`). Compiling and unit tests only: no game code, GPU or window.

## Phase 5

Linux check at 059b060, same thread, machine and options as Phase 4's: 664 steps, 0 warnings, 14 of 15 tests passed, `xex_unpack_nfsmw`
skipped. `-Wall -Wextra`: the same 159 warnings.

Linux check at 5a1eaf2, same thread, machine and options: 677 steps, 0 warnings, 14 of 15 tests passed, `xex_unpack_nfsmw` skipped
(needs the game data). `NFSMWCompileCheck` built there: 13 objects from `patches/`, the game main and the runners, not linked.
`-Wall -Wextra`: 159 first-party warnings, as before, none from those 13. No GPU, window or game run; NRD left out.
