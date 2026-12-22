# Sweep log: menus/menus/system/menu_tables_init

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## menuWork_reset (2026-12-10): 99.08% -> 99.11% (not applied)
baseline: 99.08% [REG:gv]
  [sweep fa6f5bba] decl: swap declarations `s32 outer;` / `s32 j;` -> 99.08% (same)
  [sweep a7d02450] type: L1: `s32 outer;` s32 -> int -> 99.08% (same)
  [sweep 9dbc4ea0] type: L1: `s32 outer;` s32 -> u32 -> 98.94% (worse)
  [sweep 36d991ac] type: L2: `s32 j;` s32 -> int -> 96.54% (worse)
  [sweep 09d2f292] type: L2: `s32 j;` s32 -> u32 -> 96.54% (worse)
  [sweep e86af566] loop: L5: for (outer = 0; outer < 0x46; ...) -> while -> 99.08% (same)
  [sweep 23833891] loop: L5: for (outer = 0; outer < 0x46; ...) -> do/while -> 99.11% (better)
  [sweep e39ce5b1] loop: L6: for (j = 0; j < 0x360; ...) -> while -> 99.08% (same)
  [sweep a3a8b224] loop: L6: for (j = 0; j < 0x360; ...) -> do/while -> 88.62% (worse)
  [sweep d1831ba8] loop: L10: for (outer = 0; outer < 0xA; ...) -> while -> 99.08% (same)
  [sweep 859b3852] loop: L10: for (outer = 0; outer < 0xA; ...) -> do/while -> 99.08% (same)
  [sweep 7fda4079] loop: L11: for (j = 0; j < 0x360; ...) -> while -> 99.08% (same)
  [sweep fb7f69d4] loop: L11: for (j = 0; j < 0x360; ...) -> do/while -> 88.61% (worse)
  kept after round 1: loop: L5: for (outer = 0; outer < 0x46; ...) -> do/while -> 99.11%
  [sweep 80bb496c] decl: swap declarations `s32 outer;` / `s32 j;` -> 99.11% (same)
  [sweep 4f979cd8] type: L1: `s32 outer;` s32 -> int -> 99.11% (same)
  [sweep 32522fa1] type: L1: `s32 outer;` s32 -> u32 -> 98.97% (worse)
  [sweep a4329ca1] type: L2: `s32 j;` s32 -> int -> 96.55% (worse)
  [sweep 4ed7a81d] type: L2: `s32 j;` s32 -> u32 -> 96.55% (worse)
  [sweep bc04533b] loop: L7: for (j = 0; j < 0x360; ...) -> while -> 99.11% (same)
  [sweep 778c91d3] loop: L7: for (j = 0; j < 0x360; ...) -> do/while -> 87.18% (worse)
  [sweep 9bd82a5e] loop: L12: for (outer = 0; outer < 0xA; ...) -> while -> 99.11% (same)
  [sweep 1ad024f7] loop: L12: for (outer = 0; outer < 0xA; ...) -> do/while -> 99.11% (same)
  [sweep a216b722] loop: L13: for (j = 0; j < 0x360; ...) -> while -> 99.11% (same)
  [sweep c6ed8756] loop: L13: for (j = 0; j < 0x360; ...) -> do/while -> 88.64% (worse)
