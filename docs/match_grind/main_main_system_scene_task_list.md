# main/main/system/scene_task_list  (.text 100.00%, 6/6 functions matched)
Status: complete

## Open questions
- `resetAllDrawingStructs_tonop` probably calls `resetAllDrawingStructs()` in the original. With `-inline deferred` (probe only, not in configure.py), the definitions in reverse order and the list loop written once, in `resetAllDrawingStructs`, the plain call gives identical .text for all six functions, in the target's order. `-inline auto` leaves a `bl` to a function defined later, so the source keeps the loop in `initDrawingLists` as well. `resetAllDrawingStructs` can't use that helper: it loses `addi r0; mr r7, r0` and changes size.
- `-common on` is a build fact, not a codegen lever: `DSS_Head1` is in the common `.bss` region (splits.txt), and .text is the same without the flag.
- `unk_18` to `unk_38` can't be u64. `DSS_Head1` is at `0x803C7A24`, 4-aligned, and a u64 member moves it to `0x803C7A28`. Each pair is cleared second word first, so the two-word shape is seen only in that store order.
- DrawingStructArray_Count2 is not a count. It only selects which list insert appends to (DSS_Head1[Count2 * 2]). Reset sets it to 0, and nothing in this file increments it. Find the writer before renaming it (proposed: DrawingStructArray_ActiveList).
- DSS_Head1 names the whole 64-entry array. The DrawingStructArray_* sibling names suggest the array was DrawingStructArray. Not applied.
- Struct field 0x0C is named currentDrawingItem, the same as the global. Insert stores the creator's item there, and src/menus/system/yd_step.c reads `currentDrawingItem->currentDrawingItem->state`. parent or owner would be clearer. The rename touches the 100% yd_step.c and needs its own verified pass.
- File rename proposal, not applied: src/drawing/drawing_scene.c and include/drawing/drawing_scene.h.
