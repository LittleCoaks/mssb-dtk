# main/Unknown/File_0x80024d2c  (.text 94.64%, 7/8 functions matched)
readability pass pending: ACTActorRelated, fn_80026130

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_80024FA4 | pending | 91.55 | nibble (kind 3) fmul/fmadds order; stack-slot order of the int-to-double magic stores; `size` local kept in a register, target stores it at each switch arm; early-return layout |

## fn_80024FA4
dead ends:
- u8/s16 lerp loops counted up: 8x unroll, +480 bytes, 70%. The count-down form gives the target's 4x/2x unroll.
- `1.0f` literal reused by CSE: 90.56. A local `f32 one = 1.0f` for the two fixed-point weights gave 91.55.
- `d[n]` indexing instead of `*d++` in the blend loops: 62.76%.
- Count and element-size locals (`cnt`, `esz`) hoisted like r8/r9: 61.5%, with more unrolling.
worked:
- u8/s16 lerp loops as `for (c = comps; c > 0; c--)`.
- s16 loops with post-incremented `s16 *pb` and `*pa` pointers, and `((s16*)dst)[di++]` writes (+4%, +1%).
- Key-hold test as `if (idx == count || (hold = keys[idx+1].hold) != 0)` (+0.4%).
- `1.0f - w` is re-expanded inside the fixed-point scale lines, not stored in a variable early.
- Entry search as a do-while that resumes from the previous e. Entries pointer hoisted; count reloaded each iteration.
- Types for the sweep: count s32, next u32, j u32.
next: the nibble (kind 3) path. Check the fmul/fmadds order and the stack-slot order of the int-to-double magic stores. The target stores the stack `size` (0x88(r1)) at every switch arm. Ours keeps it in a register.

## Open questions
- lbl_803CC5B0 (0), 5B4 (1), 5BC (2^24) and 5C0 (2^16) are still extern. lbl_803CC5B8 is 100.0f. Defining them as const f32 would fix .sdata2, but it changes the literal pool order of the compiler-made magic doubles.
- fn_80024DB0, fn_80024FA4 and getHandTrackFlags are declared differently in other headers. stadium_framework.h has `void fn_80024DB0(u8*)` and `fn_80024FA4(StadiumModel*, void*, u8*, int)`. File_0x8004b7f4.h has getHandTrackFlags(void*). No prototypes were added to File_0x80024d2c.h, and the definitions use void* params.
- Low confidence: ActRelatedCtl s0A and s0C may be u16, since the asm uses lhz. ActRelatedKey.hold at 0x40 may be a "last key / hold" marker.
