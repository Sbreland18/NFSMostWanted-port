# Phase 7: launcher and local builder

`launcher/` (Rust 1.100.1, Slint 1.19.1). Started from the launcher of `Sbreland18/TheRoyaltyBox`, changed from three
games to one. Nothing was downloaded to build it: every crate in `Cargo.lock` was already in the local cache.

## What it does

* **Garage, Spec Sheet, Your Disc, Workshop, Tuning, Mods & Tools** (`ui/app.slint`), plus About and Achievements.
  Theme "Night Shift", with Daylight, High contrast and Reduced motion. Sounds are generated (`src/sounds.rs`).
* **Your Disc** takes a GOD package, an `.iso` or an extracted folder and checks 49 files by SHA-256 against
  `src/manifest_files.rs`, made from `docs/disc-sha256.txt` by `tools/make_manifest.py`.
* **Workshop** runs pre-flight, extract, unpack, build XenonRecomp, translate, configure, compile and shader preparation
  (`src/pipeline.rs`), with progress, a log and Cancel. A launcher that is not inside a checkout offers **Get source**.
* **Play** passes `--config-dir`, `--save-dir` and `--mods-dir` of the selected profile (`src/setup.rs`).
* Install for this user or run portable, uninstall, profiles, upscaler modules, DLSS 5 slot, mods with a load order,
  Add to Steam, Save All Logs, Stable and Nightly updates.
* `web/`: the download page. `tools/package.py`: packages the exe, licences, changelog and `SHA256SUMS`, and refuses an
  exe that holds the packager's user folder path.

## Verified (Windows 11, RTX 5090, 2026-12-24; all in scratch folders under `build/`)

| What | Result |
| :--- | :--- |
| `cargo build --release --locked --offline` | 0 warnings |
| `cargo test --release --locked --offline` with `NFSMW_COPY` = the owner's GOD package | 29 passed, 3 ignored |
| the same copy test on an `.iso` made from the package, and on the extracted folder | 49 of 49 files each |
| `--build-headless` from the GOD package | exit 0 in 2 min 31 s; 346 shader variants, 0 failed; 8.7 GB |
| `--launch` | game presented 1,800 frames in 67 s, 0 ERROR lines; stopped by hand |
| two mods with the same file, then `--launch` | "1 files override the disc" |
| `--choose install`, `--choose portable`, `--uninstall` | files and shortcuts made; uninstall kept profiles, mods and settings |
| `--add-to-steam` twice on a made-up `shortcuts.vdf` | one entry, backup written on the second run |
| `--save-logs` | zip with diagnostic, log and mod list; no saves |
| `real_remote` test (GitHub clone with submodules, check, apply) | passed, 80 s |
| fresh clone at 8637ad5, `fetch_sdks.py`, then `--build-headless` with the packaged exe | 29 of 29 SDKs and trees in 52 s; build exit 0 in 2 min 33 s, 0 failed shaders |
| `python launcher/tools/package.py` | packaged; user name not found in the exe |

Found by looking at the pages: Daylight had white text on white buttons, because the standard widgets followed Windows'
dark mode. They now follow the launcher's theme.

## Release v0.1.0 (2026-12-24)

Tag v0.1.0 at b2b57ef. Files: the `.exe`, the `.AppImage`, `SHA256SUMS`, both licence lists and the changelog. Downloaded again without
a sign-in: all checksums match, and the downloaded `.exe` opens and says "up to date at v0.1.0". Uploaded with GitHub CLI 2.108.0
(`build/ghcli/`, owner approved), signed out afterwards.

* **AppImage** (container, by the Linux thread): Rust 1.100.1, 0 warnings, 31 tests passed, 3 ignored. All six pages opened in a real
  X11 window under Xvfb. Needs glibc 2.35 or newer. Not tried: a start through FUSE, and a game build (no game files there).
* **Host-only build with NRD** (CMake 3.31.12): 704 steps, 0 warnings, 14 tests passed, 1 skipped (needs the game).
* **Download page:** https://sbreland18.github.io/NFSMostWanted-port/ is the branch `gh-pages`: `launcher/web/` plus `stable/SHA256SUMS`. For each release,
  update both there and the version in `index.html`. The Nightly button shows only once `nightly/SHA256SUMS` exists there.
* To do for the next release: put the Linux licence list inside the AppImage.

## Linux packages

The build needs clang 18+, CMake 3.25+, Ninja, Python 3, Git, pkg-config and the development packages listed in `CLAUDE.md`,
section 5. The launcher's window needs `libxkbcommon-x11`. `make-appimage.sh` takes only the pinned appimagetool 1.9.1 and
uses the AppImage runtime inside it.

## Limits

* The buttons were driven by command-line options and pictures, not by hand. Cancel, drag and drop, a controller, and
  creating or deleting a profile in the window were not tried. `--uninstall --remove-profiles` is covered by a unit test only.
* The fresh-clone build was run by command, not with the **Get source** button, on a PC that already has the build tools.
* A real Steam library, and a PC without the build tools, were not tried.
* The exe is not signed.
