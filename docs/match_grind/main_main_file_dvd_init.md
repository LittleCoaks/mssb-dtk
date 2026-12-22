# main/main/file/dvd_init  (merged into main/main/file/dvdsys on 2026-12-19)
Status: complete. The unit no longer exists. dvdsys.c, convert_path.c, dvd_cancel.c, dvd_cancel_callback1.c, dvd_cancel_callback2.c and dvd_init.c are one TU, main/file/dvdsys.c (.text 0x800A6900-0x800A7AD8), 100% in every section, Matching, 15/15 functions.

## Resolution
- Merging alone gave .bss thread2Stack 0, loaderFileInfo 0x1000, readThreadStack 0x103C (as the earlier probe predicted).
- Adding an unreferenced `static void createReadThread(void)` just before initializeDVDSystem, which passes readThreadStack to OSCreateThread, gave the target order thread2Stack 0, readThreadStack 0x1000, loaderFileInfo 0x2000. MWCC emits the function and mwld dead-strips it, so the DOL sha1 matches. A non-static version is stripped the same way.
- A version calling OSCreateThread made extab 96.55% (its own extab entry); a leaf body that only returns `readThreadStack + sizeof(readThreadStack)` has no extab entry (extab 100), with no pragma.
- dvdsys's old .rodata 99.67% was one byte of linker padding; lbl_800E7730 is now size 0x97 in symbols.txt (.rodata 100).
- The stripped function's real name and body are unknown; createReadThread is a guess that only needs to reference readThreadStack.

## History (before the merge)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| initializeDVDSystem | pending | 99.95 | pooled static offsets differ (fileInfo, readThreadStack, thread2Stack) and the base relocation name differs; the TU spans need merging (see open questions) |

## initializeDVDSystem
worked:
- three file statics (thread2Stack[0x1000], readThreadStack[0x1000], DVDFileInfo) in place of one extern struct: 98.37
dead ends:
- extern 0x2040-byte struct with a pointer local: 68.89. The base register is re-materialised for each access.
- `u8 *buf` with raw offsets: 80.28. Same base-register miss.
- one static struct of the same shape: 68.89. A single static is not pooled.
- declaration order of the three statics: no effect. The pool order is first-use order across the TU.
- drafting diskChunkThread/diskReadCallback/ignoreDriveStatus in this unit: no effect (none of them touch the statics).
- the three statics as function-local statics, defined after the function, or with the stack tops computed into locals first: the pool order is unchanged (fileInfo, readThreadStack, thread2Stack). It follows the first reference in the generated code, not the declaration or source order.
- probe: a function before initializeDVDSystem that uses thread2Stack (as dvdsys.c's manageFileReadingProcess would in a merged TU) gives thread2Stack 0, loaderFileInfo 0x1000, readThreadStack 0x103C. So merging dvdsys.c in alone does not give the target's thread2, readThread, fileInfo order.
- `static u8 threadStacks[2][0x1000]` with that probe: the statics are no longer pooled (74.18).
- decomp-permuter does not apply: the difference is .bss layout, not code.
next: the target needs readThreadStack referenced before loaderFileInfo, and thread2Stack before both, earlier in the TU. Nothing in the DOL's remaining code does that, so the original TU probably held a function the linker stripped. Merging dvdsys.c through dvd_init.c (5 Matching units, needs approval for their split ranges) is still required but not sufficient. Park the unit unless new evidence turns up.

## Open questions
- lbl_802EAF80 is this TU's static pool. manageFileReadingProcess (dvdsys.c, earlier in .text) also uses it. So the original TU spans at least 0x800A6900..0x800A7AD8. The .bss ownership cannot be settled by this split alone.
- diskChunkThread and diskReadCallback belong with dvdsys.c: manageFileReadingProcess recreates the thread2 thread with diskChunkThread and passes diskReadCallback as its DVD read callback; all three use the same LoadState offsets (0x6C0..0x708) through the same `LS` macro. They also post ARQ requests with aramWriteChunkCallback/fn_800A68D4 (file/disk_read range) as callbacks. Supports merging the split, not a placement against it.
- LoadState.loadType (0x717) values 0..4 select the transfer mode (0/3 decompress paths, 2 to ARAM, 3 from ARAM, 1/4 plain read); enum-shaped, no enum exists.
- ARQ owner id 0x7D0 is a bare constant in dvdsys.c and here; no name exists.
- LoadState fields 0x630 (OSSemaphore), 0x63C (ARQRequest[4]), 0x6BC..0x6C8 and 0x6E4..0x708 are still addressed by offset (`LS` macro); naming them means editing the shared header and re-diffing every includer.
- The LoadState header gained readThread, thread2, driveStatusHandlers and _6D8. All other objects are byte-identical outside the debug sections.
