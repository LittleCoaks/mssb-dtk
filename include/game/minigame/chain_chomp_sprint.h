#ifndef __GAME_MINIGAME_CHAIN_CHOMP_SPRINT_H_
#define __GAME_MINIGAME_CHAIN_CHOMP_SPRINT_H_

#include "mssbTypes.h"
#include "game/math/vectors.h"
#include "game/minigame/minigame_powerup.h"
#include "main/graphics/camera_projection.h"
#include "game/minigame/ccs_time_phase.h"
#include "main/system/video_rate.h"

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

typedef struct _CcsGameplayConsts {
    /* 0x00 */ f32 biteRadius;
    /* 0x04 */ f32 chaseSpeed;
    /* 0x08 */ f32 returnSpeed;
    /* 0x0C */ f32 launchVelocityY;
    /* 0x10 */ f32 chaseHopVelocityY;
    /* 0x14 */ f32 returnHopVelocityY;
    /* 0x18 */ f32 gravity;
    /* 0x1C */ f32 knockbackSpeed;
    /* 0x20 */ f32 itemPickupRange[4]; // indexed by item type; [3] is the powerup
    /* 0x30 */ f32 cameraShakeFrames[2]; // [0] chomp landing, [1] bite
    /* 0x38 */ f32 cameraShakeMagnitude[2];
    /* 0x40 */ f32 speedBoostPerPoint;
    /* 0x44 */ f32 maxSpeedBoost;
} CcsGameplayConsts; // size: 0x48

typedef struct _CcsTimingConsts {
    /* 0x00 */ s16 turnOverFadeFrames;
    /* 0x02 */ s16 knockbackFrames;
    /* 0x04 */ s16 hitRecoverFrames;
    /* 0x06 */ s16 itemRespawnMinFrames;
    /* 0x08 */ s16 itemRespawnMaxFrames;
    /* 0x0A */ s16 specialItem0MinSeconds;
    /* 0x0C */ s16 specialItem0MaxSeconds;
    /* 0x0E */ s16 specialItem1MinSeconds;
    /* 0x10 */ s16 specialItem1MaxSeconds;
    /* 0x12 */ s16 chompJumpFrames;
    /* 0x14 */ s16 unk_14;
} CcsTimingConsts; // size: 0x16

typedef struct _CcsSpeedMults {
    /* 0x0 */ f32 unk_0;
    /* 0x4 */ f32 powerupBoost;
} CcsSpeedMults;

// chompState: where the chomp is in its cycle.
typedef enum _CCS_CHOMP_STATE {
    CCS_CHOMP_STATE_WAIT = 0,
    CCS_CHOMP_STATE_JUMP = 1, // launched, in the air or landing
    CCS_CHOMP_STATE_PICK_TARGETS = 2, // picks the players to chase (targetInd); the hop before the chase
    CCS_CHOMP_STATE_CHASE = 3,
    CCS_CHOMP_STATE_RETURN = 4, // entered after the last bite of a chase
} CCS_CHOMP_STATE;

// ChainChompSprintAI.targetKind. Value 1 is not used by the Chain Chomp code.
typedef enum _CCS_AI_TARGET_KIND {
    CCS_AI_TARGET_NONE = 0,
    CCS_AI_TARGET_COIN = 2,
    CCS_AI_TARGET_GEM_ROW = 3,
    CCS_AI_TARGET_SPECIAL_ITEM = 4,
} CCS_AI_TARGET_KIND;

extern CcsGameplayConsts ccs_gameplayConsts[VIDEO_RATES];
extern CcsTimingConsts ccs_timingConsts[VIDEO_RATES];
extern CcsSpeedMults ccs_speedMults;

void ccsAI_clearControlled(void);
void ccsAI_update(void);
u8 ccsAI_isBehindInPoints(s8 player);
int ccsAI_compareTargetDist(f32* a, f32* b);
f32 ccsAI_getDistPastClosestRunner(f32 target, s8 runnerIdx, u8* direction);
int ccsAI_compareDistF32(f32* a, f32* b);
f32 ccsAI_getShortestDist(f32 target, s8 runnerIdx, u8* direction);
void ccsAI_getRunnerDists(s8 runnerIdx, f32 target, f32* forward, f32* backward);
f32 ccs_basePathDistance(u8 forward, f32 from, f32 to);
void ccsAI_init(void);
void ccs_cameraShakeCallback(camera_803c639c_s* cam);
void ccs_startCameraShake(u8 type);
void ccs_updatePowerupOnField(MinigamePowerupStruct* powerup);
void ccs_updatePowerupSpawn(MinigamePowerupStruct* powerup);
void ccs_updatePowerup(void);
void ccs_updateDroppedCoins(void);
void ccs_dropCoinsOnBite(int player);
void chainChompSpringPoints(void);
void ccs_spawnItem(int item);
void ccs_updateItemStates(void);
void ccs_updateItemsAndCoins(void);
void ccs_countRunnerMoveFrames(void);
void ccs_updateChompReturn(void);
void ccs_updateChompChase(void);
void ccs_updateChompPickTargets(void);
void ccs_updateChompJump(void);
void ccs_updateChompWait(void);
void ccs_updateChomp(void);
void ccs_finishAfterFade(void);
void ccs_updateGameEnd(void);
void ccs_liveBall(void);
void chainChompSprintEndGame(void);
void ccs_startGame(void);
void ccs_introTransition(void);
void ccs_loadGame(void);
void ccs_EmptyHook(void);
void chainChompSprintSwitcher(void);


#endif // !__GAME_MINIGAME_CHAIN_CHOMP_SPRINT_H_
