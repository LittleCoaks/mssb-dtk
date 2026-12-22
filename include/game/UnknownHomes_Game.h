#ifndef __UNKNOWN_HOMES_GAME_H_
#define __UNKNOWN_HOMES_GAME_H_

#include "mssbTypes.h"
#include "game/character_stats.h"   // TRAJ_PUSH_PULL, TRAJ_HIGH_LOW
#include "game/minigame/ccs_time_phase.h" // CCS_TIME_PHASE
#include "game/minigame/toy_field.h"       // TOY_FIELD_REEL_STATE, TOY_FIELD_REEL_HUD_STAGE
#include "game/match_setup/match_flow.h"   // REPLAY_PENDING_STATE
#include "game/match_setup/inning_phase.h" // INNING_PHASE
#include "Dolphin/pad.h"

/* Translation units that never call dolsqrtf2() can predefine SQRT2_LINKAGE
 * as `static` before including this header, so MWCC drops the unused
 * out-of-line copy (and its _half/_three local statics) instead of emitting
 * it at the head of the TU's .rodata. */
#ifndef SQRT2_LINKAGE
#define SQRT2_LINKAGE extern
#endif
#include "math.h"
#include "Dolphin/mtx.h"
#include "game/ball/collision_primitives.h"

#define SINF(x) ((f32)sin(x))
#define COSF(x) ((f32)cos(x))
#define ATAN2F(y, x) ((f32)atan2((y), (x)))
#define ABS(x) ((x) < 0 ? -(x) : (x))

#define BATTER_MAX_CHARGE (1.f)
#define BATTER_MIN_CHARGE (0.f)
#define MINIGAME_PLAYER_COUNT 4

#define VEC_ADD(dst, a, b)  \
(dst)->x = (a)->x + (b)->x; \
(dst)->y = (a)->y + (b)->y; \
(dst)->z = (a)->z + (b)->z

#define VEC_SUB(dst, a, b)  \
(dst)->x = (a)->x - (b)->x; \
(dst)->y = (a)->y - (b)->y; \
(dst)->z = (a)->z - (b)->z

#define VEC_SCALE(dst, src, scale) \
(dst)->x = (src)->x * (scale); \
(dst)->y = (src)->y * (scale); \
(dst)->z = (src)->z * (scale)

#define VEC_MULT(dst, a, b) \
(dst)->x = (a)->x * (b)->x; \
(dst)->y = (a)->y * (b)->y; \
(dst)->z = (a)->z * (b)->z

#define VEC_COPY(dst, src) \
(dst)->x = (src)->x; \
(dst)->y = (src)->y; \
(dst)->z = (src)->z

#define VEC_DISTANCE(a, b) \
dolsqrtf2(                 \
    SQ((a)->x - (b)->x) +  \
    SQ((a)->y - (b)->y) +  \
    SQ((a)->z - (b)->z))

#define VEC_DISTANCE_XZ(a, b) \
dolsqrtf2(                 \
    SQ((a)->x - (b)->x) +  \
    SQ((a)->z - (b)->z))
    
#define VEC_LENGTH(a) \
dolsqrtf2(                 \
    SQ((a)->x) +  \
    SQ((a)->y) +  \
    SQ((a)->z))

#define VEC_LENGTH_XZ(a) \
dolsqrtf2(                 \
    SQ((a)->x) +  \
    SQ((a)->z))

typedef struct _VecXZ {
    f32 x, z;
} VecXZ;

typedef struct _VecXYZ {
    f32 x, y, z;
} VecXYZ;

typedef struct _Orientationf {
    s16 yaw, pitch, roll;
} Orientationf;

// g_Batter.missedBuntStatus: a bunt swing that missed the ball.
typedef enum _MISSED_BUNT_STATUS {
    MISSED_BUNT_STATUS_NONE,        // 0: no missed bunt
    MISSED_BUNT_STATUS_JUST_MISSED, // 1: set on the frame the bunt is missed, plays the missed-bunt animation
    MISSED_BUNT_STATUS_MISSED,      // 2: the bunt was missed on an earlier frame
} MISSED_BUNT_STATUS;

// g_Ball.ballStoppingCode1ReallySlow2Stopped: how slowly the ball is moving on the ground.
typedef enum _BALL_STOPPING_CODE {
    BALL_STOPPING_CODE_MOVING,      // 0: not slow enough to count as stopped
    BALL_STOPPING_CODE_REALLY_SLOW, // 1: on the ground and speed 0.1 or less
    BALL_STOPPING_CODE_STOPPED,     // 2: on the ground and speed under 0.005, velocity zeroed
} BALL_STOPPING_CODE;

// g_HudEventQueue.hudPopupCode: which marker the scoreboard HUD shows at the ball, then clears.
typedef enum _HUD_POPUP_CODE {
    HUD_POPUP_CODE_NONE,                     // 0: no popup pending
    HUD_POPUP_CODE_PERFECT_PITCH,            // 1: perfect pitch
    HUD_POPUP_CODE_HIT_CONTACT,              // 2: hit contact, marker element 1 (from the trajectory table)
    HUD_POPUP_CODE_HIT_CONTACT_ALT, // 3: hit contact, marker element 2: set for the hit table's second kind, and when the stick cancels a high fly

    HUD_POPUP_CODE_BIG_PLAY,                 // 4: big play, set by fielding and baserunning
} HUD_POPUP_CODE;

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
    /*0xA0*/ bool didNonCaptainStarSwingConnect;
    /*0xA1*/ bool isStarSwing;
    /*0xA2*/ E(u8, CAPTAIN_STAR_TYPE) captainStarSwingActivated;
    /*0xA3*/ u8 lightFireballStunID;
    /*0xA4*/ u8 starSwing_starsHaveBeenSpent;
    /*0xA5*/ bool moonShotInd;
    /*0xA6*/ u8 beginningOfABAnimationOccuring;
    /*0xA7*/ u8 batterIsBeingCentredInd;
    /*0xA8*/ u8 invisibleBallForPeachStarHit;
    /*0xA9*/ E(u8, STICK_SIDEWAYS_INPUT) inputDirection;
    /*0xAA*/ u8 chemLinksOnBase;
    /*0xAB*/ u8 runnersOnBase;
    /*0xAC*/ E(s8, HIT_TYPE) hitType;
    /*0xAD*/ E(u8, BALL_HITTABLE) isBallInHittableZone;
    /*0xAE*/ u8 swungInHittableZoneInd; // the ball could be hit when the swing started, whether or not it was
    /*0xAF*/ E(u8, REGULAR_STAR_SWING) nonCaptainStarSwingActivated;
} InMemBatterType; // size: 0xb0

#include "game/baserunning/runner_types.h"

typedef struct _CoordAndDist {
    VecXYZ pos;
    f32 dist;
} CoordAndDist;

typedef struct {
    /*0x000*/ VecXYZ startOfWallJumpChecksMaybe[33];
    artificial_padding(0, 0x198, VecXYZ[33]);
    /*0x198*/ VecXYZ velocity;
    /*0x1A4*/ VecXYZ acceleration;
    /*0x1B0*/ f32 gravity; // 0.00275f
    /*0x1B4*/ f32 threeFrameLookback[2];
    /*0x1BC*/ f32 twoFrameLookback[2];
    /*0x1C4*/ f32 throwYAtSelectedFuturePoint;
    /*0x1C8*/ VecXZ ballLandingSpotOrHeldSpot;
    /*0x1D0*/ f32 hitLandingSpotDistFromHome;
    /*0x1D4*/ CoordAndDist futureCoordsAndDist[360];
} BallPathState;

typedef struct _matchShorts {
    /*0x00*/ s16 always0_pickupDelayFrames; // would keep fielders off a loose ball for its first 20 to 30 frames, but nothing starts it
    /*0x02*/ s16 ballAndFielderOnBaseFrames;
    /*0x04*/ s16 ballOverWallFrames;
    /*0x06*/ Orientationf ballSpinAngle;
    /*0x0C*/ s16 _0C;
    /*0x0E*/ s16 framesSinceFoulCalled;
    /*0x10*/ s16 unused_framesHeldBeforeThrow;
    /*0x12*/ s16 framesOnGround;
    /*0x14*/ s16 bananaHitStartFrame;
    /*0x16*/ s16 bananaHitEndFrame;
    /*0x18*/ s16 garlicHitFramesUntilHitGroundForSplit;
    /*0x1A*/ s16 garlicHitFramesSinceSplit;
    /*0x1C*/ s16 framesInsidePlant;
} matchShorts;

typedef enum{
    /* 0x0*/ BALL_STATE_HIT,
    /* 0x1*/ BALL_STATE_HELD,
    /* 0x2*/ BALL_STATE_THROWN,
    /* 0x3*/ BALL_STATE_LOOSE,
} BallStateE;

// g_Ball.looseThrowState
typedef enum _LOOSE_THROW_STATE {
    /* 0 */ LOOSE_THROW_STATE_NONE,
    /* 1 */ LOOSE_THROW_STATE_PASSED_TARGET,
    /* 2 */ LOOSE_THROW_STATE_SHORT_OF_TARGET,
} LOOSE_THROW_STATE;

// g_Ball.howFoulTheBallWillBe: how far the landing spot is past the nearer foul line.
typedef enum _HOW_FOUL_BALL {
    HOW_FOUL_BALL_NOT_FOUL,      // 0: inside the line, or a home run
    HOW_FOUL_BALL_SLIGHTLY,      // 1: foul by a little
    HOW_FOUL_BALL_CLEARLY,       // 2: foul by more
    HOW_FOUL_BALL_FAR,           // 3: foul by a lot; the infield fly rule is not checked
} HOW_FOUL_BALL;

// g_Ball.wallClearanceLevel: how far past the wall the hit would land.
typedef enum _WALL_CLEARANCE_LEVEL {
    WALL_CLEARANCE_NONE,         // 0: no wall in the way, or the ball lands short of it
    WALL_CLEARANCE_BARELY,       // 1: lands just past the wall
    WALL_CLEARANCE_CLEARS,       // 2: lands well past the wall
    WALL_CLEARANCE_FAR,          // 3: lands far past the wall, high, and on the centre side
} WALL_CLEARANCE_LEVEL;

// g_Ball.homeRunClassification: how deep the predicted landing spot is, set when the hit is in the home run direction.
typedef enum _HOME_RUN_CLASSIFICATION {
    HOME_RUN_CLASSIFICATION_NONE,       // 0: not a home run candidate
    HOME_RUN_CLASSIFICATION_LONG_HOME_RUN,       // 1: a long home run (replay reason; trajectory situations 1 to 4 in ball_trajectory.c)
    HOME_RUN_CLASSIFICATION_HOME_RUN,   // 2: a home run
    HOME_RUN_CLASSIFICATION_DEEP_FLY,   // 3: a deep fly ball, short of the home run distance
} HOME_RUN_CLASSIFICATION;

// g_Ball.bobbleLocation_1fair_2foul: where the ball was when the first fielder handled it.
typedef enum _BOBBLE_LOCATION {
    BOBBLE_LOCATION_NONE,        // 0: no fielder has handled the ball yet
    BOBBLE_LOCATION_FAIR,        // 1: the ball was on fair ground
    BOBBLE_LOCATION_FOUL,        // 2: the ball was on foul ground
} BOBBLE_LOCATION;

typedef struct _InMemBallType {
    /*0x0000*/ VecXYZ ballPosition;
    /*0x000C*/ VecXYZ offsetWhilePickedUpHistory[4];
    /*0x003C*/ VecXYZ pastCoordinates[27];
    /*0x0180*/ BallPathState physicsSubstruct;
    /*0x19D4*/ f32 maxYOfHit;
    /*0x19D8*/ VecXZ ballWillHitWallPos;
    /*0x19E0*/ f32 wallAndBallIntersectionDistFromHome;
    /*0x19E4*/ f32 hitWallNormalX;
    /*0x19E8*/ f32 hitWallNormalZ;
    /*0x19EC*/ VecXYZ throwDestination;
    /*0x19F8*/ VecXZ throwTarget;
    /*0x1A00*/ f32 ballDistanceFromHome;
    /*0x1A04*/ f32 ballDistanceFromBase[NUM_BASES];
    /*0x1A14*/ f32 ballVelocity;
    /*0x1A18*/ VecXZ ballVelocityPercent;
    /*0x1A20*/ f32 ballHitGrroundDistanceFromHome;
    /*0x1A24*/ f32 distLandingSpotToMound;
    /*0x1A28*/ f32 groundYForBounces;
    /*0x1A2C*/ VecXZ landingSpotLocation;
    /*0x1A34*/ VecXZ throwStartingLocation;
    /*0x1A3C*/ VecXYZ deadballLastLoc;
    /*0x1A48*/ f32 hitHeightAt33m; // height of the estimated path when it is first more than 33 m from home
    /*0x1A4C*/ f32 throwDistance;
    /*0x1A50*/ VecXZ ballPickedUpCaught;
    /*0x1A58*/ f32 ballEnergy;
    /*0x1A5C*/ f32 hittingAddedGravityFactor;
    /*0x1A60*/ VecXZ savedVelocity;
    /*0x1A68*/ VecXYZ warioStarHitCoords[15];
    /*0x1B1C*/ VecXZ peachDaisyStarHitFielderLoc;
    /*0x1B24*/ VecXZ unused_garlicHitRelated;
    /*0x1B2C*/ VecXYZ diveCatchLocationOffset;
    /*0x1B38*/ VecXYZ fielderActionCatchCoords;
    /*0x1B44*/ s32 collisionCode;
    /*0x1B48*/ E(s32, BALL_COLLISION_TYPE) prevCollisionCode;
    /*0x1B4C*/ s32 StaticRandomInt1;    // 0x80892684: match RNG state (ProjectRio-ASM's rollback test snapshots 0x20 bytes from here)
    /*0x1B50*/ s32 StaticRandomInt2;
    /*0x1B54*/ u32 StaticRandomInt1_prePitch;
    /*0x1B58*/ s16 airResistance; // 40
    /*0x1B5A*/ s16 _1B58;
    /*0x1B5C*/ s16 frameBallWillHitWall; // unused
    /*0x1B5E*/ s16 hangtimeOfHit;
    /*0x1B60*/ s16 framesUntilBallHitsGround;
    /*0x1B62*/ s16 framesUntilThrowReachesDest;
    /*0x1B64*/ s16 totalFramesAtPlay;
    /*0x1B66*/ s16 framesSinceHit; // +100 For Pickoff
    /*0x1B68*/ s16 pitchHangtimeCounter;
    /*0x1B6A*/ s16 postPitchResultCounter;
    /*0x1B6C*/ s16 framesSinceThrowStarted;
    /*0x1B6E*/ s16 timeSinceBallPickedUp;
    /*0x1B70*/ s16 framesSincePickOff;
    /*0x1B72*/ s16 framesSinceBallHitGroundOrWasCaught;
    /*0x1B74*/ s16 framesSinceLastBounce;
    /*0x1B76*/ s16 framesSinceBallHitWall;
    /*0x1B78*/ s16 fielderWBallIndex;
    /*0x1B7A*/ E(s16, BALL_RESULT_TYPE) AtBat_ContactResult;
    /*0x1B7C*/ E(s16, FIELDED_TERRITORY) fieldedTerritory;
    /*0x1B7E*/ s16 fielderAboutToGetBall_hasBall;
    /*0x1B80*/ sAng ballAngleFromHome;
    /*0x1B82*/ sAng ballTravelAngle;
    /*0x1B84*/ s16 landingSpotAngle;
    /*0x1B86*/ s16 baseBallAndFielderAreOn;
    /*0x1B88*/ s16 unused_always_neg1; // -1
    /*0x1B8A*/ s16 fielderBeingThrownTo;
    /*0x1B8C*/ s16 wallBounceFrames; // 3 when the ball bounces off a wall, then counts down
    /*0x1B8E*/ s16 fielderWithBallIndexStored;
    /*0x1B90*/ s16 fielderWithBallIndexStored2;
    /*0x1B92*/ s16 fielderWhoGotFirstOut; // of the play
    /*0x1B94*/ s16 throwingFielder;
    /*0x1B96*/ s16 wallHitCount; // times the ball hit a wall; 2 or more is a ground rule double
    /*0x1B98*/ s16 unused_frameHitGetsAboveY_1_3; // unused_frameHitGetsAboveY=1.3
    /*0x1B9A*/ s16 Hit_VerticalAngle;
    /*0x1B9C*/ sAng Hit_HorizontalAngle;
    /*0x1B9E*/ s16 Hit_HorizontalPower; // bODBasePoints
    /*0x1BA0*/ matchShorts matchFramesAndBallAngle;
    /*0x1BBE*/ E(u8, BALL_ZONE) ballZoneAwayFromHome;
    /*0x1BBF*/ E(u8, BALL_ZONE) landingSpotZoneAwayFromHome;
    /*0x1BC0*/ u8 always1_ballWillHitWallInd; // seeminglyAlways1_ballCollideWallRelated;
    /*0x1BC1*/ E(u8, WALL_CLEARANCE_LEVEL) wallClearanceLevel; // how far past the wall the hit would land: 0 short of it, 1, 2, 3 well over
    /*0x1BC2*/ u8 thrownBallHasHitGround;
    /*0x1BC3*/ E(u8, HIT_TRAJECTORY) hitTrajectory;
    /*0x1BC4*/ E(u8, HIT_PLAY_TYPE) hitPlayType;
    /*0x1BC5*/ E(u8, HIT_SPEED_CLASS) hitSpeedClass;
    /*0x1BC6*/ u8 ballInitialHitDoneInd;
    /*0x1BC7*/ E(u8, HOW_FOUL_BALL) howFoulTheBallWillBe;
    /*0x1BC8*/ u8 unused_fairFoulOverride; // would force the call: 1 foul, 2 fair
    /*0x1BC9*/ E(u8, BallStateE) ballState;
    /*0x1BCA*/ u8 ballIsLooseInd_unused;
    /*0x1BCB*/ u8 IsAntichemistryThrow;
    /*0x1BCC*/ u8 hitWallInd;
    /*0x1BCD*/ E(u8, HOME_RUN_CLASSIFICATION) homeRunClassification;
    /*0x1BCE*/ u8 lineDriveThroughPitcherInd;
    /*0x1BCF*/ u8 buntInd;
    /*0x1BD0*/ u8 groundRuleDoubleInd; // the ball has hit a wall twice or left the field; it stops moving
    /*0x1BD1*/ E(u8, DEAD_BALL_REASON) deadBallReason;
    /*0x1BD2*/ u8 deadBallRBIsAddedInd;
    /*0x1BD3*/ u8 foulBuntStrikeoutInd; // bunted foul for the third strike
    /*0x1BD4*/ u8 ballOnMoundInd;
    /*0x1BD5*/ u8 throwHasLastedEstimatedNOfFrames;
    /*0x1BD6*/ u8 framesOnGroundUntilPickedUp;
    /*0x1BD7*/ u8 numberOfThrowsDuringPlay;
    /*0x1BD8*/ u8 numFieldersWhoHandledBallDuringPlay;
    /*0x1BD9*/ u8 numThrowsDuringPlay;
    /*0x1BDA*/ E(u8, BOBBLE_LOCATION) bobbleLocation_1fair_2foul;
    /*0x1BDB*/ u8 _1BDB;
    /*0x1BDC*/ u8 homeRunInd;
    /*0x1BDD*/ s8 ballZoneWhenCaught;
    /*0x1BDE*/ E(u8, BALL_STOPPING_CODE) ballStoppingCode1ReallySlow2Stopped;
    /*0x1BDF*/ u8 unused_fieldersHoldStillCode; // 1-4 would keep every fielder still
    /*0x1BE0*/ u8 throwTimeEstimatesCompleteInd;
    /*0x1BE1*/ E(u8, LOOSE_THROW_STATE) looseThrowState;
    /*0x1BE2*/ u8 ballZoneFromHomeAtStartOfThrow;
    /*0x1BE3*/ u8 looseBall_5FrameCountdown;
    /*0x1BE4*/ u8 ballIsRollingIndicator;
    /*0x1BE5*/ u8 inAirOrBefore2ndBounceOrLowBallEnergy;
    /*0x1BE6*/ u8 hardHitIndicator;
    /*0x1BE7*/ u8 currentStarSwing;
    /*0x1BE8*/ u8 currentStarSwing2;
    /*0x1BE9*/ u8 directionOfBananaHit;
    /*0x1BEA*/ u8 knockoutProcessedFlag;
    /*0x1BEB*/ u8 warioWaluGarlicIsActive;
    /*0x1BEC*/ u8 warioWaluStarHitDirection;
    /*0x1BED*/ u8 autoFielderAvoidDropSpotForPeachesStarHit;
    /*0x1BEE*/ u8 bODQualifyingHitInd;
    /*0x1BEF*/ u8 fielderActionOccuring;
    /*0x1BF0*/ u8 catchAnimationTotalFrames;
    /*0x1BF1*/ u8 hitStadiumObjectInd; // the ball hit a stadium hazard this play
    /*0x1BF2*/ u8 hitNoteBlockInd;
    /*0x1BF3*/ u8 pauseBallMovementWhenInPlant;
    /*0x1BF4*/ u8 ballCughtByPlantInd;
    /*0x1BF5*/ u8 frameCountdownAfterLeavingPlant;
} InMemBallType; // size: 0x1BF8

typedef enum {
    /* 0x0 */ PITCHER_ACTION_STATE_NONE,
    /* 0x0 */ PITCHER_ACTION_STATE_TRANSITION = PITCHER_ACTION_STATE_NONE,
    /* 0x1 */ PITCHER_ACTION_STATE_PRE_PITCH,
    /* 0x2 */ PITCHER_ACTION_STATE_WINDUP,
    /* 0x3 */ PITCHER_ACTION_STATE_IN_AIR,
    /* 0x4 */ PITCHER_ACTION_STATE_NO_CONTACT,
    /* 0x5 */ PITCHER_ACTION_STATE_HIT,
    /* 0x6 */ PITCHER_ACTION_STATE_POST_HIT,
    /* 0x7 */ PITCHER_ACTION_STATE_HIT_BY_PITCH,
} PITCHER_ACTION_STATE;

// g_Pitcher.TypeOfPitch
typedef enum _PITCH_TYPE {
    /* 0x00 */ PITCH_TYPE_CURVE,
    /* 0x01 */ PITCH_TYPE_CHARGE,
    /* 0x02 */ PITCH_TYPE_CHANGE_UP,
    /* 0xFF */ PITCH_TYPE_NONE = 0xFF, // no pitch yet
} PITCH_TYPE;

// g_Pitcher.ChargePitchType
typedef enum _CHARGE_PITCH_TYPE {
    /* 0 */ CHARGE_PITCH_TYPE_NONE,
    /* 1 */ CHARGE_PITCH_TYPE_CHARGING, // still 1 at the release if A was never let go
    /* 2 */ CHARGE_PITCH_TYPE_SLIDER,
    /* 3 */ CHARGE_PITCH_TYPE_PERFECT,
} CHARGE_PITCH_TYPE;

typedef enum _STRIKE_CHECK_PLANE {
    STRIKE_CHECK_ENTRY,
    STRIKE_CHECK_EXIT,
    STRIKE_CHECK_PLANE_COUNT,
} STRIKE_CHECK_PLANE;

// g_Pitcher.bulletPitchStageCode: stage of a bullet (Bowser) star pitch.
typedef enum _BULLET_PITCH_STAGE {
    BULLET_PITCH_STAGE_BEFORE_LOOP = 0,  // not yet looping
    BULLET_PITCH_STAGE_LOOPING = 1,      // looping in the air
    BULLET_PITCH_STAGE_LOOP_DONE = 2,    // loop finished
} BULLET_PITCH_STAGE;

// g_Pitcher.warioWaluStarAnimationStage: where a Wario or Waluigi star pitch is in its side-to-side swerve.
typedef enum _WARIO_WALUIGI_PITCH_STAGE {
    WARIO_WALUIGI_PITCH_STAGE_NONE,              // 0: no swerve yet, or reset for the next pitch
    WARIO_WALUIGI_PITCH_STAGE_SWERVING,          // 1: swerving; the ball model is drawn offset by the swerve
    WARIO_WALUIGI_PITCH_STAGE_LATE_SWERVE,       // 2: z is below entry 2 of the offset table; not drawn offset
} WARIO_WALUIGI_PITCH_STAGE;

// g_Pitcher.pickOffLoc: the base (BASE_FIRST to BASE_THIRD) of a pickoff throw, or one of these.
typedef enum _PICKOFF_TARGET {
    PICKOFF_TARGET_NONE = -1,            // no pickoff is set
    PICKOFF_TARGET_NO_THROW = 4,         // a pickoff move with no throw
    PICKOFF_TARGET_STEAL = 5,            // a steal, not a pickoff
} PICKOFF_TARGET;

typedef struct _InMemPitcherType {
    /*0x000*/ VecXYZ ballCurrentPosition;
    /*0x00C*/ VecXYZ ballLastPosition;
    /*0x018*/ VecXYZ ballVelocity;
    /*0x024*/ VecXYZ pitchTarget; // where the ball is aimed: strike zone, or the next egg bounce
    /*0x030*/ VecXYZ hitEstimateStartPos; // start of the hit estimate made at contact; nothing sets it, so (0, 0, 0)
    /*0x03C*/ f32 _3C[6];
    /*0x054*/ VecXZ estimatedEndingPos;
    /*0x05C*/ f32 pitchCurveAccelX;
    /*0x060*/ f32 pitchCurveAccelY; // always 0
    /*0x064*/ f32 pitchCurveAccelRampX; // added to pitchCurveAccelX every frame
    /*0x068*/ f32 pitchCurveAccelRampY; // always 0
    /*0x06C*/ VecXZ pitcherCoord;
    /*0x074*/ VecXZ centerOfStrikeZone;
    /*0x07C*/ f32 strikeZoneLeft;
    /*0x080*/ f32 strikeZoneRight;
    /*0x084*/ f32 strikeCheckZ[STRIKE_CHECK_PLANE_COUNT];
    /*0x08C*/ VecXZ pitcher;
    /*0x094*/ VecXYZ pitchRelease;
    /*0x0A0*/ f32 pitchLinearInterpolateX;
    /*0x0A4*/ f32 pitchLinearInterpolateY;
    /*0x0A8*/ f32 frontOfPlateZ2;
    /*0x0AC*/ f32 pitchSpeedScaler;
    /*0x0B0*/ f32 pitchZ_whenAirResistanceStarts;
    /*0x0B4*/ f32 airResistance_veloAdj;
    /*0x0B8*/ f32 moundZ; // 18.44
    /*0x0BC*/ f32 decelerationFactor;
    /*0x0C0*/ f32 verticalOffsetParabolaMidpoint;
    /*0x0C4*/ f32 verticalGlobalParabolicVelo;
    /*0x0C8*/ f32 pitchY_parabolicAdjustment;
    /*0x0CC*/ f32 horizontalOffsetParabolaMidpoint;
    /*0x0D0*/ f32 horizontalGlobalParabolicVelo;
    /*0x0D4*/ f32 pitchX_parabolicAdjustment;
    /*0x0D8*/ f32 pitchXAtBatterNoCurve; // x where the pitch crosses the batter's z if it stops curving now
    /*0x0DC*/ f32 pitchXAtBatterWithCurve; // the same with the current curve kept on
    /*0x0E0*/ f32 pitchChargeUp;
    /*0x0E4*/ f32 pitchChargeUpAnimationProportion;
    /*0x0E8*/ VecXYZ starPitchPositionAdjustment;
    /*0x0F4*/ VecXYZ _F4;
    /*0x100*/ f32 bulletPitchLoopAngleRadians;
    /*0x104*/ f32 _104;
    /*0x108*/ f32 eggBallBounceZLoc;
    /*0x10C*/ f32 _10C[3];
    /*0x118*/ s16 rosterID;
    /*0x11A*/ E(s16, CHAR_ID) charID;
    /*0x11C*/ s16 charIDForScoutFlagMission;
    /*0x11E*/ s16 pitchTotalTimeCounter;
    /*0x120*/ s16 currentStateFrameCounter;
    /*0x122*/ s16 frameWhenUnhittable;
    /*0x124*/ s16 _122;
    /*0x126*/ s16 windupCountdownUntilBallReleased;
    /*0x128*/ s16 chargePitchWindupFrames;
    /*0x12A*/ s16 curvePitchWindupFrames;
    /*0x12C*/ s16 _12C;
    /*0x12E*/ E(s16, PICKOFF_TARGET) pickOffLoc; // 4noThrow/5Steal;
    /*0x130*/ s16 framesSinceAtBatEnded;
    /*0x132*/ s16 framesUntilBallReachesBatterZ;
    /*0x134*/ s16 framesUntilPitchGetsToBatter;
    /*0x136*/ s16 pitchChargeFrames;
    /*0x138*/ s16 framesSinceFirstEggBounce;
    /*0x13A*/ s16 ballBouncePeakZ;
    /*0x13C*/ s16 warioWaluStarHasPlayedSound;
    /*0x13E*/ E(u8, PITCHER_ACTION_STATE) pitcherActionState;
    /*0x13F*/ u8 AIInd;
    /*0x140*/ u8 aiLevel;
    /*0x141*/ u8 handedness;
    /*0x142*/ u8 curveBallSpeed;
    /*0x143*/ u8 fastBallSpeed;
    /*0x144*/ u8 cursedBallStat;
    /*0x145*/ u8 curveControlStat;
    /*0x146*/ u8 curveStat;
    /*0x147*/ E(u8, CAPTAIN_STAR_TYPE) captainStarPitch;
    /*0x148*/ u8 nonCaptainStarPitch;
    /*0x149*/ E(u8, CHARACTER_CLASS) charClass;
    /*0x14A*/ u8 pitchSpeed;
    /*0x14B*/ u8 calced_cursedBall;
    /*0x14C*/ u8 calced_curveControl;
    /*0x14D*/ u8 calced_curve;
    /*0x14E*/ E(u8, AT_BAT_END) strikeOutOrWalk;
    /*0x14F*/ u8 strikeZoneProcessNumber;
    /*0x150*/ u8 specialPitchTypeCode;
    /*0x151*/ u8 frameBallCanStartBeingControlled; // first frame past pitchZ_whenAirResistanceStarts
    /*0x152*/ u8 pitchInAirInd;
    /*0x153*/ u8 cancelParabolicAdjustmentInd;
    /*0x154*/ u8 pitchDidntResultInLiveBallInd;
    /*0x155*/ u8 framesUntilUnhittable;
    /*0x156*/ u8 calledStrikeInd;
    /*0x157*/ u8 strikeInd;
    /*0x158*/ u8 pitchCalledInd; // the pitch has had its call (ball, strike, hit batter); minigames set it without one
    /*0x159*/ u8 nPitchesThisAB;
    /*0x15A*/ u8 nPickoffAttempts;
    /*0x15B*/ u8 _15B;
    /*0x15C*/ u8 _15C;
    /*0x15D*/ u8 _15D;
    /*0x15E*/ u8 pitchDeliveryAnimationPlaying;
    /*0x15F*/ E(u8, CHARGE_PITCH_TYPE) ChargePitchType;
    /*0x160*/ u8 framesAHeldForChargePitches;
    /*0x161*/ E(u8, PITCH_TYPE) TypeOfPitch;
    /*0x162*/ u8 ballHaloTrainInd_unused;
    /*0x163*/ u8 overChargeInd;
    /*0x164*/ u8 starPitchInd;
    /*0x165*/ E(u8, CAPTAIN_STAR_TYPE) starPitchType;
    /*0x166*/ E(u8, WARIO_WALUIGI_PITCH_STAGE) warioWaluStarAnimationStage;
    /*0x167*/ u8 warioWaluStarPitchRightLeft;
    /*0x168*/ u8 peachDaisyStarAnimationOn;
    /*0x169*/ u8 peachDaisyAnimationHappened;
    /*0x16A*/ u8 anyCurveInput;
    /*0x16B*/ E(u8, BULLET_PITCH_STAGE) bulletPitchStageCode;
    /*0x16C*/ u8 bulletPitchFrameCounter;
    /*0x16D*/ u8 bulletPitchLoopFrames;
    /*0x16E*/ u8 bulletPitchLoopStartingFrame;
    /*0x16F*/ u8 _16F;
    /*0x170*/ u8 _170;
    /*0x171*/ u8 eggBallBounceNumber;
    /*0x172*/ u8 pitcherOffCenter;
    /*0x173*/ u8 playStartOfGameAnimation;
    /*0x174*/ u8 nonCaptainStarPitchTriggeredType;
    /*0x175*/ u8 walkedInRunInd;
    /*0x176*/ u8 unused_pitcherIsFielder;
} InMemPitcherType;                       // size: 0x178

extern f32 charSizeMultipliers[NUM_CHOOSABLE_CHARACTERS][2];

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
    /*0x30*/ f32 _30; // 1 at 60 Hz, 1.08 at 50 Hz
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
    /*0x0E*/ s16 _0C; // never read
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
    30,  // _0C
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

typedef enum {
    INPUT_BUTTON_LEFT = PAD_BUTTON_LEFT,
    INPUT_BUTTON_RIGHT = PAD_BUTTON_RIGHT,
    INPUT_BUTTON_DOWN = PAD_BUTTON_DOWN,
    INPUT_BUTTON_UP = PAD_BUTTON_UP,
    INPUT_TRIGGER_Z = PAD_TRIGGER_Z,
    INPUT_TRIGGER_R = PAD_TRIGGER_R,
    INPUT_TRIGGER_L = PAD_TRIGGER_L,
    INPUT_BUTTON_A = PAD_BUTTON_A,
    INPUT_BUTTON_B = PAD_BUTTON_B,
    INPUT_BUTTON_X = PAD_BUTTON_X,
    INPUT_BUTTON_Y = PAD_BUTTON_Y,
    INPUT_BUTTON_MENU = PAD_BUTTON_MENU,
    INPUT_BUTTON_START = PAD_BUTTON_START,
} INPUT_BUTTON;

typedef struct _InputStruct {
    /*0x00*/ sAng controlStickAngle;
    /*0x02*/ s16 controlStickMagnitude;
    /*0x04*/ E(u16, INPUT_BUTTON) buttonInput;
    /*0x06*/ E(u16, INPUT_BUTTON) newButtonInput; // pressed this frame
    /*0x08*/ u16 repeatButtonInput;
    /*0x0A*/ s8 right_left;
    /*0x0B*/ s8 up_down;
    /*0x0C*/ u8 rightTriggerDistance;
    /*0x0D*/ u8 leftTriggerDistance;
    /*0x0E*/ u8 _0E;
    /*0x0F*/ u8 _0F; // padding
} InputStruct;        // size: 0x10

typedef enum _PRACTICE_TYPE {
    PRACTICE_TYPE_PITCHING,
    PRACTICE_TYPE_BATTING,
    PRACTICE_TYPE_FIELDING,
    PRACTICE_TYPE_BASERUNNING,
    PRACTICE_TYPE_FREEPLAY
} PRACTICE_TYPE;

// practiceLevel: 0 to 3 are the guided levels of the selected practice type, and 4 to 7 are the free play modes.
typedef enum _PRACTICE_LEVEL {
    PRACTICE_LEVEL_LAST_GUIDED = 3,
    PRACTICE_LEVEL_FREE_BATTING = 4,
    PRACTICE_LEVEL_FREE_PITCHING = 5,
    PRACTICE_LEVEL_FREE_BAT_AND_RUNNING = 6,
    PRACTICE_LEVEL_FREE_FIELDING = 7
} PRACTICE_LEVEL;

// Guided levels of fielding practice, named by what counts toward the goal.
typedef enum _FIELDING_PRACTICE_LEVEL {
    FIELDING_PRACTICE_LEVEL_THROW,
    FIELDING_PRACTICE_LEVEL_GET_OUT,
    FIELDING_PRACTICE_LEVEL_SPRINT,
    FIELDING_PRACTICE_LEVEL_DIVE
} FIELDING_PRACTICE_LEVEL;

typedef enum _PRACTICE_MENU_SCREEN {
    PRACTICE_MENU_SCREEN_TYPE_SELECT,
    PRACTICE_MENU_SCREEN_PITCHING,
    PRACTICE_MENU_SCREEN_BATTING,
    PRACTICE_MENU_SCREEN_FIELDING,
    PRACTICE_MENU_SCREEN_BASERUNNING,
    PRACTICE_MENU_SCREEN_FREEPLAY,
    PRACTICE_MENU_SCREEN_CHARACTER_SELECT
} PRACTICE_MENU_SCREEN;

typedef enum _PRACTICE_STATE {
    PRACTICE_STATE_0,
    PRACTICE_STATE_1,
    PRACTICE_STATE_2,
    PRACTICE_STATE_3,
    PRACTICE_STATE_4,
    PRACTICE_STATE_5,
    PRACTICE_STATE_6,
    PRACTICE_STATE_7,
    PRACTICE_STATE_8
    /*
        0_switchToTopMenu4/switchToSubMenu+loadfield,goTo1/newAB?=0,
        1_/checkSomething,delay,goTo2=1,
        2_changeScene,goTo3/subMenuControl=2,
        3_delay30Frames,goTo4/switchToField,goTo4=3,
        4_mainMenuControl/loadPracticeOnField=4,
        5_checkSomething,goTo6/returnToTopMenu,goTo6=5,
        6_setPracticeConsts,goTo0/returnToTopMenu2,goTo7=6,
        7_exitToMenuQuestion/returnToTopMenu3,goTo0=7,
        8_exitToMainMenu=8
    */
} PRACTICE_STATE;

typedef enum _TUTORIAL_STATE {
    TUTORIAL_STATE_LOADING,
    TUTORIAL_STATE_DEMONSTRATION,
    TUTORIAL_STATE_HANDING_OVER,
    TUTORIAL_STATE_PLAYER_CONTROL,
} TUTORIAL_STATE;

typedef struct _PracticeStruct {
    /*0x000*/ InputStruct inputs[2];
    /*0x020*/ void* commandList; // s16 script for the current level
    /*0x024*/ int playerPort;
    artificial_padding(0x24, 0x140, int);
    /*0x140*/ u16 totalFrames;
    /*0x142*/ u16 framesInCurrTransitionState;
    /*0x144*/ u16 framesSincePracticeMenuDefaultTransition;
    /*0x146*/ u16 practiceMenu_framesOnCurrMenuScreen;
    /*0x148*/ u16 frames_sinceMovedToFromMenu;
    /*0x14A*/ frame_t _14A;
    /*0x14C*/ frame_t frames_sinceTimeCalled;
    /*0x14E*/ frame_t frames_onPauseScreen;
    /*0x150*/ frame_t frames_onPauseScreen2; // used For Allowing Cursor To Move
    /*0x152*/ frame_t frames_sincePlayStart; // counts to 60 (fieldingPractice_frameThresholds[0]) then the hit variables are set
    /*0x154*/ frame_t _154;
    /*0x156*/ frame_t _156;
    /*0x158*/ frame_t _158;
    /*0x15A*/ frame_t loadedVoiceCharID1;
    /*0x15C*/ frame_t loadedVoiceCharID2;
    /*0x15E*/ frame_t voiceCharIDToLoad1;
    /*0x160*/ frame_t voiceCharIDToLoad2;
    /*0x162*/ frame_t framesOnAllInstructions;
    /*0x164*/ frame_t _164;
    /*0x166*/ frame_t framesOnCurrInstruction;
    /*0x168*/ frame_t laukituTextChannelIndex;
    /*0x16A*/ frame_t lakituTextIndex;
    /*0x16C*/ frame_t lakituTextIndex_stored;
    /*0x16E*/ frame_t diagramTextChannelIndex;
    /*0x170*/ frame_t diagramTitleTextIndex;
    /*0x172*/ frame_t diagramTitleTextIndex_stored;
    /*0x174*/ frame_t cpuCommandDuration;
    /*0x176*/ frame_t scriptPauseFrames; // script opcode 2: frames left with the game frozen
    /*0x178*/ u16 cpu_heldButtons[TEAMS_PER_GAME]; // per team: buttons the script is holding
    /*0x17C*/ frame_t cpu_inputDuration[TEAMS_PER_GAME]; // per team: frames left to hold
    /*0x180*/ frame_t practice_hitHorizontalPower;
    /*0x182*/ frame_t practice_hitVerticalAngle;
    /*0x184*/ frame_t practice_hitHorizontalAngle;
    /*0x186*/ frame_t frames_sincePracticeCompleted; // counts once the goal is reached; the completion menu opens at 150
    /*0x188*/ frame_t frames_onGuidedMessage;
    /*0x18A*/ s16 unused_playCounts[4];
    /*0x192*/ u8 playerPortByte; // byte copy of playerPort (controller port)
    /*0x193*/ E(u8, PRACTICE_TYPE) selectedPracticeType;
    /*0x194*/ u8 practiceLevel; // PRACTICE_LEVEL, or the guided level of selectedPracticeType
    /*0x195*/ E(u8, PRACTICE_STATE) practiceState;
    /*0x196*/ E(u8, TUTORIAL_STATE) tutorialState;
    /*0x197*/ u8 _197;
    /*0x198*/ E(u8, PRACTICE_MENU_SCREEN) practiceMenuScreen;
    /*0x199*/ E(u8, PRACTICE_TYPE) practiceTypeCursor; // highlighted entry on the type-select screen
    /*0x19A*/ u8 subMenuCursor;
    /*0x19B*/ u8 _19B;
    /*0x19C*/ u8 menuGraphicsLoaded; // loadLineupCharacters finished for the current practice menu screen
    /*0x19D*/ u8 subMenuGraphicsLoaded; // second load pass on the sub-menu screens finished
    /*0x19E*/ u8 pauseMenuLoading; // START was pressed; the menu opens after 60 frames
    /*0x19F*/ u8 pauseMenuActive;
    /*0x1A0*/ u8 _1A0;
    /*0x1A1*/ u8 pitcherAIInd;
    /*0x1A2*/ u8 batterAIInd;
    /*0x1A3*/ u8 freePracticeInd_writeOnly;
    /*0x1A4*/ u8 freeFieldingInd_writeOnly;
    /*0x1A5*/ u8 _1A5;
    /*0x1A6*/ u8 _1A6;
    /*0x1A7*/ u8 _1A7;
    /*0x1A8*/ u8 _1A8;
    /*0x1A9*/ u8 _1A9;
    /*0x1AA*/ u8 skipHandoverFadeInd; // give control at once, without the wait and fade
    /*0x1AB*/ u8 baserunningActiveRunners[4]; // g_Runners[0..3] enabled in baserunning practice
    /*0x1AF*/ E(u8, RETURN_TO_MENU_MUSIC_STATE) returnToPracticeMenuState;
    /*0x1B0*/ u8 homeRunWaitSkipped; // A/Start pressed during the home run wait
    /*0x1B1*/ u8 progressNeedsSave; // a level was newly completed; memory card write pending
    /*0x1B2*/ u8 levelCompleted[4][4]; // [selectedPracticeType][practiceLevel]
    /*0x1C2*/ s8 instructionNumber;
    /*0x1C3*/ u8 skipPracticeFrameInd; // the script is paused or waiting for A
    /*0x1C4*/ u8 practice_runner_countInputForMashing;
    /*0x1C5*/ u8 practice_fielding_enableSprinting;
    /*0x1C6*/ E(u8, SCRIPTED_SWING_MODE) scriptedSwingMode; // set by script opcode 0x33: 0 off, 1..3 forced swing variants (batter.c)
    /*0x1C7*/ u8 completionMenuActive;
    /*0x1C8*/ u8 goalReachedInd; // goalProgress reached guidedPracticeThresholds
    /*0x1C9*/ u8 attemptJudgedInd; // this play already counted toward goalProgress
    /*0x1CA*/ u8 goalProgress; // successful attempts
    /*0x1CB*/ u8 fieldingSprintMaxed;
    /*0x1CC*/ u8 currentMessageDoneTyping;
    /*0x1CD*/ u8 commandIndex;
    /*0x1CE*/ u8 allInstructionsComplete;
    /*0x1CF*/ u8 instructionComplete_readyToAdvance;
    /*0x1D0*/ u8 allowPlayToEndIndicator;
    /*0x1D1*/ u8 diagramElement; // script opcode 0x42; index into practiceInstruction_diagramElements
    /*0x1D2*/ u8 diagramPanelShown; // script opcodes 0x48 (hide) / 0x49 (show)
    /*0x1D3*/ u8 diagramFrame; // script opcode 0x43
    /*0x1D4*/ u8 guidedMessageActive;
    /*0x1D5*/ u8 guidedMessageSceneStarted;
    /*0x1D6*/ u8 guidedMessageSet; // practice type * 4 + level
    /*0x1D7*/ u8 guidedMessageVariant; // 0 shown before the attempt, 1 shown on completion
    /*0x1D8*/ u8 guidedMessageIndex;
    /*0x1D9*/ u8 characterLoadStarted;
    /*0x1DA*/ u8 showMenuIntro; // set when the practice menu is entered from a fresh load; plays the intro animation
    /*0x1DB*/ u8 pitchingPracticeBatterEnabled; // gates atBat_batter in pitching practice (never set non-zero)
    artificial_padding(0x1db, 0x1dd, u8);
    /*0x1DD*/ u8 _1DD;
    /*0x1DE*/ u8 _1DE;
    /*0x1DF*/ u8 _1DF;
    /*0x1E0*/ u8 _1E0;
    /*0x1E1*/ u8 hitVariablesSetIndicator;
    /*0x1E2*/ u8 _1E2;
    /*0x1E3*/ u8 aiBuntIndicator;
    /*0x1E4*/ u8 fieldingPlayStatus; // 0 pending, 1 ended, 2 timed out
    /*0x1E5*/ u8 _1E5; // only written, by fn_3_B777C
    /*0x1E6*/ u8 _1E6;
    /*0x1E7*/ u8 _1E7; // 0x1E7-0x1EB: only written, by baserunningPracticeResetTutorialState
    /*0x1E8*/ u8 _1E8;
    /*0x1E9*/ u8 _1E9;
    /*0x1EA*/ u8 _1EA;
    /*0x1EB*/ u8 _1EB;
    /*0x1EC*/ u8 always0_pitcherMayWindUpInd; // while 0 the pitcher never starts his windup in baserunning practice
    /*0x1ED*/ u8 _1ED;
    /*0x1EE*/ u8 baserunningPracticeBuntInd;
    /*0x1EF*/ u8 rosterID;
} PracticeStruct;          // size: 0x1f0

extern PracticeStruct g_Practice;

#define ACTIVE_TUTORIAL() (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice.instructionNumber >= 0)

/*
 =
{
    {
        0.5f, 0.001f, 0.003f
    },
    {
        0.25f, 0.006f, 0.008f
    }
}
*/

extern const f32 contactQual; // = 100.f;

#define ANG4K_DEG(v) (s16)((v) * (360.f / 4096.f))
#define ANG4K_RAD(v) (s16)((v) * ((2.f * PI) / 4096.f))

typedef enum _FIELDING_ABILITY {
    FIELDING_ABILITY_WALL_SPLAT,
    FIELDING_ABILITY_WALL_JUMP,
    FIELDING_ABILITY_WALL_CLAMBER,
    FIELDING_ABILITY_SLIDING_CATCH,
    FIELDING_ABILITY_LASER,
    FIELDING_ABILITY_QUICK_THROW,
    FIELDING_ABILITY_SUPER_JUMP,
    FIELDING_ABILITY_MAGICAL_CATCH,
    FIELDING_ABILITY_TONGUE_CATCH,
    FIELDING_ABILITY_SUCTION,
    FIELDING_ABILITY_SUPER_CATCH,
    FIELDING_ABILITY_BALL_DASH,
    FIELDING_ABILITY_BODY_CHECK,
    FIELDING_ABILITY_SUPER_CURVE,
} FIELDING_ABILITY;

typedef enum _GAME_STATUS {
    /* 0x00 */ GAME_STATUS_DEFAULT,
    /* 0x01 */ GAME_STATUS_AT_BAT,
    /* 0x02 */ GAME_STATUS_LIVE_BALL,
    /* 0x03 */ GAME_STATUS_INNING_TRANSITION,
    /* 0x04 */ GAME_STATUS_LOAD_GAME,
    /* 0x05 */ GAME_STATUS_GAME_START_MOVIE,
    /* 0x06 */ GAME_STATUS_TRANSITION_TO_MINIGAME_START,
    /* 0x07 */ GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY,
    /* 0x08 */ GAME_STATUS_TRANSITION,
    /* 0x09 */ GAME_STATUS_END_OF_GAME,
    /* 0x0A */ GAME_STATUS_0xA,
    /* 0x0B */ GAME_STATUS_PAUSED,
    /* 0x0C */ GAME_STATUS_0xC,
    /* 0x0D */ GAME_STATUS_HOW_TO_PLAY_SCREEN,
    /* 0x0E */ GAME_STATUS_MVP_END_GAME,
    /* 0x0F */ GAME_STATUS_TRANSITION_MINIGAME_POSTGAME,
    /* 0x10 */ GAME_STATUS_0x10,
    /* 0x11 */ GAME_STATUS_0x11,
    /* 0x12 */ GAME_STATUS_0x12,
    /* 0x13 */ GAME_STATUS_HOMERUN_END,
    /* 0x14 */ GAME_STATUS_HOMERUN_LAP,
    /* 0x15 */ GAME_STATUS_BATTER_CELEBRATION, // post replay
    /* 0x16 */ GAME_STATUS_STAR_CHANCE_VS,
    /* 0x17 */ GAME_STATUS_CHAMPIONSHIP,
    /* 0x18 */ GAME_STATUS_0x18,
    /* 0x19 */ GAME_STATUS_MINIGAME_NEW_ROUND,
    /* 0x1A */ GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING, // unsure
    /* 0x1B */ GAME_STATUS_0x1B,
    /* 0x1C */ GAME_STATUS_MINIGAME_SELECT,
    /* 0x1D */ GAME_STATUS_TOY_STADIUM_LOAD,
    /* 0x1E */ GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT,
    /* 0x1F */ GAME_STATUS_0x1F,
    /* 0x20 */ GAME_STATUS_0x20,
    /* 0x21 */ GAME_STATUS_MINIGAME_READY,
    /* 0x22 */ GAME_STATUS_MINIGAME_POST_MENU,
    /* 0x23 */ GAME_STATUS_0x23,
    /* 0x24 */ GAME_STATUS_0x24,
    /* 0x25 */ GAME_STATUS_0x25,
    /* 0x26 */ GAME_STATUS_0x26,
    /* 0x27 */ GAME_STATUS_0x27,
    /* 0x28 */ GAME_STATUS_0x28,
    /* 0x29 */ GAME_STATUS_0x29,
} GAME_STATUS;

typedef enum _SCENE_ID {
    /* 0 */ SCENE_ID_0,
    /* 1 */ SCENE_ID_AT_BAT,
    /* 2 */ SCENE_ID_LIVE_BALL,
    /* 3 */ SCENE_ID_REPLAY_AT_BAT,
    /* 4 */ SCENE_ID_REPLAY_LIVE_BALL,
} SCENE_ID;

typedef enum _SECONDARY_GAME_MODE {
    /* 0x00 */ SECONDARY_GAME_MODE_NONE, // also exhibition
    /* 0x01 */ SECONDARY_GAME_MODE_TOY_FIELD,
    /* 0x02 */ SECONDARY_GAME_MODE_MINI_GAME_MENU,
    /* 0x03 */ SECONDARY_GAME_MODE_BOBOMB_DERBY,
    /* 0x04 */ SECONDARY_GAME_MODE_WALLBALL,
    /* 0x05 */ SECONDARY_GAME_MODE_BARREL_BATTER,
    /* 0x06 */ SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT,
    /* 0x07 */ SECONDARY_GAME_MODE_PIRANHA_PANIC,
    /* 0x08 */ SECONDARY_GAME_MODE_STAR_DASH,
    /* 0x09 */ SECONDARY_GAME_MODE_0x9,
    /* 0x0A */ SECONDARY_GAME_MODE_PRACTICE_MENU,
    /* 0x0B */ SECONDARY_GAME_MODE_PRACTICE_PITCHING,
    /* 0x0C */ SECONDARY_GAME_MODE_PRACTICE_BATTING,
    /* 0x0D */ SECONDARY_GAME_MODE_PRACTICE_FIELDING,
    /* 0x0E */ SECONDARY_GAME_MODE_PRACTICE_BASERUNNING,
    /* 0x0F */ SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING,
    /* 0x10 */ SECONDARY_GAME_MODE_FREE_FIELDING,
    /* 0x11 */ SECONDARY_GAME_MODE_RETURN_TO_MENU,
    /* 0x12 */ SECONDARY_GAME_MODE_LOAD_PRACTICE_SCREEN,
} SECONDARY_GAME_MODE;

typedef enum _TRANSITION_CALCULATION_TYPE {
    TRANSITION_CALCULATION_TYPE_0,
    TRANSITION_CALCULATION_TYPE_1,
    TRANSITION_CALCULATION_TYPE_2,
    TRANSITION_CALCULATION_TYPE_3,
    TRANSITION_CALCULATION_TYPE_4,
    TRANSITION_CALCULATION_TYPE_5,
    TRANSITION_CALCULATION_TYPE_6,
    TRANSITION_CALCULATION_TYPE_7,
    TRANSITION_CALCULATION_TYPE_8,
    TRANSITION_CALCULATION_TYPE_9,
    TRANSITION_CALCULATION_TYPE_10,
    TRANSITION_CALCULATION_TYPE_11,
} TRANSITION_CALCULATION_TYPE;

typedef enum _WIN_TYPE {
    WIN_TYPE_0,
    WIN_TYPE_1,
    WIN_TYPE_2,
    WIN_TYPE_3,
    WIN_TYPE_4,
    WIN_TYPE_5,
    WIN_TYPE_6,
} WIN_TYPE;

typedef struct _LogoInfoStruct {
    int ID;
    int variationID;
    int captain;  // unsure
} LogoInfoStruct; // size: 0xC

typedef enum _STAR_CHANCE_STATE {
    STAR_CHANCE_STATE_NONE,
    STAR_CHANCE_STATE_ACTIVE,
    STAR_CHANCE_STATE_WON_BY_FIELDING_TEAM, // an out was made
    STAR_CHANCE_STATE_WON_BY_BATTING_TEAM
} STAR_CHANCE_STATE;

typedef struct _GameControlsStruct {
    /*0x000*/ int homeTeamInd;
    /*0x004*/ int teamBatting;
    /*0x008*/ int teamFielding;
    /*0x00C*/ int battingTeamIsHome;  // side at bat: 0 away (top), 1 home; indexes scores[], battingOrder[]
    /*0x010*/ int fieldingTeamIsHome; // the other side
    /*0x014*/ u32 AIDifficulty0Special3Weak[2];
    /*0x01C*/ u32 _1C[2];
    /*0x024*/ LogoInfoStruct logo[TEAMS_PER_GAME];
    /*0x03C*/ int battingOrderAndPositionMapping[TEAMS_PER_GAME][10][2]; // first Pair Is Pitcher
    /*0x0DC*/ int currentBatterPerTeam[TEAMS_PER_GAME];
    /*0x0E4*/ u32 runnerAIInd[TEAMS_PER_GAME];
    /*0x0EC*/ u32 teamPort[TEAMS_PER_GAME]; // controller port
    /*0x0F4*/ s32 Team_CaptainRosterLoc[TEAMS_PER_GAME];
    /*0x0FC*/ u16 framesInGameStatus;      // frames since the last SetGameStatus
    /*0x0FE*/ u16 framesInGameStatus_copy; // reset and counted alongside framesInGameStatus
    /*0x100*/ s16 CountdownUntilFade;
    /*0x102*/ s16 _102;
    /*0x104*/ s16 framePlayEnd;
    /*0x106*/ s16 framesInAtBatScene;
    /*0x108*/ s16 _108;
    /*0x10A*/ s16 framesInLiveBallScene;
    /*0x10C*/ s16 frameCountdownAtBeginningOfAtBatLockout;
    /*0x10E*/ u16 scoreBook_teamDisplayed;
    /*0x110*/ u16 scoreBook_batter_pitcherStatsDisplayed;
    /*0x112*/ u16 scoreBook_scrollIndex;
    /*0x114*/ s16 _114;
    /*0x116*/ s16 scoreBook_logoFadeDirectionLeft_Right;
    /*0x118*/ s16 _118;
    /*0x11A*/ s16 endGameScreenShown; // -1 none, 0 scoreboard, 1 stat book
    /*0x11C*/ s16 _11C;
    /*0x11E*/ E(u8, GAME_STATUS) gameStatus;
    /*0x11F*/ E(u8, GAME_STATUS) gameStatus_prev;
    /*0x120*/ E(u8, SCENE_ID) sceneID;
    /*0x121*/ E(u8, SECONDARY_GAME_MODE) secondaryGameMode;
    /*0x122*/ u8 framesOfExitingToMenu;
    /*0x123*/ u8 unused_always0;
    /*0x124*/ u8 _124;
    /*0x125*/ E(u8, TRANSITION_CALCULATION_TYPE) gameStatusStep; // step inside gameStatus, reset by SetGameStatus
    /*0x126*/ u8 homeRunWordAnimationCompletedInd;
    /*0x127*/ u8 EventTriggers_EndOfGame;
    /*0x128*/ u8 exitingToMenu;
    /*0x129*/ u8 gameStartBannerShownInd;
    /*0x12A*/ u8 playBatterWalkupAnimation;
    /*0x12B*/ u8 playersResetPending; // the next pitch puts everyone back on their starting spots (the screen faded out)
    /*0x12C*/ u8 playersJustReset;    // playersResetPending was set when this pitch was prepared
    /*0x12D*/ u8 hudElementLoadingInd;
    /*0x12E*/ u8 hudHiddenBetweenPlays;
    /*0x12F*/ u8 _12F;
    /*0x130*/ E(u8, WIN_TYPE) winType;
    /*0x131*/ u8 pausesThisHalfInning[TEAMS_PER_GAME];
    /*0x133*/ u8 pausesThisAtBat[TEAMS_PER_GAME];
    /*0x135*/ u8 writeOnly_always0;
    /*0x136*/ u8 writeOnly_always0_2;
    /*0x137*/ s8 playOverFadeOutStarted;
    /*0x138*/ u8 playOver;
    /*0x139*/ u8 playOverInd;
    /*0x13A*/ u8 walkOffWinInd;
    /*0x13B*/ u8 gameOverInd;
    /*0x13C*/ u8 scoutFlag_VsScreenInd;
    /*0x13D*/ u8 humanMvpInd; // a human player won the MVP in a single-player game of 5 innings or more
    /*0x13E*/ u8 teamIsCPU[TEAMS_PER_GAME];
    /*0x140*/ u8 pitcherAIInd[TEAMS_PER_GAME];
    /*0x142*/ u8 teamAIInd[TEAMS_PER_GAME];
    /*0x144*/ u8 autoFielding[TEAMS_PER_GAME];
    /*0x146*/ u8 batterAIInd[TEAMS_PER_GAME];
    /*0x148*/ u8 autoRunningInd[TEAMS_PER_GAME];
    /*0x14A*/ u8 TeamStars[TEAMS_PER_GAME];
    /*0x14C*/ E(u8, STAR_CHANCE_STATE) starChanceState;
    /*0x14D*/ u8 stadiumStarObtained;
    /*0x14E*/ u8 PauseSimulationFrameCount;
    /*0x14F*/ u8 freeFieldingPracticeInd;
    /*0x150*/ frame_t frame_exitMenuShowing;
    /*0x152*/ frame_t frames_memoryCardWriteOnMVP;
    /*0x154*/ u8 endGameStage;
    /*0x155*/ u8 rosterLoc_skippingCap; // counter used while the rosters are filled
    /*0x156*/ u8 _156;
    /*0x157*/ u8 _157;
} GameControlsStruct; // size: 0x158

#include "game/challenge/challenge_state.h"
#include "game/character_stats.h"   // StatTable, ChemistryTable, CharacterStats

extern CharacterStats inMemRoster[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

typedef struct _UnkSimulationRelatedStruct {
    /*0x00*/ u32 randomCounter; // RandomInt_Sim state
    /*0x04*/ u8 loadStep;
    /*0x05*/ u8 holdInd;    // skip the simulation for holdFrames frames
    /*0x06*/ u8 holdFrames;
    /*0x07*/ u8 _07;
    /*0x08*/ u8 demoExitInd; // START was pressed in the demo
    /*0x09*/ u8 demoExitLoadCancelled;
    // padding 2 bytes
} SimulationControl; // size: 0xC

typedef enum _PP_PIRANHA_KIND { // 0 to 3 are the ball colours
    PP_PIRANHA_KIND_ANY_BALL = 4
} PP_PIRANHA_KIND;

typedef enum _PP_BALL_KIND { // 0 to 3 are the colours
    PP_BALL_KIND_BOMB = 5
} PP_BALL_KIND;

typedef enum _PP_BALL_STATE {
    PP_BALL_STATE_FREE = 0,
    PP_BALL_STATE_HELD = 2,
    PP_BALL_STATE_THROW_AT_PIRANHA = 3,
    PP_BALL_STATE_THROW_AT_PLAYER = 4,
    PP_BALL_STATE_FLYING = 5,
    PP_BALL_STATE_LOBBED = 6
} PP_BALL_STATE;

typedef enum _PP_PROJECTILE_STATE {
    PP_PROJECTILE_STATE_FREE = 0,
    PP_PROJECTILE_STATE_STRAIGHT = 1,
    PP_PROJECTILE_STATE_LOBBED = 2
} PP_PROJECTILE_STATE;

typedef enum _PP_HIT_STATE {
    PP_HIT_STATE_NONE = 0,
    PP_HIT_STATE_KNOCKED_BACK = 1,
    PP_HIT_STATE_RECOVERING = 2
} PP_HIT_STATE;

typedef enum _PP_CROUCH_STATE {
    PP_CROUCH_STATE_STANDING = 0,
    PP_CROUCH_STATE_CROUCHING = 1,
    PP_CROUCH_STATE_CROUCHED = 2,
    PP_CROUCH_STATE_STANDING_UP = 3
} PP_CROUCH_STATE;

typedef enum _SD_COIN_STATE {
    SD_COIN_STATE_FREE = 0,
    SD_COIN_STATE_LOOSE = 1,
    SD_COIN_STATE_IN_BAG = 2,
    SD_COIN_STATE_COLLECTED = 3
} SD_COIN_STATE;

typedef enum _SD_POWERUP {
    SD_POWERUP_NONE = 0,
    SD_POWERUP_SPEED_UP = 1,
    SD_POWERUP_SLOW_DOWN = 2
} SD_POWERUP;

typedef enum _TOY_FIELD_SLOT_EVENT {
    TOY_FIELD_SLOT_EVENT_STEAL_FROM_ALL = 0,
    TOY_FIELD_SLOT_EVENT_1 = 1,
    TOY_FIELD_SLOT_EVENT_BASES_LOADED = 2,
    TOY_FIELD_SLOT_EVENT_STEAL_FROM_ONE = 3,
    TOY_FIELD_SLOT_EVENT_STEAL_FROM_LEADER = 4,
    TOY_FIELD_SLOT_EVENT_SWAP_POINTS = 5,
    TOY_FIELD_SLOT_EVENT_ALL_HITS = 6,
    TOY_FIELD_SLOT_EVENT_LOSE_POINTS = 7,
    TOY_FIELD_SLOT_EVENT_OUT = 8
} TOY_FIELD_SLOT_EVENT;

typedef enum _PP_SPAWNER_MODE {
    PP_SPAWNER_MODE_HIDDEN = 0,
    PP_SPAWNER_MODE_EMERGING = 1,
    PP_SPAWNER_MODE_ACTIVE = 2,
    PP_SPAWNER_MODE_RETRACTING = 3,
    PP_SPAWNER_MODE_DEFEATED = 4
} PP_SPAWNER_MODE;

typedef enum _PP_SPAWNER_ANIM {
    PP_SPAWNER_ANIM_IDLE = 0,
    PP_SPAWNER_ANIM_HIT = 1,
    PP_SPAWNER_ANIM_APPEAR = 2,
    PP_SPAWNER_ANIM_SPIT = 3,
    PP_SPAWNER_ANIM_DEFEATED = 4,
    PP_SPAWNER_ANIM_BIG_HIT = 5,
    PP_SPAWNER_ANIM_NONE = 0xFF
} PP_SPAWNER_ANIM;

typedef enum _SD_THWOMP_STATE {
    SD_THWOMP_STATE_WAIT = 0,
    SD_THWOMP_STATE_HOVER = 1,
    SD_THWOMP_STATE_FALL = 2,
    SD_THWOMP_STATE_GROUNDED = 3,
    SD_THWOMP_STATE_KICKED = 4,
    SD_THWOMP_STATE_RISE = 5
} SD_THWOMP_STATE;

typedef enum _WALL_BALL_WALL_STATE {
    WALL_BALL_WALL_STATE_NONE = 0,
    WALL_BALL_WALL_STATE_DROPPING_IN = 1,
    WALL_BALL_WALL_STATE_SLIDING_FORWARD = 2,
    WALL_BALL_WALL_STATE_STANDING = 3,
    WALL_BALL_WALL_STATE_BROKEN = 4,
    WALL_BALL_WALL_STATE_BREAK_ANIM = 5
} WALL_BALL_WALL_STATE;

typedef enum _WALL_BALL_WALL_KIND {
    WALL_BALL_WALL_KIND_NORMAL = 0,
    WALL_BALL_WALL_KIND_BOWSER = 1,
    WALL_BALL_WALL_KIND_NOTE_BLOCK = 2
} WALL_BALL_WALL_KIND;

/* One piranha plant of Piranha Panic. */
typedef struct _PPSpawner {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ f32 _0C; // _0C, angle and _14 are cleared together
    /*0x10*/ f32 angle;
    /*0x14*/ f32 _14;
    /*0x18*/ s16 framesSinceAppeared;
    /*0x1A*/ s16 modeFrames;
    /*0x1C*/ s16 modeTimer; // counts down the hidden wait, the emerge and the recovery
    /*0x1E*/ s16 framesSinceHit; // 0 = not hit
    /*0x20*/ s16 bigSpitFrames;
    /*0x22*/ s16 _22;
    /*0x24*/ s16 _24;
    /*0x26*/ s16 spitWindupFrames;
    /*0x28*/ s16 animFrames;
    /*0x2A*/ E(u8, PP_SPAWNER_MODE) mode;
    /*0x2B*/ E(u8, BOOL) isBig; // the special plant that accepts any ball
    /*0x2C*/ u8 kind; // hole / ball kind it accepts; 4 = any
    /*0x2D*/ u8 hitsLeft;
    /*0x2E*/ u8 spitPendingInd;
    /*0x2F*/ s8 queue[4]; // players it still has to spit at
    /*0x33*/ E(u8, PP_SPAWNER_ANIM) anim;
    /*0x34*/ s8 targetFielder;
    /*0x35*/ s8 targetPlayer;
    /*0x36*/ u8 _36[2];
} PPSpawner; // size: 0x38

/* A fireball spat by a piranha plant. */
typedef struct _PPProjectile {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ VecXYZ vel;
    /*0x18*/ f32 gravity;
    /*0x1C*/ s32 targetPlayer;
    /*0x20*/ s16 frames;
    /*0x22*/ s16 _22; // targetPlayer again, never read
    /*0x24*/ s16 _24;
    /*0x26*/ u8 state; // 0 free, 1 straight, 2 lobbed
    /*0x27*/ u8 _27;
} PPProjectile; // size: 0x28

typedef struct _PPAI {
    /*0x0*/ s16 timer;
    /*0x2*/ s8 state;
    /*0x3*/ s8 selection;
} PPAI; // size: 0x4

typedef struct _SDFireBarFlame {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ u8 _0C[0x22 - 0x0C];
    /*0x22*/ s16 _22;
    /*0x24*/ u8 _24[2];
    /*0x26*/ E(u8, BOOL) active;
    /*0x27*/ u8 _27;
} SDFireBarFlame; // size: 0x28

typedef struct _SDFireBar {
    /*0x00*/ VecXYZ start;
    /*0x0C*/ VecXYZ end;
} SDFireBar; // size: 0x18

typedef struct _SDCoinBag {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ VecXYZ vel;
    /*0x18*/ s32 coin[10];
    /*0x40*/ u8 active;
    /*0x41*/ u8 _41[3];
} SDCoinBag; // size: 0x44

typedef struct _SDThwomp {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ VecXYZ vel;
    /*0x18*/ VecXYZ rot;
    /*0x24*/ VecXYZ rotVel;
    /*0x30*/ f32 sectorStart; // degrees around the pillar this Thwomp may land in
    /*0x34*/ f32 sectorEnd;
    /*0x38*/ s16 timer;
    /*0x3A*/ s16 frames;
    /*0x3C*/ s8 owner;
    /*0x3D*/ E(u8, SD_THWOMP_STATE) state;
    /*0x3E*/ E(u8, BOOL) stunSfxPending;
    /*0x3F*/ u8 stunSfxFrames;
} SDThwomp; // size: 0x40

typedef struct _SDAI {
    /*0x0*/ f32 avoidMargin; // extra fire-bar clearance, 3.0 or 1.5
    /*0x4*/ s16 angle;
    /*0x6*/ u8 state;
    /*0x7*/ s8 counter;
} SDAI; // size: 0x8

typedef struct _SDAIState {
    /*0x00*/ SDAI ai[4];
    /*0x20*/ f32 rotSin;
    /*0x24*/ f32 rotCos;
} SDAIState; // size: 0x28

typedef struct _WallBallWall {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ VecXYZ targetPos;
    /*0x18*/ f32 tiltAngle; // wobble after a hit that does not break the wall
    /*0x1C*/ f32 tiltVelocity;
    /*0x20*/ f32 tiltAcceleration;
    /*0x24*/ s16 strength; // pitch power still needed to break it
    /*0x26*/ s16 _26;
    /*0x28*/ E(u8, WALL_BALL_WALL_STATE) state;
    /*0x29*/ E(u8, WALL_BALL_WALL_KIND) kind;
    /*0x2A*/ u8 row; // 0 = nearest the pitcher
    /*0x2B*/ u8 _2B;
} WallBallWall; // size: 0x2C

typedef enum _BB_BARREL_STATE {
    BB_BARREL_STATE_EMPTY = 0,
    BB_BARREL_STATE_DROPPING = 1,
    BB_BARREL_STATE_NEUTRAL = 2,
    BB_BARREL_STATE_READY_TO_BLOW_UP = 3,
    BB_BARREL_STATE_BLOWN_UP = 4
} BB_BARREL_STATE;

typedef enum _BB_BARREL_COLOUR {
    BB_BARREL_COLOUR_RED = 0,
    BB_BARREL_COLOUR_BLUE = 1,
    BB_BARREL_COLOUR_YELLOW = 2,
    BB_BARREL_COLOUR_BROWN = 3
} BB_BARREL_COLOUR;

typedef struct _BB_barrelStruct {
    /*0x000*/ VecXYZ currentPos;
    /*0x00C*/ VecXYZ desiredPos;
    /*0x018*/ VecXYZ posAtStartOfTurn;
    /*0x024*/ f32 bounceVelocityY;
    /*0x028*/ f32 bounceFloorY; // where the bounce ends
    /*0x02C*/ s16 animationCounter;
    /*0x02E*/ s16 delayUntilBlownUp;
    /*0x030*/ E(u8, BB_BARREL_STATE) barrelState;
    /*0x031*/ E(u8, BB_BARREL_COLOUR) barrelColour;
    /*0x032*/ E(u8, BOOL) bouncingInd;
    /*0x033*/ u8 pad;
} BB_barrelStruct; // size: 0x34

typedef struct _MiniGameControlStruct {
    /*0x000*/ s8 characterIndex[MINIGAME_PLAYER_COUNT];
    /*0x004*/ u8 _4;
    /*0x005*/ u8 _5;
    /*0x006*/ u8 _6;
    /*0x007*/ u8 _7;
    /*0x008*/ u8 _8;
    /*0x009*/ u8 _9;
    /*0x00A*/ u8 _A;
    /*0x00B*/ u8 _B;
    /*0x00C*/ u8 aiControlledInd[MINIGAME_PLAYER_COUNT];
    /*0x010*/ u8 aIStrength[6];
} MiniGameControlStruct; // size: 0x16

/* Per-slot entry of the minigame selection screens, 9 bytes each, at
 * MiniGameStruct+0x19E8; charID is a CHAR_ID, -1 for an empty slot. */
typedef struct _MinigameSelectSlot {
    /*0x00*/ s8 charID;
    /*0x01*/ s8 confirmedInd; // the player locked in this character
    /*0x02*/ s8 loadedCharID; // character whose model is loaded, CHAR_ID_NONE if none
    /*0x03*/ s8 pendingCharID; // character being loaded, CHAR_ID_NONE if none
    /*0x04*/ s8 loadedHandedness; // FieldingArm * 2 + BattingStance of the loaded model
    /*0x05*/ s8 wantedHandedness;
    /*0x06*/ s8 onBottomControlInd; // cursor is on a bottom control instead of a character
    /*0x07*/ s8 charReadyInd; // the displayed model matches charID
    /*0x08*/ s8 charReadyPrevInd; // charReadyInd of the previous frame
} MinigameSelectSlot; // size: 0x9

/* MiniGameStruct+0x18CC..0x1903 (MiniGameControlStruct[2] and the three
 * index arrays after it), laid out as the per-player [4] arrays the code
 * actually indexes. */
typedef struct _MinigamePlayerSlots {
    /*0x000*/ s8 characterIndex[MINIGAME_PLAYER_COUNT];
    /*0x004*/ u8 charID[MINIGAME_PLAYER_COUNT]; // CharID of each participant's character, 0xFF = none
    /*0x008*/ u8 superstarBoostInd[MINIGAME_PLAYER_COUNT]; // stats boosted by superstarStatBonus
    /*0x00C*/ E(u8, BOOL) aiControlledInd[MINIGAME_PLAYER_COUNT];
    /*0x010*/ u8 aiStrength[MINIGAME_PLAYER_COUNT];
    /*0x014*/ s8 playOrder[MINIGAME_PLAYER_COUNT]; // shuffled participant order
    /*0x018*/ s8 shufflePool[MINIGAME_PLAYER_COUNT]; // slots not picked yet while the order is shuffled, -1 = picked
    /*0x01C*/ u8 rank[MINIGAME_PLAYER_COUNT]; // 1 = first, ties share a rank
    /*0x020*/ u8 rankCopy[MINIGAME_PLAYER_COUNT]; // rank as computed when the minigame ended
    /*0x024*/ u8 batterInd[MINIGAME_PLAYER_COUNT]; // slot is currently batting
    /*0x028*/ s8 participantSlot[MINIGAME_PLAYER_COUNT]; // player slot of the n-th participant (toy field: [0] pitcher, [1..2] fielders)
    /*0x02C*/ s8 fielderIndex[4];
    /*0x030*/ s8 runnerPlayerIndex[4]; // player slot of each runner
    /*0x034*/ s8 playerRunnerIndex[4]; // runner index of each player slot
} MinigamePlayerSlots; // size: 0x38

/* Shared by Star Dash, Chain Chomp Sprint and the pitching machine. */
typedef struct _MinigamePowerupStruct {
    /*0x000*/ VecXYZ pos;
    /*0x00C*/ VecXYZ velocity;
    /*0x018*/ f32 basePathPos; // Chain Chomp Sprint: same units as fractionalBasesRan
    /*0x01C*/ s16 timer;
    /*0x01E*/ E(u8, BOOL) activeInd; // Star Dash stores an SD_POWERUP here
    /*0x01F*/ u8 pad;
} MinigamePowerupStruct; // size: 0x20

/* Chain Chomp Sprint state at MiniGameStruct+0x1AE0; the chomp half is also
 * read by the Wario Palace stadium code. */
typedef struct _ChainChompSprintStruct {
    /*0x000*/ VecXYZ chompPos;
    /*0x00C*/ VecXYZ chompVelocity;
    /*0x018*/ s16 chompYaw;
    /*0x01A*/ s16 chompStateTimer;
    /*0x01C*/ s16 chaseStep; // 0 = waiting for the targeted runners to stop, 1 = chase setup
    /*0x01E*/ s16 runFrames[4];
    /*0x026*/ s16 chompWaitFrames; // frames in chomp state 0 before the jump
    /*0x028*/ s16 itemTimer[6];
    /*0x034*/ s8 chasedPlayer;
    /*0x035*/ u8 runnerChompHitState[4];
    /*0x039*/ u8 chompState;
    /*0x03A*/ u8 itemState[6];
    /*0x040*/ u8 itemValue[6];
    /*0x046*/ s8 segmentItems[4][2]; // item ids placed on each base path
    /*0x04E*/ u8 specialItemCount;
    /*0x04F*/ u8 targetInd[4];
    /*0x053*/ u8 targetCount;
} ChainChompSprintStruct; // size: 0x54

typedef struct _ChainChompSprintAI {
    /*0x000*/ s16 evadeLeadFrames; // start evading once the chomp launch is this close
    /*0x002*/ u8 state;
    /*0x003*/ s8 dodgeDelay;
    /*0x004*/ s8 bPressDelay;
    /*0x005*/ u8 targetKind; // 0 none, 2 coin, 3 gem row, 4 special item
    /*0x006*/ s8 stopCycle; // 120-frame cycle of the chomp's wait in which it stops running, 0x7F = none
    /*0x007*/ s8 decisionDelay;
} ChainChompSprintAI; // size: 0x8

/*foul	1
caught	2
groundRuleDouble	4
homerun	6	*/
typedef enum _TOY_FIELD_RESULT {
    TOY_FIELD_RESULT_NONE = 0, // no result yet (turnResult and ballResult start at 0)
    TOY_FIELD_RESULT_FOUL = 1,

    TOY_FIELD_RESULT_CAUGHT = 2,
    TOY_FIELD_RESULT_SINGLE = 3, // 3..6 advance runners (result - 2) bases
    TOY_FIELD_RESULT_GROUND_RULE_DOUBLE = 4,
    TOY_FIELD_RESULT_TRIPLE = 5,
    TOY_FIELD_RESULT_HOMERUN = 6,
    TOY_FIELD_RESULT_WALK = 7,
    TOY_FIELD_RESULT_HIT_BY_PITCH = 8,
    TOY_FIELD_RESULT_COIN_PANEL_1 = 9,
    TOY_FIELD_RESULT_COIN_PANEL_2 = 10,
    TOY_FIELD_RESULT_SLOT_MACHINE = 11,
    TOY_FIELD_RESULT_ALL_PANELS_HIT = 12
} TOY_FIELD_RESULT;

/*None	0
BobOmbDerby	1
WallBall	2
BarrelBatter	3
ChainChompSprint	4
PiranhaPanic	5
StarDash	6
MarioGrandPrix	7	*/

typedef enum _MINI_GAME_ID {
    MINI_GAME_ID_NONE = 0,
    MINI_GAME_ID_BOBOMB_DERBY = 1,
    MINI_GAME_ID_WALLBALL = 2,
    MINI_GAME_ID_BARREL_BATTER = 3,
    MINI_GAME_ID_CHAINCHOMP_SPRINT = 4,
    MINI_GAME_ID_PIRANHA_PANIC = 5,
    MINI_GAME_ID_STAR_DASH = 6,
    MINI_GAME_ID_MARIO_GRAND_PRIX = 7
} MINI_GAME_ID;

// The barrel batter pitch values. The Bob-omb Derby roulette uses these values too.
typedef enum _BARREL_BATTER_PITCH_NUM {
    BARREL_BATTER_PITCH_NUM_MUSHROOM,
    BARREL_BATTER_PITCH_NUM_FLOWER,
    BARREL_BATTER_PITCH_NUM_STAR,
    BARREL_BATTER_PITCH_NUM_KING,
    BARREL_BATTER_PITCH_NUM_FIRE,
} BARREL_BATTER_PITCH_NUM;

/*multiplayer/ChallengeEasy	0
ChallengeNormal	1
challengeHard	2
soloNonChallenge	3	*/
typedef enum _MINIGAME_DIFFICULTY {
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_EASY = 0,
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_NORMAL = 1,
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_HARD = 2,
    MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE = 3
} MINIGAME_DIFFICULTY;

/*calculateNewWalls	0
dropInNewWalls	1
pitchOrWaitingForPitch	2	*/

// g_Minigame.turnOverStatus
typedef enum _MINIGAME_TURN_STATUS {
    MINIGAME_TURN_STATUS_PLAYING = 0,
    MINIGAME_TURN_STATUS_JUST_ENDED = 1,
    MINIGAME_TURN_STATUS_COUNTDOWN = 2 // the end-of-turn countdown is running
} MINIGAME_TURN_STATUS;

// event banners queued with minigameQueueHudEvent
typedef enum _MINIGAME_HUD_EVENT {
    MINIGAME_HUD_EVENT_NONE = 0,
    MINIGAME_HUD_EVENT_GOAL_REACHED = 1,
    MINIGAME_HUD_EVENT_START = 2,
    MINIGAME_HUD_EVENT_TIME_UP = 3,
    MINIGAME_HUD_EVENT_NEW_ROUND = 4 // also shows the round number
} MINIGAME_HUD_EVENT;

// g_Minigame.charSelectState
typedef enum _MINIGAME_CHAR_SELECT_STATE {
    MINIGAME_CHAR_SELECT_STATE_PICK_CHARACTERS = 0,
    MINIGAME_CHAR_SELECT_STATE_OPPONENT_COUNT = 1, // how many CPU opponents to add
    MINIGAME_CHAR_SELECT_STATE_ADD_OPPONENTS = 2,
    MINIGAME_CHAR_SELECT_STATE_PICK_OPPONENTS = 3, // pick the CPU opponents' characters
    MINIGAME_CHAR_SELECT_STATE_OPPONENT_STRENGTH = 4,
    MINIGAME_CHAR_SELECT_STATE_DIFFICULTY = 5,
    MINIGAME_CHAR_SELECT_STATE_ADD_OPPONENTS_RANDOM = 6, // reached from the difficulty menu and in a grand prix
    MINIGAME_CHAR_SELECT_STATE_DONE = 7,
    MINIGAME_CHAR_SELECT_STATE_DONE_RANDOM = 8 // the opponents are picked by the game
} MINIGAME_CHAR_SELECT_STATE;

// g_Minigame.selectSlotState
typedef enum _MINIGAME_SLOT_STATE {
    MINIGAME_SLOT_STATE_EMPTY = -1,
    MINIGAME_SLOT_STATE_HUMAN = 0,
    MINIGAME_SLOT_STATE_CPU = 1
} MINIGAME_SLOT_STATE;

typedef enum _WALL_BALL_GAME_STATE {
    WALL_BALL_GAME_STATE_CALCULATE_NEW_WALLS = 0,
    WALL_BALL_GAME_STATE_DROP_IN_NEW_WALLS = 1,
    WALL_BALL_GAME_STATE_PITCH_OR_WAITING_FOR_PITCH = 2
} WALL_BALL_GAME_STATE;

// g_Minigame.endSequencePhase: the end-of-minigame sequence. Set in minigame_framework.c, toy_field.c and animation_dispatch.c.
typedef enum _END_SEQUENCE_PHASE {
    END_SEQUENCE_PHASE_IDLE = 0,
    END_SEQUENCE_PHASE_SWITCHER_START = 1,   // minigameEndSwitcher starts
    END_SEQUENCE_PHASE_RESULTS_START = 2,    // set in MINIGAME_END_STEP_SHOW_RESULTS_START


    END_SEQUENCE_PHASE_ANIMATIONS = 3,       // the end animations are playing (animation_dispatch.c)
} END_SEQUENCE_PHASE;

typedef struct _MiniGameStruct {
    /*0x000*/ PPSpawner pP_spawners[3];
    /*0x0A8*/ union {
        PPProjectile pP_projectiles[40];
        SDFireBarFlame sD_fireBarFlames[40]; // 10 flames per fire bar
    };
    /*0x6E8*/ VecXYZ sD_starPos;
    /*0x6F4*/ VecXYZ sD_starPath[3];
    /*0x718*/ u8 _718[12];
    /*0x724*/ s16 sD_starFrames;
    /*0x726*/ s16 sD_starPathFrames;
    /*0x728*/ s16 sD_starPathDuration;
    /*0x72A*/ E(u8, BOOL) sD_starActiveInd;
    /*0x72B*/ u8 sD_starBounces;
    /*0x72C*/ WallBallWall wallBallWalls[7];
    /*0x860*/ BB_barrelStruct barrels[15];
    /*0xB6C*/ SDCoinBag sD_coinBag;
    /*0xBB0*/ SDThwomp sD_thwomps[4];
    /*0xCB0*/ MinigamePowerupStruct powerup;
    /* Pool of the coins of Toy Field, Wall Ball, Chain Chomp Sprint and Star Dash
     * and of the balls of Piranha Panic. */
    /*0xCD0*/ union {
        VecXYZ coinPos[100];
        VecXYZ pP_ballPos[50];
    };
    /*0x1180*/ union {
        VecXYZ coinVelocity[100];
        VecXYZ pP_ballVelocity[50];
    };
    /*0x1630*/ f32 coinBasePathPos[100]; // Chain Chomp Sprint
    /*0x17C0*/ u32 minigameElapsedFrames;
    /*0x17C4*/ u32 minigameFramesRemaining;
    /*0x17C8*/ union {
        s16 coinFrameCounter[100];
        s16 pP_ballFrames[50];
    };
    /*0x1890*/ s16 miniGameCurrentPoints[MINIGAME_PLAYER_COUNT];
    /*0x1898*/ s16 miniGameLatestPoints[MINIGAME_PLAYER_COUNT];
    /*0x18A0*/ u16 bOD_fireworkBurstCount;
    /*0x18A2*/ union {
        struct {
            /*0x18A2*/ s16 bB_bombBarrelHitInd_bOD_hrYaw;
            /*0x18A4*/ s16 bB_bombBarrelID_bOD_hrPitch;
        };
        s16 ccsSpecialItemFrames[2]; // Chain Chomp Sprint: elapsed-frame thresholds
        s16 charSelectOpponentSlot; // character select: opponent slot whose AI strength is being chosen, -1 = none
    };
    /*0x18A6*/ s16 bOD_fireworksTimer;
    /*0x18A8*/ s16 bODControllerInputAllowedInd;
    /*0x18AA*/ s16 framesSincePanelHit;
    /*0x18AC*/ u8 pad12[12];
    /*0x18B8*/ s16 toyField_slotSpinFrames;
    /*0x18BA*/ s16 toyField_slotResultFrames;
    /*0x18BC*/ s16 minigamePoints_current_Latest[MINIGAME_PLAYER_COUNT][2];
    /*0x18CC*/ union {
        struct {
            /*0x18CC*/ MiniGameControlStruct minigameControlStruct[2];
            /*0x18F8*/ u8 minigameFielderIndex[4];
            /*0x18FC*/ u8 runnerPlayerIndexU8[4]; // u8 view of playerSlots.runnerPlayerIndex
            /*0x1900*/ u8 playerRunnerIndexU8[4]; // u8 view of playerSlots.playerRunnerIndex
        };
        MinigamePlayerSlots playerSlots;
    };
    /*0x1904*/ u8 minigamePlayerSelectedOrder;
    /*0x1905*/ s8 rosterID;
    /*0x1906*/ u8 miniGameNumberOfParticipants;
    /*0x1907*/ u8 humanPlayerCount;
    /*0x1908*/ s8 soloPlayerSlot;
    /*0x1909*/ u8 multiPlayerInd;
    /*0x190A*/ u8 challengeModeInd;
    /*0x190B*/ E(u8, MINIGAME_TURN_STATUS) turnOverStatus;
    /*0x190C*/ u8 turnNumberWithinRound;
    /*0x190D*/ u8 toyField_maxOuts;
    /*0x190E*/ u8 _190E; // only ever set to 0
    /*0x190F*/ u8 toyField_turnsThisRound;
    /*0x1910*/ u8 toyField_outsRemaining;
    /*0x1911*/ u8 _1911; // set on the first turn of a round, never read
    /*0x1912*/ u8 batterTurnOverInd; // the next pitch goes to the next batter, or the game ends
    /*0x1913*/ u8 _1913;
    /*0x1914*/ u8 toyField_runnerOnHome;
    /*0x1915*/ u8 toyField_runnerOnFirst;
    /*0x1916*/ u8 toyField_runnerOnSecond;
    /*0x1917*/ u8 toyField_runnerOnThird;
    /*0x1918*/ u8 toyField_prevRunnerOn[4]; // toyField_runnerOn* at the start of the turn
    /*0x191C*/ s8 toyField_runnerBase0;
    /*0x191D*/ s8 toyField_runnerBase1;
    /*0x191E*/ s8 toyField_runnerBase2;
    /*0x191F*/ s8 toyField_runnerBase3;
    /*0x1920*/ E(u8, TOY_FIELD_RESULT) toyField_turnResult; // the result points are given for: ballResult, or a walk, strikeout or full set of panels
    /*0x1921*/ u8 toyField_runsScored;
    /*0x1922*/ u8 activeFielderSlot;
    /*0x1923*/ u8 minigameRelatedIndex;
    /*0x1924*/ u8 runnerNum;
    /*0x1925*/ u8 _1925; // bases drawn on the diamond map, never read
    /*0x1926*/ u8 toyField_firstPanelHitCode;
    /*0x1927*/ E(u8, TOY_FIELD_REEL_STATE) toyField_reelState[3]; // slot machine reels: 0 spinning, 1 slowing, 2 stopping, 3 stopped
    /*0x192A*/ u8 toyField_reelPos[3]; // symbol index 0..6 shown on each reel
    /*0x192D*/ E(u8, TOY_FIELD_SLOT_EVENT) toyField_slotEvent; // event awarded by the slot machine
    /*0x192E*/ u8 toyField_reelTarget[3]; // symbol each reel stops on
    /*0x1931*/ E(u8, TOY_FIELD_REEL_HUD_STAGE) toyField_reelHudStage[3];
    /*0x1934*/ u8 toyField_slotStage; // 0 spinning, 2 apply the event, 3 applied
    /*0x1935*/ union {
        struct {
            /*0x1935*/ s8 toyField_eventActor;
            /*0x1936*/ s8 toyField_eventVictim;
        };
        s8 toyField_eventPlayers[4];
    };
    /*0x1939*/ u8 toyField_coinsRemaining;
    /*0x193A*/ union {
        u8 coinState[100];
        E(u8, PP_BALL_STATE) pP_ballState[100];
    };
    /*0x199E*/ u8 toyField_coinLifetimeRow;
    /*0x199F*/ u8 panelHitInd;
    /*0x19A0*/ u8 toyField_pointsCountingInd; // displayed points are still counting down
    /*0x19A1*/ u8 _19A1;
    /*0x19A2*/ u8 toyField_basesLoadedTurns; // turns left of the bases loaded event
    /*0x19A3*/ u8 _19A3;
    /*0x19A4*/ bool TF_ballDespawnedInd;
    /*0x19A5*/ u8 toyField_walkupAnimPendingInd;
    /*0x19A6*/ u8 toyField_allHitsTurns; // turns left of the event that replaces every panel by a hit
    /*0x19A7*/ u8 _19A7; // set from minigameStartSwitcher, never read
    /*0x19A8*/ u8 challenge_minigame_haven_tWonYetIndicator;
    /*0x19A9*/ E(u8, END_SEQUENCE_PHASE) endSequencePhase;
    /*0x19AA*/ u8 newRecordInd;
    /*0x19AB*/ u8 charSoundGroupsLoadedInd;
    /*0x19AC*/ f32 lastKnownBallPosX;
    /*0x19B0*/ f32 lastKnownBallPosZ;
    /*0x19B4*/ s16 toyField_selectedTurns;
    /*0x19B6*/ s16 toyField_turnNumber;
    /*0x19B8*/ s16 TF_framesSinceHittingPanel;
    /*0x19BA*/ s16 toyField_allPanelsBonusFrames;
    /*0x19BC*/ s16 toyField_framesSinceTurnEndText;
    /*0x19BE*/ u8 toyField_roleRecord[MINIGAME_PLAYER_COUNT][2]; // per player: [0] last role, [1] turns in a row in it
    /*0x19C6*/ u8 toyField_turnPlayer;
    /*0x19C7*/ u8 toyField_newBatterInd; // the batter's actor has to be loaded
    /*0x19C8*/ u8 toyField_bouncePanelResult;
    /*0x19C9*/ E(u8, TOY_FIELD_RESULT) toyField_ballResult; // what the batted ball did
    /*0x19CA*/ u8 toyField_next_CoinsX2_TurnNumber;
    /*0x19CB*/ u8 toyField_pointMultiplier;
    /*0x19CC*/ u8 toyfield_waitFor_CoinsX2_AnimationToEnd;
    /*0x19CD*/ u8 toyField_runsAwardState; // 1 award the points, 2 awarded, 3 banner finished
    /*0x19CE*/ u8 toyField_allPanelsBonusState; // 0 none, 1..2 awarding, 3 done
    /*0x19CF*/ u8 toyField_allPanelsHitFrames;
    /*0x19D0*/ u8 toyField_turnPlayerRunsHomeInd;
    /*0x19D1*/ u8 _19D1;
    /*0x19D2*/ u16 charChangeFrames[MINIGAME_PLAYER_COUNT]; // frames since each slot's cursor last changed character
    /*0x19DA*/ E(s8, MINIGAME_SLOT_STATE) selectSlotState[MINIGAME_PLAYER_COUNT];
    /*0x19DE*/ E(u8, MINIGAME_CHAR_SELECT_STATE) charSelectState;
    /*0x19DF*/ u8 nextGameStatus;
    /*0x19E0*/ u8 charReselectInd;
    /*0x19E1*/ u8 selectMenuCursor;
    /*0x19E2*/ u8 _19E2; // only ever set to 0
    /*0x19E3*/ u8 extraOpponentCursor;
    /*0x19E4*/ u8 selectedDifficulty;
    /*0x19E5*/ u8 _19E5;
    /*0x19E6*/ u8 targetParticipantCount;
    /*0x19E7*/ u8 joinedPlayerCount;
    /*0x19E8*/ MinigameSelectSlot selectSlots[MINIGAME_PLAYER_COUNT];
    /*0x1A0C*/ s8 charLoadSlot;
    /*0x1A0D*/ u8 minExtraOpponents;
    /*0x1A0E*/ u8 maxExtraOpponents;
    /*0x1A0F*/ s8 charLoadQueue[MINIGAME_PLAYER_COUNT]; // slots waiting for their character model, -1 = empty
    /*0x1A13*/ u8 charLoadPending[MINIGAME_PLAYER_COUNT];
    /*0x1A17*/ u8 battingHandedness[MINIGAME_PLAYER_COUNT];
    /*0x1A1B*/ u8 charLoadStartedInd;
    /*0x1A1C*/ u8 menuMusicStartedInd;
    /*0x1A1D*/ u8 helpMenuResult; // MINIGAME_HELP_RESULT
    /*0x1A1E*/ u8 helpPage;
    /*0x1A1F*/ u8 helpPageDelay;
    /*0x1A20*/ u8 helpPageMode; // MINIGAME_HELP_MODE
    /*0x1A21*/ u8 helpPageCount;
    /*0x1A22*/ u8 helpPageDirLeft;
    /*0x1A23*/ u8 toyField_settingsRow;
    /*0x1A24*/ u8 toyField_inningOptions[2]; // [0] = innings option, inningLimit = [0] * 2 + 1
    /*0x1A26*/ s16 pointsReqToWin_challenge;
    /*0x1A28*/ s16 hudEventDelayFrames;
    /*0x1A2A*/ E(u8, MINI_GAME_ID) GameMode_MiniGame;
    /*0x1A2B*/ E(u8, MINIGAME_DIFFICULTY) soloMinigameDifficulty;
    /*0x1A2C*/ s8 loadedStadiumID;
    /*0x1A2D*/ u8 miniGameTurnCounter;
    /*0x1A2E*/ u8 bB_pitchesRemainingInTurn;
    /*0x1A2F*/ u8 bODRoundStartingNumPitches;
    /*0x1A30*/ u8 pad17[7];
    /*0x1A37*/ u8 winLossResult;
    /*0x1A38*/ u8 retryInd;
    /*0x1A39*/ u8 nextDifficultyInd;
    /*0x1A3A*/ E(u8, CCS_TIME_PHASE) ccs_timePhase;
    /*0x1A3B*/ u8 pauseInd;
    /*0x1A3C*/ u8 grandPrixInd;
    /*0x1A3D*/ u8 grandPrixFinalHumanCount;
    /*0x1A3E*/ u8 grandPrixFinalInd;
    /*0x1A3F*/ u8 grandPrixWonInd;
    /*0x1A40*/ u8 minigameInactiveInd;
    /*0x1A41*/ E(u8, MINIGAME_HUD_EVENT) hudEventType;
    /*0x1A42*/ u8 hudEventBannerActiveInd;
    /*0x1A43*/ u8 newRecordRank;
    /*0x1A44*/ u8 difficultyUnlockedInd;
    /*0x1A45*/ u8 grandPrixUnlockedInd;
    /*0x1A46*/ u8 grandPrixNewBestInd[2]; // [0]: a grand prix best record was beaten
    /*0x1A48*/ f32 wallBall_lastPitcherX;
    /*0x1A4C*/ f32 wallBall_lastPitcherZ;
    /*0x1A50*/ VecXZ wallBallWaitingLocations[MINIGAME_PLAYER_COUNT];
    /*0x1A70*/ s16 wallBallPitcherRotationCounter;
    /*0x1A72*/ s16 postBallStoppedCounter;
    /*0x1A74*/ s16 wallBallPitchPower;
    /*0x1A76*/ s16 wallBallPitchPowerRemaining;
    /*0x1A78*/ s16 _1A78; // only ever set to 0
    /*0x1A7A*/ s16 wallBall_noteBlockExtraPoints;
    /*0x1A7C*/ u8 wallBall_noteBlockRows[2]; // [0] this turn, [1] last turn
    /*0x1A7E*/ u8 wallBallRotatePitchersInd;
    /*0x1A7F*/ E(u8, WALL_BALL_GAME_STATE) wallBallGameState;
    /*0x1A80*/ u8 _1A80; // 0 at the start, 7 once the walls are chosen, never read
    /*0x1A81*/ bool ballStoppedBreakingWallsInd;
    /*0x1A82*/ u8 wallIndexTracker[7];
    /*0x1A89*/ u8 wallBall_hitNoteBlock;
    /*0x1A8A*/ u8 wallBall_hitBowserWall;
    /*0x1A8B*/ s8 wallBall_bowserWallIndex;
    /*0x1A8C*/ u8 wallBall_finishPitcherAnimInd;
    /*0x1A8D*/ u8 _1A8D;
    /*0x1A8E*/ s16 bOD_HitPowerOfEachChar[MINIGAME_PLAYER_COUNT];
    /*0x1A96*/ u8 bOD_celebrationAnimTimers[10];
    /*0x1AA0*/ u8 bODHistory[MINIGAME_PLAYER_COUNT][10];
    /*0x1AC8*/ u8 _1AC8; // only ever set to 0
    /*0x1AC9*/ u8 barrelBatter_BODPitchSelectionType;
    /*0x1ACA*/ u8 minigamePitchSpeedAdjustment;
    /*0x1ACB*/ u8 bOD_HRStreak;
    /*0x1ACC*/ u8 bODCharacterHRStreakTracker[MINIGAME_PLAYER_COUNT][2];
    /*0x1AD4*/ u8 bOD_hrFireworksLaunchedInd;
    /*0x1AD5*/ u8 bOD_KingBombInd;
    /*0x1AD6*/ u8 bODAngleIndexBasedOnHitPower;
    /*0x1AD7*/ u8 bOD_hitFinishedInd;
    /*0x1AD8*/ u8 bOD_kingBombTurn;
    /*0x1AD9*/ u8 bOD_kingBombInning;
    /*0x1ADA*/ u8 barrelBatterChargeMeter;
    /*0x1ADB*/ u8 barrelBatter_scoreCalculatedInd;
    /*0x1ADC*/ s8 barrelBatter_hitBarrelID;
    /*0x1ADD*/ u8 barrelBatter_barrelsHit;
    /*0x1ADE*/ u8 _1ADE[2];
    /*0x1AE0*/ ChainChompSprintStruct ccs;
    /*0x1B34*/ s16 pP_swingFrames[MINIGAME_PLAYER_COUNT]; // Piranha Panic, per player, up to pP_ballOwner
    /*0x1B3C*/ s16 pP_stateFrames[MINIGAME_PLAYER_COUNT];
    /*0x1B44*/ s16 pP_downFrames[MINIGAME_PLAYER_COUNT];
    /*0x1B4C*/ s16 _1B4C; // set to 60, never read
    /*0x1B4E*/ s16 _1B4E; // set to a big piranha time, never read
    /*0x1B50*/ s16 pP_hitCount[MINIGAME_PLAYER_COUNT];
    /*0x1B58*/ u8 pP_scoreEntries[MINIGAME_PLAYER_COUNT][10];
    /*0x1B80*/ u8 pP_scoreEntryCount[MINIGAME_PLAYER_COUNT];
    /*0x1B84*/ u8 pP_ballKind[50];
    /*0x1BB6*/ union {
        struct {
            /*0x1BB6*/ s8 pP_ballOwner[50];
            /*0x1BE8*/ s8 pP_ballTarget[50];
        };
        s8 pP_ballOwnerAndTarget[100];
    };
    /*0x1C1A*/ E(u8, BOOL) pP_heldBallGrowingInd[50]; // held balls pulse between two sizes
    /*0x1C4C*/ u8 pP_heldBallScaleFrames[50];
    /*0x1C7E*/ s8 pP_heldBalls[MINIGAME_PLAYER_COUNT][3];
    /*0x1C8A*/ u8 pP_spawnCount[MINIGAME_PLAYER_COUNT];
    /*0x1C8E*/ u8 pP_throwBall[MINIGAME_PLAYER_COUNT];
    /*0x1C92*/ s8 pP_throwDirection[MINIGAME_PLAYER_COUNT];
    /*0x1C96*/ u8 pP_unk1C96[4];
    /*0x1C9A*/ E(u8, PP_HIT_STATE) pP_hitState[MINIGAME_PLAYER_COUNT];
    /*0x1C9E*/ E(u8, BOOL) pP_targetedInd[MINIGAME_PLAYER_COUNT];
    /*0x1CA2*/ u8 pP_bigPiranhaPendingState; // 0 none, 2 the other plants have to leave first
    /*0x1CA3*/ E(u8, BOOL) pP_bigPiranhaActiveInd;
    /*0x1CA4*/ u8 pP_bigPiranhasSpawned;
    /*0x1CA5*/ E(u8, PP_CROUCH_STATE) pP_playerState[MINIGAME_PLAYER_COUNT];
    /*0x1CA9*/ E(u8, BOOL) pP_holeUsedInd[4]; // one per ball colour, kinds 0 to 3 (the big plant's kind 4 also writes here)
    /*0x1CAD*/ u8 pP_goalIndex[MINIGAME_PLAYER_COUNT];
    /*0x1CB1*/ u8 pP_timesHit[MINIGAME_PLAYER_COUNT]; // read by a star mission
    /*0x1CB5*/ u8 _1CB5[3];
    /*0x1CB8*/ VecXYZ starDashCollisionPushDelta[MINIGAME_PLAYER_COUNT];
    /*0x1CE8*/ SDFireBar sD_fireBars[4];
    /*0x1D48*/ f32 sD_fireBarExtent; // 0..1 while growing/shrinking
    /*0x1D4C*/ f32* sD_powerupSpeedFactor; // speed multiplier of the player holding a powerup
    /*0x1D50*/ s16 sD_coinSpawnTimer;
    /*0x1D52*/ s16 sD_starSpawnTimer;
    /*0x1D54*/ u16 sD_coinSpawnCount;
    /*0x1D56*/ s16 sD_starHolderFrames;
    /*0x1D58*/ s16 powerupHoldFrames;
    /*0x1D5A*/ s16 sD_stunFrames[MINIGAME_PLAYER_COUNT];
    /*0x1D62*/ s16 sD_fireBarFrames;
    /*0x1D64*/ s16 sD_fireBarAngles[4];
    /*0x1D6C*/ u8 sD_spawnedCoins;
    /*0x1D6D*/ union {
        u8 starDashStarHolder; // player slot, -1 = nobody
        s8 starDashStarHolderSigned;
    };
    /*0x1D6E*/ u8 starDashStunType[MINIGAME_PLAYER_COUNT]; // 0 none, 1 just hit, 2 stunned, 3 protected
    /*0x1D72*/ u8 starDashFireBarPhase; // 0 off, 1 growing, 2 out, 3 shrinking
    /*0x1D73*/ u8 sD_fireBarWave;
    /*0x1D74*/ s8 playerIDWithPowerup[2];
    /*0x1D76*/ s16 _1D76;
    /*0x1D78*/ u8 _1D78[4]; // indexed by a thwomp's owner, only ever set to 0
    /*0x1D7C*/ InputStruct aiInputs[MINIGAME_PLAYER_COUNT]; // synthetic pad input of AI-controlled players, read in place of g_Controls
    /*0x1DBC*/ u8 isAIControlled[MINIGAME_PLAYER_COUNT];
    /*0x1DC0*/ u8 ccs_aiControlledInd[MINIGAME_PLAYER_COUNT];
    /*0x1DC4*/ u8 portOfAIBeingProcessed[MINIGAME_PLAYER_COUNT];
    /*0x1DC8*/ u8 aiDrivenInputInd[MINIGAME_PLAYER_COUNT];
    /*0x1DCC*/ union {
        struct {
            /*0x1DCC*/ s16 ai_wbChargePower_bbSwingFrame;
            /*0x1DCE*/ u8 ai_wbThrowType_bbVertAngle;
            /*0x1DCF*/ u8 wallBallAISwitchVar;
            /*0x1DD0*/ s16 minigameAICountDownTillAction;
            /*0x1DD2*/ u8 _1DD2[6];
            /*0x1DD8*/ s16 _1DD8;
            /*0x1DDA*/ u8 _1DDA[18];
        };
        struct {
            /*0x1DCC*/ s16 bB_aiSwingFrame;
            /*0x1DCE*/ u16 bB_aiVertButton; // INPUT_BUTTON
            /*0x1DD0*/ s8 bB_aiSwingStage;
            /*0x1DD1*/ u8 bB_aiSwingChosenInd;
            /*0x1DD2*/ s8 bB_aiPrefersFewestBarrelsInd;
        };
        struct {
            /*0x1DCC*/ s16 bOD_aiChargeStartFrame; // AI starts holding A once the windup countdown reaches this
            /*0x1DCE*/ s16 bOD_aiReleaseLeadFrames; // AI releases A this many frames before the pitch becomes unhittable
            /*0x1DD0*/ E(u8, BOOL) bOD_aiDecidedInd; // bOD_BatterAI already ran for this pitch
        };
        ChainChompSprintAI ccsAI[MINIGAME_PLAYER_COUNT];
        PPAI pP_ai[MINIGAME_PLAYER_COUNT];
        SDAIState sD_aiState;
    };
    /*0x1DF4*/ union {
        struct {
            /*0x1DF4*/ u8 bOD_pitchTypeReadyInd; // the pitch roulette stopped, the pitch may start
            /*0x1DF5*/ E(u8, BARREL_BATTER_PITCH_NUM) bODPitchType;
            /*0x1DF6*/ u8 bOD_randomPitchInd; // the roulette landed on the random slot
            /*0x1DF7*/ u8 bOD_hrHudEvent; // set by a home run, cleared by the HUD
            /*0x1DF8*/ u8 _1DF8[4];
        };
        u8 hudPulseInd[MINIGAME_PLAYER_COUNT]; // star dash / piranha panic / toy field: per-player flag set by the game, cleared by the HUD
        s16 ccsDisplayedPoints[MINIGAME_PLAYER_COUNT]; // Chain Chomp Sprint
        s16 bB_totalPoints;        // Barrel Batter
    };
    /*0x1DFC*/ u8 ccs_biteHudPending[4]; // a runner was bitten by the chomp, the HUD plays its animation
    /*0x1E00*/ union {
        struct {
            /*0x1E00*/ u8 ccs_targetHudPending; // the chomp picked targets, the HUD marks them
            /*0x1E01*/ u8 _1E01[0x1E2C - 0x1E01];
        };
        struct {
            /*0x1E00*/ u8 _1E00_pad[2];
            /*0x1E02*/ u8 startMovieHudInd; // the game start HUD overlay exists
            /*0x1E03*/ u8 newRecordRow; // row of the new record in the top 5 table, 5 = none
            /*0x1E04*/ struct _MinigameResultsScene* resultsScene;
            /*0x1E08*/ u8 grandPrixRanks[MINIGAME_PLAYER_COUNT][2];
            /*0x1E10*/ s16 grandPrixPoints[6]; // solo player's points per grand prix game, indexed by GameMode_MiniGame - 1 (6 = GRAND_PRIX_ROUND_COUNT)
            /*0x1E1C*/ u8 grandPrixOrder[6]; // MINI_GAME_ID of each round, shuffled; 6 = GRAND_PRIX_ROUND_COUNT
            /*0x1E22*/ u8 grandPrixTotals[MINIGAME_PLAYER_COUNT]; // running grand prix points per player
            /*0x1E26*/ u8 grandPrixPrevTotals[MINIGAME_PLAYER_COUNT]; // totals before the current round
            /*0x1E2A*/ u8 grandPrixRound;
            /*0x1E2B*/ u8 _1E2B;
        };
    };
} MiniGameStruct; // size: 0x1E2C

extern MiniGameStruct g_Minigame;

typedef struct _BatterReachStruct {
    /*0x000*/ f32 HorizontalRangeNear;
    /*0x004*/ f32 HorizontalRangeFar;
    /*0x008*/ f32 VerticalRangeFront;
    /*0x00C*/ f32 VerticalRangeBack;
    /*0x010*/ f32 batOffsetFromBatterX;
    /*0x014*/ f32 batOffsetFromBatterZ;
    /*0x018*/ f32 BoxMoveSpeed;
    /*0x01C*/ f32 PitchingHeight;
    /*0x020*/ f32 TrimmedBat;
} BatterReachStruct; // size: 0x24

extern struct SoundCrowdEffects {
    /* 0x00 */ u32 seqDataBase;
    /* 0x04 */ u32 musicSeq;
    /* 0x08 */ u32 crowdSeq;
    /* 0x08 */ u32 _0C;
    /* 0x10 */ u32 crowdBuildUpVoice;
    /* 0x14 */ u32 crowdCheerVoice;
    /* 0x18 */ u32 ballInAirVoice;
    /* 0x1C */ u32 batterChargeVoice; // voice of the batter's charge-up shout
    /* 0x20 */ s16 currentTrack;
    /* 0x22 */ s16 prevTrack;
    /* 0x24 */ s16 musicFadeFrames;
    /* 0x26 */ E(u8, CROWD_REACTION_STAGE) crowdReactionStage;
    /* 0x27 */ u8 musicStopDelay;
    /* 0x28 */ u8 musicStoppingInd;
    /* 0x29 */ u8 _29;
    /* 0x2a */ u8 musicFadeState;
    /* 0x2b */ u8 hitSoundPending; // play the sound of the hit two frames after contact
    /* 0x2c */ u8 characterBankLoadStep;
    /* 0x2d */ u8 characterBankCharID;
    /* 0x2e */ u8 keepVsScreenTrack;
    /* 0x2f */ E(u8, BOOL) fadeInStarted;
    /* 0x30 */ u8 coinSoundCooldown;
    /* 0x31 */ u8 _31;
    /* 0x32 */ u8 scoutMissionMusicState;
    /* 0x33 */ u8 stadiumMusicResumeFrames;
    /* 0x34 */ u8 pitchSoundPlayed;
} sound_crowd_EffectsStruct; // size: 0x38

extern InputStruct g_Controls[];

typedef struct {
    /* 0x0 */ s16 framesInCurrentEvent;
    /* 0x2 */ u8 queue[5];
    /* 0x7 */ E(u8, HUD_BANNER) currentEvent;
    /* 0x8 */ E(u8, HUD_POPUP_CODE) hudPopupCode; // read and cleared by the scoreboard HUD: 1 perfect pitch, 2 or 3 hit contact, 4 big play
} HudEventQueue;

extern HudEventQueue g_HudEventQueue;

#include "game/match_setup/star_power_costs.h"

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
    /* 0x10 */ f32 _10; // _10 to _1C are set to 30 and 40 at the start of a game and never read
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1C;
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

#include "game/camera/camera_types.h" // inMemCamera, CamScript

typedef struct {
    /* 0x00 */ int strikes;
    /* 0x04 */ int balls;
    /* 0x08 */ int outs;
    /* 0x0C */ int storedOuts;
    /* 0x10 */ int forcedOutToEndInningInd;
    /* 0x14 */ int howRunnerReachedBase;
    /* 0x18 */ s16 runnerIndexForEachOutThisPitch[3];
    /* 0x1E */ s16 pitcherChargedWithWalk; // -1 = the current pitcher (never set to another)
    /* 0x20 */ u8 GameControls_StrikeBallBitVector;
    /* 0x21 */ u8 unused_21;
} inMemBallsStrikesOuts; // size: 0x24

typedef struct {
    /* 0x0000 */ VecXZ landingSpotLocation;
    /* 0x0008 */ VecXZ ballPickedUpCaught;
    /* 0x0010 */ VecXYZ deadballLastLoc;
    /* 0x001C */ s16 hitVerticalAngle;
    /* 0x001E */ sAng hitHorizontalAngle;
    /* 0x0020 */ s16 hitHorizontalPower;
    u8 _pad_0022[2];
    /* 0x0024 */ s32 playFrameCounter;
    /* 0x0028 */ s16 recordedFrames;
    /* 0x002A */ s16 battingTeamScore;
    /* 0x002C */ s16 battingTeamScoreAtStartOfPlay;
    /* 0x002E */ s16 runsScoredThisPlay;
    /* 0x0030 */ s16 fieldingTeamScore;
    /* 0x0032 */ s16 prevAtBatResult; // AT_BAT_RESULT
    /* 0x0034 */ s16 batterAnimFramesLeft;
    /* 0x0036 */ u8 replayInd;
    /* 0x0037 */ u8 atBatPitchThrown;
    /* 0x0038 */ u8 snapshotState; // 0 none, 1 requested, 2 taken
    /* 0x0039 */ E(u8, REPLAY_PENDING_STATE) replayPending;
    /* 0x003A */ u8 always0_loopReplayInd; // nonzero would restart the replay when it ends
    /* 0x003B */ u8 unused_playEndHandledInd;
    /* 0x003C */ u8 replayReason;
    /* 0x003D */ u8 replayArg;
    /* 0x003E */ u8 replayScenesEnabled; // set to 1 when a play starts and never cleared
    /* 0x003F */ u8 replayPort[2];
    /* 0x0041 */ u8 _0041[0x4634 - 0x41];   // not yet labelled
} g_Stats_s; // size: 0x4634

// 0x8088a7e4

#include "game/fielding/fielder_types.h"

// g_BallsStrikesOuts.howRunnerReachedBase
typedef enum _REACHED_BASE {
    /* 0x0 */ REACHED_BASE_TBD,
    /* 0x1 */ REACHED_BASE_ON_HIT,
    /* 0x2 */ REACHED_BASE_ON_ERROR,
    /* 0x3 */ REACHED_BASE_FIELDERS_CHOICE_ERROR,
} REACHED_BASE;

typedef enum _AT_BAT_RESULT {
    /* 0x00 */ AT_BAT_RESULT_NONE,
    /* 0x01 */ AT_BAT_RESULT_STRIKEOUT,
    /* 0x02 */ AT_BAT_RESULT_WALK,
    /* 0x03 */ AT_BAT_RESULT_HIT_BY_PITCH,
    /* 0x04 */ AT_BAT_RESULT_OUT,
    /* 0x05 */ AT_BAT_RESULT_CAUGHT_LINE_DRIVE,
    /* 0x06 */ AT_BAT_RESULT_CAUGHT,
    /* 0x07 */ AT_BAT_RESULT_SINGLE,
    /* 0x08 */ AT_BAT_RESULT_DOUBLE,
    /* 0x09 */ AT_BAT_RESULT_TRIPLE,
    /* 0x0A */ AT_BAT_RESULT_HOME_RUN,
    /* 0x0B */ AT_BAT_RESULT_ERROR,
    /* 0x0C */ AT_BAT_RESULT_FIELDERS_CHOICE,
    /* 0x0D */ AT_BAT_RESULT_BUNT,
    /* 0x0E */ AT_BAT_RESULT_SAC_FLY,
    /* 0x0F */ AT_BAT_RESULT_DOUBLE_PLAY,
    /* 0x10 */ AT_BAT_RESULT_CAUGHT_FOUL,
} AT_BAT_RESULT;

// storedInningInfo.abResultFinal and abResultTemporary: the at-bat's result in more detail than
// AT_BAT_RESULT, which is a separate set of codes.
typedef enum _DETAILED_RESULT {
    /* 0x00 */ DETAILED_RESULT_NONE,
    /* 0x01 */ DETAILED_RESULT_GRAND_SLAM,
    /* 0x02 */ DETAILED_RESULT_THREE_RUN_HOME_RUN,
    /* 0x03 */ DETAILED_RESULT_TWO_RUN_HOME_RUN,
    /* 0x04 */ DETAILED_RESULT_SOLO_HOME_RUN,
    /* 0x05 */ DETAILED_RESULT_INSIDE_THE_PARK_HOME_RUN, // the ball stayed in the park and the batter scored
    /* 0x06 */ DETAILED_RESULT_RBI_TRIPLE,
    /* 0x07 */ DETAILED_RESULT_RBI_DOUBLE,
    /* 0x08 */ DETAILED_RESULT_RBI_SINGLE,
    /* 0x09 */ DETAILED_RESULT_RBI_INFIELD_SINGLE,
    /* 0x0A */ DETAILED_RESULT_RBI_HIT_BASE_PENDING, // a hit; the base the batter earns is not settled yet
    /* 0x0B */ DETAILED_RESULT_TRIPLE,
    /* 0x0C */ DETAILED_RESULT_DOUBLE,
    /* 0x0D */ DETAILED_RESULT_SINGLE,
    /* 0x0E */ DETAILED_RESULT_INFIELD_SINGLE,
    /* 0x0F */ DETAILED_RESULT_HIT_BASE_PENDING, // the same with no run in
    /* 0x10 */ DETAILED_RESULT_FIELDERS_CHOICE_ERROR, // howRunnerReachedBase is REACHED_BASE_FIELDERS_CHOICE_ERROR
    /* 0x11 */ DETAILED_RESULT_SAC_FLY,
    /* 0x12 */ DETAILED_RESULT_FLY_OUT, // caught, launch angle above 0xA0 (14 degrees)
    /* 0x13 */ DETAILED_RESULT_LINE_OUT, // caught, launch angle up to 0xA0
    /* 0x14 */ DETAILED_RESULT_FORCE_OUT_AT_OTHER_BASE, // a runner was forced out, then the relay to first was too late
    /* 0x15 */ DETAILED_RESULT_GROUND_OUT,
    /* 0x16 */ DETAILED_RESULT_GROUND_BALL_TRIPLE_PLAY, // finished by the third or fourth fielder to hold the ball
    /* 0x17 */ DETAILED_RESULT_TRIPLE_PLAY,
    /* 0x18 */ DETAILED_RESULT_GROUND_BALL_DOUBLE_PLAY, // one out, then the relay to first for the second
    /* 0x19 */ DETAILED_RESULT_DOUBLE_PLAY,
    /* 0x1A */ DETAILED_RESULT_FLY_OUT_DOUBLE_PLAY, // caught, and a runner was put out before getting back to his base
    /* 0x1B */ DETAILED_RESULT_UNUSED_1B, // never set
    /* 0x1C */ DETAILED_RESULT_BUNT_SINGLE, // bases empty or two outs
    /* 0x1D */ DETAILED_RESULT_BUNT_OUT, // bases empty or two outs
    /* 0x1E */ DETAILED_RESULT_SQUEEZE_BUNT_SCORED,
    /* 0x1F */ DETAILED_RESULT_SQUEEZE_BUNT_OUT_AT_HOME,
    /* 0x20 */ DETAILED_RESULT_SQUEEZE_BUNT_CAUGHT,
    /* 0x21 */ DETAILED_RESULT_BUNT_RUNNER_ADVANCED,
    /* 0x22 */ DETAILED_RESULT_BUNT_RUNNER_NOT_ADVANCED, // the bunt was caught, or a runner was out
    /* 0x24 */ DETAILED_RESULT_STRIKEOUT_SWINGING = 0x24,
    /* 0x25 */ DETAILED_RESULT_STRIKEOUT_LOOKING,
    /* 0x26 */ DETAILED_RESULT_STRIKEOUT_MISSED_BUNT,
    /* 0x27 */ DETAILED_RESULT_STRIKEOUT_FOUL_BUNT,
    /* 0x28 */ DETAILED_RESULT_UNUSED_28, // set for PICKOFF_STEAL_CODE_UNUSED_4, which never happens
    /* 0x2A */ DETAILED_RESULT_WALK = 0x2A,
    /* 0x2B */ DETAILED_RESULT_HIT_BY_PITCH,
    /* 0x2C */ DETAILED_RESULT_FOUL, // also a foul bunt with fewer than two strikes
} DETAILED_RESULT;

// g_Pitcher.strikeOutOrWalk
typedef enum _AT_BAT_END {
    /* 0x0 */ AT_BAT_END_NONE,
    /* 0x1 */ AT_BAT_END_STRIKEOUT,
    /* 0x2 */ AT_BAT_END_WALK,
    /* 0x3 */ AT_BAT_END_HIT_BY_PITCH,
} AT_BAT_END;

// storedInningInfo.playResultCode: how the runners' part of the play resolved.
typedef enum _PLAY_RESULT_CODE {
    /* 0x0 */ PLAY_RESULT_CODE_NONE,
    /* 0x1 */ PLAY_RESULT_CODE_SAC_FLY_SCORED,
    /* 0x2 */ PLAY_RESULT_CODE_OUTFIELD_CATCH_FOR_OUT,
    /* 0xB */ PLAY_RESULT_CODE_ALL_RUNNERS_SAFE = 0xB,
    /* 0xC */ PLAY_RESULT_CODE_PLAY_ONGOING,
    /* 0xD */ PLAY_RESULT_CODE_FIELDERS_CHOICE,
    /* 0xE */ PLAY_RESULT_CODE_FOUL_BUNT_TWO_STRIKES,
    /* 0xF */ PLAY_RESULT_CODE_0F,
} PLAY_RESULT_CODE;

// storedInningInfo.baserunnerTrackingState
typedef enum _BASERUNNER_TRACKING {
    /* 0x0 */ BASERUNNER_TRACKING_NOT_STARTED,
    /* 0x1 */ BASERUNNER_TRACKING_WAITING,
    /* 0x2 */ BASERUNNER_TRACKING_COMPLETE,
} BASERUNNER_TRACKING;

// storedInningInfo.runnerForcedCd
typedef enum _RUNNER_FORCE_CODE {
    /* 0x0 */ RUNNER_FORCE_CODE_NONE,
    /* 0x1 */ RUNNER_FORCE_CODE_FORCED_TO_ADVANCE,
    /* 0x2 */ RUNNER_FORCE_CODE_REACHED_NEXT_BASE,
} RUNNER_FORCE_CODE;

// storedInningInfo.runnersTargetedWhileBatterForceable: otherwise the runner
// indices the throw could still retire, written as decimal digits (1, 23, 123).
#define RUNNERS_TARGETED_UNINITIALIZED (-1)
#define RUNNERS_TARGETED_NONE 0
#define RUNNERS_TARGETED_NOT_THROWN_TO_BASE 5

// One catch recorded during the play.
typedef struct _PlayCatchRecord {
    /* 0x0 */ s8 fielderIndex;
    /* 0x1 */ s8 outsDuringPossession;
    /* 0x2 */ s8 baseStandingOn;
} PlayCatchRecord; // size: 0x3

typedef struct _StoredInningInfo {
    /* 0x00 */ E(s16, DETAILED_RESULT) abResultFinal;
    /* 0x02 */ E(s16, DETAILED_RESULT) abResultTemporary; // may still change while the play goes on
    /* 0x04 */ s16 situation; // sac fly / area of the field the ball went to
    /* 0x06 */ E(s16, DETAILED_RESULT) abResultFinalHistory[5]; // [0] = previous batter
    /* 0x10 */ PlayCatchRecord catches[5];
    /* 0x1F */ s8 fielderWithBallIndex;
    /* 0x20 */ s16 runnersTargetedWhileBatterForceable;
    /* 0x22 */ s8 batterResultBase;
    /* 0x23 */ s8 tentativeBatterBase; // negative until the batter reaches it
    /* 0x24 */ E(u8, PLAY_RESULT_CODE) playResultCode;
    /* 0x25 */ s8 nRunnersForcedOut;
    /* 0x26 */ u8 rbisWaitingToBeAddedToScore;
    /* 0x27 */ E(u8, BASERUNNER_TRACKING) baserunnerTrackingState;
    /* 0x28 */ E(u8, RUNNER_FORCE_CODE) runnerForcedCd[3];
    /* 0x2B */ u8 strikeBallDigits[7];
    /* 0x32 */ s16 batterIDStored;
    /* 0x34 */ s16 inningPitchesCompleted;
    /* 0x36 */ u8 atBatResultHistory[5]; // AT_BAT_RESULT, [0] = latest
    /* 0x3B */ u8 fielderWithBallIndexStored;
    /* 0x3C */ u8 rbisWaitingToBeAddedToScoreStored;
    /* 0x3D */ u8 storedOuts;
    /* 0x3E */ u8 consecutiveHits;
    /* 0x3F */ u8 consecutiveHits2;
    /* 0x40 */ u8 consecutiveWalks;
    /* 0x41 */ u8 consecutiveHBP;
    /* 0x42 */ u8 consecutiveWalksOrHBP;
    /* 0x43 */ u8 _43;
    /* 0x44 */ s16 timesThroughLineup[TEAMS_PER_GAME];
    /* 0x48 */ s16 _48[2];
    /* 0x4C */ s16 pitchersUsed[TEAMS_PER_GAME];
    /* 0x50 */ struct {
        s16 lastPitcher;
        s16 nABs;
    } pitching[TEAMS_PER_GAME];
    /* 0x58 */ struct {
        s16 leader;
        s16 points;
    } mvp[TEAMS_PER_GAME];
    /* 0x60 */ u8 nBattersThisInning;
    /* 0x61 */ u8 nBattersThisInning2;
    /* 0x62 */ u8 nBattersThisInning2Stored;
    /* 0x63 */ u8 noHitterTracker[TEAMS_PER_GAME];
    /* 0x65 */ u8 consecutiveStrikeouts[TEAMS_PER_GAME];
    /* 0x67 */ u8 consecutiveABsWithOuts[TEAMS_PER_GAME];
    /* 0x69 */ u8 lastAtBatHadRunnerInScoringPosition[TEAMS_PER_GAME][10];
    /* 0x7D */ u8 inningOfFirstRun;
    /* 0x7E */ u8 firstRunHalfInningBottomInd;
    /* 0x7F */ u8 inningOfLastTie;
    /* 0x80 */ u8 lastTieHalfInningBottomInd;
    /* 0x81 */ u8 timesTied;
    /* 0x82 */ u8 inningOfComeback;
    /* 0x83 */ u8 lastComebackHalfInningBottomInd;
    /* 0x84 */ u8 comebackCount; // times a team went from behind or level to ahead within its half inning
    /* 0x85 */ u8 inningOfTieBroken;
    /* 0x86 */ u8 halfInningOfTieBroken;
    /* 0x87 */ u8 tiesBroken; // times a team broke a tie that stood when its half inning began
    /* 0x88 */ u8 inningOfGoAheadRun;
    /* 0x89 */ u8 halfInningOfGoAheadRun;
    /* 0x8A */ u8 walkOffInning; // inning in which the home team won with its last at bat, 0 when it did not
    /* 0x8B */ u8 _8B;
} StoredInningInfo; // size: 0x8C

extern StoredInningInfo storedInningInfo;

typedef struct {
    /* 0x0000 */ CamScript* script; // interpreter being run, &g_Camera.scripts[g_Camera.viewport]
    /* 0x0004 */ u8 _0004[0x240 - 0x4];   // not yet labelled
} CamScriptContext; // size: 0x240 (0x2AF4 in the symbol map: mwld's common-size inflation)

/* ==========================================================================
 *  Objects the symbol table names but nothing here typed until now.
 *  Layouts come from Ghidra's type export; both sizes cross-check exactly
 *  against config/GYQE01/game/symbols.txt, which is why they are here rather
 *  than living as raw addresses on the modding side.
 * ======================================================================== */

// symbols.txt: g_Scores .bss:0x000317C0 size 0xC8 -- matches this exactly.

typedef struct _GameScoresControlsStruct {
    /*0x000*/ s32 Inning;
    /*0x004*/ ScoreStruct scores[TEAMS_PER_GAME];
    /*0x050*/ ScoreStruct hits[TEAMS_PER_GAME];
    /*0x09C*/ s16 rbisWaitingToBeAddedToScore;
    /*0x09E*/ s16 inningRunsAtStartOfPlay;
    /*0x0A0*/ s16 battingTeamScoreAtStartOfPlay;
    /*0x0A2*/ s16 battingTeamScoreAtStartOfPrevPlay;
    /*0x0A4*/ s16 winnerCd; // 0/1 = winning team, 2 = tie
    /*0x0A6*/ s16 scoreDifference;
    /*0x0A8*/ u8 stealSuccesses[TEAMS_PER_GAME];
    /*0x0AA*/ u8 inningLimit;
    /*0x0AB*/ u8 maxNumberOfExtraInnings;
    E(u8, INNING_PHASE) inningPhase; // evaluateInningCondition: 0-5, later in the game is higher
    /*0x0AD*/ u8 halfInning;
    /*0x0AE*/ u8 lastLeadChangeInning;
    /*0x0AF*/ s8 startingPitcher[TEAMS_PER_GAME];
    /*0x0B1*/ s8 lastPitcher[TEAMS_PER_GAME];
    /*0x0B3*/ s8 winPitcherCandidate[TEAMS_PER_GAME];
    /*0x0B5*/ s8 lossPitcherCandidate[TEAMS_PER_GAME];
    /*0x0B7*/ s8 savePitcherCandidate[TEAMS_PER_GAME];
    /*0x0B9*/ u8 starterLeadState[TEAMS_PER_GAME]; // 0 none, 1 lead taken with the starter in, 2 with a reliever in
    /*0x0BB*/ u8 pitchersUsed[TEAMS_PER_GAME];
    /*0x0BD*/ u8 pitchersUsedWhenLeadTaken[TEAMS_PER_GAME];
    u8 _BF[2];
    /*0x0C1*/ u8 runsScoredLastPlay;
    /*0x0C2*/ u8 runsScoredThisPlay;
    u8 sideRetiredBannerQueued;
    /*0x0C4*/ u8 fairBallCallQueued; // HUD event 4, once per play
    /*0x0C5*/ u8 gameEndBannerQueued;
    u8 atBatTransitionsThisInning;
    /*0x0C7*/ u8 mercyThreshold;
} GameScoresControlsStruct; // size: 0xC8

// Owner headers of globals and functions declared here before; included last so
// they can use this header's types.
#include "game/replay/replay_inputs.h"
#include "game/data_only/gameplay_tables.h"
#include "game/match_setup/character_constants.h"
#include "game/batting/at_bat_results.h"
#include "game/stats/stat_lookups.h"
#include "game/match_setup/scene_skip.h"
#include "main/model/File_0x8001b80c.h"

#endif // !__UNKNOWN_HOMES_H_
