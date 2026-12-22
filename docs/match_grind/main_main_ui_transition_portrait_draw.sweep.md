# Sweep log: main/main/ui/transition_portrait_draw

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## drawLoadingTipTexture (2026-12-11): no improvement
baseline: 98.97% [SIZE_DIFF]
  [sweep c45fa284] decl: swap declarations `Quaternion c[4];` / `Mtx trans;` -> 98.79% (worse)
  [sweep a551e457] decl: swap declarations `Mtx trans;` / `Mtx m;` -> 98.92% (worse)
  [sweep 10c4a0e8] decl: swap declarations `Mtx m;` / `SpriteVertex vtx[4];` -> 98.97% (same)
  [sweep fb9d36e2] decl: swap declarations `SpriteVertex vtx[4];` / `f32 k;` -> 98.97% (same)
  [sweep e3162ead] decl: reverse all declarations -> 98.75% (worse)
  [sweep 2997d92d] decl: move `Quaternion c[4];` last -> 98.75% (worse)
  [sweep 54b88438] decl: move `Mtx trans;` last -> 98.92% (worse)
  [sweep 57167952] decl: move `Mtx m;` first -> 98.75% (worse)
  [sweep f594e814] decl: move `Mtx m;` last -> 98.97% (same)
  [sweep 2bfbe267] decl: move `SpriteVertex vtx[4];` first -> 98.97% (same)
  [sweep 459dd7e3] decl: move `f32 k;` first -> 98.97% (same)
  [sweep e2a81bc3] invert: L12: invert if (sceneTransition.currentScene =...) / else -> 94.79% (worse)
