# Diagnostics

Problems with trusting a match score or build, and signs that a gap is a source bug rather than a codegen gap.

## Index
- Compiler version sweep ties from GC/1.3.2 to 2.7 → version is not the lever
- Declaration-order sweep flat or small → sweep only the locals the diff names
- Report and per-unit diff disagree → label each figure with its method
- Gap looks like registers but a store, constant or copy is wrong → check the target asm
- Relocation name differences count against the score → check diff_kind
- Flag sweep helps one function and regresses siblings → score every flag on the whole unit
- Checkpoint or old score disagrees with a fresh diff → re-measure before trusting it
- Loop visits the wrong number of entries → count the entries the target scans
- Change lifts one function and lowers a neighbour → judge by the total, unless the neighbour was at 100
- GX or PAD enum or immediate differs → check the enum's SDK value
- Ghidra or source disagrees with the target's relocations → trust the relocations
- Branch test or sign inverted → draft bug, diff the fcmpo and branch sequences
- Disabling a pass drops many functions → the original needs that pass; diagnosis only
- Diff rows are all register-number mismatches → colour-only; stop tuning
- Header prototype differs from the target's call or return → fix the prototype
- Header or shared callee changed → check every dependent unit
- Optimizer pragma closes one function → a source-shape gap, keep searching
- Pragma or option looks accepted → check legality with a standalone compile
- Callee inlined on one side only → count bl per function, then probe
- Permuter finds nothing, or finds shapes hand-written variants missed → calibrate first
- Source rewrites that give the same bytes → stop after two ties
- Stuck function may have a twin → rank candidates by shared instruction runs
- Section percent moves for unrelated reasons → judge the section total
- Edit moves untouched functions or a section total → normalise @N names
- Score and size disagree → compare our object size with every score
- extab or extabindex stay 0% while .text is pending → check the unwind entry
- Register colouring unexplained → micro TU, then the colouring simulator
- Colouring order unclear → `scheduling off` and `once` separate it from scheduling
- Schedule gap survives every statement order → enumerate the scheduler's ties to test reachability
- Model of the second scheduler pass is off → only blocks that lost or gained an instruction are rescheduled
- Register gap that no respelling moves → test node shapes with `trace.replay`, find the pass with stage listings
- A local, `op=` or temp you wrote vanishes into an expression or a newer temp → dump the optimizer's IR after each phase
- Diff reads a stale or failed object → run ninja first, gate on exit 0
- Worker or agent runs checkout, restore or stash → lost work
- Worker report has wrong numbers → check one line against the .s
- 32-bit constant disassembles as lis and subi → write the literal
- Near-miss with odd branches or values → check asm logic before register work
- Whole-unit diff hides a missing block → outline one symbol by byte address
- Branchy code scores hide path differences → run both on the same inputs
- Float constant wrong or missing from symbols.txt → read .rodata bytes
- DOL shell with only prologue and epilogue → check callers before matching it empty
- Several agents in one tree corrupt .ninja_deps → recompact
- Merged or parallel matching work lowers a function unseen → compare each with its own snapshot
- Large function differs only in saved registers → read scopes off the target, then search scopes and order together
- Saved register built by `lis rN, X@ha; addi rN, rN, X@l` → every volatile register was taken, or an asm statement; check extabindex before calling a function asm
- `stmw` saves registers nothing uses → an asm statement may name the lowest one, or a dead C value took it
- One function in an -O4 file looks unoptimised, with `li r0, 0` and `cmplw` null tests → it holds an asm statement
- Copy survives to colouring and no pass explains it → read oracle.trace's backend stage listings
- An instruction appears or vanishes between passes → list every stage with the tracer
- Value one saved register off with every instruction in order → replay the colouring to find the number it needs
- `views.cse` temporary "assigned where all uses meet" whose first occurrence is on a later line → expression propagation merged two statements
- trace.search's only one-step answer is `degree of %N +1` → look for a value that lives across that range with no instruction of its own
- Two symmetric chains in the wrong order with their registers → find a variant whose pre-colouring schedule equals the target's final order, then trace.search it
- Wrong value spilled, or saved registers in the wrong order → compare cost/degree at the spill pick
- Value spilled in an earlier colouring round, which `trace.*` does not replay → replay that round from `views.raw`
- No statement order reaches the target's schedule in a scheduler model → look for dead conversions and folded stores in the pre-allocation graph
- Only register numbers differ and declaration order stalls → compare which instruction defines each operand
- Rows of a float-to-int computation in another order than the target's → read the order of the target's conversion stack slots
- Every statement order leaves a register swap → search emission orders in a model of the backend, then write the C
- The unit's compiler has no tracer module → break at its allocator with a debugger and read the graph
- GC/1.3.2 unit, and only the GC 2.6 tracer is built → trace it in a one-unit scratch project
- trace.search and declaration sweeps give nothing on a register-only gap → read the numbering order off the target, then ask which optimizer step makes it

### Compiler version sweep ties from GC/1.3.2 to 2.7 → version is not the lever
Most units gave byte-identical output from GC/1.3.2 to 2.7. GC/1.2.5, 1.2.5n, 1.0 to 1.2.5 and 3.0a3 to 3.0a5 regressed many functions. A version counts as a win only if it helps the stuck functions and keeps every matched one. One 3.0 alpha lifted one function and dropped two others, so score every function for each version. GC/2.0p1 differs from 2.0 and 2.5 to 2.7: it broke 10 matched runner functions and one pitcher function.
seen: debug/debug/skin_test, game/game/batting/batter, game/game/batting/at_bat_results, game/batting/batter_ai and 14 more

### Declaration-order sweep flat or small → sweep only the locals the diff names
With 8 or fewer locals, sweep every order (8! is 40320, cheap with a scratch compile). Hill climbs stalled below the best order. With more locals, sweep the 2 or 3 the diff names. One pitcher function gave a best of 96.16 over 300 orders. Cap a sweep at 720 permutations, since 5040 runs past the 10-minute command limit.
seen: game/game/pitching/pitcher_fire_effect, main/main/ui/spani_default, game/game/match_setup/result_stats, debug/debug/stadium_viewer/collision_draw and 4 more

### Report and per-unit diff disagree → label each figure with its method
report.json and report generate score higher than per-unit objdiff diff, because the diff CLI penalises reloc-name-only differences. Iterate with per-unit diff, which needs no full build. Count 100% from report.json at close-out, and never compare figures across methods. Plain objdiff matches the report with `-c function_reloc_diffs=none -c ppc_calculate_pool_relocations=false`. Check objdiff match_percent before flipping a unit: report.json showed 100.00 where objdiff gave 99.67.
seen: game/game/fielding/fielder, game/pitching/pitcher, game/batting/batter_ai, game/game/stadium/sta_c1 and 4 more

### Gap looks like registers but a store, constant or copy is wrong → check the target asm
Compare each stored value, store target, copy argument order and branch constant with the target before tuning registers. The target stored `li 0` where the source stored a field (97.97 to 98.14). A `frame = 1` store should have been 0x10000. A copy had source and destination swapped. A branch checked frame 20 where the target checks frame 10, and the score did not separate them.
seen: game/game/batting/batter, menus/menus/character_select/team_select_ui, menus/menus/stadium_select/stadium_select_ui, debug/debug/character_viewer and 2 more

### Relocation name differences count against the score → check diff_kind
stadiumView_fillEnvMap and stadiumView_fillEnvMapWindow had identical instructions and differed only in names (@NNN vs lbl_*_rodata_*, ...bss.0 vs lbl_1_bss_C0). The diff CLI penalises these, and report fuzzy does not. If every remaining line is a name, code changes cannot raise the score. Try extern const labels on their own. The report scores a literal relocation as matched when the literal's value is right, whatever its pool offset, so `match_families` windows and `match_survey relocs` rows that differ only in `lbl_3_rodata_*` against `@N` do not explain a function below 100 in the report. Look past them for the real difference.
seen: debug/debug/stadium_viewer/stadium_viewer, main/main/model/model, game/game/stadium/stadium_framework, menus/menus/challenge/challenge_board and 1 more

### Flag sweep helps one function and regresses siblings → score every flag on the whole unit
Most flag sets tied exactly or regressed other functions. `-opt nodeadstore` lowered two targets and regressed eight. `-schedule off` broke all four targets by 25 to 43 points. Score each flag against every function in the unit, and revert after each run. Flags are diagnosis only.
seen: game/game/batting/batter, game/game/fielding/fielder, main/main/text/text, main/Unknown/File_0x80034e20

### Checkpoint or old score disagrees with a fresh diff → re-measure before trusting it
One checkpoint listed three functions at 100% that read 88.83, 74.03 and 58.30 in the diff. A summary gave 76% for a tree at its 0.47% baseline. A closed frame-size residual was not closed. Re-diff before choosing a target, and treat "closed" as a hypothesis with an owner and a date.
seen: debug/debug/test_scenes, debug/debug/stadium_viewer/stadium_viewer, game/game/fielding/fielder, main/main/text/text and 2 more

### Loop visits the wrong number of entries → count the entries the target scans
A draft scanned 45 of 54 allocation descriptors, and another scanned 28 of 54 flags. The target audits show 54 each time. A do-while ran one element too many where the target uses `while (k-- != 0)`. ARRAY_COUNT divides by element value, not byte size, so a loop bounded by it scored 83.61 against 96.21 for a literal 15. Use a literal count until the macro is fixed.
seen: menus/menus/challenge/challenge_common, menus/menus/challenge/challenge_windows, game/game/minigame/barrel_batter, debug/debug/character_viewer

### Change lifts one function and lowers a neighbour → judge by the total, unless the neighbour was at 100
A stub callee given a body moved its caller from 92.55% to 92.22% and the callee from 1.01% to 96.41%. The total rose, so it was kept. A helper that gained 0.05 on one function dropped two siblings already at 100% (to 89.8 and 99.9), so it was reverted. Score inlined copies in callers too. An enum-width temporary lowered its helper and raised its callers, so measure every inlined caller before reverting.
seen: game/game/fielding/fielder, game/game/batting/batter, menus/menus/captain_select/teamselect, debug/debug/stadium_viewer/stadium_viewer

### GX or PAD enum or immediate differs → check the enum's SDK value
In GXEnum.h, GX_TG_MTX2X4 and GX_TG_MTX3X4 are swapped relative to the SDK (SDK: 3x4 = 0, 2x4 = 1). The GXTevColorArg values C0..A2 were also wrong (SDK: C0=2, A0=3, C1=4, A1=5, C2=6, A2=7). Use the name whose SDK value matches, and leave the header alone if other units depend on it. Renaming to GX_* or PAD_* enums was codegen-neutral; a brace-init GXColor changed code.
seen: game/game/batting/charge_effects, game/game/minigame/kinoko, Unknown/DisplayObject.c, main/main/text/text and 1 more

### Ghidra or source disagrees with the target's relocations → trust the relocations
Ghidra named a call killParticleEmitter, but the bl relocation gave pitchingMachinePitching. Ghidra's signed char pointer math gave values such as -0x7f76994d and wrong array dimensions. Jump-table targets are not in the source either, so read them from the relocations and check the first call after each case.
seen: game/game/stadium/sta_c1, game/game/minigame/bobomb_derby, debug/debug/sound_test, menus/character_select/team_select_ui

### Branch test or sign inverted → draft bug, diff the fcmpo and branch sequences
A lone `beq`/`bne` swap at the same label is a draft bug, not a layout difference. knockoutRelated_subFn tested `> B68` where the target shows `< B68`; fixing both sites moved the score from 80.69 to 80.72. A scratch script that lists functions whose fcmpo sequence differs from the target finds these quickly.
seen: minigame_framework, game/game/fielding/fielder, menus/menus/challenge/challenge_map_actors

### Disabling a pass drops many functions → the original needs that pass; diagnosis only
`-nocse`, `-noschedule` or `-nopeephole` each dropped 8 or more siblings below 100 in at_bat_results. Turning the optimizer down made every function in team_management_screens worse. With `-use_lmw_stmw off`, fn_2_E84 fell from 88.75% to 72.23%, because the target batches its register saves. Look for a source shape that matches the pass, not a flag.
seen: game/game/batting/at_bat_results, main/main/text/text, menus/menus/system/menu_music, main/main/team_management/team_management_screens and 1 more

### Diff rows are all register-number mismatches → colour-only; stop tuning
If insert and delete counts are zero and every row is a register-number mismatch, the gap is colour. In fielder, 23 of 59 functions in the 85 to 100 band were colour-only, and none moved under the source changes tried. A free-list offset (first free FPR at f0 in the target, f4 in ours) has the same signature.
seen: game/game/fielding/fielder

### Header prototype differs from the target's call or return → fix the prototype
The target sets r3 = scene before four helper calls, but the shared header declares them `void(void)`, which shows as ARG_MISMATCH. Another function was declared void but returns a value, so callers score lower until the header matches. Check the prototype before reading the register diff.
seen: main/main/team_management/check_stars_menu, main/main/team_management/team_management_load, main/main/team_management/z_menu, main/Unknown/File_0x8000d838 and 1 more

### Header or shared callee changed → check every dependent unit
Changing `u8 baseCurrentlyOn` to `s8` in a widely included header touched one unit in a clean worktree build at the old HEAD, checked across 1340 units with report generate. Changing `playSoundEffect` touched four units, which were re-diffed with objdiff-cli diff. A shared callee's return type change moved a 100% caller to 99.60, so it was reverted.
seen: game/game/fielding/fielder, game/game/sound/m_sound, game/game/stadium/sta_c2

### Optimizer pragma closes one function → a source-shape gap, keep searching
In 36 bracketed tests, every setting that changed bytes regressed its function, and every setting that did not change bytes tied the whole-file flag. A file-wide optimizer pragma regressed 7 functions. A setting that fixes one cluster can disturb another, so retest it after the structural fixes. Do not commit the pragma. In sprt, `opt_loop_invariants off` around initSpriteSystem gave 95.87, the same as the source fix found next (a conditional expression the loop optimizer does not move, loops.md).
seen: game/game/batting/batter, runner, main/main/graphics/sprt

### Pragma or option looks accepted → check legality with a standalone compile
Grep the compiler output for `illegal`; grepping for `pragma` matches every echoed source line. mwcceppc rejected `-sched off`, while `-schedule off` is accepted. Settings with only a CLI flag, such as `inline_depth` and `cse off`, are rejected as pragmas, so test those with the whole-file flag.
seen: game/game/batting/batter, main/main/text/text

### Callee inlined on one side only → count bl per function, then probe
Count `bl` per function first. A `dont_inline on` / `reset` bracket stops inlining but never changes the callee's own codegen. On a 556 B callee it moved the caller from 68.57% to 93.87%, which showed the original kept the call. `#pragma inline_max_size(N)` (default 512) and `inline_max_total_size(N)` (default 7000) work too, as probes for the limit. Then find the source shape that keeps the call.
seen: game/game/fielding/fielder, game/game/batting/charge_effects

### Permuter finds nothing, or finds shapes hand-written variants missed → calibrate first
A permuter on a standalone TU found shapes that about 2,000 hand-written variants missed. Calibrate first: a known-good build scored 0, a pragma-free variant 31, HEAD 10. After the shape is right, 150 to 400 iterations on 21 functions found nothing. Score-only climbs stall on ties, so penalise the wrong registers in the objective.
seen: game/game/batting/batter, game/game/stadium/sta_c5, debug/debug/stadium_viewer/collision_draw

### Source rewrites that give the same bytes → stop after two ties
These gave identical output: integer `+` with parentheses or a named temp, `while` for `for`, compound assignment, loop variable renames and pointer stepping. `lbzx r0,r4,r3` and `lbzx r0,r3,r4` stayed the same under three spellings, because MWCC canonicalises operand order. Four guard spellings of one address expression gave one object. After two spellings tie, stop re-spelling.
seen: game/game/fielding/fielder, menus/menus/system/menu_utils, menus/menus/main_menu/main_menu

### Stuck function may have a twin → rank candidates by shared instruction runs
Rank candidates by shared 8-instruction runs, or by a distinctive signature such as a hoisted `addi rN, r1, X` used as a call argument and as `0x0(rN)`. Port the twin's body. A TEV loop matched another body at 98.47 to 99.29 once the inlined copy re-read `entries[i]`. Equal byte size is not a twin: two 352 B functions shared nothing.
seen: debug/debug/stadium_viewer/collision_draw, debug/debug/character_viewer, debug/debug/test_scenes and 1 more

### Section percent moves for unrelated reasons → judge the section total
Section scores compare position by position. Changing one unwind descriptor from 0x6808 to 0x4008 moved extab from 82.01 to 78.20. A `.data-0` symbol read 81.48 per symbol while the .data section reported 100, so the section total is the number to trust. Count fixed-position descriptor records to find the real change.
seen: main/main/model/model, main/main/team_management/team_management_screens, main/Dolphin/os/OSExec

### Edit moves untouched functions or a section total → normalise @N names
Adding dolsqrtf2 renumbered the rodata pool. Eight finished functions in ball_physics dropped 0.1 to 0.4, but their instructions were identical once @N names and branch addresses were normalised. Compare normalised bytes and unit totals, and bisect per function when a batch drops something.
seen: game/game/ball/ball_physics, menus/menus/captain_select/captain_select, game/game/fielding/fielder

### Score and size disagree → compare our object size with every score
The report generate size column is the target's size, not ours. A 720 B target read as parity while ours was 748 B. A second pointer raised setFielderVelocity to 89.85 but shrank it to 2128 B against a 2160 B target, because MWCC folded a recompute the target keeps. Measure our size with objdiff-cli diff.
seen: game/game/fielding/fielder, main/main/model/model, debug/debug/test_scenes

### extab or extabindex stay 0% while .text is pending → check the unwind entry
The target entry lists Large Frame, saved GPR r31 and no frame pointer. Once the frame and saved registers match, check the unwind entry against that description.
seen: main/main/ui/match_transition, main/main/frontend/start_game, main/main/team_management/check_stars_exit_view

### Register colouring unexplained → micro TU, then the colouring simulator
Cut the unit to the one function in a micro TU, and check that it reproduces our output (0 words different) before trusting it. The micro TU needs the `header_rep_data.h` weak local static. Break at `colorgraph` in GC/2.6 mwcceppc.exe (0x5089A9) to dump the GPR and FPR priority lists, then ask which node must survive to a later simplify pass.
seen: debug/debug/skin_test, debug/debug/stadium_viewer/stadium_viewer, debug/debug/test_scenes, tooling (all units)

### Colouring order unclear → `scheduling off` and `once` separate it from scheduling
For a probe build only, wrap the function in `#pragma push`, `#pragma scheduling off` (or `once`) and `#pragma pop`. `off` shows the code generator's order after the global optimizer, coloured as it stands. `once` runs only the scheduler that follows colouring; in css_fillSlotRandomly its registers equalled `off`'s. In GC/2.6 a value whose interference degree reaches the register count is coloured first. The rest are coloured in descending virtual register number, and each takes the lowest free register. The global optimizer's common-subexpression temporaries (IRO_CommonSubs) are numbered below the code generator's values, in the order of their first repeats, so they are coloured last. In css_fillSlotRandomly `team*0x24`, `slot*4` and the zero-extended slot are such temporaries, which is why `slot*4` lands in r12. mwcc-tools' docs/oracle/cse.md describes how the temporaries are ordered.
seen: menus/menus/character_select/character_select

### Schedule gap survives every statement order → enumerate the scheduler's ties to test reachability
oracle.trace's schedule view lists each block's instructions in code-generation order with the cycle of every pick, and memory_order names each access's alias. A store is ordered only against accesses with the same alias (a whole global table, say), so the dependence graph depends only on the order within each table. The code generator's order matters only where the pick ties. A Python port of gc2's Scheduler.c and MachineSimulation750.c matched every traced block of css_fillSlotRandomly, both passes, on 30 variants. Branching on every tie, for every per-table store order, then lists every schedule the pre-allocation pass can produce (under 10,000 per block here). Post-schedule each one with retail's registers and compare it with retail's block. If none matches, no reordering or rewording that keeps the same pre-allocation instructions can match. Look instead for a change to the instructions or dependences, and test each idea as a graph edit in the model first. The oracle's `files` overlay compiles a candidate in about a second without touching the tree.
seen: menus/menus/character_select/character_select

### Model of the second scheduler pass is off → only blocks that lost or gained an instruction are rescheduled
In GC/2.x (gc2 Scheduler.c) each block scheduled before colouring is flagged fScheduled, and the pass after colouring skips flagged blocks. Only `deletepcode` and `insertpcodebefore`/`insertpcodeafter` clear the flag (PCode.c). Those run for a copy coalesced away in colouring, a dead instruction or peephole merge removed after colouring (for example the `extsb`/`extsh` the forward peephole leaves dead ahead of a byte or halfword store), and spill code. A block with none of these keeps its first schedule, coloured as it stands. Check which case applies before modelling the second pass or comparing a variant with the target. css_fillSlotRandomly stores int values into an s16 field in both blocks, so its blocks always carry a dead `extsh` and are always rescheduled. Retyping its s8 lineup fields to u8, which removes the dead `extsb` of the slot, left its code byte-identical.
seen: menus/menus/character_select/character_select
### Register gap that no respelling moves → test node shapes with `trace.replay`, find the pass with stage listings
mwcc-tools' `oracle.trace` lists each value's colouring order, neighbours and reason. `trace.load` then `trace.replay` with `["move", vreg, "after", other]` (renumber) and `["link", a, b]` (add an interference edge) shows which node shape gives the target's registers before you write C. In stadiumSelectControls the address `add` took the target's r5 only when renumbered beside the CSE temp for `idx*6` and linked to the base's lis and addi values. The C that matched has no value with two definitions: the extra interference came from a dead load through the same address, which the peephole pass deletes only after colouring (registers.md, a later `= 0` that copies a zero register). A replay that gives the target shows a graph shape, not the source that produces it.
`views.stages=listing` prints the PCode after each backend pass. It showed constant propagation turning `mr rX, rZ` back into `li rX, 0` when rZ has one reaching `li`, and deletedeadloads then deleting the dead `li`; a zero copied with `mr` in the target therefore comes from the second value numbering. Score C variants in process with `Unit.score` and a files overlay (seconds each, no rebuild); the real build still decides.
seen: menus/menus/stadium_select/stadium_select

### A local, `op=` or temp you wrote vanishes into an expression or a newer temp → dump the optimizer's IR after each phase
Temps are numbered in creation order and coloured oldest first, so a value that the target colours early but ours colours late has often been folded into an expression or moved into a newer temp by the IRO optimizer. The mwcc-tools `unit.compile` call (Python package, or `mwcc-tools call unit.compile`) takes `trace={'iro_dump': <path>, 'iro_phases': 'all', 'functions': [fn]}` with `trace_path` and `cache=False`, and writes the linear IR after every IRO phase, with temps by their @N names (a higher N is newer). oracle.trace has no such stream, and setting MWCC_ORACLE_IRO_DUMP for `oracle.trace` or `run` wrote nothing. The dump covers the whole unit (about 110 MB for camera_script), so keep the part from `Starting function <fn>` up to the next `Starting function`. The log names each rewrite, for example `Found expression propagation at 56 from 16` and `Propagating self assignment from 20 to 30`. In minigame_models, trace.replay first showed that the entry offset needed the lowest virtual register number, and the dump then showed which pass folded `idx *= 0x90` and a one-use offset local back into the load (registers.md, scaled index entry). In camera_script's camSpline_findDistanceFrom the getter's temp was still in place after `After IRO_FindLoops` and had been replaced in node 0 after the pass-1 `Copy and constant propagation`, which pointed at expression propagation (inlining.md). The pass sources are in mwcc-tools' gc2/src/optimizer (IroPropagate.c, IROUseDef.c).
seen: game/game/minigame/minigame_models, game/game/camera/camera_script

### Diff reads a stale or failed object → run ninja first, gate on exit 0
Skipping the build made a diff read an old object and show false differences. A diff taken after a failed build printed the old baseline. Run ninja on the object before every diff, and discard any reading taken after a failed build.
seen: game/game/batting/batter, main/main/team_management/team_management_screens

### Worker or agent runs checkout, restore or stash → lost work
A worker's `git checkout -- <file>` wiped uncommitted work and a completed 100% function. Forbid checkout, restore, stash and reset in worker prompts. Keep numbered .bak copies of each best state outside git, and restore by copying.
seen: game/game/fielding/fielder, menus/menus/dictionary/dictionary

### Worker report has wrong numbers → check one line against the .s
Two worker reports had the target and ours columns swapped, and one led to about five sessions of byte-identical variants. A worker read a stale JSON file from a shared scratch folder. Check one line against the .s, and have workers write a new uniquely named file.
seen: menus/menus/captain_select/captain_select

### 32-bit constant disassembles as lis and subi → write the literal
MWCC emits a 32-bit constant as `lis rX, ha16(C)` then `addi rY, rX, lo16(C)`. So 0xFFFF shows as `lis 0x1` and `subi 1`. Write the plain integer literal, and do not search for shift expressions.
seen: menus/menus/main_menu/main_menu

### Near-miss with odd branches or values → check asm logic before register work
Near-miss passes found more than a dozen real bugs: inverted tests, swapped arms, wrong table indices, wrong fields, wrong loop bounds and a missing argument. Declaration walks on register-only near-misses gained once in 30 swaps.
seen: fielder.c, menus/menus/challenge/challenge_map_actors

### Whole-unit diff hides a missing block → outline one symbol by byte address
A missing 428 B block appeared only when one symbol was outlined with `objdiff-cli diff -p . -u <unit> <symbol> -o - --format json`. Take byte offsets from the .s labels, not from row indexes.
seen: game/game/fielding/fielder

### Branchy code scores hide path differences → run both on the same inputs
A bounded check ran target and candidate PPC on identical inputs: 1,539 cases covering terminators, control tags, odd widths, 16-bit wrap and mode branches. It covers the modelled inputs only, not full game runtime.
seen: menus/challenge/challenge_save_select, menus/challenge/challenge_screen

### Float constant wrong or missing from symbols.txt → read .rodata bytes
fn_3_C823C scored 100% while storing 0.002f where the target has -0.002f. Only the .rodata diff showed it, so a `~` row in match_pool can be a value bug. When symbols.txt does not list a constant, read its bytes from the target .o with a small ELF parser.
seen: game/game/stadium/sta_c1

### DOL shell with only prologue and epilogue → check callers before matching it empty
fn_80048BEC looks like an empty `bdnz` countdown loop, but three debug REL call sites use it, and a live patch restoring its body drew the menu rows. Check callers and live behaviour first.
seen: debug/debug/bat_sim, debug/debug/particle_editor, debug/debug/character_viewer

### Several agents in one tree corrupt .ninja_deps → recompact
Editing shared config while ninja runs makes every ninja re-run the dtk split. Stop all ninja and dtk processes, run `ninja -t recompact`, then build once.
seen: tooling (all units)

### Merged or parallel matching work lowers a function unseen → compare each with its own snapshot
Before a merge, save object scores for each side and the merged result. All 14,872 named-symbol comparisons met or beat their own side's baseline. Without this check, a merge can lower a function with no sign in the total.
seen: menus (origin merge audit), menus/character_select/team_select_ui

### Large function differs only in saved registers → read scopes off the target, then search scopes and order together
In DrawText the long-lived locals take saved registers in declaration order (first declared gets the highest), so the target's registers list the order directly. A short-lived local declared at function scope and used in several blocks is coloured with them. The same name local to one block then takes the lowest free saved register. Read which locals are which from that, then vary scope and order in one search. Rank variants by non-register differences first, then register differences.
seen: main/main/text/text

### Saved register built by `lis rN, X@ha; addi rN, rN, X@l` → every volatile register was taken, or an asm statement; check extabindex before calling a function asm
MWCC gives the two halves of an address separate virtual registers, and they share a saved one only when every volatile register is taken at the `lis`. At least 11 functions matched from plain C have such a pair (dictionaryScreen, calculateTextBlockWidth). Without that pressure, look for asm: `register T* p; asm { lis p, X@ha; addi p, p, X@l }`, or a C address load in a function whose later `bl` is asm, since an asm `bl` makes every volatile register live back to entry. An `asm` function gets no extab entry, so a function with an extabindex entry is C with asm statements in it.
seen: main/main/file/disk_read

### `stmw` saves registers nothing uses → an asm statement may name the lowest one, or a dead C value took it
When an asm statement in a C function writes a saved register by name, GC 2.6 saves every register from it up to r31 (`asm_used_register` in RegisterInfo.c, `update_asm_nonvolatile_registers`, in mwcc-tools' gc2/src). In DecompressDiskData, an asm statement naming r27 gives the target's `stmw r27` with r28-r30 unused. MWCC never picks such a register for a C value by itself, volatile ones included, so a function whose C temporaries use r0 has no asm statement that writes r0. The exception is an asm `mr r27, x`: it merges the C variable `x` into r27 and emits nothing, so the code around the asm can stay C. Asm statements are scheduled with the C code around them unless they have side effects. Code deleted after register allocation, as after the infinite loop in css_moveGridCursorsOffTaken, has the same effect. New asm still needs the user's approval.
C does it too: registers are assigned from liveness computed before dead code is deleted, so a value read before a call and used only by dead code keeps a saved register with no instruction left (css_moveGridCursorsOffTaken).
seen: main/main/file/disk_read (diagnosis)

### One function in an -O4 file looks unoptimised, with `li r0, 0` and `cmplw` null tests → it holds an asm statement
MWCC skips most of its global optimizer for a function with an `asm { }` statement whose instruction has side effects (`dcbf`, `sync` and the like). In mwcc-tools' gc2/src, `IroLinearForm.c` sets `DisableDueToAsm` for such a statement and `IrOptimizer.c` then skips the IRO pass loop; IRO's tree transforms, inlining, value numbering, scheduling and colouring still run. At -O4,p a micro test with `asm { dcbf 0, p }` turns two entry null tests from `cmplwi` into `li r0, 0; cmplw r3, r0` and `cmplw r4, r0`. `#pragma global_optimizer off` gives the same null tests but skips IRO altogether (`COptimizer.c`), and in movie.c it left the clamp loads as `lbzx` where the asm statement gave the target's `lbz 0xa00` form. No `opt_*` switch gives the null tests. A whole `asm void f()` function gets no extab entry under `-cpp_exceptions on`, so a function with one is C. In movie.c, writing the two cache flushes as `register u32* line = dst; asm { dcbf 0, line }` in place of `__dcbf` took YUV2RGB from 56% to 82% and YUV2RGB_ from 48% to 66% with no pragma. With the IRO passes off, inline helpers also change the colouring, likely because their parameters stay as temporaries: the same code written out in the loop took YUV2RGB to 98%, and the declaration order to 100%. AGENTS.md bars new asm, so such a change needs the user's approval.
seen: main/main/movie/movie

### Copy survives to colouring and no pass explains it → read oracle.trace's backend stage listings
`mwcc-tools call oracle.trace project=. unit=<unit> function=<fn> views.stages=listing streams.stages=true` returns the pcode after every backend pass in the JSON result's `backend.stages`, a list of stage names and lines. The text view does not show it. Follow one block through AFTER VALUE NUMBERING, AFTER COPY PROPAGATION and AFTER REGISTER COLORING to see which pass keeps a `mr`. `'views.ir="<line>"'` (the value must be a quoted string) prints the linear IR of one source line, which shows whether the inliner substituted an argument or made a temporary. In objinit this showed a forwarded-load copy that value numbering could not fold, and the fix followed (inlining.md, "Inlined helper copies the caller's variable into r3").
seen: main/main/model/objinit
### An instruction appears or vanishes between passes → list every stage with the tracer
`mwcc-tools call oracle.trace project=. unit=<unit> function=<fn> views.stages=listing views.schedule=true` gives the pcode after each optimizer and backend stage (`backend.stages`) and each pre-allocation scheduling pick with its reason (`document.functions[].schedule[].picks`). To trace an edited copy without touching the tree, pass the parameters as a JSON file (`call oracle.trace @params.json`) with `files` mapping the source path to the new text. In scene_effects stadiumStar_setTransforms the listing showed a dead `li r3` that lived from constant propagation until colouring and steered the schedule, which a hand model of the scheduler had only guessed at. The pass sources in mwcc-tools' gc2/src (AddPropagation.c, CopyPropagation.c, Scheduler.c) give the exact rules.
seen: game/game/animation/scene_effects
### Value one saved register off with every instruction in order → replay the colouring to find the number it needs
mwcc-tools `Trace.replay_many(fn, [[['move', node, 'after', t]] for t in ...])` recolours the graph once for each position t of one node and scores each result against the target. In drawInningScores a pointer local gave every instruction in the target's order but sat one saved register low (54 rows). The replay matched only with that node placed between @701 and @694, which are common-subexpression temporaries, so the value had to be one too. Then choose a source form whose stage numbers its temporary in that range: scalarized aggregate members (first pass) are the oldest temporaries and get the highest numbers, CSE temporaries follow in the order of their first repeats, split lifetimes are the newest and get the lowest, and a copy between two temporaries coalesces into the lower number. A local array member whose init repeats an earlier expression landed in the range (100%), so a register-only diff can still have a source fix.
seen: game/game/stadium/stadium_draw
### `views.cse` temporary "assigned where all uses meet" whose first occurrence is on a later line → expression propagation merged two statements
In oracle.trace's `views.cse`, `@2903 = *(*first + 12)  [#3979 line 1001; first repeat #3986 line 1000; ... assigned where all uses meet]` means line 1000's assignment was pasted into line 1001's statement, and the temporary is set before the merged statement instead of in place. In `views.ir` the pasted tree sits under an `ETYPCON` for a float local. A sibling statement whose temporary is "assigned in place" shows the unmerged shape. The source fix is in floats.md (blend entry).
seen: game/game/camera/camera

### trace.search's only one-step answer is `degree of %N +1` → look for a value that lives across that range with no instruction of its own
In loadPoolCharacter, trace.force reached the target's colours from our graph, so only the colouring order was wrong. trace.search found one single-edit answer, one more neighbour for a common-subexpression temporary; renumbering needed two moves that no source form gave. The missing neighbour had no instructions: a typed copy of a parameter that shares the parameter's register (registers.md, `s32` copy entry). Check a matched twin for the extra live value first: in loadSingleCharacter it is a parameter used only by the last call.
seen: main/main/model/model

### Two symmetric chains in the wrong order with their registers → find a variant whose pre-colouring schedule equals the target's final order, then trace.search it
MWCC's scheduler breaks priority ties by list order (`selectinstruction` in mwcc-tools `gc2/src/backend/Scheduler.c`). Two equal chains, such as two array reads feeding one subtraction, are therefore scheduled in code generator order, and their virtual registers are numbered in the same order. In camera_updateViewPath the target reads the start view first, but its colours need the end view's lha and mulli numbered first. On graphs with the other schedule, trace.target reported CONFLICT lines, and replaying every block order the code generator could produce found no realisable answer. A variant whose second "AFTER PEEPHOLE FORWARD" stage (after the pre-colouring scheduler) equals the target's final order changed that: trace.search on it needed one move, `number %79 (@2880) just after %425`. The IRO temporary for the start index times 20 had to become a code generator value numbered after the end view's multiply, and an int local for the index did that (floats.md, blend entries). Compare that stage with the target rows before searching.
seen: game/game/camera/camera
### Wrong value spilled, or saved registers in the wrong order → compare cost/degree at the spill pick
When every remaining value has degree K or more, GC/2.6 pushes the one with the lowest spill cost / current degree (a float), and a tie goes to the higher virtual register. The first value pushed this way is coloured last, so it is the one that spills. The trace's "because" lines name each such candidate with its cost and degree. A coalesced node keeps its interference bits, so a value live across many coalesced temps (call-argument copies, `&&` results) has more neighbours than its own uses suggest. In loadBowserCastle a u32 padSlot and the settings address both cost 5, and padSlot spilled until an `entry` pointer carried through the hazard loops changed the push order. At the pick the settings address then scored 5/49 against padSlot's 5/47 and spilled as in the target.
seen: game/game/stadium/sta_c1

### Value spilled in an earlier colouring round, which `trace.*` does not replay → replay that round from `views.raw`
`oracle.trace ... views.raw=true` returns `raw`, a list of records. Each colouring round starts with `ra.graph cls=4 k=29` (GPR), then one `ra.node v=<vreg> p=<id> deg= flags= color= n=<neighbours>` per node, `ra.order` (each node's spill cost, by `p`) and `ra.select` (colouring order and colour, -1 for a spill). `flags=4` marks a coalesced node, and its `color` names the node it joined. A replay of gc2's Coloring.c from these records takes about 50 lines of Python: scan nodes in index order and push those below K, otherwise push the lowest spill cost / current degree; colour in reverse push order with the lowest free register, claiming saved registers from r31 down. In loadDKJungle it agreed with every pick of both rounds and ran in milliseconds, so it could test thousands of renumberings, cost changes and edge removals. No renumbering changed that function's first-round spill set, so declaration order was not the lever there; only a higher spill cost for the spilled local, one fewer neighbour, or one more coalesced node live through the loop was (a coalesced node is never pushed, so its neighbours count it in their degree to the end). In loadWarioPalace the same replay reproduced both rounds, and 1,683 moves plus 41,068 random renumberings never spilled chomp_ballHit alone, while one more value live through the loop did. In the final round, the value pushed optimistically when every node has degree K or more releases its neighbours in one pass, so the lowest-numbered of them is coloured last, and spilling that value reorders the whole group. Moving one vreg at a time to other scan positions found the last two swapped register pairs there: only one copy had the wrong number (registers.md). To test a graph change, edit the parsed graph and replay it before looking for a source form that makes it.
seen: game/game/stadium/sta_c5, game/game/stadium/sta_c2

### No statement order reaches the target's schedule in a scheduler model → look for dead conversions and folded stores in the pre-allocation graph
The forward peephole (adjustforward in mwcc-tools `gc2/src/backend/Peephole.c`) runs twice before scheduling (the trace's AFTER PEEPHOLE FORWARD and AFTER PEEPHOLE FORWARD 2 stages) and once after the first scheduling pass. Within one block it points a store of an extsb, extsh or zero-extension result at the source register. The conversion is then dead but stays in the graph until colouring: it takes an issue slot, and it counts as a dependent its producer makes ready, one of the scheduler's tie-breaks ("makes 1 dependent(s) ready" in views.schedule). In css_fillSlotRandomly's slot-0 block a scheduler model matched the target only with the captain load's dead extsh removed and two stores reading the slot extsb, both at once. For a store to read a conversion during the first pass, the conversion must sit in another block at the second forward pass and the blocks must merge before scheduling, or value numbering 2 must change the store's source afterwards, or the value must go through several conversions, because each peephole pass removes only one level. The last one was the answer in css_fillSlotRandomly: a chained store through an s8 and a u8 table (types.md). Run deviation searches on the tracer's real pre-allocation listing, not on a rebuilt one: a rebuilt list claimed one non-default pick where the real one needs two. In GC 2.6, create_alias_union of two different objects gives the worst-case alias, so no source form makes exactly two globals alias each other.
A scheduler model can also say which kind of instruction is missing. For ui_draw's modulateColors loop, a port of mwcc-trace's `sched.rs` and `machine.rs` reproduced our order exactly in three callers. It was then run with the target's own register numbers, taken from its asm:
1. Search the input order of the second pass alone. One order gave all three targets, so the final instructions, the memory dependences and the shared inline were right.
2. Search the source order through both passes. 2.6 million tries over legal orders all stopped at the same distance, so the first pass's graph was wrong and no statement order could fix it.
3. Add spare copies to the first pass's graph. A few copies in the plain R, G, B, A order were exact, so the original had instructions there that disappear at allocation. A sweep of casts, masks and pack forms then found them: `(c & 0xFF0000) >> 16` leaves a dead mask (types.md).
seen: menus/menus/character_select/character_select, main/main/ui/ui_draw

### Rows of a float-to-int computation in another order than the target's → read the order of the target's conversion stack slots
MWCC gives each `fctiwz` result and each int-to-float temporary its own stack slot when it generates the conversion, at increasing offsets. The target's slot offsets therefore give the order in which it generated the conversions, before scheduling moved them. In drawUIAnimDisc the first transform's slots ran x, y, z float-to-int, then x, y, z int-to-float, while the second's ran y, z, x: the second call's `x = expr` was forwarded to its store and the first call's was not. `oracle.trace ... 'views.ir="<line>"'` on the call's line shows the same thing for our build. That pointed at the IRO's expression propagation and its use count (registers.md).
seen: main/main/ui/ui_draw

### Every statement order leaves a register swap → search emission orders in a model of the backend, then write the C
A Python port of gc2's Scheduler.c and MachineSimulation750.c, plus a greedy colouring (highest virtual register first, lowest free colour), reproduced movie_getWorkSize's final code from oracle.trace's `schedule[].before` lists. Check the port against the traced picks of every block first. Two searches then took minutes. The first annealed the order of the code generator's instructions. The second moved whole statements and let up to four values take a named local's number. It answered that one value, the raw texture size, had to be a local and that the video size came first. The oracle's `experiment.run` scores about 55 to 80 source variants a second, so a sweep of the C forms with that property is cheap. Dead instructions take issue slots in the first pass, but they do not count in the interference graph.
seen: main/main/movie/movie

### The unit's compiler has no tracer module → break at its allocator with a debugger and read the graph
mwcc-tools' tracer has no trace hooks for GC/1.2.5, but its `config/GC_<version>/symbols.txt` (1.1 to 2.7) names the functions of the stock mwcceppc.exe with their addresses (check the SHA-1 in `config.json`). A short Windows debug-API script (Python ctypes, no change to the executable) can break there and dump each colouring round. In GC/1.2.5 `_Coloring_SimplifyGraph` (0x4CE400) takes class, K and count on the stack; the node pointers are at 0x587E3C and the pcode blocks at 0x587C74. A node has its spill cost at +8, degree at +0xE, colour at +0x10, flags at +0x12 (4 = coalesced), neighbour count at +0x14 and neighbours from +0x16. The simplify and select loops of `gc2/src/backend/Coloring.c`, replayed on that graph, gave every colour of fn_800E46D4.
There it explained a shift in all 13 saved registers. After the first pass `seq` had 29 neighbours left where K is 29, so it was pushed last and took r31. One of them was a loop counter in the inlined getMVector that also had 29 when it was scanned. Naming the byte that the inlined bit reader loads (`u8 next = *reader->ptr++; reader->cur = next;`) numbers that value before the counter, so it is already gone at the counter's turn. `seq` then has 28, is pushed first and takes the target's r19 (156 to 248 of 253 instructions exact).
seen: main/HVQM4/hvqm4dec

### GC/1.3.2 unit, and only the GC 2.6 tracer is built → trace it in a one-unit scratch project
Compile the unit with both compilers and compare the function's bytes, not the objects: animPipe's plain static helpers and extab differed, and DoScaleAnimation was identical. Then make a directory under `build/.match_grind/` with a copy of `include/`, `libs/`, the unit's target `.o` and `.s`, `sjiswrap.exe`, an objdiff.json holding only this unit, and a build.ninja holding only its edge with `mw_version = GC\2.6`. Run ninja there once and pass that directory as `project=`. Candidate sources go in through `files`, so nothing in the tree changes. Score each candidate with the real compiler: a direct call of mwcceppc.exe plus a word compare against the target object ran about 12 variants a second.
seen: main/C3/anim/animPipe

### trace.search and declaration sweeps give nothing on a register-only gap → read the numbering order off the target, then ask which optimizer step makes it
Values are coloured from the highest virtual register down, each taking the lowest free register, and a saved register joins the pool when it is first claimed. For DoScaleAnimation that was enough to order the unknowns by hand: the first copy's step in f31 comes before any claim of f29, a step in f29 comes after. Write down which nodes must come before which, then compare with the order each source of numbers gives: inline locals by level and call, common-subexpression temporaries by first repeat, split lifetimes by variable with the latest range first, the function's own locals last. Only one source fitted, and it named the source shape. A 40-line replay of the simplify pass from `views.raw` gave the degree of each value and predicted the last fix before it was compiled.
seen: main/C3/anim/animPipe

### Only register numbers differ and declaration order stalls → compare which instruction defines each operand
A register-only diff can hide a different expression. Walk both functions side by side and, inside each basic block, replace every register an instruction reads by the index of the instruction that last wrote it. Operand pairs whose defining instructions differ are source differences, whatever the colouring. For values that cross blocks, count which of our registers stands for each target register; a register with two answers is a swap in one place. In applyMorphTrack the whole diff was register numbers, and this found swapped operands in several expressions (registers.md, operand cost entry) and two weights exchanged in the integer blends. Fix these first, then read which values are locals and which are compiler temporaries off the spill slots and the saved registers, and only then order the declarations. The earlier declaration search had stalled at 97.39; with the structure right, a natural order needed one adjacent swap.
seen: main/main/model/morph_tracks
