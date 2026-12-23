# Versions

One source tree builds every version. `python configure.py --version GYQJ01` picks one; the default is `GYQE01`. Each version has its own folder in `config/` and its own output in `build/`, and its original files go in `orig/<VERSION>` ([getting_started.md](getting_started.md#extract-the-game)).

| Version | Game | Build date | State |
|---|---|---|---|
| `GYQE01` | USA release. The main target and the default. | 2005-07-23 | fully matched |
| `GYQJ01` | Japanese release | 2005-06-22 | fully linked from source |
| `GYQP01` | European release | 2005-09-23 | fully linked from source |
| `US_DEMO` | USA and Europe demo | 2005-06-07 | splits, rebuilds and compiles the shared source; nothing linked from source yet |
| `JP_DEMO` | Japanese demo | 2005-06-07 | the same as `US_DEMO` |

`GYQE01`, `GYQJ01` and `GYQP01` are fully linked from source. All three pass their sha1 checks. The demos pass theirs with the original code, and most of their functions already match the source.

## How the source handles a difference

- `include/BuildSettings.h` numbers the versions in build date order. Use `#if VERSION >= VERSION_US` for code the USA release added or changed, and `#if VERSION <= VERSION_JP` for code only the earlier releases have.
- For a single value, use `US_JP(us, jp)`, for example `msg = US_JP(0x42, 4);`. `EU_VALUE(eu, us)` is for a value that only the European release changes, and `EU_US_JP(eu, us, jp)` for one that differs in all three.
- The demos are the oldest versions, so `#if VERSION >= VERSION_JP` is code or a field that they lack. Say in a comment on the `#if` what the demo does.
- `DEMO_VALUE(demo, value)` is for a value that both demos change, `US_JP_DEMO(us, jp, demo)` for one that also differs between the USA and Japanese releases, and `US_JP_DEMOS(us, jp, us_demo, jp_demo)` for one that also differs between the demos. `LANG_US_JP(us, jp)` and `REGION_JP` go with the language, so `US_DEMO` has the USA value.
- `include/main/system/video_rate.h` has the macros for the European release's 50 Hz mode, for example `VIDEO_RATE` for the row of a tuning table and `FRAMES(n)` for a count of frames. They cost nothing in the other releases.
- `include/main/graphics/screen_size.h` has the size of the screen, which is taller in the European release.
- Before adding an `#if`, look for one form of the code that matches every version. It is usually closer to the original.
- Placeholder names (`fn_`, `lbl_`) hold the USA address in every version ([symbols.md](symbols.md)).
- In `objects.py`, `Matching` means the file matches in all three releases. `MatchingFor("GYQE01", "GYQJ01")` marks a file that doesn't match in `GYQP01` yet.

A change to a shared file or header can break any version, so check all three:

```
python configure.py --version GYQJ01 && ninja
python configure.py --version GYQP01 && ninja
python configure.py --version GYQE01 && ninja
```

## The config files

The `symbols.txt`, `splits.txt`, `config.yml` and `assets.txt` of every version but `GYQE01` are written by a script. After a change to the names, sizes or splits in `config/GYQE01`, or to the paths in its `assets.txt`, run:

```
python tools/carry_symbols.py GYQJ01
python tools/carry_symbols.py GYQP01
python tools/carry_symbols.py US_DEMO
python tools/carry_symbols.py JP_DEMO
python tools/gen_assets_h.py
```

Then build all five versions. Put fixes in the version's `carry.txt`, because the script overwrites the other files. The script's docstring has the format.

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
| `main_menu.c`, `team_select_ui.c` | The main menu has eight entries against seven. The extra one opens the dictionary |
| `team_select_ui.c` | The blue Dry Bones gives another colour index |
| `team_select_ui.c` | Added: a check for captain stars on the captain select screen |
| `team_select_ui.c` | The panels change when the exit starts. In the USA release they change when it ends |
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

## What differs in the European release

The European release was built two months after the USA one, so it has everything that the USA release added. Most differences come from its 50 Hz mode.

### The 50 Hz mode

The player picks 50 or 60 Hz at boot. The screen for it takes the place of the USA release's progressive mode screen. `g_System.is50Hz` holds the choice.

- The game steps once per frame in both modes, so nearly every tuning table has a second row for 50 Hz. Times are about 5/6 of the 60 Hz ones, speeds per frame about 1.2 times, and accelerations per frame about 1.44 times.
- Counts of frames in the code go through `framesAtVideoRate`, and seconds are counted with `framesPerSecond`.
- A character animation moves 0.6 of its frames per video frame, against 0.5. The code that tests for one animation frame uses `isAnimationFrame`, because the counter can skip a whole number.
- Ten animation files of Wario, Yoshi, Koopa, Paratroopa, Noki and Petey have a second version for 50 Hz. `menu_graphics_load.c` switches the file records.
- The practice mode has a second set of demonstration scripts.
- A few counts aren't scaled, for example the waits of the Thwomps in Bowser's Castle. In `versus_screens.c` the frame of the batter's voice after a replay is scaled twice.

### Everywhere

- The screen is 496 lines high, against 448. The view shows more at the top and bottom, and text and menu elements are at other positions.
- Many text ids and message ids, and file offsets and sizes, are different.
- `OSPanic` line numbers are different in the files that grew.

### Gameplay

These are the differences besides the rows for 50 Hz.

| File | Difference |
|---|---|
| `gameplay_tables.c`, `animation_dispatch.c` | The batter starts to run 24 frames after the hit at 50 Hz, against 30 at 60 Hz. The other frame counts are scaled by 5/6, which would give 25 |
| `gameplay_tables.c`, `batter.c` | The velocity of a hit has one more factor. It is 1 at 60 Hz and 1.08 at 50 Hz |
| `gameplay_tables.c` | The last value of `overrunBaseStageFrames` is 0, against 18 |
| `ai_tables.c`, `fielder.c` | `determineBestFrameForFielder` uses -3 for the fielder's reaction frames. The USA release uses 0 |
| `fielder.c` | A wall jump tests one height limit, worked out before the loop. In the Toy Field, a catch no longer changes the player whose turn it is while the text at the end of a turn is shown |
| `match_flow.c`, `batting_practice.c` | The end of a play restarts its counter 30 frames after the end frame. In the USA release it is 90 frames before it. The scout result has a similar change |
| `star_sparks.c` | A `memset` has the size 0, so it clears nothing |

### Stadiums, effects and minigames

| File | Difference |
|---|---|
| `stadium_framework.c` | An object that is off screen is still drawn into the shadows if its shadow is on screen |
| `sta_c1.c`, `sta_c2.c`, `sta_c3.c`, `sta_c5.c`, `sta_c6.c` | The table of file types comes first in `.data`, and some variables are in another order. `sta_c2.c` and `sta_c5.c` also have an unused array where the rest of the texture list was |
| `sta_c2.c` | The sand star's burst sets its own blend mode and depth test |
| `minigame_framework.c`, `toy_field.c` | When Bowser is the captain in Challenge mode, his Toy Field game has its own list of opponents |
| `kinoko.c` | `kinoko_buildRibbonEdges` uses the current point as the previous one |

### Menus

| File | Difference |
|---|---|
| `teamselect.c` | The stadium page of the debug menu has a second row, which unlocks Bowser for Challenge mode |
| `challenge_map_actors.c` | Actors walk for at most 24 frames, against 45 |
| `mcard_message_box.c`, `character_select.c` | The message box for the video rate has its own type and artwork, and the caller picks where the cursor starts |
| `boot_scenes.c` | The health warning is shown once. A restart by the game skips it. The logos use the interlaced render mode |

### System

| File | Difference |
|---|---|
| `main.c` | The code for a restart also holds the video rate, whether the player has picked it, and whether the health warning was shown. The controllers' motors are turned off before a restart. The reset combination works from the start |
| `progressive_mode.c` | Has the frame rate's functions |
| `model.c` | The blending between two animations is 5/6 as long at 50 Hz, and at least one frame |
| `graphic.c` | Accepts the 60 Hz PAL mode, and gets the vertical scale from `GXGetYScaleFactor` |
| `mcard_scene.c` | The save's title and comment have a third text |
| `text.c` | The font has 36 glyphs less |
| `rel_loader.c` | Linking and unlinking are functions, not macros |
| `build_date.c` | The date |
| SDK | `OSGetEuRgb60Mode` and `OSSetEuRgb60Mode` take the place of the two progressive mode functions. Added: `PADControlAllMotors` and `GXGetYScaleFactor` |

## What differs in the demos

Both demos were built on the same day, 15 days before the Japanese release. Their code is nearly the same. They differ from each other in language: text, sprites that hold text, and the disc-error screens. "Lacks" below compares them with the Japanese release.

This section lists the differences in shared structs, tables and numbers. Single functions that differ aren't listed yet.

### Structs

| Struct | Difference |
|---|---|
| `CharacterModel`, `AnimObject` | Lack `forcedAnimFrame` and two bytes at the end |
| `SystemState` | One byte less at `_22`, a guess at the place. `_24` lets the demo restart after 3,600 frames without input |
| `LoadState` (`disk_read.c`) | Lacks the read timeout, 12 bytes, and the function that sets it |
| `g_Pitcher` | One more byte, near `_15C`. Its purpose is unknown and the place is a guess |
| `InMemBallType` | Lacks `frameCountdownAfterLeavingPlant` and `autoFielderAvoidDropSpotForPeachesStarHit` |
| `g_FieldingLogic` | Lacks `cutoffReassignCooldown`, `FrameCycleCounter_20` and `_0147` |
| `SpecialFieldingActionConstants` | Lacks the last three fields. The smash throw time is 5, against 3 |
| `g_Stats` | Lacks `batterAnimFramesLeft`, so the replay's copy of the match starts 4 bytes earlier |
| `g_MatchHudState` | Lacks three bytes: scout countdown, home run ticker and Toy Field side over |
| `HugeAnimStruct` | Lacks `modelAlreadyLoaded` |
| `SoundCrowdEffects` | Lacks `pitchSoundPlayed` |
| `CutsceneState` | Lacks `championshipPoseFrame` and `skipAllowedInd` |
| `ChallengeState` | Lacks `clearedDifficulty` |
| `MiniGameStruct` | Lacks `wallBall_lastPitcherX` and `wallBall_lastPitcherZ` |
| `MenuWork` | Lacks `movieTicks` |
| `MessageBoxEntry`, `MessageBoxOwner` | Lack `initialCursor`. The first answer is always selected first |
| `SaveImage` | The Challenge slots come before the options, and no block has a size or CRC |

### Tables and numbers

- Sprite numbers are one lower than in the Japanese release from about 0x28 up in the menus, and one or two lower in the match HUD. `US_DEMO` follows the USA numbers there.
- The sound groups, and the sounds in them, are numbered from the other end. `SOUND_GROUP_ID` and `SOUND_ID` (`mssbTypes.h`) convert them.
- The volumes of the menu sounds from index 6 up are five places later (`MENU_FX_VOLUME`).
- An empty roster slot of the Challenge opponent is -1, against 0x36.
- The menu header lacks the entries 0x02 and 0x24, has two more at the end, and has one more invisible record.
- The team management screens and the panels of the character select screen have more records on the star moves page. The two team management layouts have four and two more, and the character select one has four. The Grand Prix roulette has one more, and the end-of-game screen one less.
- The save select screen has three more records.
- The memory card message table has 62 entries, against 70.
- The camera scripts lack two commands. There are four more scenes before `camScene_toyFieldTurnEnd`, and their use is unknown.
- `STAR_MISSION_EVENT_ACTION_CATCH` and `STAR_MISSION_TYPE_UNK_37` don't exist, so the ids after them are one lower.
- There is no banner for a strikeout on a bunt.
- Most particle effects have the priority 0.
- Matches and the fades on the Challenge map use other scene transitions and times.

### Save select

The save select screen reads a copy of the Challenge slots in `g_TeamManagement`, at 0x1C. The other versions still reserve the space, but the screen reads `g_SaveMirror`.

### Disc-error screens

The texture coordinates of `US_DEMO` have a third row of 47 entries. The layouts of the messages are different too.

## What is left

Two things in the config of `GYQJ01` and `GYQP01` are still open:

- `nocommon menus` (see "The config files").
- A few symbols have no counterpart in the other release and keep automatic names. `carry_symbols.py` prints how many.
