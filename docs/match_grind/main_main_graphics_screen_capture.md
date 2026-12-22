# main/main/graphics/screen_capture  (.text 100.00%, 9/9 functions matched)
Status: complete

## Open questions
- screenBlurState is declared as DbgFog in include/debug/character_viewer.h, with 6 fields known. The UIBlurState layout in this file is fuller (width and height at 0x10 and 0x12, textMode 0x18, repeat 0x19, tint 0x1A to 0x1C, flags 0x1D). A shared header would be better.
