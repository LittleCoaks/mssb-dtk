# main/main/model/model  (.text 100.00%, 108/108 functions matched)
Status: complete

## Scale matrix copies

The [matrix split](../splits.md#model-y-scale-matrices) preserves the four exact copies.
A const declaration in this file moves the loads in applyYScale14Over15, billboardModelBone,
makeBillboardMtx and makeBillboardRotation. Check those four functions before changing the external types.

## Function order

model.c is built with `-inline auto`, so functions are emitted in source order. All functions are defined in
ascending address order after the file's types, data, macros and helpers, with a forward-declaration block.
Function-scoped macro views are re-applied around each function. Keep new definitions in address order.

## Open questions
- objdiff shows extab 99.42% and extabindex 0%: the plain static `fadeColorChannel` gets an out-of-line copy with its
  own extab entry, which mwld dead-strips (the DOL is byte-identical). The target's .sdata2 has the u8/u32-to-float bias
  between billboardModelBone's 0.0f and LoadModel's "model.c", and no function there converts, so a stripped function did.
  The helper must stay a plain static between makeBillboardRotation and LoadModel. Its name and shape are ours (from
  drawActorShadow's fade). graphics/graphic has the same case.
- drawShadowMap tests `if (mag)`: comparing with a 0.0f literal swaps the fcmpu operands (99.94).
- The practice effect step is two inline functions. As one, its inline cost is 587 against the limit of 512 and it
  stays a call.
- fn_80011000, fn_80011140 and fn_800111B4 touch only screenTextArray / TextBank (font-page textures, block and channel
  clear, TextBank relocation called from menus text code); they read like text_init.c code (text_init.c ends at
  0x80011000), not model code. The split was moved on hugeAnimStruct evidence, which only the other three show.
- hugeAnimStruct+0x64 is now `actorTables[1]` (25 entries, BALL_MODEL_COUNT); attachPropToBone36 uses entries 21 + hand
  (hand 0-3, 4 = clear): the 21 is enum-shaped, no enum exists.
- screenTextArray+0x780..0x797 is now unk780 (file of four offsets), unk784[4], unk794; TextBank+0 is `u16 count`.
- HA_SLOTS.flags is s8 now (every read was already cast to s8; stores write -1). releaseFielderObjects and releaseAnimObject matched.
- The byte at `*HA(0x307A)` is compared with 0, 3 and 5 (a mode value); no enum exists.
- hugeAnimStruct.loadState takes the values 1-6 in loadSingleCharacter, loadMinigameCharacter and practice_loadAllGraphics; no enum exists.
- ballModelFileSets: symbols.txt size 0x54, but initBallModels reads 25 entries. One table or two is not provable.
- Literals left: 13 object slots, 54 characters, 19 files per character, handPoseBlocks sentinels.
- Reference: nlopez99/mssb-decomp 407dbcb, src/static/model.c (drawScene3D is fn_8001E784 there).
