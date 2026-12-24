#ifndef __GAME_MINIGAME_PIRANHA_PANIC_H_
#define __GAME_MINIGAME_PIRANHA_PANIC_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "C3/geoPalette/DisplayObject.h"
#include "Dolphin/GX/GXEnum.h"
#include "game/math/vectors.h"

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
    /*0x22*/ s16 unused_targetPlayer; // targetPlayer again, never read
    /*0x24*/ s16 _24;
    /*0x26*/ u8 state; // 0 free, 1 straight, 2 lobbed
    /*0x27*/ u8 _27;
} PPProjectile; // size: 0x28

typedef struct _PPAI {
    /*0x0*/ s16 timer;
    /*0x2*/ s8 state;
    /*0x3*/ s8 selection;
} PPAI; // size: 0x4

#define PP_SPAWNER_COUNT 3
#define PP_PROJECTILE_COUNT 40
#define PP_PLAYER_COUNT 4
#define PP_HELD_BALL_COUNT 3
#define PP_SCORE_ENTRY_COUNT 10

#define PP_BALL_COUNT 50
#define PP_BALL_SLOT_COUNT 100

// One hole per ball colour (the kinds 0 to 3 in PP_PIRANHA_KIND).
#define PP_BALL_COLOUR_COUNT 4

// The stick direction or B button that picks a throw, and -1 for no throw.
// RIGHT, UP and LEFT (0 to 2) are also the index of the plant the ball goes to.
// PLAYER (3) is the B button: a bomb goes at an opponent. Any other ball goes to index 3, the big plant.
typedef enum _PP_THROW_DIRECTION {
    PP_THROW_DIRECTION_RIGHT,
    PP_THROW_DIRECTION_UP,
    PP_THROW_DIRECTION_LEFT,
    PP_THROW_DIRECTION_PLAYER
} PP_THROW_DIRECTION;

// The CPU player's state, PPAI.state.
typedef enum _PP_AI_STATE {
    PP_AI_STATE_CHOOSE,
    PP_AI_STATE_THROW,
    PP_AI_STATE_START_CROUCH,
    PP_AI_STATE_CROUCH_HOLD,
    PP_AI_STATE_STAND_UP
} PP_AI_STATE;

void pP_CountPulseDraws(void);
void pP_PulseTevCallback(struct DODisplayObj* model, GXTevStageID* stage, GXTexCoordID* coord, GXTexMapID* map, u8* nStages, u8* nCoords, Mtx view);
void pP_UpdatePulseTexture(void);
s32 pP_TiledTexelIndex(int x, int y, s32 width);
void pP_InitPulseTexture(void);
void pP_SetPulseTevCallback(void);
void pP_UpdateAI(void);
int pP_AIFramesUntilHit(s8 slot);
u8 pP_AIThrow(s8 slot, u8 force);
void pP_InitAI(void);
void pP_TallyScores(void);
void pP_SpawnLobbedProjectile(int idx);
void pP_SpawnProjectile(int spawnerIndex, int owner);
void pP_UpdateProjectile(int idx);
void pP_UpdateProjectiles(void);
BOOL pP_PiranhaAimAtPlayer(struct _PPSpawner* sp);
void pP_PiranhaSpit(int idx);
void pP_UpdateActivePiranha(int idx);
void pP_UpdateHiddenPiranha(int idx);
void pP_ScheduleBigPiranha(void);
void pP_UpdatePiranhas(void);
void pP_ReleaseThrow(int p);
void pP_UpdateCrouch(int p);
void pP_UpdatePlayers(void);
void pP_UpdateThrownBall(int p);
void pP_SetHeldBallPos(int p);
void pP_RefillHeldBalls(void);
void pP_UpdateBalls(void);
void pP_Postgame(void);
void pP_UpdateTimeUp(void);
void piranhaPanicLiveBall(void);
void pP_StartPlay(void);
void pP_RoundIntro(void);
void pP_LoadGame(void);
void pP_EmptyHook(void);
void piranhaPanicSwitcher(void);

#endif // !__GAME_MINIGAME_PIRANHA_PANIC_H_
