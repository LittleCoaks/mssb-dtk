# menus/menus/stadium_select/stadium_select  (.text 100.00%, 6/6 functions matched)
Status: complete

## Open questions
- lbl_803CBCD8[0] is the randomizer-active flag and [1] the remaining re-roll count; no names yet.
- Not flipped yet. `Object(Matching)` alone links with all four hashes passing. Folding the placeholder `.bss 0x758-0xAE0` into this unit also needs `.bss start:0x00000758 end:0x00000AE0` in its splits.txt entry and `u8 stadiumSelectLoadingMatch[0x388];` defined here in place of the `extern` (docs/splits.md, round 6 menus).
