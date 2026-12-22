# Roadmap

The USA release (`GYQE01`) is fully matched: all 6,472 functions match, and all 534 files are linked from source. This page says what comes next and in what order. It is a draft plan: change it by pull request.

Counts are from 2026-12-21.

## Goals

- Build every version of the game we can check: the USA, Japanese and European releases and the two demos.
- Make the source read like the code the developers would have written, so people can understand it and mod it.

These hold throughout:

- `GYQE01` stays at 100%. Every change keeps the sha1 check at `4 files OK` and lowers no score.
- A name, a file boundary or a cleaner form needs evidence. A placeholder is better than a wrong guess.
- Game files never go in this repository.

## Order

| Phase | Work | Done when |
|---|---|---|
| 1 | [Version support](#1-version-support) | `US_DEMO` configures, splits and compiles from the shared source, and CI can check more than one version |
| 2 | [Organization](#2-organization) | every file in `src/menus` is in a folder named for what it does |
| 3 | [The other versions](#3-the-other-versions) | each version's sha1 check passes |
| 4 | [Naming](#4-naming) and [cleanup](#5-cleanup), folder by folder | see each section |

Phase 2 comes early and stays short, because moving files disturbs every other branch. Phases 3 and 4 can run at the same time.

## 1. Version support

One repository and one source tree build every version, as in the Wind Waker and Twilight Princess decomps. `configure.py --version <VERSION>` picks the version, and each has its own folder in `config/`. Where the code differs, the source uses `#if` on the version.

What exists:

- `configure.py` accepts `US_DEMO` and `JP_DEMO`, and both have a config, symbol lists and checksums.
- The demos are close to the USA release. Between 86% and 96% of each module's functions have the same size, in the same order.

To do:

- Fix the version define. `configure.py` passes `-DVERNUM={version_num}` without filling in the number (the string is missing its `f`). Settle on one define, and give it named values in a header.
- Add a `MatchingFor(...)` helper to `configure.py`, so that each file lists the versions it matches.
- Set up configs for the Japanese and European releases, with the game IDs and checksums from the discs.
- Carry splits and symbol names from `GYQE01` to each version with a script that pairs functions by order, size and code. Most of the splits should not need hand work.
- Add the versions to the CI matrix. A maintainer adds each version's `sys/main.dol` and `files/aaaa.dat` to the private build container ([github_actions.md](github_actions.md)).
- Decide whether the README badges count one version or show one set per version.

## 2. Organization

- **Menus folders:** 56 files sit directly in `src/menus`. Sort them into folders by screen or feature, as `captain_select/` and `challenge/` already are.
- **Placeholder file names:** 44 files have them, 41 of them in menus (`rep_0F10.c`, `text_33E70.c`). Name each for what it does ([naming.md](naming.md)).
- **File boundaries:** the `text_XXXXX.c` files were cut by address, so some are parts of one original file. [splits.md](splits.md) lists more merges that the data layout suggests, such as `mcard_scene.c` with `save_data.c`. Merge only where there is evidence.
- **Headers:** some headers collect unrelated declarations (`UnknownHomes_Static.h`, `UnknownHomes_Game.h`). Move each declaration to the header of the file that defines it.

Move files in one pull request per folder, with no other changes in it, and update [file_map.md](file_map.md) in the same one.

## 3. The other versions

Suggested order: `US_DEMO`, `JP_DEMO`, then the Japanese and European releases. The two demos come first because their symbol lists are already here, and they are nearly the same as each other. Nobody has compared the Japanese and European releases yet.

For each version, get the shared source to compile first, then work through the functions that differ.

This also tests the USA source. A form that matches one version by luck will often fail on another. The first places to check are the guesses that [splits.md](splits.md) marks as tie-breaks, and the blocks that are sized to fill a gap.

Version differences go behind `#if` in the shared file. `src/main/system/build_date.c` is one likely example: the demos have the same section, which probably holds their own dates.

## 4. Naming

- 1,989 of 6,472 functions still have placeholder names (`fn_80024FA4`), as do about 2,200 global variables.
- Some names only hedge (`stadiumRandomRelated`, `..._maybe`). [naming.md](naming.md) calls these weak names. Replace them when there is evidence.
- Names live in the shared source, so one good name serves every version.

Work folder by folder, following [agents/label-symbols.md](agents/label-symbols.md). Start with the functions and structs that mods touch most: batting, pitching, fielding, baserunning and stats.

Playing the game gives evidence that reading can't. If a tool can show which functions run, or which variables change, during a known event such as a bunt or a star hit, that is strong support for a name. Record what was done in the game along with the name, so that others can repeat it.

A folder is done when each symbol in it has a name with evidence, or a note of what is missing.

## 5. Cleanup

Code that matches but that a person is unlikely to have written:

| What | How much | Where to start |
|---|---|---|
| Raw offsets into memory (`*(u8*)((u8*)obj + 0x2F)`) in place of struct fields | about 760 lines in 58 files | `challenge_board.c` and `test_scenes.c` hold two thirds |
| `goto` | about 450 lines in 40 files | some may be original, so check each |
| `#pragma dont_inline` | 40 uses in 23 files | `fielder.c` has 9 |
| Several views of one global through macros and casts | not counted | `model.c` |
| Unused functions that only set the order of variables | not counted | `-inline deferred` may remove the need (see [splits.md](splits.md)) |
| Inline `asm` | `movie.c` and `disk_read.c` | approved, with the evidence in their checkpoints |

Fix the types first. A correct struct in a shared header usually removes the casts, offsets and repeated views together.

A folder is done when it has no raw offsets where a struct is known, and each remaining pragma, `goto` or odd form has a note on why it stays.

Naming and cleanup need the same reading of the code, so do both for a folder at once. Keep them in separate commits.

## Open questions

- Which versions count toward the badges and the 100% claim?
- Should CI build every version on every pull request, or only the USA release, with the rest on `main`?
- How much `#if` is acceptable in one file before the versions should have separate files?
- How far should cleanup go when the only form that matches is an odd one?
