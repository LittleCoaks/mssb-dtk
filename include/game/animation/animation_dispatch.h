#ifndef __GAME_ANIMATION_ANIMATION_DISPATCH_H_
#define __GAME_ANIMATION_ANIMATION_DISPATCH_H_

#include "mssbTypes.h"
#include "game/animation/anim_object.h"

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

#endif // !__GAME_ANIMATION_ANIMATION_DISPATCH_H_
