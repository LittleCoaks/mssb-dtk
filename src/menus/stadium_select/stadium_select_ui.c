#include "menus/stadium_select/stadium_select_ui.h"
#include "menus/stadium_select/stadium_select.h"
#include "main/challenge/unlocks.h"
#include "menus/system/menu_work_buffer.h"
#include "menus/system/menu_utils.h"
#include "menus/character_select/menu_cursors.h"

#include "menus/system/yd_step.h"
#include "main/text/text.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/scene_task_list.h"
#include "main/ui/ui_records.h"
#include "main/ui/spani_default.h"
#include "main/frontend/process_code_update.h"
#include "main/frontend/cursor_lock.h"
#include "Dolphin/pad.h"
#include "menus/character_select/css_work.h"
#include "menus/character_select/scene_anim.h"
#include "menus/system/menu_screen.h"
#include "main/file/assets.h"
#include "main/frontend/menu_header.h"
#include "main/mcard/mcard_message_box.h"
#include "main/frontend/game_set_up_step.h"
#include "main/graphics/graphic.h"
#include "main/sound/sound_setup.h"
#include "main/system/main.h"
#include "main/system/progressive_mode.h"
#include "main/team_management/team_management.h"
#include "menus/character_select/team_panels.h"
#include "menus/character_select/text_744C8.h"
#include "static/menu_control.h"
#include "musyx/musyx.h"


#if VERSION <= VERSION_JP
#endif

static u8 lbl_2_bss_ABC4[0x6D4];
static u8 stadiumPreviewWrapped;

static char debugBatOrder_stadiumSelectUI[2][0x20] = { "BAT FIRST", "BAT LAST" };
static char debugFlPc_stadiumSelectUI[2][0x20] = { "FL", "PC" };
static char debugHands_stadiumSelectUI[4][4] = { "RR", "RL", "LR", "LL" };
static char debugOffOn_stadiumSelectUI[2][0x20] = { "OFF", "ON" };
static char debugMenuItems_stadiumSelectUI[5][0x20] = {
    "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET",
};
static char debugPortLabels_stadiumSelectUI[8][0x20] = {
    "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>",
};
static u32 debugColors_stadiumSelectUI[8] = { 0xFF0F, 0x880F, 0x0FFF, 0x088F, 0xF0FF, 0x808F, 0xF00F, 0x800F };
static s16 captainCharIDs_stadiumSelectUI[NUM_CAPTAINS] = { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 };
static u8 captainIconMaps_stadiumSelectUI[2][13] = {
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7 },
};
static u8 lbl_2_data_2DC5C[40] = {
    2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
    4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
};
static E(u8, STADIUM_ID) stadiumCursorToStadiumID[8] = {
    STADIUM_ID_MARIO_STADIUM, STADIUM_ID_PEACH_GARDEN, STADIUM_ID_WARIO_PALACE,
    STADIUM_ID_YOHSI_PARK, STADIUM_ID_DK_JUNGLE, STADIUM_ID_BOWSERS_CASTLE,
};
// Rows of stadiumSelectLayout.
enum {
    REC_STADIUM_PREVIEW_IN = 0,   // the preview picture that comes in; plays forward
    REC_STADIUM_PREVIEW_OUT = 1,  // the preview picture that goes out; plays back
    REC_STADIUM_CELL = 6,         // 6 + i: the grid cell of stadium i
};

static UIRecordDescriptor stadiumSelectLayout[] = {
    UI_DESC(31, UI_DESC_STOPPED, 20, UI_NO_PARENT, 6, 0),  // REC_STADIUM_PREVIEW_IN
    { 0, 31, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_STOPPED, 20, UI_NO_PARENT, 6, 0.0f, FALSE, 1, 0 },  // REC_STADIUM_PREVIEW_OUT
    UI_DESC(33, UI_DESC_PLAYING, 7, UI_NO_PARENT, 6, 0),
    UI_DESC(35, UI_DESC_PLAYING, 7, UI_NO_PARENT, 6, 0),
    UI_DESC(38, UI_DESC_STOPPED, 7, UI_NO_PARENT, 6, 0),
    UI_DESC(29, UI_DESC_PLAYING, 6, UI_NO_PARENT, 6, 0),
    { 0, 27, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_STOPPED, 5, 5, 6, 0.0f, FALSE, 1, 5 },  // REC_STADIUM_CELL
    { 0, 27, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_STOPPED, 5, 5, 6, 0.0f, FALSE, 1, 4 },
    { 0, 27, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_STOPPED, 5, 5, 6, 0.0f, FALSE, 1, 3 },
    { 0, 27, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_STOPPED, 5, 5, 6, 0.0f, FALSE, 1, 2 },
    { 0, 27, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_STOPPED, 5, 5, 6, 0.0f, FALSE, 1, 1 },
    { 0, 27, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_STOPPED, 5, 5, 6, 0.0f, FALSE, 1, 0 },
    { UI_DESC_END },
    UI_DESC(31, UI_DESC_PLAYING, 8, UI_NO_PARENT, 6, 0),
    UI_DESC(31, UI_DESC_PLAYING, 8, UI_NO_PARENT, 6, 0),
    UI_DESC(33, UI_DESC_PLAYING, 7, UI_NO_PARENT, 6, 0),
    UI_DESC(35, UI_DESC_PLAYING, 7, UI_NO_PARENT, 6, 0),
    UI_DESC(38, UI_DESC_STOPPED, 7, UI_NO_PARENT, 6, 0),
    UI_DESC(28, UI_DESC_PLAYING, 6, UI_NO_PARENT, 6, 0),
    UI_DESC(27, UI_DESC_STOPPED, 5, 5, 6, 4),
    UI_DESC(27, UI_DESC_STOPPED, 5, 5, 6, 3),
    UI_DESC(27, UI_DESC_STOPPED, 5, 5, 6, 2),
    UI_DESC(27, UI_DESC_STOPPED, 5, 5, 6, 1),
    UI_DESC(27, UI_DESC_STOPPED, 5, 5, 6, 0),
    { UI_DESC_END },
    UI_DESC(EU_US_JP(302, 301, 297), UI_DESC_PLAYING, 22, UI_NO_PARENT, 1, 0),
    { 0, EU_US_JP(302, 301, 297), { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_PLAYING, 22, UI_NO_PARENT, 1, 0.0f, FALSE, 1, 0 },
    UI_DESC(EU_US_JP(303, 302, 298), UI_DESC_PLAYING, 22, UI_NO_PARENT, 1, 0),
    { UI_DESC_END },
};
// Rows of challengeDifficultyLayout.
enum {
    REC_DIFFICULTY_ICON = 3,      // 3 + i: the icon of difficulty i
    REC_DIFFICULTY_CLEARED = 9,   // the mark for a cleared difficulty
};

static UIRecordDescriptor challengeDifficultyLayout[] = {
    UI_DESC(32, UI_DESC_STOPPED, 21, UI_NO_PARENT, 9, 0),
    UI_DESC(33, UI_DESC_STOPPED, 8, UI_NO_PARENT, 9, 0),
    UI_DESC(37, UI_DESC_PLAYING, 21, UI_NO_PARENT, 9, 0),
    UI_DESC(105, UI_DESC_STOPPED, 21, 2, 9, 3),  // REC_DIFFICULTY_ICON
    UI_DESC(105, UI_DESC_STOPPED, 21, 2, 9, 2),
    UI_DESC(105, UI_DESC_STOPPED, 21, 2, 9, 1),
    UI_DESC(105, UI_DESC_STOPPED, 21, 2, 9, 0),
    UI_DESC(99, UI_DESC_PLAYING, 8, UI_NO_PARENT, 9, 0),
    UI_DESC(98, UI_DESC_PLAYING, 8, UI_NO_PARENT, 9, 0),
    UI_DESC(36, UI_DESC_HIDDEN, 8, UI_NO_PARENT, 9, 0),  // REC_DIFFICULTY_CLEARED
    UI_DESC(97, UI_DESC_PLAYING, 8, UI_NO_PARENT, 9, 0),
    UI_DESC(90, UI_DESC_STOPPED, 7, 10, 9, 0),
    UI_DESC(93, UI_DESC_STOPPED, 7, 10, 9, 1),
    { UI_DESC_END },
};

static u32 MenuCommonTexFiles_stadiumSelectUI[][4] = {
    { ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS },
    { ASSET_TEX_HELP_TEXT_PAGES },
    { ASSET_TEX_OPTIONS_SCREEN_TEXT },
    { ASSET_TEX_TEAM_NAME_LOGOS_ALL_CAPTAINS },
    { ASSET_TEX_TEAM_NAME_LOGOS_MARIO },
    { ASSET_TEX_TEAM_NAME_LOGOS_LUIGI },
    { ASSET_TEX_TEAM_NAME_LOGOS_PEACH },
    { ASSET_TEX_TEAM_NAME_LOGOS_DAISY },
    { ASSET_TEX_TEAM_NAME_LOGOS_YOSHI },
    { ASSET_TEX_TEAM_NAME_LOGOS_BIRDO },
    { ASSET_TEX_TEAM_NAME_LOGOS_WARIO },
    { ASSET_TEX_TEAM_NAME_LOGOS_WALUIGI },
    { ASSET_TEX_TEAM_NAME_LOGOS_DONKEY_KONG },
    { ASSET_TEX_TEAM_NAME_LOGOS_DIDDY_KONG },
    { ASSET_TEX_TEAM_NAME_LOGOS_BOWSER },
    { ASSET_TEX_TEAM_NAME_LOGOS_BOWSER_JR },
};
// Rows of menuBackgroundLayout (defined in text_744C8.c).
enum {
    REC_MENU_BG_IN = 0,           // the new background; plays forward
    REC_MENU_BG_OUT = 1,          // the old background; plays back
    REC_MENU_BG_CURRENT = 2,      // element: the new background
    REC_MENU_BG_PREVIOUS = 3,     // element: the old background
};
static s8 stadiumCursorShown = -1;
static s8 stadiumCursorPrevious = -1;

/* Static_Stats_Tables + 0x4748: the scene node of the shared menu background. */
#define PREVIEW_TIMER(scene) (((StadiumScene *)(scene))->previewTimer)

static inline s16 stadiumPreviewIcon(s32 current, s16 special) {
    BOOL locked = FALSE;

    if (stadiumCursorToStadiumID[menuCursors.stadium] == STADIUM_ID_BOWSERS_CASTLE && superstarUnlocked[UNLOCK_BOWSERS_CASTLE] == 0) {
        locked = TRUE;
    }
    return locked ? special : stadiumCursorToStadiumID[current];
}

// Process codes that twoChoicePrompt writes to gameSetUpStep.currentCharacterSelectProcess[0].
// They are not the CHAR_SELECT_PROCESS_CAP_* codes, which have other values.
// The cursor index is menuCursors.mainMenu: 1 toggles it to 0, 0 toggles it to 1.
typedef enum _TWO_CHOICE_PROMPT_PROCESS {
    TWO_CHOICE_PROMPT_PROCESS_OPEN = 0,               // the prompt starts
    TWO_CHOICE_PROMPT_PROCESS_CURSOR_TO_CHOICE_0 = 1, // the cursor moved to the first choice
    TWO_CHOICE_PROMPT_PROCESS_CURSOR_TO_CHOICE_1 = 2, // the cursor moved to the second choice
    TWO_CHOICE_PROMPT_PROCESS_DECIDED = 3,            // A, or B on the second choice, or the timer ran out
    TWO_CHOICE_PROMPT_PROCESS_CLOSE = 4,              // the prompt closes
} TWO_CHOICE_PROMPT_PROCESS;

// The stadium icon shown while Bowser's Castle is locked. The big preview uses one texture
// (parts 0 and 1), and the grid cells and the small thumbnails (parts 2 and 3) use another.
#define STADIUM_ICON_LOCKED_PREVIEW 0x12
#define STADIUM_ICON_LOCKED_THUMB 6

#define PROMPT_TIMEOUT US_JP(600, 1200) /* idle frames until the prompt confirms by itself */
#define PROMPT_TIMER US_JP(menuCursors.mainMenuPrev, menuCursors.promptTimer)
#define TWO_CHOICE_PROMPT_CLOSE_DELAY_FRAMES 180 /* frames the prompt stays open after a choice */

// currentDrawingItem->state in twoChoicePrompt_updateTask
enum {
    TWO_CHOICE_PROMPT_TASK_OPEN,
    TWO_CHOICE_PROMPT_TASK_WAIT,
};

// .text:0x00085310 size:0x1A0 mapped:0x806C43A4
BOOL twoChoicePrompt_handleInput(u16 held, u16 buttons, u32 repeat) {
    u16 repeat16 = repeat;
    BOOL result = FALSE;

    if ((repeat & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) != 0) {
        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
        if (menuCursors.mainMenu == 1) {
            updateCharacterSelectProcessCode(0, TWO_CHOICE_PROMPT_PROCESS_CURSOR_TO_CHOICE_0);
        } else {
            updateCharacterSelectProcessCode(0, TWO_CHOICE_PROMPT_PROCESS_CURSOR_TO_CHOICE_1);
        }
        menuCursors.mainMenu ^= 1;
    } else if ((buttons & PAD_BUTTON_A) != 0) {
        sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[MENU_SFX_CONFIRM - MENU_SFX_CURSOR], SOUND_PAN_CENTER, 0);
        updateCharacterSelectProcessCode(0, TWO_CHOICE_PROMPT_PROCESS_DECIDED);
        result = TRUE;
    } else if ((buttons & PAD_BUTTON_B) != 0) {
        sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[MENU_SFX_CANCEL - MENU_SFX_CURSOR], SOUND_PAN_CENTER, 0);
        if (menuCursors.mainMenu == 1) {
            updateCharacterSelectProcessCode(0, TWO_CHOICE_PROMPT_PROCESS_DECIDED);
            result = TRUE;
        } else {
            updateCharacterSelectProcessCode(0, TWO_CHOICE_PROMPT_PROCESS_CURSOR_TO_CHOICE_1);
            menuCursors.mainMenu = 1;
        }
    }

    if ((held | buttons | repeat16) != 0) {
        PROMPT_TIMER = PROMPT_TIMEOUT;
    } else {
        s32 remaining = PROMPT_TIMER - 1;

        PROMPT_TIMER = remaining;
        if (remaining == 0) {
            updateCharacterSelectProcessCode(0, TWO_CHOICE_PROMPT_PROCESS_DECIDED);
            result = TRUE;
        }
    }
    return result;
}

// .text:0x000851A8 size:0x168 mapped:0x806C423C
void twoChoicePrompt_updateTask(void) {
    switch (currentDrawingItem->state) {
    case TWO_CHOICE_PROMPT_TASK_OPEN:
        updateCharacterSelectProcessCode(0, TWO_CHOICE_PROMPT_PROCESS_OPEN);
        currentDrawingItem->state = currentDrawingItem->state + 1;
    case TWO_CHOICE_PROMPT_TASK_WAIT:
        if (gameSetUpStep.stepFlags[0][0] == SET_UP_STEP_START) {
            gameSetUpStep.stepFlags[0][0] = SET_UP_STEP_PLAYING;
            makeCursorUnmovable(0);
            switch (gameSetUpStep.currentCharacterSelectProcess[0]) {
            case TWO_CHOICE_PROMPT_PROCESS_DECIDED:
                break;
            case TWO_CHOICE_PROMPT_PROCESS_CLOSE:
                makeCursorMovable(0);
                break;
            }
        }
        if (gameSetUpStep.stepFlags[0][0] == SET_UP_STEP_PLAYING) {
            switch (gameSetUpStep.currentCharacterSelectProcess[0]) {
            case TWO_CHOICE_PROMPT_PROCESS_OPEN:
            case TWO_CHOICE_PROMPT_PROCESS_CURSOR_TO_CHOICE_0:
            case TWO_CHOICE_PROMPT_PROCESS_CURSOR_TO_CHOICE_1:
                gameSetUpStep.stepFlags[0][0] = SET_UP_STEP_DONE;
                makeCursorMovable(0);
                break;
            case TWO_CHOICE_PROMPT_PROCESS_DECIDED:
                if (menuCursors.mainMenu == 0) {
                    gameSetUpStep.stepFlags[0][0] = SET_UP_STEP_DONE;
                    insertSceneTask(twoChoicePrompt_closeAfterDelayTask, currentDrawingItem->priority)->state = TWO_CHOICE_PROMPT_CLOSE_DELAY_FRAMES;
                } else {
                    updateCharacterSelectProcessCode(0, TWO_CHOICE_PROMPT_PROCESS_CLOSE);
                }
                break;
            case TWO_CHOICE_PROMPT_PROCESS_CLOSE:
                gameSetUpStep.stepFlags[0][0] = SET_UP_STEP_DONE;
                makeCursorMovable(0);
                removeCurrentDrawingItem();
                break;
            }
        }
        break;
    }
}

#if VERSION <= VERSION_JP
// The USA release has this in the DOL, as setProgressiveMode.
void menuSetProgressiveMode(BOOL enable) {
    if (enable) {
        OSSetProgressiveMode(TRUE);
        setNtsc480iMode();
    } else {
        OSSetProgressiveMode(FALSE);
    }
    setProgressiveModeFlag(enable);
}

#endif
// .text:0x00085160 size:0x48 mapped:0x806C41F4
void twoChoicePrompt_closeAfterDelayTask(void) {
    if (--currentDrawingItem->state == 0) {
        updateCharacterSelectProcessCode(0, TWO_CHOICE_PROMPT_PROCESS_CLOSE);
        removeCurrentDrawingItem();
    }
}

// .text:0x0008515C size:0x4 mapped:0x806C41F0
void fn_2_8515C(void) {
    return;
}

// .text:0x00085108 size:0x54 mapped:0x806C419C
void stadiumSelect_startScene(void) {
    menuNumber.screen = MENU_HEADER_STADIUM_SELECT;
    menuNumber.prevLabel = menuNumber.label;
    menuNumber.label = menuHeaderScreens[MENU_HEADER_STADIUM_SELECT].label;
    insertSceneTask(stadiumSelect_initSceneTask, 0x3000);
}

// .text:0x00084FA8 size:0x160 mapped:0x806C403C
void stadiumSelect_initSceneTask(void) {
    s32 i;
    s8 icon;
    DrawingSceneStruct *node;

    addGraphicsElementToScene(node = currentDrawingItem, stadiumSelectLayout);
    for (i = 0; i < STADIUM_SELECT_CURSOR_COUNT; i++) {
        if (superstarUnlocked[UNLOCK_BOWSERS_CASTLE] == 0 && stadiumCursorToStadiumID[i] == STADIUM_ID_BOWSERS_CASTLE) {
            icon = STADIUM_ICON_LOCKED_THUMB;
        } else {
            icon = stadiumCursorToStadiumID[i];
        }
        overrideUIPartTexture(node, i + REC_STADIUM_CELL, 2, 0x1E, icon);
    }
    if (superstarUnlocked[UNLOCK_BOWSERS_CASTLE] == 0 && stadiumCursorToStadiumID[menuCursors.stadium] == STADIUM_ID_BOWSERS_CASTLE) {
        icon = STADIUM_ICON_LOCKED_PREVIEW;
    } else {
        icon = stadiumCursorToStadiumID[menuCursors.stadium];
    }
    if (menuCursors.stadium != 0) {
        overrideUIPartTexture(node, REC_STADIUM_PREVIEW_IN, 1, 0x20, icon);
    }
    stadiumSelectFlags[STADIUM_SELECT_REMOVE_SCENE] = 0;
    PREVIEW_TIMER(node) = 0;
    currentDrawingItem->func = stadiumSelect_updateScene;
}

// .text:0x000845A8 size:0xA00 mapped:0x806C363C
void stadiumSelect_updateScene(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;
    u8 base;
    s32 first;
    s32 i;
    s32 current;
    s32 icon;

    if (stadiumSelectFlags[STADIUM_SELECT_REMOVE_SCENE]) {
        stadiumSelectFlags[STADIUM_SELECT_REMOVE_SCENE] = 0;
        stadiumCursorShown = -1;
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
        return;
    }
    stadiumCursorPrevious = -1;
    switch (gameSetUpStep.currentCharacterSelectProcess[0]) {
    case CHAR_SELECT_PROCESS_STADIUM_ENTER:
        stadiumSelect_updateEnterAnim(scene);
        break;
    case CHAR_SELECT_PROCESS_STADIUM_EXIT:
        stadiumSelect_updateExitAnim(scene);
        break;
    case CHAR_SELECT_PROCESS_STADIUM_RETURN:
        stadiumSelect_updateReturnAnim(scene);
        break;
    case CHAR_SELECT_PROCESS_STADIUM_CONFIRM:
        stadiumSelect_updateConfirmAnim(scene);
        break;
    case CHAR_SELECT_PROCESS_STADIUM_LEAVE:
        stadiumSelect_updateLeaveAnim(scene);
        break;
    case CHAR_SELECT_PROCESS_STADIUM_CURSOR_MOVE:
        stadiumSelect_updateCursorMoveAnim(scene, menuCursors.stadium);
        break;
    }
    if (stadiumSelectFlags[STADIUM_SELECT_REMOVE_SCENE] == 0 && gameSetUpStep.currentCharacterSelectProcess[0] != CHAR_SELECT_PROCESS_STADIUM_CONFIRM &&
        gameSetUpStep.currentCharacterSelectProcess[0] != CHAR_SELECT_PROCESS_STADIUM_EXIT) {
        current = menuCursors.stadium;
        if (menuControlVariables->currentScreen != MENU_SCREEN_GAME_SETTINGS && cssWork.stadiumChosen == 0 && stadiumCursorShown == current &&
            stadiumCursorPrevious == -1) {
            if (superstarUnlocked[UNLOCK_BOWSERS_CASTLE] == 0 && stadiumCursorToStadiumID[current] == STADIUM_ID_BOWSERS_CASTLE) {
                overrideUIPartTexture(scene, REC_STADIUM_PREVIEW_IN, 1, 0x20, STADIUM_ICON_LOCKED_PREVIEW);
                overrideUIPartTexture(scene, REC_STADIUM_PREVIEW_OUT, 1, 0x20, STADIUM_ICON_LOCKED_PREVIEW);
                return;
            }
            for (i = 0; i < 3; i++) {
                if (PREVIEW_TIMER(scene) == i * 100) {
                    base = stadiumCursorToStadiumID[current];
                    first = base + i * 6;
                    if (stadiumPreviewWrapped) {
                        icon = base + 12;
                        stadiumPreviewWrapped = 0;
                    } else if (i != 0) {
                        icon = base + (i - 1) * 6;
                    } else {
                        icon = base;
                    }
                    UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->frame = 0;
                    UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->frame = UI_FRAME(10);
                    overrideUIPartTexture(scene, REC_STADIUM_PREVIEW_IN, 1, 0x20, first);
                    overrideUIPartTexture(scene, REC_STADIUM_PREVIEW_OUT, 1, 0x20, icon);
                    UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->rgba = (UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->rgba & 0xFFFFFF00) | 0xFF;
                    UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->rgba = (UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->rgba & 0xFFFFFF00) | 0xFF;
                    UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->playMode = UI_PLAY_FORWARD;
                    UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->playMode = UI_PLAY_BACKWARD;
                }
            }
            stopUIRecordAtFrame(scene, REC_STADIUM_PREVIEW_IN, 10);
            stopUIRecordAtFrame(scene, REC_STADIUM_PREVIEW_OUT, 0);
            PREVIEW_TIMER(scene)++;
            if ((s32)PREVIEW_TIMER(scene) > 300) {
                PREVIEW_TIMER(scene) = 0;
                stadiumPreviewWrapped = 1;
            }
        }
    }
}

// .text:0x00084388 size:0x220 mapped:0x806C341C
void stadiumSelect_updateEnterAnim(MenuScene *scene) {
    s32 i;
    s32 count;
    s32 cursor;

    if (isStepClear(gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0])) {
        UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->frame = 0;
        UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->playMode = UI_PLAY_FORWARD;
        cursor = menuCursors.stadium;
        UI_RECORD(scene, 4)->frame = 0;
        UI_RECORD(scene, 4)->playMode = UI_PLAY_FORWARD;
        for (i = REC_STADIUM_CELL; i < REC_STADIUM_CELL + 6; i++) {
            UI_RECORD(scene, i)->rgba = (UI_RECORD(scene, i)->rgba & ~0xFF) | 0xFF;
        }
        CHANNEL_RECORD(scene, cursor, REC_STADIUM_CELL)->frame = UI_FRAME(1);
        CHANNEL_RECORD(scene, cursor, REC_STADIUM_CELL)->playMode = UI_PLAY_FORWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] = SET_UP_STEP_PLAYING;
    }

    if (gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] != SET_UP_STEP_PLAYING) {
        return;
    }
    count = isAnimationDone(scene, REC_STADIUM_PREVIEW_IN, 10);
    if (count + isAnimationDone(scene, 4, 20) == 2) {
        stadiumCursorShown = menuCursors.stadium;
        makeCursorMovable(0);
        gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] = SET_UP_STEP_DONE;
    }
}

// .text:0x00084194 size:0x1F4 mapped:0x806C3228
void stadiumSelect_updateExitAnim(MenuScene *scene) {
    s32 count;

    if (isStepClear(gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0])) {
        UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->frame = UI_FRAME(10);
        UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->frame = UI_FRAME(10);
        UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 2)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 3)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 5)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 4)->playMode = UI_PLAY_BACKWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] = SET_UP_STEP_PLAYING;
    }

    if (gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] != SET_UP_STEP_PLAYING) {
        return;
    }
    count = isAnimationDone(scene, REC_STADIUM_PREVIEW_IN, 0);
    count += isAnimationDone(scene, REC_STADIUM_PREVIEW_OUT, 0);
    count += isAnimationDone(scene, 2, 0);
    count += isAnimationDone(scene, 3, 0);
    count += isAnimationDone(scene, 5, 0);
    if (count == 5) {
        stadiumCursorShown = menuCursors.stadium;
        makeCursorMovable(0);
        gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] = SET_UP_STEP_DONE;
#if VERSION >= VERSION_US
        stadiumCursorShown = -1;
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
#else
        stadiumSelectFlags[STADIUM_SELECT_REMOVE_SCENE] = 1;
#endif
    }
}

// .text:0x00083B34 size:0x660 mapped:0x806C2BC8
void stadiumSelect_updateCursorMoveAnim(MenuScene *scene, s32 current) {
    s32 i;
    s16 icon;
    u8 previousIcon;
    s32 ready;
    s32 expected;

    if (isStepClear(gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0])) {
        for (i = 0; i < STADIUM_SELECT_CURSOR_COUNT; i++) {
            CHANNEL_RECORD(scene, i, REC_STADIUM_CELL)->playMode = UI_PLAY_STOP;
            CHANNEL_RECORD(scene, i, REC_STADIUM_CELL)->frame = 0;
        }
        if (stadiumSelectFlags[STADIUM_SELECT_ROULETTE] != 0) {
            if (*(s8 *)&stadiumSelectFlags[STADIUM_SELECT_ROULETTE_MOVES] == 0) {
                UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->rgba = (UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->rgba & 0xFFFFFF00) | 0xFF;
                UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->rgba = (UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->rgba & 0xFFFFFF00) | 0xFF;
                UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->frame = 0;
                UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->frame = UI_FRAME(10);
                overrideUIPartTexture(scene, REC_STADIUM_PREVIEW_IN, 1, 0x20, stadiumCursorToStadiumID[current]);
                if (stadiumCursorShown == -1) {
                    overrideUIPartTexture(scene, REC_STADIUM_PREVIEW_OUT, 1, 0x20, stadiumCursorToStadiumID[current]);
                } else {
                    overrideUIPartTexture(scene, REC_STADIUM_PREVIEW_OUT, 1, 0x20, stadiumCursorToStadiumID[stadiumCursorShown]);
                }
                UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->playMode = UI_PLAY_FORWARD;
                UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->playMode = UI_PLAY_FORWARD;
                current = stadiumCursorShown;
            }
        } else {
            UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->rgba = (UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->rgba & 0xFFFFFF00) | 0xFF;
            UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->rgba = (UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->rgba & 0xFFFFFF00) | 0xFF;
            UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->frame = 0;
            UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->frame = UI_FRAME(10);
            overrideUIPartTexture(scene, REC_STADIUM_PREVIEW_IN, 1, 0x20, stadiumPreviewIcon(current, STADIUM_ICON_LOCKED_PREVIEW));
            if (stadiumCursorShown == -1) {
                overrideUIPartTexture(scene, REC_STADIUM_PREVIEW_OUT, 1, 0x20, stadiumPreviewIcon(current, STADIUM_ICON_LOCKED_PREVIEW));
            } else {
                previousIcon = stadiumCursorToStadiumID[stadiumCursorShown];
                if (previousIcon == STADIUM_ID_BOWSERS_CASTLE && superstarUnlocked[UNLOCK_BOWSERS_CASTLE] == 0) {
                    icon = STADIUM_ICON_LOCKED_PREVIEW;
                } else {
                    icon = previousIcon;
                }
                overrideUIPartTexture(scene, REC_STADIUM_PREVIEW_OUT, 1, 0x20, icon);
            }
            UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->playMode = UI_PLAY_FORWARD;
            UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->playMode = UI_PLAY_BACKWARD;
        }
        CHANNEL_RECORD(scene, current, REC_STADIUM_CELL)->frame = UI_FRAME(1);
        CHANNEL_RECORD(scene, current, REC_STADIUM_CELL)->playMode = UI_PLAY_FORWARD;
        icon = stadiumPreviewIcon(current, STADIUM_ICON_LOCKED_THUMB);
        UI_RECORD(scene, 2)->frame = 0;
        overrideUIPartTexture(scene, 2, 1, 0x22, icon);
        icon = stadiumPreviewIcon(current, STADIUM_ICON_LOCKED_THUMB);
        UI_RECORD(scene, 3)->frame = 0;
        overrideUIPartTexture(scene, 3, 1, 0x25, icon);
        overrideUIPartTexture(scene, 3, 3, 0x24, icon);
        UI_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
        gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] = SET_UP_STEP_PLAYING;
    }
    if (gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] == SET_UP_STEP_PLAYING) {
        ready = 0;
        expected = 0;
        if (*(s8 *)&stadiumSelectFlags[STADIUM_SELECT_ROULETTE_MOVES] == 0) {
            ready = isAnimationDone(scene, REC_STADIUM_PREVIEW_IN, 10);
            ready += isAnimationDone(scene, REC_STADIUM_PREVIEW_OUT, 0);
            expected += 3;
            ready += isAnimationDone(scene, current + REC_STADIUM_CELL, 4);
        }
        if (ready == expected) {
            stadiumCursorPrevious = stadiumCursorShown;
            stadiumCursorShown = current;
            PREVIEW_TIMER(scene) = 0;
            if (*(s8 *)&stadiumSelectFlags[STADIUM_SELECT_ROULETTE_MOVES] < 0) {
                stadiumSelectFlags[STADIUM_SELECT_ROULETTE_MOVES] = 0;
                stadiumSelectFlags[STADIUM_SELECT_ROULETTE] = 0;
            }
            gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] = SET_UP_STEP_DONE;
            gameSetUpStep.currentCharacterSelectProcess[0] = 0;
        }
    }
}

// .text:0x00083974 size:0x1C0 mapped:0x806C2A08
void stadiumSelect_updateConfirmAnim(MenuScene *scene) {
    s32 count;

    if (isStepClear(gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0])) {
        UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->frame = UI_FRAME(10);
        UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->frame = 0;
        UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->playMode = UI_PLAY_STOP;
        UI_RECORD(scene, 2)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 3)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 5)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 4)->playMode = UI_PLAY_FORWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] = SET_UP_STEP_PLAYING;
    }

    if (gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] != SET_UP_STEP_PLAYING) {
        return;
    }
    count = isAnimationDone(scene, REC_STADIUM_PREVIEW_IN, 20);
    count += isAnimationDone(scene, 2, 0);
    count += isAnimationDone(scene, 5, 0);
    count += isAnimationDone(scene, 3, 0);
    if (count == 4) {
        stadiumCursorShown = menuCursors.stadium;
        makeCursorMovable(0);
        gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] = SET_UP_STEP_DONE;
    }
}

// .text:0x000837D8 size:0x19C mapped:0x806C286C
void stadiumSelect_updateReturnAnim(MenuScene *scene) {
    s32 count;

    if (isStepClear(gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0])) {
        UI_RECORD(scene, REC_STADIUM_PREVIEW_IN)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->frame = 0;
        UI_RECORD(scene, REC_STADIUM_PREVIEW_OUT)->playMode = UI_PLAY_STOP;
        UI_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 5)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 4)->frame = UI_FRAME(40);
        UI_RECORD(scene, 4)->playMode = UI_PLAY_BACKWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] = SET_UP_STEP_PLAYING;
    }

    if (gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] != SET_UP_STEP_PLAYING) {
        return;
    }
    count = isAnimationDone(scene, REC_STADIUM_PREVIEW_IN, 10);
    if (count + isAnimationDone(scene, 4, 20) == 2) {
        s32 cursor = menuCursors.stadium;

        if (superstarUnlocked[UNLOCK_BOWSERS_CASTLE] == 0 && cursor != 0) {
            cursor -= 1;
        }
        stadiumCursorShown = cursor;
        makeCursorMovable(0);
        gameSetUpStep.stepFlags[STADIUM_SELECT_STEP_ROW][0] = SET_UP_STEP_DONE;
    }
}

// .text:0x00083744 size:0x94 mapped:0x806C27D8
void stadiumSelect_updateLeaveAnim(MenuScene *scene) {
    GraphicsArrayEntry *first = &graphicsRelatedArray[scene->firstHandle];

    if (UI_FRAME_NUMBER(((UIRecord *)first->object)->frame) == 0x14) {
        ((UIRecord *)first->object)->playMode = UI_PLAY_FORWARD;
    }
    first = &graphicsRelatedArray[scene->firstHandle];
    if (UI_FRAME_NUMBER(((UIRecord *)first->object)->frame) == 0x1E) {
        stadiumSelectFlags[STADIUM_SELECT_REMOVE_SCENE] = TRUE;
        makeCursorMovable(0);
        gameSetUpStep.stepFlags[STADIUM_SELECT_LEAVE_STEP_ROW][0] = SET_UP_STEP_DONE;
    }
}

// .text:0x000836A4 size:0xA0 mapped:0x806C2738
void stadiumSelect_startUiTasks(void) {
    if (cardCheck.cardDeclined != 0) {
        insertSceneTask(initMenuHeaderScene, 0);
    }
    menuNumber.prevLabel = menuNumber.label;
    menuNumber.screen = MENU_HEADER_CHALLENGE_DIFFICULTY;
    menuNumber.label = menuHeaderScreens[MENU_HEADER_CHALLENGE_DIFFICULTY].label;
    if (menuControlVariables->previousScreen != MENU_SCREEN_CAPTAIN_SELECT) {
        insertSceneTask(menuBackground_initTask, 0x3000);
    }
    insertSceneTask(challengeDifficulty_initScene, 0x3000);
}

// .text:0x000834F0 size:0x1B4 mapped:0x806C2584
void challengeDifficulty_initScene(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    MenuScene *scene = (MenuScene *)node;
    s32 i;

    addGraphicsElementToScene(node, challengeDifficultyLayout);
    for (i = 0; i < CHALLENGE_DIFFICULTY_COUNT; i++) {
        if (cssWork.challengeMaxDifficulty < i) {
            overrideUIPartTexture(node, i + REC_DIFFICULTY_ICON, 1, 0x6B, 4);
        } else {
            overrideUIPartTexture(node, i + REC_DIFFICULTY_ICON, 1, 0x6B, i);
        }
    }

    UI_RECORD(scene, 12)->frame = 0;
    if (superstarUnlocked[UNLOCK_CHALLENGE_BOWSER] != 0) {
        UI_RECORD(scene, 1)->elementIndex = 0x22;
        UI_RECORD(scene, 11)->frame = UI_FRAME(4);
    } else {
        UI_RECORD(scene, 1)->elementIndex = 0x21;
        UI_RECORD(scene, 11)->frame = 0;
    }
    if (superstarUnlocked[UNLOCK_CHALLENGE_DIFFICULTY_CLEARED] != 0) {
        UI_RECORD(scene, REC_DIFFICULTY_CLEARED)->flags |= UI_FLAG_VISIBLE;
        UI_RECORD(scene, REC_DIFFICULTY_CLEARED)->playMode = UI_PLAY_FORWARD;
        overrideUIPartTexture(node, REC_DIFFICULTY_CLEARED, 1, 0x27, 0);
    }
    currentDrawingItem->func = challengeDifficulty_updateScene;
}

// .text:0x00082EC0 size:0x630 mapped:0x806C1F54
void challengeDifficulty_updateScene(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;
    s32 cursor = menuCursors.stadium;
    s32 arg = challengeSelectState[CHALLENGE_SELECT_PREV_CURSOR];
    s32 i;
    s32 count;

    switch (challengeSelectState[CHALLENGE_SELECT_STATE_INDEX]) {
    case CHALLENGE_DIFFICULTY_ENTER:
        if (isStepClear(challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED])) {
            UI_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            UI_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            UI_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, cursor, REC_DIFFICULTY_ICON)->playMode = UI_PLAY_FORWARD;
            challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED] = 1;
            challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING] = 1;
        }
        if (isStepActive(challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING])) {
            challengeSelectState[CHALLENGE_SELECT_STATE_INDEX] = 0;
            challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING] = 0;
            challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED] = 0;
            challengeSelectState[CHALLENGE_SELECT_STATE_INDEX] = CHALLENGE_DIFFICULTY_IDLE;
        }
        break;
    case CHALLENGE_DIFFICULTY_IDLE:
        if (UI_FRAME_NUMBER(CHANNEL_RECORD(scene, cursor, REC_DIFFICULTY_ICON)->frame) >= 0x37) {
            CHANNEL_RECORD(scene, cursor, REC_DIFFICULTY_ICON)->frame = UI_FRAME(5);
            CHANNEL_RECORD(scene, cursor, REC_DIFFICULTY_ICON)->playMode = UI_PLAY_FORWARD;
        }
        if (UI_FRAME_NUMBER(UI_RECORD(scene, 0)->frame) >= 0x23) {
            UI_RECORD(scene, 0)->frame = UI_FRAME(35);
            UI_RECORD(scene, 0)->playMode = UI_PLAY_STOP;
        }
        break;
    case CHALLENGE_DIFFICULTY_CURSOR_MOVE:
        if (isStepClear(challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED])) {
            CHANNEL_RECORD(scene, cursor, REC_DIFFICULTY_ICON)->playMode = UI_PLAY_FORWARD;
            if (cssWork.challengeMaxDifficulty >= cursor) {
                UI_RECORD(scene, 12)->frame = UI_FRAME(cursor);
                if (superstarUnlocked[UNLOCK_CHALLENGE_BOWSER] != 0) {
                    UI_RECORD(scene, 11)->frame = UI_FRAME(cursor + 4);
                } else {
                    UI_RECORD(scene, 11)->frame = UI_FRAME(cursor);
                }
            } else {
                UI_RECORD(scene, 12)->frame = UI_FRAME(8);
                UI_RECORD(scene, 11)->frame = UI_FRAME(8);
            }
            if (superstarUnlocked[UNLOCK_CHALLENGE_DIFFICULTY_CLEARED + cursor] != 0) {
                overrideUIPartTexture(scene, REC_DIFFICULTY_CLEARED, 1, 0x27, cursor);
            } else {
                overrideUIPartTexture(scene, REC_DIFFICULTY_CLEARED, 1, 0x27, 4);
            }
            if (arg != -1) {
                CHANNEL_RECORD(scene, arg, REC_DIFFICULTY_ICON)->frame = 0;
                CHANNEL_RECORD(scene, arg, REC_DIFFICULTY_ICON)->playMode = UI_PLAY_STOP;
            }
            challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED] = 1;
            challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING] = 1;
        }
        if (isStepActive(challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING])) {
            challengeSelectState[CHALLENGE_SELECT_STATE_INDEX] = 0;
            challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING] = 0;
            challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED] = 0;
            challengeSelectState[CHALLENGE_SELECT_STATE_INDEX] = CHALLENGE_DIFFICULTY_IDLE;
        }
        break;
    case CHALLENGE_DIFFICULTY_CLOSE:
        if (isStepClear(challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED])) {
            UI_RECORD(scene, 0)->frame = UI_FRAME(35);
            UI_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            UI_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
            CHANNEL_RECORD(scene, cursor, REC_DIFFICULTY_ICON)->frame = UI_FRAME(55);
            CHANNEL_RECORD(scene, cursor, REC_DIFFICULTY_ICON)->playMode = UI_PLAY_FORWARD;
            UI_RECORD(scene, 7)->playMode = UI_PLAY_BACKWARD;
            UI_RECORD(scene, 8)->playMode = UI_PLAY_BACKWARD;
            UI_RECORD(scene, 10)->playMode = UI_PLAY_BACKWARD;
            UI_RECORD(scene, REC_DIFFICULTY_CLEARED)->playMode = UI_PLAY_BACKWARD;
            challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED] = 1;
            challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING] = 1;
        }
        if (isStepActive(challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING]) && (count = isAnimationDone(scene, cursor + REC_DIFFICULTY_ICON, 0x46)) == 1) {
            challengeSelectState[CHALLENGE_SELECT_STATE_INDEX] = 0;
            challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING] = 0;
            challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED] = 0;
            challengeSelectState[CHALLENGE_SELECT_STATE_INDEX] = CHALLENGE_DIFFICULTY_SLIDE_OUT;
        }
        break;
    case CHALLENGE_DIFFICULTY_SLIDE_OUT:
        if (isStepClear(challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED])) {
            UI_RECORD(scene, 2)->playMode = UI_PLAY_BACKWARD;
            for (i = REC_DIFFICULTY_ICON; i < REC_DIFFICULTY_ICON + 4; i++) {
                UI_RECORD(scene, i)->frame = 0;
                UI_RECORD(scene, i)->playMode = UI_PLAY_STOP;
            }
            challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED] = 1;
            challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING] = 1;
        }
        if (isStepActive(challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING]) && (count = isAnimationDone(scene, 2, 0)) == 1) {
            challengeSelectState[CHALLENGE_SELECT_STATE_INDEX] = 0;
            challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING] = 0;
            challengeSelectState[CHALLENGE_SELECT_ANIM_STARTED] = 0;
            challengeSelectState[CHALLENGE_SELECT_REMOVE] = 1;
        }
        break;
    }
    if (challengeSelectState[CHALLENGE_SELECT_REMOVE] != 0 && challengeSelectState[CHALLENGE_SELECT_ANIM_PLAYING] != 1) {
        challengeSelectState[CHALLENGE_SELECT_REMOVE] = 0;
        challengeSelectState[CHALLENGE_SELECT_REMOVED] = 1;
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x00082E58 size:0x68 mapped:0x806C1EEC
void startTeamPanelTasks(void) {
    if (menuControlVariables->previousScreen != MENU_SCREEN_TEAM_MANAGEMENT &&
        g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        insertSceneTask(menuBackground_initTask, 0x3000);
    }
    insertSceneTask(css_initTeamPanelsTask, 0x3000);
}

// .text:0x00082DE8 size:0x70 mapped:0x806C1E7C
void menuBackground_initTask(void) {
    Static_Stats_Tables.menuBackgroundScene = currentDrawingItem;
    Static_Stats_Tables.removeMenuBackground = 0;
    g_MatchInfo.prevMenuBackground = 0;
    g_MatchInfo.menuBackground = 0;
    addGraphicsElementToScene(currentDrawingItem, menuBackgroundLayout);
    currentDrawingItem->func = menuBackground_updateTask;
}

// .text:0x00082CF0 size:0xF8 mapped:0x806C1D84
void menuBackground_updateTask(void) {
    DrawingSceneStruct *node = Static_Stats_Tables.menuBackgroundScene;
    MenuScene *scene = (MenuScene *)node;

    if (g_MatchInfo.menuBackgroundChangeRequested != 0) {
        UI_RECORD(scene, REC_MENU_BG_IN)->frame = 0;
        UI_RECORD(scene, REC_MENU_BG_OUT)->frame = UI_FRAME(40);
        UI_RECORD(scene, REC_MENU_BG_CURRENT)->elementIndex = g_MatchInfo.menuBackground + EU_US_JP(0x124, 0x123, 0x11F);
        UI_RECORD(scene, REC_MENU_BG_PREVIOUS)->elementIndex = g_MatchInfo.prevMenuBackground + EU_US_JP(0x124, 0x123, 0x11F);
        UI_RECORD(scene, REC_MENU_BG_IN)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, REC_MENU_BG_OUT)->playMode = UI_PLAY_BACKWARD;
        g_MatchInfo.menuBackgroundChangeRequested = 0;
    }
    if (Static_Stats_Tables.removeMenuBackground != 0) {
        Static_Stats_Tables.removeMenuBackground = 0;
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
    }
}
