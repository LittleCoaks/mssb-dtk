# main/main/graphics/sprt  (.text 100.00%, 23/23 functions matched)
Status: all functions matched; not flipped (see Data and flip blockers)

## .bss layout
worked:
- The six pool objects are `static` definitions above the functions. MWCC pools them and gives each its .bss offset when a function first uses it; objects no function uses go last, in reverse definition order.
- Six unreferenced leaf accessors, one per object in address order, placed before the first function, give the target layout (0, 0x60, 0x300, 0x340, 0x10C0, 0x1E40) with no symbols.txt change. They have no stack frame, so no extab entry; mwld dead-strips them.
dead ends:
- Definitions at the top without the accessors: first use in selectSpriteRenderState puts lbl_802FEBF8 first.
- `= {0}` initializers move the arrays to .data.

## Data and flip blockers
- .sdata2 75%: the signed int-to-float bias (lbl_803CCF38) comes second in the target, after fn_800B1188's 1.0f and before "sprt.c", which spriteReserve first creates in DrawSprite. No function in that range converts, so the original had one there that mwld stripped.
- Trial flip, not committed because objdiff then shows extab below 100: `setSpriteProjection` as a plain `static` defined after fn_800B1188 (fn_800B27DC and fn_800B2854 inline it), fn_800B1188 using a `setSpriteOrthoProjection` inline that stores `GX_ORTHOGRAPHIC` and column 3, `SpriteVertex lbl_803C8A24[510];` in place of the extern, and `Object(Matching, ..., extra_cflags=["-cpp_exceptions on", "-common on"])`. Every function and .sdata2 at 100, extab 96.77 and extabindex 0 (the stripped copy's entry, as in graphic.c), sha1 4 files OK with the unit linked. An unreferenced plain static that converts an `s32` in the same place gives the same scores.
- lbl_802FEBF8 and lbl_802FF978 are probably one 48-entry array: the code reaches the second half as `&lbl_802FEBF8[idx] + 24`. Merging them in symbols.txt (0x1B00) would drop the spritePrevStates accessor.
- The `.bss ... common` range at 0x803C8A24 (lbl_803C8A24, 0x27D8 bytes, read only by fn_800B13C0) is still `extern` here. 510 vertices fill it exactly, but the size may include other unreferenced common objects (inflation bug, docs/common_bss.md).

## Open questions
- The 0x40 bytes before the render states (lbl_802FEBB8) have no confirmed type; nothing in the DOL reads them.
- Check local declarations of fn_800B21A8 and fn_800B0D28 across game and menus before unifying the headers.
