# main/main/system/memory_stack  (.text 100.00%, 8/8 functions matched)
Status: complete

## Link evidence
The split assigns the 12 bytes at 0x803C7898–0x803C78A4 to common `.bss`.
Define `g_MemoryStack` as a `MemoryStack` in this unit.
Without `-common on`, the linker puts it at 0x802F93A0 and all four checksums fail.
With the flag, it links at 0x803C7898 and all four checksums pass.
The eight functions match with either setting.

## Open questions
- The name `_OSAllocFromHeap` suggests a Dolphin SDK function. This function advances the low end of the game's memory stack. Consider `stackAllocLo` in a separate naming pass.
