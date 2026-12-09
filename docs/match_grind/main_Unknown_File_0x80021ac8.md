# main/Unknown/File_0x80021ac8

Status: in progress ([O3] 2026-12-04: .data defined in C; unit 91.17 -> 99.98; 2026-12-09: fn_800227A0 matched, 17/17 at 100; not flipped)

Unit: 20.84% -> 85.85% (first pass; now .text 100%, .data 100%, see below).  First-pass sections: .text 84.6%, .bss 100% (lbl_8017E320 defined), .sdata 100% (lbl_803CB7E0 defined), .data 0% (30864 B of file-descriptor tables, not defined in C).

| Function | Size | Before | After | Status |
|---|---|---|---|---|
| fn_80021AC8 | 20 | 0 | 100 | matched |
| fn_80021ADC | 224 | 0 | 95.61 | pending |
| fn_80021BBC | 232 | 0 | 95.74 | pending |
| loadCharacterHandItem | 936 | 68.76 | 68.76 | pending (not touched) |
| fn_8002204C | 1024 | 0 | 80.75 | pending |
| fn_8002244C | 256 | 0 | 78.44 | pending |
| fn_8002254C | 212 | 0 | 100 | matched |
| fn_80022620 | 20 | 0 | 100 | matched |
| maybe_somethingAnimRelated | 364 | 100 | 100 | matched |
| fn_800227A0 | 68 | 0 | 98.82 | pending |
| fn_800227E4 | 488 | 0 | 84.54 | pending |
| fn_800229CC | 88 | 0 | 100 | matched |
| fn_80022A24 | 240 | 0 | 85.83 | pending |
| fn_80022B14 | 84 | 0 | 98.33 | pending |
| fn_80022B68 | 332 | 0 | 100 | matched |
| fn_80022CB4 | 164 | 0 | 94.88 | pending |
| fn_80022D58 | 84 | 0 | 100 | matched |

What the file is: the character / stadium / hand-item file loader on top of the ARAM transfer queue `lbl_803716B8`
(ring of 18 HandItemLoad requests at +0x18, head 0x1C8, tail 0x1C9, busy 0x1CA, four ARAM-offset tables at 0x1D8..0x1E4, flags at 0x1E8..0x1EA).
- fn_80022D58 clears the queue; fn_800227E4 allocates the 0x4D6600 byte ARAM staging area, builds the four per-file offset tables (counts lbl_803CB7E0 = 0x36, 0x17A, 0x36, 0x1D) and queues the table file; fn_800227A0 is its completion callback (sets flags 1..8).
- fn_8002204C / fn_80021BBC / fn_80021ADC / loadCharacterHandItem load a stadium file / character file / hand pose event set / hand item into `dest` (allocating when NULL), from ARAM when the matching flag is set, otherwise from disc.
- fn_8002244C / fn_8002254C are the "second half" callbacks that queue the follow-up file right after the first one; fn_80022620 clears the pending flag.
- fn_80022A24 / fn_80022B14 / fn_800229CC load or cancel a stadium's data into a spare ARAM buffer; fn_80022B68 steps the queue (also inlined in maybe_somethingAnimRelated); fn_80022CB4 is the generic enqueue.

## Log
- [S1] all 15 undrafted functions written from the asm. `queueHandItemLoad(src, dest, kind, param, callback, key)` is a static inline over the global queue (`next != tail && (dest || callback)` positive form, head re-read after the busy store); fn_80022CB4 needed its own early-return form (the inline gives 72%, the early returns 94.9%). Using the global directly instead of a `q` pointer re-materialises lis/addi like the target (fn_8002254C 76% -> 100%).
- [S1] HandItemQueue completed: spare 0x1CC, active 0x1D0, base 0x1D4, tables[4] 0x1D8 (tables[1] is the old paramTable), flags 0x1E8..0x1EA, unk55C.
- [S1] fn_80022B68 is `return advanceAramQueue();` (the existing inline under the AramQueue view macro) -> 100%.
- [S1] fn_80022A24 params as s32 (no clrlwi at entry) and `(u16)(priority + 1)` -> +5%. Local `aram = slot + 0x1E6` variants in fn_80021ADC/BC were worse (78%), reverted.
  next:
  * fn_8002204C: three near-identical enqueue blocks; target keeps one more live range (r10/r11 next index per branch).
  * fn_8002244C: target computes dest+size early and keeps the key halves in different registers.
  * fn_800227E4: the target advances two file pointers (r5 copy and r11) across the table loops; ours one.
  * loadCharacterHandItem still hand-expanded; could use queueHandItemLoad.

## Open questions
- Names are placeholders (all functions keep fn_ names; evidence for names: ADC = hand pose event sets via HandPoseEventSetFiles, BBC = CharacterFiles, 204C = StadiumFiles ids -> two ARAM files).
- .data (0x800EFBE8..0x800F7478, StadiumFiles / AramCharacterFiles / CharacterFiles / CharacterHandFiles / HandPoseEventSetFiles / handItemPatterns ...) is left to asm; unit .data is 0%.
- readability pass: constants like kind 0/2/3 (disc / ARAM-staging / ARAM) and the 0x36 / 0x1D slot counts have no enum yet; left as literals.

## [O2] session (2026-12-03): unit 85.85 -> 91.17 (report)

| Function | Before | After | Size ours/target |
|---|---|---|---|
| fn_80021ADC | 95.61 | 100 | 224/224 |
| fn_80021BBC | 95.74 | 100 | 232/232 |
| fn_8002244C | 78.44 | 100 | 256/256 |
| fn_80022A24 | 85.83 | 100 | 240/240 |
| fn_80022B14 | 98.33 | 100 | 84/84 |
| fn_80022CB4 | 94.88 | 100 | 164/164 |
| fn_800227E4 | 84.54 | 97.66 | 488/488 |
| loadCharacterHandItem | 68.76 | 76.76 | 920/936 |
| fn_8002204C | 80.75 | 80.75 (unchanged) | 1012/1024 |
| fn_800227A0 | 98.82 | 98.82 (unchanged) | 68/68 |

- fn_80021BBC: the draft read the character descriptor at AramCharacterFiles[slot + 0x1E6] (the hand-pose one);
  the game uses slot + 0x1B0 in both the size and the transfer. Fixed (behaviour change, not a score choice).
- ADC / BBC: the size comes through a local `MatchFileDescriptor* file = &AramCharacterFiles[slot + N]` (the
  target does not fold N * 16 + 4 into the load offset).
- fn_8002244C: same `file` local, and `dest = (void*)(size + (u32)dest)`.
- fn_80022CB4: one combined early return `next == tail || (dest == NULL && callback == NULL)`.
- fn_80022A24: `lbl_803716B8.spare = NULL` through the global (the target rematerialises the address there).
- fn_80022B14: active pointer read into a local first.
- fn_800227E4: global accesses (no q local, the target rematerialises after the call) and one running descriptor
  index n across the four tables -> 96 (objdiff); perm sweep reordered locals. Not kept: the sweep's do/while for the
  inner loop (not equivalent when a count is 0).
  remaining: cursor / j register swap.
- loadCharacterHandItem: rewritten over the queueHandItemLoad inline with a `u8* data = StadiumFiles` base.
- fn_8002204C: a `data` base / global-access rewrite scored higher in objdiff (79.8) but lower in the report
  (80.38 < 80.75), so the draft was kept.

Key finding for the rest of this file (fn_8002204C, loadCharacterHandItem): the target reaches StadiumFiles,
AramCharacterFiles (+0x150), CharacterFiles (+0x2190), CharacterHandFiles (+0x61B0), lbl_800F73B8 (+0x77D0),
handItemPatterns (+0x783C) and handItemPatternBySlot (+0x7854) as `addi rX, r31, off` from one base register: the
section-base addressing MWCC uses only for objects defined in the same TU (docs/matching_notes.md). Both functions
need the unit's .data (0x800EFBE8..0x800F7478, about 30 KB of file descriptors with string pointers) defined in C
before they can match. A struct overlay or a `u8*` base does not reproduce it (MWCC folds the offsets).
- fn_800227A0: zero-store vs flags-load register order only; sweep found nothing.
- readability: kind 0/2/3 and the 0x1D / 0x36 counts still have no enum.

## [O3] session (2026-12-04): .data defined in C

- .data 0x800EFBE8..0x800F7478 now defined in C from the target bytes (no relocations in the target .data: the
  descriptors are plain numbers, no string pointers). Objects in address order: StadiumFiles[21],
  AramCharacterFiles[515] (0x36 + 0x17A + 0x36 + 0x1D, the lbl_803CB7E0 counts), lbl_800F1D68 (one descriptor, the
  table file), CharacterFiles[1026] (0x36 x 0x13), CharacterHandFiles[324] (0x36 x 6), HandPoseEventSetFiles[30],
  lbl_800F73B8[0x36][2] (s8 pairs of AramCharacterFiles indices, -1 = none), handItemPatterns[2][6][2],
  handItemPatternBySlot[0x36].
- The advanceAramQueue inline (and its AramQueue view) moved above loadCharacterHandItem: both loaders end with it.
- loadCharacterHandItem 76.76 -> 100 (matched). What worked: real objects (section-base addressing), the queue tail
  as `advanceAramQueue()`, `MatchFileDescriptor* fileA/fileB` locals for the size, and `charSlot = charSlot * 6 + part`
  (the target reuses charSlot's register for the index; a separate `idx` local was 99.96).
- fn_8002204C 80.75 -> 100 (matched). What worked: real objects, `advanceAramQueue()` tail, a `file` pointer local for
  the size, and `s32 a, b` (the target sign-extends both pair bytes at load; `s8` locals were 97.95).
- fn_800227E4 97.66 -> 100 (matched). `for (j = 0; j < lbl_803CB7E0[k]; j++, n++)` (n advanced in the loop step,
  after j; `n++` in the body 96.05, `[n++]` 80.76, `n++, j++` 96.05, `n++` first in the body 97.85) plus
  `unk1E9 = 1` before `cursor = lbl_8017E320` / `n = 0` (the original order 98.18; three of the six orders give 100).
- fn_800227A0 98.82 -> exhausted: global access, q-after-store, `x = x | n` and a `u8*` flags pointer all 98.82
  (plus the [O2] sweep). Only the zero constant / flags load register pair differs.
- symbols.txt: handItemPatternBySlot size 0x3C -> 0x36 (the C object has 0x36 entries, one per character slot,
  indexed by charSlot < 0x36; the trailing 6 zero bytes are the alignment of the next TU's 8-aligned .data at
  0x800F7478). With it .data scores 100.
- Sections after: .text 99.98, .data 100, .bss 100, .sdata 100.
- readability pass (loadCharacterHandItem, fn_8002204C, fn_800227E4): done. The slot count 0x36, the per-character
  file counts 0x13 / 6 / 7 and the queue kinds 0/2/3 still have no enum; left as literals.

| Function | Status | Pct (report) |
|---|---|---|
| loadCharacterHandItem | matched | 100 |
| fn_8002204C | matched | 100 |
| fn_800227E4 | matched | 100 |
| fn_800227A0 | matched | 100 |
| all other 13 | matched | 100 |

## fn_800227A0 follow-up (2026-12-09)

fn_800227A0 (was exhausted @ 98.82%)
  [1] read the flag byte into a `u8 flags` local before the `unk1E9 = 0` store
      and write the first bit as `q->flags1EA = flags | 1;` (the other three
      stay `|=`). The target loads flags1EA ahead of the zero store, which is
      the order this gives                                   -> 100% (68 vs 68)
  readability pass: done (flag bits 1/2/4/8 have no enum in the headers; left
  as literals).

All 17 functions are now at 100% (.text, .data, .bss, .sdata 100%). The unit
is not flipped: extab is 97.73% and extabindex does not match, and a trial
`Object(Matching, ...)` flip fails the sha1 check (main.dol), so it stays
NonMatching until the exception tables are sorted out.
