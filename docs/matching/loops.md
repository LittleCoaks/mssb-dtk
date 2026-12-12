# Loops

Loop shape problems: unrolling, rolled loops, counter types, pointer walks, and loop guards that the target keeps or drops.

## Index
- A projected distance misses the next frame → check when the velocity changes
- Hand-written copies or unrolled statements score below the target's unrolled loop → write one plain `for` loop over the range
- Target keeps a rolled loop that ours unrolls or folds → write `do { } while (++i < N)`, or `i = N; do { } while (i-- != 0)`
- Walking pointer gives the wrong register order or addressing → index the array with the counter, and measure both
- Vestigial guard `li r0,0; cmpwi; bge` is missing before an unrolled loop → declare the counter `s32`, and measure `int`
- Loop result changes with counter width → measure u8, u16, s8, s32, int and u32 on each loop
- Pointer that advances with the index drifts or gets the wrong order → put the increment in the `for` header, and match the order
- Loop is mtctr/bdnz in ours but compare-and-branch in the target, or the reverse → add `if (i == N) i = N;` in the body, or write the true trip count
- Target walks with lbzu or lhzu, ours does not → write `*++p`, or put the increment in the loop test
- Nested loops do not match → nest with the inner loop unrolled, or write the inner body longhand; measure a flat loop too
- Short table walked by hand (2 to 4 entries) → write a `for` loop over the table; MWCC unrolls it
- Loop setup has an extra `mr` or `addi r0` copy the target lacks → index the array, or use an integer index
- Loop of 13 entries with 12 unrolled groups and one bdnz step in the target → write 12 unrolled groups and one extra step
- Target tests at the top of the loop, or enters it through `b test` → `for (;;)` with an early break, or `while`; measure both
- Loop runs once, or its counter is 0 on entry → write the body once, with no back edge
- Loop reloads a struct field or bound on each pass → read it once into locals before the loop, or keep the per-pass read; measure both
- Variable-count copy loop gets the wrong unroll form → chain the initialisers, `offset = k = 0; for (; k < count; k++)`
- Loop unrolls 8x where the target unrolls 4x or 2x → count down with `c > 0; c--`, or use `while (count-- != 0)`
- Early-exit loop has the wrong mtctr value, or copies that end `li rResult, N; b end` → `while` form for mtctr, `for` with break for copies
- Target repeats an identical compare, or never exits → keep the dead loop or tautological test in the source; do not add an exit
- List walk emits an extra `b` and a duplicated `lwz` → do/while from the head sentinel, or `while (1)` with a break
- Target sets the loop count or a sum before a load or loop → compute that value first in the source
- Loop index scales a stride and becomes a running accumulator → declare the index `u16`
- ctr loop matches except its base displacement, or a field is stored then reloaded → change the index offset, or write the fixed-trip loop over both elements
- Byte loop over a struct member walks its own pointer, target uses `lbz off(rRow)` with off = member offset → index off the row pointer
- Loop pointer set up as `addi r0, base, N; mr rX, r0` → index a local pointer built with integer arithmetic

### Hand-written copies or unrolled statements score below the target's unrolled loop → write one plain `for` loop over the range
Three hand-written per-outfielder blocks went from 88.44 to 98.43 as a `for` loop over `g_Fielders`. MWCC unrolls a plain loop the way the target does, and the unroller picks the register assignment. Hand-written scans (18 by 3, 9 by 6 chemistry block, 13-slot loops) also lost to one loop. Turning off `opt_unroll_loops` did not stop variable-count loops from unrolling, so the source shape decides. In File_0x8000ef1c, direct indexing of four points beat a `for` loop (40.88 against 35.58), so test both for small counts. A dead counter stepping by the unroll factor minus one (`addi r4, r4, 8` next to `mtctr 6` over 54 bytes) shows the compiler unrolled the loop. In SetMenuNumber a hand-unrolled 6 x 9 `*++p` scan scored 98.01, and `for (i = 0; i < 54; i++)` with a break gave the counter (100 after the declaration order was fixed). In rep_0730 a nested loop hand-unrolled into eight 0x18-byte record clears per pass (`j < 0x6C`) scored 92.77; the true trip count `j < 0x360` with one record per pass gave the target's 8x unroll and guard (99.08), and an explicit record pointer local instead of a static inline clear helper, declared before the counters, gave 100.
seen: game/game/fielding/fielder, game/game/baserunning/runner, game/game/batting/batter, main/Unknown/File_0x8006236c, and 13 more

### Target keeps a rolled loop that ours unrolls or folds → write `do { } while (++i < N)`, or `i = N; do { } while (i-- != 0)`
The target has a compare-and-branch loop with no mtctr. A `for` with a constant count was unrolled, and the do/while form kept it rolled (ball_visuals 20.49 to 93.09; chain_chomp_sprint 90.6 to 96.1). The post-decrement form matched cmpwi/subi/bne shapes in several functions. A pre-test `i = 2; while (i-- != 0)` won in charge_effects (94.34 to 98.68) where the setup follows a call, so measure both. A do/while changes behaviour when the count can be zero, so keep `for` in that case.
seen: game/game/ball/ball_visuals, game/game/batting/charge_effects, game/game/minigame/chain_chomp_sprint, game/game/minigame/bobomb_derby, and 9 more

### Walking pointer gives the wrong register order or addressing → index the array with the counter, and measure both
Indexed arrays won in fielder (g_Fielders[i] gained 0.30; a hoisted incrementing pointer cost 2.3), sta_c2 (a walk was catastrophic), sprt (98.16 against 90.79), File_0x8004c9fc (96.42 against 95.78), and File_0x80033f64 (99.72 against 96.78). The pointer form won in minigame_fielder_anim (out pointer 99.66 against 98.27 for the index) and in a straight-line scan over consecutive indices (+8.5 and +3.1). A per-index record address beat a walking pointer in fn_800145F8 (99.70 against 77.7). In nested team/player loops, `row = &inMemRoster[team][player]` at the top of the inner loop gave the target's `mr rRow, rTeamBase` and register order, where `row = inMemRoster[team]` with `row++` did not (98.20 to 99.72).
seen: game/game/fielding/fielder, game/game/stadium/sta_c2, main/Unknown/sprt, main/Unknown/File_0x8004c9fc, and 6 more

### Vestigial guard `li r0,0; cmpwi; bge` is missing before an unrolled loop → declare the counter `s32`, and measure `int`
An `s32` counter keeps the guard, and `int` drops it with no other change (setDefaultInMemBall 83.2 to 85.5; resetInMemFielders 91.46 to 94.02; fn_3_2E41C 82.22 to 91.93). Switching the fixed-trip store loops in versus_screens to `s32` fixed about seven functions in one sweep. The reverse held in spani_default (fn_800362F0 94.83 to 100 with `int`), and int and s32 tied in an inner loop of estimateWhereBallWillHitWall. Named integer trip counts keep the guard; an `ARRAY_COUNT` with a cast removed it. A guard that tests the induction register itself comes from an earlier loop on that same variable.
In wallBallInitializeValues the guard on a partially unrolled 100-byte clear (`cmpwi rZero,100`, testing the CSE'd zero) came back with `s32 i`, and only scored up once the loop wrote through the real struct member (`g_Minigame.coinState[i]`) instead of a byte-offset macro (96.08 to 97.94).
When the guard's `li r0,0` also feeds zero stores just before the loop and ours emits a second `li r0,0`, move the loop into a static inline helper with its own `s32` counter: fn_80053FE8 went 99.13 to 100 (a second counter in the caller gave 99.13; the same counter as the later loop gave 98.58).
seen: main/Unknown/File_0x800531d0, main/Unknown/File_0x800dfdd4, game/game/ball/ball_physics, game/game/match_setup/versus_screens, game/game/fielding/fielder, menus/menus/rep_0788, game/game/minigame/wall_ball and 8 more

### Loop result changes with counter width → measure u8, u16, s8, s32, int and u32 on each loop
Width sets the compare opcode and whether MWCC unrolls. barrel_batter: s32 96.21, u8 and u16 86.65, s8 and s16 89.75, u32 76.06. loadDKJungle: u8 kept the loop rolled and u32 unrolled it (79.96 to 82.53). A u32 do-while matched a rolled loop and reached 100 (File_0x8006c100). In File_0x8000a0ac, `int k` gave the target's strength reduction and `s32` or `long` did not. Narrowing a plant-count loop to u8 gave 75.00 to 84.08 (sta_c3). Width does not give one answer, so measure per loop.
seen: game/game/stadium/sta_c5, game/game/minigame/barrel_batter, main/Unknown/File_0x8006c100, game/game/stadium/sta_c3, and 4 more

### Pointer that advances with the index drifts or gets the wrong order → put the increment in the `for` header, and match the order
`for (i = 0; i < 9; i++, fielder++)` keeps the pointer in step when `continue` runs; an increment at the end of the body would desync. `for (i = 0; i < 4; i++, runner++)` reached 100 (running_initLiveBallWithoutContact), and a copy loop went 69.4 to 83.0. The order of two increments changes the output: `i--, runner--` and `runner--, i--` compile differently, and in a nested loop `j++, n++` matched while `n++` in the body scored 96.05 (three of six orders gave 100).
seen: game/game/baserunning/runner, game/game/fielding/fielder, game/game/stadium/sta_c2, main/Unknown/File_0x80021ac8, and 1 more

### Loop is mtctr/bdnz in ours but compare-and-branch in the target, or the reverse → add `if (i == N) i = N;` in the body, or write the true trip count
A deliberate `if (i == 45) { i = 45; }` stops MWCC from converting a search loop to mtctr, and removing it gave mtctr. A loop with a visible outer count of 4 that MWCC fully unrolled matched the target's split once the real total of 40 was written (+21 points). Back-compute the count as ctr times the unroll factor, counting only slots that do work. The unroll factor in the target reflects the size of the original body, which is diagnosis only. When the target compares a counter that ours decrements through ctr, index the arrays by the counter in `while (i-- != 0)` (File_0x80048c14, 88.41 to 100).
seen: game/game/match_setup/versus_screens, game/game/fielding/fielder, debug/debug/rep_7730, game/game/ball/ball_physics, and 1 more

### Target walks with lbzu or lhzu, ours does not → write `*++p`, or put the increment in the loop test
The addressing mode of each loop decides the source form. `*++p` gave lbzu (79.42 against 75.38 for the `p++` form). `while (pairs[++i][0] != END)` removed the lhzu post-index walk that stayed at 90.8 to 92.3 (98.37). An addi-incremented pointer in the target means a pointer walk, and lbzx means an index. Post-incremented s16 pointer walks gained about 4 and 1 points in fn_80024FA4.
seen: main/Unknown/File_0x8001fc4c, pitcher_fire_effect, main/Unknown/File_0x8006236c, captainSelect_handleCursor, and 1 more

### Nested loops do not match → nest with the inner loop unrolled, or write the inner body longhand; measure a flat loop too
Nested captain loops of 5 by 3 with the inner loop unrolled went 72.23 to 100 (text_4B1AC). A flat 15-check body unrolled differently. A nested 9 by 6 alloc loop scored below one 54-iteration loop (fn_2_477C0). Nested 4 by 4 loops stayed rolled under every counter form; writing the 16 pixels out gave 49 to 93.5 (fn_800E1708). Where the target's inner region has no bdnz, the inner body is straight-line code (fn_2_A288, 66.71 to 72.53).
seen: menus/menus/text_4B1AC, menus/menus/text_0323C, main/Unknown/File_0x800dfdd4, main/Unknown/model

### Short table walked by hand (2 to 4 entries) → write a `for` loop over the table; MWCC unrolls it
`for (p = 0; p < 4; p++) if (cursorPos[p] == j && ...) { claim = p + 1; break; }` matched where the hand-unrolled chain did not (File_0x8004c9fc). `for (i = 1; i < 4; i++)` over base_MoundCoordinates gave bdnz with no hoisted pointer (97.64 to 99.50), and reading the entries directly with lfsx reached 99.99. A one-entry list walked as a one-iteration loop gave the target's fmr shape (97.42 to 97.89). fn_2_1A88 went from 41 to 100 as two loops with `ports[n++]`.
seen: game/game/fielding/fielder, main/Unknown/File_0x8004c9fc, main/Unknown/File_0x800639bc, menus (fn_2_1A88)

### Loop setup has an extra `mr` or `addi r0` copy the target lacks → index the array, or use an integer index
A user walking pointer left a phantom `mr rHome, r0` in about 40 variants of a copy loop. An integer index, `dst[i] = src[i]`, let MWCC build both pointers, and it matched at once (initTextRendering). Deleting a walking pointer and indexing the array removed an offset cascade of 4 (text_draw_conditional). Two strength-reduced pointers for one byte access got separate induction registers; writing both through the struct put them on one pointer (97.21 to 98.89).
seen: text/text_init, text/text_draw_conditional, game/game/minigame/minigame_fielder_anim, game/game/fielding/fielder

### Loop of 13 entries with 12 unrolled groups and one bdnz step in the target → write 12 unrolled groups and one extra step
A fully looped version of the 13-entry pool loop gave 72.58. Four unrolled groups in a 4-iteration loop gave 92.64. A flat 13-trip loop stays `mtctr 13` and rolled. `for (attr = GX_VA_POS; attr <= GX_VA_TEX7; attr++, shift += 2)` over the enum range let MWCC unroll 6x (69.27 to 96.78). For the target's `mtctr 2` with six copies and a peeled 13th step, `shift = 2` in the `for` initialiser fixed a `li` order.
seen: main/Unknown/File_0x8001f228, main/Unknown/File_0x80018270, game/game/stadium/sta_c5, main/Unknown/File_0x8003a688

### Target tests at the top of the loop, or enters it through `b test` → `for (;;)` with an early break, or `while`; measure both
Both step loops written as `for (;;) { if (cond) break; ... }` went from 85.84 to 96.11 (fn_8001B35C). A loop the target enters through `b test` gained 12 points and 1.5 points from the while or for form (debug REL rep_0610). The loop keyword alone moved one function from 99.46 to 99.90 (`while (TRUE)` against `for (;;)`, rep_00B0). A do-while matched a binding search with no pre-check (File_0x80024fa4), where the pre-checked form was worse.
seen: main/Unknown/model, main/Unknown/File_0x80024fa4, debug/debug/rep_0610, debug/debug/rep_00B0

### Loop runs once, or its counter is 0 on entry → write the body once, with no back edge
The bone-search loops in the target run once. The counter is 0 on entry, so the back edge never runs, and one block with the inner walk matched. In debug rep_0610, a one-player loop `for (k = 0; k < 1; k++)` explained constants held in callee-saved FPRs; hoisting them out of that loop took one function from 92.5 to 97.3.
seen: main/Unknown/File_0x80013680, main/Unknown/File_0x800127f8, debug/debug/rep_0610

### Loop reloads a struct field or bound on each pass → read it once into locals before the loop, or keep the per-pass read; measure both
In fielder, `->pos.x` and `->pos.z` reloaded on every pass, and two float locals read once before the loop matched. Caching a loop bound in rep_1028 regressed from 98.41 to 73.49, and the per-iteration read matched. A bound written inline in the condition, `i < (cond ? 1 : 0x14)`, stopped a full unroll that a `count` local caused (m_sound, 0.00 to 99.55).
seen: game/game/fielding/fielder, menus/menus/rep_1028, game/game/sound/m_sound

### Variable-count copy loop gets the wrong unroll form → chain the initialisers, `offset = k = 0; for (; k < count; k++)`
`offset = 0;` as a separate statement unrolled with `cmpwi n,8; subi`. The target's `srwi.`/`mtctr`/`andi.` form, with both pointers carried into the remainder, came from the chained form (minigameCharLoadQueueUpdate 87.5 to 96.9). `for (idx = j = 0; ...)` did the same for minigames_setupChallengeRoster (93.8 to 97.0). Counting down on the length variable, `for (; len >= pos; len--)`, moved the copy loop's preheader out of line as in the target.
seen: minigame_framework, low-match game REL pass (rebaseStadiumPointerTable), menus/menus/rep_08E8

### Loop unrolls 8x where the target unrolls 4x or 2x → count down with `c > 0; c--`, or use `while (count-- != 0)`
A count-up lerp loop unrolled 8x and added 480 bytes. `for (c = comps; c > 0; c--)` gave the target's 4x and 2x. In a byte-append loop, `while (count-- != 0)` gave the target's 4x `srwi.`/`andi.` unroll, and `i < count` gave 8x. A global index such as `arr[0x473 + n++]` gives `add` and `stb` with a displacement. For the s8 blend the target uses 4x and the s16 blend 2x, and our build gave 8x for both. This is still open.
seen: main/Unknown/File_0x80024d2c, main/Unknown/File_0x80024fa4, unit not recorded (byte-append loop)

### Early-exit loop has the wrong mtctr value, or copies that end `li rResult, N; b end` → `while` form for mtctr, `for` with break for copies
`for (i = 0; i < N; i += step) { ...; if (cond) break; }` gave mtctr = trip/5 with five unrolled bodies. `while (i < N) { ...; if (cond) { i += step; } else break; }` gave mtctr = trip, which matched a target with mtctr 30. A hand-written scan with the same test repeated and `li; b end` copies matched `for (i = 0; i < 4; i++) { if (...) { result = i; break; } }` (setRunnerChasingAfter 77.33 to 99.27). A do/while that the target runs with mtctr/bdnz needed `for`.
seen: game/game/ball/ball_physics, game/game/fielding/fielder_ai

### Target repeats an identical compare, or never exits → keep the dead loop or tautological test in the source; do not add an exit
Five identical `blt` instructions in the target matched after adding a dead `for (j = 0; j < 5; j++) if (...) break;` loop before the outer break (96.85 to 100). The dead loop is a shape clue, not a real loop in the original. A condition such as `taken[...] || c[8] == c[8]` folds only after register allocation and keeps the target's saved registers. Treat an apparent infinite loop in the target as real.
seen: game/game/baserunning/runner, menus/menus/text_0323C

### List walk emits an extra `b` and a duplicated `lwz` → do/while from the head sentinel, or `while (1)` with a break
The walk starts at the head sentinel and loops with do/while until the priority test ends it (88.10 to 92.90). An unrotated walk gave the target's shape with `while (1) { x = ...; if (!x) break; }`, where `while ((x = ...) != 0)` produces the rotated form (someGFXRenderingFn 92.9 to 99.3).
seen: main/Unknown/File_0x800b0a14, twelve-small-DOL-files pass (someGFXRenderingFn)

### Target sets the loop count or a sum before a load or loop → compute that value first in the source
The target sets CTR before it loads the write pointer, so the original computed the repetition count first. Matching that order moved DecompressDiskData from 91.64 to 95.00. `outsNeeded = storedOuts + 2` matched, because MWCC did not hoist `outsBefore + 2` out of the fielder loop.
seen: main/Unknown/File_0x800a64e0, chunk 2 units (fielder loop)

### Loop index scales a stride and becomes a running accumulator → declare the index `u16`
With an `s32` index, `j * 0x90` became a running `+= 0x90`. The target recomputes `(u16)j * 0x90` on each pass (clrlwi and mulli), and a `u16 j` reproduced it.
seen: debug/debug/rep_7730

### ctr loop matches except its base displacement, or a field is stored then reloaded → change the index offset, or write the fixed-trip loop over both elements
`for (i = 9; i >= 1; i--)` with `[i+3] = [i+2]` gave the target's base 0x6c, and `for (i = 12; i > 3; i--)` with `[i] = [i-1]` gave 0x84. Hand-unrolling scored 43. Exact bounds count: `i >= 2` with an explicit trailing store scored 100, and `i >= 1` scored 97.4. The reload of the next iteration's load came from `for (i = 0; i < 2; i++)` over `[13+i]` and `[1+i]` (warioWaluStarHit 86.1 to 99.03).
seen: game/game/ball/ball_physics

### Byte loop over a struct member walks its own pointer, target uses `lbz off(rRow)` with off = member offset → index off the row pointer
The target's unrolled loop over a 54-byte member at row+0x3B reads `lbz 0x3b(r4)` / `0x3c(r4)` with `mr r4, rRow` before the loop. A `u8 *chem = (u8 *)&row->chemistry` local gave `0x0(r3)` displacements (94.93). `((u8 *)row + sizeof(StatTable))[k]` matched (98.20, then 100 with other fixes). `((u8 *)&row->chemistry)[k]`, `(&row->chemistry.first)[k]` and `((u8 *)row)[sizeof(StatTable) + k]` (unsigned index) all fell to 89.
seen: main/Unknown/File_0x8004207c

### Loop pointer set up as `addi r0, base, N; mr rX, r0` → index a local pointer built with integer arithmetic
`bones = (ActorBone*)((u32)layout + sizeof(ActorLayout));` with `bones[i].field` gave the extra copy (LoadActorLayout, 98.02 to 100). The same cast with a walking pointer, or `bones = layout->bones` with `bones[i]`, gave a single `addi`.
seen: main/C3/actor/act

### A projected distance misses the next frame → check when the velocity changes
In tagOutValues, subtract the current velocity from the gap before applying acceleration and the speed limit. The first frame uses the original speed. This took the function from 98.93% to 100%.
seen: game/game/fielding/fielder_ai
