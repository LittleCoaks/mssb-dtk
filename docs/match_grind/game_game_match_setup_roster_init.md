Status: complete (2026-12-09)

# roster_init checkpoint
| function | status | pct |
|---|---|---|
| setFielderValues | matched   | 100.0% |

setFielderValues (captain check: target reuses the long-lived g_GameLogic base r30 for Team_CaptainRosterLoc[] and ++rosterLoc_skippingCap; ours rematerialises lis/addi r6 -> +2 insns)
  [1] operand order swapped / (int) cast / subtraction compare -> 99.58 / same / 99.49
  [2] Team_CaptainRosterLoc retyped int in the header -> same (reverted)
  [3] ++ split into two statements -> same; minigame block without the s8 idx local -> 99.58

## Exhausted-function follow-up (2026-12-09)

setFielderValues (was exhausted @ 99.64%)
  [4] `GameControlsStruct* gameLogic = &g_GameLogic;` declared with the other
      pointer locals and used only for the captain check
      (`gameLogic->Team_CaptainRosterLoc[gameLogic->teamFielding]`,
      `++gameLogic->rosterLoc_skippingCap`). The local is the long-lived base
      the target keeps in r30, so the check no longer rematerialises
      lis/addi                                               -> 100% (2408 vs 2408 bytes)
  readability pass: done. The star-mission scan runs to
  NUM_CHOOSABLE_CHARACTERS and unused_missionRelated (a character index)
  resets to CHAR_ID_NONE; still 100%.

## Prune & promote (2026-12-09)

All 7 functions are at 100%. Readability across the file: the four
star-mission scans (pitcher, fielder, batter, runner) run to
NUM_CHOOSABLE_CHARACTERS and test
`variantClassification <= CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT`;
every function still 100%.

Flipped to `Object(Matching, "game/match_setup/roster_init.c")`, with
`#define REP_HEADER_DATA_FN getRepHeaderData_rosterInit` ahead of the
includes (the module already has Matching units). sha1 check: 4 files OK; the unit's
report entry is still 100% and now `complete`. No other unit changed.

Promoted to docs/matching_notes.md: the long-lived global base register
finding from setFielderValues.
