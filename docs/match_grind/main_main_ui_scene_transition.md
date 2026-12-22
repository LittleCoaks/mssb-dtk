# main/main/ui/scene_transition  (.text 100.00%, 8/8 functions matched)
Status: complete

## Open questions
- A named enum for the 16 transition states would help. The requests that changeScene accepts are 1, 3, 4, 6, 7, 9, 10, 12, 13 and 15. These are the begin and end of the same overlay. The scene numbers 0..15 stay literal because no enum exists. Their meanings are inferred.
- `randomTransitionElements` = {0x15, 9}: the element index of overlay record 1, picked at random.
- The `stadiumUIFileIndex` table values 0..6 are file offsets, not STADIUM_ID. They are the identity for stadium ids 0..6.
- The file indices 0x2D, 0x26 and 0xD and the text channel ids stay literal.
