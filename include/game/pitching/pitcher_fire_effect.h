#ifndef __GAME_PITCHING_PITCHER_FIRE_EFFECT_H_
#define __GAME_PITCHING_PITCHER_FIRE_EFFECT_H_

#include "mssbTypes.h"

void fireEffect_spawnBurst(f32 x, f32 y, f32 z);
void fireEffect_initTexture(void* arg);
void animatePitchersHandOnFire(void);
void fireStarEffect_spawnTrail(int mode);

#endif // !__GAME_PITCHING_PITCHER_FIRE_EFFECT_H_
