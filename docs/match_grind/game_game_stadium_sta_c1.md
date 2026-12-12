# game/game/stadium/sta_c1  (.text 99.20%, 47/49 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadBowserCastle | pending | 93.39 | actRelated argument in r4 and a stack frame 0x10 larger than the target |
| fn_3_C2AA0 | pending | 94.20 | width and height registers, then the order of stores into the four corners |

## loadBowserCastle
worked:
- Store the file indices in the shared collision structure. Use a separate animation slot for the pad.
- Keep the signed zero-fill loop and the table of prop offsets.
next: Check the signature of actRelated against the callers in sta_c2 and sta_c5. The target passes the effect address in r4.

## fn_3_C2AA0
dead ends:
- Changing the declaration order of the half-width and half-height locals.
- Changing the order of the four edge calculations.
- Halving both arguments in place or moving the depth stores before the edge calculations.
worked:
- Compute the edges from local x and y values. Chain the depth assignments and write each edge to two corners.
next: Compare the lifetime of the width and height arguments across the camera calls with fn_3_CD968 in stadium_wario_palace.c.

## Open questions
- CastleFireObj.pos starts at 0x9C. StadiumObject.pos starts at 0xA0. Check which other hazards use the earlier offset.
- Identify body part 4 in getAnimationCollisionOffset. The game status enum does not name 0x29.
- Check hazard types 4, 5 and 6, animation frames 0x19 and 0x1A, and the resource offset 0x3C4.
