# main/main/model/model  (unit 99.99%, .text 99.99%, 107/108 functions matched)
readability pass: done for setupStadiumLights, fn_8001196C, fn_80011BE4, fn_80014A18, fn_80015468, fn_800177B4,
fn_8001F16C, fn_80011140, fn_800111B4, getAnimObjectActor, fn_80011358, LoadModel, applyOrClearCharacterAnimation,
applyCharacterAnimation, updateModelAnimations, loadCharacterHandItemSets, resetGameStadiumStateOnExit,
animateModelArmsGlovesBats, fn_8001F8A4 and fn_80016710. Older matches are not recorded per function.

| function | status | pct | what is left |
|---|---|---|---|
| practice_loadAllGraphics | pending | 99.80 | Slot, effect count and entry registers rotate in both effect steps. |

## Scale matrix copies

The [matrix split](../splits.md#model-y-scale-matrices) preserves the four exact copies.
A const declaration in this file moves the loads in applyYScale14Over15, fn_800116DC,
fn_800117CC and fn_800118AC. Check those four functions before changing the external types.

## Function order

model.c is built with `-inline auto`, so functions are emitted in source order. All functions are defined in
ascending address order after the file's types, data, macros and helpers, with a forward-declaration block.
Function-scoped macro views are re-applied around each function. Keep new definitions in address order.

## practice_loadAllGraphics
The GC 2.6 tracer reproduces our build exactly (trace.verify). Six virtual registers differ:
- Effect steps (first step, second step): the `u8 slot` locals take r25 and r26, the target gives both r27.
  The effect-count temporaries (`lbl_803CBC28` reads) both take r27, the target gives r25 and r26.
  The entry pointers take r27, the target gives r25 and r26. obj1 (r26) and obj2 (r25) are already right.
- Ours colours the count temporaries first (they claim r27), then obj1, slot1, obj2, slot2.
  The target needs both slots coloured before obj1 and the count temporaries.
  trace.search finds exact answers that each need two renumbering moves, for example slot2 numbered just after the
  second count temporary and slot1 numbered above the first one. As named locals the slots are numbered below every
  temporary, so they are coloured last.
dead ends:
- Shared tail block for the 0x2D7C==0 / !=0 branches instead of a duplicated tail: about 48%.
- Converting the entire effect step to an inline helper combines the two paths.
- The effect step as a `static inline u8` function: not inlined (estimate 514, threshold 512), 45.60.
- The effect search as `static inline findPracticeEffect`: 94.86.
- Narrowing the slot in the shared helper reaches 99.13 here but lowers other scores.
- `u8 slot` declared before `obj`: 98.77. Both arguments as expressions: 98.68.
- obj local with the slot as an expression, or slot local with obj as an expression: 98.85. `objectPtrs[slot]`: 98.68.
worked:
- Use the existing findOrLoadPracticeEffect. Index the object array with the full sum.
  Pass the slot as a byte. The character ID comes from the signed field at +0x252.
- Use a signed slotOwner entry for the -1 sentinel. Read both owner blocks through ModelOwner.
- Declare lineUpInfoStruct as `LineUpInfo[TEAMS_PER_GAME][PLAYERS_PER_TEAM]` (as roster_data.c defines it) and index
  `lineUpInfoStruct[team][k]` directly. This fixes the lineup address order. A `LineUpInfo*` or `u8*` local for the team row keeps the old order.
next: Give each slot a temporary or typed-copy form that is numbered above the count temporaries
(fn_80016710 matched with an `s32` copy of a parameter). Check fn_80014A18 and fn_80015468 after each helper edit.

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
