# Sweep log: main/main/frontend/stat_rating

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## calcGrandPrixTotal (2026-11-30): no improvement
baseline: 99.40% [REG:gv]
  [sweep c868b0d0] decl: swap declarations `s16 stats[8];` / `s16 level;` -> 99.40% (same)
  [sweep bddf0ef8] decl: swap declarations `s16 level;` / `s16 count;` -> 99.40% (same)
  [sweep 0bb0a819] decl: swap declarations `s16 count;` / `u32 i;` -> 99.40% (same)
  [sweep a31b2155] decl: reverse all declarations -> 99.40% (same)
  [sweep a5d4e8b9] decl: move `s16 stats[8];` last -> 99.40% (same)
  [sweep 8f570829] decl: move `s16 level;` last -> 99.40% (same)
  [sweep 5d15d695] decl: move `s16 count;` first -> 99.40% (same)
  [sweep c38bcdea] decl: move `u32 i;` first -> 99.40% (same)
  [sweep 6a5fa863] type: L1: `s16 stats[8];` s16 -> int -> - (build failed)
  [sweep 27255fe3] type: L2: `s16 level;` s16 -> int -> 99.40% (same)
  [sweep 793d527a] type: L3: `s16 count;` s16 -> int -> 98.07% (worse)
  [sweep a50f1e6f] type: L4: `u32 i;` u32 -> s32 -> 98.67% (worse)
  [sweep ef163548] type: L4: `u32 i;` u32 -> int -> 98.67% (worse)
