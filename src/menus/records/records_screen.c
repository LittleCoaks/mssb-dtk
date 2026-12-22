#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0AB0
#include "menus/records/records_screen.h"
#include "menus/system/menu_work_buffer.h"
#include "main/text/text.h"
#include "menus/records/records_work.h"
#include "menus/records/records_flags.h"
#include "musyx/musyx.h"
#include "HugeAnimStruct.h"
#include "main/ui/File_0x80034e20.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/scene_task_list.h"
#include "main/file/dvd_cancel.h"
#include "main/challenge/unlocks.h"
#include "menus/challenge/challenge_map_actors.h"
#include "menus/character_select/character_select_overlay.h"
#include "menus/records/text_579B4.h"
#include "header_rep_data.h"
#include "menus/system/yd_step.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/gx.h"
#include "Dolphin/vec.h"
#include "Dolphin/mtx.h"
#include <string.h>
#include "menus/system/menu_screen.h"
#include "main/ui/scene_transition.h"
#include "main/frontend/menu_header.h"
#include "menus/challenge/challenge_tables.h"

extern u8 *challengeState;
extern E(u8, CHAR_ID) recordsCharacterToCharID[32];
extern s16 recordsMinigameTabToRowFrame[];
extern s16 recordsMinigameTabToIconFrame[];
extern MenuControl *menuControlPtr;
extern u8 recordsScreenTextFileDescriptor[];
extern u8 menuBarsFileDescriptorRecordsScreen[];
extern u8 menuNumber[0x28];
extern LargeMenuTable *largeMenuTable;
extern u8 recordsLayout[0x2E10];
extern struct {
    u8 _0[8];
    u16 label;
    u8 _A[6];
} menuHeaderScreens[];
extern u8 lbl_800EFBA4[0x10];
extern u8 lbl_8037169C[0x1C];
extern u8 recordsUIRecords[];
u8 recordsTrophyDebugDrawEnabled;
u8 recordsMvpDebugDrawEnabled;
extern u8 lbl_803616CC[];
extern u8 *lbl_2_bss_340140;
extern u8 *lbl_2_bss_3401BC;
extern u8 lbl_2_bss_3401C0[];
extern menuControlStruct *menuControlVariables;
extern SmallMenuTable *smallMenuTable;
extern s16 recordsGridToRecordsCharacter[];

s16 largeMenuTable_getRequestedState(void *arg0);
SND_VOICEID playMenuSound(int index);
void load_Icon(void *scene, s32 handle, u32 part, u32 element, s32 frame);
u8 fn_8006C100(s16 value);
void resetGameStadiumStateOnExit(void);
void fn_80035B50(s32 arg0);
void freeMemoryBlock(void *block);
void relocateTextBank(void *block);
s32 diskReadRelated(void *desc, s32 arg1);
void *ARAMTransfer(void *file, s32 arg1, s32 arg2, s32 arg3);
s32 fn_8006C268(s16 *stats);
void initMenuHeaderScene(void);
void largeMenuTable_addEntries(void *arg0, int count);
void addSceneElements(DrawingSceneStruct *item, void *data);
void removeSceneElements(DrawingSceneStruct *item);
void largeMenuTable_updateEntries(DrawingSceneStruct *item);
void largeMenuTable_hideEntries(DrawingSceneStruct *item);
void largeMenuTable_clearFlags(void);
void text_freeAllBlocks(void);
void fn_2_8DFB0(void);
void menuCamera_setPreset(int arg0);
void menuCamera_setFollowSlot(int arg0);
void menuCamera_setEyeFollowsSlot(int arg0);
void menuCamera_snapToPreset(void);
void fn_2_903A8(int arg0);
void fn_2_92654(int arg0, int arg1);
void restoreMenuHeapMarks(void);
void fn_2_8FD14(void);
void fn_2_8AEE0(void);
void fn_2_47FF8(void);
void fn_2_47CFC(void);
void fn_2_1FFC4(int arg0);
void fn_2_1FF10(int arg0);
void fn_2_1FF14(int arg0);
void fn_2_1FF0C(int arg0);
void addMenuDrawCallback(void);
void changeScene(u8 request, u16 duration);
void setTextSkipPorts(int arg0, int arg1, int arg2, int arg3);
void menuTables_reset(void);
void fn_2_904A8(void);
void fn_2_9257C(void);
void fn_2_8E6A4(void);
void fn_8006C2B4(void *dst, void *src);

#define REC_OBJECT(scene, entry) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (entry)->handle].object)

static inline void hideRecord(TextScene *scene, MenuEntry *entry) {
    REC_OBJECT(scene, entry)->flags &= ~UI_FLAG_VISIBLE;
}

static inline void showRecord(TextScene *scene, MenuEntry *entry) {
    REC_OBJECT(scene, entry)->flags |= UI_FLAG_VISIBLE;
}

static inline void updatePlayedRecord(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        REC_OBJECT(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        REC_OBJECT(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            REC_OBJECT(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline void setRecordFrame(TextScene *scene, MenuEntry *entry, u32 value) {
    REC_OBJECT(scene, entry)->frame = value;
}

static inline void setRecordPlayMode(TextScene *scene, MenuEntry *entry, u8 value) {
    REC_OBJECT(scene, entry)->playMode = value;
}

static inline void showIfSinglePage(TextScene *scene, MenuEntry *entry, BOOL invert) {
    s16 work = menuWork->page;

    if (work == 2 || work == 5) {
        if (invert) {
            hideRecord(scene, entry);
        } else {
            showRecord(scene, entry);
        }
    } else {
        if (invert) {
            showRecord(scene, entry);
        } else {
            hideRecord(scene, entry);
        }
    }
}

static inline void updatePageFrame(TextScene *scene, MenuEntry *entry, BOOL invert) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showIfSinglePage(scene, entry, invert);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_RELOAD:
    case ENTRY_STATE_PAGE_LEFT:
    case ENTRY_STATE_PAGE_RIGHT:
        entry->timer = 1;
        entry->state++;
        break;
    case 9:
    case 0x1F:
    case 0x22:
        if (entry->timer-- <= 0) {
            showIfSinglePage(scene, entry, invert);
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline void loadPageIcon(TextScene *scene, MenuEntry *entry) {
    s16 work = menuWork->page;

    load_Icon(scene, entry->handle, 1, 0x41, work);
}

// The whole frame number of a 16.16 frame.
static inline u32 recordFrameNumber(TextScene *scene, MenuEntry *entry) {
    return REC_OBJECT(scene, entry)->frame >> 16;
}

// An entry that is only shown and hidden; it stays up for 0x28 frames after the hide request.
static inline void updatePlainRecord(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00068308 size:0x24 mapped:0x806A739C
void challengeMap_resetSecondActorSlot(void) {
    CssSlot *slot = (CssSlot *)(challengeState + sizeof(CssSlot) + 0x1610);

    slot->state = 0;
    slot->mode = 0;
    challengeState[0x442F] = 0;
}

// .text:0x00068260 size:0xA8 mapped:0x806A72F4
void challengeMap_playCaptainStepSound(CssSlot *slot) {
    u8 kind = challengeState[0x441C];
    s32 base = lbl_2_data_2E80[kind][0] * 2;
    s32 first = base - lbl_2_data_2E80[kind][2] * 2;
    s32 second = base - lbl_2_data_2E80[kind][1] * 2;
    u8 *player;

    if (slot->index == 0 && (player = hugeAnimStruct.pool[0]) != NULL) {
        if (*(s16 *)(player + 0x68) == first || *(s16 *)(player + 0x68) == second) {
            if (kind == 5) {
                playMenuSound(1);
            } else {
                playMenuSound(0);
            }
        }
    }
}

// .text:0x00068234 size:0x2C mapped:0x806A72C8
void records_hideLayoutRecord(TextScene *scene, MenuEntry *entry) {
    hideRecord(scene, entry);
}

// .text:0x000681A0 size:0x94 mapped:0x806A7234
void records_updateStaticRecord(TextScene *scene, MenuEntry *entry) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case 1:
    case ENTRY_STATE_HIDE:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00067FEC size:0x1B4 mapped:0x806A7080
void records_updateMenuPanel(TextScene *scene, MenuEntry *entry) {
    updatePlayedRecord(scene, entry);
}

// .text:0x00067D48 size:0x2A4 mapped:0x806A6DDC
void records_updateMenuOption(TextScene *scene, MenuEntry *entry) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordFrame(scene, entry, 0);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        if (menuWork->listFirstEntry == entry->row) {
            if (recordFrameNumber(scene, entry) >= 5) {
                setRecordFrame(scene, entry, 5 << 16);
                setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            } else {
                setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
            }
        } else {
            if (recordFrameNumber(scene, entry) == 0) {
                setRecordFrame(scene, entry, 0);
                setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            } else {
                setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
            }
        }
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (recordFrameNumber(scene, entry) == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case 1:
        break;
    }    load_Icon(scene, entry->handle, 2, 0x3A, entry->row);
}

// .text:0x00067B94 size:0x1B4 mapped:0x806A6C28
void records_updateTitleBar(TextScene *scene, MenuEntry *entry) {
    updatePlayedRecord(scene, entry);
}

// .text:0x00067780 size:0x414 mapped:0x806A6814
void records_updatePageTitle(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordFrame(scene, entry, 5 << 16);
        loadPageIcon(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_PAGE_LEFT:
        setRecordFrame(scene, entry, 5 << 16);
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = 0x1F;
        break;
    case 31:
        if (recordFrameNumber(scene, entry) == 0) {
            loadPageIcon(scene, entry);
            setRecordFrame(scene, entry, 10 << 16);
            setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
            entry->state = 0x20;
        }
        break;
    case 32:
        if (recordFrameNumber(scene, entry) <= 5) {
            setRecordFrame(scene, entry, 5 << 16);
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_IDLE;
        }
        break;
    case ENTRY_STATE_PAGE_RIGHT:
        setRecordFrame(scene, entry, 5 << 16);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = 0x22;
        break;
    case 34:
        if (recordFrameNumber(scene, entry) >= 0xA) {
            loadPageIcon(scene, entry);
            setRecordFrame(scene, entry, 0);
            setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
            entry->state = 0x23;
        }
        break;
    case 35:
        if (recordFrameNumber(scene, entry) >= 5) {
            setRecordFrame(scene, entry, 5 << 16);
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_IDLE;
        }
        break;
    case ENTRY_STATE_RELOAD:
        loadPageIcon(scene, entry);
        setRecordFrame(scene, entry, 5 << 16);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_HIDE:
        setRecordFrame(scene, entry, 5 << 16);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00067588 size:0x1F8 mapped:0x806A661C
void records_updatePairedPageFrame(TextScene *scene, MenuEntry *entry) {
    updatePageFrame(scene, entry, TRUE);
}

// .text:0x00067390 size:0x1F8 mapped:0x806A6424
void records_updateSinglePageFrame(TextScene *scene, MenuEntry *entry) {
    updatePageFrame(scene, entry, FALSE);
}

// .text:0x000671DC size:0x1B4 mapped:0x806A6270
void records_updatePageSelectPanel(TextScene *scene, MenuEntry *entry) {
    updatePlayedRecord(scene, entry);
}

// .text:0x00066FC8 size:0x214 mapped:0x806A605C
void records_updatePageSelectOption(TextScene *scene, MenuEntry *entry) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        load_Icon(scene, entry->handle, 2, 0x3A, entry->row);
        showRecord(scene, entry);
        setRecordFrame(scene, entry, 0);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        if (menuWork->listFirstEntry == entry->row) {
            if (recordFrameNumber(scene, entry) >= 5) {
                setRecordFrame(scene, entry, 5 << 16);
                setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            } else {
                setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
            }
        } else {
            if (recordFrameNumber(scene, entry) == 0) {
                setRecordFrame(scene, entry, 0);
                setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            } else {
                setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
            }
        }
        load_Icon(scene, entry->handle, 2, 0x3A, entry->row);
        break;
    case 1:
    case ENTRY_STATE_HIDE:
        break;
    }
}

// .text:0x00066E14 size:0x1B4 mapped:0x806A5EA8
void records_updateMedalGridPanel(TextScene *scene, MenuEntry *entry) {
    updatePlayedRecord(scene, entry);
}

// .text:0x00066CC4 size:0x150 mapped:0x806A5D58
void records_updateMedalGridCell(TextScene *scene, MenuEntry *entry) {
    updatePlainRecord(scene, entry);
}

// .text:0x00066AEC size:0x1D8 mapped:0x806A5B80
void records_updateMedalGridPortrait(TextScene *scene, MenuEntry *entry) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        load_Icon(scene, entry->handle, 1, 0x43, entry->index);
        if ((s32)savedRecords->grandPrixBest[entry->index].points > 0) {
            setRecordFrame(scene, entry, 0);
        } else {
            setRecordFrame(scene, entry, 1 << 16);
        }
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00066884 size:0x268 mapped:0x806A5918
void records_updateMedalGridMedal(TextScene *scene, MenuEntry *entry) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        switch (savedRecords->grandPrixBestPlace[entry->index]) {
        case 3:
            showRecord(scene, entry);
            setRecordFrame(scene, entry, 0);
            break;
        case 2:
            showRecord(scene, entry);
            setRecordFrame(scene, entry, 1 << 16);
            break;
        case 1:
            showRecord(scene, entry);
            setRecordFrame(scene, entry, 2 << 16);
            break;
        case 0:
            hideRecord(scene, entry);
            break;
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x0006675C size:0x128 mapped:0x806A57F0
void records_updateMedalGridStar(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x000665C0 size:0x19C mapped:0x806A5654
void records_updateMedalGridUnearnedMark(TextScene *scene, MenuEntry *entry) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        if (savedRecords->grandPrixBestPlace[entry->index] == 3) {
            hideRecord(scene, entry);
        } else {
            showRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x0006633C size:0x284 mapped:0x806A53D0
void records_updateMedalGridCursor(TextScene *scene, MenuEntry *entry) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        if (menuWork->gridCharacter == entry->index) {
            showRecord(scene, entry);
            setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        } else {
            hideRecord(scene, entry);
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        if (menuWork->gridCharacter == entry->index) {
            showRecord(scene, entry);
            setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        } else {
            hideRecord(scene, entry);
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
        }
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case 1:
        break;
    }
}

// .text:0x00066188 size:0x1B4 mapped:0x806A521C
void records_updateMvpGridPanel(TextScene *scene, MenuEntry *entry) {
    updatePlayedRecord(scene, entry);
}

// .text:0x00066038 size:0x150 mapped:0x806A50CC
void records_updateMvpGridCell(TextScene *scene, MenuEntry *entry) {
    updatePlainRecord(scene, entry);
}

// .text:0x00065E50 size:0x1E8 mapped:0x806A4EE4
void records_updateMvpGridPortrait(TextScene *scene, MenuEntry *entry) {
    RecordCharacterFlags *status = &lbl_80354768;
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        load_Icon(scene, entry->handle, 1, 0x43, entry->index);
        if ((s32)status->wasMvp[recordsCharacterToCharID[entry->index]] == 1) {
            setRecordFrame(scene, entry, 0);
        } else {
            setRecordFrame(scene, entry, 1 << 16);
        }
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline void hideAfterTimer(TextScene *scene, MenuEntry *entry) {
    if (entry->timer-- <= 0) {
        hideRecord(scene, entry);
    }
}

static inline void setRankingPortrait(TextScene *scene, MenuEntry *entry) {
    s32 index;

    if (entry->group == 6) {
        index = menuWork->rankings.toyField[entry->row].charID;
    } else {
        index = menuWork->rankings.minigames[menuWork->listCursorRow][entry->row].charID;
    }
    setRecordFrame(scene, entry, (u32)index << 16);
}

static inline void showRankingRowPanel(TextScene *scene, MenuEntry *entry, GameInitVariables *settings) {
    if (entry->group == 6) {
        setRecordFrame(scene, entry, 6 << 16);
    } else {
        if (menuWork->listCursorRow == 5 && settings->_12 == 0) {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
            return;
        }
        if (menuWork->listCursorRow == 6 && settings->_12 <= 1) {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
            return;
        }
        setRecordFrame(scene, entry, (u32)recordsMinigameTabToRowFrame[menuWork->listCursorRow] << 16);
    }
    showRecord(scene, entry);
    entry->state = ENTRY_STATE_SHOWN;
}

// Plays the record from its first frame when shown and backwards when hidden.
static inline void updateRestartedRecord(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordFrame(scene, entry, 0);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// Same, but starts from the frame the record is on.
static inline void updatePlayedPieceRecord(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// Plays when shown and disappears at once when hidden.
static inline void updateUnreversedRecord(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_STOP);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_HIDDEN;
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline void showIfUnderGridCursor(TextScene *scene, MenuEntry *entry) {
    if (menuWork->gridCharacter == entry->index) {
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
    } else {
        hideRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_STOP);
    }
}

// Shared by fn_2_636A4, fn_2_63BEC, fn_2_63F58, fn_2_64128 and records_updateRankingPanel.
static inline void updateRankingPiece(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        setRecordFrame(scene, entry, 0);
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00065C84 size:0x1CC mapped:0x806A4D18
void records_updateMvpGridAward(TextScene *scene, MenuEntry *entry) {
    RecordCharacterFlags *status = &lbl_80354768;
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        if ((s32)status->wasMvp[recordsCharacterToCharID[entry->index]] == 1) {
            showRecord(scene, entry);
            setRecordFrame(scene, entry, 3 << 16);
        } else {
            hideRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideAfterTimer(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00065A00 size:0x284 mapped:0x806A4A94
void records_updateMvpGridCursor(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    s16 *timer;
    s16 prev;

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showIfUnderGridCursor(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        showIfUnderGridCursor(scene, entry);
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        timer = &entry->timer;
        prev = *timer;
        *timer = prev - 1;
        if (prev <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
}

// .text:0x00065850 size:0x1B0 mapped:0x806A48E4
void records_updateMvpGridUnearnedMark(TextScene *scene, MenuEntry *entry) {
    RecordCharacterFlags *status = &lbl_80354768;
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        if ((s32)status->wasMvp[recordsCharacterToCharID[entry->index]] != 0) {
            hideRecord(scene, entry);
        } else {
            showRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideAfterTimer(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00065648 size:0x208 mapped:0x806A46DC
void records_updateMvpProfilePanel(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_SHOWN:
        if ((REC_OBJECT(scene, entry)->frame >> 16) >= 0x78) {
            REC_OBJECT(scene, entry)->frame = 0xD0000;
        }
        break;
    case ENTRY_STATE_HIDE:
        setRecordFrame(scene, entry, 0xC0000);
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x000653D4 size:0x274 mapped:0x806A4468
void records_updateMvpProfileText(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->alpha = 0;
        entry->textChannel = text_initializeNewChannel((UnkText988Arg *)scene, entry->handle, entry->index, TEXT_BANK_RECORDS, TEXT_RECORDS_CHARACTER_PROFILE_BASE, 0);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        text_setPtrToWhereCharsAreStored(entry->textChannel, TEXT_BANK_RECORDS, menuWork->gridCharacter + TEXT_RECORDS_CHARACTER_PROFILE_BASE);
        entry->timer = 8;
        entry->state = ENTRY_STATE_SHOWING;
        break;
    case ENTRY_STATE_SHOWING:
        if (entry->timer-- <= 0) {
            showRecord(scene, entry);
            entry->state = 4;
        }
        break;
    case 4:
        entry->alpha += (0xFF - entry->alpha) / 4;
        entry->alpha++;
        if (entry->alpha > 0xFF) {
            entry->alpha = 0xFF;
        }
        if (entry->alpha >= 0xFF) {
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_SHOWN:
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        entry->alpha += -entry->alpha / 4;
        entry->alpha--;
        if (entry->alpha < 0) {
            entry->alpha = 0;
        }
        break;
    case 1:
        break;
    }
    REC_OBJECT(scene, entry)->rgba = entry->alpha | (REC_OBJECT(scene, entry)->rgba & 0xFFFFFF00);
}

// .text:0x00065258 size:0x17C mapped:0x806A42EC
void fn_2_65258(TextScene *scene, MenuEntry *entry) {
    updateUnreversedRecord(scene, entry);
}

// .text:0x000650A4 size:0x1B4 mapped:0x806A4138
void records_updateMinigameTabPanel(TextScene *scene, MenuEntry *entry) {
    updatePlayedPieceRecord(scene, entry);
}

// .text:0x00064E20 size:0x284 mapped:0x806A3EB4
void records_updateMinigameTab(TextScene *scene, MenuEntry *entry) {
    GameInitVariables *settings = &g_d_GameSettings;
    s32 frame;
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        frame = recordsMinigameTabToIconFrame[entry->row];
        if (entry->row == 5 && settings->_12 == 0) {
            frame = 7;
        } else if (entry->row == 6 && settings->_12 <= 1) {
            frame = 7;
        }
        load_Icon(scene, entry->handle, 1, 0x1D, frame);
        showRecord(scene, entry);
        if (menuWork->listCursorRow == entry->row) {
            setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_REFRESH:
        if (menuWork->listCursorRow == entry->row) {
            setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        } else {
            setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        }
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00064C50 size:0x1D0 mapped:0x806A3CE4
void records_updateRankingPanel(TextScene *scene, MenuEntry *entry) {
    updateRankingPiece(scene, entry);
}

// .text:0x000648CC size:0x384 mapped:0x806A3960
void records_updateRankingRowPanel(TextScene *scene, MenuEntry *entry) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRankingRowPanel(scene, entry, settings);
        break;
    case ENTRY_STATE_REFRESH:
        showRankingRowPanel(scene, entry, settings);
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x1A;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideAfterTimer(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x000646FC size:0x1D0 mapped:0x806A3790
void fn_2_646FC(TextScene *scene, MenuEntry *entry) {
    updateRestartedRecord(scene, entry);
}

// .text:0x0006452C size:0x1D0 mapped:0x806A35C0
void records_updateRankingPortraitFrame(TextScene *scene, MenuEntry *entry) {
    updateRestartedRecord(scene, entry);
}

// .text:0x000642F8 size:0x234 mapped:0x806A338C
void records_updateRankingPortrait(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        setRankingPortrait(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_REFRESH:
        setRankingPortrait(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x1A;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideAfterTimer(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00064128 size:0x1D0 mapped:0x806A31BC
void fn_2_64128(TextScene *scene, MenuEntry *entry) {
    updateRankingPiece(scene, entry);
}

// .text:0x00063F58 size:0x1D0 mapped:0x806A2FEC
void fn_2_63F58(TextScene *scene, MenuEntry *entry) {
    updateRankingPiece(scene, entry);
}

// .text:0x00063DBC size:0x19C mapped:0x806A2E50
void fn_2_63DBC(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    s16 *timer;
    s16 prev;

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        setRecordFrame(scene, entry, 0);
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_REFRESH:
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x1A;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        timer = &entry->timer;
        prev = *timer;
        *timer = prev - 1;
        if (prev <= 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00063BEC size:0x1D0 mapped:0x806A2C80
void fn_2_63BEC(TextScene *scene, MenuEntry *entry) {
    updateRankingPiece(scene, entry);
}

// .text:0x00063A64 size:0x188 mapped:0x806A2AF8
void fn_2_63A64(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        setRecordFrame(scene, entry, 0);
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x19;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        hideAfterTimer(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00063874 size:0x1F0 mapped:0x806A2908
void records_updateRankingPlace(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);

    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        setRecordFrame(scene, entry, 0);
        load_Icon(scene, entry->handle, 1, 0x12, entry->row);
        showRecord(scene, entry);
        setRecordPlayMode(scene, entry, UI_PLAY_FORWARD);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        setRecordPlayMode(scene, entry, UI_PLAY_BACKWARD);
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            setRecordPlayMode(scene, entry, UI_PLAY_STOP);
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x000636A4 size:0x1D0 mapped:0x806A2738
void fn_2_636A4(TextScene *scene, MenuEntry *entry) {
    updateRankingPiece(scene, entry);
}

// .text:0x00063570 size:0x134 mapped:0x806A2604
void fn_2_63570(TextScene *scene, MenuEntry *entry) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_REFRESH:
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x1A;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline s32 selectedScore(MenuEntry *entry) {
    return menuWork->rankings.minigames[menuWork->listCursorRow][entry->row].score;
}

static inline void drawRankingDigit(TextScene *scene, MenuEntry *entry) {
    // The ten rows each have four digit descriptors with index 0 (thousands) to 3.
    s32 digit;

    if (entry->group == 6) {
        switch (entry->index) {
        case 0:
            digit = (menuWork->rankings.toyField[entry->row].score / 1000) % 10;
            break;
        case 1:
            digit = (menuWork->rankings.toyField[entry->row].score / 100) % 10;
            break;
        case 2:
            digit = (menuWork->rankings.toyField[entry->row].score / 10) % 10;
            break;
        case 3:
            digit = menuWork->rankings.toyField[entry->row].score % 10;
            break;
        }
    } else {
        switch (entry->index) {
        case 0:
            digit = (selectedScore(entry) / 1000) % 10;
            break;
        case 1:
            digit = (selectedScore(entry) / 100) % 10;
            break;
        case 2:
            digit = (selectedScore(entry) / 10) % 10;
            break;
        case 3:
            digit = selectedScore(entry) % 10;
            break;
        }
    }
    load_Icon(scene, entry->handle, 1, 0x16, digit);
}

// .text:0x00062D18 size:0x858 mapped:0x806A1DAC
void records_updateRankingScoreDigit(TextScene *scene, MenuEntry *entry) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
        REC_OBJECT(scene, entry)->frame = 0;
        showRecord(scene, entry);
        drawRankingDigit(scene, entry);
        REC_OBJECT(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_REFRESH:
        showRecord(scene, entry);
        drawRankingDigit(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        REC_OBJECT(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            REC_OBJECT(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

static inline s32 selectedRankingCount(MenuEntry *entry) {
    return menuWork->rankings.minigames[menuWork->listCursorRow][entry->row].count;
}

// .text:0x00062A38 size:0x2E0 mapped:0x806A1ACC
void records_updateRankingHitPower(TextScene *scene, MenuEntry *entry) {
    s32 value;
    s32 hundreds;
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
    case ENTRY_STATE_REFRESH:
        if (menuWork->listCursorRow == 0) {
            REC_OBJECT(scene, entry)->frame = 0;
            showRecord(scene, entry);
            REC_OBJECT(scene, entry)->playMode = UI_PLAY_FORWARD;
            hundreds = (selectedRankingCount(entry) / 100) % 10;
            value = selectedRankingCount(entry);
            load_Icon(scene, entry->handle, 3, 6, value % 10);
            load_Icon(scene, entry->handle, 4, 6, (value / 10) % 10);
            load_Icon(scene, entry->handle, 5, 6, hundreds);
        } else {
            hideRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        REC_OBJECT(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            REC_OBJECT(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// A record only the Grand Prix tab has. The tab stays empty while it is locked.
static inline void updateGrandPrixTabRecord(TextScene *scene, MenuEntry *entry) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
    case ENTRY_STATE_REFRESH:
        if (menuWork->listCursorRow == 6 && settings->_12 <= 1) {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
        } else {
            if (menuWork->listCursorRow == 6) {
                REC_OBJECT(scene, entry)->frame = 0;
                showRecord(scene, entry);
                REC_OBJECT(scene, entry)->playMode = UI_PLAY_FORWARD;
            } else {
                hideRecord(scene, entry);
            }
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_HIDE:
        REC_OBJECT(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            REC_OBJECT(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x000627F4 size:0x244 mapped:0x806A1888
void fn_2_627F4(TextScene *scene, MenuEntry *entry) {
    updateGrandPrixTabRecord(scene, entry);
}

// .text:0x000625B0 size:0x244 mapped:0x806A1644
void records_updateRankingGradeLabel(TextScene *scene, MenuEntry *entry) {
    updateGrandPrixTabRecord(scene, entry);
}

// .text:0x000623AC size:0x204 mapped:0x806A1440
void records_updateRankingGrade(TextScene *scene, MenuEntry *entry) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
    case ENTRY_STATE_REFRESH:
        if (menuWork->listCursorRow == 6 && settings->_12 <= 1) {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
        } else {
            if (menuWork->listCursorRow == 6) {
                REC_OBJECT(scene, entry)->frame = fn_8006C100(selectedScore(entry)) << 16;
                showRecord(scene, entry);
            } else {
                hideRecord(scene, entry);
            }
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x1A;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (entry->timer-- <= 0) {
            hideRecord(scene, entry);
        }
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00062110 size:0x29C mapped:0x806A11A4
void records_updateMinigameLockedNotice(TextScene *scene, MenuEntry *entry) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case ENTRY_STATE_SHOW:
    case ENTRY_STATE_REFRESH:
        if (menuWork->listCursorRow == 5 && settings->_12 == 0) {
            REC_OBJECT(scene, entry)->frame = 0;
            showRecord(scene, entry);
            REC_OBJECT(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else if (menuWork->listCursorRow == 6 && settings->_12 <= 1) {
            REC_OBJECT(scene, entry)->frame = 0;
            showRecord(scene, entry);
            REC_OBJECT(scene, entry)->playMode = UI_PLAY_FORWARD;
        } else {
            hideRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        REC_OBJECT(scene, entry)->frame = 10 << 16;
        REC_OBJECT(scene, entry)->playMode = UI_PLAY_BACKWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            REC_OBJECT(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    }
}

// .text:0x00061F5C size:0x1B4 mapped:0x806A0FF0
void records_updateTrophyPanel(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        REC_OBJECT(scene, entry)->playMode = 1;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        REC_OBJECT(scene, entry)->playMode = 4;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            REC_OBJECT(scene, entry)->playMode = 0;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x00061D90 size:0x1CC mapped:0x806A0E24
void records_updateTrophyLabel(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        load_Icon(scene, entry->handle, 1, 0x5F, entry->row);
        showRecord(scene, entry);
        REC_OBJECT(scene, entry)->playMode = 1;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        REC_OBJECT(scene, entry)->playMode = 4;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            REC_OBJECT(scene, entry)->playMode = 0;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x00061B6C size:0x224 mapped:0x806A0C00
void records_updateTrophyWon(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        if (recordsTrophyWon[entry->row] == 1) {
            showRecord(scene, entry);
            REC_OBJECT(scene, entry)->playMode = 1;
            entry->state = ENTRY_STATE_SHOWN;
        } else {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_HIDE:
        if (recordsTrophyWon[entry->row] == 1) {
            REC_OBJECT(scene, entry)->playMode = 4;
            entry->state = ENTRY_STATE_HIDING;
        } else {
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            REC_OBJECT(scene, entry)->playMode = 0;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x00061948 size:0x224 mapped:0x806A09DC
void records_updateTrophyNotWon(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        if (recordsTrophyWon[entry->row] == 1) {
            hideRecord(scene, entry);
            entry->state = ENTRY_STATE_SHOWN;
        } else {
            showRecord(scene, entry);
            REC_OBJECT(scene, entry)->playMode = 1;
            entry->state = ENTRY_STATE_SHOWN;
        }
        break;
    case ENTRY_STATE_HIDE:
        if (recordsTrophyWon[entry->row] == 1) {
            entry->state = ENTRY_STATE_HIDDEN;
        } else {
            REC_OBJECT(scene, entry)->playMode = 4;
            entry->state = ENTRY_STATE_HIDING;
        }
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            REC_OBJECT(scene, entry)->playMode = 0;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x00061794 size:0x1B4 mapped:0x806A0828
void records_updateSuperstarGridPanel(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        REC_OBJECT(scene, entry)->playMode = 1;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        REC_OBJECT(scene, entry)->playMode = 4;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if (REC_OBJECT(scene, entry)->frame >> 16 == 0) {
            REC_OBJECT(scene, entry)->playMode = 0;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x00061644 size:0x150 mapped:0x806A06D8
void records_updateSuperstarGridCell(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING: {
        s16 timer = entry->timer;
        entry->timer = timer - 1;
        if (timer <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
    }
}

// .text:0x00061468 size:0x1DC mapped:0x806A04FC
void records_updateSuperstarGridPortrait(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        load_Icon(scene, entry->handle, 1, 0x43, entry->index);
        if ((s32)superstarFlagsPtr->starUnlocked[recordsCharacterToCharID[entry->index]] == 1) {
            REC_OBJECT(scene, entry)->frame = 0;
        } else {
            REC_OBJECT(scene, entry)->frame = 0x10000;
        }
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING: {
        s16 timer = entry->timer;
        entry->timer = timer - 1;
        if (timer <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
    }
}

// .text:0x000612A8 size:0x1C0 mapped:0x806A033C
void records_updateSuperstarGridStar(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        if ((s32)superstarFlagsPtr->starUnlocked[recordsCharacterToCharID[entry->index]] == 1) {
            showRecord(scene, entry);
            REC_OBJECT(scene, entry)->playMode = 1;
        } else {
            hideRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING: {
        s16 timer = entry->timer;
        entry->timer = timer - 1;
        if (timer <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
    }
}

// .text:0x00061104 size:0x1A4 mapped:0x806A0198
void records_updateSuperstarGridUnearnedMark(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        if ((s32)superstarFlagsPtr->starUnlocked[recordsCharacterToCharID[entry->index]] == 1) {
            hideRecord(scene, entry);
        } else {
            showRecord(scene, entry);
        }
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0x28;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING: {
        s16 timer = entry->timer;
        entry->timer = timer - 1;
        if (timer <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
    }
}

// .text:0x00060F7C size:0x188 mapped:0x806A0010
void fn_2_60F7C(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideRecord(scene, entry);
        entry->state = ENTRY_STATE_IDLE;
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_SHOW:
        REC_OBJECT(scene, entry)->frame = 0;
        showRecord(scene, entry);
        REC_OBJECT(scene, entry)->playMode = 1;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case ENTRY_STATE_HIDE:
        entry->timer = 0xA;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING: {
        s16 timer = entry->timer;
        entry->timer = timer - 1;
        if (timer <= 0) {
            hideRecord(scene, entry);
        }
        break;
    }
    }
}

#define ITEM_STATE(item) (*(s8 *)((u8 *)(item) + 0x28))
#define NUMBER_BLANK_FRAME 10

// Makes the record visible from its first frame and leaves it in the shown state.
static inline void showFromFirstFrame(TextScene *scene, MenuEntry *entry) {
    REC_OBJECT(scene, entry)->frame = 0;
    showRecord(scene, entry);
    REC_OBJECT(scene, entry)->playMode = UI_PLAY_FORWARD;
    entry->state = ENTRY_STATE_SHOWN;
}

static inline void hideAndIdle(TextScene *scene, MenuEntry *entry) {
    hideRecord(scene, entry);
    entry->state = ENTRY_STATE_IDLE;
}

static inline void startCountdown(MenuEntry *entry) {
    entry->timer = 10;
    entry->state = ENTRY_STATE_HIDING;
}

static inline void tickCountdown(TextScene *scene, MenuEntry *entry) {
    s16 remaining = entry->timer;
    entry->timer = remaining - 1;
    if (remaining <= 0) {
        hideRecord(scene, entry);
    }
}

// Digit icons: part 1 is the ones digit. The "blanked" forms show NUMBER_BLANK_FRAME for the
// leading digits above the magnitude of `value`; the plain forms always draw every digit.
static inline void drawBlanked3(TextScene *scene, MenuEntry *entry, s32 value, u32 element) {
    s32 tens;
    s32 hundreds;
    s32 ones;

    hundreds = (value / 100) % 10;
    tens = (value / 10) % 10;
    ones = value % 10;

    if (value < 100) {
        hundreds = NUMBER_BLANK_FRAME;
    }
    if (value < 10) {
        tens = NUMBER_BLANK_FRAME;
    }
    load_Icon(scene, entry->handle, 1, element, ones);
    load_Icon(scene, entry->handle, 2, element, tens);
    load_Icon(scene, entry->handle, 3, element, hundreds);
}

static inline void drawBlanked4(TextScene *scene, MenuEntry *entry, s32 value, u32 element) {
    s32 tens;
    s32 hundreds;
    s32 thousands;
    s32 ones;

    thousands = (value / 1000) % 10;
    hundreds = (value / 100) % 10;
    tens = (value / 10) % 10;
    ones = value % 10;

    if (value < 1000) {
        thousands = NUMBER_BLANK_FRAME;
    }
    if (value < 100) {
        hundreds = NUMBER_BLANK_FRAME;
    }
    if (value < 10) {
        tens = NUMBER_BLANK_FRAME;
    }
    load_Icon(scene, entry->handle, 1, element, ones);
    load_Icon(scene, entry->handle, 2, element, tens);
    load_Icon(scene, entry->handle, 3, element, hundreds);
    load_Icon(scene, entry->handle, 4, element, thousands);
}

// .text:0x00060DF4 size:0x188 mapped:0x8069FE88
void records_updateGrandPrixPortraitFrame(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x00060C78 size:0x17C mapped:0x8069FD0C
void records_updateGrandPrixPortrait(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showRecord(scene, entry);
        REC_OBJECT(scene, entry)->frame = (u32)menuWork->grandPrixRecord.charID << 16;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x00060AF0 size:0x188 mapped:0x8069FB84
void fn_2_60AF0(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x00060968 size:0x188 mapped:0x8069F9FC
void fn_2_60968(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x000607DC size:0x18C mapped:0x8069F870
void records_updateGrandPrixGrade(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW: {
        s16 value = fn_8006C268(menuWork->grandPrixScores);
        REC_OBJECT(scene, entry)->frame = fn_8006C100(value) << 16;
        showRecord(scene, entry);
        entry->state = ENTRY_STATE_SHOWN;
        break;
    }
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(entry);
        break;
    case 6:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0006051C size:0x2C0 mapped:0x8069F5B0
void records_updateGrandPrixTotalScore(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW: {
        drawBlanked4(scene, entry, (s16)fn_8006C268(menuWork->grandPrixScores), 0x74);
        showFromFirstFrame(scene, entry);
        break;
    }
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(entry);
        break;
    case 6:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x00060394 size:0x188 mapped:0x8069F428
void fn_2_60394(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0006020C size:0x188 mapped:0x8069F2A0
void records_updateGrandPrixPanel(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x00060084 size:0x188 mapped:0x8069F118
void records_updateGrandPrixRow(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        showFromFirstFrame(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0005FDC4 size:0x2C0 mapped:0x8069EE58
void records_updateGrandPrixRowScore(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW: {
        s16 unitIndex = entry->row;
        s32 value;

        /* The original leaves value unset for any other unitIndex. */
        if (unitIndex >= 0 && unitIndex <= 5) {
            value = menuWork->grandPrixScores[unitIndex];
        } else if (unitIndex == 6) {
            value = menuWork->grandPrixScores[6];
        } else if (unitIndex == 7) {
            value = menuWork->grandPrixScores[7];
        }
        drawBlanked3(scene, entry, value, 0x74);
        showFromFirstFrame(scene, entry);
        break;
    }
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(entry);
        break;
    case 6:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0005F458 size:0x96C mapped:0x8069E4EC
void records_updateGrandPrixMinigameResult(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW: {
        s16 unitIndex = entry->row;
        if (unitIndex >= 0 && unitIndex <= 5) {
            s32 value = menuWork->grandPrixRecord.minigameScores[unitIndex];
            switch (unitIndex) {
            case 0:
                REC_OBJECT(scene, entry)->elementIndex = 0x75;
                drawBlanked4(scene, entry, value, 6);
                break;
            case 1:
                if (value < 10) {
                    REC_OBJECT(scene, entry)->elementIndex = 0x79;
                } else if (value < 100) {
                    REC_OBJECT(scene, entry)->elementIndex = 0x78;
                } else if (value < 1000) {
                    REC_OBJECT(scene, entry)->elementIndex = 0x77;
                } else if (value < 10000) {
                    REC_OBJECT(scene, entry)->elementIndex = 0x76;
                }
                load_Icon(scene, entry->handle, 1, 6, value % 10);
                load_Icon(scene, entry->handle, 2, 6, (value / 10) % 10);
                load_Icon(scene, entry->handle, 3, 6, (value / 100) % 10);
                load_Icon(scene, entry->handle, 4, 6, (value / 1000) % 10);
                break;
            case 2:
                if (value < 10) {
                    REC_OBJECT(scene, entry)->elementIndex = 0x7D;
                } else if (value < 100) {
                    REC_OBJECT(scene, entry)->elementIndex = 0x7C;
                }
                load_Icon(scene, entry->handle, 1, 6, value % 10);
                load_Icon(scene, entry->handle, 2, 6, (value / 10) % 10);
                break;
            case 3:
                REC_OBJECT(scene, entry)->elementIndex = 0x7B;
                drawBlanked3(scene, entry, value, 6);
                break;
            case 4:
                REC_OBJECT(scene, entry)->elementIndex = 0x7A;
                drawBlanked4(scene, entry, value, 6);
                break;
            case 5:
                if (value < 10) {
                    REC_OBJECT(scene, entry)->elementIndex = 0x80;
                } else if (value < 100) {
                    REC_OBJECT(scene, entry)->elementIndex = 0x7F;
                } else if (value < 1000) {
                    REC_OBJECT(scene, entry)->elementIndex = 0x7E;
                }
                load_Icon(scene, entry->handle, 1, 6, value % 10);
                load_Icon(scene, entry->handle, 2, 6, (value / 10) % 10);
                load_Icon(scene, entry->handle, 3, 6, (value / 100) % 10);
                break;
            }
        }
        showFromFirstFrame(scene, entry);
        break;
    }
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(entry);
        break;
    case 6:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0005F2A8 size:0x1B0 mapped:0x8069E33C
void records_updateGrandPrixPlace(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        load_Icon(scene, entry->handle, 1, 0x71, menuWork->grandPrixRecord.place);
        showFromFirstFrame(scene, entry);
        break;
    case 1:
    case ENTRY_STATE_SHOWING:
    case 4:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        startCountdown(entry);
        break;
    case ENTRY_STATE_HIDING:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0005F08C size:0x21C mapped:0x8069E120
void records_updateGrandPrixPoints(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW: {
        s32 value = menuWork->grandPrixRecord.points;
        load_Icon(scene, entry->handle, 1, 6, value % 10);
        load_Icon(scene, entry->handle, 2, 6, (value / 10) % 10);
        showFromFirstFrame(scene, entry);
        break;
    }
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(entry);
        break;
    case 6:
        tickCountdown(scene, entry);
        break;
    }
}

// .text:0x0005EEBC size:0x1D0 mapped:0x8069DF50
void records_updateGrandPrixWindow(TextScene *scene, MenuEntry *entry) {
    s16 result = largeMenuTable_getRequestedState(entry);
    if (result != ENTRY_STATE_NONE) {
        entry->state = result;
    }
    switch (entry->state) {
    case ENTRY_STATE_INIT:
        hideAndIdle(scene, entry);
        break;
    case ENTRY_STATE_SHOW:
        REC_OBJECT(scene, entry)->frame = 0;
        showRecord(scene, entry);
        REC_OBJECT(scene, entry)->playMode = UI_PLAY_STOP;
        entry->state = ENTRY_STATE_SHOWN;
        break;
    case 1:
    case ENTRY_STATE_SHOWN:
        break;
    case ENTRY_STATE_HIDE:
        REC_OBJECT(scene, entry)->playMode = UI_PLAY_FORWARD;
        entry->state = ENTRY_STATE_HIDING;
        break;
    case ENTRY_STATE_HIDING:
        if ((REC_OBJECT(scene, entry)->frame >> 16) >= 10) {
            REC_OBJECT(scene, entry)->playMode = UI_PLAY_STOP;
            entry->state = ENTRY_STATE_HIDDEN;
        }
        break;
    case ENTRY_STATE_HIDDEN:
        hideRecord(scene, entry);
        break;
    }
}

// .text:0x0005EE34 size:0x88 mapped:0x8069DEC8
void records_close(void) {
    menuWork->slotTaskExit = 1;
    menuWork->mapTaskExit = 1;
    resetGameStadiumStateOnExit();
    fn_80035B50(10);
    if (screenTextArray.textBanks[TEXT_BANK_RECORDS] != NULL) {
        freeMemoryBlock(screenTextArray.textBanks[TEXT_BANK_RECORDS]);
        screenTextArray.textBanks[TEXT_BANK_RECORDS] = NULL;
    }
    menuControlPtr->_34 = 0;
}

// .text:0x0005ED3C size:0xF8 mapped:0x8069DDD0
void records_loadTextTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s8 state = ITEM_STATE(item);

    switch (state) {
    case 0:
        screenTextArray.textBanks[TEXT_BANK_RECORDS] = ARAMTransfer(recordsScreenTextFileDescriptor, 0, 1, 0);
        ITEM_STATE(item) = 1;
        break;
    case 1:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            relocateTextBank(screenTextArray.textBanks[TEXT_BANK_RECORDS]);
            ITEM_STATE(item) = 2;
        }
        break;
    case 2:
        if (diskReadRelated(menuBarsFileDescriptorRecordsScreen, 10) != 0) {
            ITEM_STATE(item) = 3;
        }
        break;
    case 3:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ITEM_STATE(item) = 0;
        break;
    }
}

// .text:0x0005EB78 size:0x1C4 mapped:0x8069DC0C
void records_refreshTrophies(void) {
    u8 flags[4];
    s32 i;
    s32 j;

    trophyModelLayout = 0;
    for (i = 0; i < 4; i++) {
        flags[i] = FALSE;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            if (superstarFlagsPtr->challengeTrophies[j][i] != 0) {
                flags[i] = TRUE;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        recordsTrophyWon[i] = flags[i];
    }

    if (menuWork->showSampleRecords == TRUE) {
        savedRecords->rankings.toyField[0].score = 9999;
        savedRecords->rankings.toyField[1].score = 123;
        savedRecords->rankings.toyField[2].score = 45;
        savedRecords->rankings.toyField[3].score = 6;
        savedRecords->rankings.toyField[4].score = 0;
        savedRecords->rankings.toyField[0].charID = 0;
        savedRecords->rankings.toyField[1].charID = 1;
        savedRecords->rankings.toyField[2].charID = 2;
        savedRecords->rankings.toyField[3].charID = 3;
        savedRecords->rankings.toyField[4].charID = 4;
        savedRecords->rankings.minigames[0][0].score = 9876;
        savedRecords->rankings.minigames[0][1].score = 543;
        savedRecords->rankings.minigames[0][2].score = 21;
        savedRecords->rankings.minigames[0][3].score = 1;
        savedRecords->rankings.minigames[0][4].score = 0;
        savedRecords->rankings.minigames[0][0].charID = 0;
        savedRecords->rankings.minigames[0][1].charID = 1;
        savedRecords->rankings.minigames[0][2].charID = 2;
        savedRecords->rankings.minigames[0][3].charID = 3;
        savedRecords->rankings.minigames[0][4].charID = 4;
    }
}

// .text:0x0005E84C size:0x32C mapped:0x8069D8E0
void records_copyRankings(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        if (i == 6) {
            for (j = 0; j < 5; j++) {
                copyGrandPrixRanking(i, j);
            }
        } else {
            for (j = 0; j < 5; j++) {
                copyMinigameRanking(i, j);
            }
        }
    }
    copyToyFieldRanking();
}

#define RECORD_PAD (g_PadInput[menuWork->activePort])
#define NODE_S16(n, off) (*(s16 *)((u8 *)(n) + (off)))
#define NODE_U16(n, off) (*(u16 *)((u8 *)(n) + (off)))
#define NODE_U8(n, off)  (*(u8 *)((u8 *)(n) + (off)))

#define SET_MENU(id)                                  \
    menuNumber[0] = (id);                             \
    menuNumber[9] = menuNumber[8];                    \
    menuNumber[8] = menuHeaderScreens[(id)].label

static inline void updateRecordGridCursor(void) {
    E(u16, INPUT_BUTTON) pad = RECORD_PAD.rep;

    if (pad & INPUT_BUTTON_LEFT) {
        menuWork->gridColumn--;
        if (menuWork->gridColumn == 0 &&
            (menuWork->gridRow == 0 || menuWork->gridRow == 5)) {
            menuWork->gridColumn = 4;
        } else if (menuWork->gridColumn < 0) {
            menuWork->gridColumn = 5;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (pad & INPUT_BUTTON_RIGHT) {
        menuWork->gridColumn++;
        if (menuWork->gridColumn == 5 &&
            (menuWork->gridRow == 0 || menuWork->gridRow == 5)) {
            menuWork->gridColumn = 1;
        } else if (menuWork->gridColumn > 5) {
            menuWork->gridColumn = 0;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
    pad = RECORD_PAD.rep;
    if (pad & INPUT_BUTTON_UP) {
        menuWork->gridRow--;
        if (menuWork->gridRow == 0 &&
            (menuWork->gridColumn == 0 || menuWork->gridColumn == 5)) {
            menuWork->gridRow = 4;
        } else if (menuWork->gridRow < 0) {
            menuWork->gridRow = 5;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (pad & INPUT_BUTTON_DOWN) {
        menuWork->gridRow++;
        if (menuWork->gridRow == 5 &&
            (menuWork->gridColumn == 0 || menuWork->gridColumn == 5)) {
            menuWork->gridRow = 1;
        } else if (menuWork->gridRow > 5) {
            menuWork->gridRow = 0;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
    menuWork->gridCharacter =
        recordsGridToRecordsCharacter[menuWork->gridColumn + menuWork->gridRow * 6];
}

static inline void copySelectedRecord(void) {
    s32 index = menuWork->gridCharacter;
    s32 i;

    for (i = 0; i < 6; i++) {
        menuWork->grandPrixRecord.minigameScores[i] = savedRecords->grandPrixBest[index].minigameScores[i];
        menuWork->grandPrixRecord.minigameOrder[i] = savedRecords->grandPrixBest[index].minigameOrder[i];
    }
    menuWork->grandPrixRecord.points = savedRecords->grandPrixBest[index].points;
    menuWork->grandPrixRecord.charID = savedRecords->grandPrixBest[index].charID;
    menuWork->grandPrixRecord.place = savedRecords->grandPrixBest[index].place;

    fn_8006C2B4(menuWork->grandPrixScores, &menuWork->grandPrixRecord);
    memcpy(&menuWork->originalGrandPrixRecord, &menuWork->grandPrixRecord, sizeof(GrandPrixRecord));
    memcpy(menuWork->originalGrandPrixScores, menuWork->grandPrixScores, sizeof(menuWork->grandPrixScores));

    menuWork->grandPrixRecord.minigameScores[0] = menuWork->originalGrandPrixRecord.minigameScores[0];
    menuWork->grandPrixRecord.minigameScores[1] = menuWork->originalGrandPrixRecord.minigameScores[1];
    menuWork->grandPrixRecord.minigameScores[2] = menuWork->originalGrandPrixRecord.minigameScores[3];
    menuWork->grandPrixRecord.minigameScores[3] = menuWork->originalGrandPrixRecord.minigameScores[4];
    menuWork->grandPrixRecord.minigameScores[4] = menuWork->originalGrandPrixRecord.minigameScores[2];
    menuWork->grandPrixRecord.minigameScores[5] = menuWork->originalGrandPrixRecord.minigameScores[5];
    menuWork->grandPrixScores[0] = menuWork->originalGrandPrixScores[0];
    menuWork->grandPrixScores[1] = menuWork->originalGrandPrixScores[1];
    menuWork->grandPrixScores[2] = menuWork->originalGrandPrixScores[3];
    menuWork->grandPrixScores[3] = menuWork->originalGrandPrixScores[4];
    menuWork->grandPrixScores[4] = menuWork->originalGrandPrixScores[2];
    menuWork->grandPrixScores[5] = menuWork->originalGrandPrixScores[5];
}

static inline void loadRankings(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        if (i == 6) {
            for (j = 0; j < 5; j++) {
                copyGrandPrixRanking(i, j);
            }
        } else {
            for (j = 0; j < 5; j++) {
                copyMinigameRanking(i, j);
            }
        }
    }
    copyToyFieldRanking();
}

// .text:0x0005E104 size:0x748 mapped:0x8069D198
void recordsScreen(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    DrawingSceneStruct *d;
    s32 i;
    Static_MSSB_Data *stats = &Static_Stats_Tables;

    menuWork = &menuWorkBuffer;
    challengeState = (u8 *)&g_Challenge;
    superstarFlagsPtr = (void *)superstarUnlocked;
    savedRecords = (SavedRecords *)lbl_803616CC;
    menuControlPtr = &g_MenuControl;
    largeMenuTable = &menuWorkBuffer.large;
    smallMenuTable = &menuWorkBuffer.small;
    lbl_2_bss_340140 = HUGE_ANIM_BYTES;
    lbl_2_bss_3401BC = lbl_2_bss_3401C0;

    switch (menuControlVariables->currentState) {
    case 0:
        resetGameStadiumStateOnExit();
        memset(&menuWorkBuffer, 0, sizeof(menuWorkBuffer));
        menuTables_reset();
        menuControlVariables->currentState = 1;
        records_refreshTrophies();
        loadRankings();
        g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
        menuWork->activePort = stats->playerNumberByPort[0];
        setTextSkipPorts(0, -1, -1, -1);
        menuControlPtr->sceneState = 0;
        break;

    case 1:
        d = insertSceneTask(records_loadTextTask, 2);
        NODE_U8(d, 0x28) = 0;
        item->state = 0;
        menuControlVariables->currentState = 2;
        break;

    case 2:
        if (item->state == 1) {
            menuControlVariables->currentState = 3;
        }
        break;

    case 3:
        largeMenuTable->closeRequested = FALSE;
        menuNumber[0] = MENU_HEADER_RECORDS;
        insertSceneTask(initMenuHeaderScene, 0);
        d = insertSceneTask(records_updateUITask, 0);
        NODE_U16(d, 0x1C) = 0;
        NODE_U16(d, 0x1E) = 0;
        largeMenuTable_addEntries(recordsLayout, 0x2E0);
        largeMenuTable->flags[MENU_REQUEST_INIT][0] = 1;
        largeMenuTable->flags[MENU_REQUEST_INIT][1] = 1;
        fn_2_6ACF4();
        insertSceneTask(fn_2_71F60, 2);
        {
            f32 zero = 0.0f;
            Vec v;
            v.z = zero;
            v.y = zero;
            v.x = zero;
            fn_2_6AB3C(0, &v, 0.0f);
        }
        fn_2_72054(0, 0);
        fn_2_904A8();
        insertSceneTask(fn_2_9257C, 2);
        for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
            fn_2_903A8(i);
            fn_2_92654(i, 0);
        }
        insertSceneTask(records_menuTask, 2);
        item->state = 0;
        menuWork->page = 0;
        menuWork->_197732 = 0;
        menuControlVariables->currentState = 4;
        break;

    case 4:
        menuControlVariables->currentState = 5;
        break;

    case 5:
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        menuControlVariables->currentState = 6;
        break;

    case 6:
        if (lbl_8037169C[0x12] != 0) {
            menuControlVariables->currentState = 7;
        }
        break;

    case 7:
        if (item->state == 1) {
            menuNumber[5] = 1;
            largeMenuTable->closeRequested = TRUE;
            smallMenuTable->closeRequested = TRUE;
            menuControlVariables->currentState = 8;
        }
        break;

    case 8:
        menuWork->slotTaskExit = 1;
        menuWork->mapTaskExit = 1;
        resetGameStadiumStateOnExit();
        fn_80035B50(10);
        if (screenTextArray.textBanks[TEXT_BANK_RECORDS] != NULL) {
            freeMemoryBlock(screenTextArray.textBanks[TEXT_BANK_RECORDS]);
            screenTextArray.textBanks[TEXT_BANK_RECORDS] = NULL;
        }
        menuControlPtr->_34 = 0;
        menuControlVariables->currentState = 0;
        changeScreenVariables(MENU_SCREEN_MAIN_MENU);
        menuControlPtr->sceneState = 0;
        break;
    }
}

// .text:0x0005DC5C size:0x4A8 mapped:0x8069CCF0
void records_menuTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    switch (menuControlPtr->sceneState) {
    case 0:
        SET_MENU(MENU_HEADER_RECORDS);
        menuControlPtr->sceneState = 1;
        break;

    case 1:
        largeMenuTable->flags[MENU_REQUEST_SHOW][0] = 1;
        largeMenuTable->flags[MENU_REQUEST_SHOW][1] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 2;
        break;

    case 2:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 3;
        }
        break;

    case 3: {
        s16 cursor;

        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            cursor = menuWork->listFirstEntry;
            menuWork->listFirstEntry = (cursor + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            cursor = menuWork->listFirstEntry;
            menuWork->listFirstEntry = (cursor + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            menuControlPtr->sceneState = 4;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = 6;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    }

    case 4:
        largeMenuTable->flags[MENU_REQUEST_HIDE][0] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][1] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 5;
        break;

    case 5:
        if (largeMenuTable->timer-- == 0) {
            largeMenuTable->flags[MENU_REQUEST_SHOW][2] = 1;
            switch (menuWork->listFirstEntry) {
            case 0:
                menuWork->page = 5;
                currentDrawingItem->func = records_mvpPageTask;
                break;
            case 1:
                menuWork->page = 0;
                currentDrawingItem->func = records_trophyPageTask;
                break;
            case 2:
                menuWork->page = 2;
                currentDrawingItem->func = records_toyFieldPageTask;
                break;
            case 3:
                menuWork->page = 3;
                currentDrawingItem->func = records_minigamePageTask;
                break;
            }
            menuControlPtr->sceneState = 0;
        }
        break;

    case 6:
        largeMenuTable->flags[MENU_REQUEST_HIDE][0] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][1] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 7;
        break;

    case 7:
        if (largeMenuTable->timer-- == 0) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            menuControlPtr->sceneState = 8;
        }
        break;

    case 8:
        if (lbl_8037169C[0x13] != 0) {
            menuControlPtr->sceneState = 9;
        }
        break;

    case 9:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        menuControlPtr->sceneState = 0;
        break;

    case 10: {
        DrawingSceneStruct *d = insertSceneTask(records_debugMenuTask, 2);
        NODE_U8(d, 0x28) = 0;
        item->state = 0;
        menuControlPtr->sceneState = 11;
        break;
    }

    case 11:
        if (item->state == 1) {
            menuControlPtr->sceneState = 3;
        }
        break;
    }
}

// .text:0x0005D26C size:0x9F0 mapped:0x8069C300
void records_trophyPageTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    DrawingSceneStruct *d;
    u16 count;
    s8 idx;
    E(u16, INPUT_BUTTON) pad;
    s16 v;
    s32 i;

    switch (menuControlPtr->sceneState) {
    case 0:
        resetGameStadiumStateOnExit();
        menuWork->cameraUnbounded = 2;
        menuWork->_197702 = 0;
        d = insertSceneTask(fn_2_8DFB0, 2);
        NODE_U8(d, 0x28) = 0;
        NODE_U16(d, 0x16) = 0;
        item->state = 0;
        menuControlPtr->sceneState = 1;
        break;

    case 1:
        if (item->state == 1) {
            menuCamera_setPreset(1);
            menuCamera_setFollowSlot(-1);
            menuCamera_setEyeFollowsSlot(0);
            menuCamera_snapToPreset();
            menuControlPtr->sceneState = 2;
        }
        break;

    case 2:
        menuControlPtr->sceneState = 3;
        break;

    case 3:
        menuControlPtr->sceneState = 4;
        break;

    case 4:
        largeMenuTable->flags[MENU_REQUEST_SHOW][3] = 1;
        SET_MENU(0x55);
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 8;
        break;

    case 5:
        menuWork->_197702 = 0;
        d = insertSceneTask(fn_2_8DFB0, 2);
        NODE_U8(d, 0x28) = 0;
        NODE_U16(d, 0x16) = 0;
        item->state = 0;
        menuControlPtr->sceneState = 6;
        break;

    case 6:
        if (item->state == 1) {
            menuCamera_setPreset(1);
            menuCamera_setFollowSlot(-1);
            menuCamera_setEyeFollowsSlot(0);
            menuCamera_snapToPreset();
            menuControlPtr->sceneState = 7;
        }
        break;

    case 7:
        largeMenuTable->flags[MENU_REQUEST_SHOW][3] = 1;
        SET_MENU(0x55);
        largeMenuTable->timer = 0x12;
        menuControlPtr->sceneState = 8;
        break;

    case 8:
        if (largeMenuTable->timer == 0xE) {
            for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
                if (recordsTrophyWon[i] == 1) {
                    fn_2_903A8(i);
                    fn_2_92654(i, 0xD);
                }
            }
        }
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 9;
        }
        break;

    case 9:
        idx = menuWork->activePort;
        pad = g_PadInput[idx].trg;
        if (pad & INPUT_TRIGGER_L) {
            menuWork->page = 6;
            menuControlPtr->sceneState = 10;
            largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][2] = 1;
            largeMenuTable->flags[MENU_REQUEST_HIDE][3] = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_TRIGGER_R) {
            menuWork->page = 6;
            menuControlPtr->sceneState = 10;
            largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][2] = 1;
            largeMenuTable->flags[MENU_REQUEST_HIDE][3] = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = 12;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 10:
        for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
            fn_2_92654(i, 0);
        }
        menuControlPtr->sceneState = 11;
        break;

    case 11:
        restoreMenuHeapMarks();
        currentDrawingItem->func = records_superstarPageTask;
        menuControlPtr->sceneState = 1;
        break;

    case 12:
        largeMenuTable->flags[MENU_REQUEST_SHOW][4] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 13;
        break;

    case 13:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 14;
        }
        break;

    case 14:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == 1) {
                menuControlPtr->sceneState = 18;
            } else {
                menuControlPtr->sceneState = 15;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = 20;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 15:
        largeMenuTable->flags[MENU_REQUEST_HIDE][3] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
            fn_2_92654(i, 0);
        }
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 16;
        break;

    case 16:
        if (largeMenuTable->timer-- == 0) {
            restoreMenuHeapMarks();
            menuControlPtr->sceneState = 17;
        }
        break;

    case 17:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][2] = 1;
        switch (menuWork->listFirstEntry) {
        case 0:
            menuWork->page = 5;
            currentDrawingItem->func = records_mvpPageTask;
            break;
        case 2:
            menuWork->page = 2;
            currentDrawingItem->func = records_toyFieldPageTask;
            break;
        case 3:
            menuWork->page = 3;
            currentDrawingItem->func = records_minigamePageTask;
            break;
        }
        menuControlPtr->sceneState = 0;
        break;

    case 18:
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 19;
        break;

    case 19:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 9;
        }
        break;

    case 20:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
            fn_2_92654(i, 0);
        }
        largeMenuTable->flags[MENU_REQUEST_HIDE][2] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][3] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][0] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][1] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 21;
        break;

    case 21:
        if (largeMenuTable->timer-- == 0) {
            restoreMenuHeapMarks();
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = 0;
        }
        break;

    case 22:
        d = insertSceneTask(records_trophyDebugMenuTask, 2);
        NODE_U8(d, 0x28) = 0;
        item->state = 0;
        menuControlPtr->sceneState = 23;
        break;

    case 23:
        if (item->state == 1) {
            menuControlPtr->sceneState = 9;
        }
        break;
    }

    if (*(u8 *)(lbl_2_bss_340140 + 0x307A) == 3) {
        fn_2_8FD14();
        fn_2_8AEE0();
        fn_2_47FF8();
        fn_2_47CFC();
    }
}

// .text:0x0005CB5C size:0x710 mapped:0x8069BBF0
void records_superstarPageTask(void) {
    s8 idx;
    E(u16, INPUT_BUTTON) pad;

    switch (menuControlPtr->sceneState) {
    case 0:
        largeMenuTable->flags[MENU_REQUEST_SHOW][11] = 1;
        SET_MENU(0x56);
        menuControlPtr->sceneState = 2;
        break;

    case 1:
        largeMenuTable->flags[MENU_REQUEST_SHOW][11] = 1;
        SET_MENU(0x56);
        menuControlPtr->sceneState = 2;
        break;

    case 2:
        menuWork->_197702 = 0;
        menuControlPtr->sceneState = 3;
        break;

    case 3:
        idx = menuWork->activePort;
        pad = g_PadInput[idx].trg;
        if (pad & INPUT_TRIGGER_L) {
            menuWork->page = 0;
            menuControlPtr->sceneState = 5;
            largeMenuTable->flags[MENU_REQUEST_HIDE][11] = 1;
            largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][2] = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_TRIGGER_R) {
            largeMenuTable->flags[MENU_REQUEST_HIDE][11] = 1;
            menuWork->page = 0;
            menuControlPtr->sceneState = 5;
            largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][2] = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = 7;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 4:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 3;
        }
        break;

    case 5:
        menuControlPtr->sceneState = 6;
        break;

    case 6:
        currentDrawingItem->func = records_trophyPageTask;
        menuControlPtr->sceneState = 5;
        break;

    case 7:
        largeMenuTable->flags[MENU_REQUEST_SHOW][4] = 1;
        largeMenuTable->timer = 0x32;
        menuControlPtr->sceneState = 8;
        break;

    case 8:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 9;
        }
        break;

    case 9:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == 1) {
                menuControlPtr->sceneState = 13;
            } else {
                menuControlPtr->sceneState = 10;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = 15;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 10:
        largeMenuTable->flags[MENU_REQUEST_HIDE][11] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->timer = 0x32;
        menuControlPtr->sceneState = 11;
        break;

    case 11:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 12;
        }
        break;

    case 12:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][2] = 1;
        switch (menuWork->listFirstEntry) {
        case 0:
            menuWork->page = 5;
            currentDrawingItem->func = records_mvpPageTask;
            break;
        case 2:
            menuWork->page = 2;
            currentDrawingItem->func = records_toyFieldPageTask;
            break;
        case 3:
            menuWork->page = 3;
            currentDrawingItem->func = records_minigamePageTask;
            break;
        }
        menuControlPtr->sceneState = 0;
        break;

    case 13:
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 14;
        break;

    case 14:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 3;
        }
        break;

    case 15:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        largeMenuTable->flags[MENU_REQUEST_HIDE][11] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][2] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][0] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][1] = 1;
        largeMenuTable->timer = 0x32;
        menuControlPtr->sceneState = 16;
        break;

    case 16:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = 0;
        }
        break;
    }
}

// .text:0x0005C5B8 size:0x5A4 mapped:0x8069B64C
void records_toyFieldPageTask(void) {

    switch (menuControlPtr->sceneState) {
    case 0:
        largeMenuTable->flags[MENU_REQUEST_SHOW][6] = 1;
        SET_MENU(0x57);
        menuControlPtr->sceneState = 1;
        break;

    case 1:
        menuWork->listCursorRow = 0;
        menuControlPtr->sceneState = 2;
        break;

    case 2:
        if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = 5;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 5:
        largeMenuTable->flags[MENU_REQUEST_SHOW][4] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 6;
        break;

    case 6:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 7;
        }
        break;

    case 7:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == 2) {
                menuControlPtr->sceneState = 11;
            } else {
                menuControlPtr->sceneState = 8;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = 13;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 8:
        largeMenuTable->flags[MENU_REQUEST_HIDE][6] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 9;
        break;

    case 9:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 10;
        }
        break;

    case 10:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][2] = 1;
        switch (menuWork->listFirstEntry) {
        case 0:
            menuWork->page = 5;
            currentDrawingItem->func = records_mvpPageTask;
            break;
        case 1:
            menuWork->page = 0;
            currentDrawingItem->func = records_trophyPageTask;
            break;
        case 2:
            menuWork->page = 2;
            menuControlPtr->sceneState = 11;
            break;
        case 3:
            menuWork->page = 3;
            currentDrawingItem->func = records_minigamePageTask;
            break;
        }
        menuControlPtr->sceneState = 0;
        break;

    case 11:
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 12;
        break;

    case 12:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 2;
        }
        break;

    case 13:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        largeMenuTable->flags[MENU_REQUEST_HIDE][6] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][2] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][0] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][1] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 14;
        break;

    case 14:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = 0;
        }
        break;
    }
}

// .text:0x0005B7DC size:0xDDC mapped:0x8069A870
void records_grandPrixMedalPageTask(void) {
    E(u16, INPUT_BUTTON) pad;

    switch (menuControlPtr->sceneState) {
    case 0:
        menuWork->gridCharacter = 0;
        menuWork->gridColumn = 1;
        menuWork->gridRow = 0;
        largeMenuTable->flags[MENU_REQUEST_SHOW][5] = TRUE;
        SET_MENU(0x58);
        menuControlPtr->sceneState = 1;
        break;
    case 1:
        menuControlPtr->sceneState = 2;
        break;
    case 2:
        updateRecordGridCursor();
        pad = RECORD_PAD.trg;
        if (pad & INPUT_TRIGGER_L) {
            menuWork->page = 3;
            menuControlPtr->sceneState = 3;
            largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][2] = TRUE;
            largeMenuTable->flags[MENU_REQUEST_HIDE][5] = TRUE;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_TRIGGER_R) {
            menuWork->page = 3;
            menuControlPtr->sceneState = 3;
            largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][2] = TRUE;
            largeMenuTable->flags[MENU_REQUEST_HIDE][5] = TRUE;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_A) {
            if ((s32)savedRecords->grandPrixBest[menuWork->gridCharacter].points > 0) {
                largeMenuTable->timer = 10;
                largeMenuTable->flags[MENU_REQUEST_SHOW][12] = TRUE;
                copySelectedRecord();
                menuControlPtr->sceneState = 13;
                sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
            } else {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            }
        } else if (pad & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = 5;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 3:
        menuControlPtr->sceneState = 4;
        largeMenuTable->timer = 0x24;
        break;
    case 4:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->func = records_minigamePageTask;
            menuControlPtr->sceneState = 0;
        }
        break;
    case 5:
        largeMenuTable->flags[MENU_REQUEST_SHOW][4] = TRUE;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 6;
        break;
    case 6:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = 7;
        break;
    case 7:
        pad = RECORD_PAD.rep;
        if (pad & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == 3) {
                menuControlPtr->sceneState = 11;
            } else {
                menuControlPtr->sceneState = 8;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = 17;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 8:
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][5] = TRUE;
        largeMenuTable->timer = 0x24;
        menuControlPtr->sceneState = 9;
        break;
    case 9:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = 10;
        break;
    case 10:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][2] = TRUE;
        switch (menuWork->listFirstEntry) {
        case 0:
            menuWork->page = 5;
            currentDrawingItem->func = records_mvpPageTask;
            break;
        case 1:
            menuWork->page = 0;
            currentDrawingItem->func = records_trophyPageTask;
            break;
        case 2:
            menuWork->page = 2;
            currentDrawingItem->func = records_toyFieldPageTask;
            break;
        case 3:
            menuWork->page = 4;
            menuControlPtr->sceneState = 11;
            break;
        }
        menuControlPtr->sceneState = 0;
        break;
    case 11:
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = TRUE;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 12;
        break;
    case 12:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = 2;
        break;
    case 13:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = 14;
        break;
    case 14:
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            largeMenuTable->timer = 4;
            largeMenuTable->flags[MENU_REQUEST_HIDE][12] = TRUE;
            menuControlPtr->sceneState = 15;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            largeMenuTable->timer = 4;
            largeMenuTable->flags[MENU_REQUEST_HIDE][12] = TRUE;
            menuControlPtr->sceneState = 15;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 15:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = 2;
        break;
    case 16:
        break;
    case 17:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        largeMenuTable->flags[MENU_REQUEST_HIDE][5] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][2] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][0] = TRUE;
        largeMenuTable->flags[MENU_REQUEST_HIDE][1] = TRUE;
        largeMenuTable->timer = 0x24;
        menuControlPtr->sceneState = 18;
        break;
    case 18:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = 0;
        }
        break;
    }
}

// .text:0x0005AFB0 size:0x82C mapped:0x8069A044
void records_minigamePageTask(void) {

    switch (menuControlPtr->sceneState) {
    case 0:
        largeMenuTable->flags[MENU_REQUEST_SHOW][7] = 1;
        SET_MENU(0x59);
        largeMenuTable->timer = 0x10;
        menuWork->listCursorRow = 0;
        largeMenuTable->flags[MENU_REQUEST_SHOW][8] = 1;
        menuWork->listEntryCount = 7;
        menuControlPtr->sceneState = 1;
        break;

    case 1:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 2;
        }
        break;

    case 2:
        if (RECORD_PAD.rep & INPUT_BUTTON_LEFT) {
            menuWork->listCursorRow =
                (-1 + menuWork->listEntryCount + menuWork->listCursorRow) % menuWork->listEntryCount;
            largeMenuTable->flags[MENU_REQUEST_REFRESH][7] = 1;
            largeMenuTable->flags[MENU_REQUEST_REFRESH][8] = 1;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            menuControlPtr->sceneState = 3;
        } else if (RECORD_PAD.rep & INPUT_BUTTON_RIGHT) {
            menuWork->listCursorRow = (menuWork->listCursorRow + 1) % menuWork->listEntryCount;
            largeMenuTable->flags[MENU_REQUEST_REFRESH][7] = 1;
            largeMenuTable->flags[MENU_REQUEST_REFRESH][8] = 1;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            menuControlPtr->sceneState = 3;
        } else if (RECORD_PAD.trg & INPUT_TRIGGER_L) {
            menuWork->page = 4;
            menuControlPtr->sceneState = 5;
            largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][2] = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_TRIGGER_R) {
            menuWork->page = 4;
            menuControlPtr->sceneState = 5;
            largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][2] = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = 7;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 3:
        menuControlPtr->sceneState = 4;
        break;

    case 4:
        menuControlPtr->sceneState = 2;
        break;

    case 5:
        largeMenuTable->flags[MENU_REQUEST_HIDE][7] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][8] = 1;
        menuControlPtr->sceneState = 6;
        break;

    case 6:
        currentDrawingItem->func = records_grandPrixMedalPageTask;
        menuControlPtr->sceneState = 0;
        break;

    case 7:
        largeMenuTable->flags[MENU_REQUEST_SHOW][4] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 8;
        break;

    case 8:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 9;
        }
        break;

    case 9:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == 3) {
                menuControlPtr->sceneState = 13;
            } else {
                menuControlPtr->sceneState = 10;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = 15;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 10:
        largeMenuTable->flags[MENU_REQUEST_HIDE][7] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][8] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 11;
        break;

    case 11:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 12;
        }
        break;

    case 12:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][2] = 1;
        switch (menuWork->listFirstEntry) {
        case 0:
            menuWork->page = 5;
            currentDrawingItem->func = records_mvpPageTask;
            break;
        case 1:
            menuWork->page = 0;
            currentDrawingItem->func = records_trophyPageTask;
            break;
        case 2:
            menuWork->page = 2;
            currentDrawingItem->func = records_toyFieldPageTask;
            break;
        case 3:
            menuWork->page = 4;
            menuControlPtr->sceneState = 13;
            break;
        }
        menuControlPtr->sceneState = 0;
        break;

    case 13:
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 14;
        break;

    case 14:
        if (largeMenuTable->timer-- == 0) {
            menuControlPtr->sceneState = 2;
        }
        break;

    case 15:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        largeMenuTable->flags[MENU_REQUEST_HIDE][7] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][8] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][2] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][0] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][1] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 0x10;
        break;

    case 16:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = 0;
        }
        break;
    }
}

// .text:0x0005AF24 size:0x8C mapped:0x80699FB8
void records_openUI(void) {
    DrawingSceneStruct *item;

    menuNumber[0] = MENU_HEADER_RECORDS;
    insertSceneTask(initMenuHeaderScene, 0);
    item = insertSceneTask(records_updateUITask, 0);
    NODE_U16(item, 0x1C) = 0;
    NODE_U16(item, 0x1E) = 0;
    largeMenuTable_addEntries(recordsLayout, 0x2E0);
    largeMenuTable->flags[MENU_REQUEST_INIT][0] = 1;
    largeMenuTable->flags[MENU_REQUEST_INIT][1] = 1;
}

// .text:0x0005AE54 size:0xD0 mapped:0x80699EE8
void records_updateUITask(void) {
    DrawingSceneStruct *item;

    switch (NODE_U16(item = currentDrawingItem, 0x1C)) {
    case 0:
        addSceneElements(item, recordsUIRecords);
        NODE_U16(item, 0x1C) = 1;
        NODE_U16(item, 0x18) = 0;
        break;
    case 1:
        break;
    }
    largeMenuTable_updateEntries(item);
    largeMenuTable_clearFlags();
    if (largeMenuTable->closeRequested != 0) {
        largeMenuTable_hideEntries(item);
        fn_8000F8F4(item);
        text_freeAllBlocks();
        removeSceneElements(item);
        removeCurrentDrawingItem();
        NODE_U16(item, 0x1C) = 0;
        NODE_U16(item, 0x1E) = 0;
        largeMenuTable->closeRequested = FALSE;
    }
}

// .text:0x0005A224 size:0xC30 mapped:0x806992B8
void records_mvpPageTask(void) {
    RecordCharacterFlags *status = &lbl_80354768;
    DrawingSceneStruct *item = currentDrawingItem;
    DrawingSceneStruct *child;
    E(u16, INPUT_BUTTON) pad;

    switch (menuControlPtr->sceneState) {
    case 0:
        menuWork->cameraUnbounded = 2;
        largeMenuTable->flags[MENU_REQUEST_SHOW][9] = 1;
        SET_MENU(0x54);
        menuControlPtr->sceneState = 1;
        break;
    case 1:
        menuWork->gridCharacter = 0;
        menuWork->gridColumn = 1;
        menuWork->gridRow = 0;
        menuCamera_setPreset(recordsCharacterCameraPresets[menuWork->gridCharacter] + 2);
        menuCamera_setFollowSlot(-1);
        menuCamera_setEyeFollowsSlot(0);
        menuCamera_snapToPreset();
        menuControlPtr->sceneState = 2;
        break;
    case 2:
        updateRecordGridCursor();
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            if (status->wasMvp[recordsCharacterToCharID[menuWork->gridCharacter]] != 0) {
                largeMenuTable->timer = 0x10;
                sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
                menuControlPtr->sceneState = 13;
            } else {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            }
        } else if (pad & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            menuControlPtr->sceneState = 5;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 5:
        largeMenuTable->flags[MENU_REQUEST_SHOW][4] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 6;
        break;
    case 6:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = 7;
        break;
    case 7:
        pad = RECORD_PAD.rep;
        if (pad & INPUT_BUTTON_UP) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_DOWN) {
            menuWork->listFirstEntry = (menuWork->listFirstEntry + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            if (menuWork->listFirstEntry == 0) {
                menuControlPtr->sceneState = 11;
            } else {
                menuControlPtr->sceneState = 8;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            menuControlPtr->sceneState = 22;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 8:
        largeMenuTable->flags[MENU_REQUEST_HIDE][9] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->timer = 0x24;
        menuControlPtr->sceneState = 9;
        break;
    case 9:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = 10;
        break;
    case 10:
        largeMenuTable->flags[MENU_REQUEST_RELOAD][2] = 1;
        switch (menuWork->listFirstEntry) {
        case 0:
            menuWork->page = 5;
            menuControlPtr->sceneState = 11;
            break;
        case 1:
            menuWork->page = 0;
            currentDrawingItem->func = records_trophyPageTask;
            break;
        case 2:
            menuWork->page = 2;
            currentDrawingItem->func = records_toyFieldPageTask;
            break;
        case 3:
            menuWork->page = 3;
            currentDrawingItem->func = records_minigamePageTask;
            break;
        }
        menuControlPtr->sceneState = 0;
        break;
    case 11:
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->timer = 0x10;
        menuControlPtr->sceneState = 12;
        break;
    case 12:
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = 2;
        break;
    case 13:
        menuControlPtr->sceneState = 14;
        break;
    case 14:
        menuWork->modelCount = 1;
        child = insertSceneTask(fn_2_8E6A4, 2);
        NODE_U8(child, 0x28) = 0;
        NODE_S16(child, 0x16) = menuWork->gridCharacter;
        item->state = 0;
        menuControlPtr->sceneState = 15;
        break;
    case 15:
        if (item->state == 1) menuControlPtr->sceneState = 16;
        break;
    case 16:
        largeMenuTable->timer = 0x14;
        largeMenuTable->flags[MENU_REQUEST_SHOW][10] = 1;
        menuCamera_setPreset(recordsCharacterCameraPresets[menuWork->gridCharacter] + 2);
        menuControlPtr->sceneState = 17;
        break;
    case 17:
        if (largeMenuTable->timer == 0x10) fn_2_72054(0, 0x11);
        if (largeMenuTable->timer-- == 0) menuControlPtr->sceneState = 18;
        break;
    case 18:
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            largeMenuTable->timer = 0x14;
            largeMenuTable->flags[MENU_REQUEST_HIDE][10] = 1;
            fn_2_72054(0, 0x12);
            menuControlPtr->sceneState = 19;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            largeMenuTable->timer = 0x14;
            largeMenuTable->flags[MENU_REQUEST_HIDE][10] = 1;
            fn_2_72054(0, 0x12);
            menuControlPtr->sceneState = 19;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 19:
        if (largeMenuTable->timer-- == 0) {
            restoreMenuHeapMarks();
            menuControlPtr->sceneState = 20;
        }
        break;
    case 20:
        menuControlPtr->sceneState = 21;
        break;
    case 21:
        restoreMenuHeapMarks();
        menuControlPtr->sceneState = 2;
        break;
    case 22:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        largeMenuTable->flags[MENU_REQUEST_HIDE][9] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][2] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][4] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][0] = 1;
        largeMenuTable->flags[MENU_REQUEST_HIDE][1] = 1;
        largeMenuTable->timer = 0x24;
        menuControlPtr->sceneState = 23;
        break;
    case 23:
        if (largeMenuTable->timer-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            menuControlPtr->sceneState = 0;
        }
        break;
    case 24:
        child = insertSceneTask(records_mvpDebugMenuTask, 2);
        NODE_U8(child, 0x28) = 0;
        item->state = 0;
        menuControlPtr->sceneState = 25;
        break;
    case 25:
        if (item->state == 1) menuControlPtr->sceneState = 18;
        break;
    }
    if (hugeAnimStruct._307A == 2) {
        fn_2_68E68();
        fn_2_47FF8();
        fn_2_47CFC();
    }
    GXSetZCompLoc(GX_FALSE);
}

// .text:0x00059CF8 size:0x52C mapped:0x80698D8C
void records_mvpDebugMenuTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s8 sub = (s8)NODE_U8(item, 0x28);
    s32 slot;
    E(u16, INPUT_BUTTON) pad;
    RecordCharacterFlags *buf = &lbl_80354768;
    s32 i;

    switch (sub) {
    case 0:
        menuWork->debugSubMenuCursor = 0;
        menuWork->debugMenuCursor = 0;
        NODE_U8(item, 0x28) = 1;
        break;

    case 1:
        fn_2_1FFC4(3);
        for (slot = 0; slot < 3; slot++) {
            fn_2_1FF10(slot);
            switch (slot) {
            case 0:
                if (menuWork->debugMenuCursor == slot) {
                    if ((RECORD_PAD.trg & INPUT_BUTTON_A) || g_PadInput[0].substickY > 0x32) {
                        NODE_U8(item, 0x28) = 3;
                    }
                }
                break;

            case 1:
                if (menuWork->debugMenuCursor == slot) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        menuWork->debugCameraActive = 1;
                        menuWork->debugCameraKind = 0;
                        menuWork->cameraMode = 1;
                        recordsMvpDebugDrawEnabled = 1;
                        NODE_U8(item, 0x28) = 2;
                    }
                }
                break;

            case 2:
                if (menuWork->debugMenuCursor == slot) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) {
                        if (buf->wasMvp[0] == 0) {
                            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                                buf->wasMvp[i] = 1;
                            }
                        } else if (buf->wasMvp[0] == 1) {
                            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                                buf->wasMvp[i] = 0;
                            }
                        }
                    }
                }
                break;
            }
        }

        if ((RECORD_PAD.trg & INPUT_BUTTON_B) || g_PadInput[0].substickY > 0x32) {
            NODE_U8(item, 0x28) = 3;
        }
        break;

    case 2:
        fn_2_1FF14(1);
        for (slot = 0; slot < 1; slot++) {
            fn_2_1FF0C(slot);
            switch (slot) {
            case 0:
                if (menuWork->debugSubMenuCursor == slot) {
                    pad = RECORD_PAD.trg;
                    if (pad & INPUT_BUTTON_B) {
                        menuWork->debugCameraActive = 0;
                        menuWork->debugCameraKind = 0;
                        menuWork->debugSubMenuCursor = 0;
                        menuWork->cameraMode = 0;
                        NODE_U8(item, 0x28) = 1;
                    } else {
                        if (pad & INPUT_BUTTON_A) {
                            recordsMvpDebugDrawEnabled ^= 1;
                        } else if (pad & INPUT_BUTTON_START) {
                            menuCamera_snapToPreset();
                        }
                    }
                    if ((s8)recordsMvpDebugDrawEnabled != 0) {
                        addMenuDrawCallback();
                    }
                }
                break;
            }
        }
        break;

    case 3:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        NODE_U8(item, 0x28) = 0;
        break;
    }
}

// .text:0x0005979C size:0x55C mapped:0x80698830
void records_trophyDebugMenuTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s8 sub = (s8)NODE_U8(item, 0x28);
    s32 slot;

    switch (sub) {
    case 0:
        menuWork->debugSubMenuCursor = 0;
        menuWork->debugMenuCursor = 0;
        NODE_U8(item, 0x28) = 1;
        break;

    case 1:
        fn_2_1FFC4(4);
        for (slot = 0; slot < 4; slot++) {
            fn_2_1FF10(slot);
            switch (slot) {
            case 0:
                if (menuWork->debugMenuCursor == slot) {
                    if ((RECORD_PAD.trg & INPUT_BUTTON_A) || g_PadInput[0].substickY > 0x32) {
                        NODE_U8(item, 0x28) = 4;
                    }
                }
                break;

            case 1:
                if (menuWork->debugMenuCursor == slot) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        menuWork->debugCameraActive = 1;
                        menuWork->debugCameraKind = 0;
                        menuWork->cameraMode = 1;
                        recordsTrophyDebugDrawEnabled = 1;
                        NODE_U8(item, 0x28) = 2;
                    }
                }
                break;

            case 2:
                if (menuWork->debugMenuCursor == slot) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        menuWork->debugCameraActive = 1;
                        menuWork->debugCameraKind = 2;
                        NODE_U8(item, 0x28) = 3;
                    }
                }
                break;

            case 3:
                if (menuWork->debugMenuCursor == slot) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        superstarFlagsPtr->bowserUnlocked ^= 1;
                        records_refreshTrophies();
                    }
                }
                break;
            case 4:
                break;
            }
        }

        if ((RECORD_PAD.trg & INPUT_BUTTON_B) || g_PadInput[0].substickY > 0x32) {
            NODE_U8(item, 0x28) = 4;
        }
        break;

    case 2:
        fn_2_1FF14(1);
        for (slot = 0; slot < 1; slot++) {
            fn_2_1FF0C(slot);
            switch (slot) {
            case 0:
                if (menuWork->debugSubMenuCursor == slot) {
                    if (RECORD_PAD.trg & INPUT_BUTTON_B) {
                        menuWork->debugCameraActive = 0;
                        menuWork->debugCameraKind = 0;
                        menuWork->debugSubMenuCursor = 0;
                        menuWork->cameraMode = 0;
                        NODE_U8(item, 0x28) = 1;
                    } else if (RECORD_PAD.trg & INPUT_BUTTON_A) {
                        recordsTrophyDebugDrawEnabled ^= 1;
                    } else if (RECORD_PAD.trg & INPUT_BUTTON_START) {
                        menuCamera_snapToPreset();
                    }
                    if ((s8)recordsTrophyDebugDrawEnabled != 0) {
                        addMenuDrawCallback();
                    }
                }
                break;
            }
        }
        break;

    case 3:
        fn_2_1FF14(1);
        for (slot = 0; slot < 1; slot++) {
            fn_2_1FF0C(slot);
            switch (slot) {
            case 0:
                if (menuWork->debugSubMenuCursor == slot) {
                    if (RECORD_PAD.trg & INPUT_BUTTON_B) {
                        menuWork->debugCameraActive = 0;
                        menuWork->debugCameraKind = 0;
                        menuWork->debugSubMenuCursor = 0;
                        NODE_U8(item, 0x28) = 1;
                    } else if ((RECORD_PAD.trg & INPUT_TRIGGER_L) && (RECORD_PAD.hold & INPUT_BUTTON_A)) {
                        menuWork->debugMapObject = (menuWork->debugMapObject + 28) % 29;
                    } else if ((RECORD_PAD.trg & INPUT_TRIGGER_R) && (RECORD_PAD.hold & INPUT_BUTTON_A)) {
                        menuWork->debugMapObject = (menuWork->debugMapObject + 1) % 29;
                    } else if (RECORD_PAD.rep & INPUT_BUTTON_Y) {
                        *(f32 *)(challengeState + menuWork->debugMapObject * 0xBC + 0x2208) -= 0.1f;
                    } else if (RECORD_PAD.rep & INPUT_BUTTON_X) {
                        *(f32 *)(challengeState + menuWork->debugMapObject * 0xBC + 0x2208) += 0.1f;
                    }
                }
                break;
            }
        }
        break;

    case 4:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        NODE_U8(item, 0x28) = 0;
        break;
    }
}
