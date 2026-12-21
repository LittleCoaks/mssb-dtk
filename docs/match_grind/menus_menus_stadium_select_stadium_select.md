# menus/menus/stadium_select/stadium_select  (.text 100.00%, 6/6 functions matched)
Status: complete

## Open questions
- Flip to Matching pending (configure.py edit not made by the match run): .text, .rodata and .data are 100%, the object's sections have the split's sizes (0xF44, 0x50, 0x5C8, no .bss), the definitions are in reverse address order and REP_HEADER_DATA_FN is set. The neighbours rep_0398 and teamselect are already Matching with the same kind of repHeaderData label, so no symbols.txt change is expected.
- lbl_803CBCD8[0] is the randomizer-active flag and [1] the remaining re-roll count; no names yet.
