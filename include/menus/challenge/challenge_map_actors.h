#ifndef __MENUS_CHALLENGE_CHALLENGE_MAP_ACTORS_H_
#define __MENUS_CHALLENGE_CHALLENGE_MAP_ACTORS_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

#define CHALLENGE_MAP_ACTOR_COUNT 14

// Characters standing on the Challenge map; indexes ChallengeState.mapActors.
typedef enum {
    MAP_ACTOR_NONE = -1, // no actor; touchedActor and nearbyHost hold this when none
    MAP_ACTOR_PLAYER = 0, // the player's captain
    MAP_ACTOR_BOWSER_JR = 1,
    MAP_ACTOR_HOST_FIRST = 2, // the five minigame hosts
    MAP_ACTOR_HOST_LAST = 6,
    MAP_ACTOR_CAMERA_TARGET_FIRST = 7, // no model, only positions for the camera to follow
    MAP_ACTOR_CAMERA_TARGET_LAST = 12,
} MAP_ACTOR_ID;

// MapActor.state; indexes mapActorStateFns.
typedef enum {
    MAP_ACTOR_STATE_HIDDEN = 0,
    MAP_ACTOR_STATE_WALK_SLOW = 1,
    MAP_ACTOR_STATE_WALK_TO_NODE = 2,
    MAP_ACTOR_STATE_STAND = 3,
    MAP_ACTOR_STATE_STAND_CHECK_CONTACT = 4,
    MAP_ACTOR_STATE_WAIT_FOR_PLAYER = 5,
    MAP_ACTOR_STATE_WANDER = 6,
    MAP_ACTOR_STATE_PATROL = 7,
    MAP_ACTOR_STATE_STAND_FACING_FRONT = 8,
    MAP_ACTOR_STATE_WIN = 9,
    MAP_ACTOR_STATE_LOSE = 10,
    MAP_ACTOR_STATE_TIE = 11,
    MAP_ACTOR_STATE_WALK_BACK = 12,
    MAP_ACTOR_STATE_APPEAR_BY_PLAYER = 13,
    MAP_ACTOR_STATE_RUN_AWAY = 14,
    MAP_ACTOR_STATE_GREET_PLAYER = 15,
    MAP_ACTOR_STATE_FADE_IN = 16,
    MAP_ACTOR_STATE_FADE_IN_ON_MENU = 17,
    MAP_ACTOR_STATE_FADE_OUT = 18,
    MAP_ACTOR_STATE_JUMP_INTO_WARP = 19,
    MAP_ACTOR_STATE_JUMP_OUT_OF_WARP = 20,
} MAP_ACTOR_STATE;

// MapActor.result: what the current state has to report to the map's own state machine.
typedef enum {
    MAP_ACTOR_RESULT_NONE = 0,
    MAP_ACTOR_RESULT_ARRIVED = 1,
    MAP_ACTOR_RESULT_MET = 2, // the player and Bowser Jr. touched
} MAP_ACTOR_RESULT;

// MapActor.moveMode. The BRAKE modes take a fixed amount off the speed each frame.
typedef enum {
    MAP_ACTOR_MOVE_ACCELERATE = 0,
    MAP_ACTOR_MOVE_BRAKE_0005 = 1,
    MAP_ACTOR_MOVE_BRAKE_001 = 2,
    MAP_ACTOR_MOVE_BRAKE_002 = 3,
    MAP_ACTOR_MOVE_STOP = 4, // turns into MAP_ACTOR_MOVE_STOPPING on the next update
    MAP_ACTOR_MOVE_STOP_NOW = 9,
    MAP_ACTOR_MOVE_SPEED_080 = 10,
    MAP_ACTOR_MOVE_SPEED_120 = 11,
    MAP_ACTOR_MOVE_WALK = 12, // the player's captain has its own speed, everyone else 0.04
    MAP_ACTOR_MOVE_SPEED_012 = 13,
    MAP_ACTOR_MOVE_SPEED_025 = 14,
    MAP_ACTOR_MOVE_STOPPING = 24, // brakes by 0.005
} MAP_ACTOR_MOVE;

// Indexes challengeMapAnims.
typedef enum {
    MAP_ACTOR_ANIM_WALK = 0,
    MAP_ACTOR_ANIM_STAND = 1,
    MAP_ACTOR_ANIM_WIN = 2,
    MAP_ACTOR_ANIM_LOSE = 3,
    MAP_ACTOR_ANIM_TIE = 4,
    MAP_ACTOR_ANIM_WIN_LOOP = 5,
    MAP_ACTOR_ANIM_LOSE_LOOP = 6,
    MAP_ACTOR_ANIM_TIE_LOOP = 7,
    MAP_ACTOR_ANIM_JUMP = 8,
    MAP_ACTOR_ANIM_MENU = 9, // records and dictionary screens
} MAP_ACTOR_ANIM;

typedef struct MapActor MapActor;
typedef void (*MapActorFn)(MapActor *actor);

// The movement fields work like a fielder's in game.rel. Angles are radians unless noted.
struct MapActor {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec velocity;
    /* 0x24 */ Vec direction;
    /* 0x30 */ f32 startHeading;
    /* 0x34 */ f32 facing; // turns towards heading a step at a time
    /* 0x38 */ f32 speed;
    /* 0x3C */ f32 savedSpeed;
    /* 0x40 */ f32 maxSpeed;
    /* 0x44 */ f32 acceleration;
    /* 0x48 */ f32 _48;
    /* 0x4C */ f32 heading;
    /* 0x50 */ f32 targetDistance; // 0 or less once the target is reached
    /* 0x54 */ f32 _54;
    /* 0x58 */ u8 _58[0x6C - 0x58];
    /* 0x6C */ f32 startX;
    /* 0x70 */ f32 startZ;
    /* 0x74 */ Vec nodePos; // position of the node being walked to
    /* 0x80 */ s32 index;   // MAP_ACTOR_ID
    /* 0x84 */ s32 modelIndex;
    /* 0x88 */ f32 _88;
    /* 0x8C */ f32 opacity;   // 0 to 1
    /* 0x90 */ f32 jumpPhase;
    /* 0x94 */ s16 step; // index into the state's own step table
    /* 0x96 */ s16 _96;
    /* 0x98 */ s16 _98;
    /* 0x9A */ s16 moveSAngle; // -1 if none
    /* 0x9C */ s16 framesSinceStartedMoving; // turnKind is chosen while this is 0; nothing here counts it up
    /* 0x9E */ s16 walkFrames;
    /* 0xA0 */ s16 boostFrames;
    /* 0xA2 */ s16 timerFrames;
    /* 0xA4 */ s16 _A4;
    /* 0xA6 */ s16 _A6;
    /* 0xA8 */ s16 _A8;
    /* 0xAA */ s16 _AA;
    /* 0xAC */ s16 _AC;
    /* 0xAE */ s16 previousNode;
    /* 0xB0 */ s16 targetNode;
    /* 0xB2 */ s16 currentNode;
    /* 0xB4 */ s16 _B4;
    /* 0xB6 */ u8 speedStat;
    /* 0xB7 */ u8 accelerationFrames; // frames from standing to maxSpeed
    /* 0xB8 */ u8 _B8;
    /* 0xB9 */ u8 _B9;
    /* 0xBA */ E(u8, MAP_ACTOR_MOVE) moveMode;
    /* 0xBB */ E(u8, BOOL) hasTarget;
    /* 0xBC */ E(u8, BOOL) isStanding;
    /* 0xBD */ u8 blocksStanding; // while set, speed 0 does not set isStanding; only ever cleared
    /* 0xBE */ u8 turnKind;
    /* 0xBF */ u8 _BF;
    /* 0xC0 */ E(u8, BOOL) isVisible;
    /* 0xC1 */ u8 _C1;
    /* 0xC2 */ u8 _C2;
    /* 0xC3 */ E(u8, MAP_ACTOR_STATE) state;
    /* 0xC4 */ E(u8, MAP_ACTOR_RESULT) result;
    /* 0xC5 */ u8 _C5;
    /* 0xC6 */ s8 _C6;
    /* 0xC7 */ u8 _C7;
    /* 0xC8 */ u8 _C8;
    /* 0xC9 */ u8 _C9;
    /* 0xCA */ u8 alpha;
    /* 0xCB */ E(s8, MAP_ACTOR_ID) touchedActor; // -1 if none
    /* 0xCC */ E(s8, MAP_ACTOR_ID) nearbyHost;   // -1 if none
    /* 0xCD */ E(s8, BOOL) isTalking;
    /* 0xCE */ E(u8, MAP_ACTOR_ID) talkPartner;
    /* 0xCF */ s8 patrolStep; // index into the host's node list
    /* 0xD0 */ E(u8, BOOL) isJumping;
    /* 0xD1 */ u8 _D1[3];
    /* 0xD4 */ MapActorFn handler;
}; // size: 0xD8

void mapActor_debugPlaceBowserJrAtNode5(void);
void mapActor_debugPlaceBowserJrAtPlayer(void);
s32 mapActor_findNearbyHost(s32 idx);
void mapActor_setTalkPartner(s32 idx, s32 val);
void mapActor_setTalking(s32 idx, u8 val);
s32 mapActor_isTalking(s32 idx);
s32 mapActor_getNearbyHost(s32 idx);
s32 mapActor_getTouchedActor(s32 idx);
void mapActor_setPatrolStep(s32 idx, u8 val);
BOOL mapActor_isFacingActor(s32 idxA, s32 idxB);
u8 mapActor_isActorTowardNode(s32 idxA, s32 idxB, s32 which);
f32 mapActor_angleToNode(s32 idx, s32 which);
f32 mapActor_angleToActor(s32 idxA, s32 idxB);
s16 mapActor_getNearestNode(s32 idx);
BOOL mapActor_isTouchingObject(s32 idx, s32 which);
u8 mapActor_isNear(s32 idx, s32 otherIdx);
u8 mapActor_isTouching(s32 idx, s32 otherIdx);
void mapActor_setAlpha(s32 idx, u8 val);
void mapActor_getPos(s32 idx, void *dst);
void mapActor_getWorldPos(s32 idx, void *dst);
void mapActors_updateModels(void);
void mapActor_setVisible(s32 idx, u8 val);
void mapActor_restartAnim(s32 idx, s32 val);
void mapActor_setAnim(s32 idx, s32 val);
f32 mapActor_distanceFromPath(s32 idx, f32 x, f32 z);
void mapActor_predictPosition(s32 idx, s32 n, f32 x, f32 z, f32 *outX, f32 *outZ, f32 *outT);
s32 mapActor_framesToReach(s32 idx, f32 x, f32 z);
void mapActor_resetSpeed(s32 idx);
void mapActor_accelerate(s32 idx);
void mapActor_updateJump(s32 idx, f32 angle);
void mapActor_turnToTarget(s32 idx);
void mapActor_updateMovement(s32 idx);
void mapActor_setTarget(s32 idx, f32 x, f32 z);
void mapActor_stopHere(s32 idx);
void mapActor_applyPlayerSpeed(void);
void mapActor_debugMovePlayerWithStick(void);
void mapActor_debugUpdatePlayer(void);
void mapActors_emptyStub2(void);
void mapActor_placeAt(s32 idx, const void *src);
void mapActor_placeFacingCenter(s32 idx, const void *src, f32 angle);
void mapActor_placeAtNode(s32 idx, s32 which);
void mapActors_emptyStub(void);
void mapActors_reset(void);
void mapActors_init(void);
void mapActor_setResult(s32 idx, u8 val);
BOOL mapActor_hasLanded(s32 idx);
s32 mapActor_takeResult(s32 idx);
void mapActor_jumpOutOfWarp_land(MapActor *actor);
void mapActor_jumpOutOfWarp_move(MapActor *actor);
void mapActor_jumpOutOfWarp_start(MapActor *actor);
void mapActor_jumpOutOfWarp(MapActor *actor);
void mapActor_jumpIntoWarp_land(MapActor *actor);
void mapActor_jumpIntoWarp_move(MapActor *actor);
void mapActor_jumpIntoWarp_start(MapActor *actor);
void mapActor_jumpIntoWarp(MapActor *actor);
void mapActor_fadeOut_resetLighting(MapActor *actor);
void mapActor_fadeOut_hidden(MapActor *actor);
void mapActor_fadeOut_update(MapActor *actor);
void mapActor_fadeOut_start(MapActor *actor);
void mapActor_fadeOut(MapActor *actor);
void mapActor_fadeInOnMenu_done(MapActor *actor);
void mapActor_fadeInOnMenu_update(MapActor *actor);
void mapActor_fadeInOnMenu_start(MapActor *actor);
void mapActor_fadeInOnMenu(MapActor *actor);
void mapActor_fadeIn_done(MapActor *actor);
void mapActor_fadeIn_update(MapActor *actor);
void mapActor_fadeIn_start(MapActor *actor);
void mapActor_fadeIn(MapActor *actor);
void mapActor_greetPlayer_untilPlayerLeaves(MapActor *actor);
void mapActor_greetPlayer_turnToPlayer(MapActor *actor);
void mapActor_greetPlayer_waitForPlayer(MapActor *actor);
void mapActor_greetPlayer_start(MapActor *actor);
void mapActor_greetPlayer(MapActor *actor);
void mapActor_runAway_end(MapActor *actor);
void mapActor_runAway_lastLeg(MapActor *actor);
void mapActor_runAway_firstLeg(MapActor *actor);
void mapActor_runAway_start(MapActor *actor);
void mapActor_runAway(MapActor *actor);
void mapActor_appearByPlayer_idle2(MapActor *actor);
void mapActor_appearByPlayer_idle(MapActor *actor);
void mapActor_appearByPlayer_start(MapActor *actor);
void mapActor_appearByPlayer(MapActor *actor);
void mapActor_walkBack_stop(MapActor *actor);
void mapActor_walkBack_walk(MapActor *actor);
void mapActor_walkBack_start(MapActor *actor);
void mapActor_walkBack(MapActor *actor);
void mapActor_tie_loop(MapActor *actor);
void mapActor_tie_waitAnim(MapActor *actor);
void mapActor_tie_start(MapActor *actor);
void mapActor_tie(MapActor *actor);
void mapActor_lose_loop(MapActor *actor);
void mapActor_lose_waitAnim(MapActor *actor);
void mapActor_lose_start(MapActor *actor);
void mapActor_lose(MapActor *actor);
void mapActor_win_loop(MapActor *actor);
void mapActor_win_waitAnim(MapActor *actor);
void mapActor_win_start(MapActor *actor);
void mapActor_win(MapActor *actor);
void mapActor_standFacingFront_idle(MapActor *actor);
void mapActor_standFacingFront_start(MapActor *actor);
void mapActor_standFacingFront(MapActor *actor);
void mapActor_patrol_waitTalkEnd(MapActor *actor);
void mapActor_patrol_turnToPlayer(MapActor *actor);
void mapActor_patrol_pause(MapActor *actor);
void mapActor_patrol_walk(MapActor *actor);
void mapActor_patrol_pickNode(MapActor *actor);
void mapActor_patrol(MapActor *actor);
void mapActor_wander_done(MapActor *actor);
void mapActor_wander_facePlayer(MapActor *actor);
void mapActor_wander_pause(MapActor *actor);
void mapActor_wander_walk(MapActor *actor);
void mapActor_wander_pickNode(MapActor *actor);
void mapActor_wander(MapActor *actor);
void mapActor_waitForPlayer_untilPlayerLeaves(MapActor *actor);
void mapActor_waitForPlayer_turnToPlayer(MapActor *actor);
void mapActor_waitForPlayer_wait(MapActor *actor);
void mapActor_waitForPlayer_start(MapActor *actor);
void mapActor_waitForPlayer(MapActor *actor);
void mapActor_standCheckContact_update(MapActor *actor);
void mapActor_standCheckContact_start(MapActor *actor);
void mapActor_standCheckContact(MapActor *actor);
void mapActor_stand_idleUnused(MapActor *actor);
void mapActor_stand_idle(MapActor *actor);
void mapActor_stand_start(MapActor *actor);
void mapActor_stand(MapActor *actor);
void mapActor_walkToNode_stop(MapActor *actor);
void mapActor_walkToNode_walk(MapActor *actor);
void mapActor_walkToNode_start(MapActor *actor);
void mapActor_walkToNode(MapActor *actor);
void mapActor_walkSlow_stop(MapActor *actor);
void mapActor_walkSlow_walk(MapActor *actor);
void mapActor_walkSlow_start(MapActor *actor);

extern MapActorFn mapActorWalkSlowSteps[3];
extern MapActorFn mapActorStateFns[21];

#endif // !__MENUS_CHALLENGE_CHALLENGE_MAP_ACTORS_H_
