# main/Unknown/particle_effects  (.text 99.09%, 47/69 functions matched)
readability pass pending: fn_800340F4, fn_80034120, fn_800335EC; GX enum names in every draw function except minigamesGXStuff, fn_80033CC8 and fn_80033B58 (codegen-neutral, do in one sweep)

The remaining functions have previous attempts. The unit also needs its own data before it can flip to `Object(Matching)`: .data, .bss, .sdata and .sbss are 0% (lbl_803CBC70..lbl_803CBC84 and the tables are not defined in C), and the float constants are `@NNN` pool entries, not the target's named `.sdata2`/`.rodata` symbols. Several matched functions differ in objdiff only by those names. Other sections: .rodata 85.33, .sdata2 93.15, extab 99.57, extabindex 99.28.

Functions are defined highest address first (`-inline deferred`), after the static inline helpers, the data and a forward-declaration block for all 69 functions. Insert new code at its address position. Each function that was inside a `#pragma dont_inline` range has its own on/reset pair; fn_800332B8 must stay `dont_inline` (callers lose 25 to 60 points when it inlines).

| function | status | pct | what is left |
|---|---|---|---|
| fn_800328E0 | exhausted | 92.42 | corner stores through a second base register (gfx+0x1410); store order; registers |
| fn_80027968 | exhausted | 94.51 | `divwu` by 7 for the hop count; prologue frame; gfx+0x90 pointer form (3052 vs 3012) |
| fn_80031F34 | exhausted | 96.92 | `slwi` scheduled before `li r3,0x20` at the alloc call |
| fn_8003414C | exhausted | 97.00 | target keeps viewA and the quad pointer in registers; ours folds stores to r31+offset |
| maybeTexOrSpriteRelated | exhausted | 98.18 | frame 0x10 larger and one more saved register; quad/q kept apart (1432 vs 1436) |
| fn_8002B014 | exhausted | 98.19 | inlined sort's `n = count` copy before the alloc; list B link/removedTail registers |
| allocParticleEffect | exhausted | 98.25 | `mr` copy of fn_800337CC's result into g (308 vs 312) |
| fn_80031034 | exhausted | 98.32 | stack layout; node r17 vs r23 after the sort; quad-base folding |
| fn_800332B8 | exhausted | 98.45 | angle spilled to the stack across PSVECCrossProduct; `mr` before the last lookup |
| fn_80030470 | exhausted | 98.65 | inlined linkNewGroup: constant order and the insert pointer register |
| fn_8002B400 | exhausted | 98.78 | node[0x4E] zero from delay's register; delay/node register swap (1020 vs 1016) |
| fn_80030D88 | exhausted | 98.80 | arg copy `mr r5,r4` scheduled after the count load |
| fn_80029CC8 | exhausted | 98.84 | stack layout: proj at 0x34, texObj at 0x40 (target texObj 0x34, proj 0x54) |
| spawnPeachStarEffect | exhausted | 98.89 | angLo/spread FPR swap; one schedule difference in the size block |
| fn_80028F48 | exhausted | 99.02 | node r24 / prevTex r27 swapped against the target |
| spawnDaisyStarEffect | exhausted | 99.15 | lifeLo/lifeRange/delayLo registers; float callee-saved groups; spill slots |
| fn_80026998 | exhausted | 99.64 | linkNewGroup result copy (1220 vs 1216) |
| fn_8002D82C | exhausted | 99.67 | colour-step loop registers (i/node/byte pointer) |
| fn_8002AC68 | exhausted | 99.81 | 0.5 constant in f6 (target f5) |
| fn_8002ECA0 | exhausted | 99.86 | alive (target r28) and link (target r25) swapped |
| fn_800317C4 | exhausted | 99.94 | f20/f21 swap between the sin and cos values |
| fn_8002C56C | exhausted | 99.98 | one `add` with swapped operands in the `total` sum |

## fn_800328E0
dead ends:
- Corner block as `setQuadCorners(Vec*, w, h)` inline: 91.38 (not kept). Node loaded after the quad assignment: 89.76.
- Quad pointer initialised at declaration, `qp = quad` before the loop, first store via gfx->quad: no change.
- Nested 2x2 vertex loops: 75.3. drawQuadVerts is kept (+0.16).
- `s32 i`: 91.09. `u32 i` scores higher and is kept, though the target compares signed (cmpwi).
next: find what makes the target hold gfx+0x1410 in its own register (r29) for corners 1..3, e.g. a struct-typed local for the quad buffer.

## fn_80027968
dead ends:
- Every C form of the hop count divides by a constant through mulhw/mulhwu: u32 q, u32 hops, a `period = 7` local, `while (m--)`, `q += hops * -7` (93.81), a divCount(a, 7) helper as static or static inline. See docs/matching/unsolved.md.
- Half read straight into the vertices: 87.09. No second half computation: 91.71.
worked:
- `cur = *(u8**)(node + 4)` read before the node[0x59] ring update (from fn_80028628): 93.84 to 94.09.
next: a non-constant divisor read from memory (struct field or non-const static) is untested. Also open: target keeps gfx in r27 and the identity blob base in r20 with a 0x10 smaller frame, and walks pts/colors/widths with `addi` from gfx+0x90 (ours copies with `mr`).

## fn_80031F34
The stand-alone copy of the depth sort; fn_8002B014 inlines it twice and fn_80031034 and maybeTexOrSpriteRelated share its body through `sortNodesByDepth(head, count, Mtx)`.
dead ends:
- Allocation size as n * 16, count << 4, count * 8 * 2, (u32)count * 16: same.
- `n = count` inside the if: fn_8002B014 98.19 to 99.42, this function 96.92 to 96.00. Rejected trade (checked in check-ins 40 and 44).
- Early return guard: 97.38 here, fn_8002B014 94.48.
next: none. A spelling that gives the stand-alone the early copy and the inlined copies the late one was not found.

## fn_8003414C
dead ends:
- Translation zeros reversed, chained, through an MtxPtr: same. Copy-and-clear inline around PSMTXCopy: same.
- q++ pointer walk 92.00; q initialised at its declaration 88.51; inline building and transforming the quad: 92.75.
worked:
- multVecArray(Mtx, Vec*, n) inline for the transform loop: 94.55 objdiff, 97.0 report.
- Literals lose here (each line -2 to -3.5): this function reads the named constants lbl_803CC650/lbl_803CC5F0.
next: none. Same unsolved pattern as maybeTexOrSpriteRelated (first quad store off the gfx base, the rest off a pointer register).

## maybeTexOrSpriteRelated
dead ends:
- Sort through sortNodesByDepth / fn_80031F34: 91.79 to 96.70. The sort is written out here (no inner count re-test or copy in the target).
- drawQuadVerts: 97.75 to 97.03. TextureBody index form: -1.65 (the target uses lhzx here).
- Corner stores through gfx->quad or q in any split: the compiler still folds every store to gfx+offset.
- tlutObj and sort temp declaration positions: no change.
worked:
- Per-node `q = gfx->quad` used by the transform and walked by the vertex loop; `s32 alive = 0` first; sort `Vec tmp` at function scope after texObj.
next: target frame is tlutObj 0x10, sort temp 0x1c, texObj 0x28, size 0x90 with r21 saved, and quad held in r30 across the loop. No form reproduced the extra 12-byte object.

## fn_8002B014
dead ends:
- One shared inline for the two list loops: does not apply. The lists decrement different count fields and call different callbacks directly.
- Removed-list init orders in both lists, a count local passed to the sort, block-local link/removed: 97.05 to 98.19. Sweep: 29 variants, nothing.
worked:
- u32 count (keeps the inline's own signed count test, as the target): 97.05, size 1004.
- List B `removedHead = removedTail = NULL`: 98.19.
next: none without the rejected fn_80031F34 trade.

## allocParticleEffect
dead ends:
- linkNewGroup written out by hand: 97.92. linkNewGroupOrNull, or the call passed straight as the argument: 93.70. `g = lbl_803CBC80; if (fn_800337CC(g, ...) == NULL) return NULL;`: 95.71, 90.45 with linkNewGroup. A void linkNewGroup: 93.0.
next: none. The copy is fn_800337CC's result into g; the target keeps lbl_803CBC80 (r12) as g throughout.

## fn_80031034
dead ends:
- Corner stores through gfx->quad 97.77, also the MultVec loop 95.88, no quad pointer 95.25, quad set inside the loop 97.51, a setShiftedQuad inline: same.
- All 24 orders of tlutObj, sort temp, shift, half: 97.34 to 97.36. Shift filled before half 96.31.
- TextureBody index form 97.11; multVecArray for the transform 96.82.
worked:
- sortNodesByDepth with an `Mtx` parameter (gfx->viewB here): 97.17.
- Half-size as one ternary then `if (off > 0) off = -off;`: size 1936 = target (the target copies the temp with `fmr`).
- removedTail cleared before removedHead; base/tex declaration swap; drawQuadVerts.
next: none. Target stack low to high: tlutObj, sort temp, shift, half, texObj; ours temp, half, shift, tlutObj.

## fn_800332B8
dead ends:
- `volatile f32 angle` reproduces the spill (98.73) but is not plausible source. Not kept.
- Rotation block as a static inline: 89.38 inside the dont_inline region (becomes a call); defined above the region 97.89; quaternion-only inline 97.95. acos after the cross product 93.76.
- b as a ternary 97.31. `out->x *=`: same.
worked:
- PSVECMag truth tests; `a = (hi1 != lo1) ? a + rand() % span : a`; Vec declarations cross, up, copy. Frame layout now matches.
next: none. The target spills angle to 0x14(r1) across PSVECCrossProduct (ours keeps f30) and copies b with `mr r0,r29` before the last lookup.

## fn_80030470
dead ends:
- linkNewGroup body variants: for-loop insert 93.94 (also costs fn_80026998), link through succ 96.85, prev/succ swap: same.
- Separate ng local 95.60; nested call or linkNewGroupOrNull: same. Sweep: 11 variants, nothing.
next: none. Inside the inlined linkNewGroup the target schedules `li 1` before `li 0x11` and holds the insert pointer in r12 (ours r30).

## fn_8002B400
dead ends:
- node[0x4E] = delay with every init spelling (`delay = i = 0`, `i = delay = 0`, separate, at declaration, after base1): 97.42 to 97.62.
- Block-local node for loop 2, a for loop: same. Sweep: nothing.
worked:
- desc fields signed (divw); second loop's angle steps by 1 and delay by 2 (behaviour fix); loop 1 do/while.
- Loop 1's 0x48 store written `= delay` with `delay = i = 0;`, and `s32 delay` declared before `s32 i`: 98.70.
next: none. Target zeroes node[0x4E] from delay's register r30; delay r29 vs r30 and loop-2 node r30 vs r29.

## fn_80030D88
dead ends:
- Count guard as an enclosing if, `!(count <= 0)`, a count local (96.64, 97.22 at the call), Vec* locals from the s32 args (98.74), a cfg local: no gain.
- Vec* parameters: fn_80027968 drops 93.84 to 93.73, so the s32 spelling stays.
worked:
- id parameter s32 (target re-truncates with clrlwi; callers declare int): 98.80.
next: none. The target copies arg2 to r7 and loads the count through it; ours schedules the arg1 copy after the load.

## fn_80029CC8
dead ends:
- proj declared first, after texObj, after eye, last, block-scoped: 98.40 to 98.44 (proj still lands below texObj). proj inside the corners struct: 97.38.
- Texture setup as an inline helper: 98.06. `proj.z = 0` before the perp stores: 98.30. A `Vec* perp` pointer: same.
worked:
- Projection depth is p.z (behaviour fix; the old draft read an uninitialised local).
- perp and quad as one `struct { Vec perp; Vec quad[4]; } corners` (the target holds &perp and &quad[1..3] in registers): 98.44. `scaleA / 2.0f`.
next: none. Target frame: tlutObj 0x10, p 0x1c, eye 0x28, texObj 0x34, proj 0x54, corners 0x60.

## spawnPeachStarEffect
dead ends:
- `f32 spread` declared first 98.57, after angLo 98.54, before sizeLo 98.54, last 98.68, after radius: same. spread computed before PSVECSubtract: 93.67.
worked:
- Locals in the target's stack-slot order; angLo first and angRange after radius; cs/sn lookups in locals before the radius stores; `radius = 1.4142135f * ((lo + range * rand / 32767) / 2.0f)`.
next: none. angLo and spread swap f19/f26.

## fn_80028F48
dead ends:
- Texture block as a call to fn_80033B58(base, idx, 0, 0): 98.23 here and worse at every other texture site. The blocks are written out.
- Sweep: 85 variants; node/prev*/tex init order: 6 variants. Nothing.
worked:
- Returns `count == 0` (behaviour fix). Single `link = node;` at the loop bottom with `continue` after the removal. Alpha step read through `*(s8*)(node + 0x3D)` in both the test and the add. `hc = size * 0.5f; hs = hc * sin; hc = hc * cos`.
next: none. node r24 vs r27 and prevTex r27 vs r24, a pure swap.

## spawnDaisyStarEffect
dead ends:
- Float declaration orders: fully reversed 78.59; c/d/pos first 78.75; rad/c/d/pos first 78.27; a/b group last 98.84; turn group last 89.55. Whole list reversed or each group moved first/last (19 variants): 98.65.
- 24 orders of the life/delay declarations: inert. Angle as `2048 * (val / 360) + 0.5`: 98.07.
worked:
- velRange, velLo, scaleLo declared first and `sign` last; cs/sn locals; the radius form from spawnPeachStarEffect; ranges from the lo locals (`lifeRange = c[10] - lifeLo`).
next: none. Very order-sensitive; the current order is the best seen.

## fn_80026998
dead ends:
- linkNewGroupOrNull in the new-group branch (with ng, g, found, nested): 98.68. Single-exit fn_800337CC: costs fn_8002955C/fn_8002C2D0. Calling allocParticleEffect: identical code.
worked:
- Block-local `ParticleGroup* ng` for the new-group branch: 99.57.
- `if (linkNewGroup(ng, ...) != NULL) initSparkNodes(ng, src);`: 99.64.
next: none. The target keeps the group in r8 and zeroes r8 on the null path; ours `li r3,0` / `mr r3,r8`.

## fn_8002D82C
dead ends:
- Colour clamp as a stepColorChannel inline: same; with a literal 3 for the trailing call 99.23. `s32 i` first or last: same. Float steps by index with `+=`: 95.82. Sweep: 53 variants, nothing.
worked:
- node[0x4F] read at each corner; `Vec eye` declared before `GXTlutObj tlutObj` (stack now matches).
next: none. Colour loop: target i r4, node r5, byte pointer r6; ours r6/r4/r5.

## fn_8002AC68
dead ends:
- `0.5f * x`, a `half` local 99.51, w before h 99.46, `-(x * 0.5f)` 97.86, nw/nh locals, one of h/w as a local (99.51 / 99.42), z stores first 99.40.
- drawQuadVerts: 99.19 (not kept).
worked:
- `s32 idx = item[0x4D]` with the TextureBody index form; x/z corner stores first, then y in reverse; corners read straight from the item.
next: none. 0.5 lands in f6, target f5.

## fn_8002ECA0
dead ends:
- drawQuadVerts does not apply (8 vertices, run-time primitive). TextureBody index form 97.66.
- `alive++` before `link = node`: same; life test inverted 97.76; alive first 98.67; `continue` with a duplicated `node = *link` 98.68; `while ((node = *link) != NULL)`: same. Sweep: 55 variants.
worked:
- idx read right after base; declarations node, link, removedHead, removedTail, alive.
next: none. alive (target r28) and link (target r25) swapped.

## fn_800317C4
dead ends:
- Declaration orders of s/co/sinV/cosV: inert. Lookups in swapped order 93.56. `vel * sinV`: 99.78. Cos before sin 93.5; lookups inlined at the stores 71.3.
next: none. The sin table value lands in f21 (target f20).

## fn_8002C56C
dead ends:
- All six orders and both associations of the three halfword terms in `total`: 99.75 to 99.79. `0x42 + 0x44 + 0x46` fixes the add but swaps the two loads.
- `total` declared first or before elapsed 99.71; u32 total; total before rem: same.
next: none. One `add r26, r8, r9` with swapped operands.

## Open questions
- Particle group type ids (0xF, 0xC, 0xA, 9, 6, 5, 4, ...) and priorities (0x80, 0x11, 0x12, 0x10) are enum-shaped; no enum exists.
- ParticleNode field names beyond pos/vel/acc/size/color are guesses from use; _28.._34 are unknown. The type-9 and type-0xA groups have no payload struct (raw +0x18/+0x24/+0x30/+0x40).
- `((u8*)&g_d_GameSettings)[0x55]` has no named field.
- lbl_803C5090 (fn_8002852C) is the fog/lighting block that debug/rep_0610.c views as a local `DbgFog`; no shared type.
- Caller prototypes differ from the definitions in harmless ways: fn_80027674 and fn_80031CA4 take s32 where callers pass pointers; debug/rep_0610.c declares fn_800330CC's float parameters in another order.
