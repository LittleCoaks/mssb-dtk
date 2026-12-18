# Matching a file

The guide for anyone, AI or person, bringing a source file to a full match. It assumes you can read and edit files and run shell commands; nothing in it depends on a particular AI. The build commands and the rules for every change are in [AGENTS.md](../../AGENTS.md).

## Job

One run = one source file (`src/**/*.c`), all of its functions below 100%. Fixes in one function can move others that share a code path or literal pool, so judge every change against the whole unit. Never have two agents on the same file. A run may end before the file is done; the checkpoint is how the next run picks up.

## Start of a run

1. Read the unit's checkpoint, `docs/match_grind/<unit name with / as _>.md`. Don't repeat a listed dead end as it was; combine it with another change or retry it after the code around it has changed. If there is no checkpoint, check whether the `.c` is still stubs or already a draft, draft any stubs from the target asm, and create the checkpoint in the format below.
2. For a symptom you don't recognise, grep `docs/matching/` (index: `docs/matching/README.md`) before inventing a fix.
3. Rebuild and record the baseline for every function and section.
4. Run `tools/match_types.py UNIT` and fix what the evidence supports before any register work (see "Types first").
5. Look for a matched twin of each unmatched function: similar code often already matches in a sibling file, and its source shows the types, helpers and statement shapes to use. `docs/matching/diagnostics.md` ("Stuck function may have a twin") says how to find one.
6. Look for outside reference source. Library code often has a public decomp or source release built with a nearby compiler: MusyX (doldecomp/ttyd, the Star Fox Adventures and Pok�mon Colosseum decomps), the Dolphin SDK (`os/`, `gx/`, `dvd/` and the rest in the SDK decomps), and HVQM4 (public decoders of the same format). Port the reference function, adapt it to this game's version, then match the differences. A full port is fine when it scores higher than the current draft: measure it, and keep the old text in `build/.match_grind/` until it does. Record the reference (repo and path) in the checkpoint's Open questions or worked lines. Porting MusyX's `salBuildCommandList` from TTYD took it from 30% to 82% in one step.

## Building and measuring

- Build with `ninja`, filtered to errors. The sha1 check at the end must keep printing `4 files OK`; a header edit can break a unit that is already Matching.
- Rebuild before every diff: `objdiff-cli` reads the existing `.o` and silently shows a stale result otherwise.
- Function scores: `python tools/match_progress.py FUNCTION --unit UNIT` (`--save-baseline` at the start of a run). It runs `ninja all_source` first, so its numbers are never stale.
- Instruction and section detail: `build/tools/objdiff-cli diff -p . -u UNIT -o - --format json` (`objdiff-cli.exe` on Windows). Section % is at `left.sections[i].match_percent` (skip null entries); don't average function scores instead.
- Keep context small: extract the numbers you need with a script, look at one function's diff at a time, and never read a whole unit's diff JSON.
- `report generate` (used by `match_progress.py`) can fail project-wide while the per-unit diff still works; check each on its own.

## Tools, in this order

1. `tools/match_survey.py scan` / `show FUNCTION [--unit UNIT]`: why each function differs (size, order, relocation, register swap), with TARGET | OURS rows. `show` re-diffs the function's unit before printing; `scan` reads the cache, so run `dump` after a rebuild.
2. `tools/match_divisors.py UNIT`: decodes the integer divisions on both sides (MWCC turns `x / 7` into a multiply by a magic number). A different divisor, or a missing or extra division, means the draft's logic is wrong, so fix that before any register work.
3. `tools/match_types.py UNIT`: variables and functions declared with different types in different files, and reads through casts and literal offsets. Without a unit it ranks every unfinished file.
4. `tools/match_pool.py UNIT`: relocation-only failures are a file-level literal-pool problem; fix them first.
5. `tools/match_families.py --no-pool`: functions failing in the same window share one cause; solve the smallest.
6. `tools/match_sweep.py SRC FUNCTION`: automatic respellings. Run it only once types and structure are settled, and at most twice per function (once plain, once with `--perm`). Another run needs a structural change first. It logs to `<unit>.sweep.md` and skips what it already tried; don't read that file, and don't hand-retry what it covers.
7. `tools/match_variants.py`: measure your own candidate rewrites in one run; it reports regressions and restores the file.
8. `tools/match_classify.py`, `tools/match_progress.py`: category and score summaries. `ghidra_query.py name|decomp ADDR`: names and decompiler output.

Run each with `--help` for usage.

## Hard rules

- **Never revert with git** (checkout, restore, stash, reset, clean). The tree holds uncommitted work; a `git checkout` once destroyed a finished function. Undo your own edits by restoring the exact prior text. When a function reaches 100%, copy the `.c` to `build/.match_grind/` so a cut-off run can't lose it.
- **No regressions.** Re-diff the whole unit after every change, and drop any change that lowers another function. If you edit a header, re-diff every unit that includes it.
- **No compiler tricks in committed code.** No `#pragma`, `asm`, or per-file compiler flag (`extra_cflags`, `mw_version`, `-inline`, `-O`) to force a match. You may try one to learn what the original source looked like ("with dont_inline it matches → the original didn't inline this helper"), then remove it and find the source that matches. Exception: settings the original build provably used, such as `-cpp_exceptions on` for DOL units with extab or `mw_version="GC/1.2.5n"` for Dolphin SDK code; state the evidence in the checkpoint. Existing pragmas in `src/` are known debt (listed in `docs/matching/README.md`); don't add new ones.
- **Modding-priority exception** (decided 2026-12-18): these files block Gecko codes and need to reach Matching soon: game/pitching/pitcher.c, game/baserunning/runner.c, game/fielding/fielder.c, menus/stadium_select/stadium_select.c, menus/character_select/character_select.c, main/team_management/team_management_screens.c. In them, once a function's source-shape leads are exhausted and logged, a `#pragma` may be committed to finish it. Scope it to that one function with `#pragma push` / `#pragma pop`, prefer the narrowest optimization switch that works, and add it to the known-debt list in `docs/matching/README.md` with the function name. No `asm` and no per-file flags. The pragma is debt to remove later.
- **No match narrative in source comments** (percentages, registers, "to match the target"). A comment explains the code to a reader, like the `SQRT2_LINKAGE` note in `batter.c`.
- **Never invent a struct or array shape to make a byte count fit.** A documented gap beats a guess.
- In objdiff JSON, `left` = target and `right` = ours. Say which side you mean whenever you compare.

## Writing the C

- **Enums and names over literals.** Check every literal and mask against the headers: `CHAR_ID` / `CHAR_ID_NONE`, `INPUT_BUTTON`, the `E(storage, ENUM)` fields in `include/game/UnknownHomes_Game.h`, stadium/mini-game/ball/runner states. `E()` expands to the storage type, so retyping a field with it is free. Use a name only when the value plainly belongs to that enum; if a value looks enum-shaped and no enum exists, note it in the checkpoint. Official game names beat repo-invented ones.
- **Write what the developer wrote, not what the compiler made of it.** Magic-number multiplies are `/` and `%`. Arithmetic on a clock, bit field or fixed-point value is often an expanded SDK macro (`OSTicksToMicroseconds(OSGetTime() - start)`), so grep `libs/Dolphin/include/Dolphin` for its constants. A local that only caches a global, a value stored back unchanged, a walking pointer or a hand-unrolled loop is usually the compiler's own work: try the plain form first.
- **Booleans.** `BOOL` (int) for locals, parameters and returns; never bare `bool` (u8) in game code. A struct field's width comes from its access opcode (`lbz`/`stb` 1, `lhz`/`sth`/`lha` 2, `lwz`/`stw` 4); write a 1-byte flag as `E(u8, BOOL)`. Call something a boolean only if it demonstrably holds 0/1.
- **goto** only where the target has one physical block reached from several places and every structured form duplicates or reorders it: exit-block threading (one return block reached from several conditions), or jumps between the arms of an if/else when each arm branches into a block of the other and that block exists once in the target. Measure the structured forms first and log their scores. Any other use of goto: report it, don't commit it.

## Types first

A wrong type looks like a register or scheduling problem, and no respelling fixes it. Check these before any register work, and again when a function is stuck:

- **Raw offsets.** Replace `*(s16*)(p + 0x162)` and `obj[0x252]` with a struct that has named fields. MWCC can schedule a member read differently from the same read through a cast pointer. Reuse the struct another file already has for that object.
- **Signedness and width.** The target's load shows the width, and an `extsb`/`extsh` after it shows a signed value. `(s8)p[off]` on a `u8*` usually means the member is an `s8`.
- **Declarations in other files.** When two files disagree, the defining file and finished files are the best evidence, but check the target's instructions: a finished file that never reads a value can declare it wrongly.
- **Prototypes.** A wrong argument or return type changes the code at every call.
- **Object boundaries.** Several matrices or tables declared as one array, or one object declared as several, changes how addresses are formed.

Prefer fixing a shared header over adding another local `extern`, and re-diff every unit that includes it.

## When logic matches but registers don't

Once the types are settled, check in order:
1. A temporary used once (remove it, or add one).
2. A missed inline in either direction (wrap a repeated chain in `static inline`, or expand a helper by hand). This is the most common cause; compare the caller's size with the target's. Work smallest functions first.
3. An implicit cast or width change in an operand.

4. A local reused for several values, or several locals where the original reused one.

Then statement order and declaration order.

**Try changes in pairs.** Two changes are often needed together when neither helps alone. Before giving up on a function, use `tools/match_variants.py` to measure its logged dead ends combined with each other, starting with any that changed the diff without changing the score. A dead end is only ruled out for the code it was tried on, so retry it after a type or structure change.

## After a function reaches 100%

Re-read it once for readability: replace every bare value that has a name (character IDs, other enums, TRUE/FALSE, sentinels, array counts, struct fields instead of raw offsets, real names for `lbl_`/`fn_` references). Do initialised `.data` tables too. List what exists first: `grep -n "typedef enum" include/mssbTypes.h include/game/*.h include/static/*.h` and `python tools/ghidra_enums.py --missing`. Keep storage widths. Rebuild and confirm it is still 100%.

## Data sections

Check `.data`/`.bss`/`.rodata` %, not just `.text`. Before blaming a size mismatch on declarations, run the common-BSS disproof checklist in `docs/common_bss.md`. dtk's auto-generated data labels can span several real objects; split the `symbols.txt` entries at real boundaries.

## Checkpoint

`docs/match_grind/<unit>.md`, tracked in git. Update it after every function, not at the end. Format:

```
# <unit>  (.text NN.NN%, N/M functions matched)
readability pass pending: <100% functions not yet given the readability pass>
| function | status | pct | what is left (one line) |
<only functions below 100%; status pending or exhausted>

## <function>
dead ends:
- <one line per structurally distinct attempt that did not help>
worked:
- <one line per change that moved it>
next: <best untried lead>

## Open questions
- <file-level unknowns: data layout, enum-shaped values, suspect names>
```

No narrative, dates, session history, or intermediate scores; omit empty lines. A function is `exhausted` only when the checkpoint logs a try at each of these, or why it doesn't apply:

1. types checked, with typed structs in place of raw offsets;
2. a matched twin looked for;
3. helpers added or expanded by hand (`static inline`);
4. earlier dead ends retried in pairs.

An entry marked `exhausted` without all four is still open, so reopen it. Otherwise reopen it on new information: a changed header type, a newly matched twin, or a new lesson in `docs/matching/`. Put scratch files (backups, diff JSON, scripts) in the gitignored `build/.match_grind/`.

When every function is 100%: check that the functions are defined in the right order for the link (a wrong order leaves `extabindex` at 0%; DOL and REL units differ, see `docs/matching/flip-to-matching.md`), move any lesson that would help another file into `docs/matching/<topic>.md` (format in `docs/matching/README.md`), cut the checkpoint to its header line plus `Status: complete` and any real open question, and flip the unit to Matching per `docs/matching/flip-to-matching.md`.

## Names and files

- **Symbols**: rename a placeholder only after its function is 100%, with high confidence from more than one signal; follow [label-symbols.md](label-symbols.md) and [naming.md](../naming.md). Correct an existing real name only on evidence that contradicts it, and report it separately. A rename must leave every score unchanged.
- **Files**: move a `rep_XXXX` file to a real name only at the `high`/`med` tiers in `docs/file_map.md` ("How each entry was derived"); treat borderline cases as `inferred` (folder only, no name). Update the include guard, includes, `configure.py`, the `splits.txt` key, the checkpoint name and `docs/file_map.md`; the rebuild must be byte-identical.

## Stop and report

Stop on a function when it meets the `exhausted` checklist; mark it and move on. Stop the run when there is no room for another function, after making the checkpoint current. Report: before → after % per function and per section, what's left and the next lead, any renames (old → new, evidence, scores unchanged), and anything that applies beyond this file.

When you mark a function `exhausted`, say so in the report, so whoever started the run can get a second opinion before parking the unit. The best one comes from a reviewer that hasn't seen your attempts: a new session, another model or a person, given the checkpoint and the current diff.
