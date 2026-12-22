#include "menus/system/menu_boot.h"

#include "Dolphin/pad.h"
#include "static/UnknownHomes_Static.h"
#include "main/file/dvdsys.h"
#include "main/file/disk_read.h"
#include "main/file/dvd_cancel.h"
#include "menus/system/yd_step.h"
#include "main/system/scene_task_list.h"
#include "main/frontend/game_set_up_step.h"
#include "menus/system/menu_screen.h"
#include "main/file/assets.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_menu_boot
#include "header_rep_data.h"
#include "main/system/system_state.h"

extern Text00110Ctl *menuControlVariables;
extern GameSetUpStep gameSetUpStep;
extern u32 lbl_803CB750;
/* Commons. The tick is the object's first common, so mwld gives it the size of
 * both (4 + 0x1188) and puts the unreferenced block after that. */
u8 lbl_2_bss_C7D0[0x1188];
u32 lbl_2_bss_B644;
static u8 lbl_2_bss_8[0x10];
static DrawingSceneStruct *stadiumLoadQueue;
static u8 lbl_2_bss_0[4];

s32 loadStadiumFileAsync(u8 a, u8 b);
void cancelStadiumFileLoad(void);
void startAudioFileLoaderTask(s32 arg, void *fn);
void calcSaveFileSize(void);
void setStickDeadZone(s32 a, s32 b);
u32 OSGetTick(void);
void sndVolume(u8 volume, u16 time, u8 volGroup);

AssetLoadInstructions rosterFileDescriptorMenus = { ASSET_DATA_CHARACTER_STATS_AND_LINEUPS };

#define OBJ_U8(obj, off) (*((u8 *)(obj) + (off)))
#define NODE_U16(node, off) (*(u16 *)((u8 *)(node) + (off)))
#define CURSOR_WRAP(x) ((x) % 32)

// .text:0x00000A14 size:0x5C mapped:0x8063FAA8
void menuRel_startInputTasks(void) {
    insertSceneTask(menuInput_latchTriggers, 0x1000);
    insertSceneTask(menuInput_clearLatchedTriggers, 0xF000);
    menuControlVariables->currentState = 0;
    menuControlVariables->currentScreen = MENU_SCREEN_NONE;
}

// .text:0x00000978 size:0x9C mapped:0x8063FA0C
void menuRel_startScreenDispatch(void) {
    u8 screen = lbl_80366158.menuEntry;

    insertSceneTask(currentScreenFunctionChooser, 0x2000);
    switch (screen) {
    case MENU_ENTRY_PROGRESSIVE_SCAN:
        changeScreenVariables(MENU_SCREEN_PROGRESSIVE_SCAN);
        break;
    case MENU_ENTRY_AFTER_MATCH:
        changeScreenVariables(MENU_SCREEN_AFTER_MATCH);
        break;
    case MENU_ENTRY_UNUSED_2:
        break;
    case MENU_ENTRY_AFTER_DEMO:
        changeScreenVariables(MENU_SCREEN_TITLE);
        break;
    case MENU_ENTRY_UNUSED_8:
        break;
    case MENU_ENTRY_BOOT:
        changeScreenVariables(MENU_SCREEN_TITLE);
        break;
    default:
        break;
    }
    lbl_80366158.menuEntry = MENU_ENTRY_AFTER_MATCH;
}

// .text:0x00000940 size:0x38 mapped:0x8063F9D4
void menuRel_waitForExit(void) {
    if (menuControlVariables->unk00 == MENU_REL_STEP_EXIT) {
        removeCurrentDrawingItem();
    }
}

// .text:0x00000794 size:0x1AC mapped:0x8063F828
void menuRel_mainStep(void) {
    DrawingSceneStruct *node = currentDrawingItem;

    switch (menuControlVariables->unk00) {
    case MENU_REL_STEP_INIT:
        *(s16 *)((u8 *)node + 0x10) = 0;
        menuRel_startInputTasks();
        insertSceneTask(menuRel_waitForExit, 0x100);
        menuControlVariables->unk00++;
        break;
    case MENU_REL_STEP_STARTED:
        menuControlVariables->unk00 = MENU_REL_STEP_START_SCREENS;
        break;
    case MENU_REL_STEP_START_SCREENS:
        menuRel_startScreenDispatch();
        menuControlVariables->unk00 = MENU_REL_STEP_RUNNING;
        /* fall through */
    case MENU_REL_STEP_RUNNING:
        if (*(s16 *)((u8 *)node + 0x10) == 0) {
            break;
        }
        menuControlVariables->unk00 = MENU_REL_STEP_EXIT;
        /* fall through */
    case MENU_REL_STEP_EXIT:
        node->currentDrawingItem->state = *(s16 *)((u8 *)node + 0x10);
        removeCurrentDrawingItem();
        break;
    default:
        break;
    }
}

// .text:0x00000708 size:0x8C mapped:0x8063F79C
void menuRel_init(void) {
    DrawingSceneStruct *node = currentDrawingItem;

    lbl_803CB750 += OSGetTick();
    calcSaveFileSize();
    setStickDeadZone(0x10, 0x1E);
    menuControlVariables->unk00 = MENU_REL_STEP_INIT;
    NODE_U16(node, 0x14) = 0;
    insertSceneTask(menuInput_updatePortInputs, 0x1000);
    currentDrawingItem->func = menuRel_bootStep;
}

// .text:0x00000664 size:0xA4 mapped:0x8063F6F8
void menuInput_updatePortInputs(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gameSetUpStep.preventCursorMovement[i] == 1 || Static_Stats_Tables.playerNumberByPort[i] == -1) {
            Static_Stats_Tables.controllerInputs[i].currentHeldInput = 0;
            Static_Stats_Tables.controllerInputs[i].newInput = 0;
            Static_Stats_Tables.controllerInputs[i].processedInput = 0;
        } else {
            Static_Stats_Tables.controllerInputs[i].currentHeldInput = g_PadInput[Static_Stats_Tables.playerNumberByPort[i]].hold;
            Static_Stats_Tables.controllerInputs[i].newInput = g_PadInput[Static_Stats_Tables.playerNumberByPort[i]].trg;
            Static_Stats_Tables.controllerInputs[i].processedInput = g_PadInput[Static_Stats_Tables.playerNumberByPort[i]].rep;
        }
    }
}

// .text:0x00000554 size:0x110 mapped:0x8063F5E8
void menuRel_bootStep(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    u16 state = NODE_U16(node, 0x14);

    switch (state) {
    case 0:
        lbl_2_bss_B644 = OSGetTick();
        startAudioFileLoaderTask(2, (void *)loadMenuAudioGroup);
        NODE_U16(node, 0x14) = 1;
        /* fall through */
    case 1:
        if (*(s16 *)((u8 *)currentDrawingItem + 0x10) != 0) {
            sndVolume(0x7F, 0xA, 0xFF);
            NODE_U16(node, 0x14) = 2;
        } else {
            break;
        }
        /* fall through */
    case 2:
        ARAMTransfer(&rosterFileDescriptorMenus, (s32)&Static_Stats_Tables, 1, 0);
        NODE_U16(node, 0x14) = 3;
        break;
    case 3:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            node->func = menuRel_mainStep;
            stadiumLoadQueue = insertSceneTask(stadiumLoadQueue_update, 0x8000);
        }
        break;
    default:
        break;
    }
}

// .text:0x00000510 size:0x44 mapped:0x8063F5A4
u8 stadiumLoadQueue_pop(u8 *obj) {
    u8 next;

    if (OBJ_U8(obj, 0x16) == OBJ_U8(obj, 0x15)) {
        return 0;
    }
    next = CURSOR_WRAP(OBJ_U8(obj, 0x16) + 1);
    OBJ_U8(obj, 0x16) = next;
    return (obj + OBJ_U8(obj, 0x16))[0x17];
}

// .text:0x000004C4 size:0x4C mapped:0x8063F558
s32 stadiumLoadQueue_push(u8 *obj, u8 value) {
    u8 next = CURSOR_WRAP(OBJ_U8(obj, 0x15) + 1);

    if (next == OBJ_U8(obj, 0x16)) {
        return 0;
    }
    OBJ_U8(obj, 0x15) = next;
    (obj + OBJ_U8(obj, 0x15))[0x17] = value;
    return 1;
}

// .text:0x00000374 size:0x150 mapped:0x8063F408
void stadiumLoadQueue_update(void) {
    u8 *node = (u8 *)currentDrawingItem;
    u8 next;

    switch (OBJ_U8(node, 0x14)) {
    case 0:
        OBJ_U8(node, 0x14) = stadiumLoadQueue_pop(node);
        break;
    case 1:
        if (loadStadiumFileAsync(g_d_GameSettings.StadiumID, g_d_GameSettings.miniGameStadiumIndicator) == 0) {
            break;
        }
        next = stadiumLoadQueue_pop(node);
        OBJ_U8(node, 0x14) = next;
        if (next != 2) {
            break;
        }
        /* fall through */
    case 2:
        cancelStadiumFileLoad();
        OBJ_U8(node, 0x14) = stadiumLoadQueue_pop(node);
        break;
    default:
        break;
    }
}

// .text:0x00000328 size:0x4C mapped:0x8063F3BC
void stadiumLoadQueue_pushLoad(void) {
    stadiumLoadQueue_push((u8 *)stadiumLoadQueue, 1);
}

// .text:0x000002DC size:0x4C mapped:0x8063F370
void stadiumLoadQueue_pushUnload(void) {
    stadiumLoadQueue_push((u8 *)stadiumLoadQueue, 2);
}

// .text:0x000002D8 size:0x4 mapped:0x8063F36C
void fn_2_2D8(void) {
}

// .text:0x000001A8 size:0x130 mapped:0x8063F23C
s32 menuInput_getDirection(u8 index, u8 mode, u16 mask) {
    u16 value = 0;
    s32 result = -1;

    switch (mode) {
    case 0:
        value = g_PadInput[index].hold;
        break;
    case 1:
        value = menuControlVariables->slots[index];
        break;
    case 2:
        value = g_PadInput[index].rep;
        break;
    }
    value &= mask;
    if (mode == 1) {
        menuControlVariables->flags10 |= (1 << index);
    }
    if (value & PAD_BUTTON_A) {
        result = 4;
    } else if (value & PAD_BUTTON_B) {
        result = 5;
    } else if (value & PAD_BUTTON_UP) {
        result = 0;
    } else if (value & PAD_BUTTON_DOWN) {
        result = 1;
    } else if (value & PAD_BUTTON_LEFT) {
        result = 2;
    } else if (value & PAD_BUTTON_RIGHT) {
        result = 3;
    } else if (value & PAD_TRIGGER_L) {
        result = 6;
    } else if (value & PAD_TRIGGER_R) {
        result = 7;
    }
    return result;
}

// .text:0x00000160 size:0x48 mapped:0x8063F1F4
void menuInput_latchTriggers(void) {
    Text00110Ctl *ctl = menuControlVariables;

    ctl->slots[0] |= g_PadInput[0].trg;
    menuControlVariables->slots[1] |= g_PadInput[1].trg;
    menuControlVariables->flags10 = 0;
}

// .text:0x00000110 size:0x50 mapped:0x8063F1A4
void menuInput_clearLatchedTriggers(void) {
    u8 i;

    for (i = 0; i < 2; i++) {
        if (menuControlVariables->flags10 & (1 << i)) {
            menuControlVariables->slots[i] = 0;
        }
    }
}
