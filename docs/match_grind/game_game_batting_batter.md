# game/game/batting/batter  (.text 100.00%, 25/25 functions matched)
Status: complete

## Forms that stay
- `#pragma dont_inline` on calculateIfHitBall: without it `-inline auto` inlines the function into ifSwing and ifBunt. Tried with it removed: a single-expression interpolation, a helper for the interpolation, one test for bunt and hittable frame, and a positive reach test. All stay under the inline limit.
- `goto haveLaunchAngle` in calculateVerticalAngle: a second Barrel Batter test in place of the jump makes the function longer.
- `goto buttonHeld` / `buttonReleased` in batterHumanControlled: two conditions share each block.
- calculateVerticalAngle, batterInBoxMovement and batterHumanControlled write out selectBattingInput: the inline changes the registers (22 lines in calculateVerticalAngle in every declaration order tried) or the order of the code.
- `f32* p = batPositionOffsets` in batterUpdateChargeAndSwing: reading the array directly changes atBat_batter too.
- hitTrajOptions keeps one array of four options: two pairs change the index arithmetic.

## Open questions
- g_Batter `_8C`, `_95` and `_9C` are only ever set to 0, but the code reads them.
- `lbl_3_bss_34` is keyed off after a captain star swing and never set.
