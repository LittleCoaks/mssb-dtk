#define SQRT2_LINKAGE static
#include "game/match_setup/transition_init.h"
#include "game/hud/match_hud_state.h"
#define REP_HEADER_DATA_FN getRepHeaderData_transitionInit
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "HugeAnimStruct.h"
#include "game/animation/animation_init.h"
#include "game/camera/cutscene_state.h"


#define TRANSITION_OBJECT_COUNT 13

#define ANIM_OBJ(i) ((AnimObject*)hugeAnimStruct.objects[i])
extern f32 charSelectFielderPositions[3];

extern void hideBallModels(void);
extern void hideAllFielderModels(void);
extern void hideAllRunnerModels(void);
extern void hideBallModel4(void);
extern void ballAnimations(void);
extern void displayBallTrail(void);
extern void animateDefence(void);
extern void animateOffence(void);
extern void emptyFunction(void);
extern void animateShadows_nonBall(void);
extern void updateAtBatEffects(void);
extern void animatePracticeScene(void);
extern void animateMatchScene(void);
extern void ballVisuals_resetStarTypeAndTrail(void);
extern void resetPlayAnimationStates(void);
extern void initMatchHud(void);
extern void fn_3_B93C8(int arg);

// .text:0x0006C1D8 size:0x238 mapped:0x806AB26C
void graphicsFunction_nonMiniGame(void) {
    GameInitVariables* settings;
    u8 status;
    u8 mode;

    status = g_GameLogic.gameStatus;
    if (status == GAME_STATUS_LOAD_GAME) {
        return;
    }
    settings = &g_d_GameSettings;
    mode = settings->GameModeSelected;
    if (mode == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU &&
        g_Practice.practiceMenuScreen == 6) {
        practice_showOnlySelectedCharacter();
    } else if (status != GAME_STATUS_GAME_START_MOVIE && hugeAnimStruct._307A != 0) {
        if (g_pCutsceneState->activeInd != 0) {
            syncAnimObjectsToFieldersAndRunners();
        } else if (((u8)(status - GAME_STATUS_PAUSED) <= 1 ||
                    g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU ||
                    g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_LOAD_PRACTICE_SCREEN ||
                    (mode == GAME_TYPE_PRACTICE && g_Practice.tutorialState == 0)) &&
                   !(mode == GAME_TYPE_TOY_FIELD && status == GAME_STATUS_PAUSED)) {
            hideBallModels();
            hideAllFielderModels();
            hideAllRunnerModels();
            hideBallModel4();
            g_HudEventQueue.currentEvent = HUD_BANNER_NONE;
        } else {
            ballAnimations();
            displayBallTrail();
            animateDefence();
            animateOffence();
            emptyFunction();
            animateShadows_nonBall();
            updateAtBatEffects();
        }
    }
    if (settings->GameModeSelected == GAME_TYPE_PRACTICE) {
        animatePracticeScene();
    } else {
        animateMatchScene();
    }
}

// .text:0x0006C150 size:0x88 mapped:0x806AB1E4
void initMatchAnimationState(void) {
    MATCH_HUD_S16(MATCH_HUD_LOAD_BATTER_CHAR) = -1;
    MATCH_HUD_S16(MATCH_HUD_LOAD_NEXT_BATTER_CHAR) = -1;
    MATCH_HUD_S16(MATCH_HUD_LOAD_NEXT_BATTER_CHAR_2) = -1;
    ballVisuals_resetStarTypeAndTrail();
    resetPlayAnimationStates();
    initMatchHud();
    if (g_d_GameSettings.minigamesEnabled) {
        hugeAnimStruct._307E = 0;
    } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
        hugeAnimStruct._307A = 1;
        hugeAnimStruct._307E = 1;
    }
}

// .text:0x0006C13C size:0x14 mapped:0x806AB1D0
void clearInningOverBannerFlag(void) {
    g_Scores.sideRetiredBannerQueued = 0;
}

// .text:0x0006C108 size:0x34 mapped:0x806AB19C
void clearVsMatchupFlag(void) {
    fn_3_B93C8(1);
    g_MatchHudState[MATCH_HUD_VS_MATCHUP] = 0;
}

// .text:0x0006C0E0 size:0x28 mapped:0x806AB174
void resetPlayAnimFlags(void) {
    MATCH_HUD_S16(0x90) = -1;
    MATCH_HUD_S16(0x92) = 0;
    g_MatchHudState[MATCH_HUD_OUT_BANNERS] = 0;
    g_MatchHudState[MATCH_HUD_TOY_FIELD_SIDE_OVER_QUEUED] = 0;
    g_MatchHudState[MATCH_HUD_SCOUT_COUNTDOWN_SHOWN] = 0;
}

// .text:0x0006C000 size:0xE0 mapped:0x806AB094
void practice_showOnlySelectedCharacter(void) {
    int i;
    AnimObject* obj;

    hugeAnimStruct._2D68 = -1;
    for (i = 0; i < TRANSITION_OBJECT_COUNT; i++) {
        if (ANIM_OBJ(i) != NULL) {
            ANIM_OBJ(i)->displayState = 0;
        }
    }
    if (g_Practice.practiceState != PRACTICE_STATE_6 && g_Practice.practiceState > PRACTICE_STATE_1) {
        obj = ANIM_OBJ(9);
        if (obj != NULL && g_Minigame.charLoadPending[0] == 0 && (s8)g_Minigame.selectSlots[0].loadedCharID >= 0 && (s8)g_Minigame.selectSlots[0].charReadyInd != 0 &&
            (s8)g_Minigame.selectSlotState[0] >= 0) {
            obj->displayState = 1;
            obj->pos.x = charSelectFielderPositions[0];
            obj->pos.y = -charSelectFielderPositions[1];
            obj->pos.z = charSelectFielderPositions[2];
            obj->rotation.x = 0.0f;
            obj->rotation.y = 0.0f;
            obj->rotation.z = 0.0f;
        }
    }
}

// .text:0x0006BEA4 size:0x15C mapped:0x806AAF38
void syncAnimObjectsToFieldersAndRunners(void) {
    int i;
    AnimObject* obj;
    InMemRunnerType* runner;

    hideBallModels();
    hideAllFielderModels();
    hideAllRunnerModels();
    g_HudEventQueue.currentEvent = HUD_BANNER_NONE;
    for (i = 0; i < TRANSITION_OBJECT_COUNT; i++) {
        if (g_pCutsceneState->setupEntry[i] < 0) {
            continue;
        }
        obj = ANIM_OBJ(i);
        if (obj == NULL) {
            continue;
        }
        obj->displayState = g_pCutsceneState->visibleInd[i];
        if (i <= 8) {
            g_pCutsceneState->setupAppliedInd[i] = 0;
            if (g_Fielders[i].rosterLocation != -1) {
                obj->pos.x = g_Fielders[i].pos.x;
                obj->pos.y = g_Fielders[i].pos.y;
                obj->pos.z = g_Fielders[i].pos.z;
                obj->rotation.y = g_Fielders[i].desiredMovementDirection;
            }
        } else if (i <= 12) {
            runner = &g_Runners[i - 9];
            g_pCutsceneState->setupAppliedInd[i] = 0;
            if (runner->rosterID != -1) {
                obj->pos.x = runner->position.x;
                obj->pos.y = runner->position.y;
                obj->pos.z = runner->position.z;
                obj->rotation.y = runner->runningAngle;
            }
        }
        obj->rotation.x = 0.0f;
        obj->rotation.z = 0.0f;
    }
}
