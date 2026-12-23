#ifndef __GAME_BALL_BALL_CONTACT_BURST_H_
#define __GAME_BALL_BALL_CONTACT_BURST_H_

#include "mssbTypes.h"
#include "game/math/vectors.h"

void ballCollisionBurst_spawn(int collisionType, int style, VecXYZ* position, VecXYZ* velocity);

#endif // !__GAME_BALL_BALL_CONTACT_BURST_H_
