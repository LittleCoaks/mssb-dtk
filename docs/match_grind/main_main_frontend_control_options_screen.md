# main/main/frontend/control_options_screen  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- gameSettings (GameSettingsScreenState) has no named fields at 0x36 or 0x65..0x6C; frontend/game_setup_screen.c's SetUpSelection suggests mode at 0x36, selected[4] at 0x65, target[4] at 0x69. Readers sign-extend the 0x65 bytes (here, frontend/game_settings_input, frontend/game_settings_values), so s8 is likely. Typed fields (`u8` at 0x36, `s8 [4]` at 0x65 and 0x69) also give 100% here; adding them means rewriting the `unk33[...]` users (frontend/game_settings_values, menus/main_menu/title_screen).
- The input struct must be zeroed through a pointer local. A plain zero, `{ 0 }`, memset or an inline clear helper all lose the stores, so the original may have had another shape there.
- gameSetUpStep currentCharacterSelectProcess codes 0x30 and 0x2C have no CHAR_SELECT_PROCESS names.
- menuNumber[0], [8] and [9] hold the 0x14 and 0x6 values. These look like a menu-id enum, which the repo does not define.
- g_d_GameSettings._06 compared with 2 ("in game" per its comment) has no enum.
- playMenuInputSound ids (0x8, 0x4, 0x200), the sndFXStartEx id 0x1B7 and its pan 0x3F are literals. No SND_FXID names found.
