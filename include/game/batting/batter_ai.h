#ifndef __GAME_BATTING_BATTER_AI_H_
#define __GAME_BATTING_BATTER_AI_H_

#include "mssbTypes.h"
#include "main/system/video_rate.h"

// g_AiLogic.batterAILeftRightInput and batterAIUpDownInput: the stick direction the CPU batter picks.
// The stick values in mssbTypes.h do not match these, so use these names for the AI fields.
typedef enum _AI_SIDEWAYS_INPUT {
    AI_SIDEWAYS_INPUT_TOWARDS = 0, // the sideways input 'towards'; batter.c turns it into STICK_SIDEWAYS_INPUT_TOWARDS
    AI_SIDEWAYS_INPUT_NEUTRAL = 1, // no sideways change
    AI_SIDEWAYS_INPUT_AWAY = 2,
} AI_SIDEWAYS_INPUT;

typedef enum _AI_UP_DOWN_INPUT {
    AI_UP_DOWN_INPUT_DOWN = 0,
    AI_UP_DOWN_INPUT_NEUTRAL = 1,
    AI_UP_DOWN_INPUT_UP = 2,
} AI_UP_DOWN_INPUT;

// CPU batter tables, defined in match_setup/ai_tables.c. A "Prob" is a percent chance and a
// "Weights" row is a set of weights for RandomIndexFromWeights. [difficulty] is
// g_AiLogic.aIBatterDifficulty (0 weakest, 3 strongest) unless noted, and [class] is the batter's
// CHARACTER_CLASS.
extern u8 batterAIInvertLevels[8]; // AIDifficulty0Special3Weak to aIBatterDifficulty

// Star swings
extern u8 batterAIStarStratProb[3][4][6];      // [situation][difficulty][team stars]: look to use a star swing this at-bat
extern u8 batterAIStarStratSwingProb[4][5][2]; // [difficulty][count]: {star swing, slap}, otherwise take the pitch

// Swing type and charge timing
extern u8 batterAIChargeSwingProb[4][4];  // [class][difficulty]: charge instead of slap
extern u8 batterAIChargeTimingConsts[8];  // [difficulty]: chance to time the charge on the last pitch; [4]: frames to start it early

// Position in the batter's box
extern f32 batterAIPitchXZoneBounds[4];    // x bounds of the five pitch zones
extern f32 batterAIBoxXRangeByZone[5][2];  // where to stand for a pitch in each zone
extern f32 batterAIBoxFidgetConsts[2];     // Speed batters: {farthest x, smallest shift}
extern f32 batterAIBoxMoveConsts[2];       // {top speed, acceleration}
extern u8 batterAIStartingBoxSpotWeights[4][3]; // [class]
extern u8 batterAIStayInPlaceProb[4];      // [difficulty]: don't move before the pitch

// Guessing and reading the pitch location
extern u8 batterAIGuessLastPitchZoneProb[4];    // [class]: guess the zone of the last pitch
extern u8 batterAIGuessPitchZoneWeights[4][5];  // [class]
extern u8 batterAIStartTrackingWindupFrames[VIDEO_RATES][4]; // [difficulty]: windup frames left when the batter starts to follow the pitch
extern u8 batterAIReadPitchProb[6][4];          // [class, 4 = down the middle, 5 = garlic star pitch][difficulty]
extern u8 batterAIMisreadPitchProb[3][4][4];    // [0 = new mound spot, 1 = same mound spot, 2 = down the middle][class][difficulty]
extern f32 batterAIMisreadOffsetRange[4][2];    // [difficulty]
extern f32 batterAIPrincessPitchMaxOffset;      // Peach and Daisy star pitches

// Guessing the pitch type
extern u8 batterAIGuessLastPitchTypeProb[4];      // [difficulty]
extern u8 batterAIGuessPitchTypeWeights[4][3];    // [pitcher's class]
extern u8 batterAIWrongGuessRecoverProb[2][4][4]; // [0 = charge pitch, 1 = change-up][class][difficulty]: not fooled after a wrong guess

// Whether to offer at the pitch
extern u8 batterAIConsiderSwingProb[4][4];   // [fooled * 2 + read the pitch][difficulty]
extern u8 batterAISwingProbByZone[6][4][4];  // [0 = middle, 1 = edges, 2 = outside; + 3 in Toy Field][class][difficulty]
extern u8 batterAISwingProbBonus[2];         // added for {a bunt, a star swing}
extern u8 batterAIDecisionFrameRange[VIDEO_RATES][2][2];  // [bunting]: from the strongest CPU toward the weakest
extern u8 batterAIPitchReadFrameRange[VIDEO_RATES][2];    // from the strongest CPU toward the weakest

// Swing timing, in frames from perfect
extern u8 batterAISwingTimingWeights[4][2][9];     // [difficulty][charge]: index 4 is a perfect swing
extern u8 batterAITimingSlipProb[4][4];            // [class][difficulty]
extern u8 batterAITimingSlipFrames[VIDEO_RATES][4];             // [difficulty]; 253 and 254 wrap around to -3 and -2
extern s8 batterAIFooledTimingRange[VIDEO_RATES][2][4][2];      // [0 = early, 1 = late][difficulty]
extern s8 batterAIPrincessPitchTimingRange[VIDEO_RATES][4][2];  // [difficulty]
extern s8 batterAIFireballPitchTimingRange[VIDEO_RATES][4][2];  // [difficulty]
extern s8 batterAIEggPitchTimingRange[VIDEO_RATES][4][2];       // [difficulty]
extern u8 batterAIIgnoreBulletLoopProb[4];         // [difficulty]: swing as if the bullet pitch would not loop

// Stick input at contact: weights for {0, 1, 2}
extern u8 batterAILeftRightWeights[4][3];             // [class]: {pull, none, push}
extern u8 batterAIUpDownWeights[4][3];                // [class]: {down, none, up}
extern u8 batterAIUpDownWeightsRunnerOnThird[2][4][3]; // [0 = Power batter, 1 = others][difficulty]

// Bunts and steals
extern u8 batterAIBuntProb[8][4];           // [class][difficulty]; only the first four rows are read
extern u8 batterAIStealProb[2][5][3][4];    // [1][AIDifficulty0Special3Weak][pitches thrown, 2 = 2 or more][runner's class]; [0] is never read
extern u8 batterAIPerfectStealProb[8];
extern f32 batterAIBatterClassMultOnStealing[6]; // [class], then [4] at three balls and [5] per 10 points of speed over 50

// Other files
extern s16 perfectStealWindowFrames[VIDEO_RATES][4];
// Mound move limits and steps, as indexes into pitcherMoundMoveLimitsAndSteps.
#define MOUND_MOVE_MIN_X 0
#define MOUND_MOVE_MAX_X 1
#define MOUND_MOVE_STEP 2
#define MOUND_MOVE_OFF_CENTER_STEP 3
extern f32 pitcherMoundMoveLimitsAndSteps[4];
extern f32 warioStarPitchOffsetAndDistances[3];
extern int toyField_getOnlyHitPanel(void);
extern int batterAI_buntForPractice(void);
extern void fieldingPracticeAISwingDecision(void);

void batterAIRollSteal(void);
BOOL batterAIBuntDecision(void);
BOOL batterAIRollSwingAtPitch(void);
void batterAIFrameToSwingAndStickInput(void);
BOOL batterAISwingInd(void);
void batterAIChooseBoxPosition(void);
void batterAIGuessPitchLocation(void);
void batterTrackBallInBox(void);
void batterAIMoveBatter(void);
void batterAIControlled(void);
void batterAITrackLastPitch(void);
void batterAISwingEarlyOrLate(void);
void batterAIGuessPitchType(void);
void batterAIPlanNextPitch(void);
void resetBatterPreAB(void);
void resetLastPitchData(void);
void resetBatterAIBoxPosition(void);
void batterAIRollBuntIntent(void);

#endif // !__GAME_BATTING_BATTER_AI_H_
