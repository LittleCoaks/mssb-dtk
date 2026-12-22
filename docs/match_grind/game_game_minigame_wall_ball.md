# game/game/minigame/wall_ball  (.text 100.00%, 29/29 functions matched)
Status: complete

## Open questions
- Identify `WALL_BALL_AI_STATE_UNKNOWN_9` in `game/minigame/wall_ball.h`. The throw types already have names in that header.
- The wall state byte at +0x28 takes values 0 through 4. States 1 and 2 both lead to 3 (standing). A hit changes 3 to 4 (broken). These states lack an enum.
- The sound IDs in `callSfx(0x2E1)` and `callSfx(0x2F4)` lack names.
- The special wall positions at 0x1A7C and 0x1A7D behave as an array. The shared header still exposes two scalars. Check the other consumers before adding an array view.
- The seven walls use a stride of 0x2C. They are `WallBallWall` in `UnknownHomes_Game.h`; nothing reads +0x2B.
