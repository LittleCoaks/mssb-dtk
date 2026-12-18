# game/game/pitching/pitcher  (.text 99.98%, 41/42 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| pitchSetPhysicsConstants | pending | 99.69 | Pure FPR permutation: 18.44/dz/veloZ/dy/x-quotient get f8/f11/f10/f6/f7, target f6/f10/f11/f7/f8 |

## pitchSetPhysicsConstants
worked:
- Loop moved into `static inline findFrameWhenUnhittable(f32 ballZ, f32 veloZ)`; with the loop inline in the function the scheduler never loads ballZ early (93.77 -> 99.17)
- dx, dy, dz locals assigned before the velocity.z store; the X/Y products read g_Pitcher.ballVelocity.z (gives dx*vz operand order)
- Store order velocity.z, moundZ, velocity.x, velocity.y, pitchZ, airResistance (velocity.z before pitchZ gives the target's conversion slots and addi constant loads)
- ballZ/veloZ main-function locals assigned right after the velocity.z store and passed to the helper (gives the fmr f11 copy) (99.17 -> 99.69)
dead ends (current code):
- every declaration order of ballZ, veloZ, dx, dy, dz: no change
- all orders of moundZ, velocity.x, velocity.y, pitchZ, airResistance after the velocity.z store: none better
- helper taking no parameters, or only ballZ or veloZ: 99.17; loop written inline with the same statement order: 85.66
- order of the dx/dy/dz/pc assignments and where velocity.z goes among them: no change
- older dead ends (statement orders without the helper, 1750+ random orders, literal forms) were all on the pre-helper code
- moundZ store moved to any other point: 98.1-98.3 or worse; pitchZ with the 18.44f literal: no change
- dz, dx or dy as an inline expression instead of a local: 85.9 / 95.3 / 99.64; ballZ in the denominator: 85.7
- operand swaps in the X/Y products, `-dx * vz / dz`, `-g / k` forms of velocity.z, parenthesised (100 - pc[4]) / 100.0f: none better
- inside the helper: compound `*=`/`+=`, newVelo at function scope, split air-resistance product, `!pitchInAirInd`: no change
- ballZ/veloZ in an inner block 97.87; veloZ passed as the readback expression 98.19; ballZ passed as the expression: same 99.69
- match_sweep on the new code: no change
pragmas (modding-priority exception; none raises the score, none committed):
- No change (99.69): opt_propagation, opt_dead_assignments, opt_lifetimes, opt_strength_reduction, global_optimizer, peephole, register_coloring, opt_unroll_loops, opt_dead_code off; scheduling 750; optimization_level 3; propagation+dead_assignments; lifetimes+propagation.
- Worse: opt_common_subs off 80.50, opt_loop_invariants off 98.44, scheduling off 44.86, optimization_level 1/2 21.50/82.08, optimize_for_size on 97.53, fp_contract off 99.24.
- With none/propagation/dead_assignments/lifetimes/common_subs: X/Y velocities through dx/dy temporaries 99.69 (98.20 with lifetimes off); veloZ computed first and stored 87.90; ballZ read before dz 85.65; X/Y products using veloZ 99.69.
- Loop helper frame as s32 99.69, u16 85.72, s16 84.15; velocity X/Y as a static inline helper (like eggPitch_setNextBounce) 99.69. All with none/propagation/lifetimes off.
compiler versions (same cflags, whole unit): 2.5, 2.7 = 2.6 (99.69, 41/41 others); 2.0 85.14 (others 41/41); 2.0p1 99.69 but startLiveBallIfRunnerLeavesEarly 93.5; 3.0a3 to 3.0a5.2 45.08 (5/41 others). Version is not the lever.
helpers (none gain):
- velocity X/Y as `setVelocityXY(dx, dy, dz)` 76.65; `velocityToward(d, dz)` or `(d, vz, dz)` returning `-(d * vz / dz)` 99.69; velocity.z getter 99.69; `a - b` subtract helper for dx/dy/dz 97.87; air-resistance setter 75.12 (with the X/Y helper 76.18); dx/dy/dz through `getPitchDelta(&dx, &dy, &dz)` 99.69.
- 0x24/0x28/0x2C read as a VecXYZ through a cast pointer or pointer locals: 99.69; a VecXYZ delta local filled by a helper: 97.87.
- 0x24 declared as one `VecXYZ pitchTarget` in the header (kept; neutral, every unit unchanged). With it: loop helper taking `VecXYZ*` for velocity (alone or with position) 98.18, for position only 99.69, a target pointer for the z test 99.69; `distZ(VecXYZ*, VecXYZ*)` for dz 99.69; `vecSubAxis(a, b, s32 axis)` for dx/dy/dz 97.87; a VecXYZ `d` local 97.87; a `VecXYZ* tgt` local 99.69; `aimVelocity(VecXYZ* velo, dx, dy, dz)` and `towardTarget(VecXYZ* velo, d, dz)` 99.69; loop helper taking `InMemPitcherType*` 99.69.
- s32-parameter inline helpers (runner lesson): `percentOf(f32, s32)` or `(f32, int)` for pitchZ, `permille(s32)` for air resistance, both, `getPitchConstant(pc, s32 idx)` returning s32 or s16, an s32 type local for the pc index: all 99.69; `getPitchConstants(s32)` with percentOf 99.46.
- loop helper: local copies of both parameters (either order) 99.69; returning the frame 92.08; defined after the caller (prototype first) 75.20 (not inlined); frame u32 76.01, s16 84.15, long 99.69; f64 parameter for ballZ 99.52, for veloZ 98.63; caller ballZ/veloZ as f64 99.69; dz as f64 80.47, dx/dy as f64 82.08; caller locals in an inner block 97.87; passing the fields directly 98.18.
- moundZ: a `moundZ = 18.44f` local at the top, before pc or at the store, with or without pitchZ reading it; `setMoundZ(18.44f)`; `getMoundZ()`; the double literal 18.44: all 99.69.
- Diagnosis: with everything after the loop helper removed, the same five FPRs still swap, so the colouring is decided in the velocity block and the helper.
- pitch-constants row through `getPitchConstants(T type)`, T s32/int/u8: 99.46.
- decomp-permuter (random mode, 5 minutes, about 6,900 candidates): nothing below the base score; setup in build/.match_grind/permuter/README.txt.
next: the permutation is in colouring, not order. Untested: velocity block as its own static inline (fn_3_70838 has the same dx/dy/dz shape), and the loop helper declared with s32/u16 frame or returning the frame instead of storing it.

## Open questions
- Enum-shaped values with no enum: ChargePitchType, TypeOfPitch (2 = change-up), nonCaptainStarPitch.
- minigamePlayerSelectedOrder is u8 in include/game/UnknownHomes_Game.h; pitcher.c reads it through a local signed-lvalue macro. An s8 header field needs (u8) casts at 3 fielder.c sites.
- waitingForPitch uses raw offsets ((u8*)&g_Practice)[0x1EC] and hugeAnimStruct[0x2D46/0x2D52/0x2D5E]; no named fields exist for them.
- SetGameStatus, lastPlayStats, practice_startPitchAfter90Frames and pitcherAI_prePitchSetConstants are local externs in pitcher.c, because pitcher_ai.h conflicts on the aiPitchCurveDirection declaration.
- pitchInAirFunction (matched): the plate projection needed deltaX, deltaZ, deltaY and relX locals assigned in that order, with relX read after the deltas; a ballX local or inline deltas put the X product operands and the release X register in the wrong order.
- do{}while(0)+break stays in pitchInAirFunction and waitingForPitch_checkForPickoffs. The structured forms scored lower in both.
