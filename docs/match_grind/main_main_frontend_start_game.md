# main/main/frontend/start_game  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- gameSettings bytes 0x34, 0x35 (step), 0x3C..0x3F (read as s8) and the per-player option block at 0x45 + 4*i are unnamed; they go through the `GS` byte view. Naming them needs a GameSettingsScreenState layout shared with frontend/control_options_screen and frontend/game_settings_input.
- g_MatchInfo bytes 0x0F and 0x11, and Static_Stats_Tables._48AF[0], have no named fields.
- Enum-shaped literals with no enum: currentCharacterSelectProcess code 0x31, unregisterUIContainer ids 0xF/0x12/0x9/0x6, changeScene(0xF, 6), fn_80042D38 screens 4/0xB/0xC, menuNumber indices and the menu id 5.
- MenuLabel is declared locally here and in two sibling units.
