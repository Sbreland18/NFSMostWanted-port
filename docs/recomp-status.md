# Recompilation status

Fork: `Sbreland18/XenonRecomp` branch `nfsmw`, from `bk-trilogy` at `92050e3`. `powershell tools/recomp.ps1`,
dev PC, 2026-12-23.

| Functions | Unsupported instr. | Switch errors | Missed jump tables | Split functions | `// ERROR` | XenonRecomp exit |
| ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| 56,650 | 0 | 0 | 0 | 0 | 0 | 0 |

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

529 tables in total. `find_split_functions.py` lists two functions for review: `0x8236D650` ends in a call to
`exit` and `0x82885648` in a thread exit, so the code after each is a separate function.

setjmp `0x826BF180` and longjmp `0x826BCD30` are named in `tools/nfsmw/config.toml`; both use the same offsets.

## Builds

Dev PC, clang-cl 23.1.5, RelWithDebInfo, 2026-12-23.

| Build | Warnings | ctest |
| :--- | ---: | :--- |
| Full (`build/main`) | 0 | 16 of 16 passed |
| Windows host-only (`build/host`) | 0 | 16 of 16 passed |
| Linux host-only | not run | not run |

The tests cover the shared runtime and the unpacker; the game's own boot and render tests come in Phases 1 and 2.
