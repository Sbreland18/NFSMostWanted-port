# Phase 3 wrap-up

Dev PC, RTX 5090, D3D12, 1280x720. Details and commands: `phase3-playable.md`.

| Item | State | Where |
| :--- | :--- | :--- |
| Keyboard, mouse, gamepad on the owner's control list | done; gamepad only through scripted presses | `runtime/input/` |
| Split Screen, two gamepads or keyboard and gamepad | done; second mode is `KeyboardSeparate` | `runtime/input/host_input.cpp` |
| Saves with rolling backups | done | `runtime/kernel/` |
| Mods folder | done for in-memory bundles, archives and disc files | `patches/nfsmw/mods_archive.cpp` |
| Xbox Live entry hidden | done; `HideLiveMenuEntries` | `patches/nfsmw/menu_entries.cpp` |
| Six-channel sound, presets, mute on focus loss | done | `runtime/audio/` |
| Movie sound and picture | in step (12 ms) | the title's own player |
| Opening cutscene sound and picture | in step | `patches/nfsmw/cutscene_clock.cpp` |
| Stub audit: menus, career opening, Custom Race, Split Screen, first Challenge | 0 stubs | `phase3-playable.md` |
| Long drive | no crash in 15 minutes, first three career races, 0 stubs | `phase3-playable.md` |

**Not done**

* Career free roam: stub audit and D-pad actions (safe house, Blacklist, map, SMS) need a later save.
* System Link: this title has none, so the offline LAN has nothing to connect to. Its setting is greyed out.
* AI for player 2: worked in a test build, not built. The owner decided to skip it (2026-12-24).
* Mods of a different size than the original, and track streaming files.
* A physical controller has not been tried by the port's tests.

**Questions for the owner**

* Is there a save from further into the career?
* Is AI for player 2 in Split Screen wanted? Answered 2026-12-24: skip it.
