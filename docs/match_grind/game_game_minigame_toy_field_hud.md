# game/game/minigame/toy_field_hud  (.text 99.996%, 25/26 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_EC014 | exhausted | 99.96 | The first sound call keeps the stadium ID in r28. The current code reuses r24. |

## fn_3_EC014
dead ends:
- Changing the stadium index type, expanding the sound helper and passing the stadium as a parameter do not give the target register.
- A local minigame pointer for the reel state, target, event or position either moves more registers or has no effect.
- Moving the symbol local and using separate counters for the three reels do not help.
next: none. Four register bytes differ in a trial link, at game.rel file offsets 0xEC2B1, 0xEC2CD, 0xEC2E5 and 0xEC329.

## Open questions
- `aIStrength[2+i]` is used as a roster slot index (s8, below 0 means none). That contradicts the field name. It is part of the 0x18CC-0x1903 retype question and was not changed.
- The direction codes in `dir` (-1 none, 2/5 + 1/2) and the `4` argument to getAnimRelatedCoordinates have no enum.
