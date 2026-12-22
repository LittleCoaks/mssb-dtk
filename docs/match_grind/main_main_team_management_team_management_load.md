# main/main/team_management/team_management_load  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- isSecondTeamPanel's second Bowser Jr. test is dead (the first returns on the same condition) but the target evaluates it; the original likely had a different-looking but equivalent condition there. User decision (2026-12-11): keep the dead repeat; it reproduces the target's double compare.
- lineUpInfoStruct is `s8 [2][9][4]` here, as in team_management_screens.c and the game REL; the menus units still declare it `u8`. Its four columns are unnamed (slot at [2]).
- g_d_GameSettings._06 == 2 selects the in-game pause layout; no enum found.
- Record handles (16, 17, 0x164, 0x1D2, ...), element indexes (0x1E, 0x28, 0x47) and overrideUIPartTexture arguments (0x10A, 1, 0x83) are unnamed.
