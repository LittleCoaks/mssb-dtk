#ifndef __GAME_MINIGAME_PIRANHA_PANIC_H_
#define __GAME_MINIGAME_PIRANHA_PANIC_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "C3/geoPalette/DisplayObject.h"
#include "Dolphin/GX/GXEnum.h"
#include "game/UnknownHomes_Game.h"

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
