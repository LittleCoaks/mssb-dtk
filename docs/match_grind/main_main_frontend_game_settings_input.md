# main/main/frontend/game_settings_input  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- `MenuLabel` (menuHeaderScreens entries, label at +8, size 0x10) is declared locally here and in frontend/control_options_screen.c; it belongs in a shared header once the table is named.
- The gameSettings byte at 0x65 is read signed (s8) everywhere; a typed `s8` field would replace the `((s8 *)&gameSettings)[0x65]` view, but frontend/game_settings_values and menus/main_menu/title_screen index `unk33[...]` across those offsets, so the header was not changed (frontend/control_options_screen matches either way).
- The Static_Stats_Tables 0x48B0 write is a raw byte store into the _48AF[4] padding of Static_MSSB_Data. It needs a named field if one is found.
- Enum-shaped values left as literals: updateCharacterSelectProcessCode codes 0x2A, 0x2B, 0x30, 0x31; playMenuInputSound and sndFXStartEx ids; changeScene(0xF, 6); menuNumber 0x7 and 0x15; gs[0x34], gs[0x35], gs[0x36], gs[0x65] and gs[0x69] are unnamed.
