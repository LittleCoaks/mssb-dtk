#ifndef __GAME_BATTING_STAR_HIT_SPRITES_H_
#define __GAME_BATTING_STAR_HIT_SPRITES_H_

#include "mssbTypes.h"

void dryBonesHitByPitch_start(E(s8, CHAR_ID) charId);
void dryBonesHitByPitch_update(void);
void dryBonesHitByPitch_stop(void);
void animateStarHits_Pitches(void);
void updatePitcherChargeEffect(void);
void updateBatterChargeEffect(void);
void updateBatterSwingTrailEffect(void);
void stopAllEffects(void);
void animateChargeSprites(void);

#endif // !__GAME_BATTING_STAR_HIT_SPRITES_H_
