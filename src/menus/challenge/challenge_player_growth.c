#include "menus/challenge/challenge_player_growth.h"
#include "main/system/scene_task_list.h"
#define SQRT2_LINKAGE static
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/star_mission_data.h"
#include "main/ui/File_0x800204cc.h"
#include "main/challenge/challenge_progress.h"
#include "menus/challenge/challenge_character_progress.h"
#include "menus/character_select/character_select_overlay.h"
#include "menus/system/menu_work.h"
#include "main/frontend/menu_header.h"
#include "menus/challenge/challenge_tables.h"

typedef struct MenuFlowItem {
    void (*func)(void);
    void *prev;
    void *next;
    DrawingSceneStruct *parent;
    s16 state;
    u16 priority;
    s16 timer;
    u8 unk16[0x28 - 0x16];
    s8 phase;
} MenuFlowItem;

extern u8 *menuWork;
extern ChallengeState *challengeState;
extern u8 *largeMenuTable;
void fn_2_90428(s32 slot);
void fn_2_92654(s32 slot, u8 value);
s32 playMenuSound(s32 value);
void fn_2_4A6E8(void);
s16 lbl_2_data_122A8[][2] = { { 3, 0 }, { 2, 1 }, { 3, 1 }, { 4, 1 } };
extern u8 lbl_800EFBA4[];
s32 sndFXStartEx(u16 soundId, u8 volume, u8 pan, u8 studio);

extern s16 lbl_2_data_296B8[];
extern s16 lbl_2_data_29700[];
extern E(u8, CHAR_ID) recordsCharacterToCharID[];
extern SceneChangeState lbl_8037169C;
extern u8 menuNumber[];
extern struct {
    u8 unk0[8];
    u16 label;
    u8 unkA[6];
} menuHeaderScreens[];
void initMenuHeaderScene(void);

#define WORK(off) (menuWork + 0x190000 + (off))
#define WORK_S16(off) (*(s16 *)WORK(off))
#define UI(off) (largeMenuTable + 0x160000 + (off))

#define RECORD_SELECTED WORK_S16(0x7706)
#define RECORD_COLUMN WORK_S16(0x7708)
#define RECORD_ROW WORK_S16(0x770A)
#define RECORD_MENU_SIZE WORK_S16(0x7714)

static inline void setRecordAnimation(s32 normalOffset, s32 alternateOffset) {
    if ((s8)challengeState->_44F3[1] == 0) *UI(normalOffset) = TRUE;
    else *UI(alternateOffset) = TRUE;
}

static inline void finishCancelledItem(MenuFlowItem *item) {
    if (*WORK(0x783F) == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
    }
}

static inline u16 pressedButtons(void) {
    return g_PadInput[(s8)*WORK(MENU_WORK_ACTIVE_PORT)].trg;
}

static inline u16 repeatButtons(void) {
    return g_PadInput[(s8)*WORK(MENU_WORK_ACTIVE_PORT)].rep;
}

static inline void setMenu(s32 menu) {
    menuNumber[0] = menu;
    menuNumber[9] = menuNumber[8];
    menuNumber[8] = menuHeaderScreens[menu].label;
}

static inline void updateRecordGridCursor(void) {
    u16 pad = repeatButtons();

    if (pad & INPUT_BUTTON_LEFT) {
        RECORD_COLUMN--;
        if (RECORD_COLUMN == 0 && (RECORD_ROW == 0 || RECORD_ROW == 5)) {
            RECORD_COLUMN = 4;
        } else if (RECORD_COLUMN < 0) {
            RECORD_COLUMN = 5;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (pad & INPUT_BUTTON_RIGHT) {
        RECORD_COLUMN++;
        if (RECORD_COLUMN == 5 && (RECORD_ROW == 0 || RECORD_ROW == 5)) {
            RECORD_COLUMN = 1;
        } else if (RECORD_COLUMN > 5) {
            RECORD_COLUMN = 0;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
    pad = repeatButtons();
    if (pad & INPUT_BUTTON_UP) {
        RECORD_ROW--;
        if (RECORD_ROW == 0 && (RECORD_COLUMN == 0 || RECORD_COLUMN == 5)) {
            RECORD_ROW = 4;
        } else if (RECORD_ROW < 0) {
            RECORD_ROW = 5;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (pad & INPUT_BUTTON_DOWN) {
        RECORD_ROW++;
        if (RECORD_ROW == 5 && (RECORD_COLUMN == 0 || RECORD_COLUMN == 5)) {
            RECORD_ROW = 1;
        } else if (RECORD_ROW > 5) {
            RECORD_ROW = 0;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
    RECORD_SELECTED = lbl_2_data_296B8[RECORD_COLUMN + RECORD_ROW * 6];
}

// .text:0x0003BC24 size:0x164 mapped:0x8067ACB8
void fn_2_3BC24(void) {
    MenuFlowItem *item = (MenuFlowItem *)currentDrawingItem;
    switch (item->phase) {
    case 0:
        challengeState->_4423[7] = TRUE;
        item->timer = 60;
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) {
            fn_2_90428(0x19);
            fn_2_92654(0x19, 8);
            fn_2_90428(0x1A);
            fn_2_92654(0x1A, 1);
            fn_2_90428(0x1B);
            fn_2_92654(0x1B, 2);
            playMenuSound(0x42);
            item->timer = 180;
            item->phase = 2;
        }
        break;
    case 2:
        if (item->timer-- == 0) item->phase = 3;
        break;
    case 3:
        item->parent->state = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }
    finishCancelledItem(item);
}

// .text:0x0003BA40 size:0x1E4 mapped:0x8067AAD4
void fn_2_3BA40(void) {
    MenuFlowItem *item = (MenuFlowItem *)currentDrawingItem;
    s32 i;
    switch (item->phase) {
    case 0:
        item->timer = 60;
        fn_2_4A6E8();
        for (i = 0; i < 5; i++) *UI(0x2669 + i) = TRUE;
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) item->phase = 2;
        break;
    case 2:
        if (pressedButtons() &
            (INPUT_BUTTON_A | INPUT_BUTTON_B)) {
            item->timer = 50;
            for (i = 0; i < 5; i++) *UI(0x2853 + i) = TRUE;
            item->phase = 3;
        }
        break;
    case 3:
        if (item->timer-- == 0) item->phase = 4;
        break;
    case 4:
        item->parent->state = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }
    finishCancelledItem(item);
}

// .text:0x0003AF08 size:0xB38 mapped:0x80679F9C
void fn_2_3AF08(void) {
    MenuFlowItem *item = (MenuFlowItem *)currentDrawingItem;
    s32 i, count;
    u16 buttons;
    switch (item->phase) {
    case 0:
        for (i = 0; i < CHALLENGE_SHOP_ITEM_COUNT; i++) {
        }
        count = 0;
        for (i = 0; i < CHALLENGE_SHOP_ITEM_COUNT; i++) {
            if (challengeState->_43C2[i] == TRUE && lbl_2_data_373C[i] == 0)
                *WORK(0x78B3 + count++) = TRUE;
        }
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        item->phase = 1;
        break;
    case 1:
        if (lbl_8037169C.covered) item->phase = 2;
        break;
    case 2:
        WORK_S16(0x7730) = 6;
        challengeState->_44F2 = 2;
        RECORD_SELECTED = 0;
        RECORD_COLUMN = 1;
        RECORD_ROW = 0;
        *UI(US_JP(0x267B, 0x267A)) = TRUE;
        *UI(US_JP(0x267E, 0x267D)) = TRUE;
        menuNumber[3] = challengeState->difficulty;
        insertSceneTask(initMenuHeaderScene, 0);
        menuNumber[0] = MENU_HEADER_CHALLENGE_PLAYER_GROWTH;
        setMenu(MENU_HEADER_CHALLENGE_PLAYER_GROWTH);
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        item->phase = 3;
        break;
    case 3:
        item->timer--;
        if (lbl_8037169C.done) item->phase = 4;
        break;
    case 4:
        item->timer = 40;
        *UI(US_JP(0x267C, 0x267B)) = TRUE;
        item->phase = 5;
        break;
    case 5:
        if (item->timer-- <= 0) item->phase = 6;
        break;
    case 6:
        updateRecordGridCursor();
        buttons = pressedButtons();
        if (buttons & INPUT_TRIGGER_L) {
            WORK_S16(0x7730) = 1;
            *UI(US_JP(0x293A, 0x2939)) = TRUE;
            *UI(US_JP(0x2866, 0x2865)) = TRUE;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            item->timer = 50;
            item->phase = 7;
        } else if (buttons & INPUT_TRIGGER_R) {
            WORK_S16(0x7730) = 1;
            *UI(US_JP(0x2980, 0x297F)) = TRUE;
            *UI(US_JP(0x2866, 0x2865)) = TRUE;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            item->timer = 50;
            item->phase = 7;
        } else if (buttons & INPUT_BUTTON_A) {
            if (challenge_isCharRecruited(recordsCharacterToCharID[RECORD_SELECTED]) == TRUE) {
                WORK_S16(0x7712) = 0;
                WORK_S16(0x7710) = 0;
                WORK_S16(0x770C) = 0;
                WORK_S16(0x770E) = 0;
                RECORD_MENU_SIZE = starRecordMenuSizes[challenge_getVariantClass(recordsCharacterToCharID[RECORD_SELECTED])];
                sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
                item->phase = 8;
            } else {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            }
        } else if (buttons & INPUT_BUTTON_B) {
            *UI(US_JP(0x2866, 0x2865)) = TRUE;
            item->timer = 40;
            item->phase = 14;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 7:
        if (item->timer-- == 0) item->phase = 10;
        break;
    case 8: {
        MenuFlowItem *child = (MenuFlowItem *)insertSceneTask(fn_2_3A8FC, 2);
        child->phase = 0;
        item->state = 0;
        item->phase = 9;
        break;
    }
    case 9:
        if (item->state == 1) item->phase = 6;
        break;
    case 10:
        item->timer = 30;
        setMenu(MENU_HEADER_CHALLENGE_ITEM_HISTORY);
        *UI(US_JP(0x267D, 0x267C)) = TRUE;
        item->phase = 11;
        break;
    case 11:
        if (item->timer-- <= 0) item->phase = 12;
        break;
    case 12:
        buttons = pressedButtons();
        if (buttons & INPUT_TRIGGER_L) {
            WORK_S16(0x7730) = 6;
            *UI(US_JP(0x293A, 0x2939)) = TRUE;
            *UI(US_JP(0x2867, 0x2866)) = TRUE;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            item->timer = 30;
            setMenu(MENU_HEADER_CHALLENGE_PLAYER_GROWTH);
            item->phase = 13;
        } else if (buttons & INPUT_TRIGGER_R) {
            WORK_S16(0x7730) = 6;
            *UI(US_JP(0x2980, 0x297F)) = TRUE;
            *UI(US_JP(0x2867, 0x2866)) = TRUE;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            item->timer = 30;
            setMenu(MENU_HEADER_CHALLENGE_PLAYER_GROWTH);
            item->phase = 13;
        } else if (buttons & INPUT_BUTTON_B) {
            *UI(US_JP(0x2867, 0x2866)) = TRUE;
            item->timer = 30;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            item->phase = 14;
        }
        break;
    case 13:
        if (item->timer-- == 0) item->phase = 4;
        break;
    case 14:
        if (item->timer-- == 0) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            item->phase = 15;
        }
        break;
    case 15:
        if (lbl_8037169C.covered) item->phase = 16;
        break;
    case 16:
        challengeState->_44F2 = 0;
        menuNumber[0x26] = TRUE;
        *UI(US_JP(0x2865, 0x2864)) = TRUE;
        *UI(US_JP(0x2868, 0x2867)) = TRUE;
        item->timer = 50;
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        item->phase = 17;
        break;
    case 17:
        item->timer--;
        if (lbl_8037169C.done) item->phase = 18;
        break;
    case 18:
        item->parent->state = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }
    finishCancelledItem(item);
}

// .text:0x0003A8FC size:0x60C mapped:0x80679990
void fn_2_3A8FC(void) {
    MenuFlowItem *item = (MenuFlowItem *)currentDrawingItem;
    u16 buttons;
    switch (item->phase) {
    case 0:
        setRecordAnimation(US_JP(0x267F, 0x267E), 0x2651);
        item->timer = 12;
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) item->phase = 2;
        break;
    case 2:
        buttons = repeatButtons();
        if (buttons & INPUT_BUTTON_LEFT) {
            WORK_S16(0x7712) = WORK_S16(0x7710);
            WORK_S16(0x770C)--;
            if (WORK_S16(0x770C) < 0)
                WORK_S16(0x770C) = lbl_2_data_122A8[RECORD_MENU_SIZE][0];
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (buttons & INPUT_BUTTON_RIGHT) {
            WORK_S16(0x7712) = WORK_S16(0x7710);
            WORK_S16(0x770C)++;
            if (WORK_S16(0x770C) > lbl_2_data_122A8[RECORD_MENU_SIZE][0])
                WORK_S16(0x770C) = 0;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        buttons = repeatButtons();
        if (buttons & INPUT_BUTTON_UP) {
            if (lbl_2_data_122A8[RECORD_MENU_SIZE][1] != 0) {
                WORK_S16(0x7712) = WORK_S16(0x7710);
                WORK_S16(0x770E)--;
                if (WORK_S16(0x770E) < 0)
                    WORK_S16(0x770E) = lbl_2_data_122A8[RECORD_MENU_SIZE][1];
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        } else if (buttons & INPUT_BUTTON_DOWN) {
            if (lbl_2_data_122A8[RECORD_MENU_SIZE][1] != 0) {
                WORK_S16(0x7712) = WORK_S16(0x7710);
                WORK_S16(0x770E)++;
                if (WORK_S16(0x770E) > lbl_2_data_122A8[RECORD_MENU_SIZE][1])
                    WORK_S16(0x770E) = 0;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        }
        WORK_S16(0x7710) = WORK_S16(0x770C) + WORK_S16(0x770E) *
            (lbl_2_data_122A8[RECORD_MENU_SIZE][0] + 1);
        buttons = repeatButtons();
        if ((buttons & INPUT_BUTTON_UP) || (buttons & INPUT_BUTTON_DOWN)) {
            if (lbl_2_data_122A8[RECORD_MENU_SIZE][1] != 0) {
                setRecordAnimation(US_JP(0x270B, 0x270A), 0x26DD);
                item->phase = 3;
                break;
            }
        } else if ((buttons & INPUT_BUTTON_LEFT) || (buttons & INPUT_BUTTON_RIGHT)) {
            setRecordAnimation(US_JP(0x270B, 0x270A), 0x26DD);
            item->phase = 3;
            break;
        }
        buttons = pressedButtons();
        if (buttons & INPUT_BUTTON_A) {
            setRecordAnimation(US_JP(0x2869, 0x2868), 0x283B);
            item->timer = 12;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            item->phase = 4;
        } else if (buttons & INPUT_BUTTON_B) {
            setRecordAnimation(US_JP(0x2869, 0x2868), 0x283B);
            item->timer = 12;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            item->phase = 4;
        }
        break;
    case 3:
        item->phase = 2;
        break;
    case 4:
        if (item->timer-- == 0) item->phase = 5;
        break;
    case 5:
        item->parent->state = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }
    finishCancelledItem(item);
}

// .text:0x000399C0 size:0xF3C mapped:0x80678A54
void fn_2_399C0(void) {
    MenuFlowItem *cur = (MenuFlowItem *)currentDrawingItem;
    GameInitVariables *settings = &g_d_GameSettings;
    MenuFlowItem *child;
    s32 i;

    switch (cur->phase) {
    case 0:
        fn_2_45204();
        fn_2_45A84();
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            if ((s8)challengeState->recruitedChar[i] == TRUE) {
                *WORK(0x78F8) = TRUE;
            }
            if (challengeState->_44B9[i] == TRUE) {
                *WORK(0x78F9) = TRUE;
            }
        }
        if (*WORK(0x78F7) == 2) {
            cur->phase = 17;
        } else {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            cur->phase = 1;
        }
        break;
    case 1:
        if (lbl_8037169C.covered) {
            cur->phase = 2;
        }
        break;
    case 2:
        challengeState->_44F2 = 2;
        *WORK(0x78F6) = FALSE;
        RECORD_SELECTED = 0;
        RECORD_COLUMN = 1;
        RECORD_ROW = 0;
        if ((s8)challengeState->_44F3[1] == 0) {
            *UI(US_JP(0x2681, 0x2680)) = TRUE;
            *UI(US_JP(0x2682, 0x2681)) = TRUE;
        } else {
            *UI(0x2652) = TRUE;
            *UI(0x2653) = TRUE;
        }
        if (*WORK(0x78F7) == 0) {
            *WORK(0x78F6) = FALSE;
        } else {
            *WORK(0x78F6) = TRUE;
        }
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        cur->phase = 3;
        break;
    case 3:
        cur->timer--;
        if (lbl_8037169C.done) {
            cur->phase = 4;
        }
        break;
    case 4:
        cur->timer = 40;
        if (*WORK(0x78F7) == 0) {
            menuNumber[3] = challengeState->difficulty;
            insertSceneTask(initMenuHeaderScene, 0);
            if (*WORK(0x78F8) == TRUE) {
                if (*(s8 *)WORK(0x7843) == 0) {
                    if (settings->someChallengeModeFlag == TRUE) {
                        setMenu(MENU_HEADER_CHALLENGE_ALL_JOINED_MERCY);
                    } else {
                        setMenu(MENU_HEADER_CHALLENGE_PLAYERS_JOINED);
                    }
                }
                playMenuSound(57);
            } else if (*(s8 *)WORK(0x7843) == 0) {
                setMenu(MENU_HEADER_CHALLENGE_NONE_JOINED);
            } else if (*(s8 *)WORK(0x7843) == 1) {
                setMenu(MENU_HEADER_CHALLENGE_GAME_LOST);
            } else {
                setMenu(MENU_HEADER_CHALLENGE_GAME_LOST);
            }
            *WORK(0x78F6) = FALSE;
        } else {
            menuNumber[3] = challengeState->difficulty;
            insertSceneTask(initMenuHeaderScene, 0);
            if (*WORK(0x78F9) == TRUE) {
                setMenu(43);
                playMenuSound(63);
            } else {
                setMenu(44);
            }
            if ((s8)challengeState->_44F3[1] == 0) {
                *UI(US_JP(0x2685, 0x2684)) = TRUE;
                *UI(US_JP(0x270E, 0x270D)) = TRUE;
            } else {
                *UI(0x2656) = TRUE;
                *UI(0x26DF) = TRUE;
            }
            *WORK(0x78F6) = TRUE;
        }
        if ((s8)challengeState->_44F3[1] == 0) {
            *UI(US_JP(0x2684, 0x2683)) = TRUE;
        } else {
            *UI(0x2655) = TRUE;
        }
        cur->phase = 5;
        break;
    case 5:
        if (cur->timer-- <= 0) {
            if (*WORK(0x78F7) == 0) {
                cur->phase = 6;
            } else {
                cur->phase = 8;
            }
        }
        break;
    case 6:
        if (pressedButtons() & INPUT_BUTTON_A) {
            cur->timer = 10;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            cur->phase = 7;
        }
        break;
    case 7:
        if (cur->timer-- == 0) {
            *WORK(0x78F6) = TRUE;
            if (*WORK(0x78F9) == TRUE) {
                setMenu(43);
                playMenuSound(63);
            } else {
                setMenu(44);
            }
            if ((s8)challengeState->_44F3[1] == 0) {
                *UI(US_JP(0x2685, 0x2684)) = TRUE;
                *UI(US_JP(0x270E, 0x270D)) = TRUE;
                *UI(US_JP(0x2710, 0x270F)) = TRUE;
            } else {
                *UI(0x2656) = TRUE;
                *UI(0x26DF) = TRUE;
                *UI(0x26E1) = TRUE;
            }
            cur->phase = 8;
        }
        break;
    case 8:
        if (repeatButtons() & INPUT_BUTTON_LEFT) {
            RECORD_COLUMN--;
            if (RECORD_COLUMN == 0 && RECORD_ROW == 0) {
                RECORD_COLUMN = 5;
            } else if (RECORD_COLUMN == 0 && RECORD_ROW == 5) {
                RECORD_COLUMN = 4;
            } else if (RECORD_COLUMN < 0) {
                RECORD_COLUMN = 5;
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (repeatButtons() & INPUT_BUTTON_RIGHT) {
            RECORD_COLUMN++;
            if (RECORD_COLUMN == 6 && RECORD_ROW == 0) {
                RECORD_COLUMN = 1;
            } else if (RECORD_COLUMN == 5 && RECORD_ROW == 5) {
                RECORD_COLUMN = 1;
            } else if (RECORD_COLUMN > 5) {
                RECORD_COLUMN = 0;
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        if (repeatButtons() & INPUT_BUTTON_UP) {
            RECORD_ROW--;
            if (RECORD_ROW == 0 && RECORD_COLUMN == 0) {
                RECORD_ROW = 4;
            } else if (RECORD_ROW < 0 && RECORD_COLUMN == 5) {
                RECORD_ROW = 4;
            } else if (RECORD_ROW < 0) {
                RECORD_ROW = 5;
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (repeatButtons() & INPUT_BUTTON_DOWN) {
            RECORD_ROW++;
            if (RECORD_ROW == 5 && RECORD_COLUMN == 0) {
                RECORD_ROW = 1;
            } else if (RECORD_ROW == 5 && RECORD_COLUMN == 5) {
                RECORD_ROW = 0;
            } else if (RECORD_ROW > 5) {
                RECORD_ROW = 0;
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        RECORD_SELECTED = lbl_2_data_29700[RECORD_COLUMN + RECORD_ROW * 6];
        if ((repeatButtons() & INPUT_BUTTON_UP) || (repeatButtons() & INPUT_BUTTON_DOWN) ||
            (repeatButtons() & INPUT_BUTTON_LEFT) || (repeatButtons() & INPUT_BUTTON_RIGHT)) {
            if ((s8)challengeState->_44F3[1] == 0) {
                *UI(US_JP(0x27E3, 0x27E2)) = TRUE;
            } else {
                *UI(0x27B4) = TRUE;
            }
            cur->phase = 9;
        } else if (pressedButtons() & INPUT_BUTTON_A) {
            if (RECORD_ROW == 0 && RECORD_COLUMN == 5) {
                sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                cur->phase = 12;
            } else if (challenge_isCharRecruited(recordsCharacterToCharID[RECORD_SELECTED]) == TRUE) {
                WORK_S16(0x7712) = 0;
                WORK_S16(0x7710) = 0;
                WORK_S16(0x770C) = 0;
                WORK_S16(0x770E) = 0;
                RECORD_MENU_SIZE = starRecordMenuSizes[challenge_getVariantClass(recordsCharacterToCharID[RECORD_SELECTED])];
                sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
                cur->phase = 10;
            } else {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            }
        } else if ((pressedButtons() & INPUT_BUTTON_B) && (RECORD_ROW != 0 || RECORD_COLUMN != 5)) {
            RECORD_ROW = 0;
            RECORD_COLUMN = 5;
            RECORD_SELECTED = lbl_2_data_29700[RECORD_COLUMN + RECORD_ROW * 6];
            if ((s8)challengeState->_44F3[1] == 0) {
                *UI(US_JP(0x27E3, 0x27E2)) = TRUE;
            } else {
                *UI(0x27B4) = TRUE;
            }
            cur->phase = 9;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 9:
        cur->phase = 8;
        break;
    case 10:
        child = (MenuFlowItem *)insertSceneTask(fn_2_3A8FC, 2);
        child->phase = 0;
        cur->state = 0;
        cur->phase = 11;
        break;
    case 11:
        if (cur->state == 1) {
            cur->phase = 8;
        }
        break;
    case 12:
        if ((s8)challengeState->_44F3[1] == 0) {
            *UI(US_JP(0x286F, 0x286E)) = TRUE;
            *UI(US_JP(0x286E, 0x286D)) = TRUE;
            cur->timer = 40;
            cur->phase = 13;
        } else {
            cur->timer = 10;
            cur->phase = 18;
        }
        break;
    case 13:
        if (cur->timer-- == 0) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            cur->phase = 14;
        }
        break;
    case 14:
        if (lbl_8037169C.covered) {
            cur->phase = 15;
        }
        break;
    case 15:
        menuNumber[0x26] = TRUE;
        challengeState->_44F2 = 0;
        if ((s8)challengeState->_44F3[1] == 0) {
            *UI(US_JP(0x286B, 0x286A)) = TRUE;
            *UI(US_JP(0x286C, 0x286B)) = TRUE;
            cur->timer = 50;
        } else {
            cur->timer = 1;
        }
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        fn_2_72054(0, 4);
        cur->phase = 16;
        break;
    case 16:
        cur->timer--;
        if (lbl_8037169C.done) {
            cur->phase = 17;
        }
        break;
    case 17:
        cur->parent->state = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    case 18:
        if (cur->timer-- == 0) {
            cur->phase = 17;
        }
        break;
    }
    finishCancelledItem(cur);
}
