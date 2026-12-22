# Getting started

Install what the build needs first: [dependencies.md](dependencies.md).

## Build an ISO

```
python build.py --disc "path/to/your/game.iso"
```

This extracts the code and assets from your own copy of the USA release,
compiles the game and writes `build/GYQE01/mssb.iso`. It remembers where your
disc image is, so after that run `python build.py` alone. Each build says
whether the code still matches the original game.

| Option | What it does |
|---|---|
| `--disc IMAGE` | Extracts a disc image. Use it the first time, or when the image moves. |
| `--extract-only` | Extracts the disc and stops. |
| `--no-iso` | Builds only the code. |
| `--check` | Fails if the code differs from the original game. |
| `--version GYQJ01` | Builds the Japanese release. It needs `--no-iso` for now. |
| `--mssbtool PATH` | Uses your own build of mssbtool. |

Other options go to `configure.py`. `mssbtool` is the program that reads the
disc and writes the ISO. It comes from
[MSSB-Editor](https://github.com/ProjectRio/MSSB-Editor)'s latest release, and
the build downloads it.

## Change the game

- **Code:** edit any source file, or add new `.c` files. New files are linked
  after the original files of their module. The folder decides the module:
  `src/main` for `main.dol`, or `src/game`, `src/menus` or `src/debug` for that
  REL. The game never loads `debug.rel`.
- **Assets:** the game's models, textures, sounds and other files are in
  `assets/`. Files you change there go into the ISO. Git ignores the folder,
  because the files belong to the game: don't commit them.

## Work on the decompilation

`configure.py` and `ninja` build the code and check it against the original
game. They don't need mssbtool.

They read the original code from `orig/GYQE01`. `build.py --disc` puts it there.
To do it by hand, or for another version:

1. Extract the game to `orig/<VERSION>` with
   [Dolphin](https://dolphin-emu.org/). Only `sys/main.dol` and `files/aaaa.dat`
   are needed.
   ![](images/dolphin-extract.png)
2. Run `python decompress.py`. It extracts `game.rel`, `menus.rel` and
   `debug.rel` from `aaaa.dat`.

Then build:

```
python configure.py
ninja
```

`ninja progress` shows how much of the game matches. Add
`--version <VERSION>` to `configure.py` for another version
([versions.md](versions.md)).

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
| `src/game` | `game.rel`: the baseball match, minigames, practice and challenge play. See [docs/file_map.md](file_map.md). |
| `src/menus` | `menus.rel`: the menus and their scenes. |
| `src/debug` | `debug.rel`: the game's unused developer debug menu. |
| `libs` | The libraries Nintendo and Metrowerks supplied, linked into `main.dol`, one folder per library with its own `src/` and `include/`: the Dolphin SDK (`Dolphin`), the C library and runtime (`PowerPC_EABI_Support`), the debugger stub (`TRK_MINNOW_DOLPHIN`), the MusyX sound engine (`Musyx`), the character pipeline (`C3`) and the HVQM4 movie decoder (`HVQM4`). |
| `include` | The game's headers, mirroring `src`: `include/main`, `include/game` and so on. |
| `config/<VERSION>` | `config.yml`, `splits.txt` and `symbols.txt` for each version. |
| `docs` | Project notes: splits and symbols, matching notes, file maps and per-file match checkpoints (`docs/match_grind`). |
| `objects.py` | The list of source files, with the compiler and flags each is built with. |
| `tools` | Build and matching helper scripts. |
