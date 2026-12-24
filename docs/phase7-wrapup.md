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
| Linux launcher and AppImage | built and tested at bd1abf7 with Rust 1.97.0; no real window seen | `launcher/packaging/linux/` |
| v0.1.0 | Windows package made as a trial; not tagged | `launcher/tools/package.py`; needs the owner |

**Not done**

* A run on Linux, a real Steam library, a controller in the launcher (see Limits in `phase7-launcher.md`).
* Code signing and hosting the page: the owner's decision.

**Question for the owner**

* Tag and publish v0.1.0? The final `.AppImage` needs Rust 1.100.1 on the Linux machine first.
