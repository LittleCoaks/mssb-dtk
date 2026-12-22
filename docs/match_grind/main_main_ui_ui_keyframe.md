# main/main/ui/ui_keyframe  (.text 100.00%, 5/5 functions matched)
Status: complete

## Open questions
- UIKeyframe (0x50 bytes) and LayoutFrameInfo (File_0x800363d8.h) are the same record: getUIPartRecord copies one out. They could be merged; LayoutFrameInfo has only the fields its callers read.
- Field names come from this unit's arithmetic and from the draw functions in ui/ui_draw.c. Still unnamed: the flagNN bits, UIKeyframe `_1A` (a disc's extra z) and the disc `unk1C`. fn_8000A3EC tests `from->u.disc.unk1C != to->u.disc.radius` before it blends the two radii; fn_8000AF1C compares the radii.
- UIKeyframe.mode, UIKeyframe.renderMode and UIAnimRecord.drawOp are enum-shaped; no enum exists, so the tested values are macros.
- `sinCos` in fn_8000AF1C has a 0x10-byte slot, and fn_8000E764 writes two floats. Why it is four long is not known.
- fn_8000B9C8 (gap function placed by default) relocates a UILayout (ui/ui_draw.h) and is called only from spani_default.c (registerUIContainer, loadUIContainer). It shares nothing with the interpolation functions here; the UILayout handlers in ui/ui_draw.c, which starts right after it, are a closer fit.
- The word at UILayout+0xC is relocated only when unk6 is 0. drawUIAnimElement passes it to fn_8000AF1C as the colour table. UILayout has no field there yet.
- File_0x80035838.h declares `void fn_8000B9C8(void *arg0)`; the definition takes `UILayout *`.
