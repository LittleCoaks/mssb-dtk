# main/main/team_management/check_stars_menu  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- drawStarProgressionMenu and checkStarsMenu_moveInStarList are declared void(void) in their own headers (include/main/team_management/star_progression_menu.h and include/main/team_management/challenge_star_menu2.h). The compiler resolves them to a MenuScene* prototype from an included header. The target passes the scene in r3 at every call, so the MenuScene* form is right. The per-file headers need a decision from their owners.
- In the aiPosSwapInputs local view, byte 0xCF94 is named unkCF94 here (set TRUE on scene exit, then the scene is removed). textBlocks[3] at 0xCF7A holds the three u8 values passed to text_freeBlock. Both names are local to this file's view.
- Case enum names come from CHECK_STARS_SCENE in include/static/UnknownHomes_Static.h. Case 4 mapping to MOVE_IN_STAR_LIST and case 3 to MOVE_IN_CHAR_LIST are inferred, not confirmed.
- Scene record indices (0, 1, 3, 30, 35, 69) and stopUIRecordAtFrame frame arguments (0x0A, 0x14) have no names.
