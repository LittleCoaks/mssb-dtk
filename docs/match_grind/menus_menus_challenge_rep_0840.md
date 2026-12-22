# menus/menus/challenge/rep_0840  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- The step byte at node+0x28 and the timer at node+0x14 have no field in DrawingSceneStruct; they are read through the SCENE_STEP/SCENE_TIMER macros.
- Values with no enum: ChallengeState targetNode/currentNode values 0x12, 0x30, 0x32; mapObject_setState arguments 0x19/0x1A; challengeMapActor_setState arguments 0x13, 0x14, 4.
- lbl_2_bss_1A8248 is declared `ChallengeState *` here but `u8 *` in after_match.c.
