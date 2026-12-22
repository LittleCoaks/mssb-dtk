# Mario Superstar Baseball

[![Build Status]][actions] [![Completed]][completed PR]

| Linked by version | ![USA Progress] ![Japan Progress] ![Europe Progress] ![USA Demo Progress] ![Japan Demo Progress] |
| :-- | :-- |
| **USA release** | ![Code Progress] ![Functions Progress] ![Files Progress] ![Data Progress] |
| **USA code by module** | ![DOL Code Progress] ![Menus Code Progress] ![Game Code Progress] ![Debug Code Progress] |

The source code of Mario Superstar Baseball (GameCube), decompiled to C. It
builds the same game, byte for byte, and you can change it to make mods.

You need your own copy of the game. This repository has no game files.

## Get started

1. Install [Python](https://www.python.org/downloads/) and ninja
   (`pip install ninja`). On macOS or Linux, see
   [docs/dependencies.md](docs/dependencies.md).
2. Clone the repository:
   ```
   git clone https://github.com/ProjectRio/mssb-dtk.git
   cd mssb-dtk
   ```
3. Extract your USA disc to `orig/GYQE01` with
   [Dolphin](https://dolphin-emu.org/)
   ([how](docs/getting_started.md#extract-the-game)), then run:
   ```
   python decompress.py
   ```
4. Build it:
   ```
   python configure.py
   ninja
   ```

The build compiles `main.dol` and the three RELs into `build/GYQE01`, and checks
that they are identical to the original game's.

## What to do next

- **Make a mod:** fork this repository and change the code in `src/`.
  [MSSB Editor](https://github.com/ProjectRio/MSSB-Editor) edits the game's
  assets and makes a playable ISO. See
  [docs/getting_started.md](docs/getting_started.md#make-a-mod).
- **Find your way around:** see
  [where things are](docs/getting_started.md#where-things-are) and
  [what each source file is for](docs/file_map.md).
- **Help the decompilation:** [docs/roadmap.md](docs/roadmap.md) lists the work
  left, and
  [docs/getting_started.md](docs/getting_started.md#work-on-the-decompilation)
  shows how to compare a function with the original. AI agents start with
  [AGENTS.md](AGENTS.md).
- **Build another version:** see [docs/versions.md](docs/versions.md).

Built with [decomp-toolkit](https://github.com/encounter/decomp-toolkit). Forked
from [roeming/mssb-dtk](https://github.com/roeming/mssb-dtk).
[docs/progress.md](docs/progress.md) explains the badges.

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
