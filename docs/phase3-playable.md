# Phase 3: playable (in progress)

2026-12-23, dev PC, RTX 5090, D3D12, scripted presses, empty save, scratch folders.

**Multiplayer this title has:** Xbox Live only, through EA's lobby servers, and two-player Split Screen. The main menu has
no System Link entry and no System Link screen was found in the executable's strings. `-syslink` (`0x8202A3B4`) is a
start-up option read by `sub_828198C0` next to `-nosecure` and `-maxkey=`; it looks like EA's network library's own, and
nothing was found that passes it. So the offline LAN of the plan has nothing to connect to here; Split Screen is the
offline multiplayer. Choosing Xbox Live shows "Your current Xbox Live privileges prevent you from accessing this feature"
and returns to the main menu.

**Split Screen:** Quick Race, Split Screen, Circuit, Ironwood Estates, a car for each player, "Player 2 press START". Both
players drove separately, 60.0 fps, 0 stubs. Player 2 was scripted (`--press 2:RT@112:18`); the input layer gives each
connected gamepad its own player, but two real gamepads were not tried. The keyboard and the first gamepad are both player 1.

**Stub audit so far:** 0 stubs in the career opening, Custom Race, Quick Play, Split Screen, the Xbox Live message and
the first Alias Manager page. Left: My Cars, Options, the rest of Alias Manager, career free roam.

**Controls:** the loading screen's own Controls page matches the owner's list.
