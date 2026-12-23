#ifndef __GAME_MATCH_SETUP_AI_TYPES_H_
#define __GAME_MATCH_SETUP_AI_TYPES_H_

// State of the CPU batter, pitcher and fielders: AIStruct (g_AiLogic) and its enums.

#include "mssbTypes.h"
#include "game/math/vectors.h"

// g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch: what the CPU batter will do with this
// pitch if it offers at it. The first three match BAT_CONTACT_TYPE.
typedef enum _BATTER_AI_SWING {
    /* 0 */ BATTER_AI_SWING_SLAP,
    /* 1 */ BATTER_AI_SWING_CHARGE,
    /* 2 */ BATTER_AI_SWING_STAR,
    /* 3 */ BATTER_AI_SWING_TAKE,
} BATTER_AI_SWING;

// The CPU splits pitches into five zones by x, counted from the batter's side: 0 and 4 miss the
// plate, 1 and 3 are the edges and 2 the middle. The mound is split into five the same way.
#define PITCH_ZONE_COUNT 5

#define PITCH_ZONE_NONE 0xFF

// g_AiLogic.batterAIBoxMoveState
typedef enum _BATTER_AI_BOX_MOVE {
    /* 0 */ BATTER_AI_BOX_MOVE_PICK_SPOT,
    /* 1 */ BATTER_AI_BOX_MOVE_MOVING,
    /* 2 */ BATTER_AI_BOX_MOVE_ARRIVED,
    /* 3 */ BATTER_AI_BOX_MOVE_STAY,
} BATTER_AI_BOX_MOVE;

// g_AiLogic.aIBatterTrackingCode: how well the CPU batter follows this pitch in the box.
typedef enum _BATTER_AI_TRACKING {
    /* 0 */ BATTER_AI_TRACKING_NONE,
    /* 1 */ BATTER_AI_TRACKING_MISREAD, // follows it with an offset
    /* 2 */ BATTER_AI_TRACKING_READ,
} BATTER_AI_TRACKING;

// g_AiLogic.batterAISwingEarly1OrLate2: fooled by a pitch type it did not guess.
typedef enum _BATTER_AI_TIMING {
    /* 0 */ BATTER_AI_TIMING_OK,
    /* 1 */ BATTER_AI_TIMING_EARLY,
    /* 2 */ BATTER_AI_TIMING_LATE,
} BATTER_AI_TIMING;

typedef struct {
    /* 0x00 */ f32 aIDifficultyMultiplierArray[2];
    /* 0x08 */ f32 batterAIBoxPosXVelo;
    /* 0x0C */ f32 batterAIBoxPosZVelo;
    /* 0x10 */ f32 _10[2][2]; // each pair is set to 30 and 40 frames at the start of a game and never read
    /* 0x20 */ f32 boxHorizontalPoint;
    /* 0x24 */ f32 boxVerticalPoint;
    /* 0x28 */ f32 batterAIDesiredXPosInBox;
    /* 0x2C */ f32 batterAIDesiredZPosInBox;
    /* 0x30 */ f32 batterAITrackBallPoorlyOffset;
    /* 0x34 */ f32 aIMoundLocationX;
    /* 0x38 */ f32 aiPitchCurveEndingX;
    /* 0x3C */ f32 _3C;
    /* 0x40 */ s16 AIFrameToBeginPitch;
    /* 0x42 */ u16 _42;
    /* 0x44 */ s16 aiMashPressesRemaining; // aiMashConsts[difficulty].presses per play
    /* 0x46 */ u8 aiLevelScaled[TEAMS_PER_GAME]; // AIDifficulty0Special3Weak on a 0-255 scale
    /* 0x48 */ u8 unused_highUrgencySituationTracker;
    /* 0x49 */ u8 aIDifficultyInverse0Weak;
    /* 0x4A */ u8 aIPitchType;
    /* 0x4B */ u8 aiPitchCurveType;
    /* 0x4C */ s8 aiPitchDirectionInput;
    /* 0x4D */ u8 pitchAIDelayCurveStart;
    /* 0x4E */ u8 nStarPitchesThrownThisAB;
    /* 0x4F */ u8 aIPerfectCharge;
    /* 0x50 */ u8 aIMoundLocationIndex;
    /* 0x51 */ u8 aIPitchDesiredEndingLocIndex;
    /* 0x52 */ u8 aIPitcherPickOffInd;
    /* 0x53 */ u8 always0_fixedPickoffChanceInd;
    /* 0x54 */ u8 pitcherAIPitchDownTheMiddleInd;
    /* 0x55 */ u8 aIBatterDifficulty;
    /* 0x56 */ E(u8, BATTER_AI_SWING) batterAIPotentialSwingTypeForCurrentPitch;
    /* 0x57 */ u8 batterAIBuntRollPending; // set for a new batter, cleared once the bunt roll is made
    /* 0x58 */ u8 batterAIBuntInd;
    /* 0x59 */ u8 _59;
    /* 0x5A */ u8 batterAIStartingBoxSpot; // where to stand before the pitch: 0 inside, 1 middle, 2 outside
    /* 0x5B */ u8 batterAISwingInd;
    /* 0x5C */ u8 batterAI_GuessedPitchLocZone;
    /* 0x5D */ u8 batterAIDecisionFrame; // decide whether to offer at the pitch when it is this many frames from the batter
    /* 0x5E */ u8 batterAIPitchGuessed;
    /* 0x5F */ E(u8, BATTER_AI_TIMING) batterAISwingEarly1OrLate2;
    /* 0x60 */ u8 batterAIPitchReadFrame; // frames after the release at which the batter tries to read where the pitch is going
    /* 0x61 */ E(u8, AI_SIDEWAYS_INPUT) batterAILeftRightInput;
    /* 0x62 */ u8 batterAIUpDownInput;
    /* 0x63 */ u8 frameToStartSwing;
    /* 0x64 */ u8 batterAITakePitchInd; // decided not to swing at this pitch
    /* 0x65 */ u8 batterAIPulledBackBuntInd; // decided not to bunt this pitch; also stops a swing at it
    /* 0x66 */ s8 batterAIABStrat; // -1 not chosen yet, 0 normal, 1 look to use a star swing
    /* 0x67 */ u8 nStarSwingsThisAB;
    /* 0x68 */ E(u8, BATTER_AI_TRACKING) aIBatterTrackingCode;
    /* 0x69 */ u8 aIDesiredFrameToSwing;
    /* 0x6A */ E(u8, BATTER_AI_BOX_MOVE) batterAIBoxMoveState;
    /* 0x6B */ u8 batterAIBoxWaitFrames; // a Speed batter stands still this long before shifting in the box again
    /* 0x6C */ u8 lastPitchFramesUntilPitchGetsToBatter;
    /* 0x6D */ u8 lastPitchType;
    /* 0x6E */ u8 lastPitchBallLocZone;
    /* 0x6F */ u8 lastPitchMoundZone;
    /* 0x70 */ u8 batterAIUseLastPitchTimingInd; // start a charge swing on the timing of the last pitch
    /* 0x71 */ u8 aiUsedStarSwingInd[TEAMS_PER_GAME]; // per team, cleared every half inning
    /* 0x73 */ u8 batterAIGarlicPitchGuess; // 1 stands in for the real ball, 0 for the decoy
    /* 0x74 */ u8 _74;
    /* 0x75 */ u8 batterAIStealIndicator;
    /* 0x76 */ u8 batterAIStealingStartFrame;
    /* 0x77 */ u8 aiMashCooldownFrames; // aiMashConsts[difficulty].cooldownFrames between press rolls
    /* 0x78 */ u8 AIControlFlag;
    /* 0x79 */ u8 fielderAIGarlicHitGuess[3]; // [0]: 1 sends the AI fielder to the wrong ball
    /* Toy Field CPU fielder wander (toyFieldCpuWanderInput), per minigame slot. */
    /* 0x7C */ VecXZ toyFieldCpuWanderTarget[4]; // spot pushed away from home (mode 0)
    /* 0x9C */ s16 toyFieldCpuWanderFrames[4];   // frames in the current phase
    /* 0xA4 */ s16 toyFieldCpuWanderDuration[4]; // frames to hold the random stick angle (mode 1)
    /* 0xAC */ s16 toyFieldCpuWanderAngle[4];    // stick angle held in mode 1
    /* 0xB4 */ u8 toyFieldCpuWanderMode[4];      // 0 walk to target, 1 random stick angles (speed/technique), 2 stand
    /* 0xB8 */ u8 toyFieldCpuWanderPhase[4];     // 0 pick, 1 moving, 2 reached target
} AIStruct; // size 0xBC

#endif // !__GAME_MATCH_SETUP_AI_TYPES_H_
