# main/C3/anim/animPipe  (.text 99.93%, 7/8 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| DoScaleAnimation | pending | 99.72 | Float registers in the three SlerpTrackQuat calls: 1.0f, the to-components and the opposite-branch step |

## DoScaleAnimation

dead ends:
- Replacing the linear interpolation with an indexed LerpVec loop shifts more registers.
- Copying quaternion components into separate scalar locals changes the instruction order.
- Moving the step variable after the angle changes Squad and both samplers.
- All 24 declaration orders of toY, toW, toZ and toX in a scale-only copy of SlerpTrackQuat. The best (toY, toW, toX, toZ) leaves 36 diff rows instead of 42. Where cosine is declared makes no difference.
- Caching from->z in a local, a separate eased-time local in the hermite case, and moving the declarations of time, inverseTime, currentEase or nextEase all give the same code.
- A local for the arc or opposite step, in DoScaleAnimation or in the helper, is worse. `f32* step = time;` in the helper keeps time in memory (86.6).
- `out = out;`, `to = to;`, `from = from;`, or passing a pointer local for resultQuat or toQuat: worse or the same.
- EaseTime with early returns, with a result local, or with its parameter copied to a local gives the same code. A pointer form of EaseTime lowers DoQuatAnimation.
- `time * 1.0f`, `+time`, `time - 0.0f`, `*&time` and `(f32)time` as the EaseTime argument fold away and change nothing.
- Permuter, 30 minutes on two bases (the committed source and the pointer form under next): it found only an f32[2] array for time and the `(double)` cast under next.

worked:
- Use SlerpTrackQuat for the three terminal samples. Keep SlerpQuat for Squad. The remaining register differences drop from 89 to 46.
- Keep the time fraction by address. Cache the four target components in the dot product. A by-value call moves the angle product.
- Declare tripleSquare before tripleTime and cube in BezierVec. This resolves all 12 coefficient differences. DoTranslationAnimation and DoEulerAnimation stay at 100%.

A separate scale-only version of SlerpTrackQuat also reduced the raw differences from 34 to 28. The isolated object score rose by only 0.07 points. Keep the shared helper.

next: Start from this form of the shared helper (not committed). Use the plain dot product with no to-component locals, declare `Quaternion* q = out;` after cosine, and write the four opposite-branch stores through q. The arc and SlerpOpposite keep using out. The stores through q stop the IRO from keeping the to-loads as CSE temps, so the backend reuses the dot-product loads. This gives the target's to-component registers in all three cases, and DoQuatAnimation stays at 100%. On its own it scores 98.80 (101 rows), because 1.0f moves to f0 in the linear and bezier cases. With `time = EaseTime((double)time, currentEase, nextEase);` in the hermite case, 1.0f goes back to f7 in both: 99.74, 15 rows. IsPropagatable (IroPropagate.c) propagates a copy only when its source is a constant or a plain variable, so the cast probably keeps time out of the inlined EaseTime body. The cast adds an frsp that the target does not have, so it only shows the cause. Two steps remain:

- Find a hermite form that keeps time out of the EaseTime body without an frsp.
- Then fix the step registers: linear f29 (target f31) and hermite f31 (target f29). The steps are webs of time, because SlerpOpposite stores through the pointer. IRO_SplitLifetimes (IROUseDef.c) keeps time's own object for the entry range and for the range of the earliest def. It makes a new temp for every other range, starting from the latest def, which would explain why the hermite step is coloured first and takes f31. In the target the linear step shares f31 with time, as if it stayed in time's own object.

## Open questions

- The unit builds with GC/1.3.2. GC/2.0 to 2.7 give byte-identical output for it, so the GC 2.6 tracer describes this unit's code as long as the result is confirmed with the 1.3.2 build. The tracer has not been run on it. A trace of the pointer form would show the vreg numbers and simplify passes for 1.0f and the step webs.
- The target has one 48-byte sIdentityQuat0 symbol covering the three identity quaternions. objdiff marks about eight `lwz 0x10-0x2c(r31)` rows in DoScaleAnimation as different, but the report counts them as matching. A symbols.txt split for sIdentityQuat1 and sIdentityQuat2 would clear those rows.
