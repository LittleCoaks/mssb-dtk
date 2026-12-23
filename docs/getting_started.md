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
- **New characters or stadiums:** many tables have one row for each. Their sizes
  use the counts in `include/mssbTypes.h`, such as `NUM_CHOOSABLE_CHARACTERS`,
  `NUM_BASE_CHARACTERS`, `NUM_CAPTAINS` and `NUM_STADIUMS`, so search for the
  count to find them. The compiler fills a missing row with zeros and gives no
  warning.

`--build-file FILE` writes the ninja file somewhere else, so that a plain `ninja`
still checks against the original. Build it with `ninja -f FILE`.

`--build-date DATE` changes the date stamp in `main.dol`. Give a date in the
original's form, such as `Ver.05/07/23-11:48:04`, or `now` for the time
`configure.py` runs. Without it the stamp stays the original one, so the same
source always builds the same files.

The code doesn't contain the game ID. The console copies it from the disc header,
and the memory card library puts it in new saves. Code that needs it can call
`DVDGetCurrentDiskID()`.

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
