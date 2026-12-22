# Sweep log: main/main/text/text

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## drawDiscErrorScreen (2026-12-04): no improvement
baseline: 97.20% [REORDER/OPCODE]
  [sweep 2694c0d5] decl: swap declarations `GXColor clearColor;` / `Mtx44 ortho;` -> 97.20% (same)
  [sweep 6b3201ae] decl: swap declarations `Mtx44 ortho;` / `Mtx trans;` -> 97.17% (worse)
  [sweep 03ed24ea] decl: swap declarations `Mtx trans;` / `TextScreenLayout* layout;` -> 97.20% (same)
  [sweep b8309b57] decl: swap declarations `TextScreenLayout* layout;` / `f32 x;` -> 97.20% (same)
  [sweep 1f77e39d] decl: swap declarations `f32 x;` / `f32 y;` -> 97.20% (same)
  [sweep b6260dd8] decl: reverse all declarations -> 97.17% (worse)
  [sweep 1961dfdb] decl: move `GXColor clearColor;` last -> 97.20% (same)
  [sweep be0fd320] decl: move `Mtx44 ortho;` last -> 97.17% (worse)
  [sweep 23157964] decl: move `Mtx trans;` first -> 97.17% (worse)
  [sweep c568b306] decl: move `Mtx trans;` last -> 97.20% (same)
  [sweep 037b3f44] decl: move `TextScreenLayout* layout;` first -> 97.20% (same)
  [sweep 9c9fbd10] decl: move `TextScreenLayout* layout;` last -> 97.20% (same)
  [sweep d3805d10] decl: move `f32 x;` first -> 97.20% (same)
  [sweep 76fdd892] decl: move `f32 y;` first -> 97.20% (same)
