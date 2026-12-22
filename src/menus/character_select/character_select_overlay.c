#define SQRT2_LINKAGE static
#include "static/UnknownHomes_Static.h"
#include "main/challenge/unlocks.h"
#include "game/UnknownHomes_Game.h"
#include "menus/character_select/character_select_overlay.h"
#include "menus/character_select/css_work.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x800363d8.h"
#include "main/text/text.h"
#include "game/challenge/challenge_state.h"
#include "main/frontend/game_set_up_step.h"
#include "main/team_management/orderchange.h"
#include "main/frontend/process_code_update.h"
#include "main/frontend/cursor_lock.h"
#include "main/ui/File_0x80034cec.h"
#include "menus/system/debug_menu_text.h"
#include "game/match_setup/match_loading.h"
#include "main/file/assets.h"
#include "main/frontend/menu_header.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_character_select_overlay
#include "header_rep_data.h"

extern u8 *challengeState;
extern u8 *menuWork;
extern void (*lbl_2_data_2A1E8[3])(CssSlot *slot);
extern void (*lbl_2_data_2A2EC[21])(CssSlot *slot);
extern void menuBackground_initTask(void);
extern void fn_80051D00(void);
extern MenuNumber menuNumber;

extern MenuScreenInfo menuHeaderScreens[MENU_HEADER_SCREEN_COUNT];
extern u8 lbl_803CB8D0[];
extern MenuCursors menuCursors;
extern GameSetUpStep gameSetUpStep;
extern void initMenuHeaderScene(void);

DebugMenuText debugMenuText_characterSelectOverlay = {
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

char debugPlayTypes_characterSelectOverlay[8][0x20] = {
    "BATTING", "DEFENCE", "RUN", "FALL", "BATTING_2", "DEFENCE_2", "RUN_2", "FALL_2",
};

char debugInningCounts_characterSelectOverlay[5][0x20] = {
    "ONE   INNING", "THREE INNING", "FIVE  INNING", "SEVEN INNING", "NINE  INNING",
};

char debugSettingOffOn_characterSelectOverlay[2][0x20] = {
    "OFF", "ON",
};

char debugManualAuto_characterSelectOverlay[2][0x20] = {
    "MANUAL", "AUTO",
};

char debugNoYes_characterSelectOverlay[2][0x20] = {
    "NO", "YES",
};

char debugNormalEasy_characterSelectOverlay[2][0x20] = {
    "NORMAL", "EASY",
};

char debugFirstLast_characterSelectOverlay[2][0x8] = {
    "FIRST", "LAST",
};

char debugDifficulties_characterSelectOverlay[4][0x20] = {
    "EASY      MODE", "NORMAL    MODE", "HARD      MODE", "VERY HARD MODE",
};

/* Unreferenced; an identical copy is in teamselect.c. */
MatchFileDescriptor MenuCommonTexFiles_characterSelectOverlay[16] = {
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

/* Unreferenced; an identical copy is in teamselect.c. */
u8 lbl_2_data_2AAB4[0x28] = {
    2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
    4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
};

UIRecordDescriptor cssOverlayLayout[12] = {
    { 0, 47, { 0 }, 0xFFFFFFFF, 0, 2, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 52, { 0 }, 0xFFFFFFFF, 1, 5, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 51, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 0 },
    { 0, 49, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 1 },
    { 0, 49, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 2 },
    { 0, 49, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 3 },
    { 0, 49, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 4 },
    { 0, 46, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 5 },
    { 0, 46, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 6 },
    { 0, 46, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 7 },
    { 0, 46, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 8 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};

// The CssSlot array sits at this offset inside the ChallengeState block.
#define CSS_SLOT_BASE 0x1610

typedef struct {
    u8 _00[CSS_SLOT_BASE];
    CssSlot slots[8];
} CssSlotTable;

#define SCENE_RECORD(scene, base) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (base)].object)
#define CHANNEL_RECORD(scene, channel, base) ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (channel)].object)

static inline BOOL isAnimationDone(MenuScene *scene, s32 handle, s32 frame) {
    return !!maybeCheckAndResetGrapicsElement(scene, handle, frame);
}

// .text:0x0007265C size:0x1B8
void css_startMenuHeader(void) {
    s32 mode;
    s32 i;
    s32 found = FALSE;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_MatchInfo._06[0xB] == 0) {
        g_MatchInfo._06[0xB] = 1;
        insertSceneTask(initMenuHeaderScene, 0x3000);
        insertSceneTask(menuBackground_initTask, 0x3000);
    }
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        if (superstarUnlocked[i]) {
            found = TRUE;
            break;
        }
    }
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        if (found) {
            mode = MENU_HEADER_CHARACTER_SELECT_SUPERSTARS;
        } else {
            mode = MENU_HEADER_CHARACTER_SELECT;
        }
    } else {
        mode = MENU_HEADER_CHALLENGE_CHARACTER_SELECT;
    }
    menuNumber.screen = mode;
    menuNumber.prevLabel = menuNumber.label;
    menuNumber.label = menuHeaderScreens[mode].label;
    insertSceneTask(fn_80051D00, 0x3000);
}

// .text:0x00072630 size:0x2C
void css_startOverlayTask(void) {
    insertSceneTask(css_initOverlay, 0x3000);
}

// .text:0x00072594 size:0x9C
void css_initOverlay(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;
    s32 i;

    addGraphicsElementToScene((DrawingSceneStruct *)scene, cssOverlayLayout);
    for (i = 0; i < 4; i++) {
        load_Icon(scene, i + 7, 1, 0x32, 3 - i);
    }
    load_Icon(scene, 2, 1, 0x35, 0);
    currentDrawingItem->func = css_updateOverlay;
}

static inline BOOL difficultyStepIsClear(void) {
    return gameSetUpStep.stepFlags[5][0] == SET_UP_STEP_START ? TRUE : FALSE;
}

// .text:0x0007207C size:0x518
void css_updateOverlay(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;
    s32 i;

    switch (gameSetUpStep.currentCharacterSelectProcess[0]) {
    case CHAR_SELECT_PROCESS_CPU_DIFFICULTY_OPEN:
        if (difficultyStepIsClear()) {
            SCENE_RECORD(scene, 0)->frame = 0;
            SCENE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            SCENE_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
            for (i = 0; i < 4; i++) {
                CHANNEL_RECORD(scene, i, 3)->rgba &= ~0xFF;
            }
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors.cpuDifficulty], 3)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors.cpuDifficulty], 3)->rgba = (CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors.cpuDifficulty], 3)->rgba & ~0xFF) | 0xFF;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors.cpuDifficulty], 7)->frame = 0;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors.cpuDifficulty], 7)->playMode = UI_PLAY_FORWARD;
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[5][0] == SET_UP_STEP_PLAYING) {
            s32 ready = isAnimationDone(scene, 0, 0x16);

            ready += isAnimationDone(scene, lbl_803CB8D0[menuCursors.cpuDifficulty] + 7, 5);
            if (ready == 2) {
                gameSetUpStep.currentCharacterSelectProcess[1] = 0;
                makeCursorMovable(0);
                gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_DONE;
            }
        }
        break;
    case CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CANCEL:
        if (difficultyStepIsClear()) {
            SCENE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[5][0] == SET_UP_STEP_PLAYING) {
            if (maybeCheckAndResetGrapicsElement(scene, 0, 0x1C)) {
                makeCursorMovable(0);
                gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_DONE;
            }
        }
        break;
    case CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CURSOR_MOVE:
        if (difficultyStepIsClear()) {
            for (i = 0; i < 4; i++) {
                CHANNEL_RECORD(scene, i, 3)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, i, 7)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, i, 3)->frame = 0;
                CHANNEL_RECORD(scene, i, 7)->frame = 0;
                CHANNEL_RECORD(scene, i, 3)->rgba &= ~0xFF;
            }
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors.cpuDifficulty], 3)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors.cpuDifficulty], 3)->rgba = (CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors.cpuDifficulty], 3)->rgba & ~0xFF) | 0xFF;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors.cpuDifficulty], 7)->frame = 0;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors.cpuDifficulty], 7)->playMode = UI_PLAY_FORWARD;
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[5][0] == SET_UP_STEP_PLAYING) {
            if (maybeCheckAndResetGrapicsElement(scene, lbl_803CB8D0[menuCursors.cpuDifficulty] + 7, 5)) {
                makeCursorMovable(0);
                gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_DONE;
            }
        }
        break;
    case CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CONFIRM:
        if (difficultyStepIsClear()) {
            SCENE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[5][0] == SET_UP_STEP_PLAYING) {
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_DONE;
        }
        break;
    }
    if (Static_Stats_Tables.sceneAlive == 1) {
        Static_Stats_Tables.sceneAlive = 0xFF;
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x00072054 size:0x28
void challengeMapActor_setState(int index, u8 state) {
    CssSlot *slot = (CssSlot *)(challengeState + index * sizeof(CssSlot) + CSS_SLOT_BASE);

    slot->state = state;
    slot->mode = 0;
}

// .text:0x00072038 size:0x1C
void fn_2_72038(int index, s16 value) {
    *(s16 *)(challengeState + index * sizeof(CssSlot) + 0x16C4) = value;
}

// .text:0x00071F60 size:0xD8
void challengeMapActor_updateAllTask(void) {
    s32 i;

    if (((ChallengeState *)challengeState)->_44F2 == 1 ||
        ((ChallengeState *)challengeState)->_44F2 == 2 ||
        ((ChallengeState *)challengeState)->_44F2 == 3) {
        return;
    }
    for (i = 0; i < 8; i++) {
        challengeMapActor_update(&((CssSlotTable *)challengeState)->slots[i]);
    }
    if (menuWork[0x1972BC] != 0) {
        menuWork[0x1972BC] = 0;
        removeCurrentDrawingItem();
    }
}

// .text:0x00071F20 size:0x40
void challengeMapActor_update(CssSlot *slot) {
    slot->handler = lbl_2_data_2A2EC[slot->state];
    slot->handler(slot);
}

// .text:0x00071EFC size:0x24
void challengeMapActor_disable(CssSlot *slot) {
    *(u8 *)(challengeState + slot->index * sizeof(CssSlot) + 0x16D0) = 0;
}

// .text:0x00071EC4 size:0x38
void challengeMapActor_runModeHandler(CssSlot *slot) {
    lbl_2_data_2A1E8[slot->mode](slot);
}
