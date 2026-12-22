# Sweep log: menus/menus/challenge/challenge_screen

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## challengeDebug_editStarMissionsTask (2026-12-13): no improvement
baseline: 99.88% [REG:gs]
  [sweep f122654e] decl: swap declarations `DrawingSceneStruct *nod...` / `ChallengeTrackingStruct...` -> 99.88% (same)
  [sweep 4348a032] decl: swap declarations `ChallengeTrackingStruct...` / `CharStaticIndex *entry;` -> 99.88% (same)
  [sweep 9ab6dbdc] decl: reverse all declarations -> 99.88% (same)
  [sweep 56008f1c] decl: move `DrawingSceneStruct *nod...` last -> 99.88% (same)
  [sweep 0354ba10] decl: move `CharStaticIndex *entry;` first -> 99.88% (same)
  [sweep c2c9308a] loop: L34: for (i = 0; i < NUM_CHOOSAB...; ...) -> while -> 99.88% (same)
  [sweep 9aba707c] loop: L34: for (i = 0; i < NUM_CHOOSAB...; ...) -> do/while -> 98.92% (worse)
  [sweep 8f663dc2] loop: L37: for (j = 0; j < STAR_MISSIO...; ...) -> while -> 99.88% (same)
  [sweep 7b231309] loop: L37: for (j = 0; j < STAR_MISSIO...; ...) -> do/while -> 92.95% (worse)
  [sweep 7bca7259] loop: L46: for (i = 0; i < NUM_CHOOSAB...; ...) -> while -> 99.88% (same)
  [sweep b4647278] loop: L46: for (i = 0; i < NUM_CHOOSAB...; ...) -> do/while -> 99.08% (worse)
  [sweep 2d6c5319] loop: L49: for (j = 0; j < STAR_MISSIO...; ...) -> while -> 99.88% (same)
  [sweep 32f7b544] loop: L49: for (j = 0; j < STAR_MISSIO...; ...) -> do/while -> 92.05% (worse)
  [sweep 9d07b23a] loop: L86: for (j = 0; j < STAR_MISSIO...; ...) -> while -> 99.88% (same)
  [sweep bc8f33d1] loop: L86: for (j = 0; j < STAR_MISSIO...; ...) -> do/while -> 95.23% (worse)
  [sweep 24cdea52] loop: L94: for (j = 0; j < STAR_MISSIO...; ...) -> while -> 99.88% (same)
  [sweep 91a59074] loop: L94: for (j = 0; j < STAR_MISSIO...; ...) -> do/while -> 95.36% (worse)
  [sweep f5152636] invert: L73: invert if (character->inGameMissionTra...) / else -> 99.87% (worse)
  [sweep 88234a1c] deinit: L1: `node` initialiser -> assignment after the declarations -> - (build failed)

## challengeDebug_editStarMissionsTask (2026-12-13): no improvement
baseline: 99.80% [REG:gs]
  [sweep 367ee494] perm: order character,node -> 99.80% (same)
