# game/game/camera/camera_script  (.text 99.93%, 53/54 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_FCF24 | pending | 97.37 | ctx and the unkStructPtr address swap r3/r4 (address is a code-generation temporary); first ctx->_001C load in branch 1 numbered after the weight constants; branch 2 loads 4.0f through an extra addi and its FPRs differ |

## fn_3_FCF24
dead ends:
- Weight statement order inside each branch (all 24 orders per branch, before and after the getter): current order is best. The pool order also pins the first use of 3.0, -3.0, -1.0, 4.0, 6.0 in branch 1.
- Local declaration order (all 120 orders of ctx, j, i, k, total; again with the getter): no gain.
- Weight declaration orders other than w1, w0, w2, w3 (all 24, again with the getter); weights declared again inside branch 2 (all 24 orders): 93.84 at best.
- t spellings: implicit count conversion, two float locals, t3 = t * t2 (no change or lower); t3 = t * t * t 89.86; CTX->_0038 in t 89.97; f32 count local (no change); an inline ratio helper (int, f32 or ctx parameters) 89.6 to 91.2 and keeps the folded bias load.
- Equality check by direct index: no change. ctx->_0128 for the store 87.24, for the read 87.90 (diff).
- With the getter: each single ctx-> to CTX-> or CTX-> to ctx-> swap (best 94.59); camCtx() in every CTX use, in the k loop, or for either _0128 access (no change); getter shapes (via `&unkStructPtr`, a local, a parameter): no change; a getter that returns `&unkStructPtr` or `&CTX` drops the addi bias form again (92.62); an explicit `lbl_3_common_bss_DE94_s* s = &unkStructPtr` local 91.87 (93.79 with the getter); ctx assigned after the declarations: no change.
- k-loop body as an inline point-copy helper (ctx and index): no change; helper on CamPoint/CamScriptKey pointers 67.56; `int n = i + k` 94.57.
- Whole body as a static inline taking ctx: not inlined (2.63).
- Branch 2 respellings: `(2.0f * t2 + -1.0f * t3) - t` 92.97, `t + (4.0f * t2 + -3.0f * t3)` 95.63 but evaluates w2 in another order (rounding differs), not kept; other operand orders no change.
- tools/match_sweep.py with the getter in place: no improvement (logged in the sweep file).
- unkStructPtr address in a named local or a `camMgr()` getter (with or without a cast, `mgr->_0000->` for every CTX read): 96.36. Code generation builds the address in new lis/addi temporaries, copies it into the local with `mr`, and copy propagation replaces the local with the temporary.
- A discarded `camCtx();` or `(void)CTX;` before ctx is assigned: removed before code generation, no change.
- `CamPoint* p = &ctx->_001C[i]` before the weights: used in all five branch-1 stores 91.40 (p stays in a register, no reloads); used only in the first store 97.29, which gives the target's branch-1 GPRs but is not a natural form, and its `add` puts the base first (`add r23, r28, r7`, target `add r23, r7, r28`; `ctx->_001C + i` and `i + ctx->_001C` give the same); the same in branch 2 93.97.
- Inline B-spline helper taking t, t2, t3 and the four point values, called for each component: 94.19 (weights in the return expression), 94.11 (products reversed), 94.52 (weights as helper locals). The point loads then come before the weight constants as in the target, but the point loads, 3t and 1.0f take other FPRs.
worked:
- w0..w3 declared once at the j-loop scope and shared by both branches: 87.89 -> 92.26 (diff). The target gives each weight the same FPR in both branches.
- ctx declared first, then weights declared `w1, w0, w2, w3`: 92.26 -> 92.62 (diff).
- `ctx = camCtx()`, a static inline getter returning CTX: the bias double is now loaded through `addi r5; lfd 0(r5)` as in the target, and ctx and the bias lis share a register (92.62 -> 94.62 diff).
- In the second spline branch, start w0 with 2.0f * t2 before w2. Finish w0 with the fused multiply-add and a separate subtraction (94.80 to 97.37). The five stores use the same floating-point operations, source offsets and constants as retail. Reversing the products in w2 changes rounding.
next: The GPR colouring trace has 9 wrong nodes from three causes.
- ctx is the getter temporary (%56) and the unkStructPtr address is the lis/addi temporary made when ctx is loaded (%58). Higher numbers are coloured first, so the address takes r3. trace.replay with ctx numbered after the address gives the target's ctx r3, address r4 and bias lis r3 (9 -> 6 wrong). Named locals and IRO temporaries are always numbered below code-generation temporaries, so ctx would have to reach the backend as a code-generation temporary. No source form found (docs/matching/unsolved.md).
- The first ctx->_001C load in branch 1 (%132) must be numbered before the -3.0f constant, so it is generated before the weights (trace.replay_many over its positions: 9 -> 6 wrong, 3 together with the ctx move). The first-store-only pointer above confirms it.
- Branch 2: the extra addi for 4.0f appears because r12 is reused by `lwz 0x1c` before the lfs, so the peephole cannot fold it. With both moves above, %126, %161 and %170 stay wrong, and trace.search needs the edge between the -3.0f addi (%119) and the 4.0f lis (%126) removed, which means another branch-1 schedule.
Try a natural form that reads the first store's points before the weights while w0..w3 stay the shared j-scope locals.

## Open questions
- Check camera tracking in a replay with cloned Bowser or Petey. The table at game.rel .data+0x3B4C holds 54 part IDs. Character 9 uses part 78. Character 38 uses part 52. The other 52 slots use part 9. Slots 0 through 8 use the fielder ID at +0x17A. Slots 9 through 12 use the runner ID at +0xE2. If the model has no bone for the selected part, the camera retries with part 4.
