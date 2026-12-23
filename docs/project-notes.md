# Project notes

* Dev PC: Windows 11, RTX 5090 (driver 621.47). LLVM 23.1.5 (`C:\\Program Files\\LLVM`), CMake 4.4.4, Ninja
  1.13.2, Python 3.14.7, VS 2022 Build Tools, Windows SDK 10.0.26100.0. LLVM is not on PATH by default.
* Bootstrapped from `Sbreland18/TheRoyaltyBox` `main` at `8bf9c27` without its patches, docs, launcher,
  per-title configs, icons and bindings. Its per-title build framework is kept with one title, `nfsmw`.
* Fork branches `nfsmw` start from `bk-trilogy` in both XenonRecomp and XenosRecomp. That branch contains every
  commit of `condemned` and `condemned2`.
