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
| Linux launcher and AppImage | built at 8637ad5; fixes since then not yet run there | `launcher/packaging/linux/` |
| v0.1.0 | not tagged | needs the owner |

**Not done**

* A run on Linux, a real Steam library, a controller in the launcher (see Limits in `phase7-launcher.md`).
* Code signing and hosting the page: the owner's decision.

**Question for the owner**

* Tag and publish v0.1.0 once the Linux build is in?
