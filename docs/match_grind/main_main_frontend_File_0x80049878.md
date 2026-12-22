# main/main/frontend/File_0x80049878  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- lbl_803C5EF8 has no repo declaration; declared `extern u8 lbl_803C5EF8[0xC];` in include/main/frontend/File_0x80049878.h. Only the first 8 bytes are written (zeroed).
- gameSettings (GameSettingsScreenState) has no named fields at 0x36, 0x3B..0x64, 0x65..0x6C; reached through the `GS` byte view, 0x3E as s8 (shared layout question with frontend/start_game, frontend/control_options_screen, frontend/game_settings_input).
- `inningSetting._pad_6[0]` is written 0; the byte needs a real field name.
- Enum-shaped literals with no enum: `g_Challenge.currentNode == 0x2A`, `g_d_GameSettings._06 == 2`, gameSettings.step values 1 and 3.
- Static_Stats_Tables.gameSettingsInitialized holds FALSE/TRUE (set FALSE in captain_select.c, TRUE here); unnamed.
