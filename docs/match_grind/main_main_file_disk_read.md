# main/main/file/disk_read  (.text 99.32%, 7/8 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| DecompressDiskData | pending (user decision) | 96.90 | Every instruction is right and only register numbers differ, but the draft still has three fake `li r28-r30, 0` lines. The only fake-free form that matches puts nearly all of the body in asm statements with named registers (below). It needs approval: C forms exist for many of its instructions. |

## DecompressDiskData
worked:
- `register DataVars *v; asm { lis v, gDataDecompressorValues@ha; addi v, v, gDataDecompressorValues@l }`: 95.09 to 96.90, and no difference is left with register numbers masked. Evidence for the statement: no C form in GC/1.3.2 to 2.7 puts both halves of an address in the same saved register (see the dead ends).
- Upstream's `#pragma opt_unroll_factor_limit` did nothing and is removed (same score).
- The rest of the draft is upstream's. `mtctr`, the label and `bdnz` are asm because no C loop gives a counted loop without a zero-trip guard. `li r28-r30, 0` is fake: the instructions vanish and only force r27-r31 to be saved. Without them the score is 90.36 (84.34 with the C address), so they stay until the user decides.
- Best plain C, not applied: `do { *tP = tP[-lookBack]; tP++; } while (--repetition);` (same semantics as the target's mtctr loop, including a wrapped count of 0), with `repetition` not `register`, no `i`, and no pragma (the pragma is a no-op): 80.90.
dead ends:
- `for (i = 0; i < repetition; i++)`, `while (repetition--)`, `while (repetition-- != 0)`, `for (; repetition > 0; repetition--)`, `for (i = repetition; i != 0; i--)`, indexed `tP[i] = tP[i - lookBack]`, separate `src` pointer: all unroll 8x with a zero-trip guard, 1.2 to 33.9.
- do/while variants (`++i < repetition`, `tP < end`, `tP != end`, `--i != 0`, `repetition-- > 1`, decrement in the body, `for (;;)` with break): 76.9 to 80.9, all `subic.`/`bne` or `cmplw`, never mtctr.
- `*tP++ = tP[-lookBack]`, `*(tP - lookBack)`, s32 repetition, one-expression repetition: neutral.
- With the asm address in place: `for`, `while` and do/while copy loops, a `static inline` byte writer or bounds check, `u8`/`u32` temporaries, and every spelling of the bounds check give the same volatile registers as the draft, or change the instruction order.
- Shared `register u32` locals, one for the pointer in the literal path, the old BytesToRead and the copy source, another for DataWriteBottom and the copy destination: all volatile registers match with a do/while on BytesToRead. That needs MWCC's IRO optimizer off, which took a `sync` the target doesn't have; `mtctr` and `bdnz` don't turn it off. With it on, the best of 1,500 forms leaves 5 register fields wrong. r28-r30 are still not saved. So the volatile registers alone don't rule out C.
- An uninitialised local read only by dead code after the loop saves one more register with no instruction. r28-r30 would take three, and nothing in the target supports them.
- Permuter: not run. It can't parse asm statements, and the draft has no instruction or order difference left.
- Diagnosis only: `#pragma opt_unroll_loops off` / `opt_unroll_factor_limit 0` change nothing; GC/1.3.2, 2.0, 2.5, 2.7 and 3.0a3 give the same loop shapes as 2.6. So the target's loop is not a compiler-setting effect.
- Dropping `volatile` from DataWriteBottom/DataWriteTop in the header: 79.86, restored (only this file uses those fields).
- Clean asm test (whole copy loop as one asm block, no C statement inside it, no `li r28-r30` lines, no pragma), measured 2026-12-10:
  - Named `r0`/`r5` in the block, `tP` load/store inside or outside it: 78.91 to 82.28. Naming `r0` in an asm block stops MWCC from using r0 anywhere else in the function. So if the original copy loop named r0, the rest of the function's r0 uses were asm too.
  - C locals for the temps (`subf src, lookBack, tP; lbz b, 0(src); stb b, 0(tP)`): 80.47, or 83.83 with `mtctr` in its own block before the `tP` load. The C parts then match apart from numbering, but r28-r30 are no longer saved, so lookBack lands in r30 and the frame is 0x10 instead of 0x20.
  - So an asm copy loop alone does not reproduce the target. An asm statement that names r27 also makes the saves appear, without the fake `li` lines (see the evidence below).
- `register` on any mix of dataFlag, repetition, lookBack, i and tP in the do/while (80.90) and `for` (11.93) forms: no change. The asm draft with `gDataDecompressorValues.` in place of `v->`: 90.52.
- The copy loop in a `static inline` helper (do/while or `for`, returning tP or taking `v`): the same scores as the plain forms.
- The target's copy loop is exactly the remainder loop MWCC emits for `for (i = 0; i < repetition; i++)` (`mtctr; subf; lbz; stb; addi; bdnz`), minus the zero-trip guard and the 8x main loop.
- More loop forms: do/while with signed `--n > 0` or `n-- != 1` (`subic.`/`cmplwi` loops), `for` with a u8 or u16 counter (`cmplw` loop with `clrlwi`), `for` with an int counter or an end pointer (guard and 8x unroll). None gives a ctr loop without a guard.
- `v` formed in r31: `register DataVars *v`, `v` named inside an asm block, `(DataVars *)(u32)&...`, a u32 address local, `#pragma register_coloring off`: all give `lis r3` then `addi r31, r3`.
- Whole-file compiler sweep: GC/1.3.2 to 2.7 keep the other seven functions at 100 and this one at 95.09. GC/1.0 to 1.2.5n and 3.0a3 to 3.0a5.2 drop the other functions to 34-77, so the file is a 1.3.2-2.7 build. 3.0a3 and later do form `v` as `lis r30/r31; addi` in one register like the target (asm draft 95.86), but still unroll with a guard.
- Evidence on asm in the original (tested with GC 2.6; the rules are in mwcc-tools' gc2/src):
  - It is a C function. The target has an extabindex entry for it, and an `asm` function gets none, with `nofralloc` or `fralloc`. The earlier conclusion that it was an `asm` function was wrong.
  - `lis r31, X@ha; addi r31, r31, X@l` occurs nowhere else in the binary, and C never gives it (above).
  - Every other variable-count ctr loop in the binary has a zero-trip guard.
  - r27-r31 are saved and r28-r30 are never used. When an asm statement writes a saved register by name, MWCC saves everything from it up to r31 (`asm_used_register` in RegisterInfo.c, `update_asm_nonvolatile_registers`). Naming only r27 gives exactly this, with no fake instruction.
  - MWCC never gives a C value a register that an asm statement writes by name. If r27 was named, `subf r0, r27, r0` was asm too, so r0 was named, and then every instruction that uses r0 as scratch was asm. A test agrees: with the literal path in C and the rest in asm, the literal path moves to r7/r8.
  - The scheduler also orders asm statements in a C function. The bounds check below is written in plain order, and MWCC emits it in the target's order.
  - Not proven: the unsigned compare (`xor`/`cntlzw`/`slw`/`srwi`) is a compiler idiom, so this reading means someone pasted compiler output into the asm.
- Form that matches (100%, not applied). C keeps the calls, their arguments and the branches:

```c
void DecompressDiskData(void)
{
    register DataVars* v;
    asm {
        lis v, gDataDecompressorValues@ha
        addi v, v, gDataDecompressorValues@l
    }
next:
    if (ReadBits(LZSS_FLAG_SIZE))
    {
        ReadBits(LZSS_BYTE_SIZE);
        asm {
            lwz r5, DataVars.DataWriteTop(v)
            addi r0, r5, 1
            stw r0, DataVars.DataWriteTop(v)
            stb r3, 0(r5)
            lwz r3, DataVars.BytesToRead(v)
            addi r0, r3, -1
            stw r0, DataVars.BytesToRead(v)
        }
    }
    else
    {
        ReadBits(v->LookBackSize);
        asm { addi r27, r3, 1 }
        ReadBits(v->RepetitionSize);
        asm {
            addi r6, r3, 2
            lwz r5, DataVars.BytesToRead(v)
            subf r3, r6, r5
            stw r3, DataVars.BytesToRead(v)
            srwi r3, r3, 31
            lwz r0, DataVars.DataWriteTop(v)
            lwz r4, DataVars.DataWriteBottom(v)
            subf r0, r27, r0
            xor r0, r4, r0
            cntlzw r0, r0
            slw r0, r4, r0
            srwi r0, r0, 31
            or. r0, r3, r0
            bne bad
            mtctr r6
            lwz r4, DataVars.DataWriteTop(v)
        loop:
            subf r5, r27, r4
            lbz r0, 0(r5)
            stb r0, 0(r4)
            addi r4, r4, 1
            bdnz loop
            stw r4, DataVars.DataWriteTop(v)
        }
    }
    asm {
        lwz r0, DataVars.BytesToRead(v)
        cmpwi r0, 0
        bne next
    }
    return;
bad:
    asm {
        li r0, 1
        stb r0, DataVars.error(v)
    }
}
```

- Format reference: no other GameCube decomp has this decompressor; nlopez99/mssb-decomp holds the same asm draft (the source of ours). The format is the game's own bit-stream LZSS, not Yaz0 or LZ10: 1-bit flag (1 = literal), 8-bit literal, N-bit distance + 1, M-bit length + 2, and a field that spans two words keeps the leftover bits as its high part. MSSB-Editor's `crates/mssb-core/src/lzss.rs` implements it.
next: user decision on the matching form above. To flip the unit with it, the unit also needs `-common on` (the split owns gDataDecompressorValues as common `.bss`) and `lbl_802E9F80` made `static`. A trial link with those two changes gave the retail main.dol. splits.txt and symbols.txt need no change. Without approval, look for a C reason for r27-r31 being saved; the volatile registers have the shared-local answer above.

## Open questions
- `compressedFlag - 1` in case 0 of ReadDataFromDisk looks like a compression-type enum. No enum exists in the repo, so it stays literal.
- Literals with no named constant: priority 0x1f, the detached flag, segment size 0x20000, align 32, and the 0x8000 read-window size.
- The header is also included by dvdsys.c, file/dvd_cancel_callback1.c, file/dvd_init.c and sound/sound_setup.c (scores now: .text 71.40, 100, 99.65, 100).
- `volatile` on DataWriteBottom/DataWriteTop (and ReadOffset, segmentCount) in DataVars: only this file touches the write pointers, so it is unproven whether another thread polls them; removing it costs DecompressDiskData about 1 point.
- fn_800A6870, fn_800A6890 and fn_800A68D4 (gap functions placed by default) touch only the loader state lbl_803C6CF8 (0x6D0, 0x6D8, 0x6F0, 0x714, 0x630 semaphore, thread2), never gDataDecompressorValues. The same state is used by dvdsys.c, which starts right after at 0x800A6900, and the two ARQ callbacks are passed only by fn_800A77A0 (file/dvd_init.c). They may be the head of dvdsys.c rather than the tail of this file.
- The byte at loader state 0x714 is a load-state value (0..4 here and in dvdsys.c); enum-shaped, no enum exists. 0x6D0/0x6D4/0x6D8 look like a retry reload count, a countdown and its enable flag; left as LS() offsets like dvdsys.c.
- system/main.c declares `void fn_800A6870(s32, s32)`; the real one is `s32 fn_800A6870(u8 enable, s32 count)` and returns the previous count.
