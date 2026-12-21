# main/HVQM4/hvqm4dec  (.text 100.00%, 33/33 functions matched)
Status: complete

Build: `mw_version="GC/1.2.5"`, no extra flags (auto-inlining is on).

## Before editing
- `getBit` is the only bit reader. Its `next` local (the byte read at a refill) sets the saved registers of
  fn_800E46D4: without it `seq` takes r31 where the target has r19.
- decodeHuff is inlined where a function calls it directly (Ipic_BasisNumDec, decode_PB_cc) and called with `bl` from
  inside the inline helpers. decodeSymbol is the same loop without the `value` local; GetAotBasis, GetMCAotBasis and
  the run lengths of decode_PB_cc need it.
- fn_800E20A0 and fn_800E2310 have their 16 multiply-adds written out. A loop makes them small enough to inline.
- fn_800E46D4 keeps the macroblock's type and mode in two HVQM4RunDecoder locals, as fn_800E423C does. The target only
  shows that 13 to 20 bytes of locals without a register are declared ahead of the cursor array; the two structs are
  the fit where every local is used. Two unused structs, or four unused s32 locals, give the same bytes.

## Reference
The same library version is decompiled in github.com/PattyTrish/unending-occlusion (`src/hvqm4dec/hvqm4dec.c`, Eternal
Darkness, CC0), adapted from github.com/projectPiki/pikmin (CC0), which has a later version with a 32-bit bit reader.
Built with this unit's flags, 20 of the 26 functions compared are byte-identical to ours; the other six have the same
length. github.com/Tilka/hvqm4 lists the function names of the debug SDK build (`symbols.inc`).

## Open questions
- Names: the reference has fn_800E10B4 IpicDcvDec, fn_800E2AB0 IpicPlaneDec, fn_800E2C18 _MotionComp, fn_800E32E8
  MotionComp, fn_800E3860 PrediAotBlock, fn_800E3E3C MCBlockDecMCNest, fn_800E423C spread_PB_descMap and fn_800E46D4
  BpicPlaneDec. The tables are lbl_800E82D8 mcbtypetrans, lbl_80328DA0 clipTable, lbl_80328FA0 divTable, lbl_80328FE0
  mcdivTable, lbl_803CC3F8 readTree_signed and lbl_803CC3FC readTree_scale. The renames need symbols.txt.
- fn_800DFDD4 is the IMA ADPCM audio decoder. movie.h declares it as (void*, void*, u8, u32, u32, void*); ours is
  (u8*, s16*, s32, u32, u32, HVQM4AudioState*), compatible at the ABI level.
- Mode 6 is the raw block path in IntraAotBlock and fn_800E3E3C. No HVQM4 mode enum is in the headers.
- HVQM4Stream matches the first 0x10 bytes of HVQM4Reader. In the reference the reader is a {stream, tree} pair.
