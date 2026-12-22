# menus/menus/challenge/challenge_message  (.text 100.00%, 46/46 functions matched)
Status: complete

## Open questions
- `MenuScriptState::_1954AC` holds two `u16 *` glyph strings, one per window (menuMessage_countGlyphs counts their glyphs and fn_2_5135C copies them). No name yet.
- The three statics at `.bss 0x55E8` (`lbl_2_bss_55E8` text pointers, `lbl_2_bss_55F0`/`lbl_2_bss_55F8` from the `1F3E0`/`1F3E8` tables) are written only by fn_2_5135C. No name yet.
