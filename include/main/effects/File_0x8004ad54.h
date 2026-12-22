#ifndef __EFFECTS_FILE_0X8004AD54_H_
#define __EFFECTS_FILE_0X8004AD54_H_

#include "mssbTypes.h"

/* Ground under an effect: picks its dust colour and whether grass flies up. Ground is
 * everything that is not grass or water. */
enum {
    SURFACE_MARIO_GROUND = 0,
    SURFACE_MARIO_GRASS = 1,
    SURFACE_PEACH_GROUND = 2,
    SURFACE_PEACH_GRASS = 3,
    SURFACE_PEACH_WATER = 4,
    SURFACE_CASTLE = 5,
    SURFACE_YOSHI_GROUND = 6,
    SURFACE_YOSHI_GRASS = 7,
    SURFACE_DK_GROUND = 8,
    SURFACE_DK_WATER = 9,
    SURFACE_WARIO_GROUND = 10,
    SURFACE_WARIO_GRASS = 11,
    SURFACE_TOY_FIELD = 12,
    SURFACE_COUNT
};

int getStadiumSurface(STADIUM_ID stadiumID, int collisionType);

#endif // !__EFFECTS_FILE_0X8004AD54_H_
