# game/game/match_setup/match_scene  (.text 99.81%, 14/15 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| pauseOptionList_init | exhausted | 97.68 | The high address of the row table moves before two other loads and the row multiply starts early. |

## pauseOptionList_init
dead ends:
- A typed layout and icon set add an extra copy in the loop. Separate row and icon indices avoid it.
- A u16 row count, explicit mode and options locals or inline row lookups keep or increase the scheduling difference.
- Defining the row and icon tables in this unit does not fix the load order.
next: none
