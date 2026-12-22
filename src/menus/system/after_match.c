#include "menus/system/after_match.h"
#include "menus/system/menu_screen.h"
#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_menus_challenge_file_select
#include "header_rep_data.h"
#include "menus/system/debug_menu_text.h"
#include "menus/system/menu_work.h"
#include "static/menu_control.h"
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "musyx/musyx.h"
#include "Dolphin/gx.h"
#include "main/ui/File_0x800204cc.h"
#include "main/system/scene_task_list.h"
#include "main/file/assets.h"

/* The drawing task that runs the challenge file-select screen; only the step
 * counter and the owning scene node are used. */
typedef struct {
    /* 0x00 */ u8 _00[0xC];
    /* 0x0C */ DrawingSceneStruct *scene;
    /* 0x10 */ u8 _10[0x28 - 0x10];
    /* 0x28 */ s8 step;
} ChallengeFileTask;

enum {
    AFTER_MATCH_STEP_RESET = 0,
    AFTER_MATCH_STEP_FADE_IN = 1,
    AFTER_MATCH_STEP_DONE = 4,
};

enum {
    FILE_TASK_STEP_START = 0,
    FILE_TASK_STEP_WAIT_SCENE = 1,
    FILE_TASK_STEP_WAIT_A = 2,
    FILE_TASK_STEP_WAIT_EXIT = 3,
    FILE_TASK_STEP_FINISH = 4,
};

static int lbl_2_bss_1598;
extern MenuControl *lbl_2_bss_1A823C;
extern u8 *menuWork;
extern u8 *challengeState;
extern u8 lbl_8037169C[0x1C];

void clearModelState(void);
void changeScreenVariables(u16 screen);
void fn_2_4AB1C(void);
int fn_2_46D00(void);

#define WB(off) (menuWork[(off)])

DebugMenuText lbl_2_data_2B78 = {
    { "BAT FIRST", "BAT LAST" },
    "FL",
    "PC",
    { "RR", "RL", "LR", "LL" },
    { "OFF", "ON" },
    { "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET" },
    { "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>" },
    { 0x0000FF0F, 0x0000880F, 0x00000FFF, 0x0000088F, 0x0000F0FF, 0x0000808F, 0x0000F00F, 0x0000800F },
    { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 },
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7, 0, 0, 0 },
};

GXColor lbl_2_data_2E3C = { 0, 0, 0, 0 };
#if VERSION <= VERSION_JP
/* Nothing reads these two file records. */
u32 lbl_2_data_2E78[8] = { ASSET_TEX_MENU_SCREEN_BACKGROUNDS_TEAM_SETUP, ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS };
#endif

// .text:0x0001A420 size:0xA8 mapped:0x806594B4
BOOL fn_2_1A420(void) {
    BOOL found = FALSE;

    if (lbl_2_bss_1A823C->sceneMode == 3) {
        fn_2_4AB1C();
        if ((s8)WB(0x197843) == 0) {
            if (challengeState[0x441C] == 5) {
                if (fn_2_46D00() != 0) {
                    found = TRUE;
                }
            } else if (challengeState[0x4426] & 0x20) {
                found = TRUE;
            }
        }
    }
    return (u8)(found != 0);
}

// .text:0x0001A2AC size:0x174 mapped:0x80659340
void afterMatch_drawTask(void) {
    ChallengeFileTask *task = (ChallengeFileTask *)currentDrawingItem;

    switch (task->step) {
    case FILE_TASK_STEP_START:
        WB(0x19783E) = 0;
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        task->step = FILE_TASK_STEP_WAIT_SCENE;
        break;
    case FILE_TASK_STEP_WAIT_SCENE:
        if (lbl_8037169C[0x12] != 0) {
            task->step = FILE_TASK_STEP_WAIT_A;
        }
        break;
    case FILE_TASK_STEP_WAIT_A:
        if (g_PadInput[(s8)WB(0x190000 + MENU_WORK_ACTIVE_PORT)].trg & INPUT_BUTTON_A) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            task->step = FILE_TASK_STEP_WAIT_EXIT;
        }
        break;
    case FILE_TASK_STEP_WAIT_EXIT:
        if (lbl_8037169C[0x13] != 0) {
            task->step = FILE_TASK_STEP_FINISH;
        }
        break;
    case FILE_TASK_STEP_FINISH:
        task->scene->state = 1;
        removeCurrentDrawingItem();
        task->step = FILE_TASK_STEP_START;
        break;
    }
    if (WB(0x19783F) == 1) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        task->step = FILE_TASK_STEP_START;
    }
}

// .text:0x0001A1B4 size:0xF8 mapped:0x80659248
void afterMatchScreen(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    switch (lbl_2_bss_1598) {
    case AFTER_MATCH_STEP_RESET:
        clearModelState();
        item->state = 0;
        GXSetCopyClear(lbl_2_data_2E3C, 0xFFFFFF);
        lbl_2_bss_1598 = AFTER_MATCH_STEP_FADE_IN;
        break;
    case AFTER_MATCH_STEP_FADE_IN:
        sndVolume(0x7F, 0xA, 0xFF);
        lbl_2_bss_1598 = AFTER_MATCH_STEP_DONE;
        break;
    case 2:
        lbl_2_bss_1598 = AFTER_MATCH_STEP_DONE;
        break;
    case AFTER_MATCH_STEP_DONE:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            changeScreenVariables(MENU_SCREEN_MAIN_MENU);
        } else {
            changeScreenVariables(MENU_SCREEN_CHALLENGE);
        }
        break;
    }
}
