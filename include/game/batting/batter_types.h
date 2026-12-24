#ifndef __GAME_BATTING_BATTER_TYPES_H_
#define __GAME_BATTING_BATTER_TYPES_H_

// Batter state: InMemBatterType (g_Batter), its enums, and the types of the hit tables.

#include "mssbTypes.h"
#include "game/math/vectors.h"
#include "game/character_stats.h"

#define BATTER_MAX_CHARGE (1.f)
#define BATTER_MIN_CHARGE (0.f)

// g_Batter.missedBuntStatus: a bunt swing that missed the ball.
typedef enum _MISSED_BUNT_STATUS {
    MISSED_BUNT_STATUS_NONE,        // 0: no missed bunt
    MISSED_BUNT_STATUS_JUST_MISSED, // 1: set on the frame the bunt is missed, plays the missed-bunt animation
    MISSED_BUNT_STATUS_MISSED,      // 2: the bunt was missed on an earlier frame
} MISSED_BUNT_STATUS;

typedef struct _InMemBatterType {
    /*0x00*/ VecXZ batterPos;
    /*0x08*/ VecXYZ batPosition; // with x offset
    artificial_padding(0x08, 0x24, VecXYZ);
    /*0x24*/ VecXYZ hitContactPos;
    /*0x30*/ f32 contactTypeThresholds[4]; // contactQualityAbsolute bounds between the HIT_CONTACT_TYPEs, set at contact
    /*0x40*/ f32 contactQualityAbsolute;
    /*0x44*/ f32 contactQuality;
    /*0x48*/ f32 predictedPitchXWhenBallReachesBatter;
    /*0x4C*/ VecXYZ boxPosition; // position in the batter's box (stick-moved, not mirrored), clamped to BatterHitbox ranges
    /*0x58*/ f32 chargeUp;
    /*0x5C*/ f32 chargeDown;
    /*0x60*/ s16 rosterID;
    /*0x62*/ E(s16, CHAR_ID) charID;
    /*0x64*/ s16 charIDForScoutFlagMission;
    /*0x66*/ s16 framesSinceStartOfSwing;
    /*0x68*/ s16 frameSwung;
    /*0x6A*/ s16 framesBuntHeld;
    // min Frames Until Can Swing Again: [0]slap [1]charge/Star
    /*0x6C*/ s16 frameDelay[2];
    /*0x70*/ s16 frameFullyCharged;
    /*0x72*/ s16 frameChargeDownBegins;
    /*0x74*/ s16 chargeFrames;
    /*0x76*/ s16 _76; // set to 0 and never read
    /*0x78*/ u8 aiControlledInd;
    /*0x79*/ u8 aiLevel;
    /*0x7A*/ u8 easyBatting;
    /*0x7B*/ E(u8, BATTING_HAND) batterHand;
    /*0x7C*/ u8 hitPower_raw[2];
    /*0x7E*/ u8 contactSize_raw[2];
    /*0x80*/ u8 hitPower_capped[2];
    /*0x82*/ u8 contactSize_capped[2];
    /*0x84*/ u8 buntingContactSize;
    /*0x85*/ E(u8, TRAJ_PUSH_PULL) trajectoryPushPull;
    /*0x86*/ E(u8, TRAJ_HIGH_LOW) trajectoryHighLow;
    /*0x87*/ u8 captainStarHitPitch;
    /*0x88*/ E(u8, REGULAR_STAR_SWING) noncaptainStarSwing;
    /*0x89*/ E(u8, CHARACTER_CLASS) characterClass;
    /*0x8A*/ bool trimmedBat;
    /*0x8B*/ E(u8, BAT_CONTACT_TYPE) hitGeneralType;
    /*0x8C*/ u8 _8C;
    /*0x8D*/ u8 swingInd;
    /*0x8E*/ u8 isBunting;
    /*0x8F*/ E(u8, BUNT_STATUS) buntStatus;
    /*0x90*/ E(u8, MISSED_BUNT_STATUS) missedBuntStatus;
    /*0x91*/ u8 contactMadeInd;
    /*0x92*/ E(u8, HIT_CONTACT_TYPE) contactType;
    /*0x93*/ u8 hitByPitch;
    /*0x94*/ E(u8, PREDICTED_HIT_OUTCOME) predictedHitOutcome;
    /*0x95*/ u8 unused_checkSwingInd; // never set: a miss would not count as a swing, and a hit has half power
    /*0x96*/ u8 _96;
    /*0x97*/ u8 deadCenterContactInd; // perfect contact inside the narrower ContactPerfectThresholds band; picks its own contact word and sound
    /*0x98*/ u8 _98; // set to 0 and never read
    /*0x99*/ E(u8, DID_SWING_TYPE) missSwingOrBunt;
    /*0x9A*/ u8 noSwingAnimationInd;
    /*0x9B*/ u8 Stored_Frame_SwingContact_SinceMiss;
    /*0x9C*/ u8 _9C;
    /*0x9D*/ E(u8, CHARGE_SWING_STAGE) chargeStatus;
    /*0x9E*/ bool isFullyCharged;
    /*0x9F*/ u8 countUpUntilChargeEnables;
    /*0xA0*/ bool didChargedNonCaptainStarSwingConnect;
    /*0xA1*/ bool isStarSwing;
    /*0xA2*/ E(u8, CAPTAIN_STAR_TYPE) captainStarSwingActivated;
    /*0xA3*/ u8 lightFireballStunID;
    /*0xA4*/ u8 starSwing_starsHaveBeenSpent;
    /*0xA5*/ bool moonShotInd;
    /*0xA6*/ u8 beginningOfABAnimationOccuring;
    /*0xA7*/ u8 batterIsBeingCentredInd;
    /*0xA8*/ u8 invisibleBallForPeachDaisyStarHit;
    /*0xA9*/ E(u8, STICK_SIDEWAYS_INPUT) inputDirection;
    /*0xAA*/ u8 chemLinksOnBase;
    /*0xAB*/ u8 chemLinkedRunnersMask;
    /*0xAC*/ E(s8, HIT_TYPE) hitType;
    /*0xAD*/ E(u8, BALL_HITTABLE) ballHittableState;
    /*0xAE*/ u8 swungInHittableZoneInd; // the ball could be hit when the swing started, whether or not it was
    /*0xAF*/ E(u8, REGULAR_STAR_SWING) nonCaptainStarSwingActivated;
} InMemBatterType; // size: 0xb0

#define FRAME_COUNT_HIT_WINDOW 15

// 0 is slap, 1 is charge
/*
= {
    { // slap
        false, false, true, true, // frames 0-3
        true, true, true, true,   // frames 4-7
        true, true, true, false,  // frames 8-11
        false, false, false,      // frames 12-14
    },
    { // charge/star
        false, false, false, true, // frames 0-3
        true, true, true, true,    // frames 4-7
        true, true, false, false,  // frames 8-11
        false, false, false,       // frames 12-14
    },
};
*/

// indexed by trimmed bat
typedef struct _BatNearFarReach {
    f32 near, far;
} BatNearFarReach;

/*
= {
    // full-length bat
    { -0.85f, 0.15f },
    // trimmed bat
    { -0.35f, 0.35f },
}
*/

typedef struct _HitFloats {
    /*0x00*/ f32 minStarHitVelo;
    /*0x04*/ f32 DKStarAngleDelta;
    /*0x08*/ f32 DKStarHangtimePercentStart;
    /*0x0C*/ f32 DKStarHangtimePercentEnd;
    /*0x10*/ f32 eggVeloMaintainedOnBounce;
    /*0x14*/ f32 bulletStarEnergyMultiplier;
    /*0x18*/ f32 garlicSpreadLower;
    /*0x1C*/ f32 garlicSpreadUpper;
    /*0x20*/ f32 overChargeLerpBtwnSlapAndChargePower;
    /*0x24*/ f32 regularBoxSpeedMult;
    /*0x28*/ f32 centeringBoxSpeedMult;
    /*0x2C*/ f32 moonshotMult;
#if VERSION >= VERSION_EU
    /*0x30*/ f32 hitVelocityMult; // 1 at 60 Hz, 1.08 at 50 Hz
#endif
} HitFloats;

/*
 = {
    0.05f,  // minStarHitVelo
    0.008f, // DKStarAngleDelta
    0.25f,  // DKStarHangtimePercentStart
    0.95f,  // DKStarHangtimePercentEnd
    0.8f,   // eggVeloMaintainedOnBounce
    4.f,    // bulletStarEnergyMultiplier
    0.2f,   // garlicSpreadLower
    0.3f,   // garlicSpreadUpper
    0.5f,   // overChargeLerpBtwnSlapAndChargePower
    1.f,    // regularBoxSpeedMult
    3.f,    // centeringBoxSpeedMult
    1.5f    // moonshotMult
};
*/

typedef struct _HitShorts {
    /*0x00*/ s16 frameChargeDownEnds;
    /*0x02*/ s16 framesUntilChargeIsEnabled;
    /*0x04*/ s16 _04; // never read
    /*0x06*/ s16 framesOnGroundBeforeCheckingMinStarVelo;
    /*0x08*/ s16 fireballStunFrames;
    /*0x0A*/ s16 unused_alternateFireballStunFrames;
    /*0x0C*/ s16 NEggBounces;
    /*0x0E*/ s16 _0E; // never read
    /*0x10*/ s16 framesBeforeGroundWhenGarlicSplits;
    /*0x12*/ s16 framePeachHitDisappears;
    /*0x14*/ s16 frameDaisyHitDisappears;
    /*0x16*/ s16 framePeachHitReappears;
    /*0x18*/ s16 _18; // Daisy's, but never read: her ball reappears when the effect ends
    /*0x1A*/ s16 regularHitGamePause;
    /*0x1C*/ s16 captainStarHitGamePause;
    /*0x1E*/ s16 moonshotGamePause;
} HitShorts;

/*
= {
    180, // frameChargeDownEnds
    12,  // framesUntilChargeIsEnabled
    6,   // _04
    3,   // framesOnGroundBeforeCheckingMinStarVelo
    90,  // fireballStunFrames
    60,  // unused_alternateFireballStunFrames
    2,   // NEggBounces
    30,  // _0E
    120, // framesBeforeGroundWhenGarlicSplits
    1,   // framePeachHitDisappears
    1,   // frameDaisyHitDisappears
    160, // framePeachHitReappears
    160, // _18
    1,   // regularHitGamePause
    50,  // captainStarHitGamePause
    50   // moonshotGamePause
};
*/

typedef struct {
    u8  bottom, low, mid, high, top;
} trajZones;

// trajOptions_s.options. The code subtracts g_Batter.easyBatting to get the easy batting entry.
enum {
    /* 0 */ HIT_OPTION_POWER_PERCENT_EASY,
    /* 1 */ HIT_OPTION_POWER_PERCENT,
    /* 2 */ HIT_OPTION_TRAJECTORY_FLAGS_EASY,
    /* 3 */ HIT_OPTION_TRAJECTORY_FLAGS,
    /* 4 */ HIT_OPTION_COUNT,
};

// One row of hitTrajOptions, indexed by HIT_TYPE.
typedef struct {
    /*0x00*/ u32 options[HIT_OPTION_COUNT];
    /*0x10*/ u32 hudPopup; // 0 none, 1 and 2 show a contact pop-up on the scoreboard
} trajOptions_s;

#endif // !__GAME_BATTING_BATTER_TYPES_H_
