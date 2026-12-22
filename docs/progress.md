# Progress

The USA release reached 100% matched and linked on December 21, 2026 at
9:00 PM EST (2026-12-22 02:00:53 UTC), when
[#183](https://github.com/ProjectRio/mssb-dtk/pull/183) merged as
[`9af31eaa`](https://github.com/ProjectRio/mssb-dtk/commit/9af31eaa).

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/ProjectRio/mssb-dtk/badges/progress_dark.svg">
  <img alt="Matched code bytes, functions and files over time" src="https://raw.githubusercontent.com/ProjectRio/mssb-dtk/badges/progress.svg">
</picture>

## What the badges count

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
