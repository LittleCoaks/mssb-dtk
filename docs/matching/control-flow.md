# Control flow

Source shapes for if/else, switch, return, goto and loop code that change the block order, compare tree, jump table or exit block the compiler emits.

## Index
- Target has `bne body; b end` for the second of two early-return tests → one `if (a || b) return;`
- Switch case bodies out of order → write case bodies in the target's jump-table order
- Compare ladder on a state, mode or probe value → switch on that value
- Dense case set expected as a jump table → plain switch with the same dense values
- Function already right sits just under 100 on a jump-table relocation → an earlier function in the unit is missing its switch (objdiff pairs tables by order)
- Early return guard has the wrong polarity → positive if with the body inside, else return
- Arm that falls through comes out last → invert the outer test or swap the arms
- Several exits to one shared epilogue → one exit: goto end, do/while break, or one return variable
- Shared exit reached from many sites → measure the goto against flag and structured forms
- Switch compare tree or jump table has the wrong shape → add or drop empty case labels
- Target repeats a block in each arm → copy the block into each arm
- Identical return blocks merge into one → switch with a case and a default
- MWCC folds equality or range tests the target keeps apart → negated conjunction, or read the field in each compare
- Two-sided range test emitted as two compares → one unsigned subtract
- Ternary gives wrong constant placement or branch form → if/else, or default then override; measure both
- Target selects 0 or K with `li K; cmplwi; bne; li 0`, ours is a branchless `andc` select → enum constants in both arms
- Separate return tests merge or split wrongly → one combined `||` return or separate statements; measure both
- Multi-exit block with no goto → `do { ... break; ... } while (0)`
- Compare operand or sense differs from the target → write the compare form the target shows
- Branch op is inverted (beq vs bne, blt vs bge) → invert the if and check the logic
- Bool from a compare has the wrong idiom → assign a default, then override; test both polarities
- Bool from separate `li 1`/`li 0; b join` leaves tested once with `clrlwi.` → u8 static inline with an if/return per leaf
- Loop exit or loop test differs → move the test, use `while (1)`, or `goto found` after the loop
- Block looks dead or condition looks wrong → resolve every branch target and keep the original form
- Field or call re-tested without reload in the target → flat if/else-if, or re-read the global
- Success path or shared tail in the wrong place → move it to the target's position and goto into it
- Each arm of an if/else branches into a block of the other arm → goto between the two arms
- One arm of an if/else enters the middle of the other arm → `(a && (x = e, TRUE)) || (b && f(&x))`
- Extra unreachable `b` after a switch → empty case above the highest handled label
- Return value already in r3 gets an extra move before the epilogue → return the existing value
- Bitwise compare results expected as values → use `|` instead of `||`
- Ghidra case labels or table rows in the wrong order → take the order from the dispatch
- Counter test reads the register loaded before the subi (`lha rA; subi rB,rA,1; extsh. r0,rA`) → post-decrement `x-- != 0`
- Else path re-tests reused flags and the outer condition → `else if (x != K && outer != K)`
- Return-only loop one blr too long, 4-byte blr symbol after it → the blr is its epilogue: delete the stub
- Compares whose results nothing reads → a static inline that gives the same value on both paths

### Target has `bne body; b end` for the second of two early-return tests → one `if (a || b) return;`
Two separate `if (x == NULL) return;` statements compile to two `beq end`. The combined `if (set == NULL || set->entries == NULL) return;` keeps the shared return block: `beq end` for the first test, `bne body; b end` for the second (applyMorphTrack).

For a loop, check the branch to the increment separately. A plain `continue` after the combined guard gives one `beq next` in minigameCharSelectUpdate (99.93%). A ternary that records the confirmation flag before the `continue` keeps `bne body; b next` (100%). The compiler removes the assignment itself. Several ternaries give the same bytes. The extra jump identifies the block, but cannot identify the original expression.
seen: main/main/model/morph_tracks, game/game/minigame/minigame_framework

### Switch case bodies out of order → write case bodies in the target's jump-table order
MWCC emits switch case bodies in source-text order, not case-value order. The jump table still dispatches by value, so the labels can be reordered. Read the physical order from the table: each `.4byte fn+0xNN` reloc in the unit's data gives one case body's offset. Reordering moved one switch from 58.38% to 94.50% and another from 47% to 91%, with no logic change.
The right order is not fixed. Default first helped one switch, and ascending order helped another. On a sparse two-value switch, case 0 first gave 94.7% and case 1 first gave 74.6%. Dense switches did not change with label order, so measure both orders on a sparse switch.
seen: menus/menus/main_menu/main_menu, game/game/minigame/barrel_batter, game/game/minigame/bobomb_derby, main/main/effects/foot_effect, and 20 more

### Compare ladder on a state, mode or probe value → switch on that value
The target dispatches on the value through a jump table or a binary-search compare tree. An if/else or if/else-if ladder on the same value builds a different tree. Measured: `switch (*state)` on a u8 went from 24.6% to 97.27%, `switch (uiContainerLoadStep)` from 86.21% to 92.26%, and a 0/1/2 mode dispatch from nested if/else at 68.20% to 100%.
When the target has a range, write the range as stacked case labels, such as `case 1:` to `case 9:`. A switch whose case 1 falls into case 2 scored 84.61%, so use fall-through only where the target shows it.
A two-value u8 step read as `cmpwi 1; beq case1; bge exit; cmpwi 0; bge case0; b exit` is `switch (step) { case 0: ... case 1: ... }`; an `if (step != 1) { if (step >= 2) return; ... }` ladder lost the extra `bge`/`b` pair and scored 73.55, the switch 97.4.
Check for a documented status that requires no action. In `MovDecodeThread`, `movie_decodePacket` can return 1 to retry. An explicit `case 1: break;` makes the first comparison test 2. Omitting the case makes it test 3.
seen: main/main/movie/movie, game/game/stadium/sta_c2, main/main/mcard/mcard_scene, game/game/fielding/fielder, main/main/ui/spani_default, main/main/frontend/start_game, and 8 more

### Dense case set expected as a jump table → plain switch with the same dense values
A plain switch over dense enumerators emits the `cmplwi` bound check, `lwzx`, `mtctr` and `bctr` the target shows, with the table in `.data`. atBat_Pitcher went from 0% to 100% `.data` and to 100% overall this way. The same held in stadium_framework.
Do not declare a `jumptable_*` symbol in C. A `.data` section that holds only that symbol needs only the switch.
seen: game/game/pitching/pitcher, game/game/stadium/stadium_framework, debug/debug/test_scenes, menus/menus/challenge/challenge_board

### Early return guard has the wrong polarity → positive if with the body inside, else return
When the target falls into the body, a negated early return gives the wrong branch sense or a separate exit block. `if (emitter == NULL) return;` written as `if (emitter != NULL) { ... } else { return; }` moved fn_3_16CC2C from 97.86 to 98.22. Writing `if (z > lo && z < hi) { action }` took one function from 70.52% to 98.03%. Building inside the if and returning in the else took fn_3_F6504 from 95.10% to 100%.
Positive guards also gave the fused `blelr` or `bgelr` return the target emits. An unreachable `b epilogue` after a conditional branch goes away when the arm is written as `else { return; }`.
Check the reverse case when the target has a branch over an unreachable branch to the epilogue. In fn_800DFDD4, put the header read and the high-nibble reset inside `if (src != NULL)`. Return in the else arm. Keep the sample copy after the conditional. MWCC emits both branches after the reset. An early null return removes them.
seen: game/game/ball/ball_fielder_collision, game/game/fielding/fielder, game/game/stadium/sta_c5, main/main/graphics/gx_perf_overlay, and 6 more

### Arm that falls through comes out last → invert the outer test or swap the arms
The first arm of an if/else sets the block order of everything after it. Measure which arm the target falls into before writing the test. One top-level polarity error moved a function from 0.0% to 32.1%, because every later block shifts. Inverting only the outermost if/else moved running_liveBall_human from 7.9% to 95.55%.
Swapping arms or flipping a test so the target's fall-through arm comes first also helped: 95.43% to 100%, `if (*flag != 0)` first from 3.75% to 99.73%, and `if (dir >= 2)` first from 95.89% to 96.90%. A gate on the whole block scored 95.74%, and a gate on only the angle checks with a skip label scored 100%.
seen: game/game/fielding/fielder, game/game/fielding/fielder_ai, game/game/baserunning/runner, game/game/stadium/sta_c2, and 9 more

### Several exits to one shared epilogue → one exit: goto end, do/while break, or one return variable
Each textual return costs an 8-byte exit block, and the target branches to one epilogue. An if/else-if chain that ends in one `return 1;` moved fn_3_46688 from 93.09% to 96.58%. `ret = N; break;` with one `return ret;` matched the target's single r3 preload, while separate `return N` cases scored lower. Three source forms of the tail `if (bit & 2) return 3; return -1;` all gave the same `beqlr` shape, and the early-return form was the worst.
When several conditions share one exit, `goto end; ... end: return result;` gave the target's branch layout for two functions. A `return width;` in the middle of a `while (1)` left an extra `blr`, and `case 0: goto done;` with `done: return width;` after the loop fixed a 112 B object against 108 B.
seen: game/game/fielding/fielder, menus/menus/challenge/challenge_save_select_ui, main/main/model/model, menus/menus/main_menu/main_menu, and 4 more

### Shared exit reached from many sites → measure the goto against flag and structured forms
Structured forms duplicate or misorder the shared exit block. Across 19 audited sites, 7 structured forms tied or won and 11 lost. skipPush went from 96.95% to 76.56% and ballLoose from 94.95% to 74.57% when structured. A goto out of nested loops scored 92.78%, a flag 89.73%, and an inline helper tail 17.74%, and the flag form also changed the stack frame size (1504 B vs 1492 B).
A goto into the second copy of a block that MWCC does not tail-merge took loadAndAnimateCharacter from 88.88% to 98.52%. If several forms tie, stop: the form did not decide the match (88.57% to 90.00%).
In `MovDecodeThread`, branches at `+0x40`, `+0x1D0` and `+0x418` share cleanup at `+0x448`. The two cancellation jumps to `exitThread` kept the function at 100%. Repeating cleanup at early returns scored 97.02%. An inline wait scored 93.47% and a cancellation flag scored 93.77%.
seen: main/main/movie/movie, game/game/fielding/fielder, game/game/baserunning/runner, game/game/fielding/fielder_ai, game/game/baserunning/play_result_tracking, and 6 more

### Switch compare tree or jump table has the wrong shape → add or drop empty case labels
An empty `case N: break;` changes the compare tree. Empty labels for skipped values force a linear compare chain, while a sparse set (real cases plus the boundary) gives a jump table. Listing every intermediate value turned a jump table into a chain. Cases 0 to 7 with empty breaks for 1, 3, 4 and 0x25 matched a 15-function group.
An extra leaf hurts: the target had 6 as the only label between 5 and 0x25, so an extra `case 7:` cost two functions. Removing it took both from 98.89% to 100%. An empty `case 0x25: break;` at the end of a switch is dropped, so group it with the other no-op labels. Root of a unit switch was wrong without empty `case 4`. A stray empty `case 3:` beside `case 1:` added one compare to the tree; dropping it took difficultyUnlockPopup_updateWindow from 95.62% to 100%.
In `fn_2_978`, keep separate breaks for 2 and 8. Let 3 through 6 take the default. All six reach the same store. Grouping 2 through 6 generates a comparison tree. Check both ten-entry tables after the roster descriptor at `.data+0xC8`. The inlined copy in `fn_2_794` uses `0xD8` and `fn_2_978` uses `0x100`.
In `decideScoutFlagMission`, the compare against 6 marks the end of a range. Group cases 1 through 5 under one `break`. Let 6 and 7 take the default. This emits `cmpwi r0,6`, `bge`, then `b`. Both branches reach the same return. Grouping 6 and 7 instead removes the compare. Case 6 alone emits `beq`.
seen: menus/menus/system/menu_boot, menus/menus/challenge/challenge_board, menus/menus/records/records_screen (former text_5E84C and text_636A4), menus/challenge/challenge_window_ui, menus/challenge/challenge_popups, and 4 more

### Target repeats a block in each arm → copy the block into each arm
MWCC does not tail-merge duplicate blocks. A shared bool for two arms stayed at 67.78%. Copying the release block into each arm gave 73.04%, and nesting each guard around its copy gave 79.23%. Four record-block copies in the target, one per branch, moved from 39.06 to 69.14 with a macro per branch.
The same holds for a call: a shared `configureDisplayCopy()` after an if/else scored 48.73, and writing the call in each branch scored 77.34. Hand-unrolling a 6-iteration loop regressed one function from 36.1% to 24.7%, so apply this to branch arms only. Collapsing identical arms lost points in one function and gained in another, so measure.
A loop that copies the same fields to `table[a]` in one arm and `table[i]` in the other (target: a ctr loop, the `[i]` arm via a strength-reduced pointer, the `[a]` arm rematerialising the base) needs both copies written out; selecting a destination pointer with a ternary or a `port` local first scored 73.55 and 85.16 against 100.
Switch labels work the same way: `case 2: case 0x11: helper(); break;` gives one body, while the target's jump table sends the two labels to two copies. Writing `helper(); break;` under each label took records_updateRankingRowRoot from 63.09 to 93.34.
seen: game/game/fielding/fielder, menus/menus/main_menu/main_menu, main/main/graphics/graphic, main/main/team_management/scout_flag_menu, main/main/frontend/start_game, and 6 more

### Identical return blocks merge into one → switch with a case and a default
`if (x == 1) return 20; return 20;` compiles to one shared block, but the target keeps two. `switch (x) { case 1: return 20; default: return 20; }` kept them apart and lifted a function from 83% to 99%.
seen: game/game/minigame/bobomb_derby

### MWCC folds equality or range tests the target keeps apart → negated conjunction, or read the field in each compare
On consecutive values MWCC merges an equality chain or a range into one compare. `== 5 || == 6` on an s16 local was folded into a range the target does not use; reading the field directly in each compare matched (97.06 to 100). `if (x != a && x != b && x != c) { else-arm } else { shared-arm }` reproduced the target's beq chain.
The `||` form folded values 2..5 and 9..10 into `subi; cmplwi; ble`. Wrapping the same conjunction in `!( )` with the arms swapped gave the unfolded compares and the target's block order (100%). An always-true `else if (!(a == b))` was folded away by every logical form; only `(a == b) ^ 1` kept the target's instructions.
seen: game/game/baserunning/runner, game/game/ball/foul_detection, game/game/pitching/pitcher, game/game/fielding/fielder, menus/menus/challenge/challenge_map_object_states, and 2 more

### Two-sided range test emitted as two compares → one unsigned subtract
When the target has `subi rX, lo; cmplwi r0, n`, the source `x >= lo && x <= hi` gives two compares and two branches. Write `(u32)(x - lo) <= n`, or `(u8)(x - lo) <= n` when the target has `clrlwi` after the `subi`. A stadium floor clamp scored 98.25% as a switch and 99.43% as an if/`||` chain with the subtract form.
seen: game/game/ball/ball_physics, main/main/frontend/character_select, and 1 more

### Ternary gives wrong constant placement or branch form → if/else, or default then override; measure both
Constant stores that sit in different arms need an if/else. `cond ? 5 : 3` cost about 14 points, because the target stores each constant in its own arm. `if (x <= 0) v = 1; else v = 2;` reached 99.87%, above the best ternary at 98.09%. A per-case delta written as a nested ternary scored 71.5%, and a default with `if` overrides scored 95.2%, because the target loads the default into one register and overwrites it.
Ternaries did win in some places. `a < b ? a : b` matched a distance helper (99.17% to 100%), and a clamp written as a ternary scored 98.75% against 81.5% for the if/else-if form. A ternary with a branch sense reversed against the asm scored 77.88%, and the if/else with the asm's compare order gave 79.06%. Measure both polarities.
A float clamp `t = t > 1.f ? 1.f : (t < -1.f ? -1.f : t);` matched hwLowPassFrqToCoef (94.26 to 100), where the if/else-if form clamped in place. The sign is a result register apart from `t` (`lfs f3, 1.0; fcmpo f0, f3`, then `fmr f3, f0` on the in-range path) and a 16-byte larger frame, because the separate temporary gets its own stack slot.
seen: game/game/fielding/fielder, main/main/system/sub, game/game/minigame/chain_chomp_sprint, game/game/stadium/sta_c1, and 7 more

### Target selects 0 or K with `li K; cmplwi; bne; li 0`, ours is a branchless `andc` select → enum constants in both arms
MWCC turns an int ternary with a 0 arm into `subfic/nor/srawi/andc` (or `neg/or/srawi/andc`), also from an if/else or a two-return inline after constant propagation, and the original compiler did the same in toy_field_hud and fielder. The select needs the 0 arm to be an int-typed constant (`COND_has_const` in gen_COND, PrimeDecomp/mwcc-tools `gc2/src/backend/InstrSelection.c`). Enum constants keep their enum type, so `p->kind == 1 ? ROW_A : ROW_B` gives `li 10; cmplwi; bne; li 0` in a temporary, recomputed at each use. One enum arm with one int arm converts both to int and selects again.
`row = 10; if (kind == 1) row = 0;` gives the same branch but in a local. MWCC numbers locals before all code-generation temporaries and colours in reverse number order, so the local is coloured last and can take a higher register. piranhaPanic_updateBombExplosion went from 97.33 to 100 only with the enum ternary.

Try enum constants when the two results are consecutive integers. In charge_effects, the integer values 0x17 and 0x18 produced a count-leading-zeros sequence. Use both enum constants in the same conditional expression. Put the nonzero slot first. MWCC loads 0x18, branches on equality and loads 0x17 on the other path. The shared getChargeEffectId helper matches the inline release in chargeEffect_stopAll and the last argument in applyChargeAnimationEffect. Check all callers.
seen: game/game/minigame/minigame_effects

### Separate return tests merge or split wrongly → one combined `||` return or separate statements; measure both
Two sequential `if (A == -1) return 0;` tests gave 16 B over the target. One combined `if (A || B) return N;` reached 100%. Three groupings of the same size scored 94.18%, 99.86% and 99.67%. Splitting `loc < 0 || loc > 3` into two returns matched a target with two direct branches (98.97% to 99.82%), but the split was worse at another site.
Three guard tests merged into one `if (a || b || c) return;` added an extra branch, and three separate statements reached 100%. A target that re-tests a condition right after an if block needs two top-level ifs, not an if/else. A `b exit` after a not-taken branch is the target's own shape, and `if (x != 0) { ... } else { return; }` reproduces it.
seen: game/game/fielding/fielder, game/game/pitching/pitcher, game/game/stadium/sta_c1, and 2 more

### Multi-exit block with no goto → `do { ... break; ... } while (0)`
Emitting `li; b` after each success and sharing one exit gave 97.26% to 100% with no goto. `do { ... break; } while (0)` compiled byte-identical to `goto end` in one file. On `waitingForPitch_checkForPickoffs`, the break form scored 98.26, if/else 95.51 and the structured forms 97.77 and 97.25. On `pitchInAirFunction`, break scored 99.84 and flag 99.50.
`break` leaves only the innermost loop. When the exits sit in nested `for` loops, use a goto.
In voiceAllocateFind the target ends both arms of an if/else with its own limit test that skips the next block. A `break` in each arm, with the arms and the block in one `do { } while (0)`, matched; `goto` ties. One test after the arms lost: a ternary condition 98.30, `||` with comma assignments 99.23, a flag local 98.30, a static inline returning the test 98.30, a limit local 94.47 to 97.06.
In checkCollision, the stadium hit and the static-box test share one return at function +0x134. An early return scored 96.51% and an if (!ret) guard scored 91.09%. The single-pass loop with break and the goto both scored 100%. Use the loop.
seen: game/game/ball/collision_primitives, main/Musyx/synthvoice, game/game/fielding/fielder_ai, game/pitching/pitcher, game/game/baserunning/runner, menus/menus/loadFielderActors (thirteen-small pass), and 1 more

### Compare operand or sense differs from the target → write the compare form the target shows
The source form picks the compare and branch the compiler emits. `chompStateTimer <= 1` moved a chomp function from 66.08% to 100%. In the same runner unit, the target's `cmplwi 1; bgt` where ours had `cmplwi 2; bge` means the source should read `<= 1`. `x >= c` gives `cror` plus `bne`, while `!(x < c)` gives a single `blt`. A float test written `!(x <= 0.0f)` gave the target's `cror`. Negated `!(frame <= hi)` gave `cror` and `bne` where the target had `ble` and `b`, so the plain form stayed.
Compare pairs written less-than first gave a register order the target does not have. Writing each pair greater-than first matched (87.50% to 98.71%). Swapping `cmpw` operands changed the operand order in one function.
seen: game/game/minigame/chain_chomp_sprint, main/main/effects/dust_window_effect, text/text_draw_conditional, game/game/fielding/fielder, and 4 more

### Branch op is inverted (beq vs bne, blt vs bge) → invert the if and check the logic
Inverting `if (x != 0) {A} else {B}` to the target's sense fixed the block order (texTest_setupTevStages: 91.76% to 95.62%). In one function the wrong sense was a real logic bug, so a branch-op mismatch can mean a wrong condition, not only a wrong layout. The target's `x < 1` as `cmpwi r3,0; bgt` means the source is `x <= 0`, and swapping the if/else bodies matched two other functions.
seen: debug/debug/test_scenes, game/game/minigame/bobomb_derby, game/game/stadium/sta_c5, and 2 more

### Bool from a compare has the wrong idiom → assign a default, then override; test both polarities
The target's branch idiom is `li 0; cmplwi; bne; li 1`. A ternary or if/else between two literals gave the branchless `subfic; cntlzw; srwi` instead. On calculateBobble, `modeFlag = 1; if (a != b) modeFlag = 0;` gave 99.90% and `modeFlag = 0; if (a == b) modeFlag = 1;` gave 99.92%, which matched. `x = A || B;` compiled branchless, while `x = 0; if (A || B) x = 1;` matched.
A zero test that the target materialises with `cntlzw` kept that form when the predicate returned `condition ? TRUE : FALSE` and the field was read at each caller.
seen: game/game/fielding/fielder, game/game/fielding/fielder_ai, and 1 more

### Bool from separate `li 1`/`li 0; b join` leaves tested once with `clrlwi.` → u8 static inline with an if/return per leaf
Each return of a u8 static inline becomes its own `li; b join`, and the caller's `if` tests the joined byte with `clrlwi.`. `return x != 0;` gives `neg; or; srwi` instead, and `&&`/`||` value forms or ternaries share leaves. A condition the target tests twice in a row (the second copy dead) was written twice; nothing else produced the second compare (92.34 single if/else, 99.72 with both tests).
seen: main/main/team_management/team_management_load

### Loop exit or loop test differs → move the test, use `while (1)`, or `goto found` after the loop
A break test inside its if was one branch off. Moving the test outside the if matched the target's jump to the count check (98.39% to 100%). An outer scan as `while (1) { if (type == 3) break; ... }` scored 91.51%, a `for` with the same test 81.8%, and a goto loop 62.9%.
An extra re-test after a loop that already exited on the same condition is not in the target: `goto found` in place of it took 98.99% to 99.87%. A lookup in the `while` condition beat a body `break` (55.9 to 98.2). A callback list walk came out rotated with `for` or rotated `while`, and `while (1) { link = node->link; if (link == 0) break; ... }` matched (92.90% to 99.26%).
`if (frame >= endF) continue;` gave the target's `cror; beq`, while `frame < endF` gave `bge` (98.22% to 99.26%). In a do-while, `else { continue; }` goes to the condition, so put the pointer advance in the condition to keep one shared tail.
seen: game/game/fielding/fielder, main/Unknown/File_0x80034e20, main/main/effects/dust, game/game/minigame/minigame_framework, and 3 more

### Block looks dead or condition looks wrong → resolve every branch target and keep the original form
A block that looks dead can be a live guard. Two forward `beq`s skipped 212 bytes of body. Writing the guard as `if (ballState != HIT && ballState != LOOSE)` took a function from 91.92% to 98.97%. Resolve each forward branch destination before you call a block dead.
Some odd conditions are in the target. SelectBetterFielder emits both `bgt` and `blt` on one register for the original `else if`, so the predicate can never hold. Writing it as the target branches matched. A weight applied twice in one function matched too, and a fix to either breaks the match.
A dead test on a cached local folds away. Re-reading the global expression (`if (globalArray[idx] != 0) { return; }`) survives to the object.
seen: game/game/fielding/fielder, game/game/fielding/fielder_ai, menus/menus/captain_select/captain_select, and 2 more

### Field or call re-tested without reload in the target → flat if/else-if, or re-read the global
Where the target re-tests a field with no reload (`cmplwi r3,0; bne`), nested if/else or a fresh reload gave spurious DELETE, REPLACE and INSERT rows. Flattening the first two arms moved fn_3_40D88 from 95.36% to 100%. Nested ifs where the target has an else-if chain scored 81.37%, plain `else if` 97.20%, and `else if` with explicit guards on the last arms 99.07%.
Calls in one condition hoist badly. `mapActor_isTalking(0) == 1 && mapActor_getNearbyHost(0) == idx` matched only after both values were read into locals inside the `if`.
seen: game/game/fielding/fielder, game/game/baserunning/runner, menus/menus/challenge/challenge_map_actors, and 1 more

### Success path or shared tail in the wrong place → move it to the target's position and goto into it
The last textual block falls into the epilogue. Moving the success body behind `goto found;`, after `return 0;`, made `return 1;` last and took clamberCheckCatch from 91.01% to 97.30%. Put the success path last when the target does.
A shared tail with two entry points needs one physical copy before the cascade, with a goto to the cascade. A goto into the tail made MWCC emit it after the cascade (83.61%), and the copy before the cascade reached 98.41%. Statement order also sets block layout.
seen: game/game/fielding/fielder

### Each arm of an if/else branches into a block of the other arm → goto between the two arms
gameSettingsLeftRightPressed: the left arm jumps to the right arm's increment block when value is 2 or 4, and the right arm jumps back to the left arm's decrement block. Each block exists once. A labelled block in each arm with `goto` into the other reached 100. A direction-flip flag in front of one shared if/else scored 68.03, and a copy of each block in both arms 66.59.
Allowed by the goto rule in `docs/agents/match.md` (accepted by the maintainer, 2026-12-10): it is the target's own block layout, and behaviour is identical. Measure and log the structured forms first.
seen: main/main/frontend/game_settings_values

### One arm of an if/else enters the middle of the other arm → `(a && (x = e, TRUE)) || (b && f(&x))`
In _GetInputValue two sources set the same local and share one block, and a third path skips to the else. MWCC threads a constant at the end of an `&&` chain straight to the block, so one `||` condition gives the goto layout: `if ((a && (x = e, TRUE)) || (b && load(&x))) shared; else other;`, where `load` is a static inline that ends in `return TRUE`.
This scored 100, the same as `goto`. A flag local scored 91.51, testing `a` again inside the block 87.69, a ternary condition 91.58, a copy of the block in both arms 69.07, and `continue` after the else block 23.26. Assign inside the first compare (`(c = y) == K || c == L`): a comma (`c = y, c == K || c == L`) materialises the test and lost 3 points.
seen: main/Musyx/snd_midictrl

### Extra unreachable `b` after a switch → empty case above the highest handled label
The target has an unreachable `b` after a switch dispatch. `default: break;` left it unchanged in two functions. Adding an empty `case 3: break;` after the highest handled case took one function to 100, after about 30 variants of the 0/1 bodies.
seen: debug/debug/stadium_viewer/stadium_viewer, menus/menus/stadium_select/stadium_select_ui, and 1 more

### Return value already in r3 gets an extra move before the epilogue → return the existing value
When a function returns a pointer that is already in r3, the target gives an lr-first epilogue with no extra code (99.73% to 100%). `return src` or `return NULL` adds an `mr` or `li`.
When `perpDistSq < 0` the target branches straight to the epilogue and leaves r3 untouched. A function with no return on that path reached 98.41%. An explicit early `return 0.0f;` gave 99.80% in the same function before its later fixes, so test both shapes.
seen: debug/debug/character_viewer, game/game/fielding/fielder

### Bitwise compare results expected as values → use `|` instead of `||`
`||` short-circuits and compiles to one branch per term. `|` evaluates both operands as values. An if/else-if chain with `||` scored 79.02% in getStadiumHazardTriangles. Rewriting the tests as `(x == 11) | (x == 12)` and `(a >= K) | (x == 11) | (x == 12)` reached 100% with no other change. Check the range-fold cases first.
seen: game/game/stadium/stadium_framework

### Ghidra case labels or table rows in the wrong order → take the order from the dispatch
Ghidra's names for case labels are not their values. Copying the Ghidra order gave about 25% on one enum switch. Deriving values from the raw dispatch and state-transition compares gave 67.29%. On the batter AI 0x1ADC rows, the target reads the rows the other way from Ghidra. Inverting the condition moved 97.57% to 100%.
Check every value that came only from Ghidra's pseudo-enum names.
seen: game/game/minigame/wall_ball, game/batting/batter_ai

### Counter test reads the register loaded before the subi (`lha rA; subi rB,rA,1; extsh. r0,rA`) → post-decrement `x-- != 0`
The record-form extend tests the old value, so the source is `if (t-- != 0)` (or `== 0`), not `--t`. A `--t` draft scored 99.25 with only the registers off, and it also ran one frame early; the post-decrement gave 100. Check the tested register before calling it a register swap.
seen: menus/menus/challenge/challenge_map_warp

### Else path re-tests reused flags and the outer condition → `else if (x != K && outer != K)`
Inside `if (a != K) { ... }`, the target's `x == K` test branches with `bne L`, and L starts with `beq end` on the same cr0, then re-tests `a` before the else body. The source is `if (x == K) A; else if (x != K && a != K) B;`, a redundant but harmless re-test. A plain else scored 98.33, the re-test 99.48. A `cmpwi` on the `lbz` byte needed `(int)` on both compares of x (99.71); casting only one broke the flag reuse (99.09 to 99.32).
seen: main/main/frontend/game_settings_init

### Function already right sits just under 100 on a jump-table relocation → an earlier function in the unit is missing its switch (objdiff pairs tables by order)
objdiff pairs a unit's jump tables in order, so one function written as an if-chain where the target has a switch shifts every later pairing. In text_60F7C, records_updateRankingCoin sat at 99.81 on its table relocation and reached 100 once records_updateRankingGrade above it got its switch.
seen: menus text_60F7C

### Return-only loop one blr too long, 4-byte blr symbol after it → the blr is its epilogue: delete the stub
MWCC puts an unreachable `blr` after a `for (;;)` loop whose only exits are `return`s inside it. dtk split that byte off as its own 4-byte function, so the draft carried an empty stub for it and came out 4 bytes long per function (objdiff "extra trailing blr", 97-98%). Deleting the three stubs and adding 4 to each function's size in symbols.txt took menuMessage_countGlyphs, fn_2_513E8 and menuMessage_getStringWidth to 100% and the Matching link to `4 files OK`. First check that nothing references the stub symbol.
Also check a loop with a preheader after the normal return. In menus.rel,
the branch at 0x4A060 jumps back to 0x49FCC. The compiler still emits a final
`blr` at 0x4A064. Check direct branches and REL relocations before removing a
stub. Compare the compiled bytes to the two adjacent retail ranges.
For `glyphStrInsert`, all 0xEC bytes match. The next function starts at 0x4A068.
seen: menus challenge/challenge_message, menus/menus/challenge/challenge_common

### Compares whose results nothing reads → a static inline that gives the same value on both paths
DrawSprite's target compares the first vertex colour (`cmplwi`) and the quad's corners against 0.0f (reloaded for each corner), then never branches on or stores the results. A plain test, an empty `if`, a dead flag store, an empty inline call and `do { } while (0)` with breaks are all deleted. An inline whose two paths return or assign the same live variable keeps the compares and drops the branches: `count = check(count, v)`, returning `count` either way. A `for` loop over the vertices kept the compares but loaded 0.0f once.
seen: main/main/graphics/sprt
