# main/main/model/model  (unit 99.95%, .text 99.95%, 106/108 functions matched)
readability pass: done for setupStadiumLights and the six functions matched on 2026-12-10 (fn_8001196C, fn_80011BE4, fn_80014A18,
fn_80015468, fn_800177B4, fn_8001F16C) and for fn_80011140, fn_800111B4, getAnimObjectActor, fn_80011358, LoadModel,
applyOrClearCharacterAnimation, applyCharacterAnimation, updateModelAnimations, loadCharacterHandItemSets,
resetGameStadiumStateOnExit, animateModelArmsGlovesBats and fn_8001F8A4. Older matches are not recorded per function.

| function | status | pct | what is left |
|---|---|---|---|
| practice_loadAllGraphics | pending | 99.07 | Slot and effect index registers swap. The lineup address uses a different load order. |
| fn_80016710 | pending | 99.58 | r29/r30 swap in both effect paths |
| setupStadiumLights | matched | 100.00 | Indexed lights and typed effect updates |

## Scale matrix copies

The [matrix split](../splits.md#model-y-scale-matrices) preserves the four exact copies.
A const declaration in this file moves the loads in applyYScale14Over15, fn_800116DC,
fn_800117CC and fn_800118AC. Check those four functions before changing the external types.

## practice_loadAllGraphics
dead ends:
- Shared tail block for the 0x2D7C==0 / !=0 branches instead of a duplicated tail: about 48%.
- Converting the entire effect step to an inline helper combines the two paths.
- Narrowing the slot in the shared helper reaches 99.13 here but lowers other scores.

worked:
- Use the existing findOrLoadPracticeEffect. Index the object array with the full sum.
  Pass the slot as a byte. The character ID comes from the signed field at +0x252.
- Use a signed slotOwner entry for the -1 sentinel. Read both owner blocks through ModelOwner.

next: Keep the slot in r27 across the effect load. The first path uses r25 for the effect
index. The second path uses r26. Check fn_80014A18 and its neighbors after each helper edit.

2026-12-10: the effect search as `static inline findPracticeEffect` 94.86.
## fn_80016710

The practice path uses effect 0. Other modes use the slot number.
The target keeps the model data address in r30 for practice and in r29 for the other modes.
The slot offset uses the opposite register.

worked:
- A signed 16-bit character ID in loadSlotEffect fixes the order of the effect address and model data load. The table index and stored ID are still bytes.
- Store the effect through poolObjects[slot]. This also matches fn_80016344, which shares the helper.

dead ends:
- A separate slotOffset after the file check gives 99.86 here but lowers fn_80016344 to 99.84.
- Saving the effect pointer across actRelated instead of indexing the array again lowers both scores.
- Splitting the two paths into separate helpers leaves six or nineteen register differences. The permuter found no exact match in five minutes.

next: Check the lifetime of the slot offset in the variable-index path. Compare both callers after each change.

## setupStadiumLights

Pass the overlay index to `PMEffect.update`. All three calls keep the zero-extended index
in r3. The old untyped call put the effect table address there. Keep the index local to
each loop and the entry pointer in the caller. Use an int for the scissor mode.
Read the light inputs by index and pass the color by value to the inline helper.
Use `drawActorEntry` with the view expression in `fn_8001E488`. Both functions match.
Comparison reference: nlopez99/mssb-decomp 407dbcb, src/static/model.c, fn_8001E784.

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
