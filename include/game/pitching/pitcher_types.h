#ifndef __GAME_PITCHING_PITCHER_TYPES_H_
#define __GAME_PITCHING_PITCHER_TYPES_H_

// Pitcher state: InMemPitcherType (g_Pitcher) and its enums.

#include "mssbTypes.h"
#include "game/math/vectors.h"

typedef enum {
    /* 0x0 */ PITCHER_ACTION_STATE_NONE,
    /* 0x0 */ PITCHER_ACTION_STATE_TRANSITION = PITCHER_ACTION_STATE_NONE,
    /* 0x1 */ PITCHER_ACTION_STATE_PRE_PITCH,
    /* 0x2 */ PITCHER_ACTION_STATE_WINDUP,
    /* 0x3 */ PITCHER_ACTION_STATE_IN_AIR,
    /* 0x4 */ PITCHER_ACTION_STATE_NO_CONTACT,
    /* 0x5 */ PITCHER_ACTION_STATE_AT_BAT_ENDED,
    /* 0x6 */ PITCHER_ACTION_STATE_AT_BAT_CLEANUP,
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
    WARIO_WALUIGI_PITCH_STAGE_SWERVING,          // 1: swerving; on odd frames the ball model is drawn mirrored
    WARIO_WALUIGI_PITCH_STAGE_LATE_SWERVE,       // 2: z is below entry 2 of the offset table; no longer drawn mirrored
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
    /*0x054*/ VecXZ estimatedEndingPos; // where the pitch crosses the strike plane; z holds the height
    /*0x05C*/ f32 pitchCurveAccelX;
    /*0x060*/ f32 pitchCurveAccelY; // always 0
    /*0x064*/ f32 pitchCurveAccelRampX; // what pitchCurveAccelX is set to while the pitch curves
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
    /*0x0A8*/ f32 writeOnly_pitchTargetZ;
    /*0x0AC*/ f32 pitchSpeedScaler;
    /*0x0B0*/ f32 pitchZ_whenAirResistanceStarts;
    /*0x0B4*/ f32 airResistance_veloAdj;
    /*0x0B8*/ f32 moundZ; // 18.44
    /*0x0BC*/ f32 decelerationFactor;
    /*0x0C0*/ f32 verticalOffsetParabolaMidpoint;
    /*0x0C4*/ f32 verticalParabolaCoef;
    /*0x0C8*/ f32 pitchY_parabolicAdjustment;
    /*0x0CC*/ f32 horizontalOffsetParabolaMidpoint;
    /*0x0D0*/ f32 horizontalParabolaCoef;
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
    /*0x134*/ s16 pitchFlightFrames; // from the release to the batter; set once
    /*0x136*/ s16 pitchChargeFrames;
    /*0x138*/ s16 framesSinceLastEggBounce;
    /*0x13A*/ s16 framesToEggBouncePeak;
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
    /*0x151*/ u8 frameAirResistanceStarts; // first frame past pitchZ_whenAirResistanceStarts
    /*0x152*/ u8 framePitchPassesMound; // 0 until it is known
    /*0x153*/ u8 cancelParabolicAdjustmentInd;
    /*0x154*/ u8 pitchDidntResultInLiveBallInd;
    /*0x155*/ u8 framesUntilUnhittable;
    /*0x156*/ u8 calledStrikeInd;
    /*0x157*/ u8 strikeInd;
    /*0x158*/ u8 pitchCalledInd; // the pitch has had its call (ball, strike, hit batter); minigames set it without one
    /*0x159*/ u8 nPitchesThisAB;
    /*0x15A*/ u8 nPickoffAttempts;
    /*0x15B*/ u8 _15B;
#if VERSION < VERSION_JP // the demos have one more byte, purpose unknown; it could also be before _15B
    u8 demo_15C;
#endif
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

// g_Pitcher.strikeOutOrWalk
typedef enum _AT_BAT_END {
    /* 0x0 */ AT_BAT_END_NONE,
    /* 0x1 */ AT_BAT_END_STRIKEOUT,
    /* 0x2 */ AT_BAT_END_WALK,
    /* 0x3 */ AT_BAT_END_HIT_BY_PITCH,
} AT_BAT_END;

#endif // !__GAME_PITCHING_PITCHER_TYPES_H_
