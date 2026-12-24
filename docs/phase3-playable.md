# Phase 3: playable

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
the first Alias Manager page, My Cars (add a car) and Options (Audio, Gameplay, Player, Controls). Left: the last Options
pages, the rest of Alias Manager, the pause menu, career free roam.

**Saves:** with one scratch `--save-dir`, a Lexus IS 300 was added in My Cars ("Saving O"), the game was closed, and the
next start loaded the player and showed the car. Each write leaves a copy under `backups/454107D9/00000001/O/<time>/`.

**Mods folder** (`patches/nfsmw/mods_archive.cpp`, `--mods-dir`): `<mods>/<path>` replaces the file the title asks for as
`<path>`. The title looks for a file in up to three places, and the hooks make the first two answer "not here" when the
mods folder has it, so that the disc open, already redirected to the mods folder, is used:

| Place | Lookup | Instructions |
| :--- | :--- | :--- |
| Bundles kept in memory (`Global\GlobalMemoryFile.bin`) | `sub_823BA920` | `bl 0x823ba6e8`, `cmplw cr6,r6,r3`, `li r3,0` |
| Archives (`NFS\ZDIR.BIN`, `ZZDATA<n>.BIN`) | `sub_823BB7E0` | `bl 0x823ba6e8`, `cmplw cr6,r9,r3`, `li r3,0` |
| Disc | `NtCreateFile` | `runtime/kernel/vfs.cpp` |

The index hash is `h = h * 33 + c` over the upper-case path with `\`, starting at `0xFFFFFFFF`; 194 of the 214 paths seen in
the logs are in the index. Verified: a copy of `LANGUAGES\ENGLISH.BIN` with "Quick Race" changed to "Mods Work!" changed the
main menu label, and a Custom Race ran with that file and five unmodified copies (`GLOBALA.BUN`, `GLOBALB.LZC`,
`GAMEPLAY.LZC`, `FRONTB.LZC`, `LANGUAGETEXTURES.BIN`) read from the mods folder, 0 stubs. Limits: a mod of a different size
was not tried, nor were the track streaming files.

**Controls:** the loading screen's own Controls page matches the owner's list.

**Menus (2026-12-23, second pass):** the rest of Options (EA Trax, Credits), the pause menu (the race clock stops, Start
resumes), Resume Career, Alias Manager's Create up to the name screen, and the first Challenge Series event with its
tutorial movie: 0 stubs. Reset car (Back) put the car back on the road, stopped. Left: career free roam and its D-pad
actions, which need a later save.

**Xbox Live entry** (`patches/nfsmw/menu_entries.cpp`, graphics.ini `HideLiveMenuEntries`, on): `sub_82237900` builds the
main menu and adds each entry with `sub_822E00B8`; the hook destroys the Xbox Live one instead. Verified: the other six
close up, coming back from Options still selects Options, and `off` shows the entry again.

**Split Screen with the keyboard and one controller** (bindings.ini `KeyboardSeparate`, off): gamepad n becomes user n + 1.
Verified with `--virtual-pad` (a gamepad of SDL's own) and `--host-key`: the gamepad joined as player 2 and the W key drove
only player 1's car. A real controller was not tried.

**AI for player 2 (assessed, not built):** the script function `ForceAIControl` (`sub_82367150`, r3 = player number) asks the
player's car for the interface `0x820E3D98` and calls its method 16 with `li r4,1`; `ClearAIControl` (`sub_823671E8`) is the
same with `li r4,0`. A test build called it for player 2 in Split Screen: the AI drove the car for 48 s of a Circuit race,
up to 121 mph, without a stop; 0 stubs. The test code was removed. The owner chose to skip it (2026-12-24). It would still need: joining player 2
without a second controller, the car choice, and settings rows. Frame rate in that run was 51 to 58 fps.

## Movie sound and picture

The movie player is the XDK's own (XMEDIA). `sub_826DCCF0` sets its clock from the sound buffers that have finished playing,
every fifth buffer, and `sub_826DCA50` works out how early or late each frame is. Measured on the attract movie (RTX 5090,
D3D12) against Windows' own decoder: the frame of 0.901 s is presented at log 24.161 s, so the picture starts at 23.260 s;
the sound handed to the output starts at 23.248 s. That is 12 ms apart. The output queue adds about 32 ms to the sound and the
screen its own delay to the picture. The player's clock stayed within 12 ms over the 25 s logged.

## Long drive

A test build let the title's own AI drive player 1's car (`ForceAIControl`, see above; the code was removed). From the career
opening: five runs of 265 to 900 s, no crash, 0 stubs, and 60 fps in the races. The longest, 15 minutes, went through the first race,
the second race (won by the AI, results screen, prize), the story movies between them, and into the third race.

Limits: the forced AI lost its way near the start of the third race and stayed there, so most of that run is one place.
The runs did not reach the open city. Its stub audit and D-pad actions need a later save.
