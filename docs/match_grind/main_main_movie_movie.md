# main/main/movie/movie  (.text 100.00%, 24/24 functions matched)

Status: every function and section is at 100%. The unit is still NonMatching: the flip needs a compiler flag that
the project owner has to approve (below).

## Flip to Matching

The object is not linkable as it stands, for two reasons:

- The unit's split owns a common `.bss` object, `lbl_803C78A4` (a GXTexObj at 0x803C78A4-0x803C78C4). movie.c only
  declares it, so a flip fails with `undefined: 'lbl_803C78A4'`. Defining it as a common needs `-common on`, as for
  every other owner of a common range (movie_stream.c, mcard.c). The unit's ten other `.bss` buffers must then be `static`.
- fn_800AD490 is inlined into fn_800AD070, which comes first in `.text`. The source defines fn_800AD490 first, so
  the linked DOL would have the two swapped. A `static inline` helper with a wrapper makes fn_800AD490 16 bytes longer,
  and an `inline fn_800AD490` is not emitted.

Two forms were linked by hand in place of the target object. Both give a byte-identical main.dol:

1. `-common on` and `-inline deferred`, with the functions in reverse address order (fn_800AF9B4 first,
   fn_800AD070 last) between the `.bss` buffers and the strings. No code is repeated. All 24 functions stay at 100%.
   The inlining order and the `.data` order (the reverse of code order) both point to `-inline deferred`, which
   sound.c, two files later in the link, also uses.
2. `-common on` only, with fn_800AD490's body written twice: once in a `static inline` used by fn_800AD070 and once
   in fn_800AD490 itself.

## Evidence for the cache flush asm

YUV2RGB and YUV2RGB_ flush the finished tile's cache lines with `asm { dcbf 0, line }` (approved 2026-12-21).

- MWCC skips its IRO passes for a function with an asm statement that has side effects (`DisableDueToAsm` in gc2's
  IroLinearForm.c). That gives the target's `li r0, 0` / `cmplw` null tests and the `add`/`add`/`lbz 0xa00` clamp
  loads. No pragma, compiler version or `-O` level does. `__dcbf` keeps the optimizer on.
- Both functions have extab entries, and an `asm` function gets none, so both are C.
- With the IRO passes off, the code follows the source closely. Inline helpers in the loop change the registers.

## Open questions

- Check the range of the colour table for extreme chroma values. Playback is untested.
