# main/main/ui/ui_draw  (.text 100.00%, 15/15 functions matched)
Status: complete

## Open questions
- The two updaters with a keyframe loop copy a type 3 record through `keys`, the timeline pointer, which is free after the key search. A separate destination local gives other saved registers (docs/matching/registers.md, "reuse an earlier local for the later live range").
- `drawUIAnimDisc` reads `center.z` and `pt.z` before any write. The source keeps them unset, as the original game does.
- The disc and sprite drawers read bit 0x80 of `UIAnimRecord` byte 0x25 and of `UIKeyframe` byte 0x29 (`u.disc._29`) through `SpriteFlagByte` casts. Neither flag has a field name yet.
