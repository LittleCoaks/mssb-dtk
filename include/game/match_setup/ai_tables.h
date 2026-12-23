#ifndef __GAME_MATCH_SETUP_AI_TABLES_H_
#define __GAME_MATCH_SETUP_AI_TABLES_H_

#include "mssbTypes.h"
#include "main/system/video_rate.h"

// Tables defined in ai_tables.c, except the batter's, which are in game/batting/batter_ai.h.

// Pitcher AI
extern u8 invertAILevels[8];
extern u8 aIMoundLocationProbabilities[4][6];
extern u8 aiPitchWeakCurveProbabilities[4];
extern u8 pitchAIDelayPitchStartProbabilities[4][4];
extern f32 aIPitchCurveEndingXConstants[7];
extern u8 chargePitchProb[DEMO_VALUE(1, 2)][4][4]; // the demos have one set, used with and without runners
extern u8 changeUpProb[4][4];
extern u8 perfectPitchProb[3][4];
extern u8 pitcherAIStarPitchProb[5][4];
extern s8 pitcherAIStarPitchProbAdjust[2];
extern u8 pickOffProb[4][4]; // [CHARACTER_CLASS][AI level], percent
extern s16 pitcherAIPitchStartFrames[3][VIDEO_RATES];

// Fielder AI
extern const f32 toyFieldCpuWanderPushDist[4];
extern const s16 toyFieldCpuWanderDurationRange[VIDEO_RATES][2];
extern s16 fielderReactionFrameOffsets[2];
extern u8 fielderAINormalThrowProb[2];
extern s16 fielderAIThrowFramesMargin[VIDEO_RATES];

// Runner AI
extern s16 runnerAIDropGradeAdjust[];
extern s16 runnerAIThrowFramesAdjust[];

extern u8 aiDashProbabilities[8];

#endif // !__GAME_MATCH_SETUP_AI_TABLES_H_
