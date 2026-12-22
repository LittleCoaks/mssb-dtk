#ifndef __GAME_MINIGAME_MINIGAME_TABLES_H_
#define __GAME_MINIGAME_MINIGAME_TABLES_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

typedef struct {
    f32 _00;
    f32 _04;
    f32 perfectHitPowerMult;
    f32 fireworkDistance; // home run distance from home plate at which the fireworks go off
} BODBallConsts;

typedef struct {
    VecXYZ points[7][4]; // per spawner: base, throw target, spit origin of a small and of a big plant
    f32 _150[2];
} PPSpawnerTable;

typedef struct {
    u8 count;
    u8 points;
} CCSGemType;

// Tuning tables of all the minigames, defined in minigame_framework.c
extern E(u8, MINI_GAME_ID) minigameSelectMenuGameIDs[8];
extern u8 lbl_3_data_21270[8];
extern u8 minigameIntroFrames[2];
extern u8 minigameAIStrengthTable[8][5];
extern f32 resultsFielderMinigameOffsets[7][4];
extern s16 minigameResultsFrames[2];
extern VecXYZ bOD_bB_pitchBallPos;
extern u8 minigamePitchSpeeds_base[8];
extern u8 bOD_pitchSpeedWeights[48];
extern u8 soloBODPitchSelectionType[8];
extern u8 bOD_multiPitchSelectionTypes[4];
extern u8 bOD_fireworkTimerRanges[4];
extern u8 bOD_multiInningsAndPitches[8];
extern s16 bOD_scoreConsts[10];
extern s16 bOD_challenge_nPitches_Points[4][2];
extern BODBallConsts bOD_ballConsts;
extern s16 bOD_frameConsts[10];
extern u16 minigameHudBodHomeRunPointsDelays[2];
extern u8 bOD_bB_pitchRouletteTypes[8];
extern u8 bOD_bB_pitchRouletteWeights[24];
extern u8 bOD_bB_pitchRouletteWeightsDefault[8];
extern u8 bOD_aiBaseWeights[8][3];
extern s8 bOD_aiTimingOffsetRanges[4][6];
extern s8 bOD_aiChargeWeightsPerStreak[4][3];
extern s8 bOD_aiTimingWeightsPerStreak[4][3];
extern s8 bOD_aiChargeWeightsKingBomb[4][3];
extern s8 bOD_aiTimingWeightsKingBomb[4][3];
extern s8 bOD_aiChargeWeightsRandomPitch[4][3];
extern s8 bOD_aiTimingWeightsRandomPitch[4][3];
extern f32 wallBall_pitcherWaitingOffsets[8];
extern VecXYZ wallBall_wallPosTable[14];
extern f32 wallBall_wallStateOffsets[6];
extern VecXYZ wallBall_coinSpawnPositions[7];
extern f32 wallBall_coinPhysicsConsts[5];
extern u32 wallBall_nCoinsToGenerate[3];
extern s16 wallBall_pitchPowerAndCoinTable[12];
extern u8 wallBall_inningLimits[5];
extern u8 wallBall_inningLimitThreshold;
extern s16 wallBall_lastInningMultiplier;
extern f32 wallBall_wallBounceConsts[2];
extern s16 wallBall_frameConsts[6];
extern f32 wallBall_wallMotionConsts[3];
extern s8 wallBall_aiOffsetChance[4][7];
extern s8 wallBall_aiOffsetRange[4][2];
extern s8 wallBall_aiPerfectMissChance[4];
extern VecXYZ barrelBaseCoordinates[15];
extern f32 bB_barrelConsts[6];
extern s16 bB_dropConsts[4];
extern s16 bB_challengePointsRequired[4];
extern u8 cost_15_bB_pitchesPerRound_solo[12];
extern s16 bOD_bB_frameConsts[12];
extern s8 bBAI_swingFrameOffsetByRow[8];
extern u8 bBAI_canPreferFewestBarrels[4];
extern s8 bBAI_chanceToPreferFewestBarrels[4];
extern s8 bBAI_chanceToMissTimeSwing[4];
extern s8 bBAI_framesMistimedBy[4];
extern s8 bBAI_chanceToOverrideVertAngleToMiddleRow[4];
extern f32 ccs_resultsRunnerOffsets[4][2];
extern VecXYZ ccs_chompStartPos;
extern s16 ccs_chompJumpRollWeights[5][9];
extern u8 ccs_runnerStartBases[5][4];
extern u8 ccs_timeLimitSeconds[8];
extern u8 ccs_itemWeightsByPhase[4][2];
extern CCSGemType ccs_itemGemCounts[4];
extern f32 ccs_coinPhysicsConsts[7];
extern s16 ccs_coinLifetimeFrames;
extern u8 ccs_chompTargetThresholds[5][3];
extern s16 ccs_powerupTimers[4];
extern s8 ccsAI_bPressDelayRanges[4][2];
extern f32 ccsAI_targetDistThresholds[4];
extern s8 ccsAI_decisionDelayRanges[4][2];
extern s16 ccsAI_evadeLeadRanges[4][2];
extern s16 ccsAI_evadeLeadRangesBehind[4][2];
extern s8 ccsAI_dodgeDelayRanges[4][2];
extern s8 ccsAI_dodgeDelayRangesSpecial[4][2];
extern s8 ccsAI_stopChances[4];
extern s8 ccsAI_earliestStopCycles[4];
extern u8 sD_timeLimitSeconds[8];
extern VecXZ sD_fielderStartPositions[4];
extern VecXYZ sD_starSpawnPos;
extern f32 sD_coinPhysicsConsts[19];
extern s16 sD_coinConsts[8];
extern f32 sD_starConsts[7];
extern s16 sD_starTimings[6];
extern s16 sD_fireBarWaveTimes[2][2];
extern s16 sD_fireBarAngleStep;
extern VecXYZ sD_fireBarCenter;
extern f32 sD_fireBarRadii[3];
extern s16 sD_fireBarGrowParams[2];
extern f32 sD_thwompConsts[9];
extern s16 sD_thwompSectorDivisors[4];
extern s16 sD_thwompTimingRanges[4][4][2];
extern s16 sD_thwompHoverSeconds[4][4];
extern s16 sD_cameraShakeDuration;
extern f32 sD_cameraShakeAmplitude;
extern f32 sD_powerupConsts[6];
extern s16 sD_powerupTimers[3];
extern u8 sD_powerupRollThreshold;
extern f32 sD_stunPushFactors[2];
extern s16 sD_frameConsts[4];
extern f32 sD_aiSprintThresholds[4];
extern f32 sD_aiHolderChaseRadii[4];
extern f32 sD_aiThwompAvoidRadii[4];
extern f32 sD_aiPowerup2Radii[4];
extern f32 sD_aiPowerup1Radii[4];
extern f32 sD_aiCoinBagRadii[4];
extern s8 sD_aiFireBarWideAvoidChance[4];
extern s16 sD_aiTurnDivisors[4];
extern VecXYZ pP_fielderStartPositions[4];
extern PPSpawnerTable pP_spawnerPositions;
extern f32 pP_spawnerYRanges[4];
extern f32 pP_standYOffsets[2];
extern VecXYZ pP_goalBallPositions[4][3];
extern s16 pP_spawnDelayRange[2];
extern s16 pP_bigPiranhaTimes[5][6];
extern s16 lbl_3_data_21E04[2];
extern u8 pP_timeLimitSeconds[8];
extern u8 pP_hitsRequiredByKind[8];
extern u8 pP_piranhaPoints[4];
extern u8 pP_throwFramesRange[2];
extern s8 pP_opponentRankWeights[3];
extern f32 pP_ballPhysicsConsts[17];
extern s16 pP_frameConsts[26];
extern u8 pP_aiActionWeights[4][4];
extern s16 pP_aiActionDelayRanges[4][2];
extern s8 pP_aiAnyThrowChance[4];
extern s8 pP_aiBombPlayerChance[4];

#endif // !__GAME_MINIGAME_MINIGAME_TABLES_H_
