# main/main/model/hand_items  (.text 100.00%, 5/5 functions matched)
Status: complete

## Open questions
- Param type `CharacterStateActor` is a local draft in include/main/model/hand_items.h. Its layout agrees with the debug REL's `DbgActor` (0x27C pool object of `hugeAnimStruct`: 0x30 pointer, 0x62 halfword, `partIdx` at 0x162, 0x252/0x254 s8, 0x25A/0x25B/0x278 u8); unify once a main-DOL type for that object exists.
- `a->_030` points at a block with two 0x64-byte hand-track records at +0x10 and +0x74 (enable byte at +0x4D of each); no repo struct, raw offsets kept.
- `getHandTrackFlags` (0x80024D2C) has no repo prototype; declared locally as `u32 getHandTrackFlags(void* hand)`.
- `specialBatAttachSlots` (.data 0x800FC388) declared `u16 [4][2]`, indexed Petey 0, Goomba 1, Paragoomba 2, Monty 3 (same slots as `initSpecialHandBones`' constants). Still owned by dtk's auto data unit; this unit has no .data, so which TU defines it is unproven.
- Hand-track flags 0x20000000 (Goomba) and 0x10000000 (Bowser Jr, updateBowserJrHandParts), part ids partIdx[75]/[76] (Bowser Jr), `_062` range 0x69..0x74 / -1, the player-index threshold 9 and the part ids 20/26/60/61/74/75 have no enum; literals.
- Callers in model.c declare `updateSpecialBatAttach(void*, void*)` and `initSpecialHandBones(void*, void*)` returning void; the real ones take one argument and `(actor, ActorObjectEntry*)` returning s32 0. Prototypes not added to the header because model.c's externs would conflict.
