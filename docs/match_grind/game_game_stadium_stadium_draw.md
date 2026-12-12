# game/game/stadium/stadium_draw  (.text 99.96%, 23/24 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| inningScoreDisplayRelated | exhausted | 99.65 | The target forms the g_Scores base before it clears the home-row offset. |

## inningScoreDisplayRelated
dead ends:
- Moving the offset reset into the loop header or the preceding branches preserves the order or changes more instructions.
- A separate offset for the home row, alternate widths, cached score fields, inline getters and a local scores pointer do not resolve the swap.
- Caching the inning positions and changing declaration order do not help.
worked:
- Use the first visible inning itself for the home loop and s32 for the inning and offset variables.
next: none. The linked game.rel differs at 0x4F60 and 0x4F64 and in two relocation bytes.
