#include "static/UnknownHomes_Static.h"
#include "menus/options/options_ui.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x800363d8.h"
#include "main/frontend/cursor_lock.h"
#include "main/ui/File_0x800204cc.h"
#include "main/team_management/orderchange.h"
#include "main/text/text.h"
#include "main/frontend/game_set_up_step.h"
#include "menus/system/debug_menu_text.h"
#include "main/frontend/menu_header.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_options_ui
#include "header_rep_data.h"

extern u8 *menuWork;
DebugMenuText optionsUIDebugMenuText = {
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

char optionsUILabels[8][0x20] = {
    "MUSIC", "SOUND", "VIBRATION", "MONAURAL", "STEREO", "SURROUND", "ON", "OFF",
};

u8 lbl_2_data_30CDC[0x28] = {
    2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
    4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
};

UIRecordDescriptor optionsUIRecords[39] = {
    {0, 11, {0}, 0xFFFFFFFF, 0, 20, UI_NO_PARENT, 0x12, {0}, 1, 0},
    {0, 18, {0}, 0xFFFFFFFF, 1, 20, UI_NO_PARENT, 0x12, {0}, 1, 0},
    {0, 9, {0}, 0xFFFFFFFF, 1, 19, 1, 0x12, {0}, 1, 0},
    {0, 19, {0}, 0xFFFFFFFF, 1, 19, UI_NO_PARENT, 0x12, {0}, 1, 0},
    {0, 20, {0}, 0xFFFFFFFF, 1, 19, UI_NO_PARENT, 0x12, {0}, 1, 0},
    {0, 10, {0}, 0xFFFFFFFF, 1, 20, 0, 0x12, {0}, 1, 1},
    {0, 13, {0}, 0xFFFFFFFF, 0, 20, 0, 0x12, {0}, 1, 0},
    {0, 13, {0}, 0xFFFFFFFF, 0, 20, 0, 0x12, {0}, 1, 0},
    {0, 13, {0}, 0xFFFFFFFF, 0, 20, 0, 0x12, {0}, 1, 0},
    {0, 12, {0}, 0xFFFFFFFF, 1, 19, 6, 0x12, {0}, 1, 2},
    {0, 12, {0}, 0xFFFFFFFF, 1, 19, 7, 0x12, {0}, 1, 1},
    {0, 12, {0}, 0xFFFFFFFF, 1, 19, 8, 0x12, {0}, 1, 0},
    {0, 15, {0}, 0xFFFFFFFF, 1, 19, 9, 0x12, {0}, 1, 0},
    {0, 15, {0}, 0xFFFFFFFF, 1, 19, 10, 0x12, {0}, 1, 0},
    {0, 15, {0}, 0xFFFFFFFF, 1, 19, 11, 0x12, {0}, 1, 0},
    {0, 14, {0}, 0xFFFFFFFF, 1, 18, 9, 0x12, {0}, 1, 6},
    {0, 14, {0}, 0xFFFFFFFF, 1, 18, 10, 0x12, {0}, 1, 6},
    {0, 14, {0}, 0xFFFFFFFF, 1, 18, 11, 0x12, {0}, 1, 6},
    {0, 26, {0}, 0xFFFFFFFF, 1, 19, 9, 0x12, {0}, 1, 5},
    {0, 26, {0}, 0xFFFFFFFF, 1, 19, 10, 0x12, {0}, 1, 5},
    {0, 26, {0}, 0xFFFFFFFF, 1, 19, 11, 0x12, {0}, 1, 5},
    {0, 16, {0}, 0xFFFFFFFF, 1, 19, 9, 0x12, {0}, 1, 4},
    {0, 16, {0}, 0xFFFFFFFF, 1, 19, 10, 0x12, {0}, 1, 4},
    {0, 16, {0}, 0xFFFFFFFF, 1, 19, 11, 0x12, {0}, 1, 4},
    {0, 21, {0}, 0xFFFFFFFF, 1, 19, 9, 0x12, {0}, 1, 3},
    {0, 21, {0}, 0xFFFFFFFF, 1, 19, 9, 0x12, {0}, 1, 1},
    {0, 21, {0}, 0xFFFFFFFF, 1, 19, 10, 0x12, {0}, 1, 3},
    {0, 21, {0}, 0xFFFFFFFF, 1, 19, 10, 0x12, {0}, 1, 2},
    {0, 21, {0}, 0xFFFFFFFF, 1, 19, 10, 0x12, {0}, 1, 1},
    {0, 21, {0}, 0xFFFFFFFF, 1, 19, 11, 0x12, {0}, 1, 3},
    {0, 21, {0}, 0xFFFFFFFF, 1, 19, 11, 0x12, {0}, 1, 1},
    {0, 28, {0}, 0xFFFFFF00, 1, 7, 9, 0x12, {0}, 1, 3},
    {0, 28, {0}, 0xFFFFFF00, 1, 7, 9, 0x12, {0}, 1, 1},
    {0, 28, {0}, 0xFFFFFF00, 1, 19, 10, 0x12, {0}, 1, 3},
    {0, 28, {0}, 0xFFFFFF00, 1, 19, 10, 0x12, {0}, 1, 2},
    {0, 28, {0}, 0xFFFFFF00, 1, 19, 10, 0x12, {0}, 1, 1},
    {0, 28, {0}, 0xFFFFFF00, 1, 19, 11, 0x12, {0}, 1, 3},
    {0, 28, {0}, 0xFFFFFF00, 1, 19, 11, 0x12, {0}, 1, 1},
    {UI_DESC_END},
};

UIRecordDescriptor optionsOverlayUIRecords[6] = {
    {0, 301, {0}, 0xFFFFFFFF, 1, 22, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 301, {0}, 0xFFFFFFFF, 0, 22, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {0, 299, {0}, 0xFFFFFFFF, 1, 22, 0, 0x01, {0}, 1, 0},
    {0, 299, {0}, 0xFFFFFFFF, 0, 22, 1, 0x01, {0}, 1, 0},
    {0, 302, {0}, 0xFFFFFFFF, 1, 21, UI_NO_PARENT, 0x01, {0}, 1, 0},
    {UI_DESC_END},
};
extern GameSetUpStep gameSetUpStep;
extern u8 menuNumber[0x28];
extern struct {
    u8 _00[0x5B8];
    u16 _5B8;
    u8 _5BA[0x5D0 - 0x5BA];
} menuHeaderScreens;
extern void initMenuHeaderScene(void);

typedef struct MenuFlowState {
    /* 0x00 */ u8 unk0[0x2];
    /* 0x02 */ s16 selected;
    /* 0x04 */ s16 pending;
    /* 0x06 */ s8 active;
    /* 0x07 */ s8 unk7;
    /* 0x08 */ s8 unk8;
    /* 0x09 */ s8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ u8 unkC[0x2];
    /* 0x0E */ E(u8, BOOL) closeMenu;
    /* 0x0F */ E(u8, BOOL) closeOverlay;
} MenuFlowState;

extern MenuFlowState optionsWork;

#define SCENE_RECORD(scene, offset) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (offset)].object)
#define GROUP_RECORD(scene, base, index) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (base) + (index)].object)


static inline BOOL stepStateIs(u8 state) {
    return (gameSetUpStep.stepFlags[13][0] == state) ? TRUE : FALSE;
}

// .text:0x00096D20 size:0x74 mapped:0x806D5DB4
void options_openUI(void) {
    insertSceneTask(initMenuHeaderScene, 0x3000);
    menuNumber[0] = MENU_HEADER_OPTIONS;
    menuNumber[9] = menuNumber[8];
    menuNumber[8] = menuHeaderScreens._5B8;
    insertSceneTask(options_initOverlayTask, 0x3000);
    insertSceneTask(options_initUITask, 0x3000);
}

// .text:0x00096AD4 size:0x24C mapped:0x806D5B68
void options_initUITask(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;
    int i;

    addGraphicsElementToScene((DrawingSceneStruct *)scene, optionsUIRecords);
    for (i = 0; i < 3; i++) {
        load_Icon(scene, i + 15, 1, 0, i);
        load_Icon(scene, i + 15, 2, 0, i);
        load_Icon(scene, i + 21, 1, 1, i);
        load_Icon(scene, i + 21, 2, 1, i);
        switch (i) {
        case 0:
            load_Icon(scene, 0x18, 1, 2, 0);
            load_Icon(scene, 0x19, 1, 2, 1);
            break;
        case 1:
            load_Icon(scene, 0x1A, 1, 2, 3);
            load_Icon(scene, 0x1B, 1, 2, 2);
            load_Icon(scene, 0x1C, 1, 2, 4);
            break;
        case 2:
            load_Icon(scene, 0x1D, 1, 2, 0);
            load_Icon(scene, 0x1E, 1, 2, 1);
            break;
        }
    }
    load_Icon(scene, 4, 1, 3, 0);
    load_Icon(scene, 3, 1, 4, 0);
    if (optionsWork.active == 0) {
        /* i is 3 here. The frame belongs to record 19. */
        GROUP_RECORD(scene, 16, i)->frame = 0;
        SCENE_RECORD(scene, 16)->playMode = UI_PLAY_STOP;
        SCENE_RECORD(scene, 19)->elementIndex = 0x1B;
        SCENE_RECORD(scene, 22)->elementIndex = 0x11;
    }
    currentDrawingItem->func = options_updateUITask;
}

// .text:0x00096698 size:0x43C mapped:0x806D572C
void options_updateUITask(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;

    switch (gameSetUpStep.currentCharacterSelectProcess[0]) {
    case 0x59:
        options_startOpenAnim(scene);
        options_updateOpenAnim(scene);
        break;
    case 0x5A:
        options_startCloseAnim(scene);
        options_updateCloseAnim(scene);
        break;
    case 0x5B:
        if (optionsWork.unkB != 0) {
            options_startValueChangeAnim(scene);
            options_finishValueChangeAnim();
        } else {
            options_startCursorMoveAnim(scene);
            options_finishCursorMoveAnim();
        }
        break;
    case 0x5C:
        options_startEditToggleAnim(scene);
        options_updateEditToggleAnim(scene);
        break;
    }
    if (optionsWork.closeMenu != 0) {
        optionsWork.closeMenu = FALSE;
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x00096118 size:0x580 mapped:0x806D51AC
void options_startOpenAnim(MenuScene *scene) {
    s32 i;
    s32 j;

    if (stepStateIs(SET_UP_STEP_START)) {
        SCENE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
        for (i = 0; i < 3; i++) {
            if (i == optionsWork.selected) {
                GROUP_RECORD(scene, 15, i)->frame = 0;
                GROUP_RECORD(scene, 15, i)->playMode = UI_PLAY_FORWARD;
                GROUP_RECORD(scene, 18, i)->frame = 0;
                GROUP_RECORD(scene, 18, i)->playMode = UI_PLAY_FORWARD;
            } else if (optionsWork.active != 0 || i != 1) {
                GROUP_RECORD(scene, 15, i)->frame = 0;
                GROUP_RECORD(scene, 15, i)->playMode = UI_PLAY_STOP;
                GROUP_RECORD(scene, 18, i)->frame = 0;
                GROUP_RECORD(scene, 18, i)->playMode = UI_PLAY_STOP;
                GROUP_RECORD(scene, 6, i)->frame = 0;
                GROUP_RECORD(scene, 6, i)->playMode = UI_PLAY_FORWARD;
            }
            switch (i) {
            case 0:
                SCENE_RECORD(scene, 24)->frame = 0;
                SCENE_RECORD(scene, 25)->frame = 0;
                if (optionsWork.active != 0) {
                    SCENE_RECORD(scene, 24)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 25)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 24)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 25)->playMode = UI_PLAY_STOP;
                } else {
                    SCENE_RECORD(scene, 24)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 25)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 24)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 25)->playMode = UI_PLAY_STOP;
                }
                break;
            case 1:
                for (j = 0; j < 3; j++) {
                    GROUP_RECORD(scene, 26, j)->frame = 0;
                    if (optionsWork.active != 0) {
                        if (optionsWork.unk7 == j) {
                            GROUP_RECORD(scene, 26, j)->elementIndex = 0x18;
                            GROUP_RECORD(scene, 26, j)->playMode = UI_PLAY_STOP;
                        } else {
                            GROUP_RECORD(scene, 26, j)->elementIndex = 0x15;
                            GROUP_RECORD(scene, 26, j)->playMode = UI_PLAY_STOP;
                        }
                    } else {
                        SCENE_RECORD(scene, 7)->playMode = UI_PLAY_FORWARD;
                        if (optionsWork.unk7 == j) {
                            GROUP_RECORD(scene, 26, j)->elementIndex = 0x19;
                        } else {
                            GROUP_RECORD(scene, 26, j)->elementIndex = 0x17;
                        }
                        GROUP_RECORD(scene, 26, j)->playMode = UI_PLAY_FORWARD;
                    }
                }
                break;
            case 2:
                SCENE_RECORD(scene, 29)->frame = 0;
                SCENE_RECORD(scene, 30)->frame = 0;
                if (optionsWork.unk8 != 0) {
                    SCENE_RECORD(scene, 29)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 30)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 29)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 30)->playMode = UI_PLAY_STOP;
                } else {
                    SCENE_RECORD(scene, 29)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 30)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 29)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 30)->playMode = UI_PLAY_STOP;
                }
                break;
            }
            GROUP_RECORD(scene, 12, i)->rgba &= ~0xFF;
            GROUP_RECORD(scene, 21, i)->frame = 0;
            GROUP_RECORD(scene, 21, i)->playMode = UI_PLAY_STOP;
        }
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[13][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00095FE0 size:0x138 mapped:0x806D5074
void options_updateOpenAnim(MenuScene *scene) {
    s32 done;
    s32 count;
    s32 i;

    if (stepStateIs(SET_UP_STEP_PLAYING)) {
        done = 0;
        count = 0;
        count++;
        done += maybeCheckAndResetGrapicsElement(scene, 0, 0xF) != 0;
        for (i = 0; i < 3; i++) {
            if (i != optionsWork.selected) {
                count++;
                done += maybeCheckAndResetGrapicsElement(scene, i + 6, 0xF) != 0;
            }
        }
        if (done == count) {
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
            for (i = 6; i < 9; i++) {
                SCENE_RECORD(scene, i)->rgba = (SCENE_RECORD(scene, i)->rgba & ~0xFF) | 0xFF;
            }
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[13][0] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x00095F3C size:0xA4 mapped:0x806D4FD0
void options_startCloseAnim(MenuScene *scene) {
    if (stepStateIs(SET_UP_STEP_START)) {
        SCENE_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
        SCENE_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
        SCENE_RECORD(scene, 3)->playMode = UI_PLAY_BACKWARD;
        SCENE_RECORD(scene, 4)->playMode = UI_PLAY_BACKWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[13][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00095E80 size:0xBC mapped:0x806D4F14
void options_updateCloseAnim(MenuScene *scene) {
    s32 done;
    s32 count;

    if (stepStateIs(SET_UP_STEP_PLAYING)) {
        done = 0;
        count = 0;
        count++;
        done += maybeCheckAndResetGrapicsElement(scene, 0, 0) != 0;
        if ((SCENE_RECORD(scene, 0)->frame >> 16) == 3) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        }
        if (done == count) {
            optionsWork.closeMenu = TRUE;
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[13][0] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x00095B78 size:0x308 mapped:0x806D4C0C
void options_startCursorMoveAnim(MenuScene *scene) {
    s32 i;

    if (stepStateIs(SET_UP_STEP_START)) {
        for (i = 0; i < 3; i++) {
            if (i == optionsWork.selected) {
                GROUP_RECORD(scene, 15, i)->frame = 0;
                GROUP_RECORD(scene, 15, i)->playMode = UI_PLAY_FORWARD;
                GROUP_RECORD(scene, 18, i)->frame = 0;
                GROUP_RECORD(scene, 18, i)->playMode = UI_PLAY_FORWARD;
                GROUP_RECORD(scene, 6, i)->playMode = UI_PLAY_BACKWARD;
            } else if (i == optionsWork.pending) {
                GROUP_RECORD(scene, 15, i)->frame = 10 << 16;
                GROUP_RECORD(scene, 15, i)->playMode = UI_PLAY_BACKWARD;
                GROUP_RECORD(scene, 18, i)->frame = 10 << 16;
                GROUP_RECORD(scene, 18, i)->playMode = UI_PLAY_BACKWARD;
                GROUP_RECORD(scene, 6, i)->playMode = UI_PLAY_FORWARD;
            } else if (optionsWork.active != 0 || i != 1) {
                GROUP_RECORD(scene, 15, i)->frame = 0;
                GROUP_RECORD(scene, 15, i)->playMode = UI_PLAY_STOP;
                GROUP_RECORD(scene, 18, i)->frame = 0;
                GROUP_RECORD(scene, 18, i)->playMode = UI_PLAY_STOP;
                GROUP_RECORD(scene, 6, i)->frame = 15 << 16;
                GROUP_RECORD(scene, 6, i)->playMode = UI_PLAY_STOP;
            }
        }
        SCENE_RECORD(scene, 3)->frame = 0;
        load_Icon(scene, 3, 1, 4, optionsWork.selected);
        SCENE_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
        SCENE_RECORD(scene, 4)->frame = 0;
        load_Icon(scene, 4, 1, 3, optionsWork.selected);
        SCENE_RECORD(scene, 4)->playMode = UI_PLAY_FORWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[13][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00095B28 size:0x50 mapped:0x806D4BBC
void options_finishCursorMoveAnim(void) {
    if (stepStateIs(SET_UP_STEP_PLAYING)) {
        makeCursorMovable(0);
        gameSetUpStep.stepFlags[13][0] = SET_UP_STEP_DONE;
    }
}

// .text:0x00095654 size:0x4D4 mapped:0x806D46E8
void options_startValueChangeAnim(MenuScene *scene) {
    s32 i;

    if (stepStateIs(SET_UP_STEP_START)) {
        switch (optionsWork.selected) {
        case 0:
            SCENE_RECORD(scene, 24)->elementIndex = 0x15;
            SCENE_RECORD(scene, 25)->elementIndex = 0x15;
            if (optionsWork.active != 0) {
                SCENE_RECORD(scene, 24)->frame = 0;
                SCENE_RECORD(scene, 25)->frame = 15 << 16;
                SCENE_RECORD(scene, 24)->playMode = UI_PLAY_FORWARD;
                SCENE_RECORD(scene, 25)->playMode = UI_PLAY_BACKWARD;
                SCENE_RECORD(scene, 31)->rgba = (SCENE_RECORD(scene, 31)->rgba & ~0xFF) | 0xFF;
                SCENE_RECORD(scene, 32)->rgba &= ~0xFF;
            } else {
                SCENE_RECORD(scene, 24)->frame = 15 << 16;
                SCENE_RECORD(scene, 25)->frame = 0;
                SCENE_RECORD(scene, 24)->playMode = UI_PLAY_BACKWARD;
                SCENE_RECORD(scene, 25)->playMode = UI_PLAY_FORWARD;
                SCENE_RECORD(scene, 31)->rgba &= ~0xFF;
                SCENE_RECORD(scene, 32)->rgba = (SCENE_RECORD(scene, 32)->rgba & ~0xFF) | 0xFF;
            }
            break;
        case 1:
            SCENE_RECORD(scene, 26)->elementIndex = 0x15;
            SCENE_RECORD(scene, 27)->elementIndex = 0x15;
            SCENE_RECORD(scene, 28)->elementIndex = 0x15;
            for (i = 0; i < 3; i++) {
                if (optionsWork.active != 0) {
                    if (optionsWork.unk7 == i) {
                        GROUP_RECORD(scene, 26, i)->frame = 0;
                        GROUP_RECORD(scene, 26, i)->playMode = UI_PLAY_FORWARD;
                        GROUP_RECORD(scene, 33, i)->rgba = (GROUP_RECORD(scene, 33, i)->rgba & ~0xFF) | 0xFF;
                    } else {
                        if (optionsWork.unk9 == i) {
                            GROUP_RECORD(scene, 26, i)->frame = 15 << 16;
                            GROUP_RECORD(scene, 26, i)->playMode = UI_PLAY_BACKWARD;
                        } else {
                            GROUP_RECORD(scene, 26, i)->frame = 0;
                            GROUP_RECORD(scene, 26, i)->playMode = UI_PLAY_STOP;
                        }
                        GROUP_RECORD(scene, 33, i)->rgba &= ~0xFF;
                    }
                }
            }
            break;
        case 2:
            SCENE_RECORD(scene, 29)->elementIndex = 0x15;
            SCENE_RECORD(scene, 30)->elementIndex = 0x15;
            if (optionsWork.unk8 != 0) {
                SCENE_RECORD(scene, 29)->frame = 0;
                SCENE_RECORD(scene, 30)->frame = 15 << 16;
                SCENE_RECORD(scene, 29)->playMode = UI_PLAY_FORWARD;
                SCENE_RECORD(scene, 30)->playMode = UI_PLAY_BACKWARD;
                SCENE_RECORD(scene, 36)->rgba = (SCENE_RECORD(scene, 36)->rgba & ~0xFF) | 0xFF;
                SCENE_RECORD(scene, 37)->rgba &= ~0xFF;
            } else {
                SCENE_RECORD(scene, 29)->frame = 15 << 16;
                SCENE_RECORD(scene, 30)->frame = 0;
                SCENE_RECORD(scene, 29)->playMode = UI_PLAY_BACKWARD;
                SCENE_RECORD(scene, 30)->playMode = UI_PLAY_FORWARD;
                SCENE_RECORD(scene, 36)->rgba &= ~0xFF;
                SCENE_RECORD(scene, 37)->rgba = (SCENE_RECORD(scene, 37)->rgba & ~0xFF) | 0xFF;
            }
            break;
        }
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[13][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00095604 size:0x50 mapped:0x806D4698
void options_finishValueChangeAnim(void) {
    if (stepStateIs(SET_UP_STEP_PLAYING)) {
        makeCursorMovable(0);
        gameSetUpStep.stepFlags[13][0] = SET_UP_STEP_DONE;
    }
}

// .text:0x00094A8C size:0xB78 mapped:0x806D3B20
void options_startEditToggleAnim(MenuScene *scene) {
    s32 i;

    if (stepStateIs(SET_UP_STEP_START)) {
        if (optionsWork.unkB != 0) {
            switch (optionsWork.selected) {
            case 0:
                SCENE_RECORD(scene, 24)->frame = 0;
                SCENE_RECORD(scene, 25)->frame = 0;
                if (optionsWork.active != 0) {
                    SCENE_RECORD(scene, 24)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 25)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 24)->playMode = UI_PLAY_FORWARD;
                    SCENE_RECORD(scene, 25)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 31)->rgba = (SCENE_RECORD(scene, 31)->rgba & ~0xFF) | 0xFF;
                } else {
                    SCENE_RECORD(scene, 24)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 25)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 24)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 25)->playMode = UI_PLAY_FORWARD;
                    SCENE_RECORD(scene, 32)->rgba = (SCENE_RECORD(scene, 32)->rgba & ~0xFF) | 0xFF;
                }
                break;
            case 1:
                for (i = 0; i < 3; i++) {
                    GROUP_RECORD(scene, 26, i)->frame = 0;
                    if (optionsWork.unk7 == i) {
                        GROUP_RECORD(scene, 26, i)->elementIndex = 0x18;
                        GROUP_RECORD(scene, 26, i)->playMode = UI_PLAY_FORWARD;
                        GROUP_RECORD(scene, 33, i)->rgba = (GROUP_RECORD(scene, 33, i)->rgba & ~0xFF) | 0xFF;
                    } else {
                        GROUP_RECORD(scene, 26, i)->elementIndex = 0x15;
                        GROUP_RECORD(scene, 26, i)->playMode = UI_PLAY_STOP;
                    }
                }
                break;
            case 2:
                SCENE_RECORD(scene, 29)->frame = 0;
                SCENE_RECORD(scene, 30)->frame = 0;
                if (optionsWork.unk8 != 0) {
                    SCENE_RECORD(scene, 29)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 30)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 29)->playMode = UI_PLAY_FORWARD;
                    SCENE_RECORD(scene, 30)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 36)->rgba = (SCENE_RECORD(scene, 36)->rgba & ~0xFF) | 0xFF;
                } else {
                    SCENE_RECORD(scene, 29)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 30)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 29)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 30)->playMode = UI_PLAY_FORWARD;
                    SCENE_RECORD(scene, 37)->rgba = (SCENE_RECORD(scene, 37)->rgba & ~0xFF) | 0xFF;
                }
                break;
            }
            GROUP_RECORD(scene, 18, optionsWork.selected)->frame = 10 << 16;
            GROUP_RECORD(scene, 18, optionsWork.selected)->playMode = UI_PLAY_BACKWARD;
            GROUP_RECORD(scene, 15, optionsWork.selected)->frame = 10 << 16;
            GROUP_RECORD(scene, 15, optionsWork.selected)->playMode = UI_PLAY_BACKWARD;
            GROUP_RECORD(scene, 12, optionsWork.selected)->rgba = (GROUP_RECORD(scene, 12, optionsWork.selected)->rgba & ~0xFF) | 0xFF;
            GROUP_RECORD(scene, 21, optionsWork.selected)->frame = 0;
            GROUP_RECORD(scene, 21, optionsWork.selected)->playMode = UI_PLAY_FORWARD;
        } else {
            switch (optionsWork.selected) {
            case 0:
                SCENE_RECORD(scene, 24)->frame = 0;
                SCENE_RECORD(scene, 25)->frame = 0;
                if (optionsWork.active != 0) {
                    SCENE_RECORD(scene, 7)->frame = 15 << 16;
                    SCENE_RECORD(scene, 7)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 24)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 25)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 24)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 25)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 31)->rgba &= ~0xFF;
                    SCENE_RECORD(scene, 32)->rgba &= ~0xFF;
                    for (i = 0; i < 3; i++) {
                        GROUP_RECORD(scene, 26, i)->frame = 0;
                        if (optionsWork.unk7 == i) {
                            GROUP_RECORD(scene, 26, i)->elementIndex = 0x19;
                        } else {
                            GROUP_RECORD(scene, 26, i)->elementIndex = 0x17;
                        }
                        GROUP_RECORD(scene, 26, i)->playMode = UI_PLAY_BACKWARD;
                    }
                    SCENE_RECORD(scene, 22)->elementIndex = 0x11;
                    SCENE_RECORD(scene, 22)->playMode = UI_PLAY_BACKWARD;
                    SCENE_RECORD(scene, 19)->elementIndex = 0x1B;
                    SCENE_RECORD(scene, 19)->playMode = UI_PLAY_BACKWARD;
                } else {
                    SCENE_RECORD(scene, 7)->playMode = UI_PLAY_FORWARD;
                    SCENE_RECORD(scene, 24)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 25)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 24)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 25)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 31)->rgba &= ~0xFF;
                    SCENE_RECORD(scene, 32)->rgba &= ~0xFF;
                    for (i = 0; i < 3; i++) {
                        if (optionsWork.unk7 == i) {
                            GROUP_RECORD(scene, 26, i)->elementIndex = 0x19;
                        } else {
                            GROUP_RECORD(scene, 26, i)->elementIndex = 0x17;
                        }
                        GROUP_RECORD(scene, 26, i)->playMode = UI_PLAY_FORWARD;
                    }
                    SCENE_RECORD(scene, 22)->elementIndex = 0x11;
                    SCENE_RECORD(scene, 22)->playMode = UI_PLAY_FORWARD;
                    SCENE_RECORD(scene, 19)->elementIndex = 0x1B;
                    SCENE_RECORD(scene, 19)->playMode = UI_PLAY_FORWARD;
                }
                break;
            case 1:
                for (i = 0; i < 3; i++) {
                    GROUP_RECORD(scene, 26, i)->frame = 0;
                    if (optionsWork.unk7 == i) {
                        GROUP_RECORD(scene, 26, i)->elementIndex = 0x18;
                        GROUP_RECORD(scene, 26, i)->playMode = UI_PLAY_STOP;
                        SCENE_RECORD(scene, 33)->rgba &= ~0xFF;
                        SCENE_RECORD(scene, 34)->rgba &= ~0xFF;
                        SCENE_RECORD(scene, 35)->rgba &= ~0xFF;
                    } else {
                        GROUP_RECORD(scene, 26, i)->elementIndex = 0x15;
                        GROUP_RECORD(scene, 26, i)->playMode = UI_PLAY_STOP;
                    }
                }
                break;
            case 2:
                SCENE_RECORD(scene, 29)->frame = 0;
                SCENE_RECORD(scene, 30)->frame = 0;
                if (optionsWork.unk8 != 0) {
                    SCENE_RECORD(scene, 29)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 30)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 29)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 30)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 36)->rgba &= ~0xFF;
                    SCENE_RECORD(scene, 37)->rgba &= ~0xFF;
                } else {
                    SCENE_RECORD(scene, 29)->elementIndex = 0x15;
                    SCENE_RECORD(scene, 30)->elementIndex = 0x18;
                    SCENE_RECORD(scene, 29)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 30)->playMode = UI_PLAY_STOP;
                    SCENE_RECORD(scene, 36)->rgba &= ~0xFF;
                    SCENE_RECORD(scene, 37)->rgba &= ~0xFF;
                }
                break;
            }
            GROUP_RECORD(scene, 18, optionsWork.selected)->frame = 0;
            GROUP_RECORD(scene, 18, optionsWork.selected)->playMode = UI_PLAY_FORWARD;
            GROUP_RECORD(scene, 15, optionsWork.selected)->frame = 0;
            GROUP_RECORD(scene, 15, optionsWork.selected)->playMode = UI_PLAY_FORWARD;
            GROUP_RECORD(scene, 12, optionsWork.selected)->rgba &= ~0xFF;
            GROUP_RECORD(scene, 21, optionsWork.selected)->frame = 10 << 16;
            GROUP_RECORD(scene, 21, optionsWork.selected)->playMode = UI_PLAY_BACKWARD;
        }
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[13][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0009493C size:0x150 mapped:0x806D39D0
void options_updateEditToggleAnim(MenuScene *scene) {
    s32 done;
    s32 count;

    if (stepStateIs(SET_UP_STEP_PLAYING)) {
        done = 0;
        count = 0;
        if (optionsWork.active != 0 && optionsWork.selected == 0 && optionsWork.unkB == 0) {
            count++;
            done += maybeCheckAndResetGrapicsElement(scene, 0x13, 0) != 0;
        }
        if (done == count) {
            if (optionsWork.active != 0 && optionsWork.selected == 0 && optionsWork.unkB == 0) {
                SCENE_RECORD(scene, 19)->frame = 0;
                SCENE_RECORD(scene, 22)->frame = 0;
                SCENE_RECORD(scene, 19)->elementIndex = 0x1A;
                SCENE_RECORD(scene, 22)->elementIndex = 0x10;
            }
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[13][0] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x000948B8 size:0x84 mapped:0x806D394C
void options_initOverlayTask(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;

    optionsWork.closeOverlay = FALSE;
    addGraphicsElementToScene((DrawingSceneStruct *)scene, optionsOverlayUIRecords);
    SCENE_RECORD(scene, 0)->frame = 40 << 16;
    currentDrawingItem->func = options_updateOverlayTask;
}

// .text:0x0009486C size:0x4C mapped:0x806D3900
void options_updateOverlayTask(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;

    if (optionsWork.closeOverlay != 0) {
        optionsWork.closeOverlay = FALSE;
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x00094854 size:0x18 mapped:0x806D38E8
void menuCamera_setPreset(u8 value) {
    *(menuWork + 0x197849) = value;
}
