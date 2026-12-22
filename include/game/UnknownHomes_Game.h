#ifndef __UNKNOWN_HOMES_GAME_H_
#define __UNKNOWN_HOMES_GAME_H_

#include "mssbTypes.h"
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
#define PLAYERS_PER_TEAM (9)
#define TEAMS_PER_GAME (2)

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
    /*0x85*/ u8 trajectoryPushPull;
    /*0x86*/ u8 trajectoryHighLow;
    /*0x87*/ u8 captainStarHitPitch;
    /*0x88*/ E(u8, REGULAR_STAR_SWING) noncaptainStarSwing;
    /*0x89*/ E(u8, CHARACTER_CLASS) characterClass;
    /*0x8A*/ bool trimmedBat;
    /*0x8B*/ E(u8, BAT_CONTACT_TYPE) hitGeneralType;
    /*0x8C*/ u8 _8C;
    /*0x8D*/ u8 swingInd;
    /*0x8E*/ u8 isBunting;
    /*0x8F*/ E(u8, BUNT_STATUS) buntStatus;
    /*0x90*/ u8 missedBuntStatus;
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
    /*0x1A04*/ f32 ballDistanceFromBase[4];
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
    /*0x1BC1*/ u8 wallClearanceLevel; // how far past the wall the hit would land: 0 short of it, 1, 2, 3 well over
    /*0x1BC2*/ u8 thrownBallHasHitGround;
    /*0x1BC3*/ E(u8, HIT_TRAJECTORY) hitTrajectory;
    /*0x1BC4*/ E(u8, HIT_PLAY_TYPE) hitPlayType;
    /*0x1BC5*/ E(u8, HIT_SPEED_CLASS) hitSpeedClass;
    /*0x1BC6*/ u8 ballInitialHitDoneInd;
    /*0x1BC7*/ u8 howFoulTheBallWillBe;
    /*0x1BC8*/ u8 unused_fairFoulOverride; // would force the call: 1 foul, 2 fair
    /*0x1BC9*/ E(u8, BallStateE) ballState;
    /*0x1BCA*/ u8 ballIsLooseInd_unused;
    /*0x1BCB*/ u8 IsAntichemistryThrow;
    /*0x1BCC*/ u8 hitWallInd;
    /*0x1BCD*/ u8 homeRunClassification;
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
    /*0x1BDA*/ u8 bobbleLocation_1fair_2foul;
    /*0x1BDB*/ u8 _1BDB;
    /*0x1BDC*/ u8 homeRunInd;
    /*0x1BDD*/ s8 ballZoneWhenCaught;
    /*0x1BDE*/ u8 ballStoppingCode1ReallySlow2Stopped;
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
    /*0x12E*/ s16 pickOffLoc; // 4noThrow/5Steal;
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
    /*0x166*/ u8 warioWaluStarAnimationStage;
    /*0x167*/ u8 warioWaluStarPitchRightLeft;
    /*0x168*/ u8 peachDaisyStarAnimationOn;
    /*0x169*/ u8 peachDaisyAnimationHappened;
    /*0x16A*/ u8 anyCurveInput;
    /*0x16B*/ u8 bulletPitchStageCode;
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
    /*0x178*/ u16 cpu_heldButtons[2]; // per team: buttons the script is holding
    /*0x17C*/ frame_t cpu_inputDuration[2]; // per team: frames left to hold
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
    /*0x19C*/ u8 menuGraphicsLoaded; // practice_loadAllGraphics finished for the current practice menu screen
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
    /*0x1AA*/ u8 transitioningIndicator; // the player skipped ahead from the pause menu
    /*0x1AB*/ u8 baserunningActiveRunners[4]; // g_Runners[0..3] enabled in baserunning practice
    /*0x1AF*/ u8 returnToPracticeMenuState;
    /*0x1B0*/ u8 homeRunWaitSkipped; // A/Start pressed during the home run wait
    /*0x1B1*/ u8 progressNeedsSave; // a level was newly completed; memory card write pending
    /*0x1B2*/ u8 levelCompleted[4][4]; // [selectedPracticeType][practiceLevel]
    /*0x1C2*/ s8 instructionNumber;
    /*0x1C3*/ u8 skipPracticeFrameInd; // the script is paused or waiting for A
    /*0x1C4*/ u8 practice_runner_countInputForMashing;
    /*0x1C5*/ u8 practice_fielding_enableSprinting;
    /*0x1C6*/ u8 scriptedSwingMode; // set by script opcode 0x33: 0 off, 1..3 forced swing variants (batter.c)
    /*0x1C7*/ u8 completionMenuActive;
    /*0x1C8*/ u8 goalReachedInd; // goalProgress reached guidedPracticeThresholds
    /*0x1C9*/ u8 attemptCountedInd; // this play already counted toward goalProgress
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
    /*0x1D4*/ u8 loadingGuidedPractice; // a guided message is on screen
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
    /*0x1E4*/ u8 fieldingPlayStatus; // 0 pending, 1 counted, 2 timed out
    /*0x1E5*/ u8 _1E5; // only written, by fn_3_B777C
    /*0x1E6*/ u8 _1E6;
    /*0x1E7*/ u8 _1E7; // 0x1E7-0x1EB: only written, by baserunningPracticeResetTutorialState
    /*0x1E8*/ u8 _1E8;
    /*0x1E9*/ u8 _1E9;
    /*0x1EA*/ u8 _1EA;
    /*0x1EB*/ u8 _1EB;
    /*0x1EC*/ u8 _1EC; // the pitcher never starts his windup in baserunning practice while this is 0; only ever cleared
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

typedef struct _GameControlsStruct {
    /*0x000*/ int homeTeamInd;
    /*0x004*/ int teamBatting;
    /*0x008*/ int teamFielding;
    /*0x00C*/ int battingTeamIsHome;  // side at bat: 0 away (top), 1 home; indexes scores[], battingOrder[]
    /*0x010*/ int fieldingTeamIsHome; // the other side
    /*0x014*/ u32 AIDifficulty0Special3Weak[2];
    /*0x01C*/ u32 _1C[2];
    /*0x024*/ LogoInfoStruct logo[2];
    /*0x03C*/ int battingOrderAndPositionMapping[2][10][2]; // first Pair Is Pitcher
    /*0x0DC*/ int currentBatterPerTeam[2];
    /*0x0E4*/ u32 runnerAIInd[2];
    /*0x0EC*/ u32 teamPort[2]; // controller port
    /*0x0F4*/ s32 Team_CaptainRosterLoc[2];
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
    /*0x129*/ u8 EventTriggers_GameHasStarted;
    /*0x12A*/ u8 playBatterWalkupAnimation;
    /*0x12B*/ u8 playersResetPending; // the next pitch puts everyone back on their starting spots (the screen faded out)
    /*0x12C*/ u8 playersJustReset;    // playersResetPending was set when this pitch was prepared
    /*0x12D*/ u8 hudElementLoadingInd;
    /*0x12E*/ u8 hudHiddenBetweenPlays;
    /*0x12F*/ u8 _12F;
    /*0x130*/ E(u8, WIN_TYPE) winType;
    /*0x131*/ u8 pausesThisHalfInning[2];
    /*0x133*/ u8 pausesThisAtBat[2];
    /*0x135*/ u8 writeOnly_always0;
    /*0x136*/ u8 writeOnly_always0_2;
    /*0x137*/ s8 playOverFadeOutStarted;
    /*0x138*/ u8 playOver;
    /*0x139*/ u8 playOverInd;
    /*0x13A*/ u8 walkOffWinInd;
    /*0x13B*/ u8 gameOverInd;
    /*0x13C*/ u8 scoutFlag_VsScreenInd;
    /*0x13D*/ u8 humanMvpInd; // a human player won the MVP in a single-player game of 5 innings or more
    /*0x13E*/ u8 teamIsCPU[2];
    /*0x140*/ u8 pitcherAIInd[2];
    /*0x142*/ u8 teamAIInd[2];
    /*0x144*/ u8 autoFielding[2];
    /*0x146*/ u8 batterAIInd[2];
    /*0x148*/ u8 autoRunningInd[2];
    /*0x14A*/ u8 TeamStars[2];
    /*0x14C*/ u8 IsStarChance;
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

typedef struct _SomeStarDashStruct {
    /*0x000*/ s16 _0[2];
    /*0x004*/ u8 _4[6];
    /*0x00A*/ u8 _pad_A[2]; // 2 bytes of padding for f32 alignment
    /*0x00C*/ f32 _A;
    /*0x00E*/ u8 pad[24];
} SomeStarDashStruct; // size: 0x28

typedef struct _UnkStarDashFloatStruct {
    /*0x000*/ f32 _0;
    /*0x004*/ f32 _4;
    /*0x008*/ f32 _8;
    /*0x00C*/ f32 _C;
    /*0x010*/ f32 _10;
    /*0x014*/ f32 _14;
    /*0x018*/ f32 _18;
    /*0x01C*/ f32 _1C;
    /*0x020*/ s16 _20;
} UnkStarDashFloatStruct; // size: 0x22

typedef struct _MaybeWallBallStruct {
    /*0x000*/ f32 _0; // start of wall ball struct?
    /*0x004*/ f32 _4;
    /*0x008*/ f32 zPositionOfSomeWall;
    /*0x00C*/ f32 _C;
    /*0x010*/ f32 _10;
    /*0x014*/ f32 _14;
    /*0x018*/ f32 _18;
    /*0x01C*/ f32 _1C;
    /*0x020*/ f32 _20;
    /*0x024*/ s16 _24;
    /*0x026*/ s16 _26;
    /*0x028*/ u8 _28;
    /*0x029*/ u8 coinGenerationCategory;
    /*0x02A*/ u8 coinRelated[26];
} MaybeWallBallStruct; // size: 0x44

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
    /*0x024*/ f32 velo_bounceUpOnBlowUp;
    /*0x028*/ f32 _28;
    /*0x02C*/ s16 animationCounter;
    /*0x02E*/ s16 delayUntilBlownUp;
    /*0x030*/ E(u8, BB_BARREL_STATE) barrelState;
    /*0x031*/ E(u8, BB_BARREL_COLOUR) barrelColour;
    /*0x032*/ u8 replacingBarrelInd;
    /*0x033*/ u8 pad;
} BB_barrelStruct; // size: 0x34

typedef struct _UnkStructMinigame {
    /*0x000*/ VecXYZ _0;
    /*0x00C*/ VecXYZ _C;
    /*0x018*/ s32 _18;
    /*0x01C*/ s32 _1C;
    /*0x020*/ u8 pad4[28];
    /*0x03C*/ s32 _3C;
    /*0x040*/ u8 _40[4];
    /*0x044*/ VecXYZ _44;
    /*0x050*/ VecXYZ _50;
    /*0x05C*/ VecXYZ _5C;
} UnkStructMinigame; // size: 0x68

typedef struct _MiniGameControlStruct {
    /*0x000*/ s8 characterIndex[4];
    /*0x004*/ u8 _4;
    /*0x005*/ u8 _5;
    /*0x006*/ u8 _6;
    /*0x007*/ u8 _7;
    /*0x008*/ u8 _8;
    /*0x009*/ u8 _9;
    /*0x00A*/ u8 _A;
    /*0x00B*/ u8 _B;
    /*0x00C*/ u8 battingHandedness[4];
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
    /*0x000*/ s8 characterIndex[4];
    /*0x004*/ u8 charID[4]; // CharID of each participant's character, 0xFF = none
    /*0x008*/ u8 superstarBoostInd[4]; // stats boosted by superstarStatBonus
    /*0x00C*/ E(u8, BOOL) aiControlledInd[4];
    /*0x010*/ u8 aiStrength[4];
    /*0x014*/ s8 playOrder[4]; // shuffled participant order
    /*0x018*/ s8 _18[4];
    /*0x01C*/ u8 rank[4]; // 1 = first, ties share a rank
    /*0x020*/ u8 rankCopy[4]; // rank as computed when the minigame ended
    /*0x024*/ u8 batterInd[4]; // slot is currently batting
    /*0x028*/ s8 participantSlot[4]; // player slot of the n-th participant (toy field: [0] pitcher, [1..2] fielders)
    /*0x02C*/ s8 fielderIndex[4];
    /*0x030*/ s8 runnerPlayerIndex[4]; // player slot of each runner
    /*0x034*/ s8 playerRunnerIndex[4]; // runner index of each player slot
} MinigamePlayerSlots; // size: 0x38

/* Shared by Star Dash, Chain Chomp Sprint and the pitching machine. */
typedef struct _MinigamePowerupStruct {
    /*0x000*/ VecXYZ pos;
    /*0x00C*/ VecXYZ _0C;
    /*0x018*/ f32 basePathPos; // Chain Chomp Sprint: same units as fractionalBasesRan
    /*0x01C*/ s16 timer;
    /*0x01E*/ E(u8, BOOL) activeInd;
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
    /*0x006*/ s8 _6;
    /*0x007*/ s8 decisionDelay;
} ChainChompSprintAI; // size: 0x8

/*foul	1
caught	2
groundRuleDouble	4
homerun	6	*/
typedef enum _TOY_FIELD_RESULT {
    TOY_FIELD_RESULT_FOUL = 1,
    TOY_FIELD_RESULT_CAUGHT = 2,
    TOY_FIELD_RESULT_SINGLE = 3, // 3..6 advance runners (result - 2) bases
    TOY_FIELD_RESULT_GROUND_RULE_DOUBLE = 4,
    TOY_FIELD_RESULT_TRIPLE = 5,
    TOY_FIELD_RESULT_HOMERUN = 6,
    TOY_FIELD_RESULT_WALK = 7,
    TOY_FIELD_RESULT_HIT_BY_PITCH = 8,
    // 9/10 spawn coins, 11 and 12 are still unidentified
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

typedef enum _WALL_BALL_GAME_STATE {
    WALL_BALL_GAME_STATE_CALCULATE_NEW_WALLS = 0,
    WALL_BALL_GAME_STATE_DROP_IN_NEW_WALLS = 1,
    WALL_BALL_GAME_STATE_PITCH_OR_WAITING_FOR_PITCH = 2
} WALL_BALL_GAME_STATE;

typedef struct _MiniGameStruct {
    /*0x000*/ u8 _0;
    /*0x001*/ u8 _1;
    /*0x002*/ u8 _2;
    /*0x003*/ u8 _3;
    /*0x004*/ u8 _4;
    /*0x005*/ u8 _5;
    /*0x006*/ u8 _6;
    /*0x007*/ u8 _7;
    /*0x008*/ u8 _8;
    /*0x009*/ u8 _9;
    /*0x00A*/ u8 _A;
    /*0x00B*/ u8 _B;
    /*0x00C*/ u8 _C;
    /*0x00D*/ u8 _D;
    /*0x00E*/ u8 _E;
    /*0x00F*/ u8 _F;
    /*0x010*/ u8 _10;
    /*0x011*/ u8 _11;
    /*0x012*/ u8 _12;
    /*0x013*/ u8 _13;
    /*0x014*/ u8 _14;
    /*0x015*/ u8 _15;
    /*0x016*/ u8 _16;
    /*0x017*/ u8 _17;
    /*0x018*/ u8 _18;
    /*0x019*/ u8 _19;
    /*0x01A*/ u8 _1A;
    /*0x01B*/ u8 _1B;
    /*0x01C*/ s16 _1C;
    /*0x01E*/ s16 _1E;
    /*0x020*/ u8 _20;
    /*0x021*/ u8 _21;
    /*0x022*/ u8 _22;
    /*0x023*/ u8 _23;
    /*0x024*/ u8 _24;
    /*0x025*/ u8 _25;
    /*0x026*/ u8 _26;
    /*0x027*/ u8 _27;
    /*0x028*/ u8 _28;
    /*0x029*/ u8 _29;
    /*0x02A*/ u8 _2A;
    /*0x02B*/ u8 _2B;
    /*0x02C*/ u8 _2C;
    /*0x02D*/ u8 _2D;
    /*0x02E*/ u8 _2E;
    /*0x02F*/ u8 _2F;
    /*0x030*/ u8 _30;
    /*0x031*/ u8 _31;
    /*0x032*/ u8 _32;
    /*0x033*/ u8 _33;
    /*0x034*/ s8 chasedPlayer;
    /*0x035*/ u8 _35[3];
    /*0x038*/ f32 _38;
    /*0x03C*/ f32 _3C;
    /*0x040*/ f32 _40[4];
    /*0x050*/ s16 _50;
    /*0x052*/ s16 _52;
    /*0x054*/ s16 _54;
    /*0x056*/ s16 _56;
    /*0x058*/ s16 _58;
    /*0x05A*/ s16 _5A[4];
    /*0x062*/ u8 _62;
    /*0x063*/ u8 _63;
    /*0x064*/ u8 _64;
    /*0x065*/ u8 _65;
    /*0x066*/ u8 _66;
    /*0x067*/ u8 _67;
    /*0x068*/ u8 _68;
    /*0x069*/ u8 _69;
    /*0x06A*/ u8 _6A;
    /*0x06B*/ u8 _6B[5];
    /*0x070*/ u8 _70[26];
    /*0x08A*/ s16 _8A[8];
    /*0x09A*/ u8 _9A[14];
    /*0x0A8*/ f32 _A8;
    /*0x0AC*/ f32 _AC;
    /*0x0B0*/ f32 _B0;
    /*0x0B4*/ f32 _B4;
    /*0x0B8*/ f32 _B8;
    /*0x0BC*/ f32 _BC;
    /*0x0C0*/ f32 _C0;
    /*0x0C4*/ s32 _C4;

    /*0x0CA*/ SomeStarDashStruct _CA;
    /*0x0F2*/ SomeStarDashStruct _F2;
    /*0x11A*/ SomeStarDashStruct _11A;
    /*0x142*/ SomeStarDashStruct _142;
    /*0x16A*/ SomeStarDashStruct _16A;
    /*0x192*/ SomeStarDashStruct _192;
    /*0x1BA*/ SomeStarDashStruct _1BA;
    /*0x1E2*/ SomeStarDashStruct _1E2;
    /*0x20A*/ SomeStarDashStruct _20A;
    /*0x230*/ s16 _230;
    /*0x232*/ s16 _232[2];
    /*0x236*/ u8 _236[2];
    /*0x238*/ UnkStarDashFloatStruct _238;
    /*0x25A*/ SomeStarDashStruct _25A;
    /*0x282*/ SomeStarDashStruct _282;
    /*0x2AA*/ SomeStarDashStruct _2AA;
    /*0x2D2*/ SomeStarDashStruct _2D2;
    /*0x2FA*/ SomeStarDashStruct _2FA;
    /*0x322*/ SomeStarDashStruct _322;
    /*0x34A*/ u8 pad[2];
    /*0x34E*/ u8 _34E[40];
    /*0x376*/ u8 _376[40];
    /*0x39E*/ u8 _39E[40];
    /*0x3C6*/ u8 _3C6[40];
    /*0x3EE*/ u8 _3EE[40];
    /*0x416*/ u8 _416[40];
    /*0x43E*/ u8 _43E[40];
    /*0x466*/ u8 _466[40];
    /*0x48E*/ u8 _48E[40];
    /*0x4B6*/ u8 _4B6[40];
    /*0x4DE*/ u8 _4DE[40];
    /*0x506*/ u8 _506[40];
    /*0x52E*/ u8 _52E[40];
    /*0x556*/ u8 _556[40];
    /*0x57E*/ u8 _57E[40];
    /*0x5A6*/ u8 _5A6[40];
    /*0x5CE*/ u8 _5CE[40];
    /*0x5F6*/ u8 _5F6[40];
    /*0x61E*/ u8 _61E[40];
    /*0x646*/ u8 _646[40];
    /*0x66E*/ u8 _66E[40];
    /*0x696*/ u8 _696[40];
    /*0x6BE*/ u8 _6BE[40];
    /*0x6E6*/ u8 _6E6[2];
    /*0x6E8*/ f32 _6E8;
    /*0x6EC*/ f32 _6EC;
    /*0x6F0*/ f32 _6F0;
    /*0x6F4*/ f32 _6F4;
    /*0x6F8*/ f32 _6F8;
    /*0x6FC*/ f32 _6FC;
    /*0x700*/ f32 _700;
    /*0x704*/ f32 _704;
    /*0x708*/ f32 _708;
    /*0x70C*/ f32 _70C;
    /*0x710*/ f32 _710;
    /*0x714*/ f32 _714;
    /*0x718*/ u8 pad2[12];
    /*0x724*/ s16 _724;
    /*0x726*/ s16 _726;
    /*0x728*/ s16 _728;
    /*0x72A*/ u8 _72A;
    /*0x72B*/ u8 _72B;
    /*0x72C*/ MaybeWallBallStruct wallBallStruct;
    /*0x770*/ u8 _770[16];
    /*0x780*/ u8 _780;
    /*0x781*/ u8 _781;
    /*0x782*/ u8 _782;
    /*0x783*/ u8 _783;
    /*0x784*/ u8 _784;
    /*0x785*/ u8 _785;
    /*0x786*/ u8 _786;
    /*0x787*/ u8 _787;
    /*0x788*/ u8 _788;
    /*0x789*/ u8 _789;
    /*0x78A*/ u8 _78A;
    /*0x78B*/ u8 _78B;
    /*0x78C*/ u8 _78C;
    /*0x78D*/ u8 _78D;
    /*0x78E*/ u8 _78E;
    /*0x78F*/ u8 _78F;
    /*0x790*/ u8 _790;
    /*0x791*/ u8 _791;
    /*0x792*/ u8 _792;
    /*0x793*/ u8 _793;
    /*0x794*/ u8 _794;
    /*0x795*/ u8 _795;
    /*0x796*/ u8 _796;
    /*0x797*/ u8 _797;
    /*0x798*/ u8 _798;
    /*0x799*/ u8 _799;
    /*0x79A*/ u8 _79A;
    /*0x79B*/ u8 _79B;
    /*0x79C*/ u8 _79C;
    /*0x79D*/ u8 _79D;
    /*0x79E*/ u8 _79E;
    /*0x79F*/ u8 _79F;
    /*0x7A0*/ u8 _7A0;
    /*0x7A1*/ u8 _7A1;
    /*0x7A2*/ u8 _7A2;
    /*0x7A3*/ u8 _7A3;
    /*0x7A4*/ u8 _7A4;
    /*0x7A5*/ u8 _7A5;
    /*0x7A6*/ u8 _7A6;
    /*0x7A7*/ u8 _7A7;
    /*0x7A8*/ u8 _7A8;
    /*0x7A9*/ u8 _7A9;
    /*0x7AA*/ u8 _7AA;
    /*0x7AB*/ u8 _7AB;
    /*0x7AC*/ u8 _7AC;
    /*0x7AD*/ u8 _7AD;
    /*0x7AE*/ u8 _7AE;
    /*0x7AF*/ u8 _7AF;
    /*0x7B0*/ u8 _7B0;
    /*0x7B1*/ u8 _7B1;
    /*0x7B2*/ u8 _7B2;
    /*0x7B3*/ u8 _7B3;
    /*0x7B4*/ u8 _7B4;
    /*0x7B5*/ u8 _7B5;
    /*0x7B6*/ u8 _7B6;
    /*0x7B7*/ u8 _7B7;
    /*0x7B8*/ u8 _7B8;
    /*0x7B9*/ u8 _7B9;
    /*0x7BA*/ u8 _7BA;
    /*0x7BB*/ u8 _7BB;
    /*0x7BC*/ u8 _7BC;
    /*0x7BD*/ u8 _7BD;
    /*0x7BE*/ u8 _7BE;
    /*0x7BF*/ u8 _7BF;
    /*0x7C0*/ u8 _7C0;
    /*0x7C1*/ u8 _7C1;
    /*0x7C2*/ u8 _7C2;
    /*0x7C3*/ u8 _7C3;
    /*0x7C4*/ u8 _7C4;
    /*0x7C5*/ u8 _7C5;
    /*0x7C6*/ u8 _7C6;
    /*0x7C7*/ u8 _7C7;
    /*0x7C8*/ u8 _7C8;
    /*0x7C9*/ u8 _7C9;
    /*0x7CA*/ u8 _7CA;
    /*0x7CB*/ u8 _7CB;
    /*0x7CC*/ u8 _7CC;
    /*0x7CD*/ u8 _7CD;
    /*0x7CE*/ u8 _7CE;
    /*0x7CF*/ u8 _7CF;
    /*0x7D0*/ u8 _7D0;
    /*0x7D1*/ u8 _7D1;
    /*0x7D2*/ u8 _7D2;
    /*0x7D3*/ u8 _7D3;
    /*0x7D4*/ u8 _7D4;
    /*0x7D5*/ u8 _7D5;
    /*0x7D6*/ u8 _7D6;
    /*0x7D7*/ u8 _7D7;
    /*0x7D8*/ u8 _7D8;
    /*0x7D9*/ u8 _7D9;
    /*0x7DA*/ u8 _7DA;
    /*0x7DB*/ u8 _7DB;
    /*0x7DC*/ u8 _7DC;
    /*0x7DD*/ u8 _7DD;
    /*0x7DE*/ u8 _7DE;
    /*0x7DF*/ u8 _7DF;
    /*0x7E0*/ u8 _7E0;
    /*0x7E1*/ u8 _7E1;
    /*0x7E2*/ u8 _7E2;
    /*0x7E3*/ u8 _7E3;
    /*0x7E4*/ u8 _7E4;
    /*0x7E5*/ u8 _7E5;
    /*0x7E6*/ u8 _7E6;
    /*0x7E7*/ u8 _7E7;
    /*0x7E8*/ u8 _7E8;
    /*0x7E9*/ u8 _7E9;
    /*0x7EA*/ u8 _7EA;
    /*0x7EB*/ u8 _7EB;
    /*0x7EC*/ u8 _7EC;
    /*0x7ED*/ u8 _7ED;
    /*0x7EE*/ u8 _7EE;
    /*0x7EF*/ u8 _7EF;
    /*0x7F0*/ u8 _7F0;
    /*0x7F1*/ u8 _7F1;
    /*0x7F2*/ u8 _7F2;
    /*0x7F3*/ u8 _7F3;
    /*0x7F4*/ u8 _7F4;
    /*0x7F5*/ u8 _7F5;
    /*0x7F6*/ u8 _7F6;
    /*0x7F7*/ u8 _7F7;
    /*0x7F8*/ u8 _7F8;
    /*0x7F9*/ u8 _7F9;
    /*0x7FA*/ u8 _7FA;
    /*0x7FB*/ u8 _7FB;
    /*0x7FC*/ u8 _7FC;
    /*0x7FD*/ u8 _7FD;
    /*0x7FE*/ u8 _7FE;
    /*0x7FF*/ u8 _7FF;
    /*0x800*/ u8 _800;
    /*0x801*/ u8 _801;
    /*0x802*/ u8 _802;
    /*0x803*/ u8 _803;
    /*0x804*/ u8 _804;
    /*0x805*/ u8 _805;
    /*0x806*/ u8 _806;
    /*0x807*/ u8 _807;
    /*0x808*/ u8 _808;
    /*0x809*/ u8 _809;
    /*0x80A*/ u8 _80A;
    /*0x80B*/ u8 _80B;
    /*0x80C*/ u8 _80C;
    /*0x80D*/ u8 _80D;
    /*0x80E*/ u8 _80E;
    /*0x80F*/ u8 _80F;
    /*0x810*/ u8 _810;
    /*0x811*/ u8 _811;
    /*0x812*/ u8 _812;
    /*0x813*/ u8 _813;
    /*0x814*/ u8 _814;
    /*0x815*/ u8 _815;
    /*0x816*/ u8 _816;
    /*0x817*/ u8 _817;
    /*0x818*/ u8 _818;
    /*0x819*/ u8 _819;
    /*0x81A*/ u8 _81A;
    /*0x81B*/ u8 _81B;
    /*0x81C*/ u8 _81C;
    /*0x81D*/ u8 _81D;
    /*0x81E*/ u8 _81E;
    /*0x81F*/ u8 _81F;
    /*0x820*/ u8 _820;
    /*0x821*/ u8 _821;
    /*0x822*/ u8 _822;
    /*0x823*/ u8 _823;
    /*0x824*/ u8 _824;
    /*0x825*/ u8 _825;
    /*0x826*/ u8 _826;
    /*0x827*/ u8 _827;
    /*0x828*/ u8 _828;
    /*0x829*/ u8 _829;
    /*0x82A*/ u8 _82A;
    /*0x82B*/ u8 _82B;
    /*0x82C*/ u8 _82C;
    /*0x82D*/ u8 _82D;
    /*0x82E*/ u8 _82E;
    /*0x82F*/ u8 _82F;
    /*0x830*/ u8 _830;
    /*0x831*/ u8 _831;
    /*0x832*/ u8 _832;
    /*0x833*/ u8 _833;
    /*0x834*/ u8 _834;
    /*0x835*/ u8 _835;
    /*0x836*/ u8 _836;
    /*0x837*/ u8 _837;
    /*0x838*/ u8 _838;
    /*0x839*/ u8 _839;
    /*0x83A*/ u8 _83A;
    /*0x83B*/ u8 _83B;
    /*0x83C*/ u8 _83C;
    /*0x83D*/ u8 _83D;
    /*0x83E*/ u8 _83E;
    /*0x83F*/ u8 _83F;
    /*0x840*/ u8 _840;
    /*0x841*/ u8 _841;
    /*0x842*/ u8 _842;
    /*0x843*/ u8 _843;
    /*0x844*/ u8 _844;
    /*0x845*/ u8 _845;
    /*0x846*/ u8 _846;
    /*0x847*/ u8 _847;
    /*0x848*/ u8 _848;
    /*0x849*/ u8 _849;
    /*0x84A*/ u8 _84A;
    /*0x84B*/ u8 _84B;
    /*0x84C*/ u8 _84C;
    /*0x84D*/ u8 _84D;
    /*0x84E*/ u8 _84E;
    /*0x84F*/ u8 _84F;
    /*0x850*/ u8 _850;
    /*0x851*/ u8 _851;
    /*0x852*/ u8 _852;
    /*0x853*/ u8 _853;
    /*0x854*/ u8 _854;
    /*0x855*/ u8 _855;
    /*0x856*/ u8 _856;
    /*0x857*/ u8 _857;
    /*0x858*/ u8 _858;
    /*0x859*/ u8 _859;
    /*0x85A*/ u8 _85A;
    /*0x85B*/ u8 _85B;
    /*0x85C*/ s16 _85C;
    /*0x85E*/ u8 wallBallWall2Pos;
    /*0x85F*/ u8 pad3;
    /*0x860*/ BB_barrelStruct barrels[15];
    /*0xB6C*/ UnkStructMinigame _B6C;
    /*0xBD4*/ VecXYZ _BD4;
    /*0xBE0*/ f32 _BE0;
    /*0xBE4*/ f32 _BE4;
    /*0xBE8*/ s16 _BE8;
    /*0xBEA*/ s16 _BEA;
    /*0xBEC*/ u8 _BEC;
    /*0xBED*/ u8 _BED;
    /*0xBEE*/ u8 _BEE;
    /*0xBEF*/ u8 _BEF[62];
    /*0xC2D*/ u8 _C2D[7];
    /*0xC34*/ s16 _C34;
    /*0xC36*/ s16 _C36;
    /*0xC38*/ u8 _C38;
    /*0xC39*/ u8 _C39[52];
    /*0xC6D*/ u8 _C6D[64];
    /*0xCAD*/ u8 _CAD;
    /*0xCAE*/ u8 pad4[2];
    /*0xCB0*/ MinigamePowerupStruct powerup;
    /* Minigame coin/collectible pool. The wallBall_* names are wall_ball.c's
     * single-element views of the same arrays. */
    /*0xCD0*/ union {
        VecXYZ wallBall_coinCoordinates;
        VecXYZ coinPos[100];
    };
    /*0x1180*/ union {
        VecXYZ wallBall_coinVelocity;
        VecXYZ coinVelocity[100];
    };
    /*0x1630*/ f32 coinBasePathPos[100]; // Chain Chomp Sprint
    /*0x17C0*/ u32 minigameElapsedFrames;
    /*0x17C4*/ u32 minigameFramesRemaining;
    /*0x17C8*/ union {
        s16 wallBall_coinsVisibleFrameCounter;
        s16 coinFrameCounter[100];
    };
    /*0x1890*/ s16 miniGameCurrentPoints[4];
    /*0x1898*/ s16 miniGameLatestPoints[4];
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
    /*0x18BC*/ s16 minigamePoints_current_Latest[4][2];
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
    /*0x190B*/ u8 turnOverStatus;
    /*0x190C*/ u8 turnNumberWithinRound;
    /*0x190D*/ u8 toyField_maxOuts;
    /*0x190E*/ u8 _190E;
    /*0x190F*/ u8 _190F;
    /*0x1910*/ u8 toyField_outsRemaining;
    /*0x1911*/ u8 _1911;
    /*0x1912*/ u8 pointsTargetReachedInd;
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
    /*0x1920*/ E(u8, TOY_FIELD_RESULT) toyFieldBallStateResult2;
    /*0x1921*/ u8 toyField_runsScored;
    /*0x1922*/ u8 activeFielderSlot;
    /*0x1923*/ u8 minigameRelatedIndex;
    /*0x1924*/ u8 runnerNum;
    /*0x1925*/ u8 _1925;
    /*0x1926*/ u8 toyFieldStateInd_collisionRelated;
    /*0x1927*/ u8 toyField_reelState[3]; // slot machine reels: 0 spinning, 1 slowing, 2 stopping, 3 stopped
    /*0x192A*/ u8 toyField_reelPos[3]; // symbol index 0..6 shown on each reel
    /*0x192D*/ u8 toyField_slotEvent; // event awarded by the slot machine
    /*0x192E*/ u8 toyField_reelTarget[3]; // symbol each reel stops on
    /*0x1931*/ u8 toyField_reelHudStage[3];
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
        u8 wallBall_coinsVisibleInd;
        u8 coinState[100];
    };
    /*0x199E*/ u8 _199E;
    /*0x199F*/ u8 panelHitInd;
    /*0x19A0*/ u8 toyField_pointsCountingInd; // displayed points are still counting down
    /*0x19A1*/ u8 _19A1;
    /*0x19A2*/ u8 _19A2;
    /*0x19A3*/ u8 _19A3;
    /*0x19A4*/ bool TF_ballDespawnedInd;
    /*0x19A5*/ u8 _19A5;
    /*0x19A6*/ u8 _19A6;
    /*0x19A7*/ u8 _19A7;
    /*0x19A8*/ u8 challenge_minigame_haven_tWonYetIndicator;
    /*0x19A9*/ u8 endSequencePhase;
    /*0x19AA*/ u8 newRecordInd;
    /*0x19AB*/ u8 _19AB;
    /*0x19AC*/ f32 lastKnownBallPosX;
    /*0x19B0*/ f32 lastKnownBallPosZ;
    /*0x19B4*/ s16 toyField_selectedTurns;
    /*0x19B6*/ s16 toyField_turnNumber;
    /*0x19B8*/ s16 TF_framesSinceHittingPanel;
    /*0x19BA*/ s16 toyField_turnEndFrames;
    /*0x19BC*/ s16 _19BC;
    /*0x19BE*/ u8 toyField_roleRecord[4][2]; // per player: [0] last role, [1] turns in a row in it
    /*0x19C6*/ u8 toyField_turnPlayer;
    /*0x19C7*/ u8 _19C7;
    /*0x19C8*/ u8 maybeTFCollisionResultState;
    /*0x19C9*/ E(u8, TOY_FIELD_RESULT) toyFieldBallStateResult;
    /*0x19CA*/ u8 toyField_next_CoinsX2_TurnNumber;
    /*0x19CB*/ u8 toyField_pointMultiplier;
    /*0x19CC*/ u8 toyfield_waitFor_CoinsX2_AnimationToEnd;
    /*0x19CD*/ u8 _19CD;
    /*0x19CE*/ u8 toyField_turnEndState; // 0 playing, 1..2 awarding, 3 done
    /*0x19CF*/ u8 _19CF;
    /*0x19D0*/ u8 _19D0;
    /*0x19D1*/ u8 _19D1;
    /*0x19D2*/ u16 charChangeFrames[4]; // frames since each slot's cursor last changed character
    /*0x19DA*/ s8 selectSlotState[4];
    /*0x19DE*/ u8 charSelectState;
    /*0x19DF*/ u8 nextGameStatus;
    /*0x19E0*/ u8 charReselectInd;
    /*0x19E1*/ u8 selectMenuCursor;
    /*0x19E2*/ u8 _19E2;
    /*0x19E3*/ u8 extraOpponentCursor;
    /*0x19E4*/ u8 selectedDifficulty;
    /*0x19E5*/ u8 _19E5;
    /*0x19E6*/ u8 targetParticipantCount;
    /*0x19E7*/ u8 joinedPlayerCount;
    /*0x19E8*/ MinigameSelectSlot selectSlots[4];
    /*0x1A0C*/ s8 charLoadSlot;
    /*0x1A0D*/ u8 minExtraOpponents;
    /*0x1A0E*/ u8 maxExtraOpponents;
    /*0x1A0F*/ s8 charLoadQueue[4]; // slots waiting for their character model, -1 = empty
    /*0x1A13*/ u8 charLoadPending[4];
    /*0x1A17*/ u8 battingHandedness[4];
    /*0x1A1B*/ u8 charLoadStartedInd;
    /*0x1A1C*/ u8 menuMusicStartedInd;
    /*0x1A1D*/ u8 helpMenuResult; // 0 = none, 1 = start, 2 = back
    /*0x1A1E*/ u8 helpPage;
    /*0x1A1F*/ u8 helpPageDelay;
    /*0x1A20*/ u8 helpPageMode;
    /*0x1A21*/ u8 helpPageCount;
    /*0x1A22*/ u8 helpPageDirLeft;
    /*0x1A23*/ u8 toyField_settingsRow;
    /*0x1A24*/ u8 toyField_inningOptions[2]; // [0] = innings option, inningLimit = [0] * 2 + 1
    /*0x1A26*/ s16 pointsReqToWin_challenge;
    /*0x1A28*/ s16 someGraphicFrameCountdown;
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
    /*0x1A3A*/ u8 ccs_timePhase;
    /*0x1A3B*/ u8 pauseInd;
    /*0x1A3C*/ u8 grandPrixInd;
    /*0x1A3D*/ u8 grandPrixFinalHumanCount;
    /*0x1A3E*/ u8 grandPrixFinalInd;
    /*0x1A3F*/ u8 grandPrixWonInd;
    /*0x1A40*/ u8 minigameInactiveInd;
    /*0x1A41*/ u8 hudEventType;
    /*0x1A42*/ u8 bODRelated;
    /*0x1A43*/ u8 newRecordRank;
    /*0x1A44*/ u8 difficultyUnlockedInd;
    /*0x1A45*/ u8 grandPrixUnlockedInd;
    /*0x1A46*/ u8 grandPrixNewBestInd[2]; // [0]: a grand prix best record was beaten
    /*0x1A48*/ f32 wallBallSomeXPos;
    /*0x1A4C*/ f32 wallBallSomeZPos;
    /*0x1A50*/ f32 wallBallWaitingLocations[8];
    /*0x1A70*/ s16 wallBallPitcherRotationCounter;
    /*0x1A72*/ s16 postBallStoppedCounter;
    /*0x1A74*/ s16 wallBallPitchPower;
    /*0x1A76*/ s16 wallBallPitchPowerRemaining;
    /*0x1A78*/ s16 _1A78;
    /*0x1A7A*/ s16 wallBall_UnknownAlways0;
    /*0x1A7C*/ u8 wallBallSpecialWallPos;
    /*0x1A7D*/ u8 _1A7D;
    /*0x1A7E*/ u8 wallBallRotatePitchersInd;
    /*0x1A7F*/ E(u8, WALL_BALL_GAME_STATE) wallBallGameState;
    /*0x1A80*/ u8 _1A80;
    /*0x1A81*/ bool ballStoppedBreakingWallsInd;
    /*0x1A82*/ u8 wallIndexTracker[7];
    /*0x1A89*/ u8 wallBall_hitNoteBlock;
    /*0x1A8A*/ u8 wallBall_hitBowserWall;
    /*0x1A8B*/ s8 wallBall_bowserWallIndex;
    /*0x1A8C*/ u8 _1A8C[2];
    /*0x1A8E*/ s16 bOD_HitPowerOfEachChar[4];
    /*0x1A96*/ u8 bOD_celebrationAnimTimers[10];
    /*0x1AA0*/ u8 bODHistory[4][10];
    /*0x1AC8*/ u8 bODRelated2;
    /*0x1AC9*/ u8 barrelBatter_BODPitchSelectionType;
    /*0x1ACA*/ u8 minigamePitchSpeedAdjustment;
    /*0x1ACB*/ u8 bOD_HRStreak;
    /*0x1ACC*/ u8 bODCharacterHRStreakTracker[4][2];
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
    /*0x1B34*/ s16 pP_swingFrames[4]; // Piranha Panic, per player (PPState names the same bytes)
    /*0x1B3C*/ s16 pP_stateFrames[4];
    /*0x1B44*/ s16 pP_downFrames[4];
    /*0x1B4C*/ s16 _1B4C;
    /*0x1B4E*/ s16 _1B4E;
    /*0x1B50*/ s16 _1B50;
    /*0x1B52*/ u8 _1B52[6];
    /*0x1B58*/ u8 _1B58;
    /*0x1B59*/ u8 _1B59;
    /*0x1B5A*/ u8 _1B5A;
    /*0x1B5B*/ u8 _1B5B;
    /*0x1B5C*/ u8 _1B5C;
    /*0x1B5D*/ u8 _1B5D;
    /*0x1B5E*/ u8 _1B5E;
    /*0x1B5F*/ u8 _1B5F;
    /*0x1B60*/ u8 _1B60;
    /*0x1B61*/ u8 _1B61;
    /*0x1B62*/ u8 _1B62[30];
    /*0x1B80*/ u8 _1B80[4];
    /*0x1B84*/ u8 _1B84[1];
    /*0x1B85*/ u8 _1B85[49];
    /*0x1BB6*/ u8 _1BB6;
    /*0x1BB7*/ u8 _1BB7;
    /*0x1BB8*/ u8 _1BB8;
    /*0x1BB9*/ u8 _1BB9;
    /*0x1BBA*/ u8 _1BBA;
    /*0x1BBB*/ u8 _1BBB;
    /*0x1BBC*/ u8 _1BBC;
    /*0x1BBD*/ u8 _1BBD;
    /*0x1BBE*/ u8 _1BBE;
    /*0x1BBF*/ u8 _1BBF;
    /*0x1BC0*/ u8 _1BC0;
    /*0x1BC1*/ u8 _1BC1;
    /*0x1BC2*/ u8 _1BC2;
    /*0x1BC3*/ u8 _1BC3;
    /*0x1BC4*/ u8 _1BC4;
    /*0x1BC5*/ u8 _1BC5;
    /*0x1BC6*/ u8 _1BC6;
    /*0x1BC7*/ u8 _1BC7;
    /*0x1BC8*/ u8 _1BC8;
    /*0x1BC9*/ u8 _1BC9;
    /*0x1BCA*/ u8 _1BCA;
    /*0x1BCB*/ u8 _1BCB;
    /*0x1BCC*/ u8 _1BCC;
    /*0x1BCD*/ u8 _1BCD;
    /*0x1BCE*/ u8 _1BCE;
    /*0x1BCF*/ u8 _1BCF;
    /*0x1BD0*/ u8 _1BD0;
    /*0x1BD1*/ u8 _1BD1;
    /*0x1BD2*/ u8 _1BD2;
    /*0x1BD3*/ u8 _1BD3;
    /*0x1BD4*/ u8 _1BD4;
    /*0x1BD5*/ u8 _1BD5;
    /*0x1BD6*/ u8 _1BD6[18];
    /*0x1BE8*/ u8 _1BE8[50];
    /*0x1C1A*/ u8 _1C1A[50];
    /*0x1C4C*/ u8 _1C4C[50];
    /*0x1C7E*/ u8 _1C7E;
    /*0x1C7F*/ u8 _1C7F;
    /*0x1C80*/ u8 _1C80;
    /*0x1C81*/ u8 _1C81[9];
    /*0x1C8A*/ u8 _1C8A[4];
    /*0x1C8E*/ u8 _1C8E[4];
    /*0x1C92*/ u8 pP_throwDirection[4]; // Piranha Panic, per player
    /*0x1C96*/ u8 pP_unk1C96[4];
    /*0x1C9A*/ u8 pP_hitState[4];
    /*0x1C9E*/ u8 _1C9E;
    /*0x1C9F*/ u8 _1C9F;
    /*0x1CA0*/ u8 _1CA0[2];
    /*0x1CA2*/ u8 _1CA2;
    /*0x1CA3*/ u8 _1CA3;
    /*0x1CA4*/ u8 _1CA4;
    /*0x1CA5*/ u8 _1CA5[4];
    /*0x1CA9*/ u8 _1CA9;
    /*0x1CAA*/ u8 _1CAA;
    /*0x1CAB*/ u8 _1CAB;
    /*0x1CAC*/ u8 _1CAC;
    /*0x1CAD*/ u8 _1CAD[4];
    /*0x1CB1*/ u8 _1CB1[7];
    /*0x1CB8*/ VecXYZ starDashCollisionPushDelta[4];
    /*0x1CE8*/ VecXYZ _1CE8;
    /*0x1CF4*/ VecXYZ _1CF4;
    /*0x1D00*/ u8 _1D00[4];
    /*0x1D04*/ VecXYZ _1D04;
    /*0x1D10*/ VecXYZ _1D10;
    /*0x1D1C*/ VecXYZ _1D1C;
    /*0x1D28*/ VecXYZ _1D28;
    /*0x1D34*/ VecXYZ _1D34;
    /*0x1D40*/ f32 _1D40;
    /*0x1D44*/ f32 _1D44;
    /*0x1D48*/ f32 _1D48;
    /*0x1D4C*/ f32 starDashRelated_0_5Or1_5;
    /*0x1D50*/ s16 _1D50;
    /*0x1D52*/ s16 _1D52;
    /*0x1D54*/ s16 _1D54;
    /*0x1D56*/ s16 _1D56;
    /*0x1D58*/ s16 powerupHoldFrames;
    /*0x1D5A*/ s16 _1D5A;
    /*0x1D5C*/ u8 _1D5C[6];
    /*0x1D62*/ s16 _1D62;
    /*0x1D64*/ s16 _1D64;
    /*0x1D66*/ s16 _1D66;
    /*0x1D68*/ s16 _1D68;
    /*0x1D6A*/ s16 _1D6A;
    /*0x1D6C*/ u8 _1D6C;
    /*0x1D6D*/ union {
        u8 starDashStarHolder; // player slot, -1 = nobody
        s8 starDashStarHolderSigned;
    };
    /*0x1D6E*/ u8 starDashStunType[4];
    /*0x1D72*/ u8 starDashFireBarPhase;
    /*0x1D73*/ u8 _1D73;
    /*0x1D74*/ s8 playerIDWithPowerup[2];
    /*0x1D76*/ s16 _1D76;
    /*0x1D78*/ u8 _1D78;
    /*0x1D79*/ u8 _1D79;
    /*0x1D7A*/ u8 _1D7A;
    /*0x1D7B*/ u8 _1D7B;
    /*0x1D7C*/ InputStruct aiInputs[4]; // synthetic pad input of AI-controlled players, read in place of g_Controls
    /*0x1DBC*/ u8 isAIControlled[4];
    /*0x1DC0*/ u8 ccs_aiControlledInd[4];
    /*0x1DC4*/ u8 portOfAIBeingProcessed[4];
    /*0x1DC8*/ u8 aiDrivenInputInd[4];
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
        ChainChompSprintAI ccsAI[4];
    };
    /*0x1DEC*/ f32 _1DEC;
    /*0x1DF0*/ f32 _1DF0;
    /*0x1DF4*/ union {
        struct {
            /*0x1DF4*/ u8 bOD_pitchTypeReadyInd; // the pitch roulette stopped, the pitch may start
            /*0x1DF5*/ E(u8, BARREL_BATTER_PITCH_NUM) bODPitchType;
            /*0x1DF6*/ u8 bOD_randomPitchInd; // the roulette landed on the random slot
            /*0x1DF7*/ u8 bOD_hrHudEvent; // set by a home run, cleared by the HUD
            /*0x1DF8*/ u8 _1DF8[4];
        };
        u8 hudPulseInd[4]; // star dash / piranha panic / toy field: per-player flag set by the game, cleared by the HUD
        s16 ccsDisplayedPoints[4]; // Chain Chomp Sprint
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
            /*0x1E08*/ u8 grandPrixRanks[4][2];
            /*0x1E10*/ s16 grandPrixPoints[6];
            /*0x1E1C*/ u8 grandPrixOrder[6]; // MINI_GAME_ID of each round, shuffled
            /*0x1E22*/ u8 grandPrixTotals[4]; // running grand prix points per player
            /*0x1E26*/ u8 grandPrixPrevTotals[4]; // totals before the current round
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
    /* 0x26 */ u8 crowdReactionStage;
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
    /* 0x33 */ u8 resumeStadiumMusic;
    /* 0x34 */ u8 pitchSoundPlayed;
} sound_crowd_EffectsStruct; // size: 0x38

extern InputStruct g_Controls[];

typedef struct {
    /* 0x0 */ s16 framesInCurrentEvent;
    /* 0x2 */ u8 queue[5];
    /* 0x7 */ u8 currentEvent;
    /* 0x8 */ u8 hudPopupCode; // read and cleared by the scoreboard HUD: 1 perfect pitch, 2/3 hit contact, 4 big play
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
    /* 0x46 */ u8 aiLevelScaled[2]; // AIDifficulty0Special3Weak on a 0-255 scale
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
    /* 0x61 */ u8 batterAILeftRightInput;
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
    /* 0x71 */ u8 aiUsedStarSwingInd[2]; // per team, cleared every half inning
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

typedef struct {
    /* 0x000 */ s16 _0000;
    /* 0x002 */ u16 _0002;
    /* 0x004 */ s16 _0004[3];
    /* 0x00A */ s16 _000A[2];
    /* 0x00E */ s16 _000E;
    /* 0x010 */ s16 _0010;
    /* 0x012 */ u8 _0012;
    /* 0x013 */ u8 _0013;
    /* 0x014 */ u8 _0014;
    /* 0x015 */ u8 _0015;
    artificial_padding(0x15, 0x18, u8);
    /* 0x018 */ VecXYZ _0018;
    /* 0x0024 */ VecXYZ _0024;
    /* 0x030 */ VecXYZ _030;
    /* 0x03C */ VecXYZ _03C[10];
    /* 0x0B4 */ VecXYZ _0B4;
    /* 0x0C0 */ f32 _0C0;
    /* 0x0C4 */ VecXYZ _0C4;
    /* 0x0D0 */ f32 _0D0;
    /* 0x0D4 */ f32 _0D4;
    /* 0x0D8 */ f32 _0D8;
    /* 0x0DC */ f32 _0DC;
    /* 0x0E0 */ s16 _0E0;
    /* 0x0E2 */ u8 _0E2;
    /* 0x0E3 */ u8 _0E3;
    /* 0x0E4 */ VecXYZ _0E4;
    /* 0x0F0 */ VecXYZ _0F0;
    /* 0x0FC */ VecXYZ _0FC;
    /* 0x108 */ VecXYZ _108;
    /* 0x114 */ f32 _114;
    /* 0x118 */ s16 _118;
    /* 0x11A */ s16 _11A;
    /* 0x11C */ u8 _11C;
    artificial_padding(0x11C, 0xa50, u8);
    /* 0xA50 */ int _A50;
    artificial_padding(0xa50, 0xa74, int);
    /* 0xA74 */ s16 _A74;
    /* 0xA76 */ s16 _A76;
    /* 0xA78 */ s16 _A78;
    /* 0xA7A */ s16 _A7A;
    /* 0xA7C */ s16 _A7C;
    /* 0xA7E */ s16 _A7E;
    /* 0xA80 */ s16 _A80;
    /* 0xA82 */ s16 _A82;
    /* 0xA84 */ s16 _A84[4];
    /* 0xA8C */ s16 _A8C[4];
    /* 0xA94 */ s16 _A94;
    /* 0xA96 */ s16 _A96;
    /* 0xA98 */ s16 _A98;
    /* 0xA9A */ s16 _A9A;
    /* 0xA9C */ s16 _A9C;
    /* 0xA9E */ s16 _A9E;
    /* 0xAA0 */ s16 _AA0;
    /* 0xAA2 */ s16 _AA2;
    /* 0xAA4 */ s16 _AA4;
    /* 0xAA6 */ s16 _AA6;
    artificial_padding(0xaa6, 0xab4, u16);
    /* 0xAB4 */ u8 _AB4;
    /* 0xAB5 */ u8 _AB5;
    /* 0xAB6 */ u8 _AB6;
    /* 0xAB7 */ u8 _AB7;
    /* 0xAB8 */ u8 _AB8;
    /* 0xAB9 */ u8 _AB9;
    /* 0xABA */ u8 _ABA;
    /* 0xABB */ u8 _ABB[4];
    /* 0xABF */ u8 _ABF;
    /* 0xAC0 */ u8 _AC0[4];
    /* 0xAC4 */ u8 _AC4;
    /* 0xAC5 */ u8 _AC5;
    /* 0xAC6 */ u8 _AC6;
    artificial_padding(0xac6, 0xac8, u8);
    /* 0xAC8 */ u8 _AC8;
    /* 0xAC9 */ u8 _AC9;
    /* 0xACA */ u8 _ACA;
    artificial_padding(0xaca, 0xad8, u8);
    /* 0xAD8 */ u8 _AD8;
    artificial_padding(0xad8, 0x2810, u8);
    /* 0x2810 */ s16 _2810;
    /* 0x2812 */ s16 _2812;
    /* 0x2814 */ s16 _2814;
    /* 0x2816 */ s16 _2816;
    /* 0x2818 */ u8 _2818;
    /* 0x2819 */ u8 _2819;
    /* 0x281A */ u8 _281A;
    /* 0x281C */ VecXYZ _281C;
    /* 0x2828 */ VecXYZ _2828;
    /* 0x2834 */ f32 _2834;
    /* 0x2838 */ s16 _2838;
    /* 0x283A */ s16 _283A;
    /* 0x283C */ s16 _283C;
    /* 0x283E */ u8 _283E;
    /* 0x283F */ u8 _283F;
    /* 0x2840 */ VecXYZ _2840;
    /* 0x284C */ VecXYZ _284C;
    /* 0x2858 */ VecXYZ _2858;
    artificial_padding(0x2860, 0x2870, f32);
    /* 0x2870 */ f32 _2870;
    /* 0x2874 */ f32 _2874;
    /* 0x2878 */ f32 _2878;
    /* 0x287C */ f32 _287C;
    /* 0x2880 */ f32 _2880;
    /* 0x2884 */ VecXYZ _2884;
    /* 0x2890 */ VecXYZ _2890;
    /* 0x289C */ s16 _289C;
    /* 0x289E */ s16 _289E;
    /* 0x28A0 */ s16 _28A0;
    artificial_padding(0x28A0, 0x28a6, s16);
    /* 0x28A6 */ u8 _28A6;
    /* 0x28A7 */ u8 _28A7;
    /* 0x28A8 */ u8 _28A8;
    /* 0x28A9 */ u8 _28A9;
    /* 0x28AA */ u8 _28AA[0x28B0 - 0x28AA]; // not yet labelled; g_Camera's common .bss slot is 0x28B0
} inMemCamera; // size: 0x28B0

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
    /* 0x0034 */ s16 _0034;
    /* 0x0036 */ u8 replayInd;
    /* 0x0037 */ u8 atBatPitchThrown;
    /* 0x0038 */ u8 snapshotState; // 0 none, 1 requested, 2 taken
    /* 0x0039 */ u8 replayPending;
    /* 0x003A */ u8 _003A;
    /* 0x003B */ u8 _003B;
    /* 0x003C */ u8 replayReason;
    /* 0x003D */ u8 replayArg;
    /* 0x003E */ u8 _003E;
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
    /* 0x44 */ s16 timesThroughLineup[2];
    /* 0x48 */ s16 _48[2];
    /* 0x4C */ s16 pitchersUsed[2];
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
    /* 0x63 */ u8 noHitterTracker[2];
    /* 0x65 */ u8 consecutiveStrikeouts[2];
    /* 0x67 */ u8 consecutiveABsWithOuts[2];
    /* 0x69 */ u8 lastAtBatHadRunnerInScoringPosition[2][10];
    /* 0x7D */ u8 inningOfFirstRun;
    /* 0x7E */ u8 firstRunHalfInningBottomInd;
    /* 0x7F */ u8 inningOfLastTie;
    /* 0x80 */ u8 lastTieHalfInningBottomInd;
    /* 0x81 */ u8 comebackCounter;
    /* 0x82 */ u8 inningOfComeback;
    /* 0x83 */ u8 lastComebackHalfInningBottomInd;
    /* 0x84 */ u8 comebackCounter2;
    /* 0x85 */ u8 inningOfLeadTakenBack;
    /* 0x86 */ u8 halfInningOfLeadTakenBack;
    /* 0x87 */ u8 leadsTakenBack;
    /* 0x88 */ u8 inningOfGoAheadRun;
    /* 0x89 */ u8 halfInningOfGoAheadRun;
    /* 0x8A */ u8 goAheadRunOccurrences;
    /* 0x8B */ u8 _8B;
} StoredInningInfo; // size: 0x8C

extern StoredInningInfo storedInningInfo;

typedef struct {
    /* 0x0000 */ struct CamScript* activeScript;
    /* 0x0004 */ u8 _0004[0x240 - 0x4];   // not yet labelled
} lbl_3_common_bss_DE94_s; // size: 0x240 (0x2AF4 in the symbol map: mwld's common-size inflation)

/* ==========================================================================
 *  Objects the symbol table names but nothing here typed until now.
 *  Layouts come from Ghidra's type export; both sizes cross-check exactly
 *  against config/GYQE01/game/symbols.txt, which is why they are here rather
 *  than living as raw addresses on the modding side.
 * ======================================================================== */

// symbols.txt: g_Scores .bss:0x000317C0 size 0xC8 -- matches this exactly.

typedef struct _GameScoresControlsStruct {
    /*0x000*/ s32 Inning;
    /*0x004*/ ScoreStruct scores[2];
    /*0x050*/ ScoreStruct hits[2];
    /*0x09C*/ s16 rbisWaitingToBeAddedToScore;
    /*0x09E*/ s16 inningRunsAtStartOfPlay;
    /*0x0A0*/ s16 battingTeamScoreAtStartOfPlay;
    /*0x0A2*/ s16 battingTeamScoreAtStartOfPrevPlay;
    /*0x0A4*/ s16 winnerCd; // 0/1 = winning team, 2 = tie
    /*0x0A6*/ s16 scoreDifference;
    /*0x0A8*/ u8 stealSuccesses[2];
    /*0x0AA*/ u8 inningLimit;
    /*0x0AB*/ u8 maxNumberOfExtraInnings;
    u8 inningPhase; // evaluateInningCondition: 0-5, later in the game is higher
    /*0x0AD*/ u8 halfInning;
    /*0x0AE*/ u8 lastLeadChangeInning;
    /*0x0AF*/ s8 startingPitcher[2];
    /*0x0B1*/ s8 lastPitcher[2];
    /*0x0B3*/ s8 winPitcherCandidate[2];
    /*0x0B5*/ s8 lossPitcherCandidate[2];
    /*0x0B7*/ s8 savePitcherCandidate[2];
    /*0x0B9*/ u8 starterLeadState[2]; // 0 none, 1 lead taken with the starter in, 2 with a reliever in
    /*0x0BB*/ u8 pitchersUsed[2];
    /*0x0BD*/ u8 pitchersUsedWhenLeadTaken[2];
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
