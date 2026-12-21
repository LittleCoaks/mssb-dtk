# game/game/stadium/sta_c2  (.text 99.93%, 86/88 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadWarioPalace | pending | 99.65 | The Chomp object loop walks an actor offset; the target multiplies the index by 0x90 there and still spills fn_3_D196C. Four rows touch lbl_3_bss_A028/A029, which symbols.txt lacks. |
| palaceMinigameObjectLoading | pending | 99.85 | Registers match. In the first object's setup the target issues the fn_3_CBA9C address before `li r11, 1`, and `li r9, 0xff` after the `lwz r5` (three rows). |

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
next: In the Chomp object loop the target multiplies `chompBase + i` and still spills fn_3_D196C, with r24 free in the final colouring, so an earlier colouring round spilled it. With `entries[chompBase + i]` there, round 1 spills fn_3_D1AC4, 0x66666667 and the @1600 address but not fn_3_D196C (regdiff `rounds`). The target's round 1 had one more value there; find it. The four lbl_3_bss_A028/A029 rows need symbols.txt entries at 0xA028 and 0xA029.

## palaceMinigameObjectLoading
worked:
- Use a u8 terminator and a conditional assignment for the shadow flag. A ternary emits neg, or and srwi.
- Split the placement arrays as in loadWarioPalace.
- Count models and stadium objects separately. Store the head pointer before configuring a spinner.
- Assign the first object in the 0x28D4 clear. Guard the unused object loop with objectCount > count.
- Placement loop counted with `i`, the inner clear loop with `j`, and the first scan indexing sandPlacementConfig by sandCount: the phase's running value is a copy of the counter's zero (`mr`), as in the target.
- The placement loop indexes `sandPlacementConfig[i]` (no place pointer). The scan's base and the loop's pointer are then both compiler temporaries, and the allocator coalesces them into r28 (0x70 frame, `stmw r15`). A local is never coalesced with a temporary (coalescenodes in gc2 InterferenceGraph.c), so any `place` local costs a `mr` and shifts the saved registers. Alone this scores 97.42; it needs the next two items.
- The loader idiom in the spinner and link loops: `entry = o;` after `o = obj + 1;`, the per-object fields written through entry (casts of entry for the spinner fields), each object ending `entry = ++o;`. entry is live through both loops, which raises the other values' degrees so that chompIdx becomes the optimistic spill candidate and the colouring order is the target's (99.35).
- propCount declared after idx: the r16 to r27 permutation matches (99.57).
- In the link loop, `entry = ++o;` before `count++;`. The forward peephole moves an `addi x, x, 1` that is not last to the end of the block, which put count++ after the anchor increment (99.71).
- fn_3_CC354, inlined: `for (i = 0, link = links; ...)` puts the `li 0` of the counter before the links address in the preheader (99.85). `link = links, i = 0` gives the old order.
dead ends:
- A second scan pointer changes the unrolled count loop. A u16 index changes the loop.
- A `place` local set once at the top (several forms, the scan through it or the global): 97.66 at best, for the reason above.
- The entry idiom with the pointer placement loop: 98.18. On the array form: entry in the sand loop too 99.20, sand only 97.40, link only 97.32, link and sand 97.06. Single declaration moves other than propCount: 97.51 at best.
- First object: preDraw before fadeByDepth 99.38, preDraw after callback 99.38, alpha after preDraw 99.31, fadeByDepth after preDraw 98.79. `for (i = 0; i < 3; i++, count++)` in the link loop: same as base.
checks: types (u32 counters, u8 flag), twin (sta_c1 loadBowserCastle loader idiom), inline helpers (fn_3_CC354 and fn_3_D511C copies match), dead ends in pairs (entry per loop; place local or array index).
next: The first object's block is scheduled once, before allocation. The trace (views.schedule) shows ours picks `li 1` (height 24) and `li 255` (19) at cycle 4 over the fn_3_CBA9C addi (17). The target picks that addi first at cycle 4 but after the fn_3_CBC18 addi at cycle 3, which fits both addis having one more successor of their own (an uncovering successor) in the target. An inject `dest` after the addi (presched) moves it but leaves a `mr`. Look for source that gives both function addresses a copy the allocator removes.

## Open questions
- `currentStarSwing2` is compared to raw 3, 4, 0xB and 0xC. No enum covers 0xB or 0xC.
- PalaceChompState names (asleep, awake, waking, stalking, attacking, hopping home) are Ghidra guesses. The values match palaceChainChompControl's switch.
- Zone bit names customZMode, zCompare, zAlways, zUpdate and the `_90b1` bit name are guesses.
- PalaceStarActor `_1A` is unnamed.
- Inlined fn_3_D511C and fn_3_D1110 copies in loadWarioPalace use `@NNN` rodata names where the target uses `lbl_3_rodata_*`.
