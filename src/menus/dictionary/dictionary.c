#define REP_HEADER_DATA_FN getRepHeaderData_menus_dictionary
#include "menus/dictionary/dictionary.h"
#include "menus/system/menu_work_buffer.h"
#include "menus/system/debug_menu_text.h"
#include "menus/system/menu_work.h"
#include "menus/records/text_579B4.h"
#include "menus/system/menu_tables.h"
#include "menus/challenge/challenge_map_models.h"
#include "main/file/dvdsys.h"
#include "main/ui/File_0x80035838.h"
#include "main/challenge/unlocks.h"
#include "header_rep_data.h"
#include "main/system/scene_task_list.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "menus/system/yd_step.h"
#include "menus/challenge/challenge_map_actors.h"
#include "menus/options/options_ui.h"
#include "game/challenge/challenge_state.h"
#include "Dolphin/vec.h"
#include "Dolphin/mtx.h"
#include "musyx/musyx.h"
#include "Dolphin/gx.h"
#include <string.h>
#include "HugeAnimStruct.h"
#include "menus/challenge/challenge_window_ui.h"
#include "main/ui/File_0x80034e20.h"
#include "main/sound/File_0x80021410.h"
#include "main/system/memory_stack.h"
#include "main/model/File_0x8001f228.h"
#include "menus/system/menu_screen.h"
#include "main/ui/scene_transition.h"
#include "main/file/assets.h"
#include "main/frontend/menu_header.h"

extern u8 lbl_803C6CF8[];
void relocateTextBank(void *bank);
void startAudioFileLoaderTask(u8 fileIndex, void* callback);
int pushDictionaryAudioGroup(void);

extern u8 *smallMenuTable;
extern u8 *largeMenuTable;
extern u8 *menuControlPtr;
extern u8 *superstarFlagsPtr;
extern ChallengeState *challengeState;
extern u8 *menuWork;
extern u8 menuNumber[0x28];
extern menuControlStruct *menuControlVariables;
extern u8 lbl_800EFBA4[0x10];
extern u8 menuHeaderScreens[0x5D0];
extern u8 lbl_8037169C[0x1C];

extern void setTextSkipPorts(int arg0, int arg1, int arg2, int arg3);
extern void menuCamera_setFollowSlot(s16 slot);
extern void menuCamera_setEyeFollowsSlot(u8 follows);
extern void menuCamera_snapToPreset(void);
extern void menuMusicTask(void);
extern void fn_2_71F60(void);
extern void fn_2_72054(s32 arg0, s32 arg1);
extern void initMenuHeaderScene(void);
extern void menuList_moveCursor(s16 *arg0, s16 *arg1, s16 arg2, int arg3, int arg4);
extern void stopMenuVoice2(void);
extern void changeScene(u8 request, u16 duration);
extern void fn_2_47FF8(void);
extern void fn_2_47CFC(void);
extern void restoreMenuHeapMarks(void);
extern void resetGameStadiumStateOnExit(void);
extern void freeMemoryBlock(void *arg0);
extern void fn_80035B50(int arg0);
extern void changeScreenVariables(u16 screen);

#define WA(off)  (largeMenuTable[(off)])
#define WAH(off) (*(s16 *)&largeMenuTable[(off)])
#define WB(off)  (menuWork[(off)])
#define WBH(off) (*(s16 *)&menuWork[(off)])

// Local prototypes and externs for symbols owned by other units.
void fn_80036134(void *scene, s32 a, s32 b, s32 c);
void load_Icon(void *scene, s32 handle, u32 part, u32 element, s32 frame);
s32 getUIPartColor(void *scene, s32 a, s32 b, s32 c);

DebugMenuText dictionaryDebugMenuText = {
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

// First string for each entry.
s16 dictionaryEntryFirstTextIDs[232] = {
    232, 234, 235, 236, 237, 239, 240, 241, 242, 243, 244, 245,
    248, 249, 255, 257, 259, 260, 261, 262, 263, 265, 266, 267,
    268, 269, 270, 273, 274, 275, 277, 278, 279, 281, 282, 283,
    284, 285, 286, 287, 288, 289, 290, 291, 292, 293, 294, 296,
    297, 298, 299, 300, 301, 302, 303, 304, 305, 307, 308, 309,
    310, 311, 312, 313, 315, 316, 317, 318, 319, 320, 322, 323,
    324, 325, 326, 327, 328, 329, 330, 331, 332, 333, 334, 336,
    345, 346, 348, 349, 350, 351, 352, 353, 354, 355, 356, 357,
    358, 359, 360, 361, 362, 363, 365, 366, 367, 368, 369, 370,
    371, 372, 373, 374, 376, 377, 379, 380, 381, 382, 383, 384,
    387, 389, 391, 392, 393, 394, 395, 396, 397, 399, 400, 401,
    402, 404, 405, 406, 407, 408, 409, 410, 411, 412, 413, 414,
    417, 420, 422, 423, 424, 425, 426, 428, 429, 430, 431, 432,
    433, 434, 435, 436, 437, 438, 440, 441, 442, 444, 446, 447,
    448, 450, 451, 452, 453, 455, 457, 461, 462, 463, 464, 466,
    467, 468, 469, 471, 474, 475, 476, 477, 478, 479, 480, 481,
    483, 485, 486, 488, 489, 490, 491, 493, 495, 496, 498, 503,
    504, 505, 506, 507, 508, 509, 510, 511, 512, 513, 514, 515,
    516, 517, 518, 519, 520, 521, 522, 523, 524, 525, 526, 527,
    528, 529, 530, 0,
};

// Number of pages per entry.
s16 dictionaryEntryPageCounts[232] = {
    2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 5, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 9, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1,
    2, 2, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2,
    2, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 2, 2, 1, 1,
    2, 1, 1, 1, 2, 2, 1, 1, 1, 1, 2, 1, 1, 1, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
};

// First entry in each category.
s16 dictionaryCategoryFirstEntries[12] = {
    0, 26, 52, 106, 140, 145, 193, 195, 196, 210, 213, 0,
};

char dictionaryCategoryLetters[12][2] = {
    "A", "K", "S", "T", "N", "H", "M", "Y", "R", "W", "D", "",
};

u32 recordsBookTexturesFileDescriptor[4] = {
    ASSET_TEX_RECORDS_BOOK,
};

u32 RecordsBookFiles[2][4] = {
    { ASSET_TEXT_RECORDS },
    { ASSET_PROP_CHALLENGE_MAP_TOADSWORTH },
};

UIRecordDescriptor dictionaryUIRecords[49] = {
    { 0, 19, { 0 }, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 291, { 0 }, 0xFFFFFFFF, 0, 20, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 0, 17, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 13, { 0 }, 0xFFFFFFFF, 0, 19, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 26, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 26, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 26, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 26, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 26, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 16, { 0 }, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 27, { 0 }, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 27, { 0 }, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 29, { 0x42, 0xC8, 0, 0, 0x42, 0x48, 0, 0 }, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 20, { 0 }, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 20, { 0 }, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 20, { 0 }, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 20, { 0 }, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 20, { 0 }, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 20, { 0 }, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 20, { 0 }, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 20, { 0 }, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 20, { 0 }, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 20, { 0 }, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 20, { 0 }, 0xFFFFFFFF, 0, 5, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 23, { 0 }, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 19, { 0 }, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 22, { 0 }, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 28, { 0 }, 0xFFFFFF00, 0, 6, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 25, { 0 }, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFF00, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 1, 14, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 1, 14, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 1, 15, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 1, 15, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 1, 15, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 1, 14, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 1, 14, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 1, 14, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 1, 14, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 1, 14, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 1, 14, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 10, { 0 }, 1, 0 },
    { 0, 6, { 0 }, 0xFFFFFFFF, 0, 7, 43, 10, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 0, 7, 43, 10, { 0 }, 1, 0 },
    { 0, 9, { 0 }, 0xFFFFFFFF, 0, 7, 45, 10, { 0 }, 1, 0 },
    { 0, 9, { 0 }, 0xFFFFFFFF, 0, 7, 45, 10, { 0 }, 1, 1 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};

MenuRowDef dictionaryRowLayout[43] = {
    { dictionary_hideLayoutRecord, 0, 0, 0, 27, 0, 0 },
    { dictionary_updateStaticRecord, 1, 0, 0, 1, 0, 0 },
    { fn_2_58328, 2, 0, 0, 2, 0, 0 },
    { fn_2_581E0, 3, 0, 0, 3, 0, 0 },
    { fn_2_58098, 4, 0, 3, 4, 0, 0 },
    { dictionary_updateListRowPanel, 5, 0, 3, 5, 0, 0 },
    { dictionary_updateListRowPanel, 6, 1, 3, 6, 0, 0 },
    { dictionary_updateListRowPanel, 7, 2, 3, 7, 0, 0 },
    { dictionary_updateListRowPanel, 8, 3, 3, 8, 0, 0 },
    { dictionary_updateListRowPanel, 9, 4, 3, 9, 0, 0 },
    { fn_2_57F50, 10, 0, 2, 10, 0, 0 },
    { dictionary_updateMultiPageMark, 11, 0, 3, 11, 0, 0 },
    { fn_2_5786C, 12, 0, 3, 12, 0, 0 },
    { fn_2_57724, 13, 1, 3, 13, 0, 0 },
    { dictionary_updateListCursor, 14, 0, 5, 14, 0, 0 },
    { dictionary_updateCategoryTab, 15, 0, 0, 15, 0, 0 },
    { dictionary_updateCategoryTab, 16, 1, 0, 16, 0, 0 },
    { dictionary_updateCategoryTab, 17, 2, 0, 17, 0, 0 },
    { dictionary_updateCategoryTab, 18, 3, 0, 18, 0, 0 },
    { dictionary_updateCategoryTab, 19, 4, 0, 19, 0, 0 },
    { dictionary_updateCategoryTab, 20, 5, 0, 20, 0, 0 },
    { dictionary_updateCategoryTab, 21, 6, 0, 21, 0, 0 },
    { dictionary_updateCategoryTab, 22, 7, 0, 22, 0, 0 },
    { dictionary_updateCategoryTab, 23, 8, 0, 23, 0, 0 },
    { dictionary_updateCategoryTab, 24, 9, 0, 24, 0, 0 },
    { dictionary_updateCategoryTab, 25, 10, 0, 25, 0, 0 },
    { dictionary_updateCategoryCursor, 26, 0, 4, 26, 0, 0 },
    { fn_2_56E8C, 27, 0, 2, 32, 6, 0 },
    { fn_2_56E8C, 28, 1, 2, 33, 7, 0 },
    { fn_2_56C34, 29, 0, 2, 34, 0, 0 },
    { fn_2_56C34, 30, 1, 2, 35, 1, 0 },
    { dictionary_updateEntryTitle, 31, 0, 3, 36, 2, 0 },
    { dictionary_updateListRow, 32, 0, 3, 37, 0, 0 },
    { dictionary_updateListRow, 33, 1, 3, 38, 1, 0 },
    { dictionary_updateListRow, 34, 2, 3, 39, 2, 0 },
    { dictionary_updateListRow, 35, 3, 3, 40, 3, 0 },
    { dictionary_updateListRow, 36, 4, 3, 41, 4, 0 },
    { dictionary_updateDescription, 37, 0, 3, 42, 8, 0 },
    { dictionary_updatePagePrompt, 38, 0, 6, 43, 0, 0 },
    { dictionary_updatePagePromptIcon, 39, 0, 6, 44, 0, 0 },
    { dictionary_updatePageCounter, 40, 0, 6, 45, 0, 0 },
    { dictionary_updatePageTotal, 41, 0, 6, 46, 0, 0 },
    { dictionary_updatePageNumber, 42, 0, 6, 47, 0, 0 },
};

enum {
    DICTIONARY_ENTRY_COUNT = ARRAY_COUNT(dictionaryEntryPageCounts) - 1,
    DICTIONARY_CATEGORY_COUNT = ARRAY_COUNT(dictionaryCategoryFirstEntries) - 1,
};

// Work area behind menuWork (the 0x190000 window).
#define WORK_BASE() (menuWork + 0x190000)
#define WORK_U8(off) (*(u8 *)(WORK_BASE() + (off)))
#define REC_S16(rec, off) (*(s16 *)((u8 *)(rec) + (off)))

static inline s16 workS16(s32 off) {
    return *(s16 *)(WORK_BASE() + off);
}

static inline s16 dictionaryPageCount(void) {
    return dictionaryEntryPageCounts[workS16(0x76FA) + workS16(0x76FE)];
}

static inline TextGraphicsObject *nodeOf(TextScene *scene, TextHandleRec *rec) {
    return graphicsRelatedArray[scene->firstHandle + rec->handle].object;
}

static inline void nodeShow(TextGraphicsObject *node) {
    node->flags |= UI_FLAG_VISIBLE;
}

static inline void nodeHide(TextGraphicsObject *node) {
    node->flags &= ~UI_FLAG_VISIBLE;
}

static inline u32 nodeFrame(TextGraphicsObject *node) {
    return ((UIRecord *)node)->frame;
}

static inline void nodeSetFrame(TextGraphicsObject *node, u32 value) {
    ((UIRecord *)node)->frame = value;
}

static inline u32 nodeRGBA(TextGraphicsObject *node) {
    return ((UIRecord *)node)->rgba;
}

static inline void nodeSetRGBA(TextGraphicsObject *node, u32 value) {
    ((UIRecord *)node)->rgba = value;
}

static inline void nodeSetPlayMode(TextGraphicsObject *node, u8 value) {
    ((UIRecord *)node)->playMode = value;
}

static inline void nodeSetRGB(TextGraphicsObject *node, u32 color) {
    nodeSetRGBA(node, (color & ~0xFF) | (nodeRGBA(node) & 0xFF));
}

// .text:0x0005786C size:0x148 mapped:0x80696900
void fn_2_5786C(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 0x26;
        break;
    case 8:
    case 0x24:
    case 0x25:
        break;
    }
}

// .text:0x00057724 size:0x148 mapped:0x806967B8
void fn_2_57724(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 0x26;
        break;
    case 8:
    case 0x24:
    case 0x25:
        break;
    }
}

// .text:0x0005754C size:0x1D8 mapped:0x806965E0
void dictionary_updateListCursor(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x26;
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        fn_80036134(scene, 0x1D, workS16(0x76FA), 0x0E);
        nodeSetFrame(nodeOf(scene, rec), 0);
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 0x25:
        fn_80036134(scene, 0x1D, workS16(0x76FA), 0x0E);
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 4:
        break;
    }
}

// .text:0x00057294 size:0x2B8 mapped:0x80696328
void dictionary_updateCategoryTab(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        fn_80036134(scene, 0x1B, rec->unkA, rec->unkA + 0xF);
        nodeSetFrame(nodeOf(scene, rec), 0);
        load_Icon(scene, rec->handle, 1, 0x15, rec->unkA);
        REC_S16(rec, 6) = rec->unkA;
        rec->state = 0x26;
        break;
    case 2:
        if (REC_S16(rec, 6)-- <= 0) {
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
            rec->state = 3;
        }
        break;
    case 3:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) >= 5) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 0x25;
        }
        break;
    case 0x25: {
        s32 selected = workS16(0x76F4);
        if (selected == rec->unkA) {
            if ((nodeFrame(nodeOf(scene, rec)) >> 16) >= 0xF) {
                nodeSetFrame(nodeOf(scene, rec), 0xF << 16);
            } else {
                nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
            }
        } else {
            if ((nodeFrame(nodeOf(scene, rec)) >> 16) <= 5) {
                nodeSetFrame(nodeOf(scene, rec), 5 << 16);
            } else {
                nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
            }
        }
        break;
    }
    case 5:
        nodeSetFrame(nodeOf(scene, rec), 0);
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 0x26;
        break;
    }
}

// .text:0x000570E4 size:0x1B0 mapped:0x80696178
void dictionary_updateCategoryCursor(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeSetFrame(nodeOf(scene, rec), 0);
        nodeShow(nodeOf(scene, rec));
        fn_80036134(scene, 0x1C, workS16(0x76F4), 0x1A);
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 0x25:
        fn_80036134(scene, 0x1C, workS16(0x76F4), 0x1A);
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    }
}

// .text:0x00056E8C size:0x258 mapped:0x80695F20
void fn_2_56E8C(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        REC_S16(rec, 0x12) = 0;
        REC_S16(rec, 0x14) = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, (u16)rec->unk10, TEXT_BANK_RECORDS,
                                                       0x215, 0);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), TEXT_BANK_RECORDS, rec->unkA + 0x215);
        nodeShow(nodeOf(scene, rec));
        rec->state = 3;
        break;
    case 3:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (0xFF - REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + 1;
        if (REC_S16(rec, 0x12) > 0xFF) {
            REC_S16(rec, 0x12) = 0xFF;
        }
        if (REC_S16(rec, 0x12) >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        rec->state = 0x25;
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 6;
        break;
    case 6:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (-REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) - 1;
        if (REC_S16(rec, 0x12) < 0) {
            REC_S16(rec, 0x12) = 0;
        }
        break;
    }

    screenTextArray.blocks[REC_S16(rec, 0x14)].justify = 1;
    nodeSetRGBA(nodeOf(scene, rec), (nodeRGBA(nodeOf(scene, rec)) & ~0xFF) | REC_S16(rec, 0x12));
}

// .text:0x00056C34 size:0x258 mapped:0x80695CC8
void fn_2_56C34(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        REC_S16(rec, 0x12) = 0;
        REC_S16(rec, 0x14) = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, (u16)rec->unk10, TEXT_BANK_RECORDS,
                                                       0x213, 0);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), TEXT_BANK_RECORDS, rec->unkA + 0x213);
        nodeShow(nodeOf(scene, rec));
        rec->state = 3;
        break;
    case 3:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (0xFF - REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + 1;
        if (REC_S16(rec, 0x12) > 0xFF) {
            REC_S16(rec, 0x12) = 0xFF;
        }
        if (REC_S16(rec, 0x12) >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        rec->state = 0x25;
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 6;
        break;
    case 6:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (-REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) - 1;
        if (REC_S16(rec, 0x12) < 0) {
            REC_S16(rec, 0x12) = 0;
        }
        break;
    }

    screenTextArray.blocks[REC_S16(rec, 0x14)].justify = 1;
    nodeSetRGBA(nodeOf(scene, rec), (nodeRGBA(nodeOf(scene, rec)) & ~0xFF) | REC_S16(rec, 0x12));
}

// .text:0x0005699C size:0x298 mapped:0x80695A30
void dictionary_updateEntryTitle(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    s16 stringIndex;

    if (result != -1) {
        rec->state = result;
    }
    stringIndex = (s16)(workS16(0x76FE) + workS16(0x76FA));
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        REC_S16(rec, 0x12) = 0;
        REC_S16(rec, 0x14) = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, (u16)rec->unk10, TEXT_BANK_RECORDS,
                                                       0, 0);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), TEXT_BANK_RECORDS, stringIndex);
        nodeShow(nodeOf(scene, rec));
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), TEXT_BANK_RECORDS, stringIndex);
        rec->state = 3;
        break;
    case 3:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (0xFF - REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + 1;
        if (REC_S16(rec, 0x12) > 0xFF) {
            REC_S16(rec, 0x12) = 0xFF;
        }
        if (REC_S16(rec, 0x12) >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), TEXT_BANK_RECORDS, stringIndex);
        rec->state = 0x25;
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 6;
        break;
    case 6:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (-REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) - 1;
        if (REC_S16(rec, 0x12) < 0) {
            REC_S16(rec, 0x12) = 0;
        }
        break;
    }

    screenTextArray.blocks[REC_S16(rec, 0x14)].justify = 1;
    nodeSetRGBA(nodeOf(scene, rec), (nodeRGBA(nodeOf(scene, rec)) & ~0xFF) | REC_S16(rec, 0x12));
}

// .text:0x00056688 size:0x314 mapped:0x8069571C
void dictionary_updateListRow(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    s16 stringIndex;
    s32 ret;
    u8 *work;

    if (result != -1) {
        rec->state = result;
    }
    work = WORK_BASE();
    stringIndex = (s16)((*(s16 *)(work + 0x76FE) + rec->unkA) % *(s16 *)(work + 0x772E));
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        REC_S16(rec, 0x12) = 0;
        REC_S16(rec, 0x14) = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, (u16)rec->unk10, TEXT_BANK_RECORDS,
                                                       0, 1);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), TEXT_BANK_RECORDS, stringIndex);
        nodeShow(nodeOf(scene, rec));
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), TEXT_BANK_RECORDS, stringIndex);
        rec->state = 3;
        break;
    case 3:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (0xFF - REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + 1;
        if (REC_S16(rec, 0x12) > 0xFF) {
            REC_S16(rec, 0x12) = 0xFF;
        }
        if (REC_S16(rec, 0x12) >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), TEXT_BANK_RECORDS, stringIndex);
        rec->state = 0x25;
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 6;
        break;
    case 6:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (-REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) - 1;
        if (REC_S16(rec, 0x12) < 0) {
            REC_S16(rec, 0x12) = 0;
        }
        break;
    }

    if (rec->unkA == workS16(0x76FA)) {
        ret = getUIPartColor(scene, 0x25, 0, 1);
    } else {
        ret = getUIPartColor(scene, 0x26, 0, 0);
    }
    nodeSetRGB(nodeOf(scene, rec), ret);
    screenTextArray.blocks[REC_S16(rec, 0x14)].justify = 0;
    nodeSetRGBA(nodeOf(scene, rec), (nodeRGBA(nodeOf(scene, rec)) & ~0xFF) | REC_S16(rec, 0x12));
}

// .text:0x000563C0 size:0x2C8 mapped:0x80695454
void dictionary_updateDescription(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    s16 stringIndex;

    if (result != -1) {
        rec->state = result;
    }
    stringIndex = (s16)((s8)WORK_U8(0x7822) + dictionaryEntryFirstTextIDs[workS16(0x76FE) + workS16(0x76FA)]);
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        REC_S16(rec, 0x12) = 0;
        REC_S16(rec, 0x14) = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, (u16)rec->unk10, TEXT_BANK_RECORDS,
                                               dictionaryEntryFirstTextIDs[0], 0);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), TEXT_BANK_RECORDS, stringIndex);
        nodeShow(nodeOf(scene, rec));
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), TEXT_BANK_RECORDS, stringIndex);
        rec->state = 3;
        break;
    case 3:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (0xFF - REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + 1;
        if (REC_S16(rec, 0x12) > 0xFF) {
            REC_S16(rec, 0x12) = 0xFF;
        }
        if (REC_S16(rec, 0x12) >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        text_setPtrToWhereCharsAreStored(REC_S16(rec, 0x14), TEXT_BANK_RECORDS, stringIndex);
        rec->state = 0x25;
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 6;
        break;
    case 6:
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) + (-REC_S16(rec, 0x12)) / 4;
        REC_S16(rec, 0x12) = REC_S16(rec, 0x12) - 1;
        if (REC_S16(rec, 0x12) < 0) {
            REC_S16(rec, 0x12) = 0;
        }
        break;

    }

    screenTextArray.blocks[REC_S16(rec, 0x14)].justify = 0;
    screenTextArray.blocks[REC_S16(rec, 0x14)].verticalAlign = 1;
    nodeSetRGBA(nodeOf(scene, rec), (nodeRGBA(nodeOf(scene, rec)) & ~0xFF) | REC_S16(rec, 0x12));
}

// .text:0x00056160 size:0x260 mapped:0x806951F4
void dictionary_updatePagePrompt(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 8:
        if (dictionaryPageCount() > 1) {
            nodeSetFrame(nodeOf(scene, rec), 0);
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        } else {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        }
        rec->state = 0x25;
        break;
    case 5:
        if (dictionaryPageCount() > 1) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
            rec->state = 6;
        } else {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}

// .text:0x00055FD8 size:0x188 mapped:0x8069506C
void dictionary_updatePagePromptIcon(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 8:
        if (dictionaryPageCount() > 1) {
            nodeShow(nodeOf(scene, rec));
        } else {
            nodeShow(nodeOf(scene, rec));
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_S16(rec, 6) = 10;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = REC_S16(rec, 6);

        REC_S16(rec, 6) = timer - 1;
        if (timer <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    }
    case 0x25:
        break;
    }
}

// .text:0x00055DD8 size:0x200 mapped:0x80694E6C
void dictionary_updatePageCounter(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 8:
    case 17:
        if (dictionaryPageCount() > 1) {
            nodeSetFrame(nodeOf(scene, rec), 0);
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        } else {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        }
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    case 0x25:
        break;
    }
}

// .text:0x00055C5C size:0x17C mapped:0x80694CF0
void dictionary_updatePageTotal(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 8:
    case 17: {
        s16 value = dictionaryPageCount();

        if (value > 1) {
            nodeShow(nodeOf(scene, rec));
            nodeSetFrame(nodeOf(scene, rec), (u32)((s32)(value - 1) << 16));
        }
        rec->state = 0x25;
        break;
    }
    case 5:
        REC_S16(rec, 6) = 10;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = REC_S16(rec, 6);

        REC_S16(rec, 6) = timer - 1;
        if (timer <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    }
    case 0x25:
        break;
    }
}

// .text:0x00055AD4 size:0x188 mapped:0x80694B68
void dictionary_updatePageNumber(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 8:
    case 17:
        if (dictionaryPageCount() > 1) {
            nodeShow(nodeOf(scene, rec));
            nodeSetFrame(nodeOf(scene, rec), (u32)((s32)(s8)WORK_U8(0x7822) << 16));
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_S16(rec, 6) = 10;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = REC_S16(rec, 6);

        REC_S16(rec, 6) = timer - 1;
        if (timer <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    }
    case 0x25:
        break;
    }
}

// .text:0x00055A40 size:0x94 mapped:0x80694AD4
void dictionary_close(void) {
    *(u8 *)(WORK_BASE() + 0x72BC) = 1;
    restoreMenuHeapMarks();
    resetGameStadiumStateOnExit();
    maybeLoadsGameSoundFiles();
    freeMemoryBlock(audioFileDescriptors.files[4]);
    fn_80035B50(10);
    if (screenTextArray.textBanks[TEXT_BANK_RECORDS] != NULL) {
        freeMemoryBlock(screenTextArray.textBanks[TEXT_BANK_RECORDS]);
        screenTextArray.textBanks[TEXT_BANK_RECORDS] = NULL;
    }
    *(u8 *)(menuControlPtr + 0x34) = 0;
}

// .text:0x0005597C size:0xC4 mapped:0x80694A10
s32 dictionary_getSelectedCategory(void) {
    s32 category;
    s32 sum = workS16(0x76FE) + workS16(0x76FA);

    if (sum < 0x1A) {
        category = 0;
    } else if (sum < 0x34) {
        category = 1;
    } else if (sum < 0x6A) {
        category = 2;
    } else if (sum < 0x8C) {
        category = 3;
    } else if (sum < 0x91) {
        category = 4;
    } else if (sum < 0xC1) {
        category = 5;
    } else if (sum < 0xC3) {
        category = 6;
    } else if (sum < 0xC4) {
        category = 7;
    } else if (sum < 0xD2) {
        category = 8;
    } else if (sum < 0xD5) {
        category = 9;
    } else {
        category = 10;
    }
    return category;
}

static inline void finishDictionaryFrame(void) {
    if (hugeAnimStruct._307A == 2) {
        if (challengeState->_44F2 != 4) {
            fn_2_68E68();
        }
        fn_2_47FF8();
        if (challengeState->_44F2 != 4) {
            fn_2_47CFC();
        }
    }
    GXSetZCompLoc(FALSE);
}

void dictionaryScreen(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    Static_MSSB_Data *st = &Static_Stats_Tables;
    MenuTableTask *task;
    const MenuRowDef *rows;
    u8 *dst;
    int i;
    s16 n;
    E(u16, INPUT_BUTTON) buttons;
    Vec v;

    menuWork = (u8 *)&menuWorkBuffer;
    challengeState = &g_Challenge;
    superstarFlagsPtr = superstarUnlocked;
    menuControlPtr = (u8 *)&g_MenuControl;
    largeMenuTable = (u8 *)&menuWorkBuffer;
    smallMenuTable = (u8 *)&menuWorkBuffer.small;

    if ((s32)g_PadInput[(s8)WORK_U8(MENU_WORK_ACTIVE_PORT)].repeatDelay == 0xC) {
        g_PadInput[(s8)WORK_U8(MENU_WORK_ACTIVE_PORT)].rep |= g_PadInput[(s8)WORK_U8(MENU_WORK_ACTIVE_PORT)].hold;
    }

    switch (menuControlVariables->currentState) {
    case 0:
        memset(&menuWorkBuffer, 0, sizeof(menuWorkBuffer));
        menuTables_reset();
        WB(0x197848) = 1;
        menuCamera_setPreset(0);
        menuCamera_setFollowSlot(-1);
        menuCamera_setEyeFollowsSlot(FALSE);
        menuCamera_snapToPreset();
        g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
        WORK_U8(MENU_WORK_ACTIVE_PORT) = st->playerNumberByPort[0];
        task = (MenuTableTask *)insertSceneTask(dictionary_loadTask, 2);
        task->phase = 0;
        item->state = 0;
        setTextSkipPorts(0, -1, -1, -1);
        menuControlVariables->currentState = 1;
        break;

    case 1:
        if (item->state == 1) {
            menuControlVariables->currentState = 2;
        }
        break;

    case 2:
        insertSceneTask(menuMusicTask, 2);
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        fn_2_6ACF4();
        insertSceneTask(fn_2_71F60, 2);
        v.x = v.y = v.z = 0.0f;
        fn_2_6AB3C(0, &v, 0.0f);
        fn_2_72054(0, 0);
        WA(0x162992) = 0;
        menuNumber[0] = MENU_HEADER_DICTIONARY;
        menuNumber[9] = menuNumber[8];
        menuNumber[8] = *(u16 *)&menuHeaderScreens[0x5C8];
        insertSceneTask(initMenuHeaderScene, 0);
        task = (MenuTableTask *)insertSceneTask(dictionary_updateUITask, 0);
        task->state = 0;
        task->_1E = 0;
        rows = dictionaryRowLayout;
        for (i = 0; i < (s32)ARRAY_COUNT(dictionaryRowLayout); i++) {
            dst = largeMenuTable + rows->group * 0x5100 + rows->slot * 0x18;
            *(DictionaryUpdate *)(dst + 0x00) = rows->func;
            *(s16 *)(dst + 0x08) = rows->slot;
            *(s16 *)(dst + 0x0A) = rows->row;
            *(s16 *)(dst + 0x0C) = rows->group;
            *(s16 *)(dst + 0x0E) = rows->handle;
            *(s16 *)(dst + 0x10) = rows->index;
            rows++;
        }
        WA(0x162604) = 1;
        WA(0x162605) = 1;
        WA(0x162606) = 1;
        WA(0x162607) = 1;
        WA(0x16260A) = 1;
        WBH(0x1976F6) = 0;
        WBH(0x1976F4) = 0;
        menuControlVariables->currentState = 3;
        break;

    case 3:
        if (lbl_8037169C[0x12] != 0) {
            WA(0x16264A) = 1;
            WA(0x16264B) = 1;
            WA(0x16264C) = 1;
            WAH(0x162600) = 0x10;
            menuControlVariables->currentState = 4;
        }
        break;

    case 4:
        if (WAH(0x162600)-- == 0) {
            WA(0x16264E) = 1;
            menuControlVariables->currentState = 5;
        }
        break;

    case 5:
        if (g_PadInput[(s8)WORK_U8(MENU_WORK_ACTIVE_PORT)].rep == PAD_BUTTON_LEFT) {
            WBH(0x1976F6) = WBH(0x1976F4);
            WBH(0x1976F4) = (WBH(0x1976F4) + DICTIONARY_CATEGORY_COUNT - 1) % DICTIONARY_CATEGORY_COUNT;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (g_PadInput[(s8)WORK_U8(MENU_WORK_ACTIVE_PORT)].rep == PAD_BUTTON_RIGHT) {
            WBH(0x1976F6) = WBH(0x1976F4);
            WBH(0x1976F4) = (WBH(0x1976F4) + 1) % DICTIONARY_CATEGORY_COUNT;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        buttons = g_PadInput[(s8)WORK_U8(MENU_WORK_ACTIVE_PORT)].trg;
        if (buttons & PAD_BUTTON_A) {
            menuControlVariables->currentState = 6;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (buttons & PAD_BUTTON_B) {
            menuControlVariables->currentState = 8;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 6:
        WA(0x162835) = 1;
        WA(0x162836) = 1;
        menuControlVariables->currentState = 7;
        WAH(0x162600) = 0x10;
        break;

    case 7:
        if (WAH(0x162600)-- == 0) {
            menuControlVariables->currentState = 9;
        }
        break;

    case 8:
        WAH(0x162600) = 0x14;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WA(0x162836) = 1;
        WA(0x162838) = 1;
        menuNumber[5] = 1;
        menuControlVariables->currentState = 0x10;
        break;

    case 9:
        fn_2_72054(0, 0x11);
        WBH(0x19772E) = DICTIONARY_ENTRY_COUNT;
        WBH(0x1976FE) = WBH(0x197700) = dictionaryCategoryFirstEntries[WBH(0x1976F4)];
        WBH(0x1976FC) = 0;
        WBH(0x1976FA) = 0;
        WB(0x197822) = 0;
        WA(0x16264B) = 1;
        WA(0x16264D) = 1;
        WA(0x162650) = 1;
        WAH(0x162600) = 0x10;
        menuControlVariables->currentState = 0xA;
        break;

    case 10:
        if (WAH(0x162600)-- == 0) {
            WA(0x16264F) = 1;
            menuControlVariables->currentState = 0xC;
        }
        break;

    case 12:
        if (g_PadInput[(s8)WORK_U8(MENU_WORK_ACTIVE_PORT)].rep == PAD_BUTTON_LEFT) {
            WBH(0x1976F6) = WBH(0x1976F4);
            WBH(0x1976F4) = (WBH(0x1976F4) + DICTIONARY_CATEGORY_COUNT - 1) % DICTIONARY_CATEGORY_COUNT;
            WBH(0x197700) = WBH(0x1976FE);
            WBH(0x1976FC) = WBH(0x1976FA);
            WBH(0x1976FE) = dictionaryCategoryFirstEntries[WBH(0x1976F4)];
            WBH(0x1976FA) = 0;
            WB(0x197822) = 0;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            WA(0x1626DC) = 1;
            menuControlVariables->currentState = 0xF;
        } else if (g_PadInput[(s8)WORK_U8(MENU_WORK_ACTIVE_PORT)].rep == PAD_BUTTON_RIGHT) {
            WBH(0x1976F6) = WBH(0x1976F4);
            WBH(0x1976F4) = (WBH(0x1976F4) + 1) % DICTIONARY_CATEGORY_COUNT;
            WBH(0x197700) = WBH(0x1976FE);
            WBH(0x1976FC) = WBH(0x1976FA);
            WBH(0x1976FE) = dictionaryCategoryFirstEntries[WBH(0x1976F4)];
            WBH(0x1976FA) = 0;
            WB(0x197822) = 0;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            WA(0x1626DC) = 1;
            menuControlVariables->currentState = 0xF;
        } else if (g_PadInput[(s8)WORK_U8(MENU_WORK_ACTIVE_PORT)].rep == PAD_BUTTON_UP || g_PadInput[(s8)WORK_U8(MENU_WORK_ACTIVE_PORT)].rep == PAD_BUTTON_DOWN) {
            WBH(0x197700) = WBH(0x1976FE);
            WBH(0x1976FC) = WBH(0x1976FA);
            menuList_moveCursor(&WBH(0x1976FA), &WBH(0x1976FE), WBH(0x19772E), 5, 9);
            WBH(0x1976F4) = dictionary_getSelectedCategory();
            WB(0x197822) = 0;
            WA(0x1626DC) = 1;
            menuControlVariables->currentState = 0xF;
        } else {
            buttons = g_PadInput[(s8)WORK_U8(MENU_WORK_ACTIVE_PORT)].trg;
            if ((buttons & PAD_BUTTON_A) && (n = dictionaryEntryPageCounts[WBH(0x1976FA) + WBH(0x1976FE)]) >= 2) {
                WB(0x197822) = ((s8)WB(0x197822) + 1) % n;
                sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                WA(0x1627AE) = 1;
            } else if (buttons & PAD_BUTTON_B) {
                menuControlVariables->currentState = 0xD;
                sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            }
        }
        break;

    case 13:
        WA(0x162835) = 1;
        WA(0x162837) = 1;
        WA(0x162839) = 1;
        WA(0x16283A) = 1;
        fn_2_72054(0, 0x12);
        WAH(0x162600) = 0x10;
        menuControlVariables->currentState = 0xE;
        break;

    case 14:
        if (WAH(0x162600)-- == 0) {
            WA(0x16264B) = 1;
            WA(0x16264C) = 1;
            WAH(0x162600) = 0x10;
            menuControlVariables->currentState = 4;
        }
        break;

    case 15:
        menuControlVariables->currentState = 0xC;
        break;

    case 16:
        if (WAH(0x162600)-- == 0) {
            stopMenuVoice2();
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            menuControlVariables->currentState = 0x11;
        }
        break;

    case 17:
        if (lbl_8037169C[0x13] != 0) {
            hugeAnimStruct._307A = 0;
            WA(0x162992) = 1;
            smallMenuTable[0x32A86] = 1;
            menuControlVariables->currentState = 0x12;
        }
        break;

    case 18:
        WB(0x1972BC) = 1;
        restoreMenuHeapMarks();
        resetGameStadiumStateOnExit();
        maybeLoadsGameSoundFiles();
        freeMemoryBlock(audioFileDescriptors.files[4]);
        fn_80035B50(10);
        if (screenTextArray.textBanks[TEXT_BANK_RECORDS] != NULL) {
            freeMemoryBlock(screenTextArray.textBanks[TEXT_BANK_RECORDS]);
            screenTextArray.textBanks[TEXT_BANK_RECORDS] = NULL;
        }
        menuControlPtr[0x34] = 0;
        changeScreenVariables(MENU_SCREEN_MAIN_MENU);
        break;

    case 19:
        task = (MenuTableTask *)insertSceneTask(dictionary_debugMenuTask, 2);
        task->phase = 0;
        item->state = 0;
        menuControlVariables->currentState = 0x14;
        break;

    case 20:
        if (item->state == 1) {
            menuControlVariables->currentState = 0xC;
        }
        break;
    }

    finishDictionaryFrame();
}

// .text:0x00054BAC size:0x4 mapped:0x80693C40
void fn_2_54BAC(void) {
    return;
}

// .text:0x00054B38 size:0x74 mapped:0x80693BCC
void dictionary_drawModels(void) {
    finishDictionaryFrame();
}

// .text:0x000549B4 size:0x184 mapped:0x80693A48
void dictionary_loadTask(void) {
    MenuTableTask *item = (MenuTableTask *)currentDrawingItem;

    switch (item->phase) {
    case 0:
        screenTextArray.textBanks[TEXT_BANK_RECORDS] = ARAMTransfer(RecordsBookFiles, 0, 1, 0);
        item->phase = 1;
        break;
    case 1:
        if ((s8)lbl_803C6CF8[0x715] == TRUE) {
            relocateTextBank(screenTextArray.textBanks[TEXT_BANK_RECORDS]);
            item->phase = 2;
        }
        break;
    case 2:
        if (diskReadRelated(recordsBookTexturesFileDescriptor, 0xA) != 0) {
            item->phase = 3;
        }
        break;
    case 3:
        item->childState = 0;
        startAudioFileLoaderTask(4, (void*)pushDictionaryAudioGroup);
        item->phase = 4;
        break;
    case 4:
        if (item->childState != 0) {
            item->childState = 0;
            item->phase = 5;
        }
        break;
    case 5: {
        MenuTableTask *inserted;

        WBH(0x197746) = 1;
        inserted = (MenuTableTask *)insertSceneTask(fn_2_8E8A4, 2);
        inserted->phase = 0;
        inserted->_16 = 0xC;
        item->childState = 0;
        item->phase = 6;
        break;
    }
    case 6:
        if (item->childState == 1) {
            item->parent->state = 1;
            removeCurrentDrawingItem();
            item->phase = 0;
        }
        break;
    }
}
