# main/main/graphics/sprt  (.text 98.57%, 20/23 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| DrawSprite | pending | 99.76 | The merged dirty flag sits in r6 instead of r30; hdr and size swap r27/r29 on the append path. |
| fn_800B251C | pending | 99.06 | Registers only: r5/r6 swap at the layer store; the handle and counter increments in the other order. |
| fn_800B2854 | pending | 84.66 | The target computes the projection column inside the loop; register numbering. |

## DrawSprite
worked:
- Use the GD prototypes and one inline per state update. Keep the dimensions at 32 bits through the draw call.
- The vertex tests are two inlines that return the dirty flag they were given on both paths (spriteCheckColor, spriteCheckCorners). MWCC keeps the compares and drops the branches, as the target does: one `cmplwi` on the first colour, x and y for three corners, x for the fourth, with 0.0f reloaded for each corner.
- `!tex` in the textured test gives the target's `cntlzw`; `tex == NULL` gives `neg` + `cntlzw`.
- `(s32)prim == GX_QUADS` gives the target's signed compare.
dead ends:
- The same tests as plain statements, empty `if` bodies, a dead flag assignment, an empty inline call, `do { } while (0)` with breaks, or inlines that return a constant nobody reads: MWCC removes them all.
- A `for` loop over the four vertices keeps the compares but loads 0.0f once and tests y on the fourth vertex.
- For r30: passing `changed | dirty`, merging before the call, merging inside the inline, one inline nested in the other, the result routed through `changed`, both declaration orders. All leave the merged flag in r6.
- For r27/r29: a block-local size, the command pointer reused for the header.
- All 720 orders of the six local declarations: same code.
- The colour test written in DrawSprite itself as `if (...) dirty = changed; else dirty = changed;` after `changed |= dirty`: the copy appears as in the target but into r6, and before the compare.
- decomp-permuter, 13 minutes at -j 12 from the 99.76 base: nothing usable (best candidate changed behaviour).
- Use a second header pointer for the value after spriteReserve. The reserve can move the display list. This puts the new pointer in r29 and the append size in r27. A probe with the colour test between two copies of the merged expression also put the move at the correct instruction. That repeated expression is redundant. Do not use it as the final source.
next: the probe differs only at instruction indices 449, 511 and 522. The move, load of 1 and comparison use r6 instead of r30. Check the lifetime of the command pointer in the texture update. It also uses r30.

## fn_800B251C
worked:
- Use the pool base as a local. Restore the optional per-layer lengths while walking backwards. Reset the cursor after adjusting the start.
dead ends:
- Separate pointers to each array give a different address sequence.
- The six pool symbols used directly while they are only `extern` at that point: 83.5 (each address is formed on its own).
- One global struct for the whole pool, or the handles plus one struct for the rest: MWCC does not pool one or two objects (86.3, 86.8).
next: registers only (r5/r6 at the layer store, increment order).

## fn_800B2854
worked:
- Copy size to a local after memcpy. Halve the local before finding the second buffer. Initialize both display lists before each projection.
dead ends:
- Computing size / 2 twice lets the compiler reuse the first result. Holding the projection base across the loop drops the second load.
next: the target computes `(type == GX_ORTHOGRAPHIC) + 2` inside the loop; ours hoists it. Retry the size and projection spellings; they were measured on the struct-pointer form.

## Pool addressing
worked:
- The six pool objects are `static` definitions above the functions. MWCC pools them and gives each its .bss offset when a function first uses it; objects no function uses go last, in reverse definition order.
- Six unreferenced leaf accessors, one per object in address order, placed before the first function, give the target layout (0, 0x60, 0x300, 0x340, 0x10C0, 0x1E40) with no symbols.txt change. They have no stack frame, so no extab entry; mwld dead-strips them.
dead ends:
- Definitions at the top without the accessors: first use in selectSpriteRenderState puts lbl_802FEBF8 first.
- `= {0}` initializers move the arrays to .data.

## Open questions
- The .bss pool spans 0x802FE8B8 to 0x803009F8. The 0x40 bytes before the render states (lbl_802FEBB8) have no confirmed type; nothing in the DOL reads them.
- The .sdata2 constants are present in a different order. The target places the signed conversion before the file name.
- Check local declarations of fn_800B21A8 and fn_800B0D28 across game and menus before unifying the headers.
