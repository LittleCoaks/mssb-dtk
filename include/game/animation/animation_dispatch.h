#ifndef __GAME_ANIMATION_ANIMATION_DISPATCH_H_
#define __GAME_ANIMATION_ANIMATION_DISPATCH_H_

#include "mssbTypes.h"
#include "game/animation/anim_object.h"
#include "game/UnknownHomes_Game.h"

// Which part of the swing animation the batter is in; set by animation_dispatch.c.
typedef enum _BATTER_SWING_ANIM {
    /* 0 */ BATTER_SWING_ANIM_NONE,
    /* 1 */ BATTER_SWING_ANIM_SLAP,
    /* 2 */ BATTER_SWING_ANIM_CHARGE,
    /* 3 */ BATTER_SWING_ANIM_SLAP_FOLLOW_THROUGH,
    /* 4 */ BATTER_SWING_ANIM_CHARGE_FOLLOW_THROUGH,
    /* 9 */ BATTER_SWING_ANIM_DONE = 9,
} BATTER_SWING_ANIM;

typedef enum BATTER_REACTION {
    BATTER_REACTION_NONE = 0,
    BATTER_REACTION_DONE = 1, // the anger or relief after the pitch has started
    BATTER_REACTION_HIT_BY_PITCH = 3,
    BATTER_REACTION_WATCHING = 4 // a home run or a pickoff
} BATTER_REACTION;

// Batter animation bookkeeping for the current play.
typedef struct PlayTracking {
    /*0x00*/ s16 idleFrames;
    /*0x02*/ s16 swingAnimFrames;
    /*0x04*/ s16 readyFrames;
    /*0x06*/ s16 reactionFramesLeft;
    /*0x08*/ E(u8, BATTER_REACTION) reaction;
    /*0x09*/ u8 hitReactionPlayed;
    /*0x0A*/ E(u8, BATTER_SWING_ANIM) swingAnim;
    /*0x0B*/ u8 readyStanceActive;
    /*0x0C*/ s8 swingAnimDelay;
    /*0x0D*/ u8 swingAnimStarted;
    /*0x0E*/ u8 _0E;
    /*0x0F*/ u8 _0F;
} PlayTracking;

// AnimThrowState.type: which throw animation the pending throw plays (setThrowAnimationType, fielderThrowingAnimations).
typedef enum _ANIM_THROW_TYPE {
    /* 0 */ ANIM_THROW_TYPE_NONE,
    /* 1 */ ANIM_THROW_TYPE_NORMAL,           // THROW, the default
    /* 2 */ ANIM_THROW_TYPE_FAR,              // THROW_FAR, a far throw (birdoFarThrowInd_forAnimation)
    /* 3 */ ANIM_THROW_TYPE_SHORT,            // THROW_SHORT, a lob (throwSpeedType THROW_SPEED_TYPE_LOB)
    /* 4 */ ANIM_THROW_TYPE_FIXED_MID_SPEED,  // THROW, throwSpeedType THROW_SPEED_TYPE_FIXED_MID
    /* 5 */ ANIM_THROW_TYPE_NO_CHANGE_SECOND, // THROW, no speed change, thrown by the second baseman
    /* 6 */ ANIM_THROW_TYPE_NO_CHANGE,        // THROW, no speed change, thrown by anyone else
    /* 7 */ ANIM_THROW_TYPE_WILD,             // THROW, a wild pickoff throw (THROW_ANIM_STATE_WILD_THROW); not for steals
} ANIM_THROW_TYPE;

// The pending throw's animation request.
typedef struct AnimThrowState {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ s16 fielder;
    /*0x0E*/ E(u8, ANIM_THROW_TYPE) type;
    /*0x0F*/ u8 anim;
    /*0x10*/ u8 isTagOutFrame;
} AnimThrowState;

typedef enum RUNNER_ANIM_STATE {
    RUNNER_ANIM_STATE_NONE = 0,
    RUNNER_ANIM_STATE_IN_BATTERS_BOX = 1,
    RUNNER_ANIM_STATE_RUNNING = 2,
    RUNNER_ANIM_STATE_ON_BASE = 3,
    RUNNER_ANIM_STATE_OFF_BASE = 4,
    RUNNER_ANIM_STATE_SKID = 5,
    RUNNER_ANIM_STATE_TURN_AROUND = 7,
    RUNNER_ANIM_STATE_SLIDE_OR_BODY_CHECK = 8,
    RUNNER_ANIM_STATE_OVERRUN_FIRST_SLOWING = 9,
    RUNNER_ANIM_STATE_OVERRUN_FIRST_RETURNING = 10,
    RUNNER_ANIM_STATE_OVERRUN_BASE_SLOWING = 11,
    RUNNER_ANIM_STATE_OVERRUN_BASE_RETURNING = 12,
    RUNNER_ANIM_STATE_RUN_TO_DUGOUT = 13,
    RUNNER_ANIM_STATE_ENTER_DUGOUT = 14,
    RUNNER_ANIM_STATE_LEADING_OFF = 15,
    RUNNER_ANIM_STATE_AT_FULL_LEAD = 16,
    RUNNER_ANIM_STATE_HIT_BY_CHOMP = 17
} RUNNER_ANIM_STATE;

// Per-runner animation state (g_RunnerAnimSlots), 0x20 bytes each.
typedef struct RunnerAnimSlot {
    /*0x00*/ f32 speed;
    /*0x04*/ u8 _04[0x10 - 0x04];
    /*0x10*/ s16 _10;
    /*0x12*/ u8 _12[0x16 - 0x12];
    /*0x16*/ s16 _16;
    /*0x18*/ u8 _18;
    /*0x19*/ u8 _19;
    /*0x1A*/ u8 _1A;
    /*0x1B*/ E(u8, RUNNER_ANIM_STATE) state;
    /*0x1C*/ E(u8, RUNNER_ANIM_STATE) prevState;
    /*0x1D*/ u8 direction;
    /*0x1E*/ u8 _1E[0x20 - 0x1E];
} RunnerAnimSlot;

// g_PitcherAnimState.state: where the pitcher is in the pitch animation sequence.
typedef enum _PITCH_ANIM_STATE {
    PITCH_ANIM_STATE_NONE = 0,
    PITCH_ANIM_STATE_STANCE = 1,
    PITCH_ANIM_STATE_WINDUP = 2,
    PITCH_ANIM_STATE_AFTER_PITCH = 3,
    PITCH_ANIM_STATE_STRUCK_OUT = 4,
    PITCH_ANIM_STATE_WALKED_OR_HIT = 5,
} PITCH_ANIM_STATE;

typedef struct PitchAnimState {
    /*0x0*/ s16 timer;
    /*0x2*/ E(u8, PITCH_ANIM_STATE) state;
    /*0x3*/ u8 _3;
} PitchAnimState;

void resetAnimTracks(void);
void setFielderRootMotion(int fielderIdx, int reset);
void stopRootMotionAtWall(int fielderIdx, AnimObject* obj);
BOOL minigameFielderAnimCheck(int fielderIdx);
BOOL fielderBodyCheckAnimation(int fielderIdx);
BOOL fielderThrowWindupDone(int fielderIdx);
BOOL fielderThrowingAnimations(int fielderIdx);
BOOL animationsForFielding(int fielderIdx);
void fielderAnimations_setAnimation(int fielderIdx);
void handleRunnerActionsAndTagging(void);
void setThrowAnimationType(void);
void latchCatchAnimation(int fielderIdx);
void updateFielderAnimHints(int fielderIdx);
void shiftFielderAnimCounter(int fielderIdx);
void catcherIdleAnimation(void);
void fielderAnimations(void);
void runnerAnimation_general(int runnerIdx);
void runnerAnimation_detailed(int runnerIdx);
void runnerAnimations(void);
void batterAnimations(void);
void pitcherAnimation(void);
void minigameEndOfGameAnimations(void);
void minigameIdleAnimations(void);
void minigameAnimations(void);
void matchAnimations(void);
void updateFielderAndBatterAnimState(void);
void resetBatterReaction(void);
void resetAndRunAnimations(int arg);
void resetPlayAnimationStates(void);

extern u16 mirroredBodyPartPairs[0xAE];

#endif // !__GAME_ANIMATION_ANIMATION_DISPATCH_H_
