# main/main/model/model  (unit 99.99%, .text 99.99%, 107/108 functions matched)
readability pass: done for setupStadiumLights, fn_8001196C, fn_80011BE4, fn_80014A18, fn_80015468, fn_800177B4,
fn_8001F16C, fn_80011140, fn_800111B4, getAnimObjectActor, fn_80011358, LoadModel, applyOrClearCharacterAnimation,
applyCharacterAnimation, updateModelAnimations, loadCharacterHandItemSets, resetGameStadiumStateOnExit,
animateModelArmsGlovesBats, fn_8001F8A4 and fn_80016710. Older matches are not recorded per function.

| function | status | pct | what is left |
|---|---|---|---|
| practice_loadAllGraphics | pending | 99.86 | First effect step: obj and the effect count/entry registers swap (r25/r26). |

## Scale matrix copies

The [matrix split](../splits.md#model-y-scale-matrices) preserves the four exact copies.
A const declaration in this file moves the loads in applyYScale14Over15, fn_800116DC,
fn_800117CC and fn_800118AC. Check those four functions before changing the external types.

## Function order

model.c is built with `-inline auto`, so functions are emitted in source order. All functions are defined in
ascending address order after the file's types, data, macros and helpers, with a forward-declaration block.
Function-scoped macro views are re-applied around each function. Keep new definitions in address order.

## practice_loadAllGraphics
The GC 2.6 tracer reproduces our build exactly (trace.verify). Three virtual registers differ, all in the first
effect step (the 0x2D7C==0 branch): obj takes r25 (target r26); the effect count (CSE temporary of the
`lbl_803CBC28` read in loadPracticeEffect) and the entry pointer take r26 (target r25). The second step is right.
- trace.replay on the current graph: exact when the first count is numbered below obj1 (the named-local range) or
  near the top of the numbering. The symmetric exact order is count2 < obj2 < count1 < obj1, which block locals
  declared obj-then-count in each step would get. The count is a local of loadPracticeEffect, which fn_8001500C
  shares, so it is numbered as a temporary, above both objs.
dead ends:
- Shared tail block for the 0x2D7C==0 / !=0 branches instead of a duplicated tail: about 48%.
- Converting the entire effect step to an inline helper combines the two paths.
- The effect step as a `static inline u8` function: not inlined (estimate 514, threshold 512), 45.60.
- The load part of the step (from the object read to the count compare) as an inline function: 99.15-99.43.
- The effect search as `static inline findPracticeEffect`: 94.86.
- Narrowing the slot in the shared helper reaches 99.13 here but lowers other scores.
- Without the slot helper: `u8 slot` before `obj` 99.50; both arguments as expressions 99.32; one of them as an
  expression 99.49-99.58; `slot` or `slot` and `obj` at function scope 99.67-99.73.
- An inline accessor for `objectPtrs[index]`, in both steps or in one: 99.69-99.77.
- `int`, `u32` or `s16` for the count in loadPracticeEffect: lowers fn_8001500C to 99.41 or less.
- Degree edits on the slot nodes in trace.replay: no effect up to +7.
worked:
- Use the existing findOrLoadPracticeEffect. Index the object array with the full sum.
  Pass the slot as a byte. The character ID comes from the signed field at +0x252.
- Use a signed slotOwner entry for the -1 sentinel. Read both owner blocks through ModelOwner.
- Declare lineUpInfoStruct as `LineUpInfo[TEAMS_PER_GAME][PLAYERS_PER_TEAM]` (as roster_data.c defines it) and index
  `lineUpInfoStruct[team][k]` directly. This fixes the lineup address order. A `LineUpInfo*` or `u8*` local for the team row keeps the old order.
- Take the slot from `static inline u8 practiceEffectSlot(void)`. The slots are then coloured first (both r27).
next: Give the first step's count a number below obj1. The likely shape is the count read in the step's own block,
after obj, with the load code written there or taking the count as an argument. Keep fn_8001500C at 100.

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
- .sdata2 is 88.89% and .sbss2 has no score; both block the flip. The retail shadow callback has two translation calls, one per mode.
- The byte at `*HA(0x307A)` is compared with 0, 3 and 5 (a mode value); no enum exists.
- hugeAnimStruct.loadState takes the values 1-6 in fn_80016344, fn_80016710 and practice_loadAllGraphics; no enum exists.
- lbl_800EEA58: symbols.txt size 0x54, but fn_8001F8A4 reads 25 entries. One table or two is not provable.
- Literals left: 13 object slots, 54 characters, 19 files per character, lbl_80118220 sentinels.
- Reference: nlopez99/mssb-decomp 407dbcb, src/static/model.c (setupStadiumLights is fn_8001E784 there).
