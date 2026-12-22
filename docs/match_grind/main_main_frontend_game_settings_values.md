# main/main/frontend/game_settings_values  (.text 100.00%, 3/3 functions matched)
Status: complete

## Open questions
- The gameSettings struct (include/main/frontend/game_settings_screen.h) has no named fields for 0x36 (mode flag), 0x37+port (last direction), 0x3B/0x40 (slot counters and their copies), 0x45/0x55 (4x4 per-port tables and their copies), 0x65/0x69 (per-port value and its copy). The unit reads them through the local `GS(off)` byte macro.
- Process code 0x30 (updateCharacterSelectProcessCode) is not in CHAR_SELECT_PROCESS; playMenuInputSound(0x2) is a sound id. Both stay literals.
- Unit boundaries are by default rule (docs/splits.md). gameSettings_noOp's only caller is in frontend/game_settings_related (the next unit); resetGameSettingsToDefaults's callers are in menus/main_menu/title_screen. All three functions work on gameSettings, which frontend/game_settings_screen defines. Nothing here proves which unit either function belongs to.
- gameSettings_noOp ends in a loop with no body (bound 4 in Toy Field, else 2); the body was presumably compiled out in the retail build.
