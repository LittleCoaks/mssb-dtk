#include "game/animation/offence_animation.h"
#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_offenceAnimation
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "HugeAnimStruct.h"

typedef struct OffenceAnimObject {
    u8 _000[0x34];
    VecXYZ position;
    f32 zeroA;
    f32 orientation;
    f32 zeroB;
    u8 _04C[0x252 - 0x04C];
    E(s8, CHAR_ID) charId;
    u8 _253[0x25D - 0x253];
    u8 displayState;
    u8 _25E[0x275 - 0x25E];
    u8 terrain;
    u8 _276[0x278 - 0x276];
    u8 firstRunner;
} OffenceAnimObject;

#define ANIM_OBJ(i) ((OffenceAnimObject*)hugeAnimStruct.objects[i])
extern u8 animRelated[0x124];
extern u8 lbl_3_data_6EF0[8];
extern u8* lbl_3_common_bss_1323C;
extern void resetAnimationRelatedPointers(void);
extern void AnimBlr(void);
extern void minigameUpdateResultsScene(void);
extern BOOL takePeteyHitByPitch(BOOL flag);
extern BOOL takeDryBonesHitByPitch(BOOL flag);
extern void fn_3_6A254(void);
extern void dryBonesHitByPitch_start(E(s8, CHAR_ID) charId);

// .text:0x0006C4D0 size:0x384 mapped:0x806AB564
void animateOffence(void) {
    OffenceAnimObject* runnerObj;
    int i;
    E(s8, CHAR_ID) charId;

    if (HUGE_ANIM_HIDE_RUNNERS != FALSE) {
        resetAnimationFlags2();
        return;
    }

    if (g_GameLogic.gameStatus != GAME_STATUS_DEFAULT && g_GameLogic.gameStatus != GAME_STATUS_AT_BAT &&
        g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL && g_GameLogic.gameStatus != GAME_STATUS_TRANSITION &&
        g_GameLogic.gameStatus != GAME_STATUS_STAR_CHANCE_VS) {
        resetAnimationFlags2();
        if (g_GameLogic.gameStatus == GAME_STATUS_MVP_END_GAME) {
            minigameUpdateResultsScene();
        }
        return;
    }

    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_PITCHING) {
        resetAnimationFlags2();
        return;
    }

    for (i = 0; i < 4; i++) {
        runnerObj = ANIM_OBJ(i + 9);
        if (runnerObj == NULL) {
            continue;
        }
        runnerObj->terrain = g_Runners[i].someCollisionCheck;
        if (i == 0) {
            runnerObj->firstRunner = TRUE;
        }
        if (g_Runners[i].runningToDugoutStage == 3) {
            runnerObj->displayState = FALSE;
            continue;
        }
        if (i == 0 && g_Pitcher.strikeOutOrWalk == AT_BAT_END_HIT_BY_PITCH) {
            charId = runnerObj->charId;
            if (charId == CHAR_ID_PETEY) {
                if (takePeteyHitByPitch(TRUE)) {
                    fn_3_6A254();
                }
            } else if (charId == CHAR_ID_DRYBONES_GRAY || charId == CHAR_ID_DRYBONES_GREEN ||
                       charId == CHAR_ID_DRYBONES_RED || charId == CHAR_ID_DRYBONES_BLUE) {
                runnerObj->displayState = 2;
                if (takeDryBonesHitByPitch(TRUE)) {
                    dryBonesHitByPitch_start(runnerObj->charId);
                }
                continue;
            }
        }
        if (g_Runners[i].runnerStatus == RUNNER_STATUS_NONE || g_Runners[i].rosterID < 0) {
            runnerObj->displayState = FALSE;
        } else if (g_Runners[i].runningToDugoutStage == 3) {
            runnerObj->displayState = FALSE;
        } else {
            runnerObj->displayState = TRUE;
            runnerObj->position.x = g_Runners[i].position.x;
            runnerObj->position.y = g_Runners[i].position.y;
            runnerObj->position.z = g_Runners[i].position.z;
            runnerObj->zeroA = 0.0f;
            runnerObj->orientation = g_Runners[i].runningAngle;
            runnerObj->zeroB = 0.0f;
        }
        if (g_Stats.replayInd != FALSE) {
            runnerObj->displayState = lbl_3_common_bss_1323C[i + 0x261];
        } else if (lbl_3_data_6EF0[i] != FALSE && g_GameLogic.sceneID != SCENE_ID_REPLAY_AT_BAT &&
                   g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_PRACTICE_BASERUNNING &&
                   (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT ||
                    g_GameLogic.gameStatus == GAME_STATUS_DEFAULT ||
                    g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY ||
                    g_GameLogic.sceneID == SCENE_ID_AT_BAT)) {
            runnerObj->displayState = FALSE;
        }
    }
}

// .text:0x0006C4CC size:0x4
void fn_3_6C4CC(void) {
}

// .text:0x0006C454 size:0x78
void resetAnimationFlags2(void) {
    int i;

    for (i = 0; i < 4; i++) {
        if (ANIM_OBJ(i + 9) != NULL) {
            ANIM_OBJ(i + 9)->displayState = FALSE;
        }
    }
    resetAnimationRelatedPointers();
    AnimBlr();
}

// .text:0x0006C42C size:0x28
void fn_3_6C42C(void) {
    ((u8*)hugeAnimStruct.starAnimRelated)[0xC6] = FALSE;
    *(s16*)&animRelated[0x90] = -1;
}

// .text:0x0006C428 size:0x4
void emptyFunction(void) {
}

// .text:0x0006C410 size:0x18
void resetAnimRelatedPointer(void) {
    ((u8*)hugeAnimStruct.starAnimRelated)[0xC6] = FALSE;
}
