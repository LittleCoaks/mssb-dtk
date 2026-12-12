# game/game/stadium/sta_c6  (.text 99.99%, 31/32 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_E5A84 | exhausted | 99.79 | The target restores r31 through r28 before r0. The current code restores r0 first. |

## fn_3_E5A84
dead ends:
- Changing the order of local declarations, adding a return or using a mode local has no effect.
- Signed and unsigned draw flag temporaries, explicit casts, separate camera or view locals, and inline visibility helpers leave the same five loads or affect the callers.
- Returning visibility changes the two inlined copies or adds a byte conversion.
- The u8 return declaration for fn_800B3C04 in nlopez99/mssb-decomp matches this function. The same change here regressed the definition and callers in other units. Keep the shared int declaration.
next: none. A trial link differs in 12 bytes at game.rel file offset 0xE5D70 in the register restores.

## Open questions
- The field layout at .bss 0xAE50..0xAEDF matches all 0x90 bytes. The uses of the reserved bytes remain unknown.
- The first group can test the previous inner index before the first iteration when X is held.
- The type and purpose of g_Minigame._19A6 are unknown. Values above one select the all-hit layout.
