#include "menus/challenge/challenge_save_select_ui.h"
#include "main/challenge/unlocks.h"
#include "menus/system/debug_menu_text.h"
#include "game/match_setup/match_loading.h"
#include "menus/records/rep_0DE0.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x800363d8.h"
#include "main/ui/File_0x80034e20.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "C3/geoPalette/geoPalette.h"
#include "C3/actor/act.h"
#include "main/graphics/texture_header.h"
#include "main/text/text.h"
#include "main/team_management/orderchange.h"
#include "main/ui/File_0x800204cc.h"
#include "main/ui/File_0x80034cec.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "main/file/assets.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_challenge_map_hud
#include "header_rep_data.h"

extern u8 challengeSaveSelectState[];
extern u8 *lbl_2_bss_3401BC;
extern u8 menuCursors[];
u8 lbl_2_bss_34009C[0xA4];
// Nothing in the shipped game reads this 0x400-byte buffer. It is this unit's
// first common (emitted last-defined first), so mwld gives it a 0x4A4 slot:
// 0x400 plus lbl_2_bss_34009C's 0xA4, which lands right after it.
u8 lbl_2_bss_33FBF8[0x400];
extern struct {
    /* 0x0000 */ ChallengeState files[3];
    /* 0xCF18 */ u8 _CF18[0xCF5E - 0xCF18];
    /* 0xCF5E */ u8 occupied[3];
} lbl_80354768;
extern u8 menuNumber[];

DebugMenuText lbl_2_data_2E9F8 = {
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

static UIRecordDescriptor lbl_2_data_2ECE4[70] = {
    { 0, 14, { 0 }, 0xFFFFFFFF, 1, 20, UI_NO_PARENT, 8, { 0 }, 1, 0 },
    { 0, 15, { 0 }, 0xFFFFFFFF, 1, 19, 0, 8, { 0 }, 1, 2 },
    { 0, 15, { 0 }, 0xFFFFFFFF, 1, 19, 0, 8, { 0 }, 1, 1 },
    { 0, 15, { 0 }, 0xFFFFFFFF, 1, 19, 0, 8, { 0 }, 1, 0 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 1, 7, 0, 8, { 0 }, 1, 2 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 1, 7, 0, 8, { 0 }, 1, 1 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 1, 7, 0, 8, { 0 }, 1, 0 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 8, 0, 8, { 0 }, 1, 2 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 8, 0, 8, { 0 }, 1, 1 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 8, 0, 8, { 0 }, 1, 0 },
    { 0, 11, { 0 }, 0xFFFFFFFF, 1, 20, UI_NO_PARENT, 8, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 1, 8, 10, 8, { 0 }, 1, 5 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 1, 8, 10, 8, { 0 }, 1, 4 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 1, 8, 10, 8, { 0 }, 1, 3 },
    { 0, 10, { 0 }, 0xFFFFFFFF, 1, 7, 1, 8, { 0 }, 1, 2 },
    { 0, 10, { 0 }, 0xFFFFFFFF, 1, 7, 1, 8, { 0 }, 1, 3 },
    { 0, 10, { 0 }, 0xFFFFFFFF, 1, 7, 1, 8, { 0 }, 1, 4 },
    { 0, 10, { 0 }, 0xFFFFFFFF, 1, 7, 2, 8, { 0 }, 1, 2 },
    { 0, 10, { 0 }, 0xFFFFFFFF, 1, 7, 2, 8, { 0 }, 1, 3 },
    { 0, 10, { 0 }, 0xFFFFFFFF, 1, 7, 2, 8, { 0 }, 1, 4 },
    { 0, 10, { 0 }, 0xFFFFFFFF, 1, 7, 3, 8, { 0 }, 1, 2 },
    { 0, 10, { 0 }, 0xFFFFFFFF, 1, 7, 3, 8, { 0 }, 1, 3 },
    { 0, 10, { 0 }, 0xFFFFFFFF, 1, 7, 3, 8, { 0 }, 1, 4 },
    { 0, 22, { 0 }, 0xFFFFFFFF, 1, 7, 1, 8, { 0 }, 1, 1 },
    { 0, 22, { 0 }, 0xFFFFFFFF, 1, 7, 2, 8, { 0 }, 1, 1 },
    { 0, 22, { 0 }, 0xFFFFFFFF, 1, 7, 3, 8, { 0 }, 1, 1 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 23, 1, { 0 }, 1, 0 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 23, 1, { 0 }, 1, 1 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 23, 1, { 0 }, 1, 2 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 23, 1, { 0 }, 1, 3 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 23, 1, { 0 }, 1, 4 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 23, 1, { 0 }, 1, 5 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 23, 1, { 0 }, 1, 6 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 23, 1, { 0 }, 1, 7 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 24, 1, { 0 }, 1, 0 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 24, 1, { 0 }, 1, 1 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 24, 1, { 0 }, 1, 2 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 24, 1, { 0 }, 1, 3 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 24, 1, { 0 }, 1, 4 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 24, 1, { 0 }, 1, 5 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 24, 1, { 0 }, 1, 6 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 24, 1, { 0 }, 1, 7 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 25, 1, { 0 }, 1, 0 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 25, 1, { 0 }, 1, 1 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 25, 1, { 0 }, 1, 2 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 25, 1, { 0 }, 1, 3 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 25, 1, { 0 }, 1, 4 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 25, 1, { 0 }, 1, 5 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 25, 1, { 0 }, 1, 6 },
    { 0, 131, { 0 }, 0xFFFFFFFF, 0, 7, 25, 1, { 0 }, 1, 7 },
    { 0, 23, { 0 }, 0xFFFFFFFF, 1, 7, 1, 8, { 0 }, 1, 5 },
    { 0, 23, { 0 }, 0xFFFFFFFF, 1, 7, 2, 8, { 0 }, 1, 5 },
    { 0, 23, { 0 }, 0xFFFFFFFF, 1, 7, 3, 8, { 0 }, 1, 5 },
    { 0, 25, { 0 }, 0xFFFFFFFF, 0, 7, 1, 8, { 0 }, 1, 6 },
    { 0, 25, { 0 }, 0xFFFFFFFF, 0, 7, 2, 8, { 0 }, 1, 6 },
    { 0, 25, { 0 }, 0xFFFFFFFF, 0, 7, 3, 8, { 0 }, 1, 6 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 7, 1, 8, { 0 }, 1, 7 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 7, 2, 8, { 0 }, 1, 7 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 7, 3, 8, { 0 }, 1, 7 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 2, 7, 1, 8, { 0 }, 1, 8 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 2, 7, 2, 8, { 0 }, 1, 8 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 2, 7, 3, 8, { 0 }, 1, 8 },
    { 0, 2, { 0 }, 0xFFFFFFFF, 1, 20, UI_NO_PARENT, 8, { 0 }, 1, 0 },
    { 0, 3, { 0 }, 0xFFFFFFFF, 1, 7, 62, 8, { 0 }, 1, 2 },
    { 0, 3, { 0 }, 0xFFFFFFFF, 1, 7, 62, 8, { 0 }, 1, 1 },
    { 0, 3, { 0 }, 0xFFFFFFFF, 1, 7, 62, 8, { 0 }, 1, 0 },
    { 0, 0, { 0 }, 0xFFFFFFFF, 2, 7, 1, 8, { 0 }, 1, 0 },
    { 0, 0, { 0 }, 0xFFFFFFFF, 2, 7, 2, 8, { 0 }, 1, 0 },
    { 0, 0, { 0 }, 0xFFFFFFFF, 2, 7, 3, 8, { 0 }, 1, 0 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};

static UIRecordDescriptor lbl_2_data_2F5A4[9] = {
    { 0, 209, { 0 }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 216, { 0 }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 192, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 0 },
    { 0, 206, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 5 },
    { 0, 206, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 4 },
    { 0, 206, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 3 },
    { 0, 206, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 2 },
    { 0, 206, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 1 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};

static UIRecordDescriptor lbl_2_data_2F6C4[8] = {
    { 0, 209, { 0 }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 215, { 0 }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 192, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 0 },
    { 0, 206, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 4 },
    { 0, 206, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 3 },
    { 0, 206, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 2 },
    { 0, 206, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 1 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};

static UIRecordDescriptor lbl_2_data_2F7C4[6] = {
    { 0, 209, { 0 }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 214, { 0 }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 191, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 0 },
    { 0, 206, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 2 },
    { 0, 206, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 1 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};

char lbl_2_data_2F884[6][0x20] = {
    "FIRST", "CONTINUE", "STRONG FIRST", "COPY", "DELETE", "CANCEL"
};

MatchFileDescriptor ChallengeMapSceneFiles[2] = {
    { ASSET_TEX_CHALLENGE_MODE_MAP_AND_SPEECH_BUBBLES },
    { ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS },
};

E(u8, CHAR_ID) lbl_2_data_2F964[6] = {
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
    return maybeCheckAndResetGrapicsElement((MenuScene *)node, index, value) ? TRUE : FALSE;
}

// .text:0x0008ACDC size:0x4 mapped:0x806C9D70
void fn_2_8ACDC(void) {
    return;
}

// .text:0x0008ACB0 size:0x2C mapped:0x806C9D44
void fn_2_8ACB0(s32 slot, s32 flag) {
    MenuActorEntry *rec;

    if ((*(MenuActorEntry**)&lbl_2_bss_340140->actorEntries) != NULL) {
        return;
    }
    rec = &(*(MenuActorEntry**)&lbl_2_bss_340140->actorEntries)[slot];
    if (rec == NULL) {
        return;
    }
    rec->unk26 = flag;
}

// .text:0x0008AC84 size:0x2C mapped:0x806C9D18
void fn_2_8AC84(s32 slot, s32 flag) {
    if ((*(MenuActorEntry**)&lbl_2_bss_340140->actorEntries) == NULL) {
        return;
    }
    lbl_2_bss_3401BC[slot + 0x50] = flag;
}

// .text:0x0008ABFC size:0x88 mapped:0x806C9C90
static inline void setupScene(DrawingSceneStruct *node) {
    addGraphicsElementToScene(node, lbl_2_data_2ECE4);
    fn_2_8A008(node);
}

void fn_2_8ABFC(void) {
    setupScene(currentDrawingItem);
    if (*(u8 *)((u8 *)&Static_Stats_Tables + 0x4756) == 1) {
        *(s32 *)(menuCursors + 0x50) = superstarUnlocked[0xF6];
    }
    currentDrawingItem->func = fn_2_8A824;
}

// .text:0x0008A824 size:0x3D8 mapped:0x806C98B8
void fn_2_8A824(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    s32 done;
    s32 total;
    s32 i;

    switch (challengeSaveSelectState[0x17]) {
    case 0x49:
        fn_2_89038(node);
        break;
    case 0x4A:
        fn_2_88D90(node);
        break;
    case 0x4B:
        fn_2_887F8(node);
        break;
    case 0x4C:
        fn_2_883C8(node);
        break;
    case 0x4D:
        fn_2_88250(node);
        break;
    case 0x4E:
        fn_2_87FB0(node);
        break;
    case 0x4F:
        fn_2_87998(node);
        break;
    case 0x50:
        if (isEqual(challengeSaveSelectState[0x18], 0)) {
            fn_2_8A008(node);
            challengeSaveSelectState[0x18] = 1;
            challengeSaveSelectState[0x19] = 1;
        }
        if (isEqual(challengeSaveSelectState[0x19], 1)) {
            done = 0;
            total = 0;
            for (i = 0; i < 3; i++) {
                if (lbl_80354768.occupied[i] != 0) {
                    if (lbl_80354768.files[i].currentShopItem != -1) {
                        total++;
                        done += isAnimDone(node, i + 50, 10);
                    } else if (lbl_80354768.files[i]._1606 == 0) {
                        total++;
                        done += isAnimDone(node, i + 53, 14);
                    }
                }
            }
            if (done == total) {
                challengeSaveSelectState[0x17] = 0;
                challengeSaveSelectState[0x18] = 0;
                challengeSaveSelectState[0x19] = 0;
            }
        }
        break;
    }
    for (i = 0; i < 3; i++) {
        if (*(s32 *)(menuCursors + 0x50) == i) {
            sceneRecord(node, 63, i)->flags |= UI_FLAG_VISIBLE;
        } else {
            sceneRecord(node, 63, i)->flags &= ~UI_FLAG_VISIBLE;
        }
    }
    if (challengeSaveSelectState[0x1A] != 0) {
        challengeSaveSelectState[0x1A] = 0;
        challengeSaveSelectState[0x17] = 0;
        challengeSaveSelectState[0x18] = 0;
        challengeSaveSelectState[0x19] = 0;
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
        menuNumber[3] = 0;
    }
}

// .text:0x0008A008 size:0x81C mapped:0x806C909C
void fn_2_8A008(DrawingSceneStruct *node) {
    s32 unused[3];
    s32 i;
    s32 k;
    s32 n;
    s32 captainPortrait;

    memset(unused, 0, 3);
    for (i = 0; i < 3; i++) {
        if (lbl_80354768.occupied[i] != 0) {
            sceneRecord(node, 4, i)->elementIndex = 17;
            load_Icon(node, i + 56, 1, 5, i);
            if (lbl_80354768.files[i]._1606 != 0 && lbl_80354768.files[i]._441B == 0) {
                sceneRecord(node, 59, i)->flags |= UI_FLAG_VISIBLE;
                load_Icon(node, i + 59, 1, 4, lbl_80354768.files[i]._4416[0]);
                sceneRecord(node, 59, i)->frame = 0;
                sceneRecord(node, 59, i)->playMode = UI_PLAY_FORWARD;
                load_Icon(node, i + 4, 1, 6, lbl_80354768.files[i]._4416[0]);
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
                for (k = 0; k < 6; k++) {
                    if (lbl_2_data_2F964[k] == lbl_80354768.files[i].captainCharID) {
                        captainPortrait = k;
                    }
                }
                sceneRecord(node, 11, i)->frame = 0;
                load_Icon(node, i + 11, 1, 84, captainPortrait);
                sceneRecord(node, 11, i)->rgba = (sceneRecord(node, 11, i)->rgba & ~0xFF) | 0xFF;
                sceneRecord(node, 11, i)->playMode = UI_PLAY_FORWARD;
                if (lbl_80354768.files[i].currentShopItem != -1) {
                    sceneRecord(node, 50, i)->flags |= UI_FLAG_VISIBLE;
                    sceneRecord(node, 50, i)->frame = 0;
                    load_Icon(node, i + 50, 4, 100, lbl_80354768.files[i].currentShopItem);
                    sceneRecord(node, 50, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 53, i)->flags &= ~UI_FLAG_VISIBLE;
                    sceneRecord(node, 53, i)->playMode = UI_PLAY_STOP;
                } else {
                    sceneRecord(node, 53, i)->flags |= UI_FLAG_VISIBLE;
                    sceneRecord(node, 53, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 50, i)->flags &= ~UI_FLAG_VISIBLE;
                }
                load_Icon(node, i + 4, 1, 6, lbl_80354768.files[i].difficulty);
                for (k = 0, n = 0; k < 9; k++) {
                    if (lbl_80354768.files[i].savedLineup[k].charID != lbl_80354768.files[i].captainCharID) {
                        playerRecord(node, i, n)->frame = lbl_80354768.files[i].savedLineup[k].charID << 16;
                        n++;
                    }
                }
            }
        } else {
            sceneRecord(node, 4, i)->elementIndex = 1;
            sceneRecord(node, 4, i)->frame = 0;
            sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
            load_Icon(node, i + 4, 1, 6, 4);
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
        if (*(s32 *)(menuCursors + 0x50) == i) {
            sceneRecord(node, 63, i)->flags |= UI_FLAG_VISIBLE;
        } else {
            sceneRecord(node, 63, i)->flags &= ~UI_FLAG_VISIBLE;
        }
    }
}

// .text:0x00089F70 size:0x98 mapped:0x806C9004
void fn_2_89F70(void) {
    DrawingSceneStruct *cur = currentDrawingItem;
    UIRecordDescriptor *desc;

    switch (challengeSaveSelectState[5]) {
    case 0:
        desc = lbl_2_data_2F7C4;
        break;
    case 1:
    case 2:
        desc = lbl_2_data_2F6C4;
        break;
    case 3:
        desc = lbl_2_data_2F5A4;
        break;
    }
    addGraphicsElementToScene(cur, desc);
    challengeSaveSelectState[0xE] = 0;
    currentDrawingItem->func = fn_2_8975C;
}

// .text:0x0008975C size:0x814 mapped:0x806C87F0
void fn_2_8975C(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    s32 n;
    s32 i;
    s32 k;
    s32 count = 0;
    s32 total = 0;
    s32 ret1;
    s32 ret2;

    switch (challengeSaveSelectState[0x05]) {
    case 0:
        n = 2;
        break;
    case 1:
    case 2:
        n = 4;
        break;
    case 3:
        n = 5;
        break;
    }

    switch (challengeSaveSelectState[0x22]) {
    case 0x51:

        if (challengeSaveSelectState[0x20] == 0) {
            sceneRecord(node, 1, 0)->playMode = UI_PLAY_FORWARD;
            switch (challengeSaveSelectState[0x05]) {
            case 0:
                load_Icon(node, 3, 1, 0xCF, 0x13);
                load_Icon(node, 4, 1, 0xCF, 0x18);
                break;
            case 1:
                load_Icon(node, 3, 1, 0xCF, 0x14);
                load_Icon(node, 4, 1, 0xCF, 0x16);
                load_Icon(node, 5, 1, 0xCF, 0x17);
                load_Icon(node, 6, 1, 0xCF, 0x18);
                break;
            case 2:
                load_Icon(node, 3, 1, 0xCF, 0x15);
                load_Icon(node, 4, 1, 0xCF, 0x16);
                load_Icon(node, 5, 1, 0xCF, 0x17);
                load_Icon(node, 6, 1, 0xCF, 0x18);
                break;
            case 3:
                load_Icon(node, 3, 1, 0xCF, 0x14);
                load_Icon(node, 4, 1, 0xCF, 0x15);
                load_Icon(node, 5, 1, 0xCF, 0x16);
                load_Icon(node, 6, 1, 0xCF, 0x17);
                load_Icon(node, 7, 1, 0xCF, 0x18);
                break;
            }
            for (k = 0; k < n; k++) {
                sceneRecord(node, 3, k)->playMode = UI_PLAY_FORWARD;
            }
            challengeSaveSelectState[0x20] = 1;
            challengeSaveSelectState[0x21] = 1;
        }
        if (challengeSaveSelectState[0x21] != 0) {
            count = 0;
            total = 0;
            for (k = 0; k < n; k++) {
                if (k == 0) {
                    total++;
                    count += (maybeCheckAndResetGrapicsElement((MenuScene *)node, k + 3, 8) != 0);
                } else {
                    total++;
                    count += (maybeCheckAndResetGrapicsElement((MenuScene *)node, k + 3, 3) != 0);
                }
            }
            if (count == total) {
                challengeSaveSelectState[0x20] = 0;
                challengeSaveSelectState[0x21] = 0;
                challengeSaveSelectState[0x22] = 0;
            }
        }
        break;
    case 0x52:

        if (challengeSaveSelectState[0x20] == 0) {
            sceneRecord(node, 0, 0)->playMode = UI_PLAY_BACKWARD;
            sceneRecord(node, 1, 0)->playMode = UI_PLAY_BACKWARD;
            for (k = 0; k < n; k++) {
                sceneRecord(node, 3, k)->frame = 0x30000;
                sceneRecord(node, 3, k)->playMode = UI_PLAY_BACKWARD;
            }
            challengeSaveSelectState[0x20] = 1;
            challengeSaveSelectState[0x21] = 1;
        }
        if (challengeSaveSelectState[0x21] != 0) {
            if (isEqual(maybeCheckAndResetGrapicsElement((MenuScene *)node, 1, 0) != 0, TRUE)) {
                challengeSaveSelectState[0x20] = 0;
                challengeSaveSelectState[0x21] = 0;
                challengeSaveSelectState[0x22] = 0;
            }
        }
        break;
    case 0x53:

        if (challengeSaveSelectState[0x20] == 0) {
            ret1 = fn_2_895F8(FALSE);
            ret2 = fn_2_895F8(TRUE);
            sceneRecord(node, 3, ret1)->frame = 0x80000;
            sceneRecord(node, 3, ret1)->playMode = UI_PLAY_STOP;
            sceneRecord(node, 3, ret2)->frame = 0x30000;
            sceneRecord(node, 3, ret2)->playMode = UI_PLAY_STOP;
            challengeSaveSelectState[0x20] = 1;
            challengeSaveSelectState[0x21] = 1;
        }
        if (challengeSaveSelectState[0x21] != 0) {
            fn_2_895F8(FALSE);
            fn_2_895F8(TRUE);
            challengeSaveSelectState[0x20] = 0;
            challengeSaveSelectState[0x21] = 0;
            challengeSaveSelectState[0x22] = 0;
        }
        break;
    }

    if (challengeSaveSelectState[0x0E] != 0 && challengeSaveSelectState[0x21] == 0) {
        challengeSaveSelectState[0x0E] = 0;
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
    }
}

// .text:0x000895F8 size:0x164 mapped:0x806C868C
s32 fn_2_895F8(u8 useSaved) {
    s32 result;
    s32 v = *(s32 *)(menuCursors + 0x54);
    s32 saved = *(s32 *)(challengeSaveSelectState + 0x1C);

    result = 0;
    v = useSaved ? saved : v;
    switch (challengeSaveSelectState[0x05]) {
    case 0:
        switch (v) {
        case 0:
            result = 0;
            break;
        case 5:
            result = 1;
            break;
        }
        break;
    case 1:
        switch (v) {
        case 1:
            result = 0;
            break;
        case 3:
            result = 1;
            break;
        case 4:
            result = 2;
            break;
        case 5:
            result = 3;
            break;
        }
        break;
    case 2:
        switch (v) {
        case 2:
            result = 0;
            break;
        case 3:
            result = 1;
            break;
        case 4:
            result = 2;
            break;
        case 5:
            result = 3;
            break;
        }
        break;
    case 3:
        switch (v) {
        case 1:
            result = 0;
            break;
        case 2:
            result = 1;
            break;
        case 3:
            result = 2;
            break;
        case 4:
            result = 3;
            break;
        case 5:
            result = 4;
            break;
        }
        break;
    }
    return result;
}

// .text:0x00089038 size:0x5C0 mapped:0x806C80CC
void fn_2_89038(DrawingSceneStruct *node) {
    s8 digits[3];
    s32 i;
    s32 j;
    s32 done;
    s32 total;
    s32 value;

    if (isEqual(challengeSaveSelectState[0x18], 0)) {
        for (i = 0; i < 3; i++) {
            if (lbl_80354768.occupied[i] != 0) {
                value = lbl_80354768.files[i]._43BC;
                digits[0] = value / 100;
                digits[1] = (value - digits[0] * 100) / 10;
                digits[2] = value - (u8)digits[0] * 100 - (u8)digits[1] * 10;
                for (j = 0; j < 3; j++) {
                    digitRecord(node, i, j)->flags |= UI_FLAG_VISIBLE;
                    digitRecord(node, i, j)->frame = 0;
                    load_Icon(node, 14 + i * 3 + j, 1, 13, digits[j]);
                    digitRecord(node, i, j)->playMode = UI_PLAY_FORWARD;
                }
                if (*(s32 *)(menuCursors + 0x50) == i) {
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 19;
                    sceneRecord(node, 7, i)->frame = 0;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                } else {
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 18;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                    if (lbl_80354768.files[i]._1606 == 0 ||
                        (lbl_80354768.files[i]._1606 != 0 && lbl_80354768.files[i]._441B != 0)) {
                        sceneRecord(node, 11, i)->frame = 0x1A0000;
                        sceneRecord(node, 11, i)->playMode = UI_PLAY_STOP;
                        if (lbl_80354768.files[i].currentShopItem != -1) {
                            sceneRecord(node, 50, i)->flags |= UI_FLAG_VISIBLE;
                            sceneRecord(node, 50, i)->frame = 0;
                            load_Icon(node, i + 50, 4, 100, lbl_80354768.files[i].currentShopItem);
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
            } else if (*(s32 *)(menuCursors + 0x50) == i) {
                sceneRecord(node, 7, i)->elementIndex = 19;
                sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
            }
        }
        challengeSaveSelectState[0x18] = 1;
        challengeSaveSelectState[0x19] = 1;
    }
    if (isEqual(challengeSaveSelectState[0x19], 1)) {
        done = 0;
        total = 0;
        for (i = 0; i < 3; i++) {
            if (lbl_80354768.occupied[i] != 0) {
                for (j = 0; j < 3; j++) {
                    total++;
                    done += isAnimDone(node, 14 + i * 3 + j, 21);
                }
                if (lbl_80354768.files[i]._1606 == 0 ||
                    (lbl_80354768.files[i]._1606 != 0 && lbl_80354768.files[i]._441B != 0)) {
                    if (*(s32 *)(menuCursors + 0x50) == i) {
                        total++;
                        done += isAnimDone(node, i + 11, 21);
                    }
                    if (lbl_80354768.files[i].currentShopItem != -1) {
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
            challengeSaveSelectState[0x18] = 0;
            challengeSaveSelectState[0x17] = 0;
            challengeSaveSelectState[0x19] = 0;
        }
    }
}

// .text:0x00088D90 size:0x2A8 mapped:0x806C7E24
void fn_2_88D90(DrawingSceneStruct *node) {
    s32 i;
    BOOL done;

    if (isEqual(challengeSaveSelectState[0x18], 0)) {
        sceneRecord(node, 0, 0)->frame = 0x190000;
        sceneRecord(node, 0, 0)->playMode = UI_PLAY_BACKWARD;
        for (i = 0; i < 3; i++) {
            sceneRecord(node, 4, i)->playMode = UI_PLAY_BACKWARD;
            if (lbl_80354768.occupied[i] != 0) {
                sceneRecord(node, 0xE, 3 * i)->playMode = UI_PLAY_BACKWARD;
                sceneRecord(node, 0xF, 3 * i)->playMode = UI_PLAY_BACKWARD;
                sceneRecord(node, 0x10, 3 * i)->playMode = UI_PLAY_BACKWARD;
                sceneRecord(node, 0x38, i)->playMode = UI_PLAY_BACKWARD;
                if (lbl_80354768.files[i]._1606 != 0 && lbl_80354768.files[i]._441B == 0) {
                    sceneRecord(node, 0x3B, i)->playMode = UI_PLAY_BACKWARD;
                } else {
                    sceneRecord(node, 0x17, i)->playMode = UI_PLAY_BACKWARD;
                    sceneRecord(node, 0xB, i)->frame = 0x160000;
                    sceneRecord(node, 0xB, i)->playMode = UI_PLAY_BACKWARD;
                    if (lbl_80354768.files[i].currentShopItem != -1) {
                        sceneRecord(node, 0x32, i)->playMode = UI_PLAY_BACKWARD;
                    }
                }
            }
        }
        challengeSaveSelectState[0x18] = 1;
        challengeSaveSelectState[0x19] = 1;
    }

    if (isEqual(challengeSaveSelectState[0x19], 1)) {
        done = maybeCheckAndResetGrapicsElement((MenuScene *)node, 0, 0) != 0;
        if ((sceneRecord(node, 0, 0)->frame >> 16) == 3) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        }
        if (done == TRUE) {
            *(u8 *)((u8 *)&Static_Stats_Tables + 0x48AF) = 1;
            challengeSaveSelectState[0x1A] = 1;
            challengeSaveSelectState[0x17] = 0;
            challengeSaveSelectState[0x18] = 0;
            challengeSaveSelectState[0x19] = 0;
        }
    }
}

// .text:0x000887F8 size:0x598 mapped:0x806C788C
void fn_2_887F8(DrawingSceneStruct *node) {
    s32 digits[3];
    s32 i;
    s32 j;
    s32 done;
    s32 total;
    s32 value;

    if (isEqual(challengeSaveSelectState[0x18], 0)) {
        fn_2_8A008(node);
        for (i = 0; i < 3; i++) {
            if (lbl_80354768.occupied[i] != 0) {
                if (*(s32 *)(menuCursors + 0x50) == i) {
                    value = lbl_80354768.files[i]._43BC;
                    digits[0] = value / 100;
                    digits[1] = (value - digits[0] * 100) / 10;
                    digits[2] = (value - digits[0] * 100) - digits[1] * 10;
                    for (j = 0; j < 3; j++) {
                        digitRecord(node, i, j)->flags |= UI_FLAG_VISIBLE;
                        digitRecord(node, i, j)->frame = 0;
                        load_Icon(node, 14 + i * 3 + j, 1, 13, digits[j]);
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
                if (lbl_80354768.files[i].currentShopItem != -1) {
                    sceneRecord(node, 50, i)->flags |= UI_FLAG_VISIBLE;
                    sceneRecord(node, 50, i)->frame = 0;
                    load_Icon(node, i + 50, 4, 100, lbl_80354768.files[i].currentShopItem);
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
        sceneRecord(node, 7, *(s32 *)(menuCursors + 0x50))->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 7, *(s32 *)(menuCursors + 0x50))->frame = 0;
        sceneRecord(node, 7, *(s32 *)(menuCursors + 0x50))->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 4, *(s32 *)(menuCursors + 0x50))->flags |= UI_FLAG_VISIBLE;
        challengeSaveSelectState[0x18] = 1;
        challengeSaveSelectState[0x19] = 1;
    }
    if (isEqual(challengeSaveSelectState[0x19], 1)) {
        done = 0;
        total = 0;
        for (i = 0; i < 3; i++) {
            if (lbl_80354768.occupied[i] != 0) {
                if (*(s32 *)(menuCursors + 0x50) == i) {
                    for (j = 0; j < 3; j++) {
                        total++;
                        done += isAnimDone(node, 14 + i * 3 + j, 21);
                    }
                }
                if (lbl_80354768.files[i].currentShopItem != -1) {
                    total++;
                    done += isAnimDone(node, i + 50, 10);
                } else {
                    total++;
                    done += isAnimDone(node, i + 53, 14);
                }
            }
        }
        if (done == total) {
            challengeSaveSelectState[0x18] = 0;
            challengeSaveSelectState[0x17] = 0;
            challengeSaveSelectState[0x19] = 0;
        }
    }
}

// .text:0x000883C8 size:0x430 mapped:0x806C745C
void fn_2_883C8(DrawingSceneStruct *node) {
    s32 i;
    s32 count;
    s32 total;

    if (isEqual(challengeSaveSelectState[0x18], 0) && (s8)challengeSaveSelectState[0x0D] != *(s32 *)(menuCursors + 0x50)) {
        for (i = 0; i < 3; i++) {
            if (lbl_80354768.occupied[i] != 0) {
                if (*(s32 *)(menuCursors + 0x50) == i) {
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 0x13;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                    if (lbl_80354768.files[i]._1606 == 0 ||
                        (lbl_80354768.files[i]._1606 != 0 && lbl_80354768.files[i]._441B != 0)) {
                        sceneRecord(node, 0xB, i)->frame = 0x1A0000;
                        sceneRecord(node, 0xB, i)->playMode = UI_PLAY_BACKWARD;
                    }
                } else if ((s8)challengeSaveSelectState[0x0D] == i && i != (s8)challengeSaveSelectState[0x0F]) {
                    sceneRecord(node, 4, i)->playMode = UI_PLAY_FORWARD;
                    sceneRecord(node, 7, i)->elementIndex = 0x12;
                    sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
                    if (lbl_80354768.files[i]._1606 == 0 ||
                        (lbl_80354768.files[i]._1606 != 0 && lbl_80354768.files[i]._441B != 0)) {
                        sceneRecord(node, 0xB, i)->frame = 0x160000;
                        sceneRecord(node, 0xB, i)->playMode = UI_PLAY_FORWARD;
                    }
                }
            } else if (*(s32 *)(menuCursors + 0x50) == i) {
                sceneRecord(node, 7, i)->elementIndex = 0x13;
                sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
            } else {
                sceneRecord(node, 7, i)->elementIndex = 0x12;
                sceneRecord(node, 7, i)->playMode = UI_PLAY_FORWARD;
            }
        }
        challengeSaveSelectState[0x18] = 1;
        challengeSaveSelectState[0x19] = 1;
    }

    if (isEqual(challengeSaveSelectState[0x19], 1) && (s8)challengeSaveSelectState[0x0D] != *(s32 *)(menuCursors + 0x50)) {
        count = 0;
        total = 0;
        for (i = 0; i < 3; i++) {
            if (lbl_80354768.occupied[i] != 0) {
                if (*(s32 *)(menuCursors + 0x50) == i) {
                    if (lbl_80354768.files[i]._1606 == 0 ||
                        (lbl_80354768.files[i]._1606 != 0 && lbl_80354768.files[i]._441B != 0)) {
                        total++;
                        count += maybeCheckAndResetGrapicsElement((MenuScene *)node, i + 0xB, 0x16) != 0;
                    }
                } else if ((s8)challengeSaveSelectState[0x0D] == i && i != (s8)challengeSaveSelectState[0x0F]) {
                    if (lbl_80354768.files[i]._1606 == 0 ||
                        (lbl_80354768.files[i]._1606 != 0 && lbl_80354768.files[i]._441B != 0)) {
                        total++;
                        count += maybeCheckAndResetGrapicsElement((MenuScene *)node, i + 0xB, 0x1A) != 0;
                    }
                }
            }
        }
        if (count == total) {
            challengeSaveSelectState[0x0D] = *(s32 *)(menuCursors + 0x50);
            challengeSaveSelectState[0x17] = 0;
            challengeSaveSelectState[0x18] = 0;
            challengeSaveSelectState[0x19] = 0;
        }
    }
}

// .text:0x00088250 size:0x178 mapped:0x806C72E4

void fn_2_88250(DrawingSceneStruct *node) {
    if (isEqual(challengeSaveSelectState[0x18], 0)) {
        sceneRecord(node, 7, (s8)challengeSaveSelectState[0xF])->elementIndex = 0x14;
        sceneRecord(node, 7, (s8)challengeSaveSelectState[0xF])->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 7, (s8)challengeSaveSelectState[0xF])->frame = 0;
        sceneRecord(node, 7, (s8)challengeSaveSelectState[0xF])->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 7, *(s32 *)(menuCursors + 0x50))->elementIndex = 0x13;
        sceneRecord(node, 7, *(s32 *)(menuCursors + 0x50))->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 0x42, (s8)challengeSaveSelectState[0xF])->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 0x42, (s8)challengeSaveSelectState[0xF])->playMode = UI_PLAY_FORWARD;
        challengeSaveSelectState[0x18] = 1;
        challengeSaveSelectState[0x19] = 1;
    }
    if (isEqual(challengeSaveSelectState[0x19], 1)) {
        challengeSaveSelectState[0x17] = 0;
        challengeSaveSelectState[0x18] = 0;
        challengeSaveSelectState[0x19] = 0;
    }
}

// .text:0x00087FB0 size:0x2A0 mapped:0x806C7044
void fn_2_87FB0(DrawingSceneStruct *node) {
    s32 i;
    s32 count;
    s32 total;

    if (isEqual(challengeSaveSelectState[0x18], 0)) {
        fn_2_8A008(node);
        sceneRecord(node, 7, (s8)challengeSaveSelectState[0x10])->elementIndex = 0x12;
        sceneRecord(node, 7, (s8)challengeSaveSelectState[0x10])->frame = 0;
        sceneRecord(node, 7, (s8)challengeSaveSelectState[0x10])->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 7, *(s32 *)(menuCursors + 0x50))->elementIndex = 0x12;
        sceneRecord(node, 7, *(s32 *)(menuCursors + 0x50))->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 4, (s8)challengeSaveSelectState[0x10])->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 0x42, (s8)challengeSaveSelectState[0x10])->flags &= ~UI_FLAG_VISIBLE;
        challengeSaveSelectState[0x18] = 1;
        challengeSaveSelectState[0xD] = challengeSaveSelectState[0x10];
        *(s32 *)(menuCursors + 0x50) = (s8)challengeSaveSelectState[0x10];
        ((s8 *)challengeSaveSelectState)[0x10] = -1;
        challengeSaveSelectState[0x19] = 1;
    }

    if (isEqual(challengeSaveSelectState[0x19], 1)) {
        count = 0;
        total = 0;
        for (i = 0; i < 3; i++) {
            if (lbl_80354768.occupied[i] != 0) {
                if (lbl_80354768.files[i].currentShopItem != -1) {
                    total++;
                    count += maybeCheckAndResetGrapicsElement((MenuScene *)node, i + 0x32, 10) != 0;
                } else if (lbl_80354768.files[i]._1606 == 0) {
                    total++;
                    count += maybeCheckAndResetGrapicsElement((MenuScene *)node, i + 0x35, 0xE) != 0;
                }
            }
        }
        if (count == total) {
            sceneRecord(node, 7, *(s32 *)(menuCursors + 0x50))->elementIndex = 0x13;
            sceneRecord(node, 7, *(s32 *)(menuCursors + 0x50))->playMode = UI_PLAY_FORWARD;
            challengeSaveSelectState[0x17] = 0;
            challengeSaveSelectState[0x18] = 0;
            challengeSaveSelectState[0x19] = 0;
        }
    }
}

// .text:0x00087998 size:0x618 mapped:0x806C6A2C
void fn_2_87998(DrawingSceneStruct *node) {
    u8 digits[3];
    s32 done;
    s32 total;
    s32 i;
    s32 j;
    s32 value;

    if (isEqual(challengeSaveSelectState[0x18], 0)) {
        fn_2_8A008(node);
        for (i = 0; i < 3; i++) {
            if (lbl_80354768.occupied[i] != 0) {
                if (*(s32 *)(menuCursors + 0x50) == i) {
                    sceneRecord(node, 56, i)->flags |= UI_FLAG_VISIBLE;
                    load_Icon(node, i + 56, 1, 5, i);
                    value = lbl_80354768.files[i]._43BC;
                    digits[0] = value / 100;
                    digits[1] = (value - digits[0] * 100) / 10;
                    digits[2] = (value - digits[0] * 100) - digits[1] * 10;
                    for (j = 0; j < 3; j++) {
                        digitRecord(node, i, j)->flags |= UI_FLAG_VISIBLE;
                        digitRecord(node, i, j)->frame = 0;
                        load_Icon(node, 14 + i * 3 + j, 1, 13, digits[j]);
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
                if ((lbl_80354768.files[i].currentShopItem == -1 && lbl_80354768.files[i]._1606 == 0) ||
                    (lbl_80354768.files[i].currentShopItem == -1 && lbl_80354768.files[i]._1606 != 0 &&
                     lbl_80354768.files[i]._441B != 0)) {
                    sceneRecord(node, 53, i)->frame = 0;
                    sceneRecord(node, 53, i)->playMode = UI_PLAY_FORWARD;
                }
            }
        }
        sceneRecord(node, 7, (s8)challengeSaveSelectState[0x10])->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 7, (s8)challengeSaveSelectState[0x10])->frame = 0;
        sceneRecord(node, 7, (s8)challengeSaveSelectState[0x10])->playMode = UI_PLAY_FORWARD;
        sceneRecord(node, 4, (s8)challengeSaveSelectState[0x10])->flags |= UI_FLAG_VISIBLE;
        sceneRecord(node, 66, (s8)challengeSaveSelectState[0x10])->flags &= ~UI_FLAG_VISIBLE;
        ((s8 *)challengeSaveSelectState)[0x10] = -1;
        challengeSaveSelectState[0x18] = 1;
        challengeSaveSelectState[0x19] = 1;
    }
    if (isEqual(challengeSaveSelectState[0x19], 1)) {
        done = 0;
        total = 0;
        for (i = 0; i < 3; i++) {
            if (lbl_80354768.occupied[i] != 0) {
                if (*(s32 *)(menuCursors + 0x50) == i) {
                    if (lbl_80354768.files[i]._1606 == 0 ||
                        (lbl_80354768.files[i]._1606 != 0 && lbl_80354768.files[i]._441B != 0)) {
                        total++;
                        done += isAnimDone(node, i + 11, 21);
                    }
                    for (j = 0; j < 3; j++) {
                        total++;
                        done += isAnimDone(node, 14 + i * 3 + j, 21);
                    }
                }
                if (lbl_80354768.files[i].currentShopItem != -1) {
                    total++;
                    done += isAnimDone(node, i + 50, 10);
                }
                if ((lbl_80354768.files[i].currentShopItem == -1 && lbl_80354768.files[i]._1606 == 0) ||
                    (lbl_80354768.files[i].currentShopItem == -1 && lbl_80354768.files[i]._1606 != 0 &&
                     lbl_80354768.files[i]._441B != 0)) {
                    total++;
                    done += isAnimDone(node, i + 53, 14);
                }
            }
        }
        if (done == total) {
            challengeSaveSelectState[0x18] = 0;
            challengeSaveSelectState[0x17] = 0;
            challengeSaveSelectState[0x19] = 0;
        }
    }
}

// .text:0x0008782C size:0x16C mapped:0x806C68C0
void fn_2_8782C(void) {
    u32 *tbl;
    int i;
    void *layout;
    void *geo;
    void *tex;

    lbl_2_bss_340140->actorCount = 0;
    tbl = *(u32 **)((u8 *)lbl_2_bss_340140 + 0x2D9C);
    for (i = 0; i < 15; i++) {
        *(u32 *)((u8 *)lbl_2_bss_340140 + 0x2DA0 + i * 4) = (u32)tbl + tbl[i];
    }
    i++;
    *(u32 *)(lbl_2_bss_34009C + 0x64) = (u32)tbl + tbl[i];
    i++;
    *(u32 *)(lbl_2_bss_34009C + 0x68) = (u32)tbl + tbl[i];

    for (i = 0; i < 5; i++) {
        layout = ((ModelSlot *)lbl_2_bss_340140->sources)[i].layout;
        geo = ((ModelSlot *)lbl_2_bss_340140->sources)[i].geo;
        tex = ((ModelSlot *)lbl_2_bss_340140->sources)[i].tex;
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        convertTextureHeader(tex);
        UpdateTexturePalettePointers(geo, tex);
    }
    convertTextureHeader(*(void **)(lbl_2_bss_34009C + 0x64));
    convertTextureHeader(*(void **)(lbl_2_bss_34009C + 0x68));
}
