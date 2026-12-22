#ifndef __GAME_BATTING_BATTER_H_
#define __GAME_BATTING_BATTER_H_

#include "mssbTypes.h"

void batterUpdateChargeAndSwing(void);
void calculateBallVelocityAcceleration(void);
void calculateBuntHorizontalPower(void);
void calculateBuntHorizontalAngle(void);
void calculateHorizontalPower(void);
void calculateVerticalAngle(void);
void calculateBallHorizontalAngleHit(void);
void calculateContactAndHitType(void);
void calculateHitVariables(void);
extern void calculateIfHitBall(void);
void ifBunt(void);
void starSwingSpendStars(void);
void ifSwing(void);
void batterInBoxMovement(void);
void batterHumanControlled(void);
void updateBallHittableZoneStatus(void);
int loadBatterActor(void);
void setDefaultInMemBatter(void);
void setBatterContactConstants(void);
void initializeInMemBatter(void);
void atBat_batter(void);

// g_Practice.scriptedSwingMode, set by the practice script: the swing the script forces.
typedef enum _SCRIPTED_SWING_MODE {
    SCRIPTED_SWING_MODE_TAP = 1,     // a plain swing on the swing frame
    SCRIPTED_SWING_MODE_CHARGED = 2, // hold the button until the swing frame, then release
    SCRIPTED_SWING_MODE_STAR = 3,    // a star swing on the swing frame
} SCRIPTED_SWING_MODE;


#endif // !__GAME_BATTING_BATTER_H_
