# main/Unknown/File_0x800a7568  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- LoadState.cancel at +0x714 aliases a volatile u16, two u8 flags and two s8 bytes. The loader reads the state and completion as unsigned bytes. Other clients read completion as signed. The original type is unknown. See main_Unknown_dvdsys.md for the state transitions.
