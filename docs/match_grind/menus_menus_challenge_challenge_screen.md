# menus/menus/challenge/challenge_screen  (.text 100.00%, 20/20 functions matched)
Status: complete

## Open questions
- challengeDebug_editStarMissionsTask case 3 matches only when the state store's base is a comma expression (`DRAW_STATE((removeCurrentDrawingItem(), node)) = 0;`, found by decomp-permuter as `(0, node)`). Casts, `+ 0`, `&*`, a pass-through inline, a statement-level comma and a typed ChallengeSelectionTask store all leave node and the case 2 pad base swapped. The original probably had a different shape here (a macro or helper that evaluates to node); replace the comma if one is found.
