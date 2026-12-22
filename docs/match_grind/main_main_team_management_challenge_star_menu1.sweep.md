# Sweep log: main/main/team_management/challenge_star_menu1

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## checkStarsMenu_exitCharView (2026-12-10): no improvement
baseline: 99.91% [REG:gv]
  [sweep 6044930d] decl: swap declarations `s16 requirementRow;` / `s16 textID;` -> 99.91% (same)
  [sweep 817307eb] decl: swap declarations `s16 textID;` / `int i;` -> 99.91% (same)
  [sweep 0e940b15] decl: reverse all declarations -> 99.91% (same)
  [sweep a8a4a0a1] decl: move `s16 requirementRow;` last -> 99.91% (same)
  [sweep 3b9d2875] decl: move `int i;` first -> 99.91% (same)
  [sweep 798e9452] type: L1: `s16 requirementRow;` s16 -> int -> 95.57% (worse)
  [sweep 95845042] type: L2: `s16 textID;` s16 -> int -> 98.77% (worse)
  [sweep 0142ce67] type: L3: `int i;` int -> s32 -> 99.91% (same)
  [sweep 1e49345b] type: L3: `int i;` int -> u32 -> 99.62% (worse)
  [sweep 959f6e26] loop: L12: for (i = 0; i < g_TeamManag...; ...) -> while -> 99.91% (same)
  [sweep 5899647a] loop: L12: for (i = 0; i < g_TeamManag...; ...) -> do/while -> 99.43% (worse)
  [sweep 05ae0e64] invert: L36: invert if (starMissionDisplayRules[req...) / else -> 99.87% (worse)
