# Versions

One source tree builds every version. `python configure.py --version GYQJ01` picks one; the default is `GYQE01`. Each version has its own folder in `config/` and its own output in `build/`, and its original files go in `orig/<VERSION>` ([getting_started.md](getting_started.md#work-on-the-decompilation)).

| Version | Game | Build date | State |
|---|---|---|---|
| `GYQE01` | USA release. The main target and the default. | 2005-07-23 | fully matched |
| `GYQJ01` | Japanese release | 2005-06-22 | fully linked from source |
| `GYQP01` | European release | 2005-09-23 | splits and rebuilds; no source linked yet |
| `US_DEMO` | USA and Europe demo | 2005-06-07 | the same |
| `JP_DEMO` | Japanese demo | 2005-06-07 | the same |

`GYQE01` and `GYQJ01` are fully linked from source, and their sha1 checks pass. Everything below is about `GYQJ01`; the other versions only split and rebuild so far.

## How the source handles a difference

- `include/BuildSettings.h` numbers the versions in build date order. Use `#if VERSION >= VERSION_US` for code the USA release added or changed, and `#if VERSION <= VERSION_JP` for code only the earlier releases have.
- For a single value, use `US_JP(us, jp)`, for example `msg = US_JP(0x42, 4);`.
- Before adding an `#if`, look for one form of the code that matches both versions. It is usually closer to the original.
- Placeholder names (`fn_`, `lbl_`) hold the USA address in every version ([symbols.md](symbols.md)).
- In `objects.py`, `Matching` means the file matches in both versions. `MatchingFor("GYQE01")` marks a file that doesn't match in `GYQJ01` yet.

A change to a shared file or header can break either version, so check both:

```
python configure.py --version GYQJ01 && ninja
python configure.py --version GYQE01 && ninja
```

## The config files

`config/GYQJ01`'s `symbols.txt`, `splits.txt`, `config.yml` and `assets.txt` are written by a script. After a change to the names, sizes or splits in `config/GYQE01`, or to the paths in its `assets.txt`, run:

```
python tools/carry_symbols.py GYQJ01
python tools/gen_assets_h.py
```

Then build both versions. Put fixes in `config/GYQJ01/carry.txt`, because the script overwrites the other files. The script's docstring has the format.

`assets.txt` lists the files inside `ZZZZ.dat` with each version's own offsets and sizes. `gen_assets_h.py` puts all versions' records in `include/main/file/assets.h`, so source that uses the `ASSET_` macros needs no `#if`.

`extract` in `carry.txt` adds an entry to `config.yml`'s `extract:` list. dtk then writes that data as a header under `build/GYQJ01/include`, and the source includes it. `text.c` does this for the Japanese disc-error texture and display lists.

`nocommon MODULE` in `carry.txt` keeps the module's common `.bss` in one ordinary object. Only `menus` still needs it. Without it, `captainLoadFlags` and everything after it land 8 bytes too high, because `cssWork`'s slot is 0xC48 bytes in the game and 0xC50 from the source.

## What differs in the Japanese release

The Japanese release was built about a month before the USA one. Most differences are fixes and additions made for the USA release. "Added" below means that the Japanese release lacks it.

### Everywhere

- Many text ids and message ids, file offsets and sizes, and the offsets of some fields near the end of `Static_Stats_Tables`, which has one byte less.
- The system state (`g_System`) has another layout. `include/main/system/system_state.h` has both.

### Gameplay

| File | Difference |
|---|---|
| `fielder.c` | Added: autofielding cancels a manual tag target, a wall-approach check, a test for a contact result of -1 before a dive or wall action, a test that the fielder isn't the selected one when a catch animation ends, a live-ball test for the fielding star missions, a pause check in the automatic movement before a pitch, and a stored copy of the closing-in flag |
| `fielder.c` (minigames) | Collision uses the current positions. The USA release uses last frame's and adds a zero-distance check |
| `ball_physics.c` | Added: clearing the garlic and auto-fielder-avoid flags, clearing the in-air flag when the ball hits a pad, an exception to the foul angle in Wario Palace, and star hits that meet a Chain Chomp |
| `batter.c` | Added: the hit's power is multiplied by 0.7 in one case |
| `runner.c` | Added: storing the base that the runner heads for. The decision on a thrown ball also reads the next base differently |
| `play_result_tracking.c` | Added: a base correction after a body check, a fielder's choice at home, and a test for a held ball |
| `pitcher_stamina.c` | Swapping the pitcher writes the pitcher's roster id. The USA release writes the position |
| `star_hit_sprites.c` | Added: the effect stops when the pitch counter runs out |
| `star_missions.c` | One more condition, on the forced runners |
| `pause_menu.c` | Added: the game can't pause while a character file is loading or during the windup |
| `match_flow.c` | Added: one call after the replay transition |

### Stadiums, effects and minigames

| File | Difference |
|---|---|
| `sta_c2.c` | Added: a full clamp of a dot product, a guard against a zero vector, and the star-hit handling for the Chain Chomp |
| `sta_c3.c` | Added: two vectors are normalized before their dot product |
| `sta_c5.c` | One more flag, which resets an effect's data |
| `star_dash.c` | The pillar pushes the four fielders out too |
| `star_sparks.c` | Always uses the first ball model |
| `kinoko.c` | The sort swaps only the index and leaves the depth |
| `m_sound.c` | Added: win and lose music for Bob-omb Derby and Barrel Batter |
| `guided_practice.c` | Added: the text must finish typing before the player can go on |
| `hud_scoreboard.c`, `minigame_hud.c`, `toy_field_hud.c` | Positions, sizes and timing |

### Menus

| File | Difference |
|---|---|
| `main_menu.c`, `text_744C8.c` | The main menu has eight entries against seven. The extra one opens the dictionary |
| `text_744C8.c` | The blue Dry Bones gives another colour index |
| `text_76874.c` | Added: a check for captain stars on the captain select screen |
| `text_78F78.c` | The panels change when the exit starts. In the USA release they change when it ends |
| `team_panels.c` | Has its own copy of `css_endExitAnim`, which the compiler inlined there |
| `progressive_scan.c`, `stadium_select_ui.c` | The menus module sets progressive mode itself. The USA release moved that function to the DOL |
| `challenge_board.c` | Added: four rows. The text ids differ in each row |
| `challenge_windows.c` | The first two message box cases share a flag, so the flags after it are one lower |
| `challenge_progress.c` | Two missions have each other's difficulty |
| `team_management_screens.c` | Clears its records at another point. Added: tests for the other team waiting |

### System

| File | Difference |
|---|---|
| `main.c` | The reset combination always works. The USA release added a flag that turns it on |
| `disk_read.c` | `ReadOffset` isn't volatile, and `ReadBits` uses the field for the number of bits left where the USA release has a local variable |
| `sprt.c` | Fog is turned off with `SetFogNone` in place of `GXSetFog` |
| `mcard.c` | `mcardCheckFile` stores the serial number only if none is stored. In the USA release the caller decides |
| `mcard_scene.c` | Added: turning off the reset combination while a save is written, retry questions after a failed save, and their messages for read and write errors. Several steps of `memoryCardTask` and `memoryCardCheckTask` are different, so their step numbers are too. The startup check doesn't test the loaded save for impossible values. The save's title and comment are plain strings, and the icon has no header before it |
| `mcard_message_box.c` | The message table has 70 entries, against 78. `cardCheck` is 4 bytes smaller |
| `text.c` | Added: the alternate font, the Y offsets, and widths for the large font. The Japanese width table covers one range of glyphs in the two small fonts. Two control codes don't exist and the strings a code can insert start two lower. The disc-error screens use cells of 18 by 18, with their own texture, grids and display lists |
| `debug_menu.c` | Added: loading the character files ahead of time |
| `build_date.c` | The date |
| SDK | `DVDDumpWaitingQueue` and one word for `OSGetResetCode` are missing |

## What is left

All files are linked and match. Two things in the config are still open:

- `nocommon menus` (see "The config files").
- A few symbols have no counterpart in the other release and keep automatic names. `carry_symbols.py` prints how many.
