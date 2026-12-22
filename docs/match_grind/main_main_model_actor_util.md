# main/main/model/actor_util  (.text 100.00%, 8/8 functions matched)
Status: complete

## Data
- defaultMorphKeys is the default track's two keys (`MorphKey[2]`: times 0 and 100, weight 100), which defaultMorphTrack points to.
- morphBias is a 4-byte `s32` and lbl_803CC5D0 a single 0.5f. symbols.txt had both at 8 bytes, with the padding; their splits now end at the last real byte (0x803CBC6C, 0x803CC5D4).

## Open questions
- advanceMorphTrack, applyMorphTrack and getHandTrackFlags are declared differently in other headers. stadium_framework.h has `void advanceMorphTrack(u8*)` and `applyMorphTrack(StadiumModel*, void*, u8*, int)`. model/hand_items.h has getHandTrackFlags(void*). No prototypes were added to model/actor_util.h, and the definitions use void* params.
- ActorBindTargets looks like the C3 DODisplayObj (a position, b colour, c texture, d lighting data) and ActorBindExtra like the skin header, whose lists give extraVal; the types are not shared yet.
- applyMorphTrack blends an actor's vertex arrays between two keys. For a kind of 8 or more it flushes the previous record's range, as the target does.
- morphBias is added to every integer blend, shifted to the fixed point; nothing writes it.
