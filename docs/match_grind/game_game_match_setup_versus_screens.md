# game/game/match_setup/versus_screens  (.text 100.00%, 20/20 functions matched)
Status: complete

## Open questions
- g_pCutsceneState is a pointer to the VsScreenState struct (declared only in this .c). The symbol size 0x288 is probably the pointee size.
- g_Scores._pad_AC is a real u8 field (also used by batter_ai.c). Rename proposal: not applied, because it touches another unit.
- Naming proposals, not applied, medium confidence: cutscene_crossfadeTask is the camera fade-out draw process; cutscene_holdPictureTask is the matching fade-in; cutscene_moveActorsToTargets is per-entry logic for the vs, star-chance and homerun screens.
