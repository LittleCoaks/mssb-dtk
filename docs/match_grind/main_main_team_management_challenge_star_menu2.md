# main/main/team_management/challenge_star_menu2  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- The signature changed from void(void) to (MenuScene* scene), matching the sibling checkStarsMenu_exitCharView in team_management/challenge_star_menu1.c. Nothing else in the tree calls this function.
- No enum exists for the scene record handle offsets (35, starIndex + 0x27/0x31/0x45) or the text IDs 0x1C5 and 0x1C6.
