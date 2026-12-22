# main/main/ui/spani_default  (.text 100.00%, 27/27 functions matched)
Status: complete

## Open questions
- getUIContainerSlot is the out-of-line findTextureContainerSlot (a TEXTURE_TAG_COUNT-entry scan). The report still names it getUIContainerSlot.
- initUISystem's render-pass table values 9 to 0xD, the layer bounds 0xF, 0x15 and 0x16 in updateAndDrawUIRecords, and the getUIPartRecord frame numbers have no enum.
- fn_80036C88 (rebalances 0x17 pass sizes to 0x22800 total) was placed here by the default split rule (splits 2026-12-10). Supporting evidence for this unit: 0x17 is initUISystem's render-pass count and 0x22800 is half its 0x45000 spriteBufferMemory buffer. Its only caller is game_rel_entry.c, whose header declares it `void fn_80036C88(void*, void*)`; the definition here returns BOOL and takes s32*. The 0x17, 0x22800 and 0x1800 values have no names.
- lbl_800F78E0 (0xC0 bytes in symbols.txt) is four Mtx objects here: uiProjIdentity, uiProj511, uiProj2, uiProj256. The names are ours, from their values.
- LayoutFrameInfo.unk4 is tested against 0 in setUIPartTexture before the texture index is replaced; its meaning is unknown.
- ui/ui_draw.c reads the same element and part tables through its own UIPartList, with 0x28-byte records for layouts whose unk6 is 0. The two sets of types could be merged in a header.
