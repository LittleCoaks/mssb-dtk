#include "menus/options/options_ui.h"
#include "menus/options/options_screen.h"
#include "menus/system/menu_screen.h"
#include "main/ui/ui_records.h"
#include "main/ui/spani_default.h"
#include "main/frontend/cursor_lock.h"
#include "main/ui/scene_transition.h"
#include "main/team_management/orderchange.h"
#include "main/text/text.h"
#include "main/frontend/game_set_up_step.h"
#include "menus/system/debug_menu_text.h"
#include "menus/system/menu_work_buffer.h"
#include "main/frontend/menu_header.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_options_ui
#include "header_rep_data.h"

DebugMenuText debugMenuText_optionsUI = {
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
    UI_DESC(11, UI_DESC_STOPPED, 20, UI_NO_PARENT, 18, 0),  // OPTIONS_RECORD_PANEL
    UI_DESC(18, UI_DESC_PLAYING, 20, UI_NO_PARENT, 18, 0),
    UI_DESC(9, UI_DESC_PLAYING, 19, 1, 18, 0),
    UI_DESC(19, UI_DESC_PLAYING, 19, UI_NO_PARENT, 18, 0),
    UI_DESC(20, UI_DESC_PLAYING, 19, UI_NO_PARENT, 18, 0),
    UI_DESC(10, UI_DESC_PLAYING, 20, 0, 18, 1),
    UI_DESC(13, UI_DESC_STOPPED, 20, 0, 18, 0),  // OPTIONS_RECORD_ITEM_BAND
    UI_DESC(13, UI_DESC_STOPPED, 20, 0, 18, 0),
    UI_DESC(13, UI_DESC_STOPPED, 20, 0, 18, 0),
    UI_DESC(12, UI_DESC_PLAYING, 19, 6, 18, 2),
    UI_DESC(12, UI_DESC_PLAYING, 19, 7, 18, 1),
    UI_DESC(12, UI_DESC_PLAYING, 19, 8, 18, 0),
    UI_DESC(15, UI_DESC_PLAYING, 19, 9, 18, 0),
    UI_DESC(15, UI_DESC_PLAYING, 19, 10, 18, 0),
    UI_DESC(15, UI_DESC_PLAYING, 19, 11, 18, 0),
    UI_DESC(14, UI_DESC_PLAYING, 18, 9, 18, 6),  // OPTIONS_RECORD_ITEM_NAME
    UI_DESC(14, UI_DESC_PLAYING, 18, 10, 18, 6),
    UI_DESC(14, UI_DESC_PLAYING, 18, 11, 18, 6),
    UI_DESC(26, UI_DESC_PLAYING, 19, 9, 18, 5),
    UI_DESC(26, UI_DESC_PLAYING, 19, 10, 18, 5),
    UI_DESC(26, UI_DESC_PLAYING, 19, 11, 18, 5),
    UI_DESC(16, UI_DESC_PLAYING, 19, 9, 18, 4),
    UI_DESC(16, UI_DESC_PLAYING, 19, 10, 18, 4),
    UI_DESC(16, UI_DESC_PLAYING, 19, 11, 18, 4),
    UI_DESC(21, UI_DESC_PLAYING, 19, 9, 18, 3),
    UI_DESC(21, UI_DESC_PLAYING, 19, 9, 18, 1),
    UI_DESC(21, UI_DESC_PLAYING, 19, 10, 18, 3),
    UI_DESC(21, UI_DESC_PLAYING, 19, 10, 18, 2),
    UI_DESC(21, UI_DESC_PLAYING, 19, 10, 18, 1),
    UI_DESC(21, UI_DESC_PLAYING, 19, 11, 18, 3),
    UI_DESC(21, UI_DESC_PLAYING, 19, 11, 18, 1),
    { 0, 28, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_PLAYING, 7, 9, 18, 0.0f, FALSE, 1, 3 },
    { 0, 28, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_PLAYING, 7, 9, 18, 0.0f, FALSE, 1, 1 },
    { 0, 28, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_PLAYING, 19, 10, 18, 0.0f, FALSE, 1, 3 },
    { 0, 28, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_PLAYING, 19, 10, 18, 0.0f, FALSE, 1, 2 },
    { 0, 28, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_PLAYING, 19, 10, 18, 0.0f, FALSE, 1, 1 },
    { 0, 28, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_PLAYING, 19, 11, 18, 0.0f, FALSE, 1, 3 },
    { 0, 28, { 0.0f, 0.0f }, 0xFFFFFF00, UI_DESC_PLAYING, 19, 11, 18, 0.0f, FALSE, 1, 1 },
    {UI_DESC_END},
};

UIRecordDescriptor optionsOverlayUIRecords[6] = {
    UI_DESC(EU_VALUE(302, US_JP_DEMO(301, 297, 296)), UI_DESC_PLAYING, 22, UI_NO_PARENT, 1, 0),
    UI_DESC(EU_VALUE(302, US_JP_DEMO(301, 297, 296)), UI_DESC_STOPPED, 22, UI_NO_PARENT, 1, 0),
    UI_DESC(EU_VALUE(300, US_JP_DEMO(299, 295, 294)), UI_DESC_PLAYING, 22, 0, 1, 0),
    UI_DESC(EU_VALUE(300, US_JP_DEMO(299, 295, 294)), UI_DESC_STOPPED, 22, 1, 1, 0),
    UI_DESC(EU_VALUE(303, US_JP_DEMO(302, 298, 297)), UI_DESC_PLAYING, 21, UI_NO_PARENT, 1, 0),
    {UI_DESC_END},
};

#define SET_OPAQUE(record) ((record)->rgba = ((record)->rgba & ~0xFF) | 0xFF)
#define SET_TRANSPARENT(record) ((record)->rgba &= ~0xFF)

// Handles of the value records in optionsUIRecords. The marks are seen only while editing.
enum {
    OPTIONS_RECORD_PANEL = 0,         // plays forward to open the screen and back to close it
    OPTIONS_RECORD_ITEM_BAND = 6,     // 6 + i: the band behind item i
    OPTIONS_RECORD_ITEM_NAME = 15,    // 15 + i: the name of item i
    OPTIONS_RECORD_MUSIC_ON = 24,
    OPTIONS_RECORD_MUSIC_OFF = 25,
    OPTIONS_RECORD_SOUND_MODES = 26, // mono, stereo, surround
    OPTIONS_RECORD_RUMBLE_ON = 29,
    OPTIONS_RECORD_RUMBLE_OFF = 30,
    OPTIONS_RECORD_MUSIC_ON_MARK = 31,
    OPTIONS_RECORD_MUSIC_OFF_MARK = 32,
    OPTIONS_RECORD_SOUND_MODE_MARKS = 33,
    OPTIONS_RECORD_RUMBLE_ON_MARK = 36,
    OPTIONS_RECORD_RUMBLE_OFF_MARK = 37
};

// Layout elements of a value. The sound modes are disabled while the music is off.
enum {
    OPTIONS_ELEMENT_VALUE = 0x15,
    OPTIONS_ELEMENT_VALUE_DISABLED = 0x17,
    OPTIONS_ELEMENT_VALUE_CURRENT = 0x18,
    OPTIONS_ELEMENT_VALUE_CURRENT_DISABLED = 0x19
};

static inline BOOL stepStateIs(u8 state) {
    return (gameSetUpStep.stepFlags[OPTIONS_STEP_ROW][0] == state) ? TRUE : FALSE;
}

// .text:0x00096D20 size:0x74 mapped:0x806D5DB4
void options_openUI(void) {
    insertSceneTask(initMenuHeaderScene, 0x3000);
    menuNumber.screen = MENU_HEADER_OPTIONS;
    menuNumber.prevLabel = menuNumber.label;
    menuNumber.label = menuHeaderScreens[MENU_HEADER_OPTIONS].label;
    insertSceneTask(options_initOverlayTask, 0x3000);
    insertSceneTask(options_initUITask, 0x3000);
}

// .text:0x00096AD4 size:0x24C mapped:0x806D5B68
void options_initUITask(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;
    int i;

    addGraphicsElementToScene((DrawingSceneStruct *)scene, optionsUIRecords);
    for (i = 0; i < OPTIONS_ITEM_COUNT; i++) {
        overrideUIPartTexture(scene, i + OPTIONS_RECORD_ITEM_NAME, 1, 0, i);
#if VERSION >= VERSION_JP // the demos don't set the second picture of the names
        overrideUIPartTexture(scene, i + OPTIONS_RECORD_ITEM_NAME, 2, 0, i);
#endif
        overrideUIPartTexture(scene, i + 21, 1, 1, i);
        overrideUIPartTexture(scene, i + 21, 2, 1, i);
        switch (i) {
        case OPTIONS_ITEM_MUSIC:
            overrideUIPartTexture(scene, 0x18, 1, 2, 0);
            overrideUIPartTexture(scene, 0x19, 1, 2, 1);
            break;
        case OPTIONS_ITEM_SOUND_MODE:
            overrideUIPartTexture(scene, 0x1A, 1, 2, 3);
            overrideUIPartTexture(scene, 0x1B, 1, 2, 2);
            overrideUIPartTexture(scene, 0x1C, 1, 2, 4);
            break;
        case OPTIONS_ITEM_RUMBLE:
            overrideUIPartTexture(scene, 0x1D, 1, 2, 0);
            overrideUIPartTexture(scene, 0x1E, 1, 2, 1);
            break;
        }
    }
    overrideUIPartTexture(scene, DEMO_VALUE(2, 4), 1, 3, 0);
    overrideUIPartTexture(scene, DEMO_VALUE(2, 3), 1, 4, 0);
    if (optionsWork.music == 0) {
        /* i is 3 here. The frame belongs to record 19. */
        UI_RECORD_AT(scene, 16, i)->frame = 0;
        UI_RECORD(scene, 16)->playMode = UI_PLAY_STOP;
        UI_RECORD(scene, 19)->elementIndex = 0x1B;
        UI_RECORD(scene, 22)->elementIndex = 0x11;
    }
    currentDrawingItem->func = options_updateUITask;
}

// .text:0x00096698 size:0x43C mapped:0x806D572C
void options_updateUITask(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;

    switch (gameSetUpStep.currentCharacterSelectProcess[0]) {
    case OPTIONS_PROCESS_OPEN:
        options_startOpenAnim(scene);
        options_updateOpenAnim(scene);
        break;
    case OPTIONS_PROCESS_CLOSE:
        options_startCloseAnim(scene);
        options_updateCloseAnim(scene);
        break;
    case OPTIONS_PROCESS_MOVE:
        if (optionsWork.editing != FALSE) {
            options_startValueChangeAnim(scene);
            options_finishValueChangeAnim();
        } else {
            options_startCursorMoveAnim(scene);
            options_finishCursorMoveAnim();
        }
        break;
    case OPTIONS_PROCESS_TOGGLE_EDIT:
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
        UI_RECORD(scene, OPTIONS_RECORD_PANEL)->playMode = UI_PLAY_FORWARD;
        for (i = 0; i < OPTIONS_ITEM_COUNT; i++) {
            if (i == optionsWork.cursor) {
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, i)->frame = 0;
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, i)->playMode = UI_PLAY_FORWARD;
                UI_RECORD_AT(scene, 18, i)->frame = 0;
                UI_RECORD_AT(scene, 18, i)->playMode = UI_PLAY_FORWARD;
            } else if (optionsWork.music != 0 || i != OPTIONS_ITEM_SOUND_MODE) {
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, i)->frame = 0;
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, i)->playMode = UI_PLAY_STOP;
                UI_RECORD_AT(scene, 18, i)->frame = 0;
                UI_RECORD_AT(scene, 18, i)->playMode = UI_PLAY_STOP;
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_BAND, i)->frame = 0;
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_BAND, i)->playMode = UI_PLAY_FORWARD;
            }
            switch (i) {
            case OPTIONS_ITEM_MUSIC:
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->frame = 0;
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->frame = 0;
                if (optionsWork.music != 0) {
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->playMode = UI_PLAY_STOP;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->playMode = UI_PLAY_STOP;
                } else {
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->playMode = UI_PLAY_STOP;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->playMode = UI_PLAY_STOP;
                }
                break;
            case OPTIONS_ITEM_SOUND_MODE:
                for (j = 0; j < OPTIONS_SOUND_MODE_COUNT; j++) {
                    UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, j)->frame = 0;
                    if (optionsWork.music != 0) {
                        if (optionsWork.soundMode == j) {
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, j)->elementIndex =
                                OPTIONS_ELEMENT_VALUE_CURRENT;
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, j)->playMode = UI_PLAY_STOP;
                        } else {
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, j)->elementIndex = OPTIONS_ELEMENT_VALUE;
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, j)->playMode = UI_PLAY_STOP;
                        }
                    } else {
                        UI_RECORD(scene, OPTIONS_RECORD_ITEM_BAND + 1)->playMode = UI_PLAY_FORWARD;
                        if (optionsWork.soundMode == j) {
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, j)->elementIndex =
                                OPTIONS_ELEMENT_VALUE_CURRENT_DISABLED;
                        } else {
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, j)->elementIndex =
                                OPTIONS_ELEMENT_VALUE_DISABLED;
                        }
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, j)->playMode = UI_PLAY_FORWARD;
                    }
                }
                break;
            case OPTIONS_ITEM_RUMBLE:
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->frame = 0;
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->frame = 0;
                if (optionsWork.rumble != 0) {
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->playMode = UI_PLAY_STOP;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->playMode = UI_PLAY_STOP;
                } else {
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->playMode = UI_PLAY_STOP;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->playMode = UI_PLAY_STOP;
                }
                break;
            }
            SET_TRANSPARENT(UI_RECORD_AT(scene, 12, i));
            UI_RECORD_AT(scene, 21, i)->frame = 0;
            UI_RECORD_AT(scene, 21, i)->playMode = UI_PLAY_STOP;
        }
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[OPTIONS_STEP_ROW][0] = SET_UP_STEP_PLAYING;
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
        done += stopUIRecordAtFrame(scene, OPTIONS_RECORD_PANEL, 0xF) != 0;
        for (i = 0; i < OPTIONS_ITEM_COUNT; i++) {
            if (i != optionsWork.cursor) {
                count++;
                done += stopUIRecordAtFrame(scene, i + OPTIONS_RECORD_ITEM_BAND, 0xF) != 0;
            }
        }
        if (done == count) {
            changeScene(SCENE_TRANSITION_FADE_IN, MENU_SCENE_DURATION);
            for (i = OPTIONS_RECORD_ITEM_BAND; i < OPTIONS_RECORD_ITEM_BAND + 3; i++) {
                SET_OPAQUE(UI_RECORD(scene, i));
            }
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[OPTIONS_STEP_ROW][0] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x00095F3C size:0xA4 mapped:0x806D4FD0
void options_startCloseAnim(MenuScene *scene) {
    if (stepStateIs(SET_UP_STEP_START)) {
        UI_RECORD(scene, OPTIONS_RECORD_PANEL)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 3)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 4)->playMode = UI_PLAY_BACKWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[OPTIONS_STEP_ROW][0] = SET_UP_STEP_PLAYING;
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
        done += stopUIRecordAtFrame(scene, OPTIONS_RECORD_PANEL, 0) != 0;
#if VERSION >= VERSION_JP // the demos don't fade when the screen closes
        if (UI_FRAME_NUMBER(UI_RECORD(scene, OPTIONS_RECORD_PANEL)->frame) == 3) {
            changeScene(SCENE_TRANSITION_FADE_OUT, MENU_SCENE_DURATION);
        }
#endif
        if (done == count) {
            optionsWork.closeMenu = TRUE;
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[OPTIONS_STEP_ROW][0] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x00095B78 size:0x308 mapped:0x806D4C0C
void options_startCursorMoveAnim(MenuScene *scene) {
    s32 i;

    if (stepStateIs(SET_UP_STEP_START)) {
        for (i = 0; i < OPTIONS_ITEM_COUNT; i++) {
            if (i == optionsWork.cursor) {
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, i)->frame = 0;
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, i)->playMode = UI_PLAY_FORWARD;
                UI_RECORD_AT(scene, 18, i)->frame = 0;
                UI_RECORD_AT(scene, 18, i)->playMode = UI_PLAY_FORWARD;
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_BAND, i)->playMode = UI_PLAY_BACKWARD;
            } else if (i == optionsWork.prevCursor) {
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, i)->frame = UI_FRAME(10);
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, i)->playMode = UI_PLAY_BACKWARD;
                UI_RECORD_AT(scene, 18, i)->frame = UI_FRAME(10);
                UI_RECORD_AT(scene, 18, i)->playMode = UI_PLAY_BACKWARD;
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_BAND, i)->playMode = UI_PLAY_FORWARD;
            } else if (optionsWork.music != 0 || i != OPTIONS_ITEM_SOUND_MODE) {
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, i)->frame = 0;
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, i)->playMode = UI_PLAY_STOP;
                UI_RECORD_AT(scene, 18, i)->frame = 0;
                UI_RECORD_AT(scene, 18, i)->playMode = UI_PLAY_STOP;
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_BAND, i)->frame = UI_FRAME(15);
                UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_BAND, i)->playMode = UI_PLAY_STOP;
            }
        }
        UI_RECORD(scene, 3)->frame = 0;
        overrideUIPartTexture(scene, 3, 1, 4, optionsWork.cursor);
        UI_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
        UI_RECORD(scene, 4)->frame = 0;
        overrideUIPartTexture(scene, 4, 1, 3, optionsWork.cursor);
        UI_RECORD(scene, 4)->playMode = UI_PLAY_FORWARD;
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[OPTIONS_STEP_ROW][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00095B28 size:0x50 mapped:0x806D4BBC
void options_finishCursorMoveAnim(void) {
    if (stepStateIs(SET_UP_STEP_PLAYING)) {
        makeCursorMovable(0);
        gameSetUpStep.stepFlags[OPTIONS_STEP_ROW][0] = SET_UP_STEP_DONE;
    }
}

// .text:0x00095654 size:0x4D4 mapped:0x806D46E8
void options_startValueChangeAnim(MenuScene *scene) {
    s32 i;

    if (stepStateIs(SET_UP_STEP_START)) {
        switch (optionsWork.cursor) {
        case OPTIONS_ITEM_MUSIC:
            UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->elementIndex = OPTIONS_ELEMENT_VALUE;
            UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE;
            if (optionsWork.music != 0) {
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->frame = 0;
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->frame = UI_FRAME(15);
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->playMode = UI_PLAY_FORWARD;
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->playMode = UI_PLAY_BACKWARD;
                SET_OPAQUE(UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON_MARK));
                SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF_MARK));
            } else {
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->frame = UI_FRAME(15);
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->frame = 0;
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->playMode = UI_PLAY_BACKWARD;
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->playMode = UI_PLAY_FORWARD;
                SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON_MARK));
                SET_OPAQUE(UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF_MARK));
            }
            break;
        case OPTIONS_ITEM_SOUND_MODE:
            UI_RECORD(scene, OPTIONS_RECORD_SOUND_MODES)->elementIndex = OPTIONS_ELEMENT_VALUE;
            UI_RECORD(scene, OPTIONS_RECORD_SOUND_MODES + 1)->elementIndex = OPTIONS_ELEMENT_VALUE;
            UI_RECORD(scene, OPTIONS_RECORD_SOUND_MODES + 2)->elementIndex = OPTIONS_ELEMENT_VALUE;
            for (i = 0; i < OPTIONS_SOUND_MODE_COUNT; i++) {
                if (optionsWork.music != 0) {
                    if (optionsWork.soundMode == i) {
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->frame = 0;
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->playMode = UI_PLAY_FORWARD;
                        SET_OPAQUE(UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODE_MARKS, i));
                    } else {
                        if (optionsWork.prevSoundMode == i) {
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->frame = UI_FRAME(15);
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->playMode = UI_PLAY_BACKWARD;
                        } else {
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->frame = 0;
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->playMode = UI_PLAY_STOP;
                        }
                        SET_TRANSPARENT(UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODE_MARKS, i));
                    }
                }
            }
            break;
        case OPTIONS_ITEM_RUMBLE:
            UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->elementIndex = OPTIONS_ELEMENT_VALUE;
            UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE;
            if (optionsWork.rumble != 0) {
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->frame = 0;
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->frame = UI_FRAME(15);
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->playMode = UI_PLAY_FORWARD;
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->playMode = UI_PLAY_BACKWARD;
                SET_OPAQUE(UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON_MARK));
                SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF_MARK));
            } else {
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->frame = UI_FRAME(15);
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->frame = 0;
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->playMode = UI_PLAY_BACKWARD;
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->playMode = UI_PLAY_FORWARD;
                SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON_MARK));
                SET_OPAQUE(UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF_MARK));
            }
            break;
        }
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[OPTIONS_STEP_ROW][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00095604 size:0x50 mapped:0x806D4698
void options_finishValueChangeAnim(void) {
    if (stepStateIs(SET_UP_STEP_PLAYING)) {
        makeCursorMovable(0);
        gameSetUpStep.stepFlags[OPTIONS_STEP_ROW][0] = SET_UP_STEP_DONE;
    }
}

// .text:0x00094A8C size:0xB78 mapped:0x806D3B20
void options_startEditToggleAnim(MenuScene *scene) {
    s32 i;

    if (stepStateIs(SET_UP_STEP_START)) {
        if (optionsWork.editing != FALSE) {
            switch (optionsWork.cursor) {
            case OPTIONS_ITEM_MUSIC:
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->frame = 0;
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->frame = 0;
                if (optionsWork.music != 0) {
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->playMode = UI_PLAY_FORWARD;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->playMode = UI_PLAY_STOP;
                    SET_OPAQUE(UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON_MARK));
                } else {
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->playMode = UI_PLAY_STOP;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->playMode = UI_PLAY_FORWARD;
                    SET_OPAQUE(UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF_MARK));
                }
                break;
            case OPTIONS_ITEM_SOUND_MODE:
                for (i = 0; i < OPTIONS_SOUND_MODE_COUNT; i++) {
                    UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->frame = 0;
                    if (optionsWork.soundMode == i) {
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->elementIndex =
                            OPTIONS_ELEMENT_VALUE_CURRENT;
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->playMode = UI_PLAY_FORWARD;
                        SET_OPAQUE(UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODE_MARKS, i));
                    } else {
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->elementIndex = OPTIONS_ELEMENT_VALUE;
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->playMode = UI_PLAY_STOP;
                    }
                }
                break;
            case OPTIONS_ITEM_RUMBLE:
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->frame = 0;
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->frame = 0;
                if (optionsWork.rumble != 0) {
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->playMode = UI_PLAY_FORWARD;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->playMode = UI_PLAY_STOP;
                    SET_OPAQUE(UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON_MARK));
                } else {
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->playMode = UI_PLAY_STOP;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->playMode = UI_PLAY_FORWARD;
                    SET_OPAQUE(UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF_MARK));
                }
                break;
            }
            UI_RECORD_AT(scene, 18, optionsWork.cursor)->frame = UI_FRAME(10);
            UI_RECORD_AT(scene, 18, optionsWork.cursor)->playMode = UI_PLAY_BACKWARD;
            UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, optionsWork.cursor)->frame = UI_FRAME(10);
            UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, optionsWork.cursor)->playMode = UI_PLAY_BACKWARD;
            SET_OPAQUE(UI_RECORD_AT(scene, 12, optionsWork.cursor));
            UI_RECORD_AT(scene, 21, optionsWork.cursor)->frame = 0;
            UI_RECORD_AT(scene, 21, optionsWork.cursor)->playMode = UI_PLAY_FORWARD;
        } else {
            switch (optionsWork.cursor) {
            case OPTIONS_ITEM_MUSIC:
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->frame = 0;
                UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->frame = 0;
                if (optionsWork.music != 0) {
                    UI_RECORD(scene, OPTIONS_RECORD_ITEM_BAND + 1)->frame = UI_FRAME(15);
                    UI_RECORD(scene, OPTIONS_RECORD_ITEM_BAND + 1)->playMode = UI_PLAY_STOP;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->playMode = UI_PLAY_STOP;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->playMode = UI_PLAY_STOP;
                    SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON_MARK));
#if VERSION >= VERSION_JP // the demos only hide the mark of the chosen value
                    SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF_MARK));
#endif
                    for (i = 0; i < OPTIONS_SOUND_MODE_COUNT; i++) {
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->frame = 0;
                        if (optionsWork.soundMode == i) {
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->elementIndex =
                                OPTIONS_ELEMENT_VALUE_CURRENT_DISABLED;
                        } else {
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->elementIndex =
                                OPTIONS_ELEMENT_VALUE_DISABLED;
                        }
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->playMode = UI_PLAY_BACKWARD;
                    }
                    UI_RECORD(scene, 22)->elementIndex = 0x11;
                    UI_RECORD(scene, 22)->playMode = UI_PLAY_BACKWARD;
                    UI_RECORD(scene, 19)->elementIndex = 0x1B;
                    UI_RECORD(scene, 19)->playMode = UI_PLAY_BACKWARD;
                } else {
                    UI_RECORD(scene, OPTIONS_RECORD_ITEM_BAND + 1)->playMode = UI_PLAY_FORWARD;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON)->playMode = UI_PLAY_STOP;
                    UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF)->playMode = UI_PLAY_STOP;
#if VERSION >= VERSION_JP // the demos hide only the chosen value's mark
                    SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_MUSIC_ON_MARK));
#endif
                    SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_MUSIC_OFF_MARK));
                    for (i = 0; i < OPTIONS_SOUND_MODE_COUNT; i++) {
                        if (optionsWork.soundMode == i) {
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->elementIndex =
                                OPTIONS_ELEMENT_VALUE_CURRENT_DISABLED;
                        } else {
                            UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->elementIndex =
                                OPTIONS_ELEMENT_VALUE_DISABLED;
                        }
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->playMode = UI_PLAY_FORWARD;
                    }
                    UI_RECORD(scene, 22)->elementIndex = 0x11;
                    UI_RECORD(scene, 22)->playMode = UI_PLAY_FORWARD;
                    UI_RECORD(scene, 19)->elementIndex = 0x1B;
                    UI_RECORD(scene, 19)->playMode = UI_PLAY_FORWARD;
                }
                break;
            case OPTIONS_ITEM_SOUND_MODE:
                for (i = 0; i < OPTIONS_SOUND_MODE_COUNT; i++) {
                    UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->frame = 0;
                    if (optionsWork.soundMode == i) {
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->elementIndex =
                            OPTIONS_ELEMENT_VALUE_CURRENT;
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->playMode = UI_PLAY_STOP;
#if VERSION >= VERSION_JP // the demos hide only the chosen value's mark
                        SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_SOUND_MODE_MARKS));
                        SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_SOUND_MODE_MARKS + 1));
                        SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_SOUND_MODE_MARKS + 2));
#else
                        SET_TRANSPARENT(UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODE_MARKS, i));
#endif
                    } else {
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->elementIndex = OPTIONS_ELEMENT_VALUE;
                        UI_RECORD_AT(scene, OPTIONS_RECORD_SOUND_MODES, i)->playMode = UI_PLAY_STOP;
                    }
                }
                break;
            case OPTIONS_ITEM_RUMBLE:
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->frame = 0;
                UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->frame = 0;
                if (optionsWork.rumble != 0) {
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->playMode = UI_PLAY_STOP;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->playMode = UI_PLAY_STOP;
                    SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON_MARK));
#if VERSION >= VERSION_JP // the demos hide only the chosen value's mark
                    SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF_MARK));
#endif
                } else {
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->elementIndex = OPTIONS_ELEMENT_VALUE;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->elementIndex = OPTIONS_ELEMENT_VALUE_CURRENT;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON)->playMode = UI_PLAY_STOP;
                    UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF)->playMode = UI_PLAY_STOP;
#if VERSION >= VERSION_JP // the demos hide only the chosen value's mark
                    SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_ON_MARK));
#endif
                    SET_TRANSPARENT(UI_RECORD(scene, OPTIONS_RECORD_RUMBLE_OFF_MARK));
                }
                break;
            }
            UI_RECORD_AT(scene, 18, optionsWork.cursor)->frame = 0;
            UI_RECORD_AT(scene, 18, optionsWork.cursor)->playMode = UI_PLAY_FORWARD;
            UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, optionsWork.cursor)->frame = 0;
            UI_RECORD_AT(scene, OPTIONS_RECORD_ITEM_NAME, optionsWork.cursor)->playMode = UI_PLAY_FORWARD;
            SET_TRANSPARENT(UI_RECORD_AT(scene, 12, optionsWork.cursor));
            UI_RECORD_AT(scene, 21, optionsWork.cursor)->frame = UI_FRAME(10);
            UI_RECORD_AT(scene, 21, optionsWork.cursor)->playMode = UI_PLAY_BACKWARD;
        }
        makeCursorUnmovable(0);
        gameSetUpStep.stepFlags[OPTIONS_STEP_ROW][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x0009493C size:0x150 mapped:0x806D39D0
void options_updateEditToggleAnim(MenuScene *scene) {
    s32 done;
    s32 count;

    if (stepStateIs(SET_UP_STEP_PLAYING)) {
        done = 0;
        count = 0;
        if (optionsWork.music != 0 && optionsWork.cursor == OPTIONS_ITEM_MUSIC && optionsWork.editing == FALSE) {
            count++;
            done += stopUIRecordAtFrame(scene, 0x13, 0) != 0;
        }
        if (done == count) {
            if (optionsWork.music != 0 && optionsWork.cursor == OPTIONS_ITEM_MUSIC && optionsWork.editing == FALSE) {
                UI_RECORD(scene, 19)->frame = 0;
                UI_RECORD(scene, 22)->frame = 0;
                UI_RECORD(scene, 19)->elementIndex = 0x1A;
                UI_RECORD(scene, 22)->elementIndex = 0x10;
            }
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[OPTIONS_STEP_ROW][0] = SET_UP_STEP_DONE;
        }
    }
}

// .text:0x000948B8 size:0x84 mapped:0x806D394C
void options_initOverlayTask(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;

    optionsWork.closeOverlay = FALSE;
    addGraphicsElementToScene((DrawingSceneStruct *)scene, optionsOverlayUIRecords);
#if VERSION >= VERSION_JP // in the demos the overlay's animation starts at frame 0
    UI_RECORD(scene, 0)->frame = UI_FRAME(40);
#endif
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
void menuCamera_setPreset(int value) {
    menuWork->cameraPreset = value;
}
