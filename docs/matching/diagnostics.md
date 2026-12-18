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
seen: game/game/batting/batter, menus/menus/text_744C8, menus/menus/stadium_select/stadium_select_ui, debug/debug/character_viewer and 2 more

### Relocation name differences count against the score → check diff_kind
fn_1_6050 and fn_1_5AC0 had identical instructions and differed only in names (@NNN vs lbl_*_rodata_*, ...bss.0 vs lbl_1_bss_C0). The diff CLI penalises these, and report fuzzy does not. If every remaining line is a name, code changes cannot raise the score. Try extern const labels on their own. The report scores a literal relocation as matched when the literal's value is right, whatever its pool offset, so `match_families` windows and `match_survey relocs` rows that differ only in `lbl_3_rodata_*` against `@N` do not explain a function below 100 in the report. Look past them for the real difference.
seen: debug/debug/stadium_viewer/stadium_viewer, main/main/model/model, game/game/stadium/stadium_framework, menus/menus/challenge/challenge_board and 1 more

### Flag sweep helps one function and regresses siblings → score every flag on the whole unit
Most flag sets tied exactly or regressed other functions. `-opt nodeadstore` lowered two targets and regressed eight. `-schedule off` broke all four targets by 25 to 43 points. Score each flag against every function in the unit, and revert after each run. Flags are diagnosis only.
seen: game/game/batting/batter, game/game/fielding/fielder, main/main/text/text, main/Unknown/File_0x80034e20

### Checkpoint or old score disagrees with a fresh diff → re-measure before trusting it
One checkpoint listed three functions at 100% that read 88.83, 74.03 and 58.30 in the diff. A summary gave 76% for a tree at its 0.47% baseline. A closed frame-size residual was not closed. Re-diff before choosing a target, and treat "closed" as a hypothesis with an owner and a date.
seen: debug/debug/test_scenes, debug/debug/stadium_viewer/stadium_viewer, game/game/fielding/fielder, main/main/text/text and 2 more

### Loop visits the wrong number of entries → count the entries the target scans
A draft scanned 45 of 54 allocation descriptors, and another scanned 28 of 54 flags. The target audits show 54 each time. A do-while ran one element too many where the target uses `while (k-- != 0)`. ARRAY_COUNT divides by element value, not byte size, so a loop bounded by it scored 83.61 against 96.21 for a literal 15. Use a literal count until the macro is fixed.
seen: menus/menus/rep_08E8, menus/menus/text_37F04, game/game/minigame/barrel_batter, debug/debug/character_viewer

### Change lifts one function and lowers a neighbour → judge by the total, unless the neighbour was at 100
A stub callee given a body moved its caller from 92.55% to 92.22% and the callee from 1.01% to 96.41%. The total rose, so it was kept. A helper that gained 0.05 on one function dropped two siblings already at 100% (to 89.8 and 99.9), so it was reverted. Score inlined copies in callers too. An enum-width temporary lowered its helper and raised its callers, so measure every inlined caller before reverting.
seen: game/game/fielding/fielder, game/game/batting/batter, menus/menus/captain_select/teamselect, debug/debug/stadium_viewer/stadium_viewer

### GX or PAD enum or immediate differs → check the enum's SDK value
In GXEnum.h, GX_TG_MTX2X4 and GX_TG_MTX3X4 are swapped relative to the SDK (SDK: 3x4 = 0, 2x4 = 1). The GXTevColorArg values C0..A2 were also wrong (SDK: C0=2, A0=3, C1=4, A1=5, C2=6, A2=7). Use the name whose SDK value matches, and leave the header alone if other units depend on it. Renaming to GX_* or PAD_* enums was codegen-neutral; a brace-init GXColor changed code.
seen: game/game/batting/charge_effects, game/game/minigame/kinoko, Unknown/DisplayObject.c, main/main/text/text and 1 more

### Ghidra or source disagrees with the target's relocations → trust the relocations
Ghidra named a call killParticleEmitter, but the bl relocation gave pitchingMachinePitching. Ghidra's signed char pointer math gave values such as -0x7f76994d and wrong array dimensions. Jump-table targets are not in the source either, so read them from the relocations and check the first call after each case.
seen: game/game/stadium/sta_c1, game/game/minigame/bobomb_derby, debug/debug/sound_test, menus/text_8082C

### Branch test or sign inverted → draft bug, diff the fcmpo and branch sequences
A lone `beq`/`bne` swap at the same label is a draft bug, not a layout difference. knockoutRelated_subFn tested `> B68` where the target shows `< B68`; fixing both sites moved the score from 80.69 to 80.72. A scratch script that lists functions whose fcmpo sequence differs from the target finds these quickly.
seen: minigame_framework, game/game/fielding/fielder, menus/menus/challenge/challenge_map_actors

### Disabling a pass drops many functions → the original needs that pass; diagnosis only
`-nocse`, `-noschedule` or `-nopeephole` each dropped 8 or more siblings below 100 in at_bat_results. Turning the optimizer down made every function in team_management_screens worse. With `-use_lmw_stmw off`, fn_2_E84 fell from 88.75% to 72.23%, because the target batches its register saves. Look for a source shape that matches the pass, not a flag.
seen: game/game/batting/at_bat_results, main/main/text/text, menus/menus/menu_music, main/main/team_management/team_management_screens and 1 more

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
In 36 bracketed tests, every setting that changed bytes regressed its function, and every setting that did not change bytes tied the whole-file flag. A file-wide optimizer pragma regressed 7 functions. A setting that fixes one cluster can disturb another, so retest it after the structural fixes. Do not commit the pragma.
seen: game/game/batting/batter, runner

### Pragma or option looks accepted → check legality with a standalone compile
Grep the compiler output for `illegal`; grepping for `pragma` matches every echoed source line. mwcceppc rejected `-sched off`, while `-schedule off` is accepted. Settings with only a CLI flag, such as `inline_depth` and `cse off`, are rejected as pragmas, so test those with the whole-file flag.
seen: game/game/batting/batter, main/main/text/text

### Callee inlined on one side only → count bl per function, then probe
Count `bl` per function first. A `dont_inline on` / `reset` bracket stops inlining but never changes the callee's own codegen. On a 556 B callee it moved the caller from 68.57% to 93.87%, which showed the original kept the call. Run a misspelled pragma as a control, since `inline_max_*` changed nothing. Then find the source shape that keeps the call.
seen: game/game/fielding/fielder, game/game/batting/charge_effects

### Permuter finds nothing, or finds shapes hand-written variants missed → calibrate first
A permuter on a standalone TU found shapes that about 2,000 hand-written variants missed. Calibrate first: a known-good build scored 0, a pragma-free variant 31, HEAD 10. After the shape is right, 150 to 400 iterations on 21 functions found nothing. Score-only climbs stall on ties, so penalise the wrong registers in the objective.
seen: game/game/batting/batter, game/game/stadium/sta_c5, debug/debug/stadium_viewer/collision_draw

### Source rewrites that give the same bytes → stop after two ties
These gave identical output: integer `+` with parentheses or a named temp, `while` for `for`, compound assignment, loop variable renames and pointer stepping. `lbzx r0,r4,r3` and `lbzx r0,r3,r4` stayed the same under three spellings, because MWCC canonicalises operand order. Four guard spellings of one address expression gave one object. After two spellings tie, stop re-spelling.
seen: game/game/fielding/fielder, menus/menus/menu_utils, menus/menus/main_menu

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
seen: main/main/ui/match_transition, main/main/frontend/start_game, main/main/team_management/challenge_star_menu1

### Register colouring unexplained → micro TU, then the colouring simulator
Cut the unit to the one function in a micro TU, and check that it reproduces our output (0 words different) before trusting it. The micro TU needs the `header_rep_data.h` weak local static. Break at `colorgraph` in GC/2.6 mwcceppc.exe (0x5089A9) to dump the GPR and FPR priority lists, then ask which node must survive to a later simplify pass.
seen: debug/debug/skin_test, debug/debug/stadium_viewer/stadium_viewer, debug/debug/test_scenes, tooling (all units)

### Diff reads a stale or failed object → run ninja first, gate on exit 0
Skipping the build made a diff read an old object and show false differences. A diff taken after a failed build printed the old baseline. Run ninja on the object before every diff, and discard any reading taken after a failed build.
seen: game/game/batting/batter, main/main/team_management/team_management_screens

### Worker or agent runs checkout, restore or stash → lost work
A worker's `git checkout -- <file>` wiped uncommitted work and a completed 100% function. Forbid checkout, restore, stash and reset in worker prompts. Keep numbered .bak copies of each best state outside git, and restore by copying.
seen: game/game/fielding/fielder, menus/menus/dictionary

### Worker report has wrong numbers → check one line against the .s
Two worker reports had the target and ours columns swapped, and one led to about five sessions of byte-identical variants. A worker read a stale JSON file from a shared scratch folder. Check one line against the .s, and have workers write a new uniquely named file.
seen: menus/menus/captain_select/captain_select

### 32-bit constant disassembles as lis and subi → write the literal
MWCC emits a 32-bit constant as `lis rX, ha16(C)` then `addi rY, rX, lo16(C)`. So 0xFFFF shows as `lis 0x1` and `subi 1`. Write the plain integer literal, and do not search for shift expressions.
seen: menus/menus/main_menu

### Near-miss with odd branches or values → check asm logic before register work
Near-miss passes found more than a dozen real bugs: inverted tests, swapped arms, wrong table indices, wrong fields, wrong loop bounds and a missing argument. Declaration walks on register-only near-misses gained once in 30 swaps.
seen: fielder.c, menus/menus/challenge/challenge_map_actors

### Whole-unit diff hides a missing block → outline one symbol by byte address
A missing 428 B block appeared only when one symbol was outlined with `objdiff-cli diff -p . -u <unit> <symbol> -o - --format json`. Take byte offsets from the .s labels, not from row indexes.
seen: game/game/fielding/fielder

### Branchy code scores hide path differences → run both on the same inputs
A bounded check ran target and candidate PPC on identical inputs: 1,539 cases covering terminators, control tags, odd widths, 16-bit wrap and mode branches. It covers the modelled inputs only, not full game runtime.
seen: menus/text_50898, menus/challenge/challenge_screen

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
seen: menus (origin merge audit), menus/text_7E380

### Large function differs only in saved registers → read scopes off the target, then search scopes and order together
In DrawText the long-lived locals take saved registers in declaration order (first declared gets the highest), so the target's registers list the order directly. A short-lived local declared at function scope and used in several blocks is coloured with them. The same name local to one block then takes the lowest free saved register. Read which locals are which from that, then vary scope and order in one search. Rank variants by non-register differences first, then register differences.
seen: main/main/text/text
