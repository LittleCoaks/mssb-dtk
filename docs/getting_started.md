# Getting started

Install what the build needs first: [dependencies.md](dependencies.md).

## Extract the game

1. In [Dolphin](https://dolphin-emu.org/), extract your copy of the game to
   `orig/GYQE01`. Only `sys/main.dol` and `files/aaaa.dat` are needed.
   ![](images/dolphin-extract.png)
2. Run `python decompress.py`. It extracts `game.rel`, `menus.rel` and
   `debug.rel` from `aaaa.dat`.

Another version goes in `orig/<VERSION>` ([versions.md](versions.md)).

## Build

```
python configure.py
ninja
```

This compiles the source and checks the result against the original game.
`ninja progress` shows how much of the game matches. Add `--version <VERSION>`
to `configure.py` for another version.

## Make a mod

This repository builds the code: `main.dol` and the three RELs, in
`build/GYQE01`. [MSSB Editor](https://github.com/ProjectRio/MSSB-Editor) does the
rest: it extracts the game's assets, edits them, and packs everything into an
ISO.

To build changed code, turn off the check against the original:

```
python configure.py --non-matching
ninja
```

- **Code:** edit any source file, or add new `.c` files. New files are linked
  after the original files of their module. The folder decides the module:
  `src/main` for `main.dol`, or `src/game`, `src/menus` or `src/debug` for that
  REL. The game never loads `debug.rel`. Run `configure.py` again after adding
  or removing a file.
- **Assets:** the editor puts the game's models, textures, sounds and other
  files in `assets/`. Git ignores the folder, because the files belong to the
  game: don't commit them.
- **New characters or stadiums:** raise the counts and read
  [Adding a character or a stadium](#adding-a-character-or-a-stadium-what-the-compiler-will-point-to).

### Your first change

This example makes every called or swinging strike count as two. It changes one
line, and you can see it after one pitch.

1. **Find the code.** The count is shown as balls and strikes, so search `src/`
   for `strikes++`. There are two results: `src/game/ball/ball_physics.c` counts
   foul balls, and `pitchCall` in `src/game/pitching/pitcher.c` counts the other
   strikes. [file_map.md](file_map.md) says what each file is for, which helps
   when a search finds too much.
2. **Change it.** In `pitchCall`, change

   ```c
   g_BallsStrikesOuts.strikes++;
   ```

   to

   ```c
   g_BallsStrikesOuts.strikes += 2;
   ```
3. **Build it.** Run `python configure.py --non-matching`, then `ninja`. If you
   leave out `--non-matching`, the build stops with `game.rel: FAILED`, because
   the file no longer equals the original.
4. **Make the ISO.** In MSSB Editor, open **Game and settings**, choose this
   folder with **Browse for folder…**, and give it your disc image. Then press
   **Build**. It also compiles the code, so later you can skip step 3. The ISO
   is `build/GYQE01/mssb.iso`. The editor's page on
   [decomp folders](https://github.com/ProjectRio/MSSB-Editor/blob/main/docs/decomp-folders.md)
   has the details, and the same steps for a terminal.
5. **See it in the game.** Press **Play**, start an exhibition game and let a
   strike go by. The count goes from 0-0 to 0-2, and the next strike is an out.

To go back, undo the edit and run `python configure.py` and `ninja`. The build
then matches the original again.

### Build options

`--build-file FILE` writes the ninja file somewhere else, so that a plain `ninja`
still checks against the original. Build it with `ninja -f FILE`.

`--build-date DATE` changes the date stamp in `main.dol`. Give a date in the
original's form, such as `Ver.05/07/23-11:48:04`, or `now` for the time
`configure.py` runs. Without it the stamp stays the original one, so the same
source always builds the same files.

The code doesn't contain the game ID. The console copies it from the disc header,
and the memory card library puts it in new saves. Code that needs it can call
`DVDGetCurrentDiskID()`.

## Adding a character or a stadium: what the compiler will point to

Raise the counts in `include/mssbTypes.h` for what you add:

- `NUM_CHOOSABLE_CHARACTERS` counts every `CHAR_ID`, colour variants included.
- `NUM_BASE_CHARACTERS` counts characters without colour variants.
- `NUM_CAPTAINS` counts captains. `NUM_STADIUMS` counts stadiums.

`CHARACTER_TABLE_LENGTH` (in `versus_screens.h`) is `NUM_CHOOSABLE_CHARACTERS + 1`, so it follows the first count.

Then build. Each table that has one row per character or stadium has a `CHECK_ROWS` line under it. If the table has too few rows, the compiler stops at that line with "illegal constant expression". Add the missing row and build again. It stops at the first such table in each file, so expect a few rounds. There are 96 checks, and they add no code. Without them, C fills the missing rows with zeros and gives no warning.

When you add a table of your own, leave its size out in both the definition and the `extern`, and put a `CHECK_ROWS` line under it. If an `extern` gives the size, a missing row goes unnoticed.

The check does not cover these, so look at them yourself:

- `characterStats` is `[NUM_CHOOSABLE_CHARACTERS / 9][9]`. If the count isn't a multiple of 9, the last characters have no place in it.
- `characterAnimEffectTypes` and `ballBounceConstants`, where the character or stadium is the second index.
- `fielderHitFireOffsets_ByChar`, which is all zeros.
- Tables inside functions, such as the scoreboard layouts in `stadium_draw.c`. They grow with the count, and the new row is zeros.
- Arrays in structs, such as those in `ChallengeState`. They grow with the count, and the code that fills them decides what goes in.
- Lists that aren't one row per character: the character select grid, the records grids and the lists in the debug menus.

### Save data

`NUM_CHOOSABLE_CHARACTERS` also sizes arrays in the save data, so raising it changes the save layout. Saves from before the change will not load correctly. The save image and the Challenge save slots are sized from these structs:

- `ChallengeState` is 0x4508 bytes in the original. Its per-character arrays grow with the count, and its padding spans and offset comments do not. The comments after `characters[]` are for the original count of 54.
- `SaveOptions` starts with `_000[NUM_CHOOSABLE_CHARACTERS]`, so its later fields move too. Its offset comments (0x036 and after) are for 54, and its size comment (0x5B0) is for 54.
- `SaveImage` puts the Challenge slots at 0x5F8. Its comment is for the original `SaveOptions` size. Its three slots take 0xD51C bytes, and the image is 0x10000 bytes, so about 9.4 KB is free after them.
- The CRC and the copies in `save_data.c`, `mcard_scene.c` and `challenge_save_select.c` use `sizeof`, so they follow the new size on their own.
- `challengeRecruitMask` in `save_state.c` is a global, not part of the save image.

Update the offset and size comments after you change the count, and check whether the new save still fits the 0x10000-byte image.

## Work on the decompilation

To compare a function with the original, use
[objdiff](https://github.com/encounter/objdiff/releases). Set
`Project directory` to this repository in its project settings, then pick a file
on the left. It rebuilds when you save a file.

![](images/objdiff.png)

More guides:

- [agents/match.md](agents/match.md): matching a file.
- [matching/README.md](matching/README.md): compiler behaviour and patterns.
- [splits.md](splits.md) and [symbols.md](symbols.md): the `config` files.
- [naming.md](naming.md): how things are named.

The repository has Visual Studio Code settings in `.vscode`.

## Where things are

| Path | Contents |
|---|---|
| `src/main` | Game code in `main.dol`, one folder per subsystem: `system`, `file`, `graphics`, `model`, `effects`, `ui`, `sound`, `movie`, `mcard`, `frontend` (the DOL side of the menus), `team_management`, `text` and `challenge`. |
| `src/game` | `game.rel`: the baseball match, minigames, practice and challenge play. See [file_map.md](file_map.md). |
| `src/menus` | `menus.rel`: the menus and their scenes. |
| `src/debug` | `debug.rel`: the game's unused developer debug menu. |
| `libs` | The libraries Nintendo and Metrowerks supplied, linked into `main.dol`, one folder per library with its own `src/` and `include/`: the Dolphin SDK (`Dolphin`), the C library and runtime (`PowerPC_EABI_Support`), the debugger stub (`TRK_MINNOW_DOLPHIN`), the MusyX sound engine (`Musyx`), the character pipeline (`C3`) and the HVQM4 movie decoder (`HVQM4`). |
| `include` | The game's headers, mirroring `src`: `include/main`, `include/game` and so on. |
| `config/<VERSION>` | `config.yml`, `splits.txt` and `symbols.txt` for each version. |
| `docs` | Guides to matching, naming, versions and the `config` files, and what is known about each source file. |
| `objects.py` | The list of source files, with the compiler and flags each is built with. |
| `tools` | Build and matching helper scripts. |
