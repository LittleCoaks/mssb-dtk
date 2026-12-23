#ifndef __MAIN_EFFECTS_BALL_WATER_H_
#define __MAIN_EFFECTS_BALL_WATER_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

/* A water splash: rings on the surface and a circle of spray around them. Each size and alpha has
 * three values: at the start, at switchAge and at the end. */
typedef struct WaterSplashParams {
    /* 0x00 */ void* texture;
    /* 0x04 */ s32 sprayTexIndex;
    /* 0x08 */ s32 sprayCount;
    /* 0x0C */ s32 sprayLife;
    /* 0x10 */ s32 spraySwitchAge;
    /* 0x14 */ f32 sprayHeight[3];
    /* 0x20 */ f32 sprayWidth[3];
    /* 0x2C */ s32 sprayAlpha[3];
    /* 0x38 */ f32 sprayRadius;     // of the circle
    /* 0x3C */ f32 sprayStartAngle; // degrees
    /* 0x40 */ f32 sprayArc;        // degrees
    /* 0x44 */ s32 rippleTexIndex;
    /* 0x48 */ s32 rippleCount;
    /* 0x4C */ s32 rippleLife;
    /* 0x50 */ s32 rippleSwitchAge;
    /* 0x54 */ f32 rippleSize[3];
    /* 0x60 */ s32 rippleAlpha[3];
    /* 0x6C */ s32 _6C; // 14; no reader found
} WaterSplashParams; // size: 0x70

void spawnWaterSplash(Vec* pos, WaterSplashParams* params, u8 withSpray);

/* Clears every fielder's splash state, then one fielder's. */
void resetAllFielderSplashes(void);
void resetFielderSplashState(s8 fielderIndex);

/* Water splash effects for fielder `fielderIndex` from the movement since last frame; returns 3 when a splash was spawned by a foot crossing the surface, 1 when standing still. */
u8 updateFielderSplash(s8 fielderIndex, Vec* currentPos, Vec* prevFramePos);

void handleBallRollInWater(Vec* pos, Vec* vel);

void spawnScaledWaterSplash(Vec* pos, u8 withSpray, f32 size, f32 height);

void loadDefaultMinigameRecords(void);

#endif // !__MAIN_EFFECTS_BALL_WATER_H_
