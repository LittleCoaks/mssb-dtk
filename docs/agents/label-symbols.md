# Naming symbols and files

The guide for anyone, AI or person, replacing placeholder names with real ones: functions, data symbols and source files. Read [../naming.md](../naming.md) for what a name should look like. This guide covers finding the evidence and applying the name.

Naming is research. "Not enough evidence, placeholder stays" is a valid outcome. A wrong name misleads every later reader, so it costs more than no name.

## Scope of a run

A run covers one of:
- **one function** and the placeholders it references;
- **one source file**: its functions, its data and the file's own name;
- **one subsystem or module**, as a batch (see "Batch runs").

Placeholders are `fn_80008E00`, `fn_3_1CE90`, `lbl_800E6600`, `minigameResultsViews`, `jumptable_...` and hybrids like `fn_8001C67C_animation`. Files are `File_0x*.c`, `rep_*.c` and `text_*.c`.

## Before you start

- **Ownership.** Only one agent edits `splits.txt` and `symbols.txt` at a time, and only one works on a source file at a time (AGENTS.md). Skip any unit with an open PR (`gh pr list -R ProjectRio/mssb-dtk --state open`) or a `working` claim on the Rio board, and say which ones you skipped.
- **Symbols don't need 100%.** A name describes what the function or data does, which doesn't change as its source gets closer to a match, and every rename is checked to change no score. The evidence bar below is what decides.
- **Files don't need 100%.** A file can be renamed or moved before it matches when the evidence for its purpose is clear (at least `med` confidence, below), because the name describes the whole file, not code that may still change. Its match checkpoint moves with it.

Start from the list. `python tools/placeholders.py <folder or file>` prints each placeholder with the functions that write, read and call it, and Ghidra's name. `--fields` does the same for `_XX` struct fields.

## Evidence

Collect from more than one source. Strongest first:

1. **Strings.** Debug text, assert messages, file paths and format strings the code uses. debug.rel is full of them.
2. **Calls.** What the function calls (calls to real-named functions are the strongest code signal) and who calls it, and how: a dispatch table, a per-frame update, a getter or setter, an init called once.
3. **Data touched.** The structs, fields, enums and globals it reads and writes. `include/` holds the named types.
4. **Library sources.** Dolphin SDK, MusyX, MetroTRK and HVQM4 functions have their real names in public SDK sources and the reference decomps listed in [match.md](match.md). Use those names exactly.
5. **Community names.** The Gecko code sources in `../ProjectRio-Modding` and the client's shipped codes in `../ProjectRio`, if those folders exist, name many addresses. Convert the address (REL addresses with `tools/cvt_rel_addr_to_mapped_addr.py`) and check the name against the code before using it.
6. **The Ghidra cache.** `python tools/ghidra_query.py name NAME` and `decomp NAME` read `.ghidra_cache/`. As of December 2026 `python tools/ghidra_rename.py plan --kind func` has nothing left to import and the DOL is unnamed there, so treat Ghidra as one signal among others, not a shortcut. Ghidra names come from several authors; check them against the body.
7. **The file's theme.** [file_map.md](../file_map.md) and the named neighbours. Be careful in files tagged `inferred`.

For a **file**, the evidence is the same, taken over the whole file: the names of the functions in it, the strings it uses, what calls into it, and its data. Its neighbours in `splits.txt` help too.

## Confidence

- **High**: a clear purpose, backed by two or more sources above that agree. Apply.
- **Medium**: one source, or only consistent with the file's theme. Propose it with what's uncertain. Apply only in a batch run whose plan a person approved.
- **Low**: leave the placeholder and say what evidence is missing.

Fields, enum constants and data need the same confidence as functions. The function that reads a value usually settles what it means better than the one that writes it.

For files, use the `file_map.md` tags: `high` and `med` files get a real name; an `inferred` file gets a generic descriptive name or keeps its placeholder (see naming.md).

## Batch runs

For a subsystem or module, don't rename as you go.

1. Write a proposal file in `build/.match_grind/naming/<scope>.md`: one row per placeholder with the proposed name, confidence and evidence, and one row per file with the proposed name, folder and tag.
2. Several read-only agents can each research one module in parallel. Only one applies.
3. Stop and show the proposal to the person who started the run. Apply after their OK. File moves and new folders need it most.
4. Apply in reviewable commits: symbol renames grouped by subsystem, and file renames and moves in their own commits.

## Applying

1. **Before any change**, build and save a report: `ninja all_source progress build/GYQE01/report.json`, then copy `build/GYQE01/report.json` to `build/.match_grind/naming/before.json`.
2. **Symbols:** make the name a legal C identifier (`ghidra_rename.sanitize`). Check it isn't already used in any `config/*/symbols.txt`, `src/` or `include/` (`ghidra_rename.build_plan` does this); pick another name rather than collide. Change `config/GYQE01/**/symbols.txt` and every use in `src/` and `include/` together. Renaming only one side creates a mismatch. `python tools/rename_symbols.py names.txt` does both from a list of `old new` lines and stops if a name is taken. Never apply a list of placeholders to another version's `symbols.txt`: `pitch_updateInFlight` is a different function there.
3. **Files:** a file rename or move also changes the objdiff unit name. Update all of these together:
   - the `Object(...)` path in `configure.py`;
   - the file's entry in `config/GYQE01/**/splits.txt`;
   - its header in `include/` if it has one, and every `#include` of it;
   - its row in `docs/file_map.md`, keeping the old name in the "was" column;
   - its checkpoint `docs/match_grind/<unit>.md` and `<unit>.sweep.md` (`git mv`), and its keys in `docs/match_grind/sweep_wins.json`;
   - any mention in `docs/`.
   Then run `python configure.py`. A unit with a claim on the Rio board gets a new claim id; tell whoever started the run.
4. **Verify:** rebuild (`ninja all_source progress build/GYQE01/report.json && ninja`), check that the sha1 check prints `4 files OK`, then run
   ```
   python tools/report_compare.py build/.match_grind/naming/before.json build/GYQE01/report.json --same
   ```
   It must print `OK`: no score changes, and nothing missing or new. A rename changes no code, so any change means something went wrong. Find it before you commit.

## Report

- Applied: old → new, confidence and evidence, for symbols and for files.
- Weak names replaced (see naming.md), listed separately.
- Proposals not applied, with what would raise their confidence.
- Placeholders left alone and units skipped, with the reason.
- The sha1 and `report_compare.py --same` results.
