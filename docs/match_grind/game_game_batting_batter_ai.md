# batter_ai checkpoint
| function | status | pct (objdiff diff) |
|---|---|---|
| resetBatterAIBoxPosition | exhausted | 78.5% (report fuzzy 82.0) |
| batterAIFrameToSwingAndStickInput | matched   | 100.0% |

Data fix (kept): `#define SQRT2_LINKAGE static`, lbl_3_rodata_918/930/934/938/93C externs replaced by
1.0f/0.0f/5.0f/30.0f/40.0f literals, functions reordered into reverse address order -> .rodata 84.7 -> 100,
fn_3_1E4B8/batterAIRNGValueSetting/... reloc names now match.

resetBatterAIBoxPosition (ours: first float constant loaded via `addi rX,@l; lfs 0(rX)`; target loads 0.0 direct and only initialBoxPosition via addi)
  [1] inline helper for the X/Z pair -> no change
  [2] f32 local for 0.0, initialBoxPosition.x for X (both pairs / one) -> 78.5 / 61.9 / 73.9
  [3] 0.0f/0.0/0 literal sweep for the two X stores -> no change
  [4] second X = self-assign / other field -> no change / 62.5
  finding: in a 2-store probe the FIRST float constant in source order always gets the addi form, whatever it is (0.0, 5.0, 30.0)
batterAIFrameToSwingAndStickInput (else-branch: batterAISwingEarly1OrLate2 value/base regs swapped; `!= 1` index *8 computed before difficulty*2 in ours)
  [1] ternary == 1 ? 0 : 1 -> 98.31; !(x == 1) -> same
  [2] int late / int diff locals (both orders) -> same (copy-propagated)
  [3] s8* range pointer local -> 98.97; min/max locals -> same

## Exhausted-function follow-up (2026-12-09)

batterAIFrameToSwingAndStickInput (was exhausted @ 99.49%)
  [4] else-branch takes the early/late row once,
      `s8 (*ranges)[2] = lbl_3_data_1BAC[g_AiLogic.batterAISwingEarly1OrLate2 != 1];`,
      indexes it by difficulty for both arguments, and adds the result
      through the existing `adj` local. A row pointer (`s8 (*)[2]`), not the
      flat `s8*` of [3]: the `!= 1` row offset is then computed after the
      difficulty * 2, as in the target                       -> 100% (1340 vs 1340)
  readability pass: done. Swing type compares use BAT_CONTACT_TYPE_BUNT /
  _SLAP and the star-pitch compares use CAPTAIN_STAR_TYPE_* (the field is
  already E(u8, CAPTAIN_STAR_TYPE)). batterAIPotentialSwingTypeForCurrentPitch
  is still a plain u8 in the header; left as is. The Toy Field
  `minigameControlStruct[1].aIStrength[3]` / `[4]` reads were not touched.
