# menus/menus/character_select/character_select  (.text 100.00%, 67/67 functions matched)
Status: complete

## Open questions
- `lbl_80353B98` (a second lineup table, fully written here) has no name yet. Only css_fillSlotRandomly shows that its roster slot is unsigned; the menus never read the table.
- `#pragma dont_inline` still guards css_updateStartMatchConfirm. Without it that function inlines into teamSelectScreenMain (39.69%). Check the translation unit boundary first.

## Challenge presets and saved lineup

- The menus loader at 0x554 reads 0x46E0 bytes from ZZZZ.dat +0x06CF8800 into Static_Stats_Tables at 0x8034E9A0. The first 54 records have a 0xA0 stride. Each record holds its character ID at +0x24.
- The presets start at ZZZZ.dat +0x06CFCB80, or 0x80352D20 in memory. Add 0x48 per captain group and 0x12 per preset. There are 12 groups and four presets per group. Bytes 0 through 8 hold character IDs. A value of 0xFF marks an empty slot. All nine trailing bytes are 0x0A in each retail preset. Preserve those bytes.
- Use the 12-byte table at 0x80108EC4 to map a captain ID to a group. The first slot can differ. For group 11, preset 0 starts with gray Dry Bones (48). Presets 1 through 3 start with Bowser Jr. (19). Preset 0 has no players for groups 6 through 10. Preset 3 contains only the captain for all groups.
- fn_2_6AF4 and css_applyChallengeOpponentPreset require an opponent ID from the captain table. The retail comparison sign-extends the byte at g_Challenge +0x441F. The unsigned view remains available to other callers.
- css_checkPresetsAgainstCaptain checks slots 1 through 8 of presets 1 and 2 for a captain conflict. css_loadPresetRosters uses the resulting flags to choose a preset. css_applyChallengeOpponentPreset clears both preset selectors and reads preset 0 for the opponent.
- The player's saved Challenge lineup lives at g_Challenge +0x40B8 (0x80365D08). Each of the nine slots has a six-byte stride. Read the signed 16-bit character ID at +0, batting order at +2, fielding position at +3 and handedness at +4. The preset bytes do not specify batting order or fielding position.

## Saved fielding positions

- Use the signed position at cursorPositions +0x14 for css_confirmTeam and css_updateLineupEditor. Each team has nine one-byte slots. Both functions copy the character ID, batting order and fielding position to the saved Challenge lineup. The stores also update the in-memory roster and lineUpInfoStruct.
- Preserve the unsigned views. Changing the two fields globally changes setupChallengeTeams in the DOL and css_startUnreadyAnim in the menus REL.
