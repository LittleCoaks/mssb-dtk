# Unsolved matching residuals
Target asm differs from ours in ways that no tried source form has fixed.

## Index
- Global or table base kept live in one place, rebuilt in another → no lever yet
- Compare built with cntlzw, subfic or mfcr, where the target uses cmplwi or fcmpu → no form found
- Only register numbers differ, instructions match → permutation search plateaus; stop after a few variants
- Float constant register, load order or reuse differs → no lever yet
- Target reloads a global or field that ours forwards or CSEs → no lever yet; store-alias hypothesis untested
- Constant offset folded into a load, or kept as a separate add → no lever yet
- Dead load, compare or clamp kept by target, removed by ours → only volatile locals keep it, at a cost
- Loop test or pointer walk form differs → no lever yet
- Target divides by a constant with `divwu` against `li rN, k`, ours uses a magic multiply → no C spelling found
- Float pool value or placement differs → no lever yet
- Extra or missing extsb, or a clrlwi mask, on a narrow type → no lever yet
- Frame size differs by a few bytes → cause not found
- Stack temp slots in the wrong order → no lever yet
- extab and extabindex 0% with a Large Frame target → cause not known
- Callee-saved register count or set differs by one → no lever yet
- Branchless select in ours, branch in target before a call → no lever yet; measure both
- Loop unroll shape differs → no lever yet
- Store or instruction placement in the schedule differs → no source lever; reordering did not move it
- Data object order in .bss, .sbss or .rodata differs → cause not known
- Branch shape at a shared tail, or a bne plus b pair → no lever yet
- Zero loaded twice where the target copies it (`li; mr`), cases the reused-local lever does not fix → no lever yet
- Indexed load with the offset first and an unfolded base (`addi r0, rT, 0x34; lwzx rD, rOff, r0`) → no natural form
- Pointer cached from a global takes the higher register, the global's address the lower → no lever yet

### Global or table base kept live in one place, rebuilt in another → no lever yet
The direction changes by function. The target rebuilds a global address in later blocks in `processScoreChanges` and `setFielderValues`. In `roster_init` it keeps the base live instead. `&g_Minigame` stays in one callee-saved register across inlined helpers in the target and is rebuilt in ours. `castleFireballMaybe` recomputes `addi r4,r30,0x9c` each iteration, where MWCC hoists `&obj->anchorPos`.
seen: game/game/match_setup/match_end, game/game/match_setup/roster_init, game/game/minigame/bobomb_derby, hud/rep_3448 and 5 more

### Compare built with cntlzw, subfic or mfcr, where the target uses cmplwi or fcmpu → no form found
The target computes `x == 2` as `subfic`, `cntlzw`, `srwi.`, and `mag == 0.0f` as `fcmpu`, `mfcr`, `extrwi`, `xori`, `cntlzw`, `srwi.`. Plain `== 0.0f`, `!(x != 0.0f)`, a BOOL local, `& 1` and a direct call all give `fcmpu` and `bne`. `!(x - 2)`, `== TRUE` and `!= FALSE` did not change `x == 2`. Untried: a value-form static inline, as in `sta_c5`.
seen: game/game/stadium/sta_c4, game/game/stadium/sta_c2, bowser, game/game/stadium/sta_c1 and 4 more

### Only register numbers differ, instructions match → permutation search plateaus; stop after a few variants
`_OSAllocFromHeap` plateaued at 93.68% under declaration, expression and statement permutations, and a 216-combination brute force. `fn_1_5544` stayed at 94.76% after four variants. The target hoists two `lis` high halves into callee-saved bases, and ours hoists one and rematerializes the other. Spill-slot offset comparison is untested.
seen: main/main/system/memory_stack, debug/debug/stadium_viewer/stadium_viewer, menus/menus/challenge/challenge_map_objects, game/game/stadium/sta_c1 and 4 more

### Float constant register, load order or reuse differs → no lever yet
The f0 zero constant `lbl_3_rodata_B20` sits in f0 at 27 of 31 sites in the target and at one site in ours. Ours gives it the highest free volatile FPR, the target the lowest. A named `f32 zero` local dropped `fn_3_3C270` from 99.74 to 92.26. The target reloads a float constant at each use in a loop (`fn_1_21040`), and ours keeps one copy. A `-1.0` constant swaps registers with `v.x` in `fn_2_6A708`, and `*=`, `-1*v` and comma forms did not fix it.
seen: game/game/fielding/fielder, debug/debug/test_scenes, menus/menus/challenge/challenge_map_actors, debug/debug/rep_7920 and 3 more

### Target reloads a global or field that ours forwards or CSEs → no lever yet; store-alias hypothesis untested
In `processScoreChanges` the target reloads `g_BallsStrikesOuts.outs` for `outs + runnersOut >= 3`. Operand order, `+=` and casts did not change it, and inverting the `if` lost points (95.9). The target also reloads `g_TeamManagement` fields after stores to it. The untested hypothesis is that it treats those stores as aliasing everything. Deleting the final `charSel[port] = 0xFF` store moved `fn_8005CCE4` from 91.95 to 93.93, so that store drives the CSE.
seen: game/game/match_setup/match_flow, main/main/team_management/team_management_screens, game/game/practice/practice_model_load, menus/menus/challenge/challenge_board and 3 more

### Constant offset folded into a load, or kept as a separate add → no lever yet
Usually ours folds the offset into `lhzu` or a relocation, and the target keeps base and offset apart for `lhzx` and `sthx`. Forms with a `count` pointer, a do/while or a `u16 *` cast scored 49 to 53 or lower. In `barrel_batter` ours folds `0x890` into a hoisted base, which costs one `addi`. In `m_sound` the target uses `lwz rD, sym@l(rB)` for a member at offset 0. In `main_menu` the reverse holds: the target folds `+0x10` into the relocation.
One case is solved: text_50898's fn_2_5135C kept base and offset apart because its three arrays were file statics of the neighbouring unit, reached from that unit's section base (see units-and-splits.md, "Gap .text between split functions").
seen: menus/menus/text_50898, menus/menus/main_menu, game/game/minigame/barrel_batter, m_sound and 2 more

### Dead load, compare or clamp kept by target, removed by ours → only volatile locals keep it, at a cost
The target keeps a `lwz` from field `+0x34` that nothing reads, and keeps two dead score clamps (0..99). At `-O4` an unused local is deleted. Plain locals, static inline clamps and dead `if (debug)` calls are removed too. Volatile locals keep the clamps but add stack stores. A zero-trip `for` kept the compares with loop residue.
particle_effects fn_800324EC keeps a dead camera-translation Vec copy and a 32-word colour fill (31 unrolled stores plus a one-iteration remainder that reloads `colors[0]`). A volatile array keeps the stores (85.62) but not the loop shape; `colors[0] = c; for (i = 1; ...) colors[i] = colors[0];` came closest in shape (85.07).
seen: debug/debug/bat_sim, debug/debug/test_scenes, menus/menus/rep_08E8, menus/menus/character_select/character_select, main/main/effects/particle_effects and 1 more

### Loop test or pointer walk form differs → no lever yet
The target for `fn_2_7302C` is not a ctr loop. It branches to the test with `b`, then uses `cmpw` and `blt`. The `for`, `while`, `break` and inlined-bound forms all gave a ctr loop. In the 0xA8-element clear loop, a plain `i++` loop keeps the guard but pairs the store addresses wrong, and a hand-unrolled `i += 8` body drops the guard. In `frontend/start_game` the target walks the array with a ctr-driven pointer, and a `for` over `u8` pointers is untried. In DecompressDiskData the target runs a variable-count byte copy as a guardless, un-unrolled `mtctr`/`bdnz`, with r28-r30 saved but unused; every `for`/`while` unrolled 8x with a guard, every do/while kept `subic.`/`bne`, and compilers GC/1.3.2 to 3.0a3 agree. The same function forms its base with the binary's only `lis r31, X@ha; addi r31, r31, X@l`, so the whole function was probably hand-written asm (diagnostics.md).
seen: menus/menus/character_select/character_select_overlay, menus/menus/text_50898, main/main/frontend/start_game, main/main/ui/match_transition and 2 more

### Float pool value or placement differs → no lever yet
The 0x4330 bias is pooled as its own anonymous constant. Declaring it `extern const f32` forces an `fsub` and `frsp` path that scores lower. The f64 bias `lbl_2_rodata_10A0` is anonymous in ours and named in the target. In `fn_3_C1C18` the target pools 512 before 100, and folding `scale` in fixed that order but dropped the function from 93.72 to 93.14. A literal `1.4` pools one ulp low, and no tried form gives the target's value.
seen: game/game/fielding/fielder_ai, menus/menus/challenge/challenge_map_objects, game/game/stadium/sta_c1, game/game/stadium/sta_c3

### Extra or missing extsb, or a clrlwi mask, on a narrow type → no lever yet
In `handleBodyCheck2` the target runs `extsb.` on the raw byte of `g_FieldingLogic.baseFielderIsOn` for the compare, and `extsb` again for the value. Ours does one extension and an `mr`. In `wallJumpSOmething3` the target masks a return with `clrlwi rN, r3, 25`. s8 scored 99.57 and u8 99.54, which hints at a 7-bit field or narrow enum on the callee's return type. This is unconfirmed.
seen: game/game/fielding/fielder, game/game/minigame/kinoko, debug/debug/test_scenes, scoutFlag_checkMissionSuccess

### Frame size differs by a few bytes → cause not found
`fn_4E98` allocates 0xd0 bytes where the target allocates 0x100. The shift moves every `n(r1)` operand and hides real differences. In `loadWarioPalace` (0x1d0 vs 0x1c0) the target spills about 9 values that ours keeps in registers.
seen: debug/debug/stadium_viewer/stadium_viewer, main/HVQM4/hvqm4dec, main/main/frontend/character_select, game/game/stadium/sta_c2

### Stack temp slots in the wrong order → no lever yet
In `fn_1_126CC` the int-to-float temps sit at `sideX@0x8, sideZ@0x10, up@0x18, down@0x20, s12@0x28, s13@0x30`, and ours order them differently. The target holds the signed bias address in a GPR, and ours holds the unsigned one. Untried: `s32 v = S8; (f32)v`. For a run of `f = conv / k; y = s * f;` statements, see the compound-assignment entry in registers.md (fixed the slots in `byteWiseMultiply`).
seen: debug/debug/character_viewer, main/Unknown/File_0x80024974, main/Unknown/File_0x800249d8, game/game/stadium/sta_c2

### extab and extabindex 0% with a Large Frame target → cause not known
The target's extab entry says Large Frame and lists saved GPRs r30 to r31. Ours differs in the data. Several units show 0% for extab and extabindex even where the code matches. Compare the frame flags and the saved GPR list first.
seen: main/main/frontend/set_menu_number, main/main/frontend/start_game, main/main/team_management/challenge_star_menu1

### Callee-saved register count or set differs by one → no lever yet
Ours saves one more register than the target in `fn_1_25F98`, `fn_1_23B54` and `fn_1_1E90C`, and reordering locals did not move it. In `palaceMinigameObjectLoading` the target keeps `idx = 1` in a register, where ours folds it to an immediate, leaving `stmw r15` against `r16`. In `team_management/z_menu` the target keeps 7 GPRs across the record stores, and ours keeps 5.
seen: debug/debug/test_scenes, game/game/stadium/sta_c2, main/main/team_management/z_menu

### Branchless select in ours, branch in target before a call → no lever yet; measure both
Every ternary in `applyChargeAnimationEffect` and `charge_effects` compiled to a branchless select. The statement form `x = a; if (c) x = b;` before the call gives the target's branch, but scored about 2 points lower at that call site, so the ternary won there. Splitting the call into `if` and `else` duplicates the call and scored 86.36. In `challenge/challenge_board` the target sets the first four arguments before the ternary's compare, and every variant tried scored lower.
seen: game/game/batting/charge_effects, applyChargeAnimationEffect, menus/menus/challenge/challenge_board

### Loop unroll shape differs → no lever yet
The target unrolls a 13-trip attribute loop 6 times with `mtctr 2` and a peeled tail, and no tried loop shape unrolled it. A one-pass loop in `fn_80018DEC` is unrolled 8 times with a remainder in the target. An unrolled 16-byte option copy hoists every load before the stores.
seen: debug/debug/skin_test, main/main/model/model, main/main/frontend/game_setup_screen

### Store or instruction placement in the schedule differs → no source lever; reordering did not move it
In `setDefaultInMemFielder` one store (`0xc0`) sits after `lis`, `addi` and `cmpwi` in ours, and before them in the target. Three placements scored 99.47%. In `fn_3_CD968` (`stadium_wario_palace.c`) the target stores one value in reverse order. `mulli` is scheduled late in the target and early in ours, and locals and helpers did not move it.
Independent call-argument moves come out as `mr`, `addi`, `li` whatever their order in the source, because the scheduler that runs before register colouring breaks ties by opcode rank (mr 0, addi and other integer ops 2, li 4). So `addi r3; mr r5; li r4` before a call (fn_2_16A98) means the block held one more instruction when it was scheduled, which a later pass removed, such as a copy that colouring coalesced. A u8 parameter's `clrlwi` in the block gives that order but stays in the output. No tried C form left an instruction that disappears later.
seen: game/game/fielding/fielder, game/game/stadium/sta_c1, game/game/practice/free_fielding_practice, menus/menus/captain_select/captain_model_load

### Data object order in .bss, .sbss or .rodata differs → cause not known
The target keeps 1 to 2 byte counters (`dataSmpSDirNum`, `dataCurveNum`) and static `key` and `result` locals in `.sbss`. Ours puts them in `.bss`, and `.sbss` stayed at 91.43%. Two 18-byte `u8[2][9]` arrays 0x14 apart come out in the opposite order, whichever order they are declared in. `sta_c3` needs an unreferenced `const Vec` at the head of `.rodata`, and no source shape placed it.seen: main/Musyx/synthdata, main/main/team_management/team_management, game/game/stadium/sta_c3

### Branch shape at a shared tail, or a bne plus b pair → no lever yet
In `updateFielderMovementIfNoBall` (98.82%) the target has `blt` to the store block and `b` to the epilogue. Ours has `bge` to the epilogue and falls into the store block. A plain if/else, and gotos on one or both arms, compiled byte-identically. Duplicating the shared tail gave 95.59. In the qsort comparators the target keeps `subf` hoisted under a `bnelr`, and a peephole pragma did not change it.
seen: game/game/fielding/fielder

### Target divides by a constant with `divwu` against `li rN, k`, ours uses a magic multiply → no C spelling found
In particle_effects fn_80027968 the target computes a hop count with `li r0,7; divwu`. `(u32)q / 7`, u32 locals, a `period = 7` local, and a `divCount(a, b)` helper called with 7 (static or static inline) all became `mulhw`/`mulhwu` under `-O4,p`, because the constant propagates. A divisor read from memory (a struct field or a non-const static) is untested.
seen: main/main/effects/particle_effects

### Zero loaded twice where the target copies it (`li; mr`), cases the reused-local lever does not fix → no lever yet
registers.md ("Zero initialisation emits a li the target lacks") has the lever that worked twice: give the second zero to a local that already had a real use. It does not reach these. `fn_3_FDB30` case 73: the same macro on the same locals gives `li; mr` in cases 88 and 89, and five other pairs of locals scored lower; the consumer there is a store after two zero byte stores. `loadDKJungle`: the target stores the loop counter's zero to a global and copies it to two more registers; chained and reused forms all scored lower. `starDash_stopAllSparks` is solved: see registers.md ("count with a local that was already used"), last paragraph.
seen: game/game/camera/camera_script, game/game/stadium/sta_c5, game/game/minigame/minigame_effects

### Indexed load with the offset first and an unfolded base (`addi r0, rT, 0x34; lwzx rD, rOff, r0`) → no natural form
Five `void f(int idx)` actor callbacks in minigame_models read the actor as `offset[table + 0x34]`; every other site in the unit reads `table[offset + 0x34]`. Any single expression folds the 0x34 into the displacement (48 to 74). A stepped entry pointer (`e = table->entries; e += idx;`) keeps the separate `addi` but puts the base first in the `lwzx` (99.58, 99.77). Only a pointer-typed offset added to an integer-typed, reassigned table local gives the target's operand order; it matches two callbacks and leaves the other three at 97 to 99.6 on register choice (the table should reuse the hugeAnimStruct address register and the entries address take r0).
seen: game/game/minigame/minigame_models

### Pointer cached from a global takes the higher register, the global's address the lower → no lever yet
fn_3_FCF24 caches `ctx = (CamScript*)unkStructPtr._0000` and also reads `unkStructPtr._0000->x` again inside its loops, so both the pointer and `&unkStructPtr` stay live. Ours gives `lis r3; lwzu r4, unkStructPtr@l(r3)`, and the target gives `lis r4; lwzu r3, unkStructPtr@l(r4)`. MWCC builds a global's address in new lis/addi temporaries at code generation (`coerce_to_addressable`). These are numbered after every local and IRO temporary, and higher numbers are coloured first, so the address takes the lower register. trace.replay with the pointer numbered after the address gives the target's registers. A named local or getter for the address does not help: the assignment copies the address temporary into the local with `mr`, and copy propagation replaces the local with the temporary. A discarded read of the global before the assignment is removed before code generation. The pointer would have to reach the backend as a code-generation temporary, for example as a value-numbered copy of an earlier load of the global.
seen: game/game/camera/camera_script
