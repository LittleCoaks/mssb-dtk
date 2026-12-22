# Sweep log: game/game/batting/charge_effects

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## chargeEffect_updateFade (2026-12-19): no improvement
baseline: 99.65% [REG:gs]
  [sweep 3b7a0ad4] decl: swap declarations `ChargeFadeNode* node = ...` / `ChargeAnimActor* actor ...` -> - (build failed)
  [sweep ad5679e1] decl: swap declarations `ChargeAnimActor* actor ...` / `int slot = findChargeSl...` -> 88.03% (worse)
  [sweep c3dea7f9] decl: reverse all declarations -> - (build failed)
  [sweep 52bf4eb1] decl: move `ChargeFadeNode* node = ...` last -> - (build failed)
  [sweep 5e6c695a] decl: move `int slot = findChargeSl...` first -> - (build failed)
  [sweep 808aa720] type: L3: `int slot = findChargeSlot(n...` int -> s32 -> 99.65% (same)
  [sweep 42e1fec8] type: L3: `int slot = findChargeSlot(n...` int -> u32 -> 97.89% (worse)
  [sweep 7a285465] deinit: L1: `node` initialiser -> assignment after the declarations -> 93.60% (worse)
  [sweep 493a0b44] deinit: L2: `actor` initialiser -> assignment after the declarations -> 88.03% (worse)
  [sweep 689a0798] deinit: L3: `slot` initialiser -> assignment after the declarations -> 99.65% (same)
