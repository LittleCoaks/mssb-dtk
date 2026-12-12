# game/game/stadium/sta_c3  (.text 99.39%, 30/32 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadYoshiPark | pending | 96.99 | missing r16 copy and constant address spill in the placement loop |
| controlYoshiParkPlants | pending | 98.96 | plant and ball registers are reversed throughout the function |

## loadYoshiPark
dead ends:
- Passing the plant cursor to both initializers makes the correct frame but extends its lifetime across iterations.
- Indexing the placement table from zero in each loop loses the saved table pointer.
worked:
- Use ActorObjectTable entries for both model groups. Keep the one-entry idle group separate.
- Keep the placement cursor and the draw cursor distinct. The count is signed.
next: Trace the plant pointer copy at loop entry. The target uses r16 only for the inlined reset and animation setup.

## controlYoshiParkPlants
dead ends:
- A ball pointer in the outer or live-ball scope changes scheduling and register allocation.
- A whole-vector store changes the component copy.
worked:
- Use a shared sound helper and write the horizontal velocity before the vertical component.
next: Compare the lifetime of the ball address across the state switch. All differences are r30 and r31.

## Open questions
- deadBallReason values 1 and 3 (Ghidra: home run, ground-rule double) are enum-shaped, but no enum exists in the headers.
- 0xC8 is named plantType here; Ghidra calls it activePlantType.
- fn_800B4C40 is declared here as f32(void* actor). Its prototype lives outside this unit, and it has no other callers.
