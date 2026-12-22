# game/game/batting/star_hit_sprites  (.text 100.00%, 9/9 functions matched)
Status: complete

## Forms that stay
- `#pragma dont_inline` on updatePitcherChargeEffect: without it animateChargeSprites inlines it. Tried with it removed: helpers for the actor index and the hand position, two calls in place of the part index, a switch, and if/else or ?: for the part.

## Open questions
- The end of animateChargeSprites is spawnContactWordSprite from ball_visuals.c. If the two files were one, a call would inline there.
