# game/game/stadium/sta_c2  (.text 99.79%, 86/88 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadWarioPalace | pending | 99.49 | The Chomp object loop walks an actor offset; the target multiplies the index by 0x90 there and spills fn_3_D196C. |
| palaceMinigameObjectLoading | pending | 98.48 | The target keeps the sandPlacementConfig address in r28 from the first scan to the placement loop (one more saved GPR, 0x70 frame). Ours forms it again there. |

## loadWarioPalace
dead ends:
- Multiplication by -0.017453292f removes fneg and adds a pool constant.
- A count > idx guard adds 12 bytes.
- A u16 actor index restores the multiply but adds clrlwi.
- chompBase also in the Chomp object loop (`entries[chompBase + i]`): that multiply then matches, but fn_3_D196C takes r24 instead of the 0x114 spill and every later stack slot moves 4 bytes (99.17 against 99.32 in objdiff).
- chompBase = idx or 0 before the first actor loop, or inside the `if (files[ids[15]] ...)` block: the IRO folds it and the loop walks an offset again (98.77 to 98.92).
- s32 or int casts of the index, the usedAnims and lbl_3_bss_A02C stores swapped, or one chained zero: same code or lower.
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
checks: types (u32 counters; s32, int, u16 and u8 indexes measured), twin (sta_c1 loadBowserCastle indexes `entries[j + 3]`), inline helpers (actor getter above), dead ends in pairs (chompBase in one loop or both; `j` or `k` for the second actor loop).
next: In the Chomp object loop the target multiplies `chompBase + i` and still spills fn_3_D196C, with r24 free in the final colouring, so an earlier colouring round spilled it; find the value that held r24 there. Then the spinner loop's r16/r17 swap and the sand, star and sun loops (r20/r21, r22/r24).

## palaceMinigameObjectLoading
worked:
- Placement loop counted with `i`, the inner clear loop with `j`, and the first scan indexing sandPlacementConfig by sandCount: the phase's running value is then a copy of the counter's zero (`mr`), as in the target (98.29 to 98.48).
dead ends:
- `place = sandPlacementConfig` once at the top, the first scan as `place[sandCount]`, no second assignment: the 0x70 frame and `stmw r15` of the target, but the address stays in r5 for the scan with an extra `mr` into the saved register, and every saved register after it shifts (97.42 to 97.66 with the counter changes). The scan through the global, a second walking pointer (three forms), the assignment in the declaration or in the `for`: same code.
- With that form: the counter as the function's idx, sandCount or propCount (97.52; the inner loop's copy of the counter disappears), with its zero set before the three-link loop (97.92) or in that loop's initialiser (96.41). The inner clear loop on sandCount, propCount or chompIdx: same.
next: Make the scan use the saved register directly. In the target `addi r28, r5, sandPlacementConfig@l` feeds `lbz 0xc(r28)` and the placement loop walks r28 with no second address load.

dead ends:
- A second scan pointer changes the unrolled count loop. A u16 index changes the loop.
worked:
- Use a u8 terminator and a conditional assignment for the shadow flag. A ternary emits neg, or and srwi.
- Split the placement arrays as in loadWarioPalace.
- Count models and stadium objects separately. Store the head pointer before configuring a spinner.
- Assign the first object in the 0x28D4 clear. Guard the unused object loop with objectCount > count.
next: Keep sandPlacementConfig in r28 through the second placement loop. The current code reloads it.

## Open questions
- `currentStarSwing2` is compared to raw 3, 4, 0xB and 0xC. No enum covers 0xB or 0xC.
- PalaceChompState names (asleep, awake, waking, stalking, attacking, hopping home) are Ghidra guesses. The values match palaceChainChompControl's switch.
- Zone bit names customZMode, zCompare, zAlways, zUpdate and the `_90b1` bit name are guesses.
- PalaceStarActor `_1A` is unnamed.
- Inlined fn_3_D511C and fn_3_D1110 copies in loadWarioPalace use `@NNN` rodata names where the target uses `lbl_3_rodata_*`.
