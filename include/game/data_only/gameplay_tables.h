#ifndef __GAME_DATA_ONLY_GAMEPLAY_TABLES_H_
#define __GAME_DATA_ONLY_GAMEPLAY_TABLES_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

// Tables defined in gameplay_tables.c. That file defines several of them as plain arrays, so it
// does not include this header.
typedef struct _HitPowerRange {
    /*0x0*/ s16 powerLower;
    /*0x2*/ s16 powerUpper;
    /*0x4*/ s16 addedGravity; // multiplied by 100000
} HitPowerRange;

typedef struct _ChemistryMults {
    /*0x00*/ f32 chemBobbleMults[2];
    /*0x08*/ f32 chemMult[3];        // slap contact size, by runners on base with good chemistry
    /*0x14*/ f32 chemBattingMult[3]; // charge hit power, the same way
} ChemistryMults;

extern ChemistryMults chemistryMultipliers;

// Batting. [class of contact] is a HIT_CONTACT_TYPE and [swing] a BAT_CONTACT_TYPE.
extern f32 batPositionOffsets[3];                  // [2]: how far the bat is from boxPosition.x; the others are never read
extern s16 swingRecoveryFrames[4];                 // {slap, charge} frames before the next swing, then the same for Barrel Batter
extern u8 ballContactArray[2][5][2][2][4];         // [trimmed bat][swing][easy batting][contact size 0 or 100]: bounds for contactTypeThresholds
extern f32 ContactPerfectThresholds[3][3];         // [swing]: {from, to} for a dead-centre hit
extern f32 cursedBallHitPowerMults[3][2];          // [0 perfect, 1 nice, 2 sour]: {pitcher's cursed ball 0, 100}
extern f32 hitPowerStatMultRange[2];               // hit power {0, 100}
extern f32 horizTrajPowerMultipliers[3][5];        // [trajectoryPushPull][opposite field to pull side]
extern HitPowerRange BallHitArray[2][5];           // [swing][contact]
extern HitPowerRange ToyFieldExitVelocityContactArray[4][5];
extern HitPowerRange BobOmbDerbyExitVelocityContactArray[2][5];
extern HitPowerRange BarrelBatterExitVelocityContactArray[2][5];
extern HitPowerRange CaptainStarSwingExitVelocityArray[12][5]; // [CAPTAIN_STAR_TYPE - 1][contact]
extern HitPowerRange StarSwingExitVelocityArray[3][5];         // [REGULAR_STAR_SWING - 1][contact]
extern s16 BattingAngleRanges[3][2][FRAME_COUNT_HIT_WINDOW][2]; // [STICK_SIDEWAYS_INPUT][charge][swing frame]
extern s16 BarrelBatterBattingAngleRanges[3][2][FRAME_COUNT_HIT_WINDOW][2];
extern s16 ToyFieldBattingAngleRanges[3][2][FRAME_COUNT_HIT_WINDOW][2];
extern s16 buntHorizontalAngles0OnRight[5][2][2];  // [contact][contact size 0 or 100]
extern s16 buntVerticalAngles[5][2][2][2];         // [contact][contact size 0 or 100][random variant]

extern VecXYZ initialBoxPosition; // boxPosition at the start of every at-bat, before clamping
extern s16 hittableFrameInd[2][FRAME_COUNT_HIT_WINDOW];
extern BatNearFarReach batContactRange[2];
extern HitFloats g_hitFloats;
extern HitShorts g_hitShorts;
extern u8 buntPower[5][2];
extern VecXYZ s_ballCurveData[2];
extern u8 swingTimingFrames[2][4];                 // {slap, charge}: [1] is the contact frame, which also plays the swing sound
extern s16 CaptainStarSwingBattingVerticalAngleRanges[12][5][2];
extern s16 NonCaptainStarSwingBattingVerticalAngleRanges[3][5][2];
extern s16 HitVertTrajRanges[2][5][5][2];
extern s16 bB_launchAngles[2][3];
extern s16 hitTrajOverrideVertAngleRanges[2][2];
extern trajZones bODTrajProbabilities[5];
extern trajZones ToyFieldBattingVerticalAngleRangeProbabilities[3][2][2][5];
extern trajZones BattingVerticalAngleRangeProbabilities[3][2][2][5];
extern trajOptions_s hitTrajOptions[];
extern s16 toyFieldHitVertTraj[2][5][5][2];
extern s16 bODHitVertTraj[5][5][2];

#endif // !__GAME_DATA_ONLY_GAMEPLAY_TABLES_H_
