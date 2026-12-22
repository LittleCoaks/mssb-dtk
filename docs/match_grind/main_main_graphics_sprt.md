# main/main/graphics/sprt  (.text 100.00%, 23/23 functions matched)
Status: complete

## Build flags

The unit builds with `-inline deferred` and `-common on` as well as `-cpp_exceptions on`, and defines its functions in
reverse address order. Keep new definitions in that order.

- `-inline deferred`:
  - The .bss layout comes out of plain definitions. MWCC lays the six static objects out in reverse definition order,
    so lbl_802FEBB8, which no function references, sits in the middle as in the target. At `-inline auto` the same
    definitions come out in first-use order with lbl_802FEBB8 last. Moving them below their users fixes that order but
    loses the shared base register (flushSpriteLayers 84.9, initSpriteSystem 80.4). Only six unreferenced accessor functions
    gave both.
  - setCurrentSpriteProjection and setSpriteZMode come later in `.text` than clearSpriteLayerZ and are inlined into it. `-inline auto` inlines
    only an already defined function. This alone does not prove the flag: shared `static inline` helpers defined above
    all three match at `-inline auto` too.
  - movie.c and sound.c, a few files earlier in the link, use the same flag.
- `-common on`: the split owns a common `.bss` object, spriteFanVertices (0x803C8A24-0x803CB1FC), as movie.c, graphic.c and
  controller.c own theirs (docs/common_bss.md). Only drawColoredSpriteFan uses it. The unit's other `.bss` objects are `static`.

## The inferred helper and extab

objdiff shows extab at 96.77 and extabindex at 0. The plain static `setSpriteProjection` gets an out-of-line copy with
its own extab entry, which mwld dead-strips (the DOL is byte-identical). graphics/graphic and model/model have the same
case.

- The target's .sdata2 has the signed int-to-float constant (lbl_803CCF38) after clearSpriteLayerZ's 1.0f and before
  DrawSprite's "sprt.c". No function in between converts, so a stripped function did.
- The helper must stay a plain static, defined between DrawSprite and clearSpriteLayerZ. Its name and signature are ours. Its
  body is the code setCurrentSpriteProjection and initSpriteSystem share.
- An int-to-float conversion needs a stack frame, and a function with a frame gets an extab entry. Measured without
  success:
  - `inline`, `static inline`, `extern inline` or `__inline`, defined at the top of the file or in place: no copy is
    compiled, extab 100 but .sdata2 75.
  - The plain static at the top or the end of the file, or on the other side of clearSpriteLayerZ: .sdata2 67 to 75.
  - An unused or dead conversion in DrawNullSprite or clearSpriteLayerZ: removed before the constant is made, .sdata2 75.
  - An uncalled static with a conversion, in the right place: same scores as the helper.

## Open questions
- 510 vertices fill spriteFanVertices's 0x27D8 bytes exactly, but the size may include other unreferenced common objects
  (inflation bug, docs/common_bss.md).
- spriteStates and previousSpriteStates are probably one 48-entry array: the code reaches the second half as
  `&spriteStates[idx] + 24`. Merging them needs a symbols.txt change (0x1B00).
- The 0x40 bytes before the render states (lbl_802FEBB8) have no confirmed type; nothing in the DOL reads them.
- Check local declarations of setSpriteZPreset and setSpriteLayerSizes across game and menus before unifying the headers.
