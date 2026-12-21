# main/main/model/actor_util  (.text 100.00%, 8/8 functions matched)
Status: complete

## Data
- lbl_803CB7E8 is the default track's two keys (`ActRelatedKey[2]`: times 0 and 100, weight 100), which lbl_803CB7F0 points to.
- lbl_803CBC68 is a 4-byte `s32` and lbl_803CC5D0 a single 0.5f. symbols.txt had both at 8 bytes, with the padding; their splits now end at the last real byte (0x803CBC6C, 0x803CC5D4).

## Open questions
- fn_80024DB0, fn_80024FA4 and getHandTrackFlags are declared differently in other headers. stadium_framework.h has `void fn_80024DB0(u8*)` and `fn_80024FA4(StadiumModel*, void*, u8*, int)`. model/hand_items.h has getHandTrackFlags(void*). No prototypes were added to model/actor_util.h, and the definitions use void* params.
- ActorBindTargets looks like the C3 DODisplayObj (a position, b colour, c texture, d lighting data) and ActorBindExtra like the skin header, whose lists give extraVal; the types are not shared yet.
- fn_80024FA4 blends an actor's vertex arrays between two keys. For a kind of 8 or more it flushes the previous record's range, as the target does.
- lbl_803CBC68 is added to every integer blend, shifted to the fixed point; nothing writes it.
