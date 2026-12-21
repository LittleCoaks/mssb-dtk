# main/HVQM4/hvqm4dec  (.text 99.94%, 32/33 functions matched)
readability pass pending: none

Build: `mw_version="GC/1.2.5"`, no extra flags (auto-inlining is on). The three helpers the target calls with bl are
kept out of line by their source shape: fn_800E0CC8 with a `value` local before the return, fn_800E20A0 / fn_800E2310
with the 16 multiply-adds written out (a loop there makes them small enough to inline).

HVQM4Work's old `reader[13]` is split by role (user-approved, offsets and object code unchanged): dcReader[3] 0x30D8,
dcRunReader[3] 0x3114, weightReader[3] 0x3150, valueReader[2] 0x318C, runReader[2] 0x31B4. The names describe use;
they are not the original names.

| function | status | pct | what is left |
|---|---|---|---|
| fn_800E46D4 | pending | 99.98 | Frame 0x138 vs 0x148; every register and the cursor offset (0x60) match. 13 to 20 bytes of locals declared ahead of the cursor array are missing |

## Shared helpers
- SETUP_STREAM starts at the block base and advances by the header offset. The inline readTree takes the
  tree and stream separately from the reader before applying the sign and shift parameters.
- Each HVQM4Cell holds a base byte followed by a mode byte, as read by MCBlockDecDCNest. A post-increment
  on the cell pointer when writing mode gives the chroma stores in Ipic_BasisNumDec.
  MCBlockDecDCNest walks plane and cursor together with the loop locals declared before both pointers.
- `decodeSymbol` reads the tree before the bit cursor. It handles weights and decode_PB_cc run lengths.
  Return the leaf directly. This gives both fn_800E1708 and fn_800E1BB4 a 0x30-byte frame.
- `huffDecode` keeps the bit and value locals for Ipic_BasisNumDec and decode_PB_cc.
  fn_800E10B4, fn_800E3860 and fn_800E423C call fn_800E0CC8 out of line.
- `getByte` (8 READ_BITs into an s16) is the leaf read of fn_800E0904; its locals give the target's 0x30 frame.
- `blockMean` (mean of 16 sums, with an `s32 sum` local) ends fn_800E20A0 / fn_800E2310; its slot puts block/acc at
  the target's offsets.
- `readEscaped(w, reader)` (sum Huffman symbols while they hit the escape bounds) is shared by fn_800E10B4,
  fn_800E423C and fn_800E3860. It returns s32; fn_800E10B4 truncates with (s16) at the call.

## fn_800E46D4
worked:
- Behaviour fix: mvx/mvy persist across macroblocks and reset to 0 only when the reference picture changes
  (target: `li r23/r24, 0` inside the change branch, `add r24, r24, r6`; reference getMVector accumulates) (94.85 -> 96.47).
- `refSet` declared before `w` (match_sweep) (97.02).
- `static inline readMV(reader, shift)`; shift and range in locals; cursor set-up after the two calls (83.7 -> 94.85).
- The second and third plane starts come from a local pointer (`p = outY + plane 0 pixels`, then `p += plane 1
  pixels`): the target chains them in r3 and keeps outY (97.02 -> 97.44; `outY +=` scores the same but
  overwrites the parameter's register).
- readMV adds `(!bit ? 0 : 1) << k`: the target loads 1, tests the bit and loads 0 on the zero arm with one
  `bne`. `(bit ? 1 : 0)` gives `beq` + `b` (97.44 -> 98.31; with the pointer 98.41).
dead ends:
- The reference's `getMVector(&mv, reader, bits)` as a static inline (96.11, frame 0x108); calling readMV from it
  leaves readMV out of line (74.4).
- The reference's helper layer (resetMCHandler, setMCTop, setMCTarget, setMCNextBlk, setMCDownBlk as static
  inlines): each one alone scores the same (reset 96.36), all together with getMVector 95.4; frame not reached.
- Helper layer with the target's instructions: setMCTop, setMCNextBlk, setMCDownBlk and resetMCHandler as static
  inlines, each with its own `s32 i` loop; the reference getMVector (bit loop and READ_BIT inside, `range`, `val`,
  `k` declared in that order); locals `cursor[3]; w = seq->work; mvx; mvy; refSet; x; y`. Every instruction
  equals the target's. Every saved register is one below the target's, except seq, which takes r31 where the
  target has r19 (97.48 with the unused `i` and `p` still declared). Without them the frame is 0x128 with the
  cursor at 0x50. The target touches no stack slot outside the cursor array.
- Reading getMVector's bits through `static inline int readBit(reader) { int bit; READ_BIT(reader, bit); return
  bit; }` with `int bit = readBit(reader);` in the loop adds four slots below the cursor and changes no
  instruction: cursor at the target's 0x60, frame 0x138 against 0x148 (four words above still missing), same
  register shift (97.67). The unit's existing u8 getBit adds only two. Rewriting the shared getBit that way
  breaks fn_800E423C and four other functions.
- In that form nothing moved seq off r31: where `w` or the cursor array is declared, a local copy of seq, a
  `void*` parameter, K&R parameters, `register`, getMVector's parameter order, setMCTarget as an inline,
  resetMCHandler with separate data/data2 stores or a `void*` out, a `proc` local, an `int` or `u8` bit.
  The reference's ref_x/ref_y locals change the code. Declaring `k` before `val` in getMVector gives seq r25,
  but the named locals then sit above the inline temporaries (r25-r31, not r19-r25). A `u8 shift` local for
  the X shift (found by the permuter) aligns most saved registers but leaves seq at r31 and swaps the operands
  of `x * 2 + mvx`. Removing the getMVector calls or one of the two block calls moves seq to r23 / r21.
- The four helpers alone score 98.41 (frame 0x130). Keeping the then-unused `i` and `p` gives 0x138 with the
  cursor at 0x60 (98.70); not kept, since nothing uses them. The committed body with readBit and the setMCTop,
  setMCNextBlk and setMCDownBlk helpers also reaches the cursor at 0x60 only with `i` left unused (98.70;
  98.41 without it). The cursor offset alone is worth about 0.3; the register shift is the rest.
- getBit in readMV (87.4; with an `int bit` local 94.85, frame 0x110); range wrap in an inline (73.3, 93.2 with
  getBit; frames 0x100 / 0x118); match_sweep (2 rounds, nothing).
- readMV with `bit << k` or `(bit != 0) << k` (89.2); an `s32 one` set by if/else in either order (96.9 to 97.8);
  the u8 bit read written out in place of READ_BIT (same). `mvx + x * 2` as the argument: same code.
next: seq's register. The target's order (seq r19, y r20, outY/x r21, refSet r22, mvy r23, mvx r24, w r25) is
  what GC 2.6 gives when one value is pushed because every remaining value has degree K or more: that value is
  coloured last and its group follows in vreg order (diagnostics.md, the spill-pick entry). So the original
  likely has more values live in the x loop than the form above, for example coalesced parameters of more
  inlined helpers. Such locals would also explain the four unused words above the cursor. The GC 2.6 tracer does not
  reproduce this function (it spills seq), so test on GC/1.2.5. The whole unit compiles in under a second
  with the unit's flags, and a word-by-word compare with the target's register map is enough to see seq move.

## Open questions
- Mode 6 is the raw block path in IntraAotBlock and fn_800E3E3C. No HVQM4 mode enum is in the headers.
  A stream pointer followed by a row pointer and a four-row countdown matches the raw copy in IntraAotBlock.
- The three .bss tables (lbl_80328DA0 clamp, lbl_80328FA0 16-step reciprocal, lbl_80328FE0 1/n) keep their
  placeholder names. symbols.txt split lbl_80328FA0 (0x840) into 0x40 + lbl_80328FE0 0x800: fn_800E0488 fills them
  in two loops and fn_800E1708 / 1BB4 index the first only with a 4-bit difference.
- HVQM4Stream matches the first 0x10 bytes of HVQM4Reader (ptr, start, size, cur, mask), so the reader may be a
  {stream, tree} pair in the original. Measured only through a cast (see Shared helpers).
- fn_800E11C8 mixes `int` (cols, rows, copyW) and `s32` locals; the `int` ones are what the target's scheduling needs.
- Reference: github.com/Tilka/hvqm4 `h4m_audio_decode.c`, a public HVQM4 1.3/1.5 decoder. Its `symbols.inc` lists
  the function symbols of the debug HVQM4 SDK build (README: "PK: Out of the Shadows" links it, nothing inlined);
  the bodies and comments are the reimplementer's.
  Checked against the reference body, arguments and callers: Ipic_BasisNumDec, IntraAotBlock, decode_PB_cc,
  MCBlockDecDCNest (applied), fn_800E423C spread_PB_descMap, fn_800E2898 IpicBlockDec, fn_800E46D4 BpicPlaneDec,
  fn_800E4FF4 HVQM4DecodeIpic, fn_800E591C HVQM4DecodePpic, fn_800E5940 HVQM4DecodeBpic.
  Proposed from argument lists and position in the call graph only, not checked line by line:
  fn_800E0488 init_global_constants (not in symbols.inc), fn_800E07E8 setHVQPlaneDesc (not in symbols.inc),
  fn_800E0904 _readTree, fn_800E0CC8 decodeHuff, fn_800E10B4 IpicDcvDec, fn_800E11C8 MakeNest,
  fn_800E156C WeightImBlock, fn_800E1708 GetAotBasis, fn_800E1BB4 GetMCAotBasis (not in symbols.inc),
  fn_800E20A0 GetAotSum, fn_800E2310 GetMCAotSum, fn_800E29DC IpicLineDec, fn_800E2AB0 IpicPlaneDec,
  fn_800E2B8C initMCHandler, fn_800E2C18 _MotionComp, fn_800E32E8 MotionComp, fn_800E3860 PrediAotBlock,
  fn_800E3E3C MCBlockDecMCNest, fn_800E4AC8 HVQM4InitDecoder, fn_800E4AE8 HVQM4InitSeqObj,
  fn_800E4B1C HVQM4BuffSize, fn_800E4B90 HVQM4SetBuffer.
  The three picture entry points are 100% but declared in libs/HVQM4/include/HVQM4/hvqm4dec.h and called from movie.c.
  The inline helpers here correspond to library functions that this build inlined: decode_PB_dc, readTree, getBit,
  getByte, decodeSOvfSym (readEscaped). fn_800DFDD4 is the IMA ADPCM audio decoder.
- movie.h declares fn_800DFDD4 as (void*, void*, u8, u32, u32, void*); ours is (u8*, s16*, u8, u32, u32,
  HVQM4AudioState*), compatible at the ABI level.
- Callee-saved numbering was the main residue in 10B4, 2AB0, 32E8, 3E3C and 46D4 (only 46D4 is left), with one shared pattern:
  the target gives the parameters (and their induction pointers) the lowest registers and the first loop counter
  r31; ours gives the parameters the highest. Same under GC/1.0-1.2.5n, so it comes from the source shape.
  Not explained by declaration order, an inline wrapper, or indexed vs walking cursors (see MCBlockDecDCNest).
  fn_800E32E8 breaks the pattern (target cursor r31), and matched fn_800E20A0 numbers its params r26-r31 in order.
  Dropping the `plane` local helped 32E8 and 3E3C only. The reference's helper layering did not help anywhere it was
  tried (2C18, 46D4, MCBlockDecDCNest); the original 1.3 code is not split along the reference's (1.5) function lines below the
  bl boundaries.
- HVQM4Plane +0x10 / +0x18 are the per-macroblock block index and pixel offset tables (reference: mcb_offset /
  pb_offset), now arrays.
