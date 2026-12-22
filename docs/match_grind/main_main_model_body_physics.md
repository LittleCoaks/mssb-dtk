# main/main/model/body_physics  (.text 100.00%, 20/20 functions matched)
Status: complete

## Open questions
- Names kept as placeholders. The rod functions are fn_80037768 and fn_800385F0 (set up), fn_80037054 (step with a spring ground, y up), fn_80037BAC (step with bounces, y down), rodUpdateMatrices (rebuild matrices), fn_80037AA0 (hold at a bone, then release). The rope is fn_80038E2C (default tuning), fn_80038CD0 (set up) and fn_80038B48 (step). The tracked bone is startTrackedBody, fn_80038F08, fn_80039310 and fn_80039A4C (stop).
- fn_80037B18 takes a third f32 from debug/test_scenes.c that it never reads (it always uses 1.0, so the force lands on endA).
- The structs (`RigidBody`, `RigidBodyTuning`, `RopeNode`, `RopeParams`, `TrackCapture`) are local to the .c. debug character_viewer, test_scenes and bat_sim reach the same records through raw offsets and their own externs; a shared header would serve all four.
- `HAND_TRACK_RELEASE` (0x10000000 from getHandTrackFlags) is named from its use here. model/hand_items.c reads the same bit to show or hide the hand model.
- TrackCapture.srcBone 0x19 and dstBone 0x24 are bone ids with no enum yet. `unk84`, `RigidBodyTuning._08`, `lbl_803CB818`, `lbl_803CB820` and `lbl_803CBCA2` are never read in this unit.
