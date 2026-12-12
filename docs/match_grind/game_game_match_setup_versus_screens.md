# game/game/match_setup/versus_screens  (.text 100.00%, 20/20 functions matched)
Status: complete

## Open questions
- lbl_3_common_bss_1323C is a pointer to the VsScreenState struct (declared only in this .c). The symbol size 0x288 is probably the pointee size.
- g_Scores._pad_AC is a real u8 field (also used by batter_ai.c). Rename proposal: not applied, because it touches another unit.
- Naming proposals, not applied, medium confidence: fn_3_21C90 is the camera fade-out draw process; fn_3_21DE4 is the matching fade-in; fn_3_24708 is per-entry logic for the vs, star-chance and homerun screens.
