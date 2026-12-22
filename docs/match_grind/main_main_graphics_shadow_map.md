# main/main/graphics/shadow_map  (.text 100.00%, 21/21 functions matched)
Status: complete

## Open questions
- computeShadowBoundsFromFrustum matches with `pts[0].y = 0.0f;` written before the four half extents and the rest of point 0 after them. The early zero store is what puts the zero constant in f31 ahead of the parameters; the half extents must be computed near x, near y, far x, far y. The original statement order around that store is not known.
- initShadowMaps reads the word at drawShadows +0x04 as the texture buffer pointer table and the word at +0x10 as the TLUT data; ShadowState has no fields for them (`_01` and `_10` cover the bytes), and the floats at ShadowCamera +0x24 and +0x28 are separate values inside `_24`. Naming them is a shared-header change.
- The shadow callback at +0x18 gets the address of a local actor table pointer in r3. At the call, r4 holds the shadow state. The registered callback shadowMapBeginCallback ignores both. Check for other consumers before relying on the second parameter.
- drawActorTableShadows matches only with a typed local copy of the table made through a `(void*)` cast and declared before the counter. A plain parameter puts the table below the counter (r28 and r29, target r29 and r28). The original parameter was probably `void*` or another pointer type; changing it means changing the prototype in include/main/graphics/shadow_map.h, after which the cast can go.
- Readability pass not done for: fn_800BDEA0, drawModelShadow, addShadowBoundsPoint, fn_800BEB3C, getShadowTexMtx, isShadowMapEnabled, GetDrawShadows, DrawShadows, setShadowLightDir, setShadowUpFlipped, loadShadowTlut, setShadowCopyCallback, fn_800BF048, fn_800BF058, getShadowState.
