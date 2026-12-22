# Floats
Float problems where our instructions differ from the target in operand order, fused multiply-adds, folded constants, or extra frsp steps.

## Index
- fmuls operand order wrong with a power-of-two constant → write `x / 2^n` with the variable first
- Compound assignment fixes constant load order → write `x *= c` or `x += c`
- Target has fmuls then fadds, ours fuses to fmadds → name each product in its own f32 statement
- Sqrt of a sum of squares emits fmadds → write squares as separate statements, then sweep forms
- Target fuses, ours does not → pass the deltas through register locals, not out-parameters
- Fused mul-add operands in the wrong order → sweep spellings and swap the summands
- Literal or constant folds at compile time → hold the value in an f32 local
- Constant on the wrong side of a compare or fmul → write the constant first where the target shows it
- fcmpu operands reversed on a zero test → test the value for truthiness
- cror or plain branch differs after a float compare → negate the test or swap the arms
- Target calls double libm and rounds with frsp → use the double call with a (f32) cast
- Int-to-float gives fsub plus frsp, or fsubs → plain cast or explicit double, measured per site
- Extra extsb before int-to-float → cast the byte through (s32)
- Double literal in float math or pool mismatch → add the f suffix, spell the value the pool shows
- Extra double fsub or frsp → drop the (f64) cast and use an f32 operand
- Int cast reused in several multiplies → write each product with its own cast
- Target runs all three fctiwz of a point before any store → round into `s32` locals, then store them
- Float literal operand commuted or loaded through addi → put the constant in an f32 local
- Float expression order or FPR numbering differs → split into separate statements
- Chained a = b = K gives one lfs → keep the chained initializer
- Float in f1 with no visible reason → it is a call's float return or a float parameter
- Stored float converted again (frsp) → re-read the stored field instead of the local
- Inlined sqrt keeps a sign test → write the caller's own check first
- Target has a dead sqrt or fcmpo → add a discarded call of the same expression
- Inlined sqrt constants read as externs → bind half and three as f64 locals
- Sqrt results copied with fmr → declare the results as an f32 array
- Negated value in a sum or product → negate in its own statement, first operand first
- fabs spelling differs → call fabsf() from math.h
- Repeated int→float→int blocks differ only in registers, slots or s/c convert order → reuse one int and one float local
- `m[0][3] = m[0][0] * x` multiplies before m[0][0] is stored, target after → set all elements, then the products
- Fused multiply-add takes `K, x` where the target has `x, K`, however the product is spelled → hold K in an f32 local
- Target has `fmuls f1, f1, f0; fctiwz f0, f1`, ours `fmuls f0` / `fctiwz f0, f0` → convert into an f32 local, then `*=` it
- Blend `v = k * (b - a) / n; out = v + a;` reads `a` early only at a local's last assignment → reuse the local in another block
- Blend's start view read twice, its index loaded early and multiplied late in the target → start index in an int local, end view through a pointer
- Weights shared by several sums load their constants in an odd order, before the points → write the whole weight expression in every sum

### fmuls operand order wrong with a power-of-two constant → write `x / 2^n` with the variable first
Target puts the variable first. `x * 0.5f`, `x * 0.00390625f`, `x * 0.0078125f` and `x * 0.0009765625f` put the constant first. `x / 2.0f`, `/ 4.0f`, `/ 64.0f`, `/ 256.0f`, `/ 1024.0f` matched. `/ 512.0f` lost where the result feeds `fnmsubs`. Per site, `* 0.5f` once won over `/ 2.0f` (98.61% to 99.70%). `/ 100.f` matched a target with no `0.01f` in .rodata.
seen: debug/debug/character_viewer, debug/debug/test_scenes, game/game/fielding/fielder, menus/menus/system/menu_camera, and 9 more

### Compound assignment fixes constant load order → write `x *= c` or `x += c`
`frames = (int)(frames * 1.3f) + 0x1e` put the constant first. `frames *= 1.3f; frames += 0x1e;` matched (93.78% to 100) and applied to 28 sites with no drop. `x = x + C` swapped fadd operands; `x += C` fixed it (95.00 to 99.44). `a = a + x` mis-scheduled constants (93.88 to 99.32 with `+=`).
seen: game/game/fielding/fielder_ai, game/game/stadium/sta_c2, game/game/stadium/sta_c5, and 2 more

### Target has fmuls then fadds, ours fuses to fmadds → name each product in its own f32 statement
`dx*dx + dz*dz` fused. `f32 dxSq = dx*dx; f32 dzSq = dz*dz;` matched (98.75% to 100), but the same change lost on two other functions (83.98% to 78.77%). Check each site. Separate `dx *= t; dz *= t;` then separate adds moved one case 64.09 to 98.41. A macro that repeats its argument, like SQ(), also stops fusion. Where the target builds one fmadd chain, keep one expression: explicit weight temps dropped BezierInterpolate 55.35 to 38.59. Measure both.
seen: game/game/fielding/fielder, game/game/baserunning/runner, camera (gameplay_Camera), main/main/ui/bezier

### Sqrt of a sum of squares emits fmadds → write squares as separate statements, then sweep forms
`dolsqrtf2(dx*dx + dz*dz)` emitted an fmadds the target lacks. `dx = dx*dx; dz = dz*dz; dolsqrtf2(dx + dz);` went 95.87% to 98.64%. The best form varies by function: `sqx = dx*dx; sqz = dz*dz;` took one from 90.81 to 99.83 but lost in most others. Sweep 4 to 6 forms per function. The spelling `a*a + b*b` against `b*b + a*a` also changes the operands.
seen: game/game/baserunning/runner, game/game/ball/ball_physics, game/game/fielding/fielder_ai

### Target fuses, ours does not → pass the deltas through register locals, not out-parameters
x and z passed by address to a helper live in memory, so `x*x + z*z` stayed fmuls, fmuls, fadds. Register locals gave fmadds. If the target spills deltas to the out-parameter slots, the deltas are those out-parameters.
seen: game/game/fielding/fielder

### Fused mul-add operands in the wrong order → sweep spellings and swap the summands
MWCC makes the right summand the standalone fmuls. Swapping `L + R` moved one function 98.62% to 99.50%. Two fused mul-adds in one function may need different spellings. `p = pos; p += vel * t;` plus `vel * t + pos` reached 99.59% (from 98.01%). `pos.x + (-vz)` folded to a reversed fsubs, 4 B short. `-vz + pos.x` forced fneg. A separate negation statement with `pos.x` first matched (98.78%).
seen: game/game/fielding/fielder, and 2 more

### Literal or constant folds at compile time → hold the value in an f32 local
`t = 1.0f` folded `t*x+y` into fadds. An f32 local kept the fmadds (sta_c2). `-0.3 * 84.09 + 15.56` folded to one double. Separate f32 locals kept the runtime fmadd (bowserCastle_buildFireballBoundingBoxes 83.06% to 93.91%). `0.0f + w` folds to `w`. `int n = 8; 1.0f / n` folded; a struct field kept the conversion (72.9% to 97.78%). A constant used twice is loaded once by the target, so declare it as a local.
seen: game/game/stadium/sta_c2, game/game/stadium/sta_c1, and 1 more

### Constant on the wrong side of a compare or fmul → write the constant first where the target shows it
Constant-first compares are the file's dominant form (19 sites in one file). `CONST > x` in place of `x < CONST` moved a scan loop 99.438% to 99.532%. `5.0f >= PSVECMag(&d)` reproduces `fcmpo 5.0,mag; cror`. `CONST * field` matched a lighting function (99.4% to 100). Sweep both forms.
seen: game/game/fielding/fielder, game/game/stadium/sta_c2, menus/menus/challenge/challenge_map_objects

### fcmpu operands reversed on a zero test → test the value for truthiness
`mag != 0.0f` and `0.0f != mag` both put the literal first. `if (PSVECMag(&v))` or `!PSVECMag(&v)` gave the target's `fcmpu f1, f0` (93.06% to 93.24%, then 100). `if (mag)` reached 100 in one unit. Some sites need `!= 0.0f`, so try both. Assigning the call to `f32 mag` first also worked (99.80 to 100). A `!= 0.0` double adds a pool entry and scored lower.
seen: game/game/minigame/kinoko, game/game/pitching/pitcher_fire_effect, game/game/sound/m_sound, and 6 more

### cror or plain branch differs after a float compare → negate the test or swap the arms
`a <= b` gave `cror eq,lt,eq` plus bne, for NaN. `!(x > A)` removed it (98.125% to 100). `if (a > b) { Y } else { X }` matched (99.08% to 100). A plain De Morgan rewrite without the strictness change scored 88.86%. The mirror case, cror on the target and a plain branch on ours, wants non-strict `<=` (96.58% to 97.29%). `a >= b` gives fcmpo plus cror; `!(a < b)` gave a plain bge and blt. Read `fcmpo; cror eq,lt,eq; bne` as "body runs when x <= 0".
seen: game/game/fielding/fielder, game/game/ball/ball_physics, menus/menus/challenge/challenge_map_objects, and 2 more

### Target calls double libm and rounds with frsp → use the double call with a (f32) cast
`bl sqrt` plus `frsp` matched `(f32)sqrt((f64)d)`. `sqrtf` did not. Same for acos, sin and cos (include stl/math.h). A product of cos and sin stays double until one store, so raw `cos()` and `sin()` gave 91.34% to 98.54%. `ATAN2F` adds an frsp; `atan2()` direct removed it (2076 B to 2072 B). Opposite case: `(f32)cos(...)` matched in setFielderVelocity (92.00% to 94.69%). Some sites fuse, so measure both.
seen: debug/debug/stadium_viewer/stadium_viewer, game/game/fielding/fielder, game/game/stadium/sta_c1, menus/menus/challenge/challenge_map_actors

### Int-to-float gives fsub plus frsp, or fsubs → plain cast or explicit double, measured per site
The target's single `fsubs` after `lis 0x4330`, `xoris`, `lfd` matched a plain cast. An explicit `(f64)` bias added an fsub and frsp (86.09% explicit, 98.89% plain). The opposite held on fn_3_31678 (66.38% to 62.31% when plain). Threshold locals declared f64 matched a double chain (66.64% to 67.42%). One conversion on File_0x8000d164 is still unmatched.
seen: game/game/fielding/fielder, menus/menus/challenge/challenge_map_objects, main/main/text/text, and 1 more

### Extra extsb before int-to-float → cast the byte through (s32)
`(f32)(s8)` added an extsb the target lacks. Casting through `(s32)` kept the signed path (85.57% to 88.83%). `(f32)(u8)` took the unsigned path (64.7%).
seen: debug/debug/test_scenes

### Double literal in float math or pool mismatch → add the f suffix, spell the value the pool shows
`100.0` as a double moved the .rodata pool and cost 96.25% in one function. `<= 1e-6` became `1e-6f` and matched the pooled float. A target pool entry 3e4ccccc is one ulp below 0.2f, so `0.19999999f` matched. Gravity is 0.04f, not 0.4f. A limit `3.1384f` had different .rodata bits from 0x4048DD97.
seen: game/game/batting/batter, game/game/stadium/sta_c4, game/game/stadium/sta_c5, debug/debug/particle_editor

### Extra double fsub or frsp → drop the (f64) cast and use an f32 operand
`(f32)(f64)field - 3.1415927` gave a double fsub and frsp. `(f32)field - 3.1415927f` matched. `(i % 3) * 10.0` fused into a float op; `(i % 3) * 10` gave the target's mulli, then convert (88.36% to 92.16%).
seen: game/game/minigame/bobomb_derby, game/game/minigame/barrel_batter

### Int cast reused in several multiplies → write each product with its own cast
`f32 d = (f32)x;` shared across two multiplies lost. The target converts `x` again per use. Three separate `S * (f32)x` moved chainTest_editParams 84.3% to 99.55%. For a repeated constant global, caching helped (86.0% to 87.3%). For alpha converted at each use, an f32 local passed to GXColor4u8 matched.
seen: debug/debug/test_scenes, main/main/frontend/boot_scenes

### Float literal operand commuted or loaded through addi → put the constant in an f32 local
`dir * 0.1f` came out as `fmuls fD, f0.1, fdir`. `f32 horizontalScale = 0.1f;` gave the target's order (startFielderJump). A literal that came through an inline parameter gave `addi rX, lit@l`; the target uses `lfs lit@l(rX)`.
seen: game/game/fielding/fielder, debug/debug/character_viewer

### Float expression order or FPR numbering differs → split into separate statements
`step = b - a; step /= k;` fixed the load order and the fmadds permutation (pitcherAISelectMoundLocation 90.55% to 100). `x = x * s` and `load * s` mirrored int-to-float temps (68% to 99.6% when split). A vector average, one pass per statement, fixed a register permutation. Reordering field stores moved where the narrow happens (94.24% to 99.22%). In independent statements, a dependency-checked search over the unit reached 100.
seen: debug/debug/test_scenes, game/game/sound/m_sound, game/game/pitching/pitcher_ai, and 1 more

### Chained a = b = K gives one lfs → keep the chained initializer
`offsetX = offsetZ = 2.0f;` gave one lfs and an fmr (99.17% to 100). Separate assignments emit one lfs per value.
seen: game/game/fielding/fielder

### Float in f1 with no visible reason → it is a call's float return or a float parameter
MWCC keeps a call's float return in f1. Assign the return straight to the variable. An ignored return was a real bug: a 1.0f divide instead of the returned bone time. If `fctiwz f0, f1` appears where ours has `f0, f0`, check whether the callee's prototype takes a float.
seen: game/game/animation/animation_dispatch, debug/debug/character_viewer, general

### Stored float converted again (frsp) → re-read the stored field instead of the local
MWCC forwards a just-stored value and rounds it. Reading the field back matched (95.59% to 96.12%). `fn_3_70838` reached 100 with dx, dy, dz computed before the store. Not every site: re-reading in pitchSetPhysicsConstants scored lower.
seen: game/game/ball/ball_physics, game/game/pitching/pitcher, debug/debug/test_scenes

### Inlined sqrt keeps a sign test → write the caller's own check first
The target runs fcmpo and bge before the sqrt body. `if (x < 0.0f) return 0.0f; return dolsqrtf2(x);` matched.
seen: game/game/ball/ball_physics

### Target has a dead sqrt or fcmpo → add a discarded call of the same expression
A bare `dolsqrtf2(vx*vx + vz*vz);` reproduces the dead fcmpo and reload. An empty `if` is folded away. A discarded call moved runnerAISubfunction 92.61% to 96.85%. Find the discarded source line before adding one.
seen: game/game/ball/ball_physics, game/game/baserunning/runner

### Inlined sqrt constants read as externs → bind half and three as f64 locals
Extern constants took f4, f3 and the argument f2. Locals `half` and `three`, declared before the value locals, matched at every call (+1.15 over reverse order).
seen: game/game/fielding/fielder

### Sqrt results copied with fmr → declare the results as an f32 array
`f32 dist[3]` let each result stay in its register (97.26% to 98.13%). `int best[3]` made it worse. Unsolved: an inlined sqrt spills f30 and f31 with stfd and psq_st, where the target uses f0 and f1 with a smaller frame. Compare the scratch registers inside each inlined sqrt.
seen: game/game/fielding/fielder

### Negated value in a sum or product → negate in its own statement, first operand first
`delta = -delta; v += delta;` matched a fneg then fadds, where `v -= delta` gave fsubs. Negate at the point of use: `ang = -shortAngleToRad()` scored 97.45% when inlined, against 99.01% for the separate form. `-32768.f * t` folds the sign into a pooled -32768.0 constant. Where the target has `fneg` then `fmuls` and no negative constant in the pool, write `32768.f * -t` (hwLowPassFrqToCoef).
seen: game/game/fielding/fielder, game/game/stadium/sta_c2, main/Musyx/hardware

### fabs spelling differs → call fabsf() from math.h
`fabsf()` from math.h gave 100%. A file-wide `static inline f64 fabs(f64 x) { return __fabs(x); }` matched one family. Two other functions did better with the plain form, so measure per function.
seen: game/game/minigame/chain_chomp_sprint, minigame_effects, camera_script, sta_c5

### Repeated int→float→int blocks differ only in registers, slots or s/c convert order → reuse one int and one float local
MWCC folds a local's last one or two definitions into their use before it assigns registers and conversion slots, so separate locals per block, or inline expressions, all compile alike. One `int` reused for the input and the result of every block, plus one `f32` reused for the quotient and the product (`n = (c >> 8) & 0xFF; f = n / 255.0f; f = s * f; n = f; out |= n << 8;`), limits the fold to the last block. In byteWiseMultiply the reused int fixed the GPR rotation and OR registers, and writing the last block as one expression (`n = s * (n / 255.0f);`) fixed its fmuls register and slot order. Both changes were needed together (98.72 to 100).
seen: main/main/system/sub

### `m[0][3] = m[0][0] * x` multiplies before m[0][0] is stored, target after → set all elements, then the products
The target stores m[0][0] before the multiply and delays the m[0][3] store past the next loads. With each row written as a pair, ours multiplied first. `m[0][0] = ..; m[1][1] = ..; m[0][3] = m[0][0] * -x; m[1][3] = m[1][1] * -y;` matched. Locals for the two scales made it worse in every order.
seen: main/main/ui/ui_keyframe

### Fused multiply-add takes `K, x` where the target has `x, K`, however the product is spelled → hold K in an f32 local
`e += y * 20.0f` and `e += 20.0f * y` both compile to `fmadds f1, f20, fy, f1`: MWCC puts a literal first. 70 spellings of the pair did not move it. `f32 gravity = 20.0f;` and `e += y * gravity` keep the written order (`gravity * y` does not). The local also fits the other use of 20 in the function.
A constant read from a table (`fielderActionConstants[12]`) also goes first, even with a separate load per fmadds, and an f32 local for it is copy-propagated away. Putting the other operand in a local that has other uses in the function (`normOffX = x / dist; apex = normOffX * k + apex;`) gives `x, K`; a fresh local is propagated and does not. The FPR numbering then followed which values were read into locals: reading the ball path directly at each use instead of into ballX/ballY/ballZ/dist took wallJumpInitialization 99.90 to 100 (about 150 earlier spellings had not).
seen: main/main/model/body_physics, game/game/fielding/fielder

### Target has `fmuls f1, f1, f0; fctiwz f0, f1`, ours `fmuls f0` / `fctiwz f0, f0` → convert into an f32 local, then `*=` it
`lo + (s32)((f32)diff * mult)` put the product in a fresh FPR. `f32 x = hi - lo; x *= mult; value = lo + (s32)x;` keeps the product in the conversion's register. The same change also fixed a swap of two hoisted loop-invariant GPRs (r4/r5) that ~40 loop and declaration respellings had not moved: initFielders and resetInMemFielders 94.21/94.42 to 100. `x = diff; x *= mult` also matched; `x = diff;` followed by `(s32)(x * mult)` did not.
seen: game/game/fielding/fielder

### Target runs all three fctiwz of a point before any store → round into `s32` locals, then store them
drawUIAnimDisc rounds each transformed point to whole units. `pts[0].x = (s32)(...)` per component converted and stored one component at a time. The target computes x, y and z, runs the three `fctiwz`, then converts each back and stores. `x = ...; y = ...; z = ...;` into `s32` locals, then `pts[0].x = x;` and so on, gave that order (47.42 to 70.91).
seen: main/main/ui/ui_draw

### Blend `v = k * (b - a) / n; out = v + a;` reads `a` early only at a local's last assignment → reuse the local in another block
IRO's expression propagation (`IRO_ExpressionPropagation` in mwcc-tools `gc2/src/optimizer/IroPropagate.c`) pastes a local's assignment into its use when the assignment has one later use in its flow node and the local is not read in another node. Each read counts for every earlier assignment of the local, so with one local reused for x, y and z only the z assignment has a single use. In the merged statement the trailing `+ a` is linearized before the product (with equal costs the right operand goes first), so the common-subexpression temporary for `a` is assigned before the statement and its load moves ahead of `b` and the conversions. In camera_updateViewPath this swapped the z offset's two loads and changed the zoom's conversion registers. One `f32 offset` declared for the whole branch and reused for the zoom after the angle loop, which is another flow node, stopped both propagations (97.47 to 98.60).
seen: game/game/camera/camera

### Blend's start view read twice, its index loaded early and multiplied late in the target → start index in an int local, end view through a pointer
camera_updateViewPath's spline branch blends `_0C` between two `cameraData_homePlateViews` entries. The target loads the start view's index, with the shared `_0004[_0013]` base, before the frame conversion, then reads the end view and only then multiplies the start index and reads the start value. A start-view pointer local is a named local, so its whole chain comes first (98.60). Writing the start read out twice gives the start value one CSE temporary assigned inside the difference (f4, as in the target), but the index base then follows the conversion and the end view's loads are scheduled first (99.89). `int view = g_pCamera->_0004[g_pCamera->_0013];` with `offset = (f32)frame * (second->_0C - cameraData_homePlateViews[view]._0C) / (f32)total; out = offset + cameraData_homePlateViews[view]._0C;` matched. An s16 or s32 index also matched. `offset` has to be a function-scope local that another block also uses; a block-local one is pasted by expression propagation (99.02).
seen: game/game/camera/camera

### Weights shared by several sums load their constants in an odd order, before the points → write the whole weight expression in every sum
camSpline_sampleCurve evaluates a cubic spline for five components. With the weights in locals (w0 to w3), no order of the assignments matched: the pool wanted w2's constants first, then w0's, then w1's, and the target loads the control-point pointer before the weight constants. The source has no weight locals. Each component's sum spells out the polynomials, `(-1.0f * t3 + 3.0f * t2 - 3.0f * t + 1.0f) * p[i] + (3.0f * t3 - 6.0f * t2 + 4.0f) * p[i + 1] + ...`, through a macro. IRO's common-subexpression pass makes one temporary per weight and assigns it in place, inside the first sum (the tracer's `views.cse` lists them), so that sum reads its points first. The code generator's order inside it (p[i + 2]'s weight, then p[i]'s, then p[i + 1]'s) gives the pool order. `x + 1.0f` still comes out as `fadds f, 1.0, x`, so write the constant last. main/ui/bezier.c writes its Bezier weights the same way.
seen: game/game/camera/camera_script, main/main/ui/bezier
