# Phase 7 wrap-up

Details: `phase7-launcher.md`.

| Item | State | Where |
| :--- | :--- | :--- |
| Launcher for this game, theme, sounds | done on Windows | `launcher/` |
| Checking the owner's copy | GOD, `.iso` and folder pass | `launcher/src/evidence.rs` |
| Local build and launch | done from the GOD package | `launcher/src/pipeline.rs`, `step3.rs` |
| Install, portable, uninstall, mods, logs, updates | done in scratch folders | `launcher/src/` |
| Add to Steam | done on a made-up file | `launcher/src/steam.rs` |
| Download page | written, not hosted | `launcher/web/` |
| Linux launcher and AppImage | built from the tag with Rust 1.100.1; 31 tests passed; all six pages opened in a real window | `launcher/packaging/linux/` |
| v0.1.0 | published 2026-12-24 from tag v0.1.0 (b2b57ef), as the owner asked | GitHub releases |

**Not done**

* A run on Linux, a real Steam library, a controller in the launcher (see Limits in `phase7-launcher.md`).
* Code signing and hosting the page: the owner's decision.

**Questions for the owner**

* Is a Linux PC or Steam Deck available for a first run of the game?
* Should the download page (`launcher/web/`) be hosted? The releases page works without it.
