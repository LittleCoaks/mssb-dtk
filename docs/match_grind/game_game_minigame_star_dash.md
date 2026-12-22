# game/game/minigame/star_dash  (.text 100.00%, 71/71 functions matched)
Status: complete

## Open questions
- sD_UpdateStar reads the sweep start's Z (`probe.src.z`) through `hit`, past its end. The compiler gives such a read no alias, so it is scheduled after the reflection's stores, as in the target; `probe.src.z` itself is tracked and scheduled early. The developers' exact spelling is unknown.
- sD_UpdateStar passes STAR_MISSION_MINIGAME_EVENT_CHAIN_CHOMP_SPRINT (3), the same event chain_chomp_sprint.c sends, so the enum name may cover more than one minigame.
- The unreferenced `.bss` block at `0xB784` reaches chain_chomp_sprint.c's start at `0xB790`. Its last 8 bytes could be the start of that unit instead (docs/splits.md, fifth pass).
