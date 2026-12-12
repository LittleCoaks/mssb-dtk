# main/Unknown/dvdsys  (.text 100.00%, 7/7 functions matched)
Status: complete

## Open questions
- The last byte of .rodata is linker padding. The linked DOL matches retail.
- LoadState.cancel at +0x714 has three views. flags[0] reads the unsigned loader state and flags[1] reads completion. Other callers read bytes[1] as signed. A halfword store sets both bytes. The original declaration is unknown.
- State 1 retries a read after a decode error. State 2 tracks a pending transfer. State 4 refills the stream. State 3 releases the pending block. Its trigger is unknown. These are loader states, separate from DVDGetDriveStatus().
