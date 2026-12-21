# main/main/movie/movie  (.text 93.11%, 21/24 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_800AD6BC | pending | 98.78 | The raw audio capacity and the format byte swap r4 and r6. |
| YUV2RGB | pending | 56.88 | 100 in a scratch build: explicit C with the cache flushes as `asm { dcbf }` statements. Needs the user's decision on asm. |
| YUV2RGB_ | pending | 48.84 | 93.03 in the same scratch form. The setup block and the bottom-row pair of each block differ. |

## fn_800AD6BC
worked:
- One local holds the DMA length first and the running total after it: `size = lbl_803CBAE4;`, the audio blocks
  rounded with `size`, then `size = player->videoCapacity; size = ALIGN32(size);` and the sum. The three reads of
  the global through that local and the two-step video size give the target's instruction order (83.88 -> 98.06).
- Declarations in the order audio, blocks, pixels, size, sample put the sample product in r11 and the DMA length
  in r10 (98.06 -> 98.78). Seven of the 24 orders tried give this.
dead ends:
- A separate local for the DMA length or for the video capacity (84.2); fn_800AD500's locals (width, height, a, b,
  texSize, blockSize, frameSize) with one return expression or a running sum (0 to 83.7).
- For the last two registers (the raw audio capacity is in r4 and the format in r6 in the target; ours swaps them):
  all 24 orders of the first four statements, a texSize, format, frame or `sample + 2` local at every declaration
  position, a u8 pair for the sampling factors, the raw capacity kept in `blocks`, `size` or `audio` first (72.5
  to 89.8), the rounding split into two or three statements, operand orders in the rounding (84.5 to 88.4),
  `1 + format`, `2 *` and `<< 1` for the doubled texture, the sum regrouped (70.0 to 98.4).
- decomp-permuter: 11 minutes from the 83.88 form (its best pointed at the shared local) and 17 minutes from the
  98.06 form at -j 12: nothing past the declaration order.
- Tests with separate width, height and sampling locals, repeated audio alignment, a shift local and two texture additions kept the register swap or changed the schedule. The best form still has nine differences.
next: only r4/r6 differ, in nine instructions. Both are compiler temporaries, so look for what changes their
  order of creation: the audio rounding or the texture shift reached through a macro or inline shared with
  fn_800AD500.

## YUV2RGB

The table at 0x803CBB08 selects YUV2RGB_ first and YUV2RGB second.
The GX formats at 0x803CBAD8 are 4 and 6. Each RGBA8 tile stores 32 bytes of
alpha and red, then 32 bytes of green and blue. Flush both cache lines after
the second pair of rows.

The target reads every clamp entry as `add rA, table, Y` / `add rB, rA, colour` /
`lbz 0xa00(rB)`: the table plus the luma offset is one pointer per pixel, shared
by the three channels, and 0xA00 stays the load's displacement. Ours shares
`colour + 0xA00` and uses `lbzx` (24 loads each way).

dead ends:
- The six tables as separate arrays: MWCC pools them from the start of the
  unit's .data and keeps each base in a register. The target's base is the
  table itself, so it is one object behind one pointer.
- Direct access to the global in place of the `table` local: the base is formed
  later and the clamp loads stay `lbzx`.
- Clamp pointers (`&table->clamp[Y]`), the table offset by Y
  (`(MovieColorTable*)((u8*)table + Y)` then `->clamp[colour]`), `(p + colour)[0xA00]`,
  s16 colour terms, u32 or s16 luma, operand order: all `lbzx`.
- The null tests as `!y`, `y == 0`, `NULL == y`, with casts: `cmplwi` each time;
  the target loads 0 into r0 once and uses `cmplw` for both.
- GC/1.2.5, 1.2.5n, 1.3.2, 2.0, 2.5 and 2.7 at -O4: same `lbzx` form in a reduced test.
- Pragma probes (diagnosis only, on the offset-table form): `optimization_level 2`
  around both 60.6; `opt_loop_invariants off` and `opt_strength_reduction off`
  61.4; with `opt_propagation off` as well 71.7/55.8; with `opt_common_subs off`
  as well 77.0/63.8; `global_optimizer off` alone gives the target's null tests
  but keeps `lbzx` (54.3); `optimization_level 0`: 0. The whole file at level 2
  breaks 16 matched functions, at level 3 one (fn_800AD500).
- A separate unit for the converters. They own .text 0x800ADF60-0x800AE5B8,
  extab 0x80006860-0x80006870, extabindex 0x800087F0-0x80008808, the strings
  at 0x800E7B50 and 0x800E7B74, the table at 0x801102C0-0x801112C0 and the
  converter table at 0x803CBB08. MovStreamThread (0x800AEB18) loads 0x800E7B50
  as its string base and reads its messages at +0x74 to +0x11C, and MWCC
  addresses strings from the start of the unit's own .rodata, so it shares a
  unit with YUV2RGB's string. The .data runs fn_800AE5B8's volume table, the
  converters' table, fn_800ADD70's display list, then fn_800AD070's nodes (the
  reverse of code order), and the extab, .sdata and .bss entries sit inside
  movie.c's runs. So the converters had movie.c's flags (`-O4,p` with
  `-cpp_exceptions on`) and no per-file flag applies.
- Command-line levels on a copy of movie.c with GC/2.6 (objdiff on the two
  objects, YUV2RGB/YUV2RGB_): -O1 8.2/5.8, -O2 33.1/23.5, -O3 35.7/21.3,
  -O4 56.2/48.2; `,p` and `,s` change nothing.
- An `asm` function: under `-cpp_exceptions on` MWCC gives an asm function no
  extab entry, and both converters have one, so both are C.
- `__dcbf` keeps the global optimizer on.
- All 5040 declaration orders of the seven locals in the asm-statement form
  below: 81.82 or 81.92, and 65.08.
- In the asm-statement form, both `line` values formed before the first asm:
  80.90; `asm { dcbf 0, r8 }` with a fixed register: 72.41; `offset = 0;`
  before `row = dst;`: 81.38/65.78.
worked (scratch only, not in the source):
- The cache flushes as asm statements in place of `__dcbf`:
  `register u32* line = dst; asm { dcbf 0, line }`, then `line = dst + 8;`
  and a second `asm { dcbf 0, line }` (YUV2RGB_ has only the first). MWCC
  skips the IRO passes for a function with an asm statement that has side
  effects (`DisableDueToAsm` in gc2's IroLinearForm.c), and that gives the
  target's `li r0, 0` / `cmplw` null tests and the `add`/`add`/`lbz 0xa00`
  clamp form with no pragma. With the inline helpers: YUV2RGB 81.82,
  YUV2RGB_ 65.08 (objdiff on the two objects).
- The helpers written out in the loop body (their parameters likely stay
  as temporaries with the IRO passes off). With function-scope
  `s32 red, green, blue, left, right` and `u8 cu, cv`, `cu = *u++; cv = *v++;`,
  the three colour terms, then `left`/`right` from `y` for the top row and
  from `bottom` for the bottom row, stores as `dst[offset]`,
  `dst[offset + 8]`, `dst[offset + 2]`, `dst[offset + 10]` (the second block
  adds 1): 98.47. Declaring `table, row, bottom, u, v, remaining, offset` in
  that order and writing `offset = 0;` before `row = dst;`: 100.
- Full build with that form in movie.c: YUV2RGB 56.88 -> 100, YUV2RGB_
  48.84 -> 93.03, unit .text 93.11 -> 99.48, extab and extabindex 100,
  fn_800AD6BC unchanged; report_compare 2 improved, 0 regressed; sha1 4 OK.
  The source is `build/.match_grind/sweep/best_converters.inc`; it replaces
  lines 577-714, helpers and all. AGENTS.md bars new asm, so it stays out
  until the user decides.
next: apply that file if the user accepts the asm statements. Apart from
pragmas, which are not allowed, no other way to skip the IRO passes was
found.

## YUV2RGB_

Each RGB565 tile stores 32 bytes. Use six green bits. The first blue value
in each pair has an arithmetic right shift after a mask. The second uses
a rotate and insert. Keep the cache flush on the last pair of rows.
Same clamp addressing and same cause as YUV2RGB.
dead ends (in the explicit asm-statement form):
- `u32` or `s32` locals for the two packed pixels: 64.8; one expression per
  store, `(a << 16) | b`, is 93.03, and `b | (a << 16)` 73.2.
- New locals for the bottom row's luma: 79.1. Luma lookups written inline:
  70.2 for both rows, 63.9 for the bottom row only.
- Other orders of the three colour terms or of the red, green and blue
  statements: 93.03 at best. All 12 orders of the four setup statements tie,
  and all 5040 orders of the seven helper locals give 92.6 to 93.03.
next: two gaps remain. In the setup block the target issues `mullw` for
width times height fifth, after `srawi` of height and the `bottom` add; ours
issues it third, as YUV2RGB does in both. In the bottom-row pair of each
block the target forms the left pixel's three sums before the right one's;
ours interleaves them, and the registers follow. trace.target reports six
CONFLICTs there, so pair by hand before searching. Check
`AFTER PEEPHOLE FORWARD` (after the first scheduler) against the target's
order: the bottom row keeps dead `rlwinm` copies until colouring.

## Open questions

- Check the range of the color table for extreme chroma values. A local
  instruction comparison covered 35 synthetic frames per format. The output
  bytes and cache-line addresses agreed for those frames. Playback is untested.
- Compare the exception tables after each code change. In the current object,
  two bytes differ in `extab` (+0x58 and +0x60). Five differ in `extabindex`.
  Check frame sizes and code lengths for the four functions above. Both
  sections match with the asm-statement form of the converters.
  The color tables, error strings, and small data now match. Keep the unit
  NonMatching until the code and both exception sections match.
