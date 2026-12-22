# Roadmap

The USA release (`GYQE01`) is fully matched: all 6,472 functions match, and all of its files are linked from source. This page says what comes next and in what order. It is a draft plan: change it by pull request.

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
| 1 | [Version support](#1-version-support) | our source compiles for `GYQJ01`, and CI checks every version |
| 2 | [Organization, round 1](#2-organization) | done: every file in `src/menus` is in a folder named for what it does |
| 3 | A trial of [naming](#4-naming) and [cleanup](#5-cleanup) on `src/game/batting` | the folder is done, and we know how long one takes and which rules need changing |
| 4 | [The other versions](#3-the-other-versions) | each version's sha1 check passes with our source linked |
| 4 | Naming and cleanup for the rest, folder by folder | see each section |
| 5 | Organization, round 2 | file names, merges and headers use what naming found |

Round 1 of the organization comes early and stays short, because moving files disturbs every other branch, and the layout files of each new version list the source files by name. The two parts of phase 4 can run at the same time.

## 1. Version support

One repository and one source tree build every version, as in the Wind Waker and Twilight Princess decomps. `configure.py --version <VERSION>` picks the version, and each has its own folder in `config/`. Where the code differs, the source uses `#if` on `VERSION`, with the names in `include/BuildSettings.h`. The versions are numbered in build date order, so `#if VERSION >= VERSION_US` works.

| Version | Build date | Functions with the same code as `GYQE01` |
|---|---|---|
| `GYQJ01`, Japanese release | 2005-06-22 | 97.6% |
| `GYQP01`, European release | 2005-09-23 | 92.1% |
| `US_DEMO`, USA and Europe demo | 2005-06-07 | 87.9% |
| `JP_DEMO`, Japanese demo | 2005-06-07 | 87.9% |

The last column counts functions of `GYQE01` that appear in the same order with the same instructions, ignoring addresses, load and store offsets and other values that move when data does. It is an estimate.

What exists:

- All five versions split and rebuild, and pass their sha1 checks.
- `GYQE01` is linked from our source, and so is `GYQJ01` except for two files. [versions.md](versions.md) lists the differences and what is left.
- `tools/carry_symbols.py` carries the splits, symbol names and asset records from `GYQE01` to another version. It pairs functions by order and code.
- `MatchingFor(...)` in `configure.py` lists the versions a file matches in.
- `decompress.py` finds the RELs of any version from the table in its DOL.
- CI has a job for the other versions. It skips each one until its files are in the private build container ([github_actions.md](github_actions.md)).

To do:

- Do the same for `GYQP01` and the demos: run the carry-over script and compile the shared source.
- Decide whether the README badges count one version or show one set per version.

## 2. Organization

**Round 1, done for menus (2026-12-21).** Every file in `src/menus` has a folder, and the files whose purpose was clear have real names. [file_map.md](file_map.md) lists the folders and the old names. Files with weak evidence kept their placeholder names.

**Round 2, after naming.** Names for the functions and data show what is left.

- **File names:** rename the remaining placeholders (11 in menus with code or data, 6 in `data_only/`, 3 elsewhere) and correct names that turned out wrong ([naming.md](naming.md)).
- **File boundaries:** the `text_XXXXX.c` files were cut by address, so some are parts of one original file. [splits.md](splits.md) lists more merges that the data layout suggests, such as `mcard_scene.c` with `save_data.c`. Merge only where there is evidence.
- **Headers:** some headers collect unrelated declarations (`UnknownHomes_Static.h`, `UnknownHomes_Game.h`). Move each declaration to the header of the file that defines it.

Move files in their own pull request, with one commit per folder and no other changes in it, and update [file_map.md](file_map.md) in the same one.

## 3. The other versions

Suggested order: `GYQJ01`, `GYQP01`, then the two demos. The Japanese release is by far the closest to `GYQE01`, so it tests the tools with the fewest real differences. The demos are nearly the same as each other.

`GYQJ01` is nearly done: `text.c` and `mcard_scene.c` are left ([versions.md](versions.md)).

For each version, get the shared source to compile first, then work through the functions that differ.

This also tests the USA source. A form that matches one version by luck will often fail on another. The first places to check are the guesses that [splits.md](splits.md) marks as tie-breaks, and the blocks that are sized to fill a gap.

Version differences go behind `#if` in the shared file. `src/main/system/build_date.c` is one example: every version has its own date stamp.

## 4. Naming

- 1,989 of 6,472 functions still have placeholder names (`applyMorphTrack`), as do about 2,200 global variables.
- Some names only hedge (`charGrid_setCursors`, `..._maybe`). [naming.md](naming.md) calls these weak names. Replace them when there is evidence.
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
- How much `#if` is acceptable in one file before the versions should have separate files?
- How far should cleanup go when the only form that matches is an odd one?
