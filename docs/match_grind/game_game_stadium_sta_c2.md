# game/game/stadium/sta_c2  (.text 99.94%, 87/88 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadWarioPalace | pending | 99.65 | The Chomp object loop walks an actor offset; the target multiplies the index by 0x90 there and still spills fn_3_D196C. Four rows touch lbl_3_bss_A028/A029, which symbols.txt lacks. |

## loadWarioPalace
dead ends:
- Multiplication by -0.017453292f removes fneg and adds a pool constant.
- A count > idx guard adds 12 bytes.
- A u16 actor index restores the multiply but adds clrlwi.
- chompBase also in the Chomp object loop (`entries[chompBase + i]`): that multiply then matches, but fn_3_D196C takes r24 instead of the 0x114 spill and every later stack slot moves 4 bytes (99.17 against 99.32 in objdiff).
- chompBase = idx or 0 before the first actor loop, or inside the `if (files[ids[15]] ...)` block: the IRO folds it and the loop walks an offset again (98.77 to 98.92).
- s32 or int casts of the index, the usedAnims and lbl_3_bss_A02C stores swapped, or one chained zero: same code or lower.
- The Chomp object loop's last four statements in all 24 orders: at most +0.005 (idx++ first), and the increments still follow the actor walk.
- The sand loop indexed as `sandCfg[i]` (97.64) or `sandPlacementConfig[i]` (98.30), in every n++ position. `done` or chompCfg declared at any other position: same or lower.
- Renumbering alone never spills fn_3_D196C: 1,683 single declaration moves and swaps, and 41,068 random renumberings of its neighbours, in an exact replay of round 1. A lower spill cost for it spills it in place of fn_3_D1AC4.
- The parameter copy in someCTRLButNotCalled2 placed after its CTRLSetScale call or later: no effect (99.42 with the fswap form below).
- A typed copy `chomp = (PalaceChompObj*)entry;` (or `o`) at the top of the Chomp object loop or after the done test, with the loop's chomp fields and the helper call through it: the same as the helper's parameter copy (98.68) or lower (98.65 to 98.77).
- decomp-permuter's best on the fswap form with the helper copy (2035 against 3060) writes the loop's fields through a pointer set once before the loop. That changes behaviour (both Chomps' fields land in the first object) and scores 99.23.
worked:
- Keep the A8D0, A9D0 and ABD0 arrays separate so the compiler pools the section base.
- Use the initializers in .data from 0x182C0 to 0x188E4.
- Split the sun and star placement tables. Use ActorObjectTable entries and a byte flag for each terminator.
- Advance the model index before the loop counter. Use the current effect record for both copy and setup.
- Keep one link pointer for the chain midpoint and one PalaceNadoObj pointer for the quaternion and placement.
- `idx = 0` before the Chomp object loop, and idx counts the used actors there, in the spinner loop and in the link loop (no separate usedAnims). The reused local's later range becomes a compiler temporary, so its zero is shared with the lbl_3_bss_A02C store and `i` starts as `mr r19, r18`, as in the target.
- The second Chomp actor loop counts with its own `u32 j`, declared after sunCfg, and chompCfg is declared after tornadoCfg: chompCfg takes r28 and that counter r24, as in the target (98.92 to 98.95). The second loop on `k` costs a saved register for the whole function (98.64).
- `link = (void*)entry;` in the link loop: the cast stops copy propagation, so link keeps r24 for every use as in the target. With `link = entry;` the uses before `entry = ++o` move to entry's register (98.95 to 98.98).
- `chompBase = 0;` as the first statement of the first Chomp actor loop and `entries[chompBase + i]` in the ACTActorRelated loop. The IRO does not propagate a zero that is not set on every path, and backend constant propagation folds it only after strength reduction, so the loop keeps `mulli r3, r18, 0x90` as in the target (98.98 to 99.32 in objdiff). The target's sun and star loops show the same `base + i` multiply with their own bases.
- A static inline actor getter with a u8 or u16 index at the first Chomp lookup: the multiply returns with an extra `clrlwi` (99.08). With a u32, int or s32 index: same code. The same getter at each of the other 14 actor sites: 98.06 to 98.85; at all of them 94.92.
- The ring, haze, sand and star loops write their own fields (source, id, radius, nado, other, animPhase, phase, awarded, effect) through casts of entry: the target addresses them through entry's register (r21).
- `lbl_3_bss_A029++;` and `lbl_3_bss_A027++;` before `n++;` in the ring and haze loops. The forward peephole moves an `addi x, x, 1` that is not last in its block to the block's end, which changes the scheduler's tie order.
- The sand loop as `for (i = 0; i < 10; sandCfg++, i++)` with `n++;` after `entry = ++o;`: the increments come out n, sandCfg, phase as in the target.
- `n++;` in the sun loop. The backend's eliminateinductionvariables (gc2 LoopOptimization.c) deletes a register that a loop only increments and that is not live on exit. Loops are handled in order, so the sun loop's n++ keeps the star loop's n++ alive and is then deleted itself. Without it the star loop loses its `addi r22, r22, 1`.
- The spinner loop reads `chompPlacementConfig[i / 3]` directly (no chompCfg assignment): done and the address then take r17 and r16 as in the target.
checks: types (u32 counters; s32, int, u16 and u8 indexes measured), twin (sta_c1 loadBowserCastle indexes `entries[j + 3]` and writes per-type fields through entry), inline helpers (actor getter above), dead ends in pairs (chompBase in one loop or both; `j` or `k` for the second actor loop; sand loop pointer or index).
next: The fswap form (in the Chomp object loop `entries[chompBase + i]`, `for (i = 0; i < 2; chompCfg++, i++)` and the tail `entry = ++o; lbl_3_bss_A02D++; n++; idx++;`) matches every row of that loop except the fn_3_D196C spill (99.42 in objdiff, below the committed 99.49 because the later spill slots sit 4 bytes low). Adding the parameter copy that matched palaceMinigameObjectLoading to someCTRLButNotCalled2 (`void someCTRLButNotCalled2(PalaceChompObj* chomp) { PalaceChompObj* obj = chomp; ...`) then gives the target's round-1 spill set and slots (fn_3_D196C at 0x114), but the final round colours entry r14 instead of r21 (98.68). In the fswap final round fn_3_D196C is the optimistic push that releases entry, o, i, idx, the effect walker, palaceChainChompControl and chompPlacementConfig+8 in one pass, so entry goes first and is coloured last (r21); with it spilled they are released earlier. A replay of that final round matches the target's colours only with a node like fn_3_D196C added back (spill cost 17, live through the loop, coloured r24), yet the target never touches r24 between the end of the j loop and the spinner loop. Find what else keeps that group blocked in the target. The four lbl_3_bss_A028/A029 rows need symbols.txt entries at 0xA028 and 0xA029.

## Open questions
- `currentStarSwing2` is compared to raw 3, 4, 0xB and 0xC. No enum covers 0xB or 0xC.
- PalaceChompState names (asleep, awake, waking, stalking, attacking, hopping home) are Ghidra guesses. The values match palaceChainChompControl's switch.
- Zone bit names customZMode, zCompare, zAlways, zUpdate and the `_90b1` bit name are guesses.
- PalaceStarActor `_1A` is unnamed.
- Inlined fn_3_D511C and fn_3_D1110 copies in loadWarioPalace use `@NNN` rodata names where the target uses `lbl_3_rodata_*`.
