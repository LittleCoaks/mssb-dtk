#include "menus/challenge/challenge_save_select_ui.h"
#include "main/challenge/unlocks.h"
#include "menus/system/debug_menu_text.h"
#include "game/match_setup/match_loading.h"
#include "menus/records/records_trophy_scene.h"
#include "main/system/scene_task_list.h"
#include "main/ui/spani_default.h"
#include "main/ui/ui_records.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "C3/geoPalette/geoPalette.h"
#include "C3/actor/act.h"
#include "main/graphics/texture_header.h"
#include "main/text/text.h"
#include "main/team_management/orderchange.h"
#include "main/ui/scene_transition.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "main/file/assets.h"
#include "menus/challenge/challenge_save_select.h"
#include "menus/challenge/challenge_tables.h"
#include "menus/character_select/css_work.h"
#include "main/mcard/save.h"
#include "menus/system/menu_work_buffer.h"
#include "menus/challenge/challenge_map_models.h"
#include "menus/system/menu_tables.h"
#include "menus/character_select/menu_cursors.h"

#define REP_HEADER_DATA_FN getRepHeaderData_menus_challenge_map_hud
#include "header_rep_data.h"

u8 lbl_2_bss_34009C[0xA4];
// Nothing in the shipped game reads this 0x400-byte buffer. It is this unit's
// first common (emitted last-defined first), so mwld gives it a 0x4A4 slot:
// 0x400 plus lbl_2_bss_34009C's 0xA4, which lands right after it.
u8 lbl_2_bss_33FBF8[0x400];

DebugMenuText debugMenuText_saveSelectUI = {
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

u8 lbl_2_data_2ECBC[0x28] = {
    2, 5, 4, 3, 8, 3, 4, 5, 2, 6,
    0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
    4, 3, 1, 2, 5, 1, 2, 4, 6, 8,
    7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
};

static UIRecordDescriptor saveSelectFileRecords[70] = {
    { 0, 14, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 20, UI_NO_PARENT, 8, 0.0f, 0, 1, 0 },
    { 0, 15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 19, 0, 8, 0.0f, 0, 1, 2 },
    { 0, 15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 19, 0, 8, 0.0f, 0, 1, 1 },
    { 0, 15, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 19, 0, 8, 0.0f, 0, 1, 0 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 0, 8, 0.0f, 0, 1, 2 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 0, 8, 0.0f, 0, 1, 1 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 0, 8, 0.0f, 0, 1, 0 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 8, 0, 8, 0.0f, 0, 1, 2 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 8, 0, 8, 0.0f, 0, 1, 1 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 8, 0, 8, 0.0f, 0, 1, 0 },
    { 0, 11, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 20, UI_NO_PARENT, 8, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 8, 10, 8, 0.0f, 0, 1, 5 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 8, 10, 8, 0.0f, 0, 1, 4 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 8, 10, 8, 0.0f, 0, 1, 3 },
    { 0, 10, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 8, 0.0f, 0, 1, 2 },
    { 0, 10, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 8, 0.0f, 0, 1, 3 },
    { 0, 10, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 8, 0.0f, 0, 1, 4 },
    { 0, 10, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 8, 0.0f, 0, 1, 2 },
    { 0, 10, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 8, 0.0f, 0, 1, 3 },
    { 0, 10, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 8, 0.0f, 0, 1, 4 },
    { 0, 10, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 8, 0.0f, 0, 1, 2 },
    { 0, 10, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 8, 0.0f, 0, 1, 3 },
    { 0, 10, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 8, 0.0f, 0, 1, 4 },
    { 0, 22, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 8, 0.0f, 0, 1, 1 },
    { 0, 22, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 8, 0.0f, 0, 1, 1 },
    { 0, 22, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 8, 0.0f, 0, 1, 1 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 23, 1, 0.0f, 0, 1, 0 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 23, 1, 0.0f, 0, 1, 1 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 23, 1, 0.0f, 0, 1, 2 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 23, 1, 0.0f, 0, 1, 3 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 23, 1, 0.0f, 0, 1, 4 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 23, 1, 0.0f, 0, 1, 5 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 23, 1, 0.0f, 0, 1, 6 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 23, 1, 0.0f, 0, 1, 7 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 24, 1, 0.0f, 0, 1, 0 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 24, 1, 0.0f, 0, 1, 1 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 24, 1, 0.0f, 0, 1, 2 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 24, 1, 0.0f, 0, 1, 3 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 24, 1, 0.0f, 0, 1, 4 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 24, 1, 0.0f, 0, 1, 5 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 24, 1, 0.0f, 0, 1, 6 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 24, 1, 0.0f, 0, 1, 7 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 25, 1, 0.0f, 0, 1, 0 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 25, 1, 0.0f, 0, 1, 1 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 25, 1, 0.0f, 0, 1, 2 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 25, 1, 0.0f, 0, 1, 3 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 25, 1, 0.0f, 0, 1, 4 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 25, 1, 0.0f, 0, 1, 5 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 25, 1, 0.0f, 0, 1, 6 },
    { 0, 131, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 25, 1, 0.0f, 0, 1, 7 },
    { 0, 23, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 8, 0.0f, 0, 1, 5 },
    { 0, 23, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 8, 0.0f, 0, 1, 5 },
    { 0, 23, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 8, 0.0f, 0, 1, 5 },
    { 0, 25, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 1, 8, 0.0f, 0, 1, 6 },
    { 0, 25, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 8, 0.0f, 0, 1, 6 },
    { 0, 25, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 3, 8, 0.0f, 0, 1, 6 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 1, 8, 0.0f, 0, 1, 7 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 8, 0.0f, 0, 1, 7 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 3, 8, 0.0f, 0, 1, 7 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 2, 7, 1, 8, 0.0f, 0, 1, 8 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 2, 7, 2, 8, 0.0f, 0, 1, 8 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 2, 7, 3, 8, 0.0f, 0, 1, 8 },
    { 0, 2, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 20, UI_NO_PARENT, 8, 0.0f, 0, 1, 0 },
    { 0, 3, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 62, 8, 0.0f, 0, 1, 2 },
    { 0, 3, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 62, 8, 0.0f, 0, 1, 1 },
    { 0, 3, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 62, 8, 0.0f, 0, 1, 0 },
    { 0, 0, { 0.0f, 0.0f }, 0xFFFFFFFF, 2, 7, 1, 8, 0.0f, 0, 1, 0 },
    { 0, 0, { 0.0f, 0.0f }, 0xFFFFFFFF, 2, 7, 2, 8, 0.0f, 0, 1, 0 },
    { 0, 0, { 0.0f, 0.0f }, 0xFFFFFFFF, 2, 7, 3, 8, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};

static UIRecordDescriptor saveSelectMenuRecords5[9] = {
    { 0, US_JP(209, 207), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(216, 214), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 192, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(206, 205), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 5 },
    { 0, US_JP(206, 205), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 4 },
    { 0, US_JP(206, 205), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 3 },
    { 0, US_JP(206, 205), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 2 },
    { 0, US_JP(206, 205), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 1 },
    { UI_DESC_END },
};

static UIRecordDescriptor saveSelectMenuRecords4[8] = {
    { 0, US_JP(209, 207), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(215, 213), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 192, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(206, 205), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 4 },
    { 0, US_JP(206, 205), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 3 },
    { 0, US_JP(206, 205), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 2 },
    { 0, US_JP(206, 205), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 1 },
    { UI_DESC_END },
};

static UIRecordDescriptor saveSelectMenuRecords2[6] = {
    { 0, US_JP(209, 207), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(214, 212), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 191, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(206, 205), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 2 },
    { 0, US_JP(206, 205), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 1 },
    { UI_DESC_END },
};

char fileOptionNames_saveSelectUI[NUM_FILE_OPTIONS][0x20] = {
    "FIRST", "CONTINUE", "STRONG FIRST", "COPY", "DELETE", "CANCEL"
};

MatchFileDescriptor ChallengeMapSceneFiles[2] = {
    { ASSET_TEX_CHALLENGE_MODE_MAP_AND_SPEECH_BUBBLES },
    { ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS },
};

E(u8, CHAR_ID) saveSelectCaptainCharIDs[CHALLENGE_CAPTAIN_COUNT] = {
    CHAR_ID_MARIO, CHAR_ID_PEACH, CHAR_ID_WARIO, CHAR_ID_DK, CHAR_ID_YOSHI, CHAR_ID_BOWSER
};

typedef struct ModelSlot {
    /* 0x0 */ void *layout;
    /* 0x4 */ void *geo;
    /* 0x8 */ void *tex;
} ModelSlot;

static inline BOOL isEqual(s32 a, s32 b) {
    return a == b ? TRUE : FALSE;
}

#define sceneRecord(node, base, slot) \
    ((UIRecord *)graphicsRelatedArray[((MenuScene *)(node))->firstHandle + (base) + (slot)].object)
#define digitRecord(node, slot, digit) \
    ((UIRecord *)graphicsRelatedArray[((MenuScene *)(node))->firstHandle + 14 + (slot) * 3 + (digit)].object)
#define playerRecord(node, slot, player) \
    ((UIRecord *)graphicsRelatedArray[((MenuScene *)(node))->firstHandle + 26 + (slot) * 8 + (player)].object)

static inline BOOL isAnimDone(DrawingSceneStruct *node, s32 index, s32 value) {
    return stopUIRecordAtFrame((MenuScene *)node, index, value) ? TRUE : FALSE;
}

void fn_2_8ACDC(void) {
    return;
}

void fn_2_8ACB0(s32 slot, s32 flag) {
    MenuActorEntry *rec;

    // BUG: the test is inverted. It returns when the table exists and indexes from NULL when not.
    if ((*(MenuActorEntry**)&hugeAnimStructPtr->actorEntries) != NULL) {
        return;
    }
    rec = &(*(MenuActorEntry**)&hugeAnimStructPtr->actorEntries)[slot];
    if (rec == NULL) {
        return;
    }
    rec->unk26 = flag;
}

void mapObject_setVisible(s32 slot, s32 flag) {
    if ((*(MenuActorEntry**)&hugeAnimStructPtr->actorEntries) == NULL) {
        return;
    }
    mapObjectAnimsPtr->visible[slot] = flag;
}

static inline void setupScene(DrawingSceneStruct *node) {
    addGraphicsElementToScene(node, saveSelectFileRecords);
    saveSelect_setFileRecords(node);
}

void saveSelect_initFileScene(void) {
    setupScene(currentDrawingItem);
    if (Static_Stats_Tables.saveSelectMode == SAVE_SELECT_MODE_SAVE) {
        menuCursors.challengeSaveFile = superstarUnlocked[UNLOCK_CHALLENGE_FILE];
    }
    currentDrawingItem->func = saveSelect_updateFileScene;
}

void saveSelect_updateFileScene(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    s32 done;
    s32 total;
    s32 i;

    switch (saveSelectWork.anim) {
    case SAVE_SELECT_ANIM_OPEN:
        saveSelect_animateOpen(node);
        break;
    case SAVE_SELECT_ANIM_CLOSE:
        saveSelect_animateClose(node);
        break;
    case SAVE_SELECT_ANIM_SAVED:
        saveSelect_animateSaved(node);
        break;
    case SAVE_SELECT_ANIM_CURSOR:
        saveSelect_animateCursor(node);
        break;
    case SAVE_SELECT_ANIM_COPY_START:
        saveSelect_animateCopyStart(node);
        break;
    case SAVE_SELECT_ANIM_COPY_CANCEL:
        saveSelect_animateCopyCancel(node);
        break;
    case SAVE_SELECT_ANIM_COPIED:
        saveSelect_animateCopied(node);
        break;
    case SAVE_SELECT_ANIM_DELETED:
        if (isEqual(saveSelectWork.animStarted, 0)) {
            saveSelect_setFileRecords(node);
            saveSelectWork.animStarted = TRUE;
            saveSelectWork.animRunning = TRUE;
        }
        if (isEqual(saveSelectWork.animRunning, 1)) {
            done = 0;
            total = 0;
            for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
                if (g_SaveMirror.challengeSlotUsed[i] != 0) {
                    if (g_SaveMirror.challenge[i].currentShopItem != CHALLENGE_SHOP_ITEM_NONE) {
                        total++;
                        done += isAnimDone(node, i + 50, 10);
                    } else if (g_SaveMirror.challenge[i].fileCleared == 0) {
                        total++;
                        done += isAnimDone(node, i + 53, 14);
                    }
                }
            }
            if (done == total) {
                saveSelectWork.anim = SAVE_SELECT_ANIM_NONE;
                saveSelectWork.animStarted = FALSE;
                saveSelectWork.animRunning = FALSE;
            }
        }
        break;
    }
    for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
        if (menuCursors.challengeSaveFile == i) {
            sceneRecord(node, 63, i)->flags |= UI_FLAG_VISIBLE;
        } else {
            sceneRecord(node, 63, i)->flags &= ~UI_FLAG_VISIBLE;
        }
    }
    if (saveSelectWork.closeScene != 0) {
        saveSelectWork.closeScene = FALSE;
        saveSelectWork.anim = SAVE_SELECT_ANIM_NONE;
        saveSelectWork.animStarted = FALSE;
        saveSelectWork.animRunning = FALSE;
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
        menuNumber.challengeDifficulty = 0;
    }
}

void saveSelect_setFileRecords(DrawingSceneStruct *node) {
    s32 unused[3];
    s32 i;
    s32 k;
    s32 n;
    s32 captainPortrait;

    memset(unused, 0, 3);
    for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
        if (g_SaveMirror.challengeSlotUsed[i] != 0) {
            sceneRecord(node, 4, i)->elementIndex = 17;
            overrideUIPartTexture(node, i + 56, 1, 5, i);
            if (g_SaveMirror.challenge[i].fileCleared != 0 && g_SaveMirror.challenge[i].inProgress == 0) {
                sceneRecord(node, 59, i)->flags |= UI_FLAG_VISIBLE;
                overrideUIPartTexture(node, i + 59, 1, 4, g_SaveMirror.challenge[i].clearedDifficulty);
                sceneRecord(node, 59, i)->frame = 0;
                sceneRecord(node, 59, i)->playMode = UI_PLAY_FORWARD;
                overrideUIPartTexture(node, i + 4, 1, 6, g_SaveMirror.challenge[i].clearedDifficulty);
                sceneRecord(node, 11, i)->flags &= ~UI_FLAG_VISIBLE;
                sceneRecord(node, 23, i)->flags &= ~UI_FLAG_VISIBLE;
                sceneRecord(node, 50, i)->flags &= ~UI_FLAG_VISIBLE;
                sceneRecord(node, 53, i)->flags &= ~UI_FLAG_VISIBLE;
            } else {
                sceneRecord(node, 59, i)->flags &= ~UI_FLAG_VISIBLE;
                sceneRecord(node, 11, i)->flags |= UI_FLAG_VISIBLE;
                sceneRecord(node, 23, i)->flags |= UI_FLAG_VISIBLE;
                sceneRecord(node, 56, i)->flags |= UI_FLAG_VISIBLE;
                sceneRecord(node, 50, i)->flags |= UI_FLAG_VISIBLE;
                sceneRecord(node, 53, i)->flags |= UI_FLAG_VISIBLE;
                sceneRecord(node, 14, i * 3)->flags |= UI_FLAG_VISIBLE;
                sceneRecord(node, 15, i * 3)->flags |= UI_FLAG_VISIBLE;
                sceneRecord(node, 16, i * 3)->flags |= UI_FLAG_VISIBLE;
                for (k = 0; k < CHALLENGE_CAPTAIN_COUNT; k++) {
                    if (saveSelectCaptainCharIDs[k] == g_SaveMirror.challenge[i].captainCharID) {
                        captainPortrait = k;
                    }
                }
                sceneRecord(node, 11, i)->frame = 0;
                overrideUIPartTexture(node, i + 11, 1, 84, captainPortrait);
                sceneRecord(node, 11, i)->rgba = (sceneRecord(node, 11, i)->rgba & ~0xFF) | 0xFF;
                sceneRecord(node, 11, i)->playMode = UI_PLAY_FORWARD;
                if (g_SaveMirror.challenge[i].currentShopItem != CHALLENGE_SHOP_ITEM_NONE) {
                    sceneRecord(node, 50, i)->flags |= UI_FLAG_VISIBLE;
                    sceneRecord(node, 50, i)->frame = 0;
                    overrideUIPartTexture(node, i + 50, 4, 100, g_SaveMirror.challenge[i].currentShopItem);
                    sceneRecord(node, 50, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 53, i)->flags &= ~UI_FLAG_VISIBLE;
                    sceneRecord(node, 53, i)->playMode = UI_PLAY_STOP;
                } else {
                    sceneRecord(node, 53, i)->flags |= UI_FLAG_VISIBLE;
                    sceneRecord(node, 53, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 50, i)->flags &= ~UI_FLAG_VISIBLE;
                }
                overrideUIPartTexture(node, i + 4, 1, 6, g_SaveMirror.challenge[i].difficulty);
                for (k = 0, n = 0; k < PLAYERS_PER_TEAM; k++) {
                    if (g_SaveMirror.challenge[i].savedLineup[k].charID != g_SaveMirror.challenge[i].captainCharID) {
                        playerRecord(node, i, n)->frame = g_SaveMirror.challenge[i].savedLineup[k].charID << 16;
                        n++;
                    }
                }
            }
        } else {
            sceneRecord(node, 4, i)->elementIndex = 1;
            sceneRecord(node, 4, i)->frame = 0;
            sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
            overrideUIPartTexture(node, i + 4, 1, 6, 4);
            sceneRecord(node, 11, i)->flags &= ~UI_FLAG_VISIBLE;
            sceneRecord(node, 23, i)->flags &= ~UI_FLAG_VISIBLE;
            sceneRecord(node, 56, i)->flags &= ~UI_FLAG_VISIBLE;
            sceneRecord(node, 50, i)->flags &= ~UI_FLAG_VISIBLE;
            sceneRecord(node, 53, i)->flags &= ~UI_FLAG_VISIBLE;
            sceneRecord(node, 59, i)->flags &= ~UI_FLAG_VISIBLE;
            sceneRecord(node, 14, i * 3)->flags &= ~UI_FLAG_VISIBLE;
            sceneRecord(node, 15, i * 3)->flags &= ~UI_FLAG_VISIBLE;
            sceneRecord(node, 16, i * 3)->flags &= ~UI_FLAG_VISIBLE;
        }
        if (menuCursors.challengeSaveFile == i) {
            sceneRecord(node, 63, i)->flags |= UI_FLAG_VISIBLE;
        } else {
            sceneRecord(node, 63, i)->flags &= ~UI_FLAG_VISIBLE;
        }
    }
}

void saveSelect_initFileMenuScene(void) {
    DrawingSceneStruct *cur = currentDrawingItem;
    UIRecordDescriptor *desc;

    switch (saveSelectWork.menuKind) {
    case FILE_MENU_EMPTY_FILE:
        desc = saveSelectMenuRecords2;
        break;
    case FILE_MENU_IN_PROGRESS:
    case FILE_MENU_CLEARED:
        desc = saveSelectMenuRecords4;
        break;
    case FILE_MENU_CLEARED_IN_PROGRESS:
        desc = saveSelectMenuRecords5;
        break;
    }
    addGraphicsElementToScene(cur, desc);
    saveSelectWork.closeFileMenu = FALSE;
    currentDrawingItem->func = saveSelect_updateFileMenuScene;
}

void saveSelect_updateFileMenuScene(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    s32 n;
    s32 i;
    s32 k;
    s32 count = 0;
    s32 total = 0;
    s32 ret1;
    s32 ret2;

    switch (saveSelectWork.menuKind) {
    case FILE_MENU_EMPTY_FILE:
        n = 2;
        break;
    case FILE_MENU_IN_PROGRESS:
    case FILE_MENU_CLEARED:
        n = 4;
        break;
    case FILE_MENU_CLEARED_IN_PROGRESS:
        n = 5;
        break;
    }

    switch (saveSelectWork.menuAnim) {
    case FILE_MENU_ANIM_OPEN:

        if (saveSelectWork.menuAnimStarted == 0) {
            sceneRecord(node, 1, 0)->playMode = UI_PLAY_FORWARD;
            switch (saveSelectWork.menuKind) {
            case FILE_MENU_EMPTY_FILE:
                overrideUIPartTexture(node, 3, 1, US_JP(0xCF, 0xCE), 0x13);
                overrideUIPartTexture(node, 4, 1, US_JP(0xCF, 0xCE), 0x18);
                break;
            case FILE_MENU_IN_PROGRESS:
                overrideUIPartTexture(node, 3, 1, US_JP(0xCF, 0xCE), 0x14);
                overrideUIPartTexture(node, 4, 1, US_JP(0xCF, 0xCE), 0x16);
                overrideUIPartTexture(node, 5, 1, US_JP(0xCF, 0xCE), 0x17);
                overrideUIPartTexture(node, 6, 1, US_JP(0xCF, 0xCE), 0x18);
                break;
            case FILE_MENU_CLEARED:
                overrideUIPartTexture(node, 3, 1, US_JP(0xCF, 0xCE), 0x15);
                overrideUIPartTexture(node, 4, 1, US_JP(0xCF, 0xCE), 0x16);
                overrideUIPartTexture(node, 5, 1, US_JP(0xCF, 0xCE), 0x17);
                overrideUIPartTexture(node, 6, 1, US_JP(0xCF, 0xCE), 0x18);
                break;
            case FILE_MENU_CLEARED_IN_PROGRESS:
                overrideUIPartTexture(node, 3, 1, US_JP(0xCF, 0xCE), 0x14);
                overrideUIPartTexture(node, 4, 1, US_JP(0xCF, 0xCE), 0x15);
                overrideUIPartTexture(node, 5, 1, US_JP(0xCF, 0xCE), 0x16);
                overrideUIPartTexture(node, 6, 1, US_JP(0xCF, 0xCE), 0x17);
                overrideUIPartTexture(node, 7, 1, US_JP(0xCF, 0xCE), 0x18);
                break;
            }
            for (k = 0; k < n; k++) {
                sceneRecord(node, 3, k)->playMode = UI_PLAY_FORWARD;
            }
            saveSelectWork.menuAnimStarted = TRUE;
            saveSelectWork.menuAnimRunning = TRUE;
        }
        if (saveSelectWork.menuAnimRunning != 0) {
            count = 0;
            total = 0;
            for (k = 0; k < n; k++) {
                if (k == 0) {
                    total++;
                    count += (stopUIRecordAtFrame((MenuScene *)node, k + 3, 8) != 0);
                } else {
                    total++;
                    count += (stopUIRecordAtFrame((MenuScene *)node, k + 3, 3) != 0);
                }
            }
            if (count == total) {
                saveSelectWork.menuAnimStarted = FALSE;
                saveSelectWork.menuAnimRunning = FALSE;
                saveSelectWork.menuAnim = FILE_MENU_ANIM_NONE;
            }
        }
        break;
    case FILE_MENU_ANIM_CLOSE:

        if (saveSelectWork.menuAnimStarted == 0) {
            sceneRecord(node, 0, 0)->playMode = UI_PLAY_BACKWARD;
            sceneRecord(node, 1, 0)->playMode = UI_PLAY_BACKWARD;
            for (k = 0; k < n; k++) {
                sceneRecord(node, 3, k)->frame = 0x30000;
                sceneRecord(node, 3, k)->playMode = UI_PLAY_BACKWARD;
            }
            saveSelectWork.menuAnimStarted = TRUE;
            saveSelectWork.menuAnimRunning = TRUE;
        }
        if (saveSelectWork.menuAnimRunning != 0) {
            if (isEqual(stopUIRecordAtFrame((MenuScene *)node, 1, 0) != 0, TRUE)) {
                saveSelectWork.menuAnimStarted = FALSE;
                saveSelectWork.menuAnimRunning = FALSE;
                saveSelectWork.menuAnim = FILE_MENU_ANIM_NONE;
            }
        }
        break;
    case FILE_MENU_ANIM_CURSOR:

        if (saveSelectWork.menuAnimStarted == 0) {
            ret1 = saveSelect_getOptionRow(FALSE);
            ret2 = saveSelect_getOptionRow(TRUE);
            sceneRecord(node, 3, ret1)->frame = 0x80000;
            sceneRecord(node, 3, ret1)->playMode = UI_PLAY_STOP;
            sceneRecord(node, 3, ret2)->frame = 0x30000;
            sceneRecord(node, 3, ret2)->playMode = UI_PLAY_STOP;
            saveSelectWork.menuAnimStarted = TRUE;
            saveSelectWork.menuAnimRunning = TRUE;
        }
        if (saveSelectWork.menuAnimRunning != 0) {
            saveSelect_getOptionRow(FALSE);
            saveSelect_getOptionRow(TRUE);
            saveSelectWork.menuAnimStarted = FALSE;
            saveSelectWork.menuAnimRunning = FALSE;
            saveSelectWork.menuAnim = FILE_MENU_ANIM_NONE;
        }
        break;
    }

    if (saveSelectWork.closeFileMenu != 0 && saveSelectWork.menuAnimRunning == 0) {
        saveSelectWork.closeFileMenu = FALSE;
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
    }
}

s32 saveSelect_getOptionRow(u8 useSaved) {
    s32 result;
    s32 v = menuCursors.challengeFileAction;
    s32 saved = saveSelectWork.previousOption;

    result = 0;
    v = useSaved ? saved : v;
    switch (saveSelectWork.menuKind) {
    case FILE_MENU_EMPTY_FILE:
        switch (v) {
        case FILE_OPTION_FIRST:
            result = 0;
            break;
        case FILE_OPTION_CANCEL:
            result = 1;
            break;
        }
        break;
    case FILE_MENU_IN_PROGRESS:
        switch (v) {
        case FILE_OPTION_CONTINUE:
            result = 0;
            break;
        case FILE_OPTION_COPY:
            result = 1;
            break;
        case FILE_OPTION_DELETE:
            result = 2;
            break;
        case FILE_OPTION_CANCEL:
            result = 3;
            break;
        }
        break;
    case FILE_MENU_CLEARED:
        switch (v) {
        case FILE_OPTION_STRONG_FIRST:
            result = 0;
            break;
        case FILE_OPTION_COPY:
            result = 1;
            break;
        case FILE_OPTION_DELETE:
            result = 2;
            break;
        case FILE_OPTION_CANCEL:
            result = 3;
            break;
        }
        break;
    case FILE_MENU_CLEARED_IN_PROGRESS:
        switch (v) {
        case FILE_OPTION_CONTINUE:
            result = 0;
            break;
        case FILE_OPTION_STRONG_FIRST:
            result = 1;
            break;
        case FILE_OPTION_COPY:
            result = 2;
            break;
        case FILE_OPTION_DELETE:
            result = 3;
            break;
        case FILE_OPTION_CANCEL:
            result = 4;
            break;
        }
        break;
    }
    return result;
}

void saveSelect_animateOpen(DrawingSceneStruct *node) {
    s8 digits[3];
    s32 i;
    s32 j;
    s32 done;
    s32 total;
    s32 value;

    if (isEqual(saveSelectWork.animStarted, 0)) {
        for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
            if (g_SaveMirror.challengeSlotUsed[i] != 0) {
                value = g_SaveMirror.challenge[i].coins;
                digits[0] = value / 100;
                digits[1] = (value - digits[0] * 100) / 10;
                digits[2] = value - (u8)digits[0] * 100 - (u8)digits[1] * 10;
                for (j = 0; j < 3; j++) {
                    digitRecord(node, i, j)->flags |= UI_FLAG_VISIBLE;
                    digitRecord(node, i, j)->frame = 0;
                    overrideUIPartTexture(node, 14 + i * 3 + j, 1, 13, digits[j]);
                    digitRecord(node, i, j)->playMode = UI_PLAY_FORWARD;
                }
                if (menuCursors.challengeSaveFile == i) {
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 19;
                    sceneRecord(node, 7, i)->frame = 0;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                } else {
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 18;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                    if (g_SaveMirror.challenge[i].fileCleared == 0 ||
                        (g_SaveMirror.challenge[i].fileCleared != 0 && g_SaveMirror.challenge[i].inProgress != 0)) {
                        sceneRecord(node, 11, i)->frame = 0x1A0000;
                        sceneRecord(node, 11, i)->playMode = UI_PLAY_STOP;
                        if (g_SaveMirror.challenge[i].currentShopItem != CHALLENGE_SHOP_ITEM_NONE) {
                            sceneRecord(node, 50, i)->flags |= UI_FLAG_VISIBLE;
                            sceneRecord(node, 50, i)->frame = 0;
                            overrideUIPartTexture(node, i + 50, 4, 100, g_SaveMirror.challenge[i].currentShopItem);
                            sceneRecord(node, 50, i)->playMode = UI_PLAY_FORWARD;
                        } else {
                            sceneRecord(node, 53, i)->flags &= ~UI_FLAG_VISIBLE;
                            sceneRecord(node, 53, i)->playMode = UI_PLAY_STOP;
                            sceneRecord(node, 53, i)->flags |= UI_FLAG_VISIBLE;
                            sceneRecord(node, 53, i)->playMode = UI_PLAY_FORWARD;
                            sceneRecord(node, 50, i)->flags &= ~UI_FLAG_VISIBLE;
                        }
                    }
                }
            } else if (menuCursors.challengeSaveFile == i) {
                sceneRecord(node, 7, i)->elementIndex = 19;
                sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
            }
        }
        saveSelectWork.animStarted = TRUE;
        saveSelectWork.animRunning = TRUE;
    }
    if (isEqual(saveSelectWork.animRunning, 1)) {
        done = 0;
        total = 0;
        for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
            if (g_SaveMirror.challengeSlotUsed[i] != 0) {
                for (j = 0; j < 3; j++) {
                    total++;
                    done += isAnimDone(node, 14 + i * 3 + j, 21);
                }
                if (g_SaveMirror.challenge[i].fileCleared == 0 ||
                    (g_SaveMirror.challenge[i].fileCleared != 0 && g_SaveMirror.challenge[i].inProgress != 0)) {
                    if (menuCursors.challengeSaveFile == i) {
                        total++;
                        done += isAnimDone(node, i + 11, 21);
                    }
                    if (g_SaveMirror.challenge[i].currentShopItem != CHALLENGE_SHOP_ITEM_NONE) {
                        total++;
                        done += isAnimDone(node, i + 50, 10);
                    } else {
                        total++;
                        done += isAnimDone(node, i + 53, 14);
                    }
                }
            }
        }
        if (done == total) {
            saveSelectWork.animStarted = FALSE;
            saveSelectWork.anim = SAVE_SELECT_ANIM_NONE;
            saveSelectWork.animRunning = FALSE;
        }
    }
}

void saveSelect_animateClose(DrawingSceneStruct *node) {
    s32 i;
    BOOL done;

    if (isEqual(saveSelectWork.animStarted, 0)) {
        sceneRecord(node, 0, 0)->frame = 0x190000;
        sceneRecord(node, 0, 0)->playMode = UI_PLAY_BACKWARD;
        for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
            sceneRecord(node, 4, i)->playMode = UI_PLAY_BACKWARD;
            if (g_SaveMirror.challengeSlotUsed[i] != 0) {
                sceneRecord(node, 0xE, 3 * i)->playMode = UI_PLAY_BACKWARD;
                sceneRecord(node, 0xF, 3 * i)->playMode = UI_PLAY_BACKWARD;
                sceneRecord(node, 0x10, 3 * i)->playMode = UI_PLAY_BACKWARD;
                sceneRecord(node, 0x38, i)->playMode = UI_PLAY_BACKWARD;
                if (g_SaveMirror.challenge[i].fileCleared != 0 && g_SaveMirror.challenge[i].inProgress == 0) {
                    sceneRecord(node, 0x3B, i)->playMode = UI_PLAY_BACKWARD;
                } else {
                    sceneRecord(node, 0x17, i)->playMode = UI_PLAY_BACKWARD;
                    sceneRecord(node, 0xB, i)->frame = 0x160000;
                    sceneRecord(node, 0xB, i)->playMode = UI_PLAY_BACKWARD;
                    if (g_SaveMirror.challenge[i].currentShopItem != CHALLENGE_SHOP_ITEM_NONE) {
                        sceneRecord(node, 0x32, i)->playMode = UI_PLAY_BACKWARD;
                    }
                }
            }
        }
        saveSelectWork.animStarted = TRUE;
        saveSelectWork.animRunning = TRUE;
    }

    if (isEqual(saveSelectWork.animRunning, 1)) {
        done = stopUIRecordAtFrame((MenuScene *)node, 0, 0) != 0;
        if ((sceneRecord(node, 0, 0)->frame >> 16) == 3) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        }
        if (done == TRUE) {
            Static_Stats_Tables.removeMenuBackground = 1;
            saveSelectWork.closeScene = TRUE;
            saveSelectWork.anim = SAVE_SELECT_ANIM_NONE;
            saveSelectWork.animStarted = FALSE;
            saveSelectWork.animRunning = FALSE;
        }
    }
}

void saveSelect_animateSaved(DrawingSceneStruct *node) {
    s32 digits[3];
    s32 i;
    s32 j;
    s32 done;
    s32 total;
    s32 value;

    if (isEqual(saveSelectWork.animStarted, 0)) {
        saveSelect_setFileRecords(node);
        for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
            if (g_SaveMirror.challengeSlotUsed[i] != 0) {
                if (menuCursors.challengeSaveFile == i) {
                    value = g_SaveMirror.challenge[i].coins;
                    digits[0] = value / 100;
                    digits[1] = (value - digits[0] * 100) / 10;
                    digits[2] = (value - digits[0] * 100) - digits[1] * 10;
                    for (j = 0; j < 3; j++) {
                        digitRecord(node, i, j)->flags |= UI_FLAG_VISIBLE;
                        digitRecord(node, i, j)->frame = 0;
                        overrideUIPartTexture(node, 14 + i * 3 + j, 1, 13, digits[j]);
                        digitRecord(node, i, j)->playMode = UI_PLAY_FORWARD;
                    }
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 19;
                    sceneRecord(node, 7, i)->frame = 0;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                } else {
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 18;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 11, i)->frame = 0x1A0000;
                    sceneRecord(node, 11, i)->playMode = UI_PLAY_STOP;
                }
                if (g_SaveMirror.challenge[i].currentShopItem != CHALLENGE_SHOP_ITEM_NONE) {
                    sceneRecord(node, 50, i)->flags |= UI_FLAG_VISIBLE;
                    sceneRecord(node, 50, i)->frame = 0;
                    overrideUIPartTexture(node, i + 50, 4, 100, g_SaveMirror.challenge[i].currentShopItem);
                    sceneRecord(node, 50, i)->playMode = UI_PLAY_FORWARD;
                } else {
                    sceneRecord(node, 53, i)->flags &= ~UI_FLAG_VISIBLE;
                    sceneRecord(node, 53, i)->playMode = UI_PLAY_STOP;
                    sceneRecord(node, 53, i)->flags |= UI_FLAG_VISIBLE;
                    sceneRecord(node, 53, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 50, i)->flags &= ~UI_FLAG_VISIBLE;
                }
            }
        }
        sceneRecord(node, 7, menuCursors.challengeSaveFile)->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 7, menuCursors.challengeSaveFile)->frame = 0;
        sceneRecord(node, 7, menuCursors.challengeSaveFile)->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 4, menuCursors.challengeSaveFile)->flags |= UI_FLAG_VISIBLE;
        saveSelectWork.animStarted = TRUE;
        saveSelectWork.animRunning = TRUE;
    }
    if (isEqual(saveSelectWork.animRunning, 1)) {
        done = 0;
        total = 0;
        for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
            if (g_SaveMirror.challengeSlotUsed[i] != 0) {
                if (menuCursors.challengeSaveFile == i) {
                    for (j = 0; j < 3; j++) {
                        total++;
                        done += isAnimDone(node, 14 + i * 3 + j, 21);
                    }
                }
                if (g_SaveMirror.challenge[i].currentShopItem != CHALLENGE_SHOP_ITEM_NONE) {
                    total++;
                    done += isAnimDone(node, i + 50, 10);
                } else {
                    total++;
                    done += isAnimDone(node, i + 53, 14);
                }
            }
        }
        if (done == total) {
            saveSelectWork.animStarted = FALSE;
            saveSelectWork.anim = SAVE_SELECT_ANIM_NONE;
            saveSelectWork.animRunning = FALSE;
        }
    }
}

void saveSelect_animateCursor(DrawingSceneStruct *node) {
    s32 i;
    s32 count;
    s32 total;

    if (isEqual(saveSelectWork.animStarted, 0) && saveSelectWork.shownFile != menuCursors.challengeSaveFile) {
        for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
            if (g_SaveMirror.challengeSlotUsed[i] != 0) {
                if (menuCursors.challengeSaveFile == i) {
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 0x13;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                    if (g_SaveMirror.challenge[i].fileCleared == 0 ||
                        (g_SaveMirror.challenge[i].fileCleared != 0 && g_SaveMirror.challenge[i].inProgress != 0)) {
                        sceneRecord(node, 0xB, i)->frame = 0x1A0000;
                        sceneRecord(node, 0xB, i)->playMode = UI_PLAY_BACKWARD;
                    }
                } else if (saveSelectWork.shownFile == i && i != saveSelectWork.copySource) {
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 0x12;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                    if (g_SaveMirror.challenge[i].fileCleared == 0 ||
                        (g_SaveMirror.challenge[i].fileCleared != 0 && g_SaveMirror.challenge[i].inProgress != 0)) {
                        sceneRecord(node, 0xB, i)->frame = 0x160000;
                        sceneRecord(node, 0xB, i)->playMode = UI_PLAY_FORWARD;
                    }
                }
            } else if (menuCursors.challengeSaveFile == i) {
                sceneRecord(node, 7, i)->elementIndex = 0x13;
                sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
            } else {
                sceneRecord(node, 7, i)->elementIndex = 0x12;
                sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
            }
        }
        saveSelectWork.animStarted = TRUE;
        saveSelectWork.animRunning = TRUE;
    }

    if (isEqual(saveSelectWork.animRunning, 1) && saveSelectWork.shownFile != menuCursors.challengeSaveFile) {
        count = 0;
        total = 0;
        for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
            if (g_SaveMirror.challengeSlotUsed[i] != 0) {
                if (menuCursors.challengeSaveFile == i) {
                    if (g_SaveMirror.challenge[i].fileCleared == 0 ||
                        (g_SaveMirror.challenge[i].fileCleared != 0 && g_SaveMirror.challenge[i].inProgress != 0)) {
                        total++;
                        count += stopUIRecordAtFrame((MenuScene *)node, i + 0xB, 0x16) != 0;
                    }
                } else if (saveSelectWork.shownFile == i && i != saveSelectWork.copySource) {
                    if (g_SaveMirror.challenge[i].fileCleared == 0 ||
                        (g_SaveMirror.challenge[i].fileCleared != 0 && g_SaveMirror.challenge[i].inProgress != 0)) {
                        total++;
                        count += stopUIRecordAtFrame((MenuScene *)node, i + 0xB, 0x1A) != 0;
                    }
                }
            }
        }
        if (count == total) {
            saveSelectWork.shownFile = menuCursors.challengeSaveFile;
            saveSelectWork.anim = SAVE_SELECT_ANIM_NONE;
            saveSelectWork.animStarted = FALSE;
            saveSelectWork.animRunning = FALSE;
        }
    }
}

void saveSelect_animateCopyStart(DrawingSceneStruct *node) {
    if (isEqual(saveSelectWork.animStarted, 0)) {
        sceneRecord(node, 7, saveSelectWork.copySource)->elementIndex = 0x14;
        sceneRecord(node, 7, saveSelectWork.copySource)->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 7, saveSelectWork.copySource)->frame = 0;
        sceneRecord(node, 7, saveSelectWork.copySource)->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 7, menuCursors.challengeSaveFile)->elementIndex = 0x13;
        sceneRecord(node, 7, menuCursors.challengeSaveFile)->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 0x42, saveSelectWork.copySource)->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 0x42, saveSelectWork.copySource)->playMode = UI_PLAY_FORWARD;
        saveSelectWork.animStarted = TRUE;
        saveSelectWork.animRunning = TRUE;
    }
    if (isEqual(saveSelectWork.animRunning, 1)) {
        saveSelectWork.anim = SAVE_SELECT_ANIM_NONE;
        saveSelectWork.animStarted = FALSE;
        saveSelectWork.animRunning = FALSE;
    }
}

void saveSelect_animateCopyCancel(DrawingSceneStruct *node) {
    s32 i;
    s32 count;
    s32 total;

    if (isEqual(saveSelectWork.animStarted, 0)) {
        saveSelect_setFileRecords(node);
        sceneRecord(node, 7, saveSelectWork.endedCopySource)->elementIndex = 0x12;
        sceneRecord(node, 7, saveSelectWork.endedCopySource)->frame = 0;
        sceneRecord(node, 7, saveSelectWork.endedCopySource)->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 7, menuCursors.challengeSaveFile)->elementIndex = 0x12;
        sceneRecord(node, 7, menuCursors.challengeSaveFile)->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 4, saveSelectWork.endedCopySource)->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 0x42, saveSelectWork.endedCopySource)->flags &= ~UI_FLAG_VISIBLE;
        saveSelectWork.animStarted = TRUE;
        saveSelectWork.shownFile = saveSelectWork.endedCopySource;
        menuCursors.challengeSaveFile = saveSelectWork.endedCopySource;
        saveSelectWork.endedCopySource = -1;
        saveSelectWork.animRunning = TRUE;
    }

    if (isEqual(saveSelectWork.animRunning, 1)) {
        count = 0;
        total = 0;
        for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
            if (g_SaveMirror.challengeSlotUsed[i] != 0) {
                if (g_SaveMirror.challenge[i].currentShopItem != CHALLENGE_SHOP_ITEM_NONE) {
                    total++;
                    count += stopUIRecordAtFrame((MenuScene *)node, i + 0x32, 10) != 0;
                } else if (g_SaveMirror.challenge[i].fileCleared == 0) {
                    total++;
                    count += stopUIRecordAtFrame((MenuScene *)node, i + 0x35, 0xE) != 0;
                }
            }
        }
        if (count == total) {
            sceneRecord(node, 7, menuCursors.challengeSaveFile)->elementIndex = 0x13;
            sceneRecord(node, 7, menuCursors.challengeSaveFile)->playMode = UI_PLAY_FORWARD;
            saveSelectWork.anim = SAVE_SELECT_ANIM_NONE;
            saveSelectWork.animStarted = FALSE;
            saveSelectWork.animRunning = FALSE;
        }
    }
}

void saveSelect_animateCopied(DrawingSceneStruct *node) {
    u8 digits[3];
    s32 done;
    s32 total;
    s32 i;
    s32 j;
    s32 value;

    if (isEqual(saveSelectWork.animStarted, 0)) {
        saveSelect_setFileRecords(node);
        for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
            if (g_SaveMirror.challengeSlotUsed[i] != 0) {
                if (menuCursors.challengeSaveFile == i) {
                    sceneRecord(node, 56, i)->flags |= UI_FLAG_VISIBLE;
                    overrideUIPartTexture(node, i + 56, 1, 5, i);
                    value = g_SaveMirror.challenge[i].coins;
                    digits[0] = value / 100;
                    digits[1] = (value - digits[0] * 100) / 10;
                    digits[2] = (value - digits[0] * 100) - digits[1] * 10;
                    for (j = 0; j < 3; j++) {
                        digitRecord(node, i, j)->flags |= UI_FLAG_VISIBLE;
                        digitRecord(node, i, j)->frame = 0;
                        overrideUIPartTexture(node, 14 + i * 3 + j, 1, 13, digits[j]);
                        digitRecord(node, i, j)->playMode = UI_PLAY_FORWARD;
                    }
                    sceneRecord(node, 11, i)->frame = 0;
                    sceneRecord(node, 11, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 19;
                    sceneRecord(node, 7, i)->frame = 0;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                } else {
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 18;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 11, i)->frame = 0x1A0000;
                    sceneRecord(node, 11, i)->playMode = UI_PLAY_STOP;
                }
                if ((g_SaveMirror.challenge[i].currentShopItem == CHALLENGE_SHOP_ITEM_NONE && g_SaveMirror.challenge[i].fileCleared == 0) ||
                    (g_SaveMirror.challenge[i].currentShopItem == CHALLENGE_SHOP_ITEM_NONE && g_SaveMirror.challenge[i].fileCleared != 0 &&
                     g_SaveMirror.challenge[i].inProgress != 0)) {
                    sceneRecord(node, 53, i)->frame = 0;
                    sceneRecord(node, 53, i)->playMode = UI_PLAY_FORWARD;
                }
            }
        }
        sceneRecord(node, 7, saveSelectWork.endedCopySource)->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 7, saveSelectWork.endedCopySource)->frame = 0;
        sceneRecord(node, 7, saveSelectWork.endedCopySource)->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 4, saveSelectWork.endedCopySource)->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 66, saveSelectWork.endedCopySource)->flags &= ~UI_FLAG_VISIBLE;
        saveSelectWork.endedCopySource = -1;
        saveSelectWork.animStarted = TRUE;
        saveSelectWork.animRunning = TRUE;
    }
    if (isEqual(saveSelectWork.animRunning, 1)) {
        done = 0;
        total = 0;
        for (i = 0; i < SAVE_CHALLENGE_SLOTS; i++) {
            if (g_SaveMirror.challengeSlotUsed[i] != 0) {
                if (menuCursors.challengeSaveFile == i) {
                    if (g_SaveMirror.challenge[i].fileCleared == 0 ||
                        (g_SaveMirror.challenge[i].fileCleared != 0 && g_SaveMirror.challenge[i].inProgress != 0)) {
                        total++;
                        done += isAnimDone(node, i + 11, 21);
                    }
                    for (j = 0; j < 3; j++) {
                        total++;
                        done += isAnimDone(node, 14 + i * 3 + j, 21);
                    }
                }
                if (g_SaveMirror.challenge[i].currentShopItem != CHALLENGE_SHOP_ITEM_NONE) {
                    total++;
                    done += isAnimDone(node, i + 50, 10);
                }
                if ((g_SaveMirror.challenge[i].currentShopItem == CHALLENGE_SHOP_ITEM_NONE && g_SaveMirror.challenge[i].fileCleared == 0) ||
                    (g_SaveMirror.challenge[i].currentShopItem == CHALLENGE_SHOP_ITEM_NONE && g_SaveMirror.challenge[i].fileCleared != 0 &&
                     g_SaveMirror.challenge[i].inProgress != 0)) {
                    total++;
                    done += isAnimDone(node, i + 53, 14);
                }
            }
        }
        if (done == total) {
            saveSelectWork.animStarted = FALSE;
            saveSelectWork.anim = SAVE_SELECT_ANIM_NONE;
            saveSelectWork.animRunning = FALSE;
        }
    }
}

void convertMenuModelArchive(void) {
    u32 *tbl;
    int i;
    void *layout;
    void *geo;
    void *tex;

    hugeAnimStructPtr->actorCount = 0;
    tbl = hugeAnimStructPtr->archive;
    for (i = 0; i < 15; i++) {
        hugeAnimStructPtr->sourceWords[i] = (u32)tbl + tbl[i];
    }
    i++;
    *(u32 *)(lbl_2_bss_34009C + 0x64) = (u32)tbl + tbl[i];
    i++;
    *(u32 *)(lbl_2_bss_34009C + 0x68) = (u32)tbl + tbl[i];

    for (i = 0; i < 5; i++) {
        layout = ((ModelSlot *)hugeAnimStructPtr->sources)[i].layout;
        geo = ((ModelSlot *)hugeAnimStructPtr->sources)[i].geo;
        tex = ((ModelSlot *)hugeAnimStructPtr->sources)[i].tex;
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        convertTextureHeader(tex);
        UpdateTexturePalettePointers(geo, tex);
    }
    convertTextureHeader(*(void **)(lbl_2_bss_34009C + 0x64));
    convertTextureHeader(*(void **)(lbl_2_bss_34009C + 0x68));
}
