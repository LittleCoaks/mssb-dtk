# game/game/baserunning/runner  (.text 100%, 78/78 functions matched)
Status: complete

## Open questions
- Identify baseRoundingState values 1 and 2. The overrun stage uses a separate enum.
- The `#pragma dont_inline on`/`reset` bracket around the chain-chomp and force-out helpers (old names running_chainChompSprintRelated, running_ForceOutStateRelated) is kept by measurement. Without it MWCC inlines both into their callers. The original source shape is unknown.
- Identify the signed byte at g_RunningLogic +0x1F. The runner sets it to -1 at the start of a play.
- GameScoresControlsStruct 0x9C is an s16 RBI counter, reached through `_pad_50[0x4C]`. Not modelled.
- tagUpInd is compared against 3 in four places, but TAG_UP_TYPE defines only 0..2. The enum is incomplete. No value invented.
- Session 1 note: running_transferRunnerToNextIndex writes order[4] on a four-int array. Later logs do not revisit this.
