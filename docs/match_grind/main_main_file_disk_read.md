# main/main/file/disk_read  (.text 100.00%, 8/8 functions matched)

Status: complete. DecompressDiskData matches with 7 inline `asm` instructions, approved by the project owner on 2026-12-21.

The unit builds with `-common on` because the split owns gDataDecompressorValues as common `.bss` (docs/common_bss.md);
`decompressThreadStack`, the thread stack, is `static`.

## DecompressDiskData

The committed form has 7 asm instructions and no pragma or fake code. Keep the order of its locals: most other orders
don't match. What each asm line is for:

| asm | in C |
|---|---|
| `lis v` / `addi v` | `lis r3; addi r31, r3` |
| `mr r27, lookBack`, `subf src, r27` | r30 holds the distance and only r30/r31 are saved. The `mr` emits nothing: MWCC merges `lookBack` into r27, and naming r27 saves r27-r31. Without the `subf` reading r27 the `mr` is dropped. |
| `mtctr` / `bdnz` | `addic.` / `bne` |
| `subf bytesLeft` | register numbers only (8 diff lines); C with `#pragma global_optimizer off` |

Evidence that the original had some asm:
- The copy loop is an unguarded `bdnz` loop with a variable count. In mwcc-tools' gc2/src, rewriteunknownloopwithBDNZ
  (LoopOptimization.c) is the only C path to a variable-count `bdnz`, and it always appends the zero-trip guard. About
  6,900 C-loop compiles over all 19 GC compilers, many settings and 12 loop forms gave no unguarded one. In the game,
  only this function and 11 hand-written asm functions (C3 skinning, PSMTXMultVecArray, PSMTX44MultVecArray) have one.
- It is a C function: it has an extabindex entry, and an `asm` function gets none.

How much asm the original had is not known. These also match (all measured at 0 diff lines):
- A C pointer, `register DataVars *v = &gDataDecompressorValues;`, and one asm block for the rest with r0, r3-r6 and r27
  by number. An asm `bl` makes every volatile register live back to entry, so the C address load lands in r31. One
  assumption covers everything, but the unsigned compare idiom then had to be written in asm.
- The ReadBits calls and the if/else in C and the rest in asm (commit ef31624c).
- `#pragma optimization_level 2` and 4 asm instructions (lis/addi, mtctr/bdnz), with four locals that do nothing: at
  level 2 a local that is read before a call and used only by dead code keeps a saved register. Not used, because the
  locals are fake.
- 8 asm instructions with `addi r27, r3, 1` in place of the C `lookBack` (commit 99b4dd31).

Not evidence, though it looks like it:
- `lis r31; addi r31, r31`: at least 11 functions matched from plain C have such a pair, where every volatile register
  was taken. This function has no such pressure at entry.
- r28-r30 saved and unused: naming r27 in asm does it, and so can dead C values. 13 other matched functions save a
  register they don't use.

dead ends:
- Dropping the `(u8 *)` cast on BytesToRead without a pragma: about 13,000 tries, one register short.
- Any asm-free form. The best is 10 diff lines (level 2 and the fake locals): the address pair and the loop.
- `opt_unroll_factor_limit` and `register_coloring` are not pragmas GC 2.6 knows, so tests with them showed nothing.
- Removing `volatile` from DataWriteBottom and DataWriteTop in the header lowers the score.

- Format reference: no other GameCube decomp has this decompressor; nlopez99/mssb-decomp holds the same asm draft (the source of ours). The format is the game's own bit-stream LZSS, not Yaz0 or LZ10: 1-bit flag (1 = literal), 8-bit literal, N-bit distance + 1, M-bit length + 2, and a field that spans two words keeps the leftover bits as its high part. MSSB-Editor's `crates/mssb-core/src/lzss.rs` implements it.

## Open questions
- `compressedFlag - 1` in case 0 of ReadDataFromDisk looks like a compression-type enum. No enum exists in the repo, so it stays literal.
- Literals with no named constant: priority 0x1f, the detached flag, segment size 0x20000, align 32, and the 0x8000 read-window size.
- The header is also included by dvdsys.c, file/dvd_cancel_callback1.c, file/dvd_init.c and sound/sound_setup.c (scores now: .text 71.40, 100, 99.65, 100).
- `volatile` on DataWriteBottom/DataWriteTop (and ReadOffset, segmentCount) in DataVars: only this file touches the write pointers, so it is unproven whether another thread polls them; removing it costs DecompressDiskData about 1 point.
- fn_800A6870, aramWriteChunkCallback and fn_800A68D4 (gap functions placed by default) touch only the loader state g_DiskLoader (0x6D0, 0x6D8, 0x6F0, 0x714, 0x630 semaphore, thread2), never gDataDecompressorValues. The same state is used by dvdsys.c, which starts right after at 0x800A6900, and the two ARQ callbacks are passed only by diskChunkThread (file/dvd_init.c). They may be the head of dvdsys.c rather than the tail of this file.
- The byte at loader state 0x714 is a load-state value (0..4 here and in dvdsys.c); enum-shaped, no enum exists. 0x6D0/0x6D4/0x6D8 look like a retry reload count, a countdown and its enable flag; left as LS() offsets like dvdsys.c.
- system/main.c declares `void fn_800A6870(s32, s32)`; the real one is `s32 fn_800A6870(u8 enable, s32 count)` and returns the previous count.
