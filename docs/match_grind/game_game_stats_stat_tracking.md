# game/game/stats/stat_tracking  (.text 99.95%, 19/20 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| initializeStats | exhausted | 99.79 | The second team loop loads 1 twice. The target reuses r5 for the comparison with 9. |

## initializeStats
dead ends:
- A separate int loop index unrolls both teams. The s32 index keeps the loop but duplicates the constant.
- A common initializer, assignment chains, explicit casts and a load from the initialized flag do not merge the loads.
- An earlier stamina load or local player pointers move the instructions in the first loop.
worked:
- Clear the totals and 18 innings through one 19-entry view. Use the same index for this loop, the pitcher log and the 30-byte table.
- Index each team and player directly. Read starting stamina at the pitcher store.
next: none
