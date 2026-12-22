# main/main/ui/match_transition  (.text 100.00%, 3/3 functions matched)
Status: complete

## Open questions
- loadingScreenWeights (0x34 bytes) is typed `s8 [][3]`: 17 entries of {stadium or -1 for any, weight, weight once seen}, plus one byte that is probably padding. No name yet.
- g_d_GameSettings._00 is a bitmask of the table entries already picked (bit i = entry i); the header field is now u32 (the target compares it with cmplwi). No name yet.
- isLoadingTransitionActive and fn_8002024C (gap functions placed by default) touch only SceneChangeState sceneTransition (state SCENE_TRANSITION_LOADING_IN..OUT, texture) and call unkLoadingCleanupRelated; ui/scene_transition.c, which starts right after, owns that state and loads the texture. They may be the head of that file. isLoadingTransitionActive is called from match_loading.c, fn_8002024C from match_flow.c.
- The state values are SCENE_TRANSITION (include/main/ui/scene_transition.h).
