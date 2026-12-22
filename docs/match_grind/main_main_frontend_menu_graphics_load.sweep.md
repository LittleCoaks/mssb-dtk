# Sweep log: main/main/frontend/menu_graphics_load

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## scoutFlagHelp_open (2026-12-10): no improvement
baseline: 95.33% [REORDER/OPCODE]
  [sweep bb1a6f79] decl: swap declarations `DrawingSceneStruct* sce...` / `s32 i;` -> 94.57% (worse)
  [sweep bb1a6f79] perm: order i,scene -> 94.57% (worse)
  [sweep 506682d0] type: L2: `s32 i;` s32 -> int -> 95.33% (same)
  [sweep 7ad90391] type: L2: `s32 i;` s32 -> u32 -> 94.02% (worse)
  [sweep c4261454] loop: L7: for (i = 0; i < 4; ...) -> while -> 95.33% (same)
  [sweep c1e2afb8] loop: L7: for (i = 0; i < 4; ...) -> do/while -> 95.33% (same)
  [sweep 90b30087] deinit: L1: `scene` initialiser -> assignment after the declarations -> 95.33% (same)
