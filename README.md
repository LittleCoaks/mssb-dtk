Mario Superstar Baseball
========================

[![Build Status]][actions] ![Code Progress] ![Functions Progress] ![Files Progress] ![Linked Progress] ![Fuzzy Progress] ![Data Progress] ![Unplaced Data]

![Game Code Progress] ![Menus Code Progress] ![Debug Code Progress] ![DOL Code Progress]

[Build Status]: https://github.com/ProjectRio/mssb-dtk/actions/workflows/build.yml/badge.svg?branch=main
[actions]: https://github.com/ProjectRio/mssb-dtk/actions/workflows/build.yml
[Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fcode.json
[Functions Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Ffunctions.json
[Files Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Ffiles.json
[Linked Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Flinked.json
[Fuzzy Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Ffuzzy.json
[Data Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fdata.json
[Unplaced Data]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Funplaced.json
[Game Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fcode_game.json
[Menus Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fcode_menus.json
[Debug Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fcode_debug.json
[DOL Code Progress]: https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FProjectRio%2Fmssb-dtk%2Fbadges%2Fcode_dol.json

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/ProjectRio/mssb-dtk/badges/progress_dark.svg">
  <img alt="Matched code bytes, functions and files over time" src="https://raw.githubusercontent.com/ProjectRio/mssb-dtk/badges/progress.svg">
</picture>

What the measures count:

- **Code bytes**: bytes of code in functions that match exactly, out of all
  code bytes. This is the main measure of how much of the game is done.
  A function that is 99.9% matched counts as 0 here and under Functions.
- **Functions**: functions that match exactly, out of all functions. This runs
  ahead of Code bytes because small functions tend to be matched first.
- **Files**: source files that match completely and are marked `Matching` in
  `configure.py`, out of all source files. A file with one function left
  counts as 0. Placeholder units are left out (see Unplaced data), so the
  total is smaller than the one `ninja progress` prints.
- **Linked**: bytes of code in those completely matched files, out of all code
  bytes. These files are built from C source and linked into the game in
  place of the original's code.
- **Fuzzy match**: how closely all code matches, weighted by size, with partial
  credit for functions that are close but not exact. A function that is 99.9%
  matched counts as 99.9% here.
- **Data**: bytes of data that match in the built game, out of all data bytes.
  All data in a linked file counts, because the sha1 check proves it is
  identical. objdiff shows slightly less: it compares files before linking,
  and some hold unused constants or tables that the linker drops.
- **Unplaced data**: units decomp-toolkit makes for data that no source file
  owns yet: gaps in `splits.txt` (`auto_*`) and common `.bss` runs with no
  known owner (`common_bss_*`). The original game had no such files. Each one
  goes away when its data is moved into the file that owns it; the goal is 0.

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
| `GYQJ01` | Japanese release | 2005-06-22 | splits and rebuilds; no source linked yet |
| `GYQP01` | European release | 2005-09-23 | the same |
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
| `tools` | Build, matching and Ghidra helper scripts. |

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
![](assets/dolphin-extract.png)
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

Visual Studio Code
==================

The repository includes Visual Studio Code settings in `.vscode`.

Diffing
=======

Once the initial build succeeds, an `objdiff.json` should exist in the project root.

Download the latest release from [encounter/objdiff](https://github.com/encounter/objdiff). Under project settings, set `Project directory`. The configuration should be loaded automatically.

Select an object from the left sidebar to begin diffing. Changes to the project will rebuild automatically: changes to source files, headers, `configure.py`, `splits.txt` or `symbols.txt`.

![](assets/objdiff.png)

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
