#ifndef __GAME_ANIMATION_STAR_SPARKS_H_
#define __GAME_ANIMATION_STAR_SPARKS_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "game/animation/anim_object.h"

void starSparks_spawnAtPos(Vec* pos);
void starSparks_updateMagikoopaBall(void);
void starSparks_startMagikoopaBall(void);
void starSparks_spawnAtBall(void);
void starSparks_spawnAtBone(AnimObject* obj, s8 node);
void starSparks_updateMagicalCatch(void);
void starSparks_updateBallDash(void);
void starSparks_updateSuperJump(void);
void starSparks_spawnBodyCheckRing(void);
void starSparks_updateTongueCatch(void);
void starSparks_updateSuperCatch(void);

void starSparks_updateLaserThrow(void);
void starSparks_updateSlidingCatch(void);
void starSparks_updateWallClamber(void);
void starSparks_updateWallJump(void);
void starSparks_startForFieldingAbility(void *anim, s8 kind);

#endif // !__GAME_ANIMATION_STAR_SPARKS_H_
