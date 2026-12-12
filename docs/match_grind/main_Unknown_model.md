# main/Unknown/model  (.text 96.17%, 85/108 functions matched)
readability pass: done for the six functions matched on 2026-12-10 (fn_8001196C, fn_80011BE4, fn_80014A18,
fn_80015468, fn_800177B4, fn_8001F16C) and for fn_80011140, fn_800111B4, getAnimObjectActor, fn_80011358; older 100%
functions are not recorded per function.

| function | status | pct | what is left |
|---|---|---|---|
| fn_80011CA8 | exhausted | 66.51 | 472 bytes short; copy-in recomputes the record base; write-back through 28 stacked addresses |
| LoadModel | pending | 98.57 | obj/texPalette swap; layout/geo setup could be shared with attachHandModel |
| fn_80012B90 | pending | 93.39 | register and store order |
| animateModelArmsGlovesBats | pending | 92.08 | parts lookup; record recompute |
| fn_8001500C | exhausted | 96.83 | r30/r31 registers |
| practice_loadAllGraphics | exhausted | 97.25 | typeId re-zero-extended; base registers; release-loop address order |
| fn_80016344 | exhausted | 97.49 | register numbering only |
| fn_80016710 | pending | 93.55 | 24 bytes short; attach stores |
| fn_80017814 | pending | 99.91 | two register-allocation differences |
| setupAnimationModelMemory | exhausted | 85.74 | target sets the zero register once before the toy-field branch; source-order stores |
| animationInitializationRunnerRelated | pending | 85.32 | target unrolls the 13-slot clear and the 9-slot carve; ours keeps loops |
| fn_80018B74 | exhausted | 97.50 | scan registers |
| fn_80018DEC | exhausted | 90.37 | 108 bytes short: the one-pass first carve loop stays unfolded in the target |
| fn_80019C00 | pending | 99.86 | maxListedFileSize scan: ids pointer and dead counter swap registers |
| fn_8001A3FC | exhausted | 98.73 | same scan swap as fn_80019C00; `1` in r4 vs r5 |
| fn_8001BA44 | pending | 95.02 | object pointer register count; attach tail could share fn_8001B308 now |
| fn_8001BE50 | pending | 97.31 | same as fn_8001BA44 |
| loadAndAnimateCharacter | exhausted | 98.52 | charObj/offset swap |
| fn_8001D2D4 | pending | 98.29 | register numbering |
| setupStadiumLights | exhausted | 97.94 | 4 bytes over: light pointer copied through r3 |
| resetGameStadiumStateOnExit | pending | 94.14 | 28 bytes short; array clear |
| somethingFileHandlingLoadingRelated | exhausted | 95.51 | archive pointer reloads |
| fn_8001F8A4 | exhausted | 98.70 | geo/i register swap |

## fn_80011CA8
dead ends:
- First draft with a loop over snap pointers: 49.61%. Replaced by unrolled copies.
next: owner-form copy-in and write-back, with scalar reads via a recomputed record base.

2026-12-10: record address recomputed from obj[0x254] in the copy-ins (51.7-61.7), copy-ins as a 6-iteration loop
(45.5). Descriptor 0 alone addressed directly +0.36, worse at all six sites, not kept. Exhausted.
## LoadModel
worked: attach link as do/while (j-- != 0); FALSE shared exit; decl order block, partSlot, geo, texPalette, layout, i: 98.30.
next: obj/texPalette swap; lbl_803CB7C4 setup order.

2026-12-10: hand-item link block as `static inline linkHandItemNode()` (98.57). The layout/geo setup block as an inline
scores 98.39-98.63; attachHandModel carries the same setup differently, so unify those two first.
## fn_80012B90
dead ends:
- Loading the state first, or using `lbl_803CBC04` directly instead of a local: no change (76.47%).
next: share finishHandItemLoad with attachHandModel once hugeAnimStruct views match.

## animateModelArmsGlovesBats
dead ends: RECORD(i) everywhere: 89.7; u8 match and selSet: 91.4.
worked: target shape with for(;;) phases: 78.8; do/while actor loop: 86.3; parts walk *--p: 88.6; single-exit attachHandModel: 90.8; sel as s32: 91.96.
next: parts lookup as add then lwz 0x34; free-slot stores recompute base.

## fn_8001500C
dead ends: (u32) compare: 96.31.
worked: effect step with goto done: 94.67; HA(index*MODEL_RECORD_SIZE) form: 96.83.
next: zero-extend typeId before the search.

2026-12-10: unsigned typeId compare (96.29/95.95), HA_OBJ(slot) (95.32), `i` stepped before `p` (96.47). Exhausted.
## practice_loadAllGraphics
dead ends:
- Shared tail block for the 0x2D7C==0 / !=0 branches instead of a duplicated tail: about 48%.
next: zero-extend typeId before match loop.

2026-12-10: the effect search as `static inline findPracticeEffect` 94.86. Exhausted.
## fn_80016344
dead ends: goto-free no-part join 74.07 vs goto join 77.25 (earlier form).
worked: loadSlotAnimBank and loadExtraSlotAnimBank inlines: 95.06; final rec+0x2C via HA(MODEL_RECORD_BASE + slot*size): 96.54.
next: one more saved register for rec+8.

2026-12-10: state-4 attach block as an inline (97.04, same); one attach inline shared with fn_80016710 drops both.
Exhausted.
## fn_80016710
worked: typed HA_SLOTS addressing: 72.9 local; folded no-part test: 89.9; loadSlotAnimBank inline: 93.51.
next: attach-store scheduling.

## fn_80017814
dead ends: u16 i: 93.65; count in loop condition: 92.88.
worked: initShortsHandleCompressedDiskReads moved below: 86.51; if (layout != 0) else return: 92.34; characterAndBallDisplayRelated prototype: 95.48.
next: rec+8 load before entry.

2026-12-10: behaviour fix: three character cases wrote `unk98 = 1`; the target stores to 0x99 (`stb r0,0x99`), now
`unk99`. The five-level relocation chain as a loop (95.48 -> 99.91).
## setupAnimationModelMemory
dead ends:
- Unsigned loop variables (`u32 i` / `entry`): 63.01%, no gain (reverted).
- Byte-offset `off` with `(u8*)lbl + off + k`: 63.07% (superseded).
next: zero stores in source order.

2026-12-10: the four record clears as one loop (84.93, same). Exhausted.
## animationInitializationRunnerRelated
dead ends:
- Three 54-record max scans rewritten as pointer-walk helpers with the 9/6 fields unrolled per group: 44.41% (reverted; the draft was 68.82%).
next: unroll shape (nine-slot carve, 13-slot clear).

2026-12-10: the 13-slot clear with a second counter `t` (85.10 -> 85.32). Second counter on the carve loop
77.50, on both 80.16, `u8 t` 84.77.
## fn_80018B74
worked: total sizeD + (sizeA + (sizeB + sizeC + sizeE)) * 4: 96.30; declaration orders: 97.50.

2026-12-10: chained or separate zeroing of the five maxima (97.50-97.56); the sweep's maxD-initialiser win (97.59)
treats one of five identical maxima differently, so its sweep_wins.json entry must not be applied. Exhausted.
## fn_80018DEC
dead ends: first loop for (n = 15; n > 14; n--): 81.03 (folded).
worked: do/while (j-- != 0) first loop and for (; n > K; n--): 80.09; *(u32*)(HA(n*4) + 0x2CA8): 84.18.
next: first one-pass carve loop shape.

2026-12-10: the one-pass loop as while / for / do-while, `n = 15` moved: the compiler folds every plain form
(87.11); do-while 89.99. Exhausted.
## fn_80019C00
worked: 80-word relocation loop: 99.31; enableStadiumShadows: 99.55.
next: record-init constants (li 1/2/3, shared zero).

2026-12-10: flag clear and -1 markers as `static inline clearBankFlags()` (also used by fn_8001A3FC); exact size,
99.86. The scan swap in maxListedFileSize is shared with fn_8001A3FC.
## fn_8001A3FC
dead ends: HA_SLOTS.flags as s8: 98.61 to 95.07; i = 1 hoisted: 98.06.
worked: separate counter k with slot as induction variable: 94.86; maxListedFileSize inline: 98.49; (s8*) markers: 98.62.
next: record-reset loop under an s8 view, then flags type (Open questions).

2026-12-10: HA_SLOTS.flags is now s8 (see Open questions); `flags[slot] = -1; ((s8*)pool[slot])[0x257] = -1;`
(98.73). Scan forms: ids/files from the global, `v > maxSize`, block-scope v, ternary max, while, s16 id: no gain.
Exhausted.
## fn_8001BA44
dead ends: fn_8001B5EC or fn_8001B308 call in place of inline: 90.68 / 90.87.
worked: bone and attach tails as inlines: 94.2.
next: object pointer in two registers.

2026-12-10: bone-range tail calls setActorBoneRange as fn_8001B5EC does (94.59 -> 94.71). fn_8001B308 is now defined
before this function, so the attach-tail lead can be tried.
2026-12-11: Returning the offset vector from setActorBoneRange improves the register allocation. The animation setup still differs.

## fn_8001BE50
dead ends: fn_8001B5EC call in place of inline: 92.80.
worked: int anim parameter: 96.87.
next: as fn_8001BA44.

2026-12-10: as fn_8001BA44 (96.87 -> 96.99). A call to fn_8001B5EC 92.79.
2026-12-11: Returning the offset vector from setActorBoneRange improves the register allocation. The animation setup still differs.

## loadAndAnimateCharacter
dead ends: structured duplicated block: 88.88.
worked: goto attach: 98.52.
next: charObj/offset swap.

2026-12-10: float reset reordered (95.9/96.2), declaration order (98.37), bone-track inline (96.78), threshold
read directly (93.67). Exhausted.
## fn_8001D2D4
worked: flag80 bitfield: 94.58; fn_80011468 call: 96.75.

2026-12-10: one counter `i` for all loops; unused `gs` removed; actor-table fields named (98.29). applyControl reset
as an inline 96.7-96.9.
## setupStadiumLights
dead ends: lbl_80367318[i]: 97.38.
worked: else-if dispatch and overlay addressing: 97.94.
next: light pointer straight into r26.

2026-12-10: light loop as an inline (97.06/96.86); direct or `light[i]` indexing (97.38/97.53); `light++` before
`i++` 97.89. Exhausted.
## resetGameStadiumStateOnExit
dead ends:
- Nested 4x4 loop for the 0x2CAC / 0x2CEC word region: 71.61%.
- Fully written loops for every region (first draft): 72.58%, superseded.
next: 0x2CAC clear via pointer stepped by 0x10.

## somethingFileHandlingLoadingRelated
dead ends:
- Effect count as a variable in both the alloc and loop 2 bound: 20.21%. The count in the alloc only gave 27.15%.
- First draft with literal 30 and inline computed sources: 22.71%, superseded.
next: table offset copied from i.

2026-12-10: source setup as an inline, two shapes (94.37). Exhausted.
## fn_8001F8A4
worked: zero assigned once before the loop: 94.33; decl order tex, geo, layout: 98.70.
next: first-loop i and geo register swap.

2026-12-10: first loop body as an inline (98.46-98.63); scoped locals; no idx (98.29); s32 set (97.69). Exhausted.
## Address-order reorder (2026-12-10, user-approved)
model.c is built with `-inline auto`, so functions are emitted in source order; all 102 are now defined in ascending
address order after the file's types, data, macros and helpers, with a forward-declaration block. Function-scoped
macro views are re-applied around each function; single-definition macros are defined once. extab 78.20 -> 99.70,
extabindex 0 -> 95.02, .sdata2 77.88 -> 73.08 (about 6 of 120 bytes; pool layout), .data and every function
unchanged. The pre-reorder source is in build/.match_grind/model.c.prereorder (local only).

## Open questions
- `objdiff-cli diff -u` scores fn_800196D8, challengeMapRelated, fn_8001B35C, getAnimRelatedCoordinates and
  challengeMapMaybe at 99.74-99.98 (.sdata2 floats shown as @3230/@3780, not lbl_803CC4B8/lbl_803CC4D0); `report
  generate` scores all five 100. Use the report for these.
- fn_80011000, fn_80011140 and fn_800111B4 touch only screenTextArray / TextBank (font-page textures, block and channel
  clear, TextBank relocation called from menus text code); they read like text_init.c code (text_init.c ends at
  0x80011000), not model code. The split was moved on hugeAnimStruct evidence, which only the other three show.
- hugeAnimStruct+0x64 is now `actorTables[1]` (25 entries, BALL_MODEL_COUNT); fn_80011358 uses entries 21 + hand
  (hand 0-3, 4 = clear): the 21 is enum-shaped, no enum exists.
- screenTextArray+0x780..0x797 is now unk780 (file of four offsets), unk784[4], unk794; TextBank+0 is `u16 count`.
- HA_SLOTS.flags is s8 now (every read was already cast to s8; stores write -1). fn_8001196C and fn_80011BE4 matched.
- .data 45.09% was not moved by the reorder, so the jump tables are not only an ordering problem. .sdata2 is now 88.89%. The retail shadow callback has two translation calls, one per mode.
- The byte at `*HA(0x307A)` is compared with 0, 3 and 5 (a mode value); no enum exists.
- lbl_800EEA58: symbols.txt size 0x54, but fn_8001F8A4 reads 25 entries. One table or two is not provable.
- Literals left: 13 object slots, 54 characters, 19 files per character, lbl_80118220 sentinels.
- setupStadiumLights and fn_8001E488 share one body in the original; sharing drops fn_8001E488 to 94.47.
