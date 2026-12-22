# Naming conventions

How symbols and source files are named in this repo. [agents/label-symbols.md](agents/label-symbols.md) says how to find the evidence for a name and how to apply it. This file says what the name should look like.

These rules describe what the repo already does. Where existing names break them, leave the name unless you are renaming it anyway with new evidence (see "Weak names" below).

## Functions

- **Game code: `lowerCamelCase`.** `stadiumSelectControls`, `handleBallBounceAndRoll`, `updateOutfielderPositionBasedOnBallState`.
- **A subsystem prefix with an underscore** when the file or feature has one: `running_lerpBetweenBases`, `menuCamera_updatePreset`, `chainChomp_updateItemSparkleFly`, `minigameWinnerStars_initEffect`. Use the prefix its neighbours already use. Don't invent a second prefix for the same feature.
- **Existing short prefixes stay.** Minigames and menus have established abbreviations (`bOD_`, `pP_`, `sD_`, `mm_`, `bB_`, `ccs_`, `css`). Use them for new names in the same feature. Spell out a new prefix in full unless it would be very long.
- **Verb first** for things that act: `init`, `update`, `draw`, `load`, `unload`, `set`, `get`, `check`, `handle`, `calc`. Use `update` for per-frame functions, `init` for one-time setup and `draw` for render calls, as the code around them does.
- **Library code keeps its library's names.** Dolphin SDK (`GXSetCopyFilter`, `OSGetTick`, `__OSInitMemoryProtection`), MusyX (`sndFXCtrl14`, `macHandleActive`), MetroTRK and HVQM4 use the names from their SDKs and reference sources, including leading underscores and their own case style. Never apply the game's style to them.
- **No addresses in real names.** `fn_8001C67C_animation` is still a placeholder.

## Data

- **Globals: `g_` + `PascalCase` or `lowerCamelCase`**, matching the module's existing style: `g_RunningLogic`, `g_d_GameSettings`. debug.rel uses `g` + `PascalCase` (`gVoice2Index`, `gSeMode`); keep that inside debug.rel.
- **File-local statics: `s` prefix** where the module already does it (`sCardIcon`).
- **Constant tables: say what the table maps.** `batterRunDelayFrames`, `stadiumHazardSoundIDBases`, `menuCameraPresets`. Float and double constants that compilers pool keep their `@1234` names. Name a pooled constant only if the source declares it by name.
- **File descriptor tables** follow [file_descriptor_tables.md](file_descriptor_tables.md): `PascalCaseFiles` for a table, `...FileDescriptor` for one descriptor.
- **Split a mixed symbol before naming it.** If one `lbl_` covers a table plus pointers, or two structs, split it in `symbols.txt` first (as `challenge_map_models.c`'s `recordsCharacterToCharID_menus` was). A whole-symbol name over mixed data misleads.

## Struct fields, enums and locals

- **Fields: `lowerCamelCase`**, named for the value they hold: `framesUntilThrow`, `isBunting`. Use the style the struct already has. Give the unit where it isn't obvious (`...Frames`, `...Angle`), and start a flag with `is`, `has`, `can` or a past participle (`swingStarted`).
- **An unknown field keeps its offset:** `_96`. Padding that nothing reads is `_pad96`. A field that is set but never read, or read but never set, can say so in its name when that is certain (`unused_checkSwingInd`), with a comment.
- **A field belongs to the struct's owner.** Name it in the shared header once, not through a private copy of the struct or a macro.
- **Enums: `UPPER_SNAKE_CASE` constants with a shared prefix** (`HIT_TYPE_STAR_PITCH`). Replace raw numbers with a constant only where the meaning of every value used is known. Leave an unknown value as `HIT_TYPE_07`. Check that the enum's size doesn't change the code.
- **Locals and parameters** get plain names when a function is cleaned up. Leave decompiler names (`temp_r3`, `var_f1`) only where the meaning is unknown.

## Numbers

A number that stands for something gets a name: a state, a kind, a count, a limit, an id, a sound, a flag bit or a row in a table. Before adding a name, look for one in `include/mssbTypes.h` and in the header of the system it belongs to.

- **One name per meaning, in one place.** `NUM_CHOOSABLE_CHARACTERS` (54, with colour variants) and `NUM_BASE_CHARACTERS` (32) are the only places those counts are written. Put a name that several files use in a header.
- **The same number can mean different things.** 9 is the players on a team, the innings in a game and the length of a `characterStats` row. Use the name for what the number means there. The build can't catch a wrong name, because the code comes out the same.
- **Name what the value means,** not the number (`STATE_4`).
- **States and kinds are enums.** Where one variable counts through different steps in different functions, give each function its own enum. Type the struct field with `E(size, ENUM)` when all its users share one.
- **Keep the comparison as it is.** `> COUNT - 1` and `>= COUNT` can compile differently. `ARRAY_COUNT` is unsigned, which can also change the code.
- **Leave plain** 0 and 1 as zero, one, true or false, sizes and offsets that a type already explains, tuning values used once in a clear place, and any value whose meaning isn't known.
- **A value that differs between versions** goes through `US_JP` or `#if VERSION`, so a name for one version never covers another version's value.

## Source files

- **`snake_case.c`**, named for what the file does: `stadium_select.c`, `team_management_screens.c`, `captain_model_load.c`.
- **Library code goes in `libs/`,** one folder per library, each with its own `src/` and `include/`: `Dolphin` (the SDK), `PowerPC_EABI_Support` (the C library and runtime), `TRK_MINNOW_DOLPHIN` (the debugger stub), `Musyx`, `C3` (the character pipeline) and `HVQM4`. A new library gets its own folder, and its object prefix goes in `LIB_SOURCE_DIRS` in `configure.py`. `src/` and `include/` hold only the game's own code.
- **The folder is the category.** `src/game/<category>/` for the match REL (see [file_map.md](file_map.md)). `src/menus/<screen or feature>/` for the menus REL, even for a single file. `src/` has one folder per module: `main/` (main.dol), `game/`, `menus/` and `debug/`. DOL game code goes in a subsystem folder under `src/main/` (`system/`, `graphics/`, `frontend/` and the others in [file_map.md](file_map.md)), and its headers under `include/main/`.
- **Placeholder file names:** `File_0x<address>.c` (DOL), `rep_XXXX.c` and `text_XXXXX.c` (RELs). `text_XXXXX.c` units in menus.rel are address-window cuts, not recovered file boundaries, so one may belong with its neighbour. Merge units only when the evidence shows where the real boundary is, and keep splits changes in their own commit.
- **Generic descriptive names are fine.** When the evidence shows what a file does but not what the developers called it, a plain name like `star_effect_glow.c` beats keeping `rep_0730.c`. Tag it `inferred` in `file_map.md`.

## Weak names

Some existing names hedge: `somethingWithDust_maybe`, `cssLoadingRelated_1`, `doesSomethingWithCursor`. A name containing `maybe`, `Related`, `Something`, `unk` or `probably` counts as weak. Replace a weak name when you have high-confidence evidence for a better one, and list the change separately in your report so a reviewer sees it. Correct a name that isn't weak only on evidence that contradicts it. A name that is right but so vague that it doesn't say what the code does (`batterAIRNGValueSetting`) counts as weak too.

Don't add new weak names. If you can't name it plainly, leave the placeholder or use a generic descriptive name.

## Assets

`config/GYQE01/assets.txt` is the source of truth for the names of the files in `ZZZZ.dat`. MSSB-Editor and mssb-mods take their names from it. Change a name there, run `python tools/gen_assets_h.py`, and update the macro's uses in `src/`. Never change a record, only the path. The other versions' `assets.txt` come from this one through `tools/carry_symbols.py`; rerun it after a change ([versions.md](versions.md)).

**Macro names.** `tools/gen_assets_h.py` turns each path into a macro in `include/main/file/assets.h`: drop `.dat` (and a leading `aram/`), turn every run of other characters than letters and digits into `_`, uppercase, and prefix `ASSET_`, or `ARAM_ASSET_` for files inside the ARAM chunk. `char/mario/anim_batting.dat` becomes `ASSET_CHAR_MARIO_ANIM_BATTING`, and `aram/char/mario/model.dat` becomes `ARAM_ASSET_CHAR_MARIO_MODEL`. Paths must give distinct macros; the script adds `_2`, `_3` on a clash, which counts as a weak name.

**Folders.**

| folder | holds |
|---|---|
| `char/<character>/` | one character's files from `CharacterFiles` and `CharacterHandFiles`. Folder names follow `CHAR_ID` order and colours (`koopa_troopa_green` is slot 12). |
| `char/shared/` | files every character uses (hand-pose event sets) |
| `aram/` | files inside the ARAM chunk (`rel` 1, `AramCharacterFiles`), with the same layout below it: `aram/char/mario/model.dat` |
| `stadium/`, `stadium/props/` | `StadiumFiles` and `StadiumPropFiles`, named by stadium and variant |
| `prop/` | models that are not characters or stadiums; a table's models get a subfolder named for the table's screen (`prop/captain_select/`, `prop/challenge_map/`, `prop/skin_test/`) |
| `hand/` | hand models outside the character tables (`hand/debug_viewer/`) |
| `tex/`, `text/`, `audio/`, `movie/`, `data/` | textures, text, sound, movies and data files |

**Rules.**

- Plain English. Name what the file is or what loads it, as the code shows it: `anim_batting_practice` is the batter bank `GAME_TYPE_PRACTICE` loads. Translate Japanese internal names (`packun`, `kinopio`, `teresa`) to the names the decomp uses.
- No opaque codes and no numbers from collisions. A variant's suffix names the difference the code makes: the mode or screen that loads it (`_minigame`, `_practice`, `_toy_field`, `_select`), the table slot (`mario_stadium_minigame`), or `_copy` for a byte-for-byte duplicate.
- Don't repeat what the folder or prefix already says (`stadium/previews`, not `stadium/stadium_preview_pictures`; `aram/char/mario/model`, not `char/mario/aram_model`).
- Use a character's `char/` folder name wherever a file belongs to one roster slot.

**Original names.** The last column of `assets.txt` keeps the developers' own name for a file where one is known, and `gen_assets_h.py` prints it in the macro's comment as `dev: ...`. It comes from two places: debug.rel's file list in `src/debug/character_viewer.c` (`char/ninNN/motb2.dat`, NN = roster slot; its second set of records matches `CharacterFiles` one for one), or the `.gpc`/`.tpl` asset name embedded in the file (`stadium0.gpc`, `packun.gpc`). A clearer path never replaces this record: keep the column when you rename, and write `-` only where no original is known.
