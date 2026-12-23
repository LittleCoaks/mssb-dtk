#ifndef __GAME_MATH_VECTORS_H_
#define __GAME_MATH_VECTORS_H_

// Vector and angle structs that the match code shares.

#include "mssbTypes.h"

typedef struct _VecXZ {
    f32 x, z;
} VecXZ;

typedef struct _VecXYZ {
    f32 x, y, z;
} VecXYZ;

typedef struct _Orientationf {
    s16 yaw, pitch, roll;
} Orientationf;

#endif // !__GAME_MATH_VECTORS_H_
