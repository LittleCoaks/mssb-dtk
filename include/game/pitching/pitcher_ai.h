#ifndef __GAME_PITCHING_PITCHER_AI_H_
#define __GAME_PITCHING_PITCHER_AI_H_

#include "mssbTypes.h"

// Indexes into pitcherAIPitchStartFrames (declared in ai_tables.h): a random range, and the fixed frame for a pitch down the middle.
#define PITCHER_AI_START_FRAME_MIN 0
#define PITCHER_AI_START_FRAME_MAX 1
#define PITCHER_AI_START_FRAME_DOWN_THE_MIDDLE 2

int aiPitchCurveDirection(f32 curve);
void movePitcherOnMound(void);
void pitcherAISelectMoundLocation(void);
void pitcherAISetCurve(void);
void pitcherAISelectPitch(void);
void pitcherAI_prePitchSetConstants(void);
void pitcherAINewBatter(void);
void resetPitcherPreAB(void);
int aIPickoff(void);
void pitcherAIDecidePickoff(void);

#endif // !__GAME_PITCHING_PITCHER_AI_H_
