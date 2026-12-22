#define SQRT2_LINKAGE static
#include "menus/system/menu_tables.h"
#include "menus/system/menu_work_buffer.h"
#include "menus/dictionary/dictionary.h"
#include "game/UnknownHomes_Game.h"
#include "static/menu_control.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "menus/challenge/challenge_window_ui.h"
#include "Dolphin/GX/GXPixel.h"
#include "main/ui/File_0x80035838.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034e20.h"
#include "main/file/dvdsys.h"
#include "HugeAnimStruct.h"
#include "menus/system/menu_screen.h"
#include "menus/system/yd_step.h"
#include "main/ui/scene_transition.h"
#include "main/frontend/menu_header.h"

// Local prototypes and externs for symbols owned by other units.
extern menuControlStruct *menuControlVariables;
extern MenuWorkBuffer *menuWork;
extern u8 lbl_2_bss_9E08[];
extern u8 challengeMapTexturesFileDescriptor[];
extern u8 skyPanoramaFileDescriptorChallengeMap[];
extern u8 cardCheck[];
extern int menuCursors[];
extern u8 menuNumber[];
extern u8 menuHeaderScreens[];
static u8 dictionaryDebugDrawEnabled[0x358];

// Common .bss owned by this TU (0x33FB4C-0x33FBF0), emitted in reverse
// definition order. mwld inflates the first to 0x80 = 0x5C + 0x24, so the
// two are one object's; challenge_save_select.c reads them but cannot be the owner,
// since -common on would also make its lbl_2_bss_9E08 (read here) common.
u8 challengeSaveSelectState[0x24];
u8 challengeSaveSelectMessageBox[0x5C]; // a MessageBoxOwner

void fn_2_52690(void);
void fn_80035B50(int arg0);
void changeMenuScreen(u16 screen);
void changeScene(u8 request, u16 duration);
void menuTables_reset(void);
void initMenuHeaderScene(void);
void dictionary_updateUITask(void);
void fn_2_1FFC4(s32 arg);
void fn_2_1FF10(s32 arg);
void fn_2_1FF14(s32 arg);
void fn_2_1FF0C(s32 arg);
void menuCamera_snapToPreset(void);
void addMenuDrawCallback(void);
void addSceneElements(void *item, const void *data);
void removeSceneElements(void *item);
void fn_8000F8F4(void *item);

extern SmallMenuTable *smallMenuTable;
extern LargeMenuTable *largeMenuTable;

// .text:0x00054890 size:0x124 mapped:0x80693924
void dictionary_openUI(void) {
    MenuTableTask *item;

    menuNumber[0] = MENU_HEADER_DICTIONARY;
    menuNumber[9] = menuNumber[8];
    menuNumber[8] = *(u16 *)(menuHeaderScreens + 0x5C8);
    insertSceneTask(initMenuHeaderScene, 0);
    item = (MenuTableTask *)insertSceneTask(dictionary_updateUITask, 0);
    item->state = 0;
    item->_1E = 0;

    largeMenuTable_addEntries(dictionaryRowLayout, ARRAY_COUNT(dictionaryRowLayout));

    largeMenuTable->flags[MENU_REQUEST_INIT][0] = 1;
    largeMenuTable->flags[MENU_REQUEST_INIT][1] = 1;
    largeMenuTable->flags[MENU_REQUEST_INIT][2] = 1;
    largeMenuTable->flags[MENU_REQUEST_INIT][3] = 1;
    largeMenuTable->flags[MENU_REQUEST_INIT][6] = 1;
}

// .text:0x00054874 size:0x1C mapped:0x80693908
void fn_2_54874(void) {
    menuWork->_197754 = 0;
}

// .text:0x00054848 size:0x2C mapped:0x806938DC
void fn_2_54848(void) {
    menuWork->_197754 = 1;
    menuWork->_197752 = 10;
}

// .text:0x00054844 size:0x4 mapped:0x806938D8
void fn_2_54844(void) {
    return;
}

static inline void clearTableEntry(MenuEntry *entry) {
    entry->update = NULL;
    entry->state = 0;
    entry->timer = 0;
    entry->index = 0;
    entry->slot = 0;
    entry->row = 0;
    entry->group = 0;
    entry->handle = 0;
    entry->alpha = 0;
    entry->textChannel = 0;
}

// .text:0x00054474 size:0x3D0 mapped:0x80693508
void menuTables_reset(void) {
    MenuEntry *entry;
    s32 i;
    s32 j;

    for (i = 0; i < LARGE_MENU_GROUPS; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            entry = &largeMenuTable->entries[i][j];
            clearTableEntry(entry);
        }
    }
    for (i = 0; i < SMALL_MENU_GROUPS; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            entry = &smallMenuTable->entries[i][j];
            clearTableEntry(entry);
        }
    }
}

// .text:0x00054354 size:0x120 mapped:0x806933E8
void largeMenuTable_addEntries(void *srcv, s32 count) {
    MenuEntryDef *src = (MenuEntryDef *)srcv;
    s32 k;

    for (k = 0; k < count; k++) {
        MenuEntry *dst = &largeMenuTable->entries[src[k].group][src[k].slot];
        dst->update = src[k].update;
        dst->slot = src[k].slot;
        dst->row = src[k].row;
        dst->group = src[k].group;
        dst->handle = src[k].handle;
        dst->index = src[k].index;
    }
}

// .text:0x00054234 size:0x120 mapped:0x806932C8
void smallMenuTable_addEntries(void *srcv, s32 count) {
    MenuEntryDef *src = (MenuEntryDef *)srcv;
    s32 k;

    for (k = 0; k < count; k++) {
        MenuEntry *dst = &smallMenuTable->entries[src[k].group][src[k].slot];
        dst->update = src[k].update;
        dst->slot = src[k].slot;
        dst->row = src[k].row;
        dst->group = src[k].group;
        dst->handle = src[k].handle;
        dst->index = src[k].index;
    }
}

// .text:0x00054120 size:0x114 mapped:0x806931B4
void largeMenuTable_clearFlags(void) {
    s32 i;

    for (i = 0; i < LARGE_MENU_GROUPS; i++) {
        largeMenuTable->flags[MENU_REQUEST_INIT][i] = 0;
        largeMenuTable->flags[MENU_REQUEST_SHOW][i] = 0;
        largeMenuTable->flags[2][i] = 0;
        largeMenuTable->flags[MENU_REQUEST_RELOAD][i] = 0;
        largeMenuTable->flags[4][i] = 0;
        largeMenuTable->flags[5][i] = 0;
        largeMenuTable->flags[MENU_REQUEST_REFRESH][i] = 0;
        largeMenuTable->flags[7][i] = 0;
        largeMenuTable->flags[MENU_REQUEST_HIDE][i] = 0;
        largeMenuTable->flags[9][i] = 0;
        largeMenuTable->flags[10][i] = 0;
        largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][i] = 0;
        largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][i] = 0;
    }
}

// .text:0x0005400C size:0x114 mapped:0x806930A0
void smallMenuTable_clearFlags(void) {
    s32 i;

    for (i = 0; i < SMALL_MENU_GROUPS; i++) {
        smallMenuTable->flags[MENU_REQUEST_INIT][i] = 0;
        smallMenuTable->flags[MENU_REQUEST_SHOW][i] = 0;
        smallMenuTable->flags[2][i] = 0;
        smallMenuTable->flags[MENU_REQUEST_RELOAD][i] = 0;
        smallMenuTable->flags[4][i] = 0;
        smallMenuTable->flags[5][i] = 0;
        smallMenuTable->flags[MENU_REQUEST_REFRESH][i] = 0;
        smallMenuTable->flags[7][i] = 0;
        smallMenuTable->flags[MENU_REQUEST_HIDE][i] = 0;
        smallMenuTable->flags[9][i] = 0;
        smallMenuTable->flags[10][i] = 0;
        smallMenuTable->flags[MENU_REQUEST_PAGE_LEFT][i] = 0;
        smallMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][i] = 0;
    }
}

// .text:0x00053F88 size:0x84 mapped:0x8069301C
void largeMenuTable_updateEntries(void *arg) {
    s32 i;
    s32 j;

    for (i = 0; i < LARGE_MENU_GROUPS; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            MenuEntry *entry = &largeMenuTable->entries[i][j];
            if (entry->update != NULL) {
                entry->update(arg, entry);
            }
        }
    }
}

// .text:0x00053F04 size:0x84 mapped:0x80692F98
void smallMenuTable_updateEntries(void *arg) {
    s32 i;
    s32 j;

    for (i = 0; i < SMALL_MENU_GROUPS; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            MenuEntry *entry = &smallMenuTable->entries[i][j];
            if (entry->update != NULL) {
                entry->update(arg, entry);
            }
        }
    }
}

#define ENTRY_OBJECT(scene, entry) \
    ((UIRecord *)graphicsRelatedArray[((MenuTableTask *)(scene))->firstHandle + (entry)->handle].object)

// .text:0x00053DF8 size:0x10C mapped:0x80692E8C
void largeMenuTable_hideEntries(void *arg) {
    MenuEntry *entry;
    s32 i;
    s32 j;

    for (i = 0; i < LARGE_MENU_GROUPS; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            entry = &largeMenuTable->entries[i][j];
            if (entry->update != NULL) {
                ENTRY_OBJECT(arg, entry)->playMode = UI_PLAY_STOP;
                ENTRY_OBJECT(arg, entry)->flags &= ~UI_FLAG_VISIBLE;
            }
        }
    }
}

// .text:0x00053CEC size:0x10C mapped:0x80692D80
void smallMenuTable_hideEntries(void *arg) {
    MenuEntry *entry;
    s32 i;
    s32 j;

    for (i = 0; i < SMALL_MENU_GROUPS; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            entry = &smallMenuTable->entries[i][j];
            if (entry->update != NULL) {
                ENTRY_OBJECT(arg, entry)->playMode = UI_PLAY_STOP;
                ENTRY_OBJECT(arg, entry)->flags &= ~UI_FLAG_VISIBLE;
            }
        }
    }
}

// .text:0x00053BC8 size:0x124 mapped:0x80692C5C
s16 largeMenuTable_getRequestedState(void *arg) {
    s32 result = ENTRY_STATE_NONE;
    MenuEntry *entry = arg;

    if (largeMenuTable->flags[MENU_REQUEST_INIT][entry->group] != 0) {
        result = ENTRY_STATE_INIT;
    } else if (largeMenuTable->flags[MENU_REQUEST_SHOW][entry->group] != 0) {
        result = ENTRY_STATE_SHOW;
    } else if (largeMenuTable->flags[MENU_REQUEST_HIDE][entry->group] != 0) {
        result = ENTRY_STATE_HIDE;
    } else if (largeMenuTable->flags[2][entry->group] != 0) {
        result = 0x17;
    } else if (largeMenuTable->flags[MENU_REQUEST_RELOAD][entry->group] != 0) {
        result = ENTRY_STATE_RELOAD;
    } else if (largeMenuTable->flags[4][entry->group] != 0) {
        result = 0xB;
    } else if (largeMenuTable->flags[5][entry->group] != 0) {
        result = 0xE;
    } else if (largeMenuTable->flags[MENU_REQUEST_REFRESH][entry->group] != 0) {
        result = ENTRY_STATE_REFRESH;
    } else if (largeMenuTable->flags[7][entry->group] != 0) {
        result = 0x14;
    } else if (largeMenuTable->flags[9][entry->group] != 0) {
        result = 0x18;
    } else if (largeMenuTable->flags[10][entry->group] != 0) {
        result = 0x1B;
    } else if (largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][entry->group] != 0) {
        result = ENTRY_STATE_PAGE_LEFT;
    } else if (largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][entry->group] != 0) {
        result = ENTRY_STATE_PAGE_RIGHT;
    }
    return result;
}

// .text:0x00053AA4 size:0x124 mapped:0x80692B38
s16 smallMenuTable_getRequestedState(void *arg) {
    s32 result = ENTRY_STATE_NONE;
    MenuEntry *entry = arg;

    if (smallMenuTable->flags[MENU_REQUEST_INIT][entry->group] != 0) {
        result = ENTRY_STATE_INIT;
    } else if (smallMenuTable->flags[MENU_REQUEST_SHOW][entry->group] != 0) {
        result = ENTRY_STATE_SHOW;
    } else if (smallMenuTable->flags[MENU_REQUEST_HIDE][entry->group] != 0) {
        result = ENTRY_STATE_HIDE;
    } else if (smallMenuTable->flags[2][entry->group] != 0) {
        result = 0x17;
    } else if (smallMenuTable->flags[MENU_REQUEST_RELOAD][entry->group] != 0) {
        result = ENTRY_STATE_RELOAD;
    } else if (smallMenuTable->flags[4][entry->group] != 0) {
        result = 0xB;
    } else if (smallMenuTable->flags[5][entry->group] != 0) {
        result = 0xE;
    } else if (smallMenuTable->flags[MENU_REQUEST_REFRESH][entry->group] != 0) {
        result = ENTRY_STATE_REFRESH;
    } else if (smallMenuTable->flags[7][entry->group] != 0) {
        result = 0x14;
    } else if (smallMenuTable->flags[9][entry->group] != 0) {
        result = 0x18;
    } else if (smallMenuTable->flags[10][entry->group] != 0) {
        result = 0x1B;
    } else if (smallMenuTable->flags[MENU_REQUEST_PAGE_LEFT][entry->group] != 0) {
        result = ENTRY_STATE_PAGE_LEFT;
    } else if (smallMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][entry->group] != 0) {
        result = ENTRY_STATE_PAGE_RIGHT;
    }
    return result;
}

// .text:0x0005389C size:0x208 mapped:0x80692930
void dictionary_updateUITask(void) {
    MenuTableTask *item = (MenuTableTask *)currentDrawingItem;

    switch (item->state) {
    case 0:
        addSceneElements(item, dictionaryUIRecords);
        item->state = 1;
        item->_18 = 0;
        break;
    case 1:
        break;
    }

    largeMenuTable_updateEntries(item);

    largeMenuTable_clearFlags();

    if (largeMenuTable->closeRequested != FALSE) {
        fn_8000F8F4(item);
        text_freeAllBlocks();
        removeSceneElements(item);
        removeCurrentDrawingItem();
        item->state = 0;
        item->_1E = 0;
        largeMenuTable->closeRequested = FALSE;
    }
}

#define ACTIVE_BUTTONS (g_PadInput[menuWork->activePort].trg)

// .text:0x000535B0 size:0x2EC mapped:0x80692644
void dictionary_debugMenuTask(void) {
    MenuTableTask *item = (MenuTableTask *)currentDrawingItem;
    s32 i;

    switch (item->phase) {
    case 0:
        menuWork->debugSubMenuCursor = 0;
        menuWork->debugMenuCursor = 0;
        item->phase = 1;
        break;
    case 1:
        fn_2_1FFC4(2);
        for (i = 0; i < 2; i++) {
            fn_2_1FF10(i);
            switch (i) {
            case 0:
                if (menuWork->debugMenuCursor == i) {
                    if ((ACTIVE_BUTTONS & INPUT_BUTTON_A) || g_PadInput[0].substickY > 50) {
                        item->phase = 3;
                    }
                }
                break;
            case 1:
                if (menuWork->debugMenuCursor == i) {
                    if (ACTIVE_BUTTONS & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        menuWork->debugCameraActive = 1;
                        menuWork->debugCameraKind = 0;
                        menuWork->cameraMode = 1;
                        dictionaryDebugDrawEnabled[0] = 1;
                        item->phase = 2;
                    }
                }
                break;
            }
        }
        if ((ACTIVE_BUTTONS & INPUT_BUTTON_B) || g_PadInput[0].substickY > 50) {
            item->phase = 3;
        }
        break;
    case 2:
        fn_2_1FF14(1);
        for (i = 0; i < 1; i++) {
            fn_2_1FF0C(i);
            switch (i) {
            case 0:
                if (menuWork->debugSubMenuCursor == i) {
                    E(u16, INPUT_BUTTON) flags = ACTIVE_BUTTONS;

                    if (flags & INPUT_BUTTON_B) {
                        menuWork->debugCameraActive = 0;
                        menuWork->debugCameraKind = 0;
                        menuWork->debugSubMenuCursor = 0;
                        menuWork->cameraMode = 0;
                        item->phase = 1;
                    } else if (flags & INPUT_BUTTON_A) {
                        dictionaryDebugDrawEnabled[0] ^= 1;
                    } else if (flags & INPUT_BUTTON_START) {
                        menuCamera_snapToPreset();
                    }
                    if ((s8)dictionaryDebugDrawEnabled[0] != 0) {
                        addMenuDrawCallback();
                    }
                }
                break;
            }
        }
        break;
    case 3:
        item->parent->state = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }
}

// .text:0x00053408 size:0x1A8 mapped:0x8069249C
void challengeSaveSelectScreen(void) {
    switch (*(u16 *)challengeSaveSelectState) {
    case 0:
        if (diskReadRelated(challengeMapTexturesFileDescriptor, 8) != 0) {
            challengeSaveSelectState[0xD] = 0;
            if (menuControlVariables->previousScreen == 0x10) {
                *(u16 *)challengeSaveSelectState = 1;
                Static_Stats_Tables._4744[0x4756 - 0x4744] = 1;
            } else {
                *(u16 *)challengeSaveSelectState = 2;
            }
            if (g_MenuControl.sceneMode == 0xA && cardCheck[0x47] != 0) {
                changeScene(SCENE_TRANSITION_RANDOM_IN, 6);
                changeScene(SCENE_TRANSITION_FADE_OUT, 6);
                fn_80035B50(8);
                g_MenuControl.sceneMode = 9;
                g_MenuControl.sceneState = 0;
                changeMenuScreen(MENU_SCREEN_MAIN_MENU);
                *(u16 *)challengeSaveSelectState = 0;
                menuCursors[0x14] = 0;
                *(s16 *)lbl_2_bss_9E08 = 0;
                cardCheck[0x52] = 0;
            }
        }
        break;
    case 1:
        if (diskReadRelated(skyPanoramaFileDescriptorChallengeMap, 6) != 0) {
            *(u16 *)challengeSaveSelectState = 2;
        }
        break;
    case 2:
        insertSceneTask(fn_2_52690, 0x2000);
        Static_Stats_Tables._472B = g_d_GameSettings._06;
        *(u16 *)challengeSaveSelectState = (*(u16 *)challengeSaveSelectState) + 1;
        break;
    case 3:
        break;
    }
}
