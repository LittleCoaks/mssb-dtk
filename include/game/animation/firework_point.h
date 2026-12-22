#ifndef __GAME_ANIMATION_FIREWORK_POINT_H_
#define __GAME_ANIMATION_FIREWORK_POINT_H_

#include "mssbTypes.h"

/* One point of a firework shape. The first record of a shape is its header: color holds
 * 0x8000 (the points have a z) | the point count, x, y and z hold the range of the coordinates.
 * Read by spawnFirework in main/effects/particle_effects.c, which has its own copy of the type. */
typedef struct FireworkPoint {
    /*0x0*/ u16 color; // index into the colours
    /*0x2*/ u16 x;
    /*0x4*/ u16 y;
    /*0x6*/ u16 z;
} FireworkPoint;

#endif // !__GAME_ANIMATION_FIREWORK_POINT_H_
