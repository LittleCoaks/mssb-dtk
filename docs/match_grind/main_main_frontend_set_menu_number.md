# main/main/frontend/set_menu_number  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- `g_d_GameSettings._06 != 2`: the header says 1 is Menu and 2 is InGame, Minigame or Practice. No enum exists for the field.
- Menu values 0x16, 3 and 4 and the insertSceneTask priority 0x3000 have no enum or name in the repo.
- `g_TeamManagement.scoutFlagHelpOpen` and `superstarUnlocked[0xE4]` are not identified.
- The `superstarUnlocked[0..53]` scan uses NUM_CHOOSABLE_CHARACTERS. challenge_state.h describes `charIsSuperstar[54]` as its CHAR_ID-indexed counterpart.
