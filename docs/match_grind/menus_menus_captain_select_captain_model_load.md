# menus/menus/captain_select/captain_model_load  (.text 99.93%, 24/25 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_16A98 | pending | 98.63 | Two instructions swap places before the second actorRelated call. |

## fn_2_16A98
dead ends:
- A local effect pointer, a local entry, a nested null guard and inline effect helpers with either argument order leave the same pair swapped.
- Changing the sequence temporary between u8, int, s32 and u32 does not change the order.
worked:
- Use the two buffers at offsets 0x64 and 0. The effect in each starts at +4.
next: Check another actorRelated caller that sets the animation on both buffers. The target forms r3 + 0x68 before it moves r23 to r5.

## Open questions
- Identify the animation sequence 0x6B that marks the captain preview as settled.
