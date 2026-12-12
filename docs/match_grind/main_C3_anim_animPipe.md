# main/C3/anim/animPipe  (.text 99.78%, 6/8 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| DoScaleAnimation | pending | 99.26 | Float register allocation in the three SlerpQuat calls and the Bezier weights |
| DoQuatAnimation | pending | 99.75 | Float register allocation in the dot product and opposite-quaternion path |

## DoScaleAnimation

dead ends:
- Replacing the linear interpolation with an indexed LerpVec loop shifts more registers.
- Copying quaternion components into separate scalar locals changes the instruction order.
- Moving the step variable after the angle changes Squad and both samplers.

next: Compare how the function passes the time parameter to each SlerpQuat call. The opposite-quaternion path reuses f31 on the first call only.

## DoQuatAnimation

dead ends:
- A separate inline dot product, a temporary for each component, and reassociating the dot product do not improve the result.
- Reusing time for the half-pi product changes Squad.

next: Check the lifetime of the time parameter across the interpolation switch. Inspect the argument order of SlerpQuat before changing its math.

## Open questions

- The target .sdata2 places the two integer conversion constants at offsets 0x28 and 0x30. The compiler emits them at 0x10 and 0x18. The target also places 0.5 before 3.0.
