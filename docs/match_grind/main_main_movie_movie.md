# main/main/movie/movie  (.text 100.00%, 24/24 functions matched)

Status: complete

## Build flags

The unit builds with `-inline deferred` and `-common on` as well as `-cpp_exceptions on`, and defines its functions in
reverse address order.

- `-inline deferred`: movie_getStatus is inlined into movie_update, which comes before it in `.text`. At `-inline auto` only
  an already defined function is inlined, and defining movie_getStatus first swaps the two in the linked DOL. The `.data`
  order is also the reverse of the code order. sound.c, two files later in the link, uses the same flag.
- `-common on`: the split owns a common `.bss` object, `movieTexObj` (a GXTexObj at 0x803C78A4-0x803C78C4), as
  movie_stream.c and mcard.c own theirs (docs/common_bss.md). The unit's other `.bss` buffers are `static`.

With `-common on` alone the DOL also links byte-identical, but only if movie_getStatus's body is written twice.

## Evidence for the cache flush asm

YUV2RGB and YUV2RGB_ flush the finished tile's cache lines with `asm { dcbf 0, line }` (approved 2026-12-21).

- MWCC skips its IRO passes for a function with an asm statement that has side effects (`DisableDueToAsm` in gc2's
  IroLinearForm.c). That gives the target's `li r0, 0` / `cmplw` null tests and the `add`/`add`/`lbz 0xa00` clamp
  loads. No pragma, compiler version or `-O` level does. `__dcbf` keeps the optimizer on.
- Both functions have extab entries, and an `asm` function gets none, so both are C.
- With the IRO passes off, the code follows the source closely. Inline helpers in the loop change the registers.

## Open questions

- Check the range of the colour table for extreme chroma values. Playback is untested.
