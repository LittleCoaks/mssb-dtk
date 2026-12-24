#ifndef __GAME_BALL_BALL_PHYSICS_H_
#define __GAME_BALL_BALL_PHYSICS_H_

#include "mssbTypes.h"
#include "game/ball/collision_primitives.h"

// Passed to liveBallHitPhysics(mode).
typedef enum _LIVE_BALL_PHYSICS_MODE {
    LIVE_BALL_PHYSICS_FRAME = 0,           // a normal frame: the frame counters advance
    LIVE_BALL_PHYSICS_NO_FRAME = 1,        // a fielder's throw path is recalculated, and the frame counters do not advance
} LIVE_BALL_PHYSICS_MODE;

// Passed to estimateAndSetFutureCoords(mode).
typedef enum _FUTURE_COORDS_MODE {
    FUTURE_COORDS_MODE_AT_CONTACT = 0,         // the ball has just been hit: sets the landing spot and the height at 33 m
    FUTURE_COORDS_MODE_IN_FLIGHT = 1,          // the ball is in play: sets the landing spot if it is in the air
    FUTURE_COORDS_MODE_PREDICTED_SWING = 2,    // called as the hit is worked out, before the ball moves; the start is g_Pitcher.hitEstimateStartPos, which nothing sets, so (0, 0, 0)
} FUTURE_COORDS_MODE;

void chompCollision_processStarHitVariables(void);
void ballState_thrown_to_holding(void);
void incrementBallFramesInsidePlant(void);
void setBallInactiveVariables(void);
void setValsForPlantCatches(void);
void checkForBallDead(void);
void ballCollisionLogic(void);
void handleBallBounceAndRoll(f32* verticalVelocity, int bounceFrameCount, u8* ballIsRolling, BOOL skipStarBounce);
void handleBallHitDeadBallOutcome(void);
void fairOrFoulBall(BALL_COLLISION_TYPE collType);
void processLandedBallBouncing(void);
void processBallInAir_Landed(void);
void calcHowFoulTheBallWillBe(void);
f32 calcDistanceFromBallPath(f32 x, f32 z);
void setDeadBall_ballDead(void);
void setDeadBall_groundRuleDoubleOrBallDead(void);
void setDeadBall_homeRun(void);
void setDeadBall_foulBall(void);
void foulBall(void);
void warioWaluStarHit(void);
void updatePastHitBallCoords(void);
void liveBallHitPhysics(int mode);
void estimateTimeForThrowToReachTarget(void);
void fielding_setHeldBallOffset(void);
int futureFrameForClosestBall(f32 playerX, f32 playerZ, f32* outPos, int maxFrame, int step);
void checkFoulBallNearHome(void);
void setHitSpeedClass(void);
void classifyHit(void);
void updateFrameCountersAndBallPastCoordinatesWhenFielderHoldingBall(void);
void estimateAndSetFutureCoords(int mode);
void updateBallGroundSpeedAndStopState(void);
void adjustVeloByAirResistance(void);
void estimateWhereBallWillHitWall(BOOL useBallPitcherStart);
void calculateImplicationsOfTheHitTrajectory(void);
void setLiveBallVariablesAfterContact(void);
void setDefaultInMemBall(void);
void resetBallValuesBetweenBatters(void);
void resetInMemBall(void);
void resetBallToMound(void);
void initBallAndGameStateOnLoad(void);
void ballPhysics(void);
void updateBallStaticRandomInts(void);
void updateBallStaticRandomIntsPrePitch(void);
void UpdateRandomInts(void);

#endif // !__GAME_BALL_BALL_PHYSICS_H_
