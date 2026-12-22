# Sweep log: main/main/team_management/z_menu

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## zMenuLoadMainPage (2026-12-10): no improvement
baseline: 95.59% [SIZE_DIFF]
  [sweep fd853b14] invert: L46: invert if (stance == BATTING_HAND_RIGHT) / else -> 95.42% (worse)
  [sweep 98eccb87] invert: L57: invert if (stance == BATTING_HAND_RIGHT) / else -> 95.42% (worse)

## zMenuLoadStarMovesPage (2026-12-10): no improvement
baseline: 99.89% [REG:gv]
  [sweep 44873bdb] invert: L34: invert if ((s8)starIndex != -1 && g_Ch...) / else -> 95.45% (worse)
