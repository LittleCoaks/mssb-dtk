#ifndef __GAME_FIELDING_FIELDER_AI_H_
#define __GAME_FIELDING_FIELDER_AI_H_

#include "mssbTypes.h"

void fielderAIDecideWhatRunnerToTarget(int fielderIndex);
int fielderAIGetFocusRunner(void);
BOOL fielderAI_throwHomeOnRunnerNearThird(void);
BOOL fielderAI_playOnRunnerPastThird(void);
BOOL fielderAI_throwAheadOfRunners(void);
BOOL fielderAI_playOnNearbyRunnerTaggingUp(void);
BOOL throwOutRunnerTaggingUpInd(void);
BOOL genericPlayOnRunnerOffBase(void);
BOOL fielderAITarget_runnerOnSecond(void);
BOOL fielderAITarget_runnerOnThird(void);
BOOL fielderAITarget_runnerOnFirst(void);
BOOL fielderAITarget_firstAndThird(void);
BOOL fielderAITarget_basesLoaded(void);
BOOL fielderAITarget_urgency2(void);
BOOL fielderAITarget_urgency3(void);
BOOL fielderAIOutfieldPlayAttemptInd(void);
BOOL isBallAheadOfBatterOnFirstBaseLine(void);
BOOL isBallInsideInfieldDiamond(void);
BOOL isBallOnLeftSideOfInfield(void);
BOOL isBallPastInfieldTowardsLeft(void);
void fielderAICheckDoublePlayAt2B(void);
void fielderAICalcUrgencyLevel(void);
void fielderAIComputeBaselineMovements(void);
void fielderAIChaseRunner(void);
void chaseRunnerWithBall(int runnerIndex);
void fielderAI_runOrThrowToBase(int base);
int fielderAIMakePlay(int targetRunner);
void fieldingAIPlayStrategy(void);
void fielderAI_planPlayOnRunnerTaggingUp(int baseCounter);
void fielderAI_planThrowHomeOnTagUp(int runnerIdx);
void fielderAI_planPlayOnForcedRunner(int runnerIndex);
void fieldingAIThrowOrChase(int runnerIndex);
int howManyFramesTheRunnerIsOutOfReach(int runnerIndex, BOOL forwards, int* throwStrat, int* runStrat);
void fielderAI_setChaseRunnerStrategy(int i);
int estimatedThrowFramesBetweenTwoPoints(f32 ax, f32 az, f32 bx, f32 bz);
int estimatedThrowFramesFromBallHolder(f32 x, f32 z);
void fielderAITrackBaserunners(void);
void fielder_continueTag(int fielderIndex);
void fielder_tryStartTag(int fielderIndex);
void fielderHasBall(void);
void checkForBufferedThrow(void);
void fielderControl_classifyControlStickDirection(void);
void setRunnerChasingAfter(int fielderIndex);
void updateHumanBallHolderTarget(int fielderIndex);
BOOL getForceOrTagUpRunnerFrames(int* outBase, int* outFrames);
void setThrowSpeedType2(f32 dist);
void fielderAIChooseThrowSpeed(void);
void knockBallLoose(int fielderIndex, int knockOutCause);
void fielderBodyCheck_setStatus_Pos_Velo(int fielderIndex);
void fielderKnockback(int fielderIndex);
void setFielder215(int fielderIndex);
void autoMovement10_HasBall(int fielderIndex);
void fielderAI_checkRundownToss(int fielderIdx);
BOOL isPitcherCutoffPossible(void);
void fielderAIGetMoundThrowTarget(f32* outX, f32* outZ);
void setCutoffThrowTargetLocation(f32* targetX, f32* targetZ);
void fn_3_AB554(void);
void initializeThrowAngle_Speed_Length(int framesForFielderToGetToLoc, f32* throwAngle, f32* throwSpeed);
void makeThrowVariables(int fielderIndex);

#endif // !__GAME_FIELDING_FIELDER_AI_H_
