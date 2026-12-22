#define SQRT2_LINKAGE static
#include "menus/challenge/challenge_script.h"
#include "main/text/text.h"
#include "game/match_setup/match_loading.h"
#include "main/graphics/graphic.h"
#include "Dolphin/vec.h"
#include "main/system/scene_task_list.h"
#include "game/challenge/star_mission_data.h"
#include "game/UnknownHomes_Game.h"
#include "main/challenge/challenge_progress.h"
#include "menus/challenge/challenge_player_growth.h"
#include "menus/challenge/challenge_shop.h"
#include "menus/challenge/challenge_map_events.h"
#include "menus/challenge/challenge_windows.h"
#include "menus/challenge/challenge_star_missions.h"
#include "menus/challenge/challenge_character_progress.h"
#include "menus/challenge/challenge_save_select.h"
#include "menus/system/menu_work.h"
#include "HugeAnimStruct.h"
#include "static/UnknownHomes_Static.h"
#include "menus/challenge/challenge_tables.h"

// Local prototypes and externs for symbols owned by other units.
void challenge_showPostGameGrowthTask(void);
void fn_2_3BD88(void);
void fn_2_72054(s32 index, u8 state);
void playMenuSound(s32 arg);
void relocateTextBank(void *bank);
void fn_2_20218(void);
void challenge_unloadEndingFiles(void);
void challenge_unloadScreenFiles(void);
void *ARAMTransfer(void *file, s32 arg1, s32 arg2, s32 arg3);
void *memcpy(void *dest, const void *src, u32 n);

typedef struct ChallengeScriptWork {
    /* 0x000000 */ u8 _000000[0x197684];
    /* 0x197684 */ s32 *script;
    /* 0x197688 */ s32 savedOpcode;
    /* 0x19768C */ s32 delay;
    /* 0x197690 */ s32 _197690;
    /* 0x197694 */ BOOL finished;
    /* 0x197698 */ u8 _197698[0x1976E4 - 0x197698];
    /* 0x1976E4 */ s16 _1976E4;
    /* 0x1976E6 */ u8 _1976E6[0x197740 - 0x1976E6];
    /* 0x197740 */ E(s16, BOOL) counterDone;
    /* 0x197742 */ u8 _197742[0x19774C - 0x197742];
    /* 0x19774C */ s16 _19774C;
    /* 0x19774E */ s16 _19774E;
    /* 0x197750 */ u8 _197750[0x19783D - 0x197750];
    /* 0x19783D */ u8 _19783D;
    /* 0x19783E */ E(u8, BOOL) confirmed;
    /* 0x19783F */ E(u8, BOOL) skip;
    /* 0x197840 */ u8 _197840[0x197844 - 0x197840];
    /* 0x197844 */ u8 _197844;
    /* 0x197845 */ u8 _197845[0x197857 - 0x197845];
    /* 0x197857 */ s8 _197857;
    /* 0x197858 */ u8 _197858;
    /* 0x197859 */ u8 _197859;
    /* 0x19785A */ u8 _19785A[0x197863 - 0x19785A];
    /* 0x197863 */ s8 activePort;
    /* 0x197864 */ u8 _197864[0x1978C7 - 0x197864];
    /* 0x1978C7 */ s8 previousFlags[20];
    /* 0x1978DB */ s8 newEntries[20];
    /* 0x1978EF */ s8 newEntryCount;
} ChallengeScriptWork;

extern ChallengeScriptWork *menuWork;
extern ChallengeState *challengeState;
extern u8 *largeMenuTable;
extern u8 *smallMenuTable;
extern u8 lbl_803C6CF8[];
extern u8 menuNumber[];
extern u8 challengeDialogueTextFileDescriptor[];

s32 challengeScript0[44] = {
    CS_BEGIN,
    CS_PLAY_ANIM(1),
    CS_WAIT_ANIM,
    CS_PLAY_ANIM(2),
    CS_WAIT_ANIM_FRAME(100),
    CS_SHOW_TEXT_4(926),
    CS_WAIT_ANIM_FRAME(330),
    CS_HIDE_TEXT_4,
    CS_WAIT_ANIM_FRAME(700),
    CS_SHOW_TEXT_4(927),
    CS_WAIT_ANIM,
    CS_HIDE_TEXT_4,
    CS_SHOW_GROUP_3,
    CS_WAIT(80),
    CS_SHOW_TEXT_5(928),
    CS_WAIT(80),
    CS_HIDE_TEXT_5,
    CS_WAIT(1),
    CS_SHOW_TEXT_5(929),
    CS_WAIT(80),
    CS_HIDE_TEXT_5,
    CS_WAIT(1),
    CS_SHOW_TEXT_5(930),
    CS_WAIT(120),
    CS_HIDE_TEXT_5,
    CS_WAIT(1),
    CS_END,
};

s32 challengeScript1[48] = {
    CS_BEGIN,
    CS_PLAY_ANIM(1),
    CS_WAIT_ANIM,
    CS_PLAY_ANIM(2),
    CS_WAIT_ANIM_FRAME(100),
    CS_SHOW_TEXT_4(936),
    CS_WAIT_ANIM_FRAME(330),
    CS_HIDE_TEXT_4,
    CS_WAIT_ANIM_FRAME(700),
    CS_WAIT(80),
    CS_SHOW_TEXT_4(937),
    CS_WAIT(80),
    CS_WAIT_ANIM,
    CS_HIDE_TEXT_4,
    CS_SHOW_GROUP_3,
    CS_WAIT(80),
    CS_SHOW_TEXT_5(938),
    CS_WAIT(60),
    CS_HIDE_TEXT_5,
    CS_WAIT(1),
    CS_SHOW_TEXT_5(939),
    CS_WAIT(60),
    CS_HIDE_TEXT_5,
    CS_WAIT(1),
    CS_SHOW_TEXT_5(940),
    CS_WAIT(60),
    CS_HIDE_TEXT_5,
    CS_WAIT(1),
    CS_END,
};

s32 challengeScript2[4] = {
    CS_BEGIN,
    CS_MESSAGE_27,
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript3[4] = {
    CS_BEGIN,
    CS_MESSAGE_30,
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript4[2] = {
    CS_BEGIN,
    CS_END,
};

s32 challengeScript5[18] = {
    CS_BEGIN,
    CS_START_405B4,
    CS_WAIT_405B4,
    CS_MESSAGE_28,
    CS_WAIT_MESSAGE,
    CS_START_3F188,
    CS_WAIT_3F188,
    CS_START_3E38C,
    CS_WAIT_3E38C,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_START_USE_UP_ITEM,
    CS_WAIT_USE_UP_ITEM,
    CS_74,
    CS_END,
};

s32 challengeScript6[18] = {
    CS_BEGIN,
    CS_START_405B4,
    CS_WAIT_405B4,
    CS_MESSAGE_28,
    CS_WAIT_MESSAGE,
    CS_START_3F188,
    CS_WAIT_3F188,
    CS_START_3E058,
    CS_WAIT_3E058,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_START_USE_UP_ITEM,
    CS_WAIT_USE_UP_ITEM,
    CS_74,
    CS_END,
};

s32 challengeScript7[14] = {
    CS_BEGIN,
    CS_MESSAGE_29,
    CS_WAIT_MESSAGE,
    CS_START_3F004,
    CS_WAIT_3F004,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_START_USE_UP_ITEM,
    CS_WAIT_USE_UP_ITEM,
    CS_74,
    CS_END,
};

s32 challengeScript8[14] = {
    CS_BEGIN,
    CS_MESSAGE_72,
    CS_WAIT_MESSAGE,
    CS_START_3EEF0,
    CS_WAIT_3EEF0,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_START_USE_UP_ITEM,
    CS_WAIT_USE_UP_ITEM,
    CS_74,
    CS_END,
};

s32 challengeScript9[17] = {
    CS_BEGIN,
    CS_MESSAGE_31,
    CS_WAIT_MESSAGE,
    CS_19,
    CS_20,
    CS_WAIT_COUNTER,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_START_USE_UP_ITEM,
    CS_WAIT_USE_UP_ITEM,
    CS_21,
    CS_22,
    CS_75,
    CS_END,
};

s32 challengeScript10[16] = {
    CS_BEGIN,
    CS_MESSAGE_32,
    CS_WAIT_MESSAGE,
    CS_19,
    CS_20,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_START_USE_UP_ITEM,
    CS_WAIT_USE_UP_ITEM,
    CS_21,
    CS_22,
    CS_75,
    CS_END,
};

s32 challengeScript11[16] = {
    CS_BEGIN,
    CS_MESSAGE_73,
    CS_WAIT_MESSAGE,
    CS_19,
    CS_20,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_START_USE_UP_ITEM,
    CS_WAIT_USE_UP_ITEM,
    CS_21,
    CS_22,
    CS_75,
    CS_END,
};

s32 challengeScript12[14] = {
    CS_BEGIN,
    CS_START_3EA44,
    CS_WAIT_3EA44,
    CS_START_COIN_RESULTS,
    CS_WAIT_COIN_RESULTS,
    CS_START_3FA14,
    CS_WAIT_3FA14,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_76,
    CS_END,
};

s32 challengeScript13[14] = {
    CS_BEGIN,
    CS_START_3E7EC,
    CS_WAIT_3E7EC,
    CS_START_COIN_RESULTS,
    CS_WAIT_COIN_RESULTS,
    CS_START_3F66C,
    CS_WAIT_3F66C,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_76,
    CS_END,
};

s32 challengeScript14[12] = {
    CS_BEGIN,
    CS_START_3E918,
    CS_WAIT_3E918,
    CS_START_COIN_RESULTS,
    CS_WAIT_COIN_RESULTS,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_76,
    CS_END,
};

s32 challengeScript15[14] = {
    CS_BEGIN,
    CS_START_3F188,
    CS_WAIT_3F188,
    CS_START_COIN_RESULTS,
    CS_WAIT_COIN_RESULTS,
    CS_START_3FA14,
    CS_WAIT_3FA14,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_77,
    CS_END,
};

s32 challengeScript16[14] = {
    CS_BEGIN,
    CS_START_3F004,
    CS_WAIT_3F004,
    CS_START_COIN_RESULTS,
    CS_WAIT_COIN_RESULTS,
    CS_START_3F66C,
    CS_WAIT_3F66C,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_77,
    CS_END,
};

s32 challengeScript17[14] = {
    CS_BEGIN,
    CS_START_3EEF0,
    CS_WAIT_3EEF0,
    CS_START_COIN_RESULTS,
    CS_WAIT_COIN_RESULTS,
    CS_START_3F66C,
    CS_WAIT_3F66C,
    CS_CHECK_COIN_MISSIONS,
    CS_START_POST_GAME_GROWTH,
    CS_WAIT_POST_GAME_GROWTH,
    CS_START_NEW_SUPERSTARS,
    CS_WAIT_NEW_SUPERSTARS,
    CS_77,
    CS_END,
};

s32 challengeScript18[5] = {
    CS_BEGIN,
    CS_MESSAGE(563),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript19[5] = {
    CS_BEGIN,
    CS_MESSAGE(576),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript20[5] = {
    CS_BEGIN,
    CS_MESSAGE(577),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript21[5] = {
    CS_BEGIN,
    CS_MESSAGE(578),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript22[5] = {
    CS_BEGIN,
    CS_MESSAGE(579),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript23[5] = {
    CS_BEGIN,
    CS_MESSAGE(580),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript24[5] = {
    CS_BEGIN,
    CS_MESSAGE(581),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript25[5] = {
    CS_BEGIN,
    CS_MESSAGE(582),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript26[5] = {
    CS_BEGIN,
    CS_MESSAGE(583),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript27[5] = {
    CS_BEGIN,
    CS_MESSAGE(584),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript28[5] = {
    CS_BEGIN,
    CS_MESSAGE(585),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript29[5] = {
    CS_BEGIN,
    CS_MESSAGE(586),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript30[5] = {
    CS_BEGIN,
    CS_MESSAGE(587),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript31[5] = {
    CS_BEGIN,
    CS_MESSAGE(588),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript32[5] = {
    CS_BEGIN,
    CS_MESSAGE(589),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript33[5] = {
    CS_BEGIN,
    CS_MESSAGE(590),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript34[5] = {
    CS_BEGIN,
    CS_MESSAGE(591),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript35[5] = {
    CS_BEGIN,
    CS_MESSAGE(592),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript36[5] = {
    CS_BEGIN,
    CS_MESSAGE(593),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript37[5] = {
    CS_BEGIN,
    CS_MESSAGE(594),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript38[5] = {
    CS_BEGIN,
    CS_MESSAGE(595),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript39[5] = {
    CS_BEGIN,
    CS_MESSAGE(596),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript40[5] = {
    CS_BEGIN,
    CS_MESSAGE(597),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript41[5] = {
    CS_BEGIN,
    CS_MESSAGE(598),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript42[5] = {
    CS_BEGIN,
    CS_MESSAGE(599),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript43[5] = {
    CS_BEGIN,
    CS_MESSAGE(600),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript44[5] = {
    CS_BEGIN,
    CS_MESSAGE(605),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript45[5] = {
    CS_BEGIN,
    CS_MESSAGE(607),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript46[5] = {
    CS_BEGIN,
    CS_MESSAGE(608),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript47[4] = {
    CS_BEGIN,
    CS_START_3F29C,
    CS_WAIT_3F29C,
    CS_END,
};

s32 challengeScript48[5] = {
    CS_BEGIN,
    CS_MESSAGE(609),
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript49[4] = {
    CS_BEGIN,
    CS_START_SHOP,
    CS_WAIT_SHOP,
    CS_END,
};

s32 challengeScript50[2] = {
    CS_BEGIN,
    CS_END,
};

s32 challengeScript51[4] = {
    CS_BEGIN,
    CS_MESSAGE_84,
    CS_WAIT_MESSAGE,
    CS_END,
};

s32 challengeScript52[4] = {
    CS_BEGIN,
    CS_START_3BD88,
    CS_WAIT_3BD88,
    CS_END,
};

s32 challengeScript53[4] = {
    CS_BEGIN,
    CS_START_3BD88_2,
    CS_WAIT_3BD88_2,
    CS_END,
};

s32 challengeScript54[4] = {
    CS_BEGIN,
    CS_START_SECRET_MAP,
    CS_WAIT_SECRET_MAP,
    CS_END,
};

s32 *challengeScriptTable[55] = {
    challengeScript0, challengeScript1, challengeScript2, challengeScript3,
    challengeScript4, challengeScript5, challengeScript6, challengeScript7,
    challengeScript8, challengeScript9, challengeScript10, challengeScript11,
    challengeScript12, challengeScript13, challengeScript14, challengeScript15,
    challengeScript16, challengeScript17, challengeScript18, challengeScript19,
    challengeScript20, challengeScript21, challengeScript22, challengeScript23,
    challengeScript24, challengeScript25, challengeScript26, challengeScript27,
    challengeScript28, challengeScript29, challengeScript30, challengeScript31,
    challengeScript32, challengeScript33, challengeScript34, challengeScript35,
    challengeScript36, challengeScript37, challengeScript38, challengeScript39,
    challengeScript40, challengeScript41, challengeScript42, challengeScript43,
    challengeScript44, challengeScript45, challengeScript46, challengeScript47,
    challengeScript48, challengeScript49, challengeScript50, challengeScript51,
    challengeScript52, challengeScript53, challengeScript54,
};

s32 *challengeScriptAltTable[] = {challengeScript1};
s32 challengeScriptBuffer[0x1000];

void menuMessage_closeWindowsTask(void);
void menuMessage_openWindowsTask(void);
void fn_2_6AF80(s32 index, u8 value);
s32 fn_2_6AFD4(s32 index);
extern u8 *lbl_2_bss_1A823C;

// Work area behind menuWork (the 0x190000 window).
#define WORK_BASE() ((u8 *)menuWork + 0x190000)
#define UI_1A8234() (largeMenuTable + 0x160000)
#define UI_1A8230() (smallMenuTable + 0x30000)

// Per-frame scene scratch: the linked parent is notified through its state;
// this node owns the signed timer, child completion flag and phase byte.
typedef struct MenuDrawItem {
    /* 0x00 */ u8 unk00[0x0C];
    /* 0x0C */ DrawingSceneStruct *node;
    /* 0x10 */ E(s16, BOOL) childDone;
    /* 0x12 */ u16 priority;
    /* 0x14 */ s16 timer;
    /* 0x16 */ s16 frame;
    /* 0x18 */ u8 unk18[0x28 - 0x18];
    /* 0x28 */ s8 state;
} MenuDrawItem;

#define SCRIPT() (menuWork->script)

static inline void advanceScript(s32 words) {
    SCRIPT() += words;
}

static inline void startScriptChild(MenuDrawItem *item, void (*callback)(void)) {
    MenuDrawItem *child = (MenuDrawItem *)insertSceneTask(callback, 2);
    child->state = 0;
    item->childDone = FALSE;
}

static inline void waitForScriptChild(MenuDrawItem *item) {
    if (item->childDone == TRUE) {
        advanceScript(1);
    }
}

static inline void startScriptDialogue(MenuDrawItem *item, s16 line, s32 words) {
    menuMessage_start(line);
    item->childDone = FALSE;
    advanceScript(words);
}

// .text:0x00042638 size:0xD0 mapped:0x806816CC
void challenge_backupOwnedItems(void) {
    s32 i;

    for (i = 0; i < (int)ARRAY_COUNT(menuWork->previousFlags); i++) {
        menuWork->previousFlags[i] = challengeState->_43C2[i];
    }
}

// .text:0x00042490 size:0x1A8 mapped:0x80681524
void challenge_listNewStarItems(void) {
    s32 i;
    s32 count;

    for (i = 0; i < (int)ARRAY_COUNT(menuWork->previousFlags); i++) {
        menuWork->newEntries[i] = 0;
    }
    count = 0;
    for (i = 0; i < (int)ARRAY_COUNT(menuWork->previousFlags); i++) {
        if (menuWork->previousFlags[i] == FALSE &&
            challengeState->_43C2[i] == TRUE && lbl_2_data_36EC[i] == TRUE) {
            menuWork->newEntries[count++] = i;
        }
    }
    menuWork->newEntryCount = count;
}

// .text:0x00042474 size:0x1C mapped:0x80681508
void fn_2_42474(void) {
    menuWork->_1976E4 = 0x78;
}

// .text:0x00042388 size:0xEC mapped:0x8068141C
void challengeScript_runTask(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        menuWork->_1976E4 = 0x78;
        item->state = 1;
        break;
    case 1:
        if (challengeScript_step() != FALSE) {
            item->state = 2;
        }
        break;
    case 2:
        item->node->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }

    if (menuWork->skip == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
    }
}

// .text:0x000422FC size:0x8C mapped:0x80681390
void challengeScript_load(s32 index) {
    menuWork->finished = FALSE;
    menuWork->delay = 0;
    menuWork->_197690 = 0;
    memcpy(challengeScriptBuffer, challengeScriptTable[index], sizeof(challengeScriptBuffer));
    SCRIPT() = challengeScriptBuffer;
}

// .text:0x00042270 size:0x8C mapped:0x80681304
void challengeScript_loadAlt(s32 index) {
    menuWork->finished = FALSE;
    menuWork->delay = 0;
    menuWork->_197690 = 0;
    memcpy(challengeScriptBuffer, challengeScriptAltTable[index], sizeof(challengeScriptBuffer));
    SCRIPT() = challengeScriptBuffer;
}

// .text:0x00040CB8 size:0x15B8 mapped:0x8067FD4C
s32 challengeScript_step(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;
    MenuDrawItem *child;
    s32 line;

    if (menuWork->delay != 0) {
        menuWork->delay--;
        return FALSE;
    }
    for (;;) {
        switch (*SCRIPT()) {
        case CS_OP_BEGIN:
            menuWork->finished = FALSE;
            advanceScript(1);
            continue;
        case CS_OP_END:
            menuWork->finished = TRUE;
            return TRUE;
        case CS_OP_WAIT:
            menuWork->delay = SCRIPT()[1];
            advanceScript(2);
            break;
        case CS_OP_MESSAGE:
            startScriptDialogue(item, SCRIPT()[1], 2);
            continue;
        case CS_OP_MESSAGE_27:
            if (challengeState->_44EF == 0) {
                E(int, CHALLENGE_CAPTAIN) opponent = challengeState->opponentCaptain;
                if (!(challengeState->_4423[0x4427 - 0x4423] & (1 << opponent))) {
                    line = opponent + challengeState->captain * 6 + 75;
                } else if (!(challengeState->_4423[0x4426 - 0x4423] & (1 << opponent))) {
                    line = opponent + challengeState->captain * 6 + 147;
                } else if ((s8)challengeState->_44F3[0x44FE - 0x44F3 + opponent] == 0) {
                    line = opponent + challengeState->captain * 6 + 3;
                } else {
                    line = opponent + challengeState->captain * 6 + 147;
                }
            } else if (challengeState->_44F0 == 0) {
                line = 556;
            } else {
                line = 557;
            }
            startScriptDialogue(item, line, 1);
            continue;
        case CS_OP_MESSAGE_28:
            if (challenge_isMapCaptainUnrecruited(challengeState->_16C2) == TRUE) {
                line = challengeState->opponentCaptain + challengeState->captain * 6 + 292;
            } else {
                line = challengeState->opponentCaptain + challengeState->captain * 6 + 328;
            }
            startScriptDialogue(item, line, 1);
            continue;
        case CS_OP_MESSAGE_72:
            if (challengeState->_44EF == 0) {
                line = challengeState->opponentCaptain + challengeState->captain * 6 + 400;
            } else {
                line = 562;
            }
            startScriptDialogue(item, line, 1);
            continue;
        case CS_OP_MESSAGE_29:
            if (challengeState->_44EF == 0) {
                line = challengeState->opponentCaptain + challengeState->captain * 6 + 364;
            } else {
                line = 561;
            }
            startScriptDialogue(item, line, 1);
            continue;
        case CS_OP_MESSAGE_30:
            if ((s8)challengeState->_44F3[0x4504 - 0x44F3] == 0) {
                line = challengeState->captain + challengeState->_4423[0x442C - 0x4423] * 6 + 436;
            } else {
                line = challengeState->captain + challengeState->_4423[0x442D - 0x4423] * 6 + 460;
            }
            startScriptDialogue(item, line, 1);
            continue;
        case CS_OP_MESSAGE_31:
            startScriptDialogue(item, (challengeState->captain + challengeState->_4423[0x442C - 0x4423] * 6 + 484), 1);
            continue;
        case CS_OP_MESSAGE_32:
            startScriptDialogue(item, (challengeState->captain + challengeState->_4423[0x442D - 0x4423] * 6 + 508), 1);
            continue;
        case CS_OP_MESSAGE_73:
            startScriptDialogue(item, (challengeState->captain + challengeState->_4423[0x442E - 0x4423] * 6 + 532), 1);
            continue;
        case CS_OP_WAIT_MESSAGE:
            waitForScriptChild(item);
            break;
        case CS_OP_07:
            menuWork->_19783D = 1;
            if (*(s16 *)(lbl_2_bss_1A823C + 0x30) == 4) {
                fn_2_72054(0, 0xC);
                challengeState->_16C0 = *(s16 *)&challengeState->_1607[0x16BE - 0x1607];
            } else {
                fn_2_6AF80(0, 1);
            }
            advanceScript(1);
            continue;
        case CS_OP_08:
            if (fn_2_6AFD4(0) == TRUE) {
                advanceScript(1);
            }
            break;
        case CS_OP_START_405B4:
            startScriptChild(item, fn_2_405B4);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_405B4:
            waitForScriptChild(item);
            break;
        case CS_OP_START_4041C:
            startScriptChild(item, fn_2_4041C);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_4041C:
            waitForScriptChild(item);
            break;
        case CS_OP_NOP:
            advanceScript(1);
            continue;
        case CS_OP_YIELD:
            advanceScript(1);
            break;
        case CS_OP_NOP_13:
            advanceScript(1);
            continue;
        case CS_OP_YIELD_14:
            advanceScript(1);
            break;
        case CS_OP_START_3FA14:
            if (*(s16 *)challengeState->_43BE < 999) {
                startScriptChild(item, fn_2_3FA14);
            } else {
                menuWork->counterDone = TRUE;
                item->childDone = TRUE;
            }
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3FA14:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3F66C:
            if (*(s16 *)challengeState->_43BE > 0) {
                startScriptChild(item, fn_2_3F66C);
            } else {
                menuWork->counterDone = TRUE;
                item->childDone = TRUE;
            }
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3F66C:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3F55C:
            startScriptChild(item, fn_2_3F55C);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3F55C:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3F44C:
            startScriptChild(item, fn_2_3F44C);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3F44C:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3FDE0:
            startScriptChild(item, fn_2_3FDE0);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3FDE0:
            waitForScriptChild(item);
            break;
        case CS_OP_19:
            fn_2_72054(1, 0xE);
            advanceScript(1);
            continue;
        case CS_OP_20:
            if (fn_2_6AFD4(1) == 1) {
                advanceScript(1);
            }
            break;
        case CS_OP_WAIT_COUNTER:
            if (menuWork->counterDone == TRUE) {
                menuWork->counterDone = FALSE;
                advanceScript(1);
            }
            break;
        case CS_OP_21:
            fn_2_72054(0, 2);
            advanceScript(1);
            continue;
        case CS_OP_22:
            if (fn_2_6AFD4(0) == TRUE) {
                advanceScript(1);
            }
            break;
        case CS_OP_OPEN_WINDOWS:
            startScriptChild(item, menuMessage_openWindowsTask);
            menuWork->savedOpcode = *SCRIPT();
            *SCRIPT() = CS_OP_WAIT_OPEN_WINDOWS;
            continue;
        case CS_OP_WAIT_OPEN_WINDOWS:
            if (item->childDone == TRUE) {
                *SCRIPT() = menuWork->savedOpcode;
                advanceScript(1);
            }
            break;
        case CS_OP_CLOSE_WINDOWS:
            menuWork->_197844 = 2;
            UI_1A8234()[0x2871] = 1;
            UI_1A8234()[0x2872] = 1;
            startScriptChild(item, menuMessage_closeWindowsTask);
            menuWork->savedOpcode = *SCRIPT();
            *SCRIPT() = CS_OP_WAIT_CLOSE_WINDOWS;
            continue;
        case CS_OP_WAIT_CLOSE_WINDOWS:
            if (item->childDone == TRUE) {
                *SCRIPT() = menuWork->savedOpcode;
                advanceScript(1);
            }
            break;
        case CS_OP_START_3F29C:
            startScriptChild(item, fn_2_3F29C);
            menuWork->savedOpcode = *SCRIPT();
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3F29C:
            if (item->childDone == TRUE) {
                *SCRIPT() = menuWork->savedOpcode;
                advanceScript(1);
            }
            break;
        case CS_OP_START_3EA44:
            startScriptChild(item, fn_2_3EA44);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3EA44:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3E7EC:
            startScriptChild(item, fn_2_3E7EC);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3E7EC:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3E918:
            startScriptChild(item, fn_2_3E918);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3E918:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3F188:
            startScriptChild(item, fn_2_3F188);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3F188:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3F004:
            startScriptChild(item, fn_2_3F004);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3F004:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3EEF0:
            startScriptChild(item, fn_2_3EEF0);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3EEF0:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3EDD8:
            startScriptChild(item, fn_2_3EDD8);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3EDD8:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3ECC0:
            startScriptChild(item, fn_2_3ECC0);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3ECC0:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3EBA8:
            startScriptChild(item, fn_2_3EBA8);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3EBA8:
            waitForScriptChild(item);
            break;
        case CS_OP_START_408BC:
            startScriptChild(item, fn_2_408BC);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_408BC:
            waitForScriptChild(item);
            break;
        case CS_OP_SHOW_TEXT_4:
            menuWork->_19774C = SCRIPT()[1];
            UI_1A8234()[0x264E] = 1;
            advanceScript(2);
            continue;
        case CS_OP_SHOW_TEXT_5:
            menuWork->_19774C = SCRIPT()[1];
            UI_1A8234()[0x264F] = 1;
            advanceScript(2);
            continue;
        case CS_OP_HIDE_TEXT_4:
            UI_1A8234()[0x2838] = 1;
            advanceScript(1);
            continue;
        case CS_OP_HIDE_TEXT_5:
            UI_1A8234()[0x2839] = 1;
            advanceScript(1);
            continue;
        case CS_OP_PLAY_ANIM:
            menuWork->_197859 = 0;
            menuWork->_197857 = SCRIPT()[1];
            UI_1A8234()[0x264B] = 1;
            item->childDone = FALSE;
            advanceScript(2);
            continue;
        case CS_OP_WAIT_ANIM:
            if (menuWork->_197859 == 1) {
                advanceScript(1);
            }
            break;
        case CS_OP_WAIT_ANIM_FRAME:
            if (menuWork->_19774E == SCRIPT()[1]) {
                advanceScript(2);
            }
            break;
        case CS_OP_SHOW_GROUP_3:
            UI_1A8234()[0x264D] = 1;
            item->childDone = FALSE;
            advanceScript(1);
            continue;
        case CS_OP_START_COIN_RESULTS:
            startScriptChild(item, challenge_showCoinResultsTask);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_COIN_RESULTS:
            waitForScriptChild(item);
            break;
        case CS_OP_74:
            fn_2_72054(0, 3);
            advanceScript(1);
            continue;
        case CS_OP_75:
            fn_2_72054(0, 3);
            advanceScript(1);
            continue;
        case CS_OP_76:
            fn_2_72054(0, 3);
            fn_2_72054(challengeState->opponentCaptain, 7);
            advanceScript(1);
            continue;
        case CS_OP_77:
            fn_2_72054(0, 3);
            advanceScript(1);
            continue;
        case CS_OP_START_MEET_OPPONENT:
            startScriptChild(item, challenge_meetMinigameOpponentTask);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_MEET_OPPONENT:
            waitForScriptChild(item);
            break;
        case CS_OP_START_PAN_TO_NEXT_AREA:
            startScriptChild(item, challenge_panToNextAreaTask);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_PAN_TO_NEXT_AREA:
            waitForScriptChild(item);
            break;
        case CS_OP_START_PAN_TO_PLAYER:
            startScriptChild(item, challenge_panToPlayerTask);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_PAN_TO_PLAYER:
            waitForScriptChild(item);
            break;
        case CS_OP_MESSAGE_84:
            startScriptDialogue(item,  (challengeState->captain + 0x23A), 1);
            continue;
        case CS_OP_START_3E38C:
            child = (MenuDrawItem *)insertSceneTask(fn_2_3E38C, 2);
            child->state = 0;
            child->frame = 0;
            item->childDone = FALSE;
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3E38C:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3E058:
            child = (MenuDrawItem *)insertSceneTask(fn_2_3E058, 2);
            child->state = 0;
            child->frame = 0;
            item->childDone = FALSE;
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3E058:
            waitForScriptChild(item);
            break;
        case CS_OP_START_NEW_SUPERSTARS:
            startScriptChild(item, challenge_showNewSuperstarsTask);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_NEW_SUPERSTARS:
            waitForScriptChild(item);
            break;
        case CS_OP_START_BUTTON_PAUSE:
            startScriptChild(item, challenge_waitForAOrBTask);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_BUTTON_PAUSE:
            waitForScriptChild(item);
            break;
        case CS_OP_START_SHOP:
            startScriptChild(item, challengeShop_task);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_SHOP:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3BD88:
            startScriptChild(item, fn_2_3BD88);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3BD88:
            waitForScriptChild(item);
            break;
        case CS_OP_START_3BD88_2:
            startScriptChild(item, fn_2_3BD88);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_3BD88_2:
            waitForScriptChild(item);
            break;
        case CS_OP_START_SECRET_MAP:
            startScriptChild(item, challenge_openSecretMapTask);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_SECRET_MAP:
            waitForScriptChild(item);
            break;
        case CS_OP_START_POST_GAME_GROWTH:
            startScriptChild(item, challenge_showPostGameGrowthTask);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_POST_GAME_GROWTH:
            waitForScriptChild(item);
            break;
        case CS_OP_CHECK_COIN_MISSIONS:
            challenge_checkCoinMissions();
            challenge_showMinigameAndCoinMissions();
            challenge_showMissionsByStarCount();
            advanceScript(1);
            continue;
        case CS_OP_START_USE_UP_ITEM:
            startScriptChild(item, challenge_useUpShopItemTask);
            advanceScript(1);
            continue;
        case CS_OP_WAIT_USE_UP_ITEM:
            waitForScriptChild(item);
            break;
        }
        return FALSE;
    }
}

// .text:0x00040B90 size:0x128 mapped:0x8067FC24
void challenge_unloadScreenTask(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        *(u8 *)(WORK_BASE() + 0x78F3) = 0;
        item->state = 1;
        break;
    case 1:
        hugeAnimStruct._307A = 0;
        fn_2_20218();
        *(u8 *)(UI_1A8234() + 0x2992) = 1;
        *(u8 *)(UI_1A8230() + 0x2A86) = 1;
        item->state = 2;
        break;
    case 2:
        item->state = 3;
        break;
    case 3:
        challenge_unloadScreenFiles();
        item->state = 4;
        break;
    case 4:
        menuNumber[0x26] = 1;
        item->state = 5;
        break;
    case 5:
        item->node->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }
}

// .text:0x00040A9C size:0xF4 mapped:0x8067FB30
void challenge_unloadEndingTask(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        *(u8 *)(WORK_BASE() + 0x78F3) = 0;
        item->state = 1;
        break;
    case 1:
        hugeAnimStruct._307A = 0;
        fn_2_20218();
        *(u8 *)(UI_1A8234() + 0x2992) = 1;
        *(u8 *)(UI_1A8230() + 0x2A86) = 1;
        item->state = 2;
        break;
    case 2:
        challenge_unloadEndingFiles();
        item->state = 3;
        break;
    case 3:
        item->node->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }
}

// .text:0x000409CC size:0xD0 mapped:0x8067FA60
void challenge_loadDialogueTextTask(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        screenTextArray.textBanks[TEXT_BANK_CHALLENGE] =
            (TextBank *)ARAMTransfer(challengeDialogueTextFileDescriptor, 0, 1, 0);
        item->state = 1;
        break;
    case 1:
        if ((s8)lbl_803C6CF8[0x715] == TRUE) {
            relocateTextBank(screenTextArray.textBanks[TEXT_BANK_CHALLENGE]);
            item->state = 2;
        }
        break;
    case 2:
        item->node->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }
}

// .text:0x000408BC size:0x110 mapped:0x8067F950
void fn_2_408BC(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        item->timer = 0x3C;
        *(u8 *)(WORK_BASE() + 0x782C) = 1;
        fn_2_72054(1, 0xD);
        playMenuSound(9);
        item->state = 1;
        break;
    case 1:
        if (item->timer-- == 0) {
            item->state = 2;
        }
        break;
    case 2:
        item->node->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }

    if (menuWork->skip == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
    }
}

// .text:0x0004078C size:0x130 mapped:0x8067F820
void challenge_waitForATask(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        menuWork->confirmed = FALSE;
        item->state = 1;
        break;
    case 1:
        if (g_PadInput[menuWork->activePort].trg & INPUT_BUTTON_A) {
            item->state = 2;
        }
        break;
    case 2:
        menuWork->confirmed = TRUE;
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }

    if (menuWork->skip == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
    }
}
