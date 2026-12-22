# Sweep log: menus/menus/dictionary/dictionary

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## fn_2_54BB0 (2026-12-10): no improvement
baseline: 95.51% [SIZE_DIFF]
  [sweep 15c9cfd0] decl: swap declarations `const u8 *tbl = lbl_2_d...` / `DrawingSceneStruct *ite...` -> 95.43% (worse)
  [sweep d580f5fc] decl: swap declarations `DrawingSceneStruct *ite...` / `Static_MSSB_Data *st = ...` -> 95.51% (same)
  [sweep 58c2c255] decl: swap declarations `Static_MSSB_Data *st = ...` / `DrawingSceneStruct *d;` -> 95.51% (same)
  [sweep f8331a88] decl: swap declarations `DrawingSceneStruct *d;` / `const MenuRowDef *rows;` -> 95.51% (same)
  [sweep bb0e1574] decl: swap declarations `const MenuRowDef *rows;` / `u8 *dst;` -> 95.51% (same)
  [sweep 06c8fb6a] decl: swap declarations `u8 *dst;` / `int i;` -> 95.51% (same)
  [sweep 03dbc664] decl: swap declarations `int i;` / `s16 n;` -> 95.51% (same)
  [sweep 2b6f23a6] decl: swap declarations `s16 n;` / `u16 buttons;` -> 95.51% (same)
  [sweep 3e122f40] decl: swap declarations `u16 buttons;` / `Vec v;` -> 95.51% (same)
  [sweep ffbcd045] decl: reverse all declarations -> 95.51% (same)
  [sweep 2e5f6c61] decl: move `const u8 *tbl = lbl_2_d...` last -> 95.42% (worse)
  [sweep c0dd2847] decl: move `DrawingSceneStruct *ite...` last -> 95.51% (same)
  [sweep 9efd2885] decl: move `Static_MSSB_Data *st = ...` first -> 95.51% (same)
  [sweep b7c1a0d0] decl: move `Static_MSSB_Data *st = ...` last -> 95.51% (same)
  [sweep f4e9b6fd] decl: move `DrawingSceneStruct *d;` first -> 95.51% (same)
  [sweep a7f821e9] decl: move `DrawingSceneStruct *d;` last -> 95.51% (same)
  [sweep 2891217d] decl: move `const MenuRowDef *rows;` first -> 95.51% (same)
  [sweep c9520be0] decl: move `const MenuRowDef *rows;` last -> 95.51% (same)
  [sweep c6f0daab] decl: move `u8 *dst;` first -> 95.51% (same)
  [sweep 660c0889] decl: move `u8 *dst;` last -> 95.51% (same)
  [sweep 1f4b5ded] decl: move `int i;` first -> 95.51% (same)
  [sweep 7aaf9730] decl: move `int i;` last -> 95.51% (same)
  [sweep 44fc1d94] decl: move `s16 n;` first -> 95.51% (same)
  [sweep 5f94c7cc] decl: move `s16 n;` last -> 95.51% (same)
  [sweep bf21454b] decl: move `u16 buttons;` first -> 95.51% (same)
  [sweep aa1b8f2a] decl: move `Vec v;` first -> 95.51% (same)
  [sweep af5bea56] type: L7: `int i;` int -> s32 -> 95.51% (same)
  [sweep 804f50ac] type: L7: `int i;` int -> u32 -> 95.51% (same)
  [sweep 2dd24013] type: L8: `s16 n;` s16 -> int -> 95.51% (same)
  [sweep eeb61df9] type: L9: `u16 buttons;` u16 -> int -> 95.51% (same)
  [sweep d3913aa9] loop: L65: for (i = 0; i < 0x2B; ...) -> while -> 95.51% (same)
  [sweep 3e0ff113] loop: L65: for (i = 0; i < 0x2B; ...) -> do/while -> 94.94% (worse)
  [sweep 5bf31fd9] deinit: L2: `item` initialiser -> assignment after the declarations -> 95.51% (same)
  [sweep 4e675f29] deinit: L3: `st` initialiser -> assignment after the declarations -> 95.51% (same)
  [sweep 1f27d727] inline: L3: fold single-use local `st` into its use -> 95.20% (worse)
