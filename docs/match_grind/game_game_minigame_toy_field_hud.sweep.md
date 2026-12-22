# Sweep log: game/game/minigame/toy_field_hud

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## toyFieldHud_slotMachine (2026-12-17): no improvement
baseline: 99.96% [REG:gs]
  [sweep 663b1300] decl: swap declarations `MinigameHudScene* scene...` / `u32 i;` -> 99.96% (same)
  [sweep 1da93724] decl: swap declarations `u32 i;` / `u32 count;` -> 99.96% (same)
  [sweep de602401] decl: reverse all declarations -> 99.96% (same)
  [sweep 9f0b2147] decl: move `MinigameHudScene* scene...` last -> 99.96% (same)
  [sweep 3dd550c1] decl: move `u32 count;` first -> 99.96% (same)
  [sweep 1e1512ca] type: L2: `u32 i;` u32 -> s32 -> 99.13% (worse)
  [sweep d5e53786] type: L2: `u32 i;` u32 -> int -> 95.76% (worse)
  [sweep 46f35f77] type: L3: `u32 count;` u32 -> s32 -> 99.84% (worse)
  [sweep a3b08ed7] type: L3: `u32 count;` u32 -> int -> 99.84% (worse)
  [sweep 892772a8] deinit: L1: `scene` initialiser -> assignment after the declarations -> 99.96% (same)
