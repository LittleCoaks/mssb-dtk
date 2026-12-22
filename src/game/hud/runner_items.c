#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_runnerItems
#include "header_rep_data.h"
#include "game/hud/runner_items.h"
#include "game/animation/animation_init.h"
#include "game/camera/camera.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/scene_task_list.h"
#include "HugeAnimStruct.h"

extern AnimScreenState* g_pCutsceneState;

/* The drawing-script node in currentDrawingItem, with the fields this file uses. */
typedef struct RunnerDrawingNode {
    /*0x00*/ u8 _00[0x0C];
    /*0x0C*/ struct RunnerDrawingNode *parent;
    /*0x10*/ s16 done; // set on the parent when this node finishes
    /*0x12*/ u8 _12[0x18 - 0x12];
    /*0x18*/ s16 framesLeft;
    /*0x1A*/ u8 _1A[0x22 - 0x1A];
    /*0x22*/ s16 state;
} RunnerDrawingNode;

#define ANIM_OBJ(i) ((AnimObject*)hugeAnimStruct.objects[i])

// .text:0x00021C7C size:0x14
void cutscene_setActorDisplayState(int slot, int value) {
    g_pCutsceneState->displayState[slot] = value;
}

// .text:0x00021BDC size:0xA0
void fn_3_21BDC(void) {
    RunnerDrawingNode *node = (RunnerDrawingNode *)currentDrawingItem;

    switch (node->state) {
    case 0:
        node->state = 1;
        node->framesLeft = 0x5A;
        break;
    case 1:
        if (node->framesLeft-- == 0) {
            node->state = 2;
        }
        break;
    case 2:
        node->parent->done = 1;
        removeCurrentDrawingItem();
        node->state = 0;
        break;
    }
}

// .text:0x00021AA8 size:0x134
void homeRunTrot_shakeCameraOnFootsteps(void) {
    RunnerDrawingNode *node = (RunnerDrawingNode *)currentDrawingItem;
    InMemRunnerType *runner = &g_Runners[0];
    AnimObject *obj = ANIM_OBJ(9);

    switch (node->state) {
    case 0:
        if (runner->charID == CHAR_ID_DK || runner->charID == CHAR_ID_BOWSER) {
            node->state = 1;
        } else {
            node->state = 3;
        }
        break;
    case 1:
        if (node->framesLeft-- == 0) {
            node->state = 2;
        }
        break;
    case 2:
        if ((obj->footLanded & 2) || (obj->footLanded & 1)) {
            camera_startShake();
        }
        if (g_pCutsceneState->footstepShakeActive == 0) {
            node->state = 3;
        }
        break;
    case 3:
        camera_stopShake();
        g_pCutsceneState->footstepShakeActive = 0;
        ((RunnerDrawingNode *)currentDrawingItem)->parent->done = 1;
        removeCurrentDrawingItem();
        node->state = 0;
        break;
    }
}

// .text:0x000219CC size:0xDC
void assignFielderRosterSlotsSkippingCaptain(void) {
    int i;
    int count = 0;
    GameInitVariables *settings = &g_d_GameSettings;
    GameControlsStruct *game = &g_GameLogic;
    InMemFielder *fielder;

    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        fielder = &g_Fielders[i];
        if (game->Team_CaptainRosterLoc[settings->humanTeamNumber] == ANIM_OBJ(i)->rosterLoc) {
            fielder->rosterLocSkippingCap = 0;
        } else {
            fielder->rosterLocSkippingCap = ++count;
        }
    }
}
