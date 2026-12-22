#ifndef __EFFECTS_HAND_FOOT_EFFECTS_H_
#define __EFFECTS_HAND_FOOT_EFFECTS_H_

#include "mssbTypes.h"
#include "main/model/character_model.h"

void pitcherTakesMoundEffect(CharacterModel* obj, int arg1, int arg2, f32 frame);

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

void setAnimEffectsEnabled(BOOL value);
s32 getMarioHandFireStarted(void);
BOOL marioHandOnFire_endFireAnimation(BOOL clear);

#endif // !__EFFECTS_HAND_FOOT_EFFECTS_H_
