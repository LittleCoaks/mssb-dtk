Mario Superstar Baseball
========================

[![Build Status]][actions] [![Completed]][completed PR]

| Linked by version | ![USA Progress] ![Japan Progress] ![Europe Progress] ![USA Demo Progress] ![Japan Demo Progress] |
| :-- | :-- |
| **USA release** | ![Code Progress] ![Functions Progress] ![Files Progress] ![Data Progress] |
| **USA code by module** | ![DOL Code Progress] ![Menus Code Progress] ![Game Code Progress] ![Debug Code Progress] |

The USA release reached 100% matched and linked on December 21, 2026 at
9:00 PM EST (2026-12-22 02:00:53 UTC), when
[#183](https://github.com/ProjectRio/mssb-dtk/pull/183) merged as
[`9af31eaa`](https://github.com/ProjectRio/mssb-dtk/commit/9af31eaa).

[Build Status]: https://github.com/ProjectRio/mssb-dtk/actions/workflows/build.yml/badge.svg?branch=main
[actions]: https://github.com/ProjectRio/mssb-dtk/actions/workflows/build.yml
[Completed]: https://img.shields.io/badge/100%25_matched-Dec_21,_2026-brightgreen
[completed PR]: https://github.com/ProjectRio/mssb-dtk/pull/183
[USA Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fversion_GYQE01.json
[Japan Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fversion_GYQJ01.json
[Europe Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fversion_GYQP01.json
[USA Demo Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fversion_US_DEMO.json
[Japan Demo Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fversion_JP_DEMO.json
[Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fcode.json
[Functions Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Ffunctions.json
[Files Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Ffiles.json
[Data Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fdata.json
[DOL Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fcode_dol.json
[Menus Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fcode_menus.json
[Game Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fcode_game.json
[Debug Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fcode_debug.json

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/ProjectRio/mssb-dtk/badges/progress_dark.svg">
  <img alt="Matched code bytes, functions and files over time" src="https://raw.githubusercontent.com/ProjectRio/mssb-dtk/badges/progress.svg">
</picture>

What the measures count:

- **Linked by version**: bytes of code in completely matched files, out of all
  code bytes in that version. These files are built from C source and linked
  into the game in place of the original's code. All versions share one source
  tree. The other measures are for the USA release.
- **Code bytes**: bytes of code in functions that match exactly, out of all
  code bytes. This is the main measure of how much of the game is done.
  A function that is 99.9% matched counts as 0 here and under Functions.
- **Functions**: functions that match exactly, out of all functions. This runs
  ahead of Code bytes because small functions tend to be matched first.
- **Files**: source files that match completely and are marked `Matching` in
  `objects.py`, out of all source files. A file with one function left
  counts as 0.
- **Data**: bytes of data that match in the built game, out of all data bytes.
  All data in a linked file counts, because the sha1 check proves it is
  identical. objdiff shows slightly less: it compares files before linking,
  and some hold unused constants or tables that the linker drops.

The chart and badges update on every push to `main`. The history behind the
chart is `history.json` on the [`badges`](https://github.com/ProjectRio/mssb-dtk/tree/badges)
branch.

A matching decompilation of Mario Superstar Baseball (GameCube), built with
[decomp-toolkit](https://github.com/encounter/decomp-toolkit). This
repository is a fork of [roeming/mssb-dtk](https://github.com/roeming/mssb-dtk).
The USA release is fully matched. [docs/roadmap.md](docs/roadmap.md) says what
comes next: other versions, names, organization and cleanup.

This repository does **not** contain any game assets or assembly. You need your
own copy of the game.

Supported versions:

| Version | Game | Build date | State |
|---|---|---|---|
| `GYQE01` | USA release. The main target and the default. | 2005-07-23 | fully matched |
| `GYQJ01` | Japanese release | 2005-06-22 | fully linked from source ([docs/versions.md](docs/versions.md)) |
| `GYQP01` | European release | 2005-09-23 | splits and rebuilds; no source linked yet |
| `US_DEMO` | USA and Europe demo | 2005-06-07 | the same |
| `JP_DEMO` | Japanese demo | 2005-06-07 | the same |

Pick one with `python configure.py --version <VERSION>`. Its files go in
`orig/<VERSION>`.

Repository layout
=================

| Path | Contents |
|---|---|
| `src/main` | Game code in `main.dol`, one folder per subsystem: `system`, `file`, `graphics`, `model`, `effects`, `ui`, `sound`, `movie`, `mcard`, `frontend` (the DOL side of the menus), `team_management`, `text` and `challenge`. |
| `src/game` | `game.rel`: the baseball match, minigames, practice and challenge play. See [docs/file_map.md](docs/file_map.md). |
| `src/menus` | `menus.rel`: the menus and their scenes. |
| `src/debug` | `debug.rel`: the game's unused developer debug menu. |
| `libs` | The libraries Nintendo and Metrowerks supplied, linked into `main.dol`, one folder per library with its own `src/` and `include/`: the Dolphin SDK (`Dolphin`), the C library and runtime (`PowerPC_EABI_Support`), the debugger stub (`TRK_MINNOW_DOLPHIN`), the MusyX sound engine (`Musyx`), the character pipeline (`C3`) and the HVQM4 movie decoder (`HVQM4`). |
| `include` | The game's headers, mirroring `src`: `include/main`, `include/game` and so on. |
| `config/<VERSION>` | `config.yml`, `splits.txt` and `symbols.txt` for each version. |
| `docs` | Project notes: splits and symbols, matching notes, file maps and per-file match checkpoints (`docs/match_grind`). |
| `objects.py` | The list of source files, with the compiler and flags each is built with. |
| `tools` | Build and matching helper scripts. |

Dependencies
============

Windows:
--------

On Windows, it's **highly recommended** to use native tooling. WSL or msys2 are **not** required.  
When running under WSL, [objdiff](#diffing) is unable to get filesystem notifications for automatic rebuilds.

- Install [Python](https://www.python.org/downloads/) and add it to `%PATH%`.
  - Also available from the [Windows Store](https://apps.microsoft.com/store/detail/python-311/9NRWMJP3717K).
- Download [ninja](https://github.com/ninja-build/ninja/releases) and add it to `%PATH%`.
  - Quick install via pip: `pip install ninja`

macOS:
------
- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages):
  ```
  brew install ninja
  ```
- Install [wine-crossover](https://github.com/Gcenx/homebrew-wine):
  ```
  brew install --cask --no-quarantine gcenx/wine/wine-crossover
  ```

After OS upgrades, if macOS complains about `Wine Crossover.app` being unverified, you can unquarantine it using:
```sh
sudo xattr -rd com.apple.quarantine '/Applications/Wine Crossover.app'
```

Linux:
------
- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages).
- For non-x86(_64) platforms: Install wine from your package manager.
  - For x86(_64), [WiBo](https://github.com/decompals/WiBo), a minimal 32-bit Windows binary wrapper, will be automatically downloaded and used.

Building
========

- Clone the repository:
  ```
  git clone https://github.com/ProjectRio/mssb-dtk.git
  ```
- Using [Dolphin Emulator](https://dolphin-emu.org/), extract your game to `orig/GYQE01`.
![](docs/images/dolphin-extract.png)
  - To save space, the only necessary files are the following. Any others can be deleted.
    - `sys/main.dol`
    - `files/aaaa.dat`
- Decompress the RELs. The game stores `game.rel`, `menus.rel` and `debug.rel`
  compressed inside `aaaa.dat`. This writes them to `orig/GYQE01/files` and only
  has to be done once. It handles every version in `orig/`:
  ```
  python decompress.py
  ```
- Configure:
  ```
  python configure.py
  ```
- Build:
  ```
  ninja
  ```
- To see how much of the game matches:
  ```
  ninja progress
  ```

Changing the game
=================

The whole game is compiled from this source, so a fork can change any of it:

```
python build.py --disc "path/to/your/game.iso"
```

This extracts what the build needs from your own copy of the USA release,
compiles the game and writes a playable ISO to `build/GYQE01/mssb.iso`. It
remembers where your disc image is, so after that run `python build.py` alone.
Each build says whether the code still matches the original game. You need
Python and ninja (`pip install ninja`).

- **Code:** edit any source file, or add new `.c` files. New files are linked
  after the original files of their module. The folder decides the module:
  `src/main` for `main.dol`, or `src/game`, `src/menus` or `src/debug` for that
  REL. The game never loads `debug.rel`.
- **Assets:** the game's models, textures, sounds and other files are in
  `assets/`. Files you change there go into the ISO. Git ignores the folder,
  because the files belong to the game: don't commit them.
- **mssbtool:** this program, from
  [MSSB-Editor](https://github.com/ProjectRio/MSSB-Editor), reads the disc and
  writes the ISO. No MSSB-Editor release includes it yet. Until one does, build
  it there with `cargo build --release -p mssbtool` and add `--mssbtool PATH` to
  your first `build.py` command.

`python build.py --no-iso` builds only the code, and `--check` fails if it
differs from the original game. `python build.py --help` lists the other
options. To work on matching, use `configure.py` and `ninja` as described above.

Visual Studio Code
==================

The repository includes Visual Studio Code settings in `.vscode`.

Diffing
=======

Once the initial build succeeds, an `objdiff.json` should exist in the project root.

Download the latest release from [encounter/objdiff](https://github.com/encounter/objdiff). Under project settings, set `Project directory`. The configuration should be loaded automatically.

Select an object from the left sidebar to begin diffing. Changes to the project will rebuild automatically: changes to source files, headers, `objects.py`, `splits.txt` or `symbols.txt`.

![](docs/images/objdiff.png)

Contributing
============

- [docs/file_map.md](docs/file_map.md) describes what each source file is for.
- [docs/matching_notes.md](docs/matching_notes.md) collects compiler behaviour and
  patterns found while matching.
- [docs/splits.md](docs/splits.md) and [docs/symbols.md](docs/symbols.md) explain
  the `config` files.
- [AGENTS.md](AGENTS.md) has the instructions for AI agents, whichever one you
  use, and describes the per-file checkpoints in `docs/match_grind`. If your
  tool doesn't read `AGENTS.md` by itself, tell it to read that file first.
- [docs/agents/match.md](docs/agents/match.md) is the full guide to matching a
  file.
