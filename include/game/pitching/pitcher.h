#ifndef __GAME_PITCHING_PITCHER_H_
#define __GAME_PITCHING_PITCHER_H_

#include "mssbTypes.h"

// Indexes into chargePitchFrames (declared in gameplay_tables.h).
#define CHARGE_PITCH_FRAMES_HOLD_TO_START 0
#define CHARGE_PITCH_FRAMES_PERFECT_WINDOW 2

BOOL startLiveBallIfRunnerLeavesEarly(void);
BOOL runnerStealing_TransitionToLiveViewIndicator(void);
BOOL waitingForPitch_checkForPickoffs(void);
void pitch_moveDeflectedBall(void);
void pitch_updateAfterHitByPitch(void);
void setHitByPitchDeflection(void);
void handleHitByPitch(void);
void pitch_checkHitByPitch(void);
void pitchCall(void);
BOOL isPitchXInStrikeZone(f32 x);
void checkPitchAtStrikePlane(int plane);
int estimateXAndFrameAtBatterZ(f32* outX, f32 z, BOOL applyCurve);
void eggPitch_setNextBounce(void);
void bulletPitch_updateLoop(void);
void updatePitchXParabola(void);
void pitch_updateYParabola(void);
void pitchCurve(void);
void pitchInAirFunction(void);
void pitchSetPhysicsConstants(void);
void adjustPitchCurveSpeedCursedBall(void);
void pitchBeingReleased(void);
void handleHPBORRunnerAdvance(void);
void recordBatterOutIndex(void);
void resetCounter(void);
void advanceForcedRunnersOnHitByPitch(void);
void recordBatterOut(void);
void endAtBatNonHit(void);
void pitch_updateAfterPassingBatter(void);
void pitch_updateInFlight(void);
void initPitchTarget(void);
void setNonCaptainStarPitchTypeCode(void);
void pitchingWindUpFunction(void);
void pitcherMovementOnMound(void);
void waitingForPitch(void);
void resetPitcherToPrePitch(void);
void pitcherAITransitionFromPrePitchToWindup(u8 state);
BOOL loadPitcherActor(void);
void setDefaultInMemPitcher(void);
void resetPitcherValuesBetweenBatters(int flag);
void resetInMemPitcher(void);
void setPitchingConstants(void);
void atBat_Pitcher(void);

#endif // !__GAME_PITCHING_PITCHER_H_
