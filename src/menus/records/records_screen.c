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

typedef struct TextFadeRecord {
    TextHandleRec base;
    s16 fade;
    s16 channel;
} TextFadeRecord;

extern u8 *challengeState;
extern E(u8, CHAR_ID) recordsCharacterToCharID[32];
extern s16 recordsMinigameTabToRowFrame[];
extern s16 recordsMinigameTabToIconFrame[];
extern u8 *menuControlPtr;
extern u8 recordsScreenTextFileDescriptor[];
extern u8 menuBarsFileDescriptorRecordsScreen[];
extern u8 menuNumber[0x28];
extern u8 *largeMenuTable;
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
extern u8 *smallMenuTable;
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

#define REC_TIMER(rec) (*(s16 *)(rec)->unk6)
#define REC_OBJECT(scene, rec) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (rec)->handle].object)

static inline void clearRecFlag2(TextScene *scene, TextHandleRec *rec) {
    graphicsRelatedArray[scene->firstHandle + rec->handle].object->flags &= ~UI_FLAG_VISIBLE;
}

static inline void setRecFlag2(TextScene *scene, TextHandleRec *rec) {
    graphicsRelatedArray[scene->firstHandle + rec->handle].object->flags |= UI_FLAG_VISIBLE;
}

static inline void stepRecObjectState(TextScene *scene, TextHandleRec *rec) {
    TextGraphicsObject *obj;
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        ((UIRecord *)obj)->playMode = UI_PLAY_FORWARD;
        rec->state = 0x25;
        break;
    case 5:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        ((UIRecord *)obj)->playMode = UI_PLAY_BACKWARD;
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            ((UIRecord *)obj)->playMode = UI_PLAY_STOP;
            rec->state = 7;
        }
        break;
    case 7:
        clearRecFlag2(scene, rec);
        break;
    case 0x25:
        break;
    }
}

static inline void setRecFrame(TextScene *scene, TextHandleRec *rec, u32 value) {
    GraphicsArrayEntry *entry = &graphicsRelatedArray[scene->firstHandle + rec->handle];

    ((UIRecord *)entry->object)->frame = value;
}

static inline void setRecPlayMode(TextScene *scene, TextHandleRec *rec, u8 value) {
    GraphicsArrayEntry *entry = &graphicsRelatedArray[scene->firstHandle + rec->handle];

    ((UIRecord *)entry->object)->playMode = value;
}

static inline void syncRecFlag2ByWork(TextScene *scene, TextHandleRec *rec, BOOL invert) {
    s16 work = menuWork->page;

    if (work == 2 || work == 5) {
        if (invert) {
            clearRecFlag2(scene, rec);
        } else {
            setRecFlag2(scene, rec);
        }
    } else {
        if (invert) {
            setRecFlag2(scene, rec);
        } else {
            clearRecFlag2(scene, rec);
        }
    }
}

static inline void stepRecWorkState(TextScene *scene, TextHandleRec *rec, BOOL invert) {
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        syncRecFlag2ByWork(scene, rec, invert);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 8:
    case 0x1E:
    case 0x21:
        REC_TIMER(rec) = 1;
        rec->state++;
        break;
    case 9:
    case 0x1F:
    case 0x22:
        if (REC_TIMER(rec)-- <= 0) {
            syncRecFlag2ByWork(scene, rec, invert);
            rec->state = 0x25;
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

static inline void loadIconFromWork(TextScene *scene, TextHandleRec *rec) {
    s16 work = menuWork->page;

    load_Icon(scene, rec->handle, 1, 0x41, work);
}

// Upper halfword of the object's +0x5C word (the level).
static inline u32 recObjectLevel(TextScene *scene, TextHandleRec *rec) {
    GraphicsArrayEntry *entry = &graphicsRelatedArray[scene->firstHandle + rec->handle];

    return ((UIRecord *)entry->object)->frame >> 16;
}

// Shared state machine body for the record handlers that toggle flag 2.
static inline void stepRecFlag2State(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 0x25:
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
void records_hideLayoutRecord(TextScene *scene, TextHandleRec *rec) {
    clearRecFlag2(scene, rec);
}

// .text:0x000681A0 size:0x94 mapped:0x806A7234
void records_updateStaticRecord(TextScene *scene, TextHandleRec *rec) {
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        rec->state = 0x26;
        break;
    case 2:
        rec->state = 0x25;
        break;
    case 1:
    case 5:
    case 0x25:
        break;
    }
}

// .text:0x00067FEC size:0x1B4 mapped:0x806A7080
void records_updateMenuPanel(TextScene *scene, TextHandleRec *rec) {
    stepRecObjectState(scene, rec);
}

// .text:0x00067D48 size:0x2A4 mapped:0x806A6DDC
void records_updateMenuOption(TextScene *scene, TextHandleRec *rec) {
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        setRecFrame(scene, rec, 0);
        rec->state = 0x25;
        break;
    case 0x25:
        if (menuWork->listFirstEntry == rec->unkA) {
            if (recObjectLevel(scene, rec) >= 5) {
                setRecFrame(scene, rec, 5 << 16);
                setRecPlayMode(scene, rec, UI_PLAY_STOP);
            } else {
                setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
            }
        } else {
            if (recObjectLevel(scene, rec) == 0) {
                setRecFrame(scene, rec, 0);
                setRecPlayMode(scene, rec, UI_PLAY_STOP);
            } else {
                setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
            }
        }
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if (recObjectLevel(scene, rec) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        clearRecFlag2(scene, rec);
        break;
    case 1:
        break;
    }    load_Icon(scene, rec->handle, 2, 0x3A, rec->unkA);
}

// .text:0x00067B94 size:0x1B4 mapped:0x806A6C28
void records_updateTitleBar(TextScene *scene, TextHandleRec *rec) {
    stepRecObjectState(scene, rec);
}

// .text:0x00067780 size:0x414 mapped:0x806A6814
void records_updatePageTitle(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        setRecFrame(scene, rec, 5 << 16);
        loadIconFromWork(scene, rec);
        rec->state = 0x25;
        break;
    case 30:
        setRecFrame(scene, rec, 5 << 16);
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 0x1F;
        break;
    case 31:
        if (recObjectLevel(scene, rec) == 0) {
            loadIconFromWork(scene, rec);
            setRecFrame(scene, rec, 10 << 16);
            setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
            rec->state = 0x20;
        }
        break;
    case 32:
        if (recObjectLevel(scene, rec) <= 5) {
            setRecFrame(scene, rec, 5 << 16);
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 0x26;
        }
        break;
    case 33:
        setRecFrame(scene, rec, 5 << 16);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x22;
        break;
    case 34:
        if (recObjectLevel(scene, rec) >= 0xA) {
            loadIconFromWork(scene, rec);
            setRecFrame(scene, rec, 0);
            setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
            rec->state = 0x23;
        }
        break;
    case 35:
        if (recObjectLevel(scene, rec) >= 5) {
            setRecFrame(scene, rec, 5 << 16);
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 0x26;
        }
        break;
    case 8:
        loadIconFromWork(scene, rec);
        setRecFrame(scene, rec, 5 << 16);
        rec->state = 0x26;
        break;
    case 5:
        setRecFrame(scene, rec, 5 << 16);
        break;
    case 0x25:
        break;
    }
}

// .text:0x00067588 size:0x1F8 mapped:0x806A661C
void records_updatePairedPageFrame(TextScene *scene, TextHandleRec *rec) {
    stepRecWorkState(scene, rec, TRUE);
}

// .text:0x00067390 size:0x1F8 mapped:0x806A6424
void records_updateSinglePageFrame(TextScene *scene, TextHandleRec *rec) {
    stepRecWorkState(scene, rec, FALSE);
}

// .text:0x000671DC size:0x1B4 mapped:0x806A6270
void records_updatePageSelectPanel(TextScene *scene, TextHandleRec *rec) {
    stepRecObjectState(scene, rec);
}

// .text:0x00066FC8 size:0x214 mapped:0x806A605C
void records_updatePageSelectOption(TextScene *scene, TextHandleRec *rec) {
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        load_Icon(scene, rec->handle, 2, 0x3A, rec->unkA);
        setRecFlag2(scene, rec);
        setRecFrame(scene, rec, 0);
        rec->state = 0x25;
        break;
    case 0x25:
        if (menuWork->listFirstEntry == rec->unkA) {
            if (recObjectLevel(scene, rec) >= 5) {
                setRecFrame(scene, rec, 5 << 16);
                setRecPlayMode(scene, rec, UI_PLAY_STOP);
            } else {
                setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
            }
        } else {
            if (recObjectLevel(scene, rec) == 0) {
                setRecFrame(scene, rec, 0);
                setRecPlayMode(scene, rec, UI_PLAY_STOP);
            } else {
                setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
            }
        }
        load_Icon(scene, rec->handle, 2, 0x3A, rec->unkA);
        break;
    case 1:
    case 5:
        break;
    }
}

// .text:0x00066E14 size:0x1B4 mapped:0x806A5EA8
void records_updateMedalGridPanel(TextScene *scene, TextHandleRec *rec) {
    stepRecObjectState(scene, rec);
}

// .text:0x00066CC4 size:0x150 mapped:0x806A5D58
void records_updateMedalGridCell(TextScene *scene, TextHandleRec *rec) {
    stepRecFlag2State(scene, rec);
}

// .text:0x00066AEC size:0x1D8 mapped:0x806A5B80
void records_updateMedalGridPortrait(TextScene *scene, TextHandleRec *rec) {
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        load_Icon(scene, rec->handle, 1, 0x43, rec->unk10);
        if ((s32)savedRecords->grandPrixBest[rec->unk10].points > 0) {
            setRecFrame(scene, rec, 0);
        } else {
            setRecFrame(scene, rec, 1 << 16);
        }
        setRecFlag2(scene, rec);
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00066884 size:0x268 mapped:0x806A5918
void records_updateMedalGridMedal(TextScene *scene, TextHandleRec *rec) {
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        switch (savedRecords->grandPrixBestPlace[rec->unk10]) {
        case 3:
            setRecFlag2(scene, rec);
            setRecFrame(scene, rec, 0);
            break;
        case 2:
            setRecFlag2(scene, rec);
            setRecFrame(scene, rec, 1 << 16);
            break;
        case 1:
            setRecFlag2(scene, rec);
            setRecFrame(scene, rec, 2 << 16);
            break;
        case 0:
            clearRecFlag2(scene, rec);
            break;
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x0006675C size:0x128 mapped:0x806A57F0
void records_updateMedalGridStar(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 0x25:
        break;
    }
}

// .text:0x000665C0 size:0x19C mapped:0x806A5654
void records_updateMedalGridUnearnedMark(TextScene *scene, TextHandleRec *rec) {
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        if (savedRecords->grandPrixBestPlace[rec->unk10] == 3) {
            clearRecFlag2(scene, rec);
        } else {
            setRecFlag2(scene, rec);
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x0006633C size:0x284 mapped:0x806A53D0
void records_updateMedalGridCursor(TextScene *scene, TextHandleRec *rec) {
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        if (menuWork->gridCharacter == rec->unk10) {
            setRecFlag2(scene, rec);
            setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        } else {
            clearRecFlag2(scene, rec);
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
        }
        rec->state = 0x25;
        break;
    case 0x25:
        if (menuWork->gridCharacter == rec->unk10) {
            setRecFlag2(scene, rec);
            setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        } else {
            clearRecFlag2(scene, rec);
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
        }
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 1:
        break;
    }
}

// .text:0x00066188 size:0x1B4 mapped:0x806A521C
void records_updateMvpGridPanel(TextScene *scene, TextHandleRec *rec) {
    stepRecObjectState(scene, rec);
}

// .text:0x00066038 size:0x150 mapped:0x806A50CC
void records_updateMvpGridCell(TextScene *scene, TextHandleRec *rec) {
    stepRecFlag2State(scene, rec);
}

// .text:0x00065E50 size:0x1E8 mapped:0x806A4EE4
void records_updateMvpGridPortrait(TextScene *scene, TextHandleRec *rec) {
    RecordCharacterFlags *status = &lbl_80354768;
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        load_Icon(scene, rec->handle, 1, 0x43, rec->unk10);
        if ((s32)status->wasMvp[recordsCharacterToCharID[rec->unk10]] == 1) {
            setRecFrame(scene, rec, 0);
        } else {
            setRecFrame(scene, rec, 1 << 16);
        }
        setRecFlag2(scene, rec);
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

static inline void tickRecTimer(TextScene *scene, TextHandleRec *rec) {
    if (REC_TIMER(rec)-- <= 0) {
        clearRecFlag2(scene, rec);
    }
}

static inline void setRecRank(TextScene *scene, TextHandleRec *rec) {
    s32 index;

    if (*(s16 *)rec->unkC == 6) {
        index = menuWork->rankings.toyField[rec->unkA].charID;
    } else {
        index = menuWork->rankings.minigames[menuWork->listCursorRow][rec->unkA].charID;
    }
    setRecFrame(scene, rec, (u32)index << 16);
}

static inline void stepRecSettingsLevel(TextScene *scene, TextHandleRec *rec, GameInitVariables *settings) {
    if (*(s16 *)rec->unkC == 6) {
        setRecFrame(scene, rec, 6 << 16);
    } else {
        if (menuWork->listCursorRow == 5 && settings->_12 == 0) {
            clearRecFlag2(scene, rec);
            rec->state = 0x25;
            return;
        }
        if (menuWork->listCursorRow == 6 && settings->_12 <= 1) {
            clearRecFlag2(scene, rec);
            rec->state = 0x25;
            return;
        }
        setRecFrame(scene, rec, (u32)recordsMinigameTabToRowFrame[menuWork->listCursorRow] << 16);
    }
    setRecFlag2(scene, rec);
    rec->state = 0x25;
}

// Reset playback after making the record visible.
static inline void stepRecLevelObjStateFlagFirst(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    TextGraphicsObject *obj;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        setRecFrame(scene, rec, 0);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        clearRecFlag2(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// Start playback from the record's existing frame.
static inline void stepRecObjState(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    TextGraphicsObject *obj;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        clearRecFlag2(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// Flag-only record: case 5 clears the object's +0x68 byte, case 6 clears flag 2 and moves to 7.
static inline void stepRecFlagOnlyState(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_STOP);
        rec->state = 6;
        break;
    case 6:
        clearRecFlag2(scene, rec);
        rec->state = 7;
        break;
    case 0x25:
        break;
    }
}

static inline void syncRecFlag2(TextScene *scene, TextHandleRec *rec) {
    if (menuWork->gridCharacter == rec->unk10) {
        setRecFlag2(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
    } else {
        clearRecFlag2(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_STOP);
    }
}

// Level-word body shared by fn_2_636A4, fn_2_63BEC, fn_2_63F58, fn_2_64128 and records_updateRankingPanel.
static inline void stepRecObjLevelState(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    TextGraphicsObject *obj;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFrame(scene, rec, 0);
        setRecFlag2(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        clearRecFlag2(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// .text:0x00065C84 size:0x1CC mapped:0x806A4D18
void records_updateMvpGridAward(TextScene *scene, TextHandleRec *rec) {
    RecordCharacterFlags *status = &lbl_80354768;
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        if ((s32)status->wasMvp[recordsCharacterToCharID[rec->unk10]] == 1) {
            setRecFlag2(scene, rec);
            setRecFrame(scene, rec, 3 << 16);
        } else {
            clearRecFlag2(scene, rec);
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        tickRecTimer(scene, rec);
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00065A00 size:0x284 mapped:0x806A4A94
void records_updateMvpGridCursor(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    s16 *timer;
    s16 prev;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        syncRecFlag2(scene, rec);
        rec->state = 0x25;
        break;
    case 0x25:
        syncRecFlag2(scene, rec);
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        timer = (s16 *)((u8 *)rec + 0x6);
        prev = *timer;
        *timer = prev - 1;
        if (prev <= 0) {
            clearRecFlag2(scene, rec);
        }
        break;
    }
}

// .text:0x00065850 size:0x1B0 mapped:0x806A48E4
void records_updateMvpGridUnearnedMark(TextScene *scene, TextHandleRec *rec) {
    RecordCharacterFlags *status = &lbl_80354768;
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        if ((s32)status->wasMvp[recordsCharacterToCharID[rec->unk10]] != 0) {
            clearRecFlag2(scene, rec);
        } else {
            setRecFlag2(scene, rec);
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6:
        tickRecTimer(scene, rec);
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00065648 size:0x208 mapped:0x806A46DC
void records_updateMvpProfilePanel(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    TextGraphicsObject *obj;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 0x25:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) >= 0x78) {
            ((UIRecord *)obj)->frame = 0xD0000;
        }
        break;
    case 5:
        setRecFrame(scene, rec, 0xC0000);
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        clearRecFlag2(scene, rec);
        break;
    }
}

// .text:0x000653D4 size:0x274 mapped:0x806A4468
void records_updateMvpProfileText(TextScene *scene, TextHandleRec *rec) {
    TextFadeRecord *fadeRecord = (TextFadeRecord *)rec;
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        fadeRecord->fade = 0;
        fadeRecord->channel = text_initializeNewChannel((UnkText988Arg *)scene, rec->handle, rec->unk10, TEXT_BANK_RECORDS, TEXT_RECORDS_CHARACTER_PROFILE_BASE, 0);
        rec->state = 0x26;
        break;
    case 2:
        text_setPtrToWhereCharsAreStored(fadeRecord->channel, TEXT_BANK_RECORDS, menuWork->gridCharacter + TEXT_RECORDS_CHARACTER_PROFILE_BASE);
        REC_TIMER(rec) = 8;
        rec->state = 3;
        break;
    case 3:
        if (REC_TIMER(rec)-- <= 0) {
            setRecFlag2(scene, rec);
            rec->state = 4;
        }
        break;
    case 4:
        fadeRecord->fade += (0xFF - fadeRecord->fade) / 4;
        fadeRecord->fade++;
        if (fadeRecord->fade > 0xFF) {
            fadeRecord->fade = 0xFF;
        }
        if (fadeRecord->fade >= 0xFF) {
            rec->state = 0x25;
        }
        break;
    case 0x25:
        rec->state = 0x25;
        break;
    case 5:
        clearRecFlag2(scene, rec);
        rec->state = 6;
        break;
    case 6:
        fadeRecord->fade += -fadeRecord->fade / 4;
        fadeRecord->fade--;
        if (fadeRecord->fade < 0) {
            fadeRecord->fade = 0;
        }
        break;
    case 1:
        break;
    }
    REC_OBJECT(scene, rec)->rgba = fadeRecord->fade | (REC_OBJECT(scene, rec)->rgba & 0xFFFFFF00);
}

// .text:0x00065258 size:0x17C mapped:0x806A42EC
void fn_2_65258(TextScene *scene, TextHandleRec *rec) {
    stepRecFlagOnlyState(scene, rec);
}

// .text:0x000650A4 size:0x1B4 mapped:0x806A4138
void records_updateMinigameTabPanel(TextScene *scene, TextHandleRec *rec) {
    stepRecObjState(scene, rec);
}

// .text:0x00064E20 size:0x284 mapped:0x806A3EB4
void records_updateMinigameTab(TextScene *scene, TextHandleRec *rec) {
    GameInitVariables *settings = &g_d_GameSettings;
    s32 frame;
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        frame = recordsMinigameTabToIconFrame[rec->unkA];
        if (rec->unkA == 5 && settings->_12 == 0) {
            frame = 7;
        } else if (rec->unkA == 6 && settings->_12 <= 1) {
            frame = 7;
        }
        load_Icon(scene, rec->handle, 1, 0x1D, frame);
        setRecFlag2(scene, rec);
        if (menuWork->listCursorRow == rec->unkA) {
            setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        }
        rec->state = 0x25;
        break;
    case 0x11:
        if (menuWork->listCursorRow == rec->unkA) {
            setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        } else {
            setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        }
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((REC_OBJECT(scene, rec)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        clearRecFlag2(scene, rec);
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00064C50 size:0x1D0 mapped:0x806A3CE4
void records_updateRankingPanel(TextScene *scene, TextHandleRec *rec) {
    stepRecObjLevelState(scene, rec);
}

// .text:0x000648CC size:0x384 mapped:0x806A3960
void records_updateRankingRowPanel(TextScene *scene, TextHandleRec *rec) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        stepRecSettingsLevel(scene, rec, settings);
        break;
    case 0x11:
        stepRecSettingsLevel(scene, rec, settings);
        break;
    case 5:
        REC_TIMER(rec) = 0x1A;
        rec->state = 6;
        break;
    case 6:
        tickRecTimer(scene, rec);
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x000646FC size:0x1D0 mapped:0x806A3790
void fn_2_646FC(TextScene *scene, TextHandleRec *rec) {
    stepRecLevelObjStateFlagFirst(scene, rec);
}

// .text:0x0006452C size:0x1D0 mapped:0x806A35C0
void records_updateRankingPortraitFrame(TextScene *scene, TextHandleRec *rec) {
    stepRecLevelObjStateFlagFirst(scene, rec);
}

// .text:0x000642F8 size:0x234 mapped:0x806A338C
void records_updateRankingPortrait(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFlag2(scene, rec);
        setRecRank(scene, rec);
        rec->state = 0x25;
        break;
    case 0x11:
        setRecRank(scene, rec);
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x1A;
        rec->state = 6;
        break;
    case 6:
        tickRecTimer(scene, rec);
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00064128 size:0x1D0 mapped:0x806A31BC
void fn_2_64128(TextScene *scene, TextHandleRec *rec) {
    stepRecObjLevelState(scene, rec);
}

// .text:0x00063F58 size:0x1D0 mapped:0x806A2FEC
void fn_2_63F58(TextScene *scene, TextHandleRec *rec) {
    stepRecObjLevelState(scene, rec);
}

// .text:0x00063DBC size:0x19C mapped:0x806A2E50
void fn_2_63DBC(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    s16 *timer;
    s16 prev;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFrame(scene, rec, 0);
        setRecFlag2(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 0x11:
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x1A;
        rec->state = 6;
        break;
    case 6:
        timer = (s16 *)((u8 *)rec + 0x6);
        prev = *timer;
        *timer = prev - 1;
        if (prev <= 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        clearRecFlag2(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// .text:0x00063BEC size:0x1D0 mapped:0x806A2C80
void fn_2_63BEC(TextScene *scene, TextHandleRec *rec) {
    stepRecObjLevelState(scene, rec);
}

// .text:0x00063A64 size:0x188 mapped:0x806A2AF8
void fn_2_63A64(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFrame(scene, rec, 0);
        setRecFlag2(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x19;
        rec->state = 6;
        break;
    case 6:
        tickRecTimer(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// .text:0x00063874 size:0x1F0 mapped:0x806A2908
void records_updateRankingPlace(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    TextGraphicsObject *obj;

    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        clearRecFlag2(scene, rec);
        rec->state = 0x26;
        break;
    case 2:
        setRecFrame(scene, rec, 0);
        load_Icon(scene, rec->handle, 1, 0x12, rec->unkA);
        setRecFlag2(scene, rec);
        setRecPlayMode(scene, rec, UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 5:
        setRecPlayMode(scene, rec, UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        obj = graphicsRelatedArray[scene->firstHandle + rec->handle].object;
        if ((((UIRecord *)obj)->frame >> 16) == 0) {
            setRecPlayMode(scene, rec, UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        clearRecFlag2(scene, rec);
        break;
    case 0x25:
        break;
    }
}

// .text:0x000636A4 size:0x1D0 mapped:0x806A2738
void fn_2_636A4(TextScene *scene, TextHandleRec *rec) {
    stepRecObjLevelState(scene, rec);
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

static inline void nodeSetPlayMode(TextGraphicsObject *node, u8 value) {
    ((UIRecord *)node)->playMode = value;
}

static inline void nodeSetFrame(TextGraphicsObject *node, u32 value) {
    ((UIRecord *)node)->frame = value;
}

static inline u32 nodeFrame(TextGraphicsObject *node) {
    return ((UIRecord *)node)->frame;
}

// .text:0x00063570 size:0x134 mapped:0x806A2604
void fn_2_63570(TextScene *scene, TextHandleRec *rec) {
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        rec->state = 0x25;
        break;
    case 0x11:
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x1A;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

static inline s32 selectedScore(TextHandleRec *rec) {
    return menuWork->rankings.minigames[menuWork->listCursorRow][rec->unkA].score;
}

static inline void drawRankingDigit(TextScene *scene, TextHandleRec *rec) {
    // The ten rows each have four digit descriptors with unk10 from 0 to 3.
    s32 digit;

    if (*(s16 *)rec->unkC == 6) {
        switch (rec->unk10) {
        case 0:
            digit = (menuWork->rankings.toyField[rec->unkA].score / 1000) % 10;
            break;
        case 1:
            digit = (menuWork->rankings.toyField[rec->unkA].score / 100) % 10;
            break;
        case 2:
            digit = (menuWork->rankings.toyField[rec->unkA].score / 10) % 10;
            break;
        case 3:
            digit = menuWork->rankings.toyField[rec->unkA].score % 10;
            break;
        }
    } else {
        switch (rec->unk10) {
        case 0:
            digit = (selectedScore(rec) / 1000) % 10;
            break;
        case 1:
            digit = (selectedScore(rec) / 100) % 10;
            break;
        case 2:
            digit = (selectedScore(rec) / 10) % 10;
            break;
        case 3:
            digit = selectedScore(rec) % 10;
            break;
        }
    }
    load_Icon(scene, rec->handle, 1, 0x16, digit);
}

// .text:0x00062D18 size:0x858 mapped:0x806A1DAC
void records_updateRankingScoreDigit(TextScene *scene, TextHandleRec *rec) {
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
        nodeSetFrame(nodeOf(scene, rec), 0);
        nodeShow(nodeOf(scene, rec));
        drawRankingDigit(scene, rec);
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 0x25;
        break;
    case 0x11:
        nodeShow(nodeOf(scene, rec));
        drawRankingDigit(scene, rec);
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
    case 1:
    case 0x25:
        break;
    }
}

static inline s32 selectedRankingCount(TextHandleRec *rec) {
    return menuWork->rankings.minigames[menuWork->listCursorRow][rec->unkA].count;
}

// .text:0x00062A38 size:0x2E0 mapped:0x806A1ACC
void records_updateRankingHitPower(TextScene *scene, TextHandleRec *rec) {
    s32 value;
    s32 hundreds;
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 0x11:
        if (menuWork->listCursorRow == 0) {
            nodeSetFrame(nodeOf(scene, rec), 0);
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
            hundreds = (selectedRankingCount(rec) / 100) % 10;
            value = selectedRankingCount(rec);
            load_Icon(scene, rec->handle, 3, 6, value % 10);
            load_Icon(scene, rec->handle, 4, 6, (value / 10) % 10);
            load_Icon(scene, rec->handle, 5, 6, hundreds);
        } else {
            nodeHide(nodeOf(scene, rec));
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
    case 1:
    case 0x25:
        break;
    }
}

static inline void updateGroupSixIndicator(TextScene *scene, TextHandleRec *rec) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 0x11:
        if (menuWork->listCursorRow == 6 && settings->_12 <= 1) {
            nodeHide(nodeOf(scene, rec));
            rec->state = 0x25;
        } else {
            if (menuWork->listCursorRow == 6) {
                nodeSetFrame(nodeOf(scene, rec), 0);
                nodeShow(nodeOf(scene, rec));
                nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
            } else {
                nodeHide(nodeOf(scene, rec));
            }
            rec->state = 0x25;
        }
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
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x000627F4 size:0x244 mapped:0x806A1888
void fn_2_627F4(TextScene *scene, TextHandleRec *rec) {
    updateGroupSixIndicator(scene, rec);
}

// .text:0x000625B0 size:0x244 mapped:0x806A1644
void records_updateRankingGradeLabel(TextScene *scene, TextHandleRec *rec) {
    updateGroupSixIndicator(scene, rec);
}

// .text:0x000623AC size:0x204 mapped:0x806A1440
void records_updateRankingGrade(TextScene *scene, TextHandleRec *rec) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 0x11:
        if (menuWork->listCursorRow == 6 && settings->_12 <= 1) {
            nodeHide(nodeOf(scene, rec));
            rec->state = 0x25;
        } else {
            if (menuWork->listCursorRow == 6) {
                nodeSetFrame(nodeOf(scene, rec), fn_8006C100(selectedScore(rec)) << 16);
                nodeShow(nodeOf(scene, rec));
            } else {
                nodeHide(nodeOf(scene, rec));
            }
            rec->state = 0x25;
        }
        break;
    case 5:
        REC_TIMER(rec) = 0x1A;
        rec->state = 6;
        break;
    case 6:
        if (REC_TIMER(rec)-- <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00062110 size:0x29C mapped:0x806A11A4
void records_updateMinigameLockedNotice(TextScene *scene, TextHandleRec *rec) {
    GameInitVariables *settings = &g_d_GameSettings;
    s16 state = largeMenuTable_getRequestedState(rec);

    if (state != -1) {
        rec->state = state;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 2:
    case 0x11:
        if (menuWork->listCursorRow == 5 && settings->_12 == 0) {
            nodeSetFrame(nodeOf(scene, rec), 0);
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        } else if (menuWork->listCursorRow == 6 && settings->_12 <= 1) {
            nodeSetFrame(nodeOf(scene, rec), 0);
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        } else {
            nodeHide(nodeOf(scene, rec));
        }
        rec->state = 0x25;
        break;
    case 5:
        nodeSetFrame(nodeOf(scene, rec), 10 << 16);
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
    case 1:
    case 0x25:
        break;
    }
}

// .text:0x00061F5C size:0x1B4 mapped:0x806A0FF0
void records_updateTrophyPanel(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), 1);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), 4);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), 0);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    }
}

// .text:0x00061D90 size:0x1CC mapped:0x806A0E24
void records_updateTrophyLabel(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        load_Icon(scene, rec->handle, 1, 0x5F, rec->unkA);
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), 1);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), 4);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), 0);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    }
}

// .text:0x00061B6C size:0x224 mapped:0x806A0C00
void records_updateTrophyWon(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        if (recordsTrophyWon[rec->unkA] == 1) {
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), 1);
            rec->state = 0x25;
        } else {
            nodeHide(nodeOf(scene, rec));
            rec->state = 0x25;
        }
        break;
    case 5:
        if (recordsTrophyWon[rec->unkA] == 1) {
            nodeSetPlayMode(nodeOf(scene, rec), 4);
            rec->state = 6;
        } else {
            rec->state = 7;
        }
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), 0);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    }
}

// .text:0x00061948 size:0x224 mapped:0x806A09DC
void records_updateTrophyNotWon(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        if (recordsTrophyWon[rec->unkA] == 1) {
            nodeHide(nodeOf(scene, rec));
            rec->state = 0x25;
        } else {
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), 1);
            rec->state = 0x25;
        }
        break;
    case 5:
        if (recordsTrophyWon[rec->unkA] == 1) {
            rec->state = 7;
        } else {
            nodeSetPlayMode(nodeOf(scene, rec), 4);
            rec->state = 6;
        }
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), 0);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    }
}

// .text:0x00061794 size:0x1B4 mapped:0x806A0828
void records_updateSuperstarGridPanel(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), 1);
        rec->state = 0x25;
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), 4);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetPlayMode(nodeOf(scene, rec), 0);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
        break;
    }
}

// .text:0x00061644 size:0x150 mapped:0x806A06D8
void records_updateSuperstarGridCell(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = REC_TIMER(rec);
        REC_TIMER(rec) = timer - 1;
        if (timer <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    }
    }
}

// .text:0x00061468 size:0x1DC mapped:0x806A04FC
void records_updateSuperstarGridPortrait(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        load_Icon(scene, rec->handle, 1, 0x43, rec->unk10);
        if ((s32)superstarFlagsPtr->starUnlocked[recordsCharacterToCharID[rec->unk10]] == 1) {
            nodeSetFrame(nodeOf(scene, rec), 0);
        } else {
            nodeSetFrame(nodeOf(scene, rec), 0x10000);
        }
        nodeShow(nodeOf(scene, rec));
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = REC_TIMER(rec);
        REC_TIMER(rec) = timer - 1;
        if (timer <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    }
    }
}

// .text:0x000612A8 size:0x1C0 mapped:0x806A033C
void records_updateSuperstarGridStar(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        if ((s32)superstarFlagsPtr->starUnlocked[recordsCharacterToCharID[rec->unk10]] == 1) {
            nodeShow(nodeOf(scene, rec));
            nodeSetPlayMode(nodeOf(scene, rec), 1);
        } else {
            nodeHide(nodeOf(scene, rec));
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = REC_TIMER(rec);
        REC_TIMER(rec) = timer - 1;
        if (timer <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    }
    }
}

// .text:0x00061104 size:0x1A4 mapped:0x806A0198
void records_updateSuperstarGridUnearnedMark(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        if ((s32)superstarFlagsPtr->starUnlocked[recordsCharacterToCharID[rec->unk10]] == 1) {
            nodeHide(nodeOf(scene, rec));
        } else {
            nodeShow(nodeOf(scene, rec));
        }
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0x28;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = REC_TIMER(rec);
        REC_TIMER(rec) = timer - 1;
        if (timer <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    }
    }
}

// .text:0x00060F7C size:0x188 mapped:0x806A0010
void fn_2_60F7C(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 2:
        nodeSetFrame(nodeOf(scene, rec), 0);
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), 1);
        rec->state = 0x25;
        break;
    case 5:
        REC_TIMER(rec) = 0xA;
        rec->state = 6;
        break;
    case 6: {
        s16 timer = REC_TIMER(rec);
        REC_TIMER(rec) = timer - 1;
        if (timer <= 0) {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    }
    }
}

#define ITEM_STATE(item) (*(s8 *)((u8 *)(item) + 0x28))
#define NUMBER_BLANK_FRAME 10

static inline void nodeSetElement(TextGraphicsObject *node, u16 element) {
    ((UIRecord *)node)->elementIndex = element;
}

// Makes the record visible from its first frame and leaves it in the shown state.
static inline void showRecord(TextScene *scene, TextHandleRec *rec) {
    nodeSetFrame(nodeOf(scene, rec), 0);
    nodeShow(nodeOf(scene, rec));
    nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
    rec->state = 0x25;
}

static inline void hideRecord(TextScene *scene, TextHandleRec *rec) {
    nodeHide(nodeOf(scene, rec));
    rec->state = 0x26;
}

static inline void startCountdown(TextHandleRec *rec) {
    REC_TIMER(rec) = 10;
    rec->state = 6;
}

static inline void tickCountdown(TextScene *scene, TextHandleRec *rec) {
    s16 remaining = REC_TIMER(rec);
    REC_TIMER(rec) = remaining - 1;
    if (remaining <= 0) {
        nodeHide(nodeOf(scene, rec));
    }
}

// Digit icons: part 1 is the ones digit. The "blanked" forms show NUMBER_BLANK_FRAME for the
// leading digits above the magnitude of `value`; the plain forms always draw every digit.
static inline void drawBlanked3(TextScene *scene, TextHandleRec *rec, s32 value, u32 element) {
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
    load_Icon(scene, rec->handle, 1, element, ones);
    load_Icon(scene, rec->handle, 2, element, tens);
    load_Icon(scene, rec->handle, 3, element, hundreds);
}

static inline void drawBlanked4(TextScene *scene, TextHandleRec *rec, s32 value, u32 element) {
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
    load_Icon(scene, rec->handle, 1, element, ones);
    load_Icon(scene, rec->handle, 2, element, tens);
    load_Icon(scene, rec->handle, 3, element, hundreds);
    load_Icon(scene, rec->handle, 4, element, thousands);
}

// .text:0x00060DF4 size:0x188 mapped:0x8069FE88
void records_updateGrandPrixPortraitFrame(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2:
        showRecord(scene, rec);
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x00060C78 size:0x17C mapped:0x8069FD0C
void records_updateGrandPrixPortrait(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetFrame(nodeOf(scene, rec), (u32)menuWork->grandPrixRecord.charID << 16);
        rec->state = 0x25;
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x00060AF0 size:0x188 mapped:0x8069FB84
void fn_2_60AF0(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2:
        showRecord(scene, rec);
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x00060968 size:0x188 mapped:0x8069F9FC
void fn_2_60968(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2:
        showRecord(scene, rec);
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x000607DC size:0x18C mapped:0x8069F870
void records_updateGrandPrixGrade(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2: {
        s16 value = fn_8006C268(menuWork->grandPrixScores);
        nodeSetFrame(nodeOf(scene, rec), fn_8006C100(value) << 16);
        nodeShow(nodeOf(scene, rec));
        rec->state = 0x25;
        break;
    }
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x0006051C size:0x2C0 mapped:0x8069F5B0
void records_updateGrandPrixTotalScore(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2: {
        drawBlanked4(scene, rec, (s16)fn_8006C268(menuWork->grandPrixScores), 0x74);
        showRecord(scene, rec);
        break;
    }
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x00060394 size:0x188 mapped:0x8069F428
void fn_2_60394(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2:
        showRecord(scene, rec);
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x0006020C size:0x188 mapped:0x8069F2A0
void records_updateGrandPrixPanel(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2:
        showRecord(scene, rec);
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x00060084 size:0x188 mapped:0x8069F118
void records_updateGrandPrixRow(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2:
        showRecord(scene, rec);
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x0005FDC4 size:0x2C0 mapped:0x8069EE58
void records_updateGrandPrixRowScore(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2: {
        s16 unitIndex = rec->unkA;
        s32 value;

        /* The original leaves value unset for any other unitIndex. */
        if (unitIndex >= 0 && unitIndex <= 5) {
            value = menuWork->grandPrixScores[unitIndex];
        } else if (unitIndex == 6) {
            value = menuWork->grandPrixScores[6];
        } else if (unitIndex == 7) {
            value = menuWork->grandPrixScores[7];
        }
        drawBlanked3(scene, rec, value, 0x74);
        showRecord(scene, rec);
        break;
    }
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x0005F458 size:0x96C mapped:0x8069E4EC
void records_updateGrandPrixMinigameResult(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2: {
        s16 unitIndex = rec->unkA;
        if (unitIndex >= 0 && unitIndex <= 5) {
            s32 value = menuWork->grandPrixRecord.minigameScores[unitIndex];
            switch (unitIndex) {
            case 0:
                nodeSetElement(nodeOf(scene, rec), 0x75);
                drawBlanked4(scene, rec, value, 6);
                break;
            case 1:
                if (value < 10) {
                    nodeSetElement(nodeOf(scene, rec), 0x79);
                } else if (value < 100) {
                    nodeSetElement(nodeOf(scene, rec), 0x78);
                } else if (value < 1000) {
                    nodeSetElement(nodeOf(scene, rec), 0x77);
                } else if (value < 10000) {
                    nodeSetElement(nodeOf(scene, rec), 0x76);
                }
                load_Icon(scene, rec->handle, 1, 6, value % 10);
                load_Icon(scene, rec->handle, 2, 6, (value / 10) % 10);
                load_Icon(scene, rec->handle, 3, 6, (value / 100) % 10);
                load_Icon(scene, rec->handle, 4, 6, (value / 1000) % 10);
                break;
            case 2:
                if (value < 10) {
                    nodeSetElement(nodeOf(scene, rec), 0x7D);
                } else if (value < 100) {
                    nodeSetElement(nodeOf(scene, rec), 0x7C);
                }
                load_Icon(scene, rec->handle, 1, 6, value % 10);
                load_Icon(scene, rec->handle, 2, 6, (value / 10) % 10);
                break;
            case 3:
                nodeSetElement(nodeOf(scene, rec), 0x7B);
                drawBlanked3(scene, rec, value, 6);
                break;
            case 4:
                nodeSetElement(nodeOf(scene, rec), 0x7A);
                drawBlanked4(scene, rec, value, 6);
                break;
            case 5:
                if (value < 10) {
                    nodeSetElement(nodeOf(scene, rec), 0x80);
                } else if (value < 100) {
                    nodeSetElement(nodeOf(scene, rec), 0x7F);
                } else if (value < 1000) {
                    nodeSetElement(nodeOf(scene, rec), 0x7E);
                }
                load_Icon(scene, rec->handle, 1, 6, value % 10);
                load_Icon(scene, rec->handle, 2, 6, (value / 10) % 10);
                load_Icon(scene, rec->handle, 3, 6, (value / 100) % 10);
                break;
            }
        }
        showRecord(scene, rec);
        break;
    }
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x0005F2A8 size:0x1B0 mapped:0x8069E33C
void records_updateGrandPrixPlace(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2:
        load_Icon(scene, rec->handle, 1, 0x71, menuWork->grandPrixRecord.place);
        showRecord(scene, rec);
        break;
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x0005F08C size:0x21C mapped:0x8069E120
void records_updateGrandPrixPoints(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2: {
        s32 value = menuWork->grandPrixRecord.points;
        load_Icon(scene, rec->handle, 1, 6, value % 10);
        load_Icon(scene, rec->handle, 2, 6, (value / 10) % 10);
        showRecord(scene, rec);
        break;
    }
    case 1:
    case 3:
    case 4:
    case 0x25:
        break;
    case 5:
        startCountdown(rec);
        break;
    case 6:
        tickCountdown(scene, rec);
        break;
    }
}

// .text:0x0005EEBC size:0x1D0 mapped:0x8069DF50
void records_updateGrandPrixWindow(TextScene *scene, TextHandleRec *rec) {
    s16 result = largeMenuTable_getRequestedState(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2:
        nodeSetFrame(nodeOf(scene, rec), 0);
        nodeShow(nodeOf(scene, rec));
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
        rec->state = 0x25;
        break;
    case 1:
    case 0x25:
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) >= 10) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
            rec->state = 7;
        }
        break;
    case 7:
        nodeHide(nodeOf(scene, rec));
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
    menuControlPtr[0x34] = 0;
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
#define WA(off)   (largeMenuTable[(off)])
#define WAH(off)  (*(s16 *)&largeMenuTable[(off)])
#define WCH(off)  (*(s16 *)&menuControlPtr[(off)])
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

    menuWork = (MenuWorkBuffer *)&menuWorkBuffer;
    challengeState = (u8 *)&g_Challenge;
    superstarFlagsPtr = (void *)superstarUnlocked;
    savedRecords = (SavedRecords *)lbl_803616CC;
    menuControlPtr = (u8 *)&g_MenuControl;
    largeMenuTable = (u8 *)&menuWorkBuffer;
    smallMenuTable = (u8 *)&menuWorkBuffer.small;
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
        WCH(0x32) = 0;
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
        WA(0x162992) = 0;
        menuNumber[0] = MENU_HEADER_RECORDS;
        insertSceneTask(initMenuHeaderScene, 0);
        d = insertSceneTask(records_updateUITask, 0);
        NODE_U16(d, 0x1C) = 0;
        NODE_U16(d, 0x1E) = 0;
        largeMenuTable_addEntries(recordsLayout, 0x2E0);
        WA(0x162604) = 1;
        WA(0x162605) = 1;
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
            WA(0x162992) = 1;
            smallMenuTable[0x32A86] = 1;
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
        menuControlPtr[0x34] = 0;
        menuControlVariables->currentState = 0;
        changeScreenVariables(MENU_SCREEN_MAIN_MENU);
        WCH(0x32) = 0;
        break;
    }
}

// .text:0x0005DC5C size:0x4A8 mapped:0x8069CCF0
void records_menuTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    switch (WCH(0x32)) {
    case 0:
        SET_MENU(MENU_HEADER_RECORDS);
        WCH(0x32) = 1;
        break;

    case 1:
        WA(0x16264A) = 1;
        WA(0x16264B) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 2;
        break;

    case 2:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 3;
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
            WCH(0x32) = 4;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            WCH(0x32) = 6;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    }

    case 4:
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 5;
        break;

    case 5:
        if (WAH(0x162600)-- == 0) {
            WA(0x16264C) = 1;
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
            WCH(0x32) = 0;
        }
        break;

    case 6:
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 7;
        break;

    case 7:
        if (WAH(0x162600)-- == 0) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            WCH(0x32) = 8;
        }
        break;

    case 8:
        if (lbl_8037169C[0x13] != 0) {
            WCH(0x32) = 9;
        }
        break;

    case 9:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        WCH(0x32) = 0;
        break;

    case 10: {
        DrawingSceneStruct *d = insertSceneTask(records_debugMenuTask, 2);
        NODE_U8(d, 0x28) = 0;
        item->state = 0;
        WCH(0x32) = 11;
        break;
    }

    case 11:
        if (item->state == 1) {
            WCH(0x32) = 3;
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

    switch (WCH(0x32)) {
    case 0:
        resetGameStadiumStateOnExit();
        menuWork->cameraUnbounded = 2;
        menuWork->_197702 = 0;
        d = insertSceneTask(fn_2_8DFB0, 2);
        NODE_U8(d, 0x28) = 0;
        NODE_U16(d, 0x16) = 0;
        item->state = 0;
        WCH(0x32) = 1;
        break;

    case 1:
        if (item->state == 1) {
            menuCamera_setPreset(1);
            menuCamera_setFollowSlot(-1);
            menuCamera_setEyeFollowsSlot(0);
            menuCamera_snapToPreset();
            WCH(0x32) = 2;
        }
        break;

    case 2:
        WCH(0x32) = 3;
        break;

    case 3:
        WCH(0x32) = 4;
        break;

    case 4:
        WA(0x16264D) = 1;
        SET_MENU(0x55);
        WAH(0x162600) = 0x10;
        WCH(0x32) = 8;
        break;

    case 5:
        menuWork->_197702 = 0;
        d = insertSceneTask(fn_2_8DFB0, 2);
        NODE_U8(d, 0x28) = 0;
        NODE_U16(d, 0x16) = 0;
        item->state = 0;
        WCH(0x32) = 6;
        break;

    case 6:
        if (item->state == 1) {
            menuCamera_setPreset(1);
            menuCamera_setFollowSlot(-1);
            menuCamera_setEyeFollowsSlot(0);
            menuCamera_snapToPreset();
            WCH(0x32) = 7;
        }
        break;

    case 7:
        WA(0x16264D) = 1;
        SET_MENU(0x55);
        WAH(0x162600) = 0x12;
        WCH(0x32) = 8;
        break;

    case 8:
        if (WAH(0x162600) == 0xE) {
            for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
                if (recordsTrophyWon[i] == 1) {
                    fn_2_903A8(i);
                    fn_2_92654(i, 0xD);
                }
            }
        }
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 9;
        }
        break;

    case 9:
        idx = menuWork->activePort;
        pad = g_PadInput[idx].trg;
        if (pad & INPUT_TRIGGER_L) {
            menuWork->page = 6;
            WCH(0x32) = 10;
            WA(0x162908) = 1;
            WA(0x162837) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_TRIGGER_R) {
            menuWork->page = 6;
            WCH(0x32) = 10;
            WA(0x16294E) = 1;
            WA(0x162837) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            WCH(0x32) = 12;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 10:
        for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
            fn_2_92654(i, 0);
        }
        WCH(0x32) = 11;
        break;

    case 11:
        restoreMenuHeapMarks();
        currentDrawingItem->func = records_superstarPageTask;
        WCH(0x32) = 1;
        break;

    case 12:
        WA(0x16264E) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 13;
        break;

    case 13:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 14;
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
                WCH(0x32) = 18;
            } else {
                WCH(0x32) = 15;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            WCH(0x32) = 20;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 15:
        WA(0x162837) = 1;
        WA(0x162838) = 1;
        for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
            fn_2_92654(i, 0);
        }
        WAH(0x162600) = 0x10;
        WCH(0x32) = 16;
        break;

    case 16:
        if (WAH(0x162600)-- == 0) {
            restoreMenuHeapMarks();
            WCH(0x32) = 17;
        }
        break;

    case 17:
        WA(0x1626D8) = 1;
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
        WCH(0x32) = 0;
        break;

    case 18:
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 19;
        break;

    case 19:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 9;
        }
        break;

    case 20:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
            fn_2_92654(i, 0);
        }
        WA(0x162836) = 1;
        WA(0x162837) = 1;
        WA(0x162838) = 1;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 21;
        break;

    case 21:
        if (WAH(0x162600)-- == 0) {
            restoreMenuHeapMarks();
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
        }
        break;

    case 22:
        d = insertSceneTask(records_trophyDebugMenuTask, 2);
        NODE_U8(d, 0x28) = 0;
        item->state = 0;
        WCH(0x32) = 23;
        break;

    case 23:
        if (item->state == 1) {
            WCH(0x32) = 9;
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

    switch (WCH(0x32)) {
    case 0:
        WA(0x162655) = 1;
        SET_MENU(0x56);
        WCH(0x32) = 2;
        break;

    case 1:
        WA(0x162655) = 1;
        SET_MENU(0x56);
        WCH(0x32) = 2;
        break;

    case 2:
        menuWork->_197702 = 0;
        WCH(0x32) = 3;
        break;

    case 3:
        idx = menuWork->activePort;
        pad = g_PadInput[idx].trg;
        if (pad & INPUT_TRIGGER_L) {
            menuWork->page = 0;
            WCH(0x32) = 5;
            WA(0x16283F) = 1;
            WA(0x162908) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_TRIGGER_R) {
            WA(0x16283F) = 1;
            menuWork->page = 0;
            WCH(0x32) = 5;
            WA(0x16294E) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            WCH(0x32) = 7;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 4:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 3;
        }
        break;

    case 5:
        WCH(0x32) = 6;
        break;

    case 6:
        currentDrawingItem->func = records_trophyPageTask;
        WCH(0x32) = 5;
        break;

    case 7:
        WA(0x16264E) = 1;
        WAH(0x162600) = 0x32;
        WCH(0x32) = 8;
        break;

    case 8:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 9;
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
                WCH(0x32) = 13;
            } else {
                WCH(0x32) = 10;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            WCH(0x32) = 15;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 10:
        WA(0x16283F) = 1;
        WA(0x162838) = 1;
        WAH(0x162600) = 0x32;
        WCH(0x32) = 11;
        break;

    case 11:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 12;
        }
        break;

    case 12:
        WA(0x1626D8) = 1;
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
        WCH(0x32) = 0;
        break;

    case 13:
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 14;
        break;

    case 14:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 3;
        }
        break;

    case 15:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        WA(0x16283F) = 1;
        WA(0x162836) = 1;
        WA(0x162838) = 1;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x32;
        WCH(0x32) = 16;
        break;

    case 16:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
        }
        break;
    }
}

// .text:0x0005C5B8 size:0x5A4 mapped:0x8069B64C
void records_toyFieldPageTask(void) {

    switch (WCH(0x32)) {
    case 0:
        WA(0x162650) = 1;
        SET_MENU(0x57);
        WCH(0x32) = 1;
        break;

    case 1:
        menuWork->listCursorRow = 0;
        WCH(0x32) = 2;
        break;

    case 2:
        if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            WCH(0x32) = 5;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 5:
        WA(0x16264E) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 6;
        break;

    case 6:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 7;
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
                WCH(0x32) = 11;
            } else {
                WCH(0x32) = 8;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            WCH(0x32) = 13;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 8:
        WA(0x16283A) = 1;
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 9;
        break;

    case 9:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 10;
        }
        break;

    case 10:
        WA(0x1626D8) = 1;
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
            WCH(0x32) = 11;
            break;
        case 3:
            menuWork->page = 3;
            currentDrawingItem->func = records_minigamePageTask;
            break;
        }
        WCH(0x32) = 0;
        break;

    case 11:
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 12;
        break;

    case 12:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 2;
        }
        break;

    case 13:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        WA(0x16283A) = 1;
        WA(0x162836) = 1;
        WA(0x162838) = 1;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 14;
        break;

    case 14:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
        }
        break;
    }
}

// .text:0x0005B7DC size:0xDDC mapped:0x8069A870
void records_grandPrixMedalPageTask(void) {
    E(u16, INPUT_BUTTON) pad;

    switch (WCH(0x32)) {
    case 0:
        menuWork->gridCharacter = 0;
        menuWork->gridColumn = 1;
        menuWork->gridRow = 0;
        WA(0x16264F) = TRUE;
        SET_MENU(0x58);
        WCH(0x32) = 1;
        break;
    case 1:
        WCH(0x32) = 2;
        break;
    case 2:
        updateRecordGridCursor();
        pad = RECORD_PAD.trg;
        if (pad & INPUT_TRIGGER_L) {
            menuWork->page = 3;
            WCH(0x32) = 3;
            WA(0x162908) = TRUE;
            WA(0x162839) = TRUE;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_TRIGGER_R) {
            menuWork->page = 3;
            WCH(0x32) = 3;
            WA(0x16294E) = TRUE;
            WA(0x162839) = TRUE;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_A) {
            if ((s32)savedRecords->grandPrixBest[menuWork->gridCharacter].points > 0) {
                WAH(0x162600) = 10;
                WA(0x162656) = TRUE;
                copySelectedRecord();
                WCH(0x32) = 13;
                sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
            } else {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            }
        } else if (pad & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            WCH(0x32) = 5;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 3:
        WCH(0x32) = 4;
        WAH(0x162600) = 0x24;
        break;
    case 4:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->func = records_minigamePageTask;
            WCH(0x32) = 0;
        }
        break;
    case 5:
        WA(0x16264E) = TRUE;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 6;
        break;
    case 6:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 7;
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
                WCH(0x32) = 11;
            } else {
                WCH(0x32) = 8;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            WCH(0x32) = 17;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 8:
        WA(0x162838) = TRUE;
        WA(0x162839) = TRUE;
        WAH(0x162600) = 0x24;
        WCH(0x32) = 9;
        break;
    case 9:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 10;
        break;
    case 10:
        WA(0x1626D8) = TRUE;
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
            WCH(0x32) = 11;
            break;
        }
        WCH(0x32) = 0;
        break;
    case 11:
        WA(0x162838) = TRUE;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 12;
        break;
    case 12:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 2;
        break;
    case 13:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 14;
        break;
    case 14:
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            WAH(0x162600) = 4;
            WA(0x162840) = TRUE;
            WCH(0x32) = 15;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            WAH(0x162600) = 4;
            WA(0x162840) = TRUE;
            WCH(0x32) = 15;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 15:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 2;
        break;
    case 16:
        break;
    case 17:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        WA(0x162839) = TRUE;
        WA(0x162836) = TRUE;
        WA(0x162838) = TRUE;
        WA(0x162834) = TRUE;
        WA(0x162835) = TRUE;
        WAH(0x162600) = 0x24;
        WCH(0x32) = 18;
        break;
    case 18:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
        }
        break;
    }
}

// .text:0x0005AFB0 size:0x82C mapped:0x8069A044
void records_minigamePageTask(void) {

    switch (WCH(0x32)) {
    case 0:
        WA(0x162651) = 1;
        SET_MENU(0x59);
        WAH(0x162600) = 0x10;
        menuWork->listCursorRow = 0;
        WA(0x162652) = 1;
        menuWork->listEntryCount = 7;
        WCH(0x32) = 1;
        break;

    case 1:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 2;
        }
        break;

    case 2:
        if (RECORD_PAD.rep & INPUT_BUTTON_LEFT) {
            menuWork->listCursorRow =
                (-1 + menuWork->listEntryCount + menuWork->listCursorRow) % menuWork->listEntryCount;
            WA(0x1627AF) = 1;
            WA(0x1627B0) = 1;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            WCH(0x32) = 3;
        } else if (RECORD_PAD.rep & INPUT_BUTTON_RIGHT) {
            menuWork->listCursorRow = (menuWork->listCursorRow + 1) % menuWork->listEntryCount;
            WA(0x1627AF) = 1;
            WA(0x1627B0) = 1;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            WCH(0x32) = 3;
        } else if (RECORD_PAD.trg & INPUT_TRIGGER_L) {
            menuWork->page = 4;
            WCH(0x32) = 5;
            WA(0x162908) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_TRIGGER_R) {
            menuWork->page = 4;
            WCH(0x32) = 5;
            WA(0x16294E) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            WCH(0x32) = 7;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 3:
        WCH(0x32) = 4;
        break;

    case 4:
        WCH(0x32) = 2;
        break;

    case 5:
        WA(0x16283B) = 1;
        WA(0x16283C) = 1;
        WCH(0x32) = 6;
        break;

    case 6:
        currentDrawingItem->func = records_grandPrixMedalPageTask;
        WCH(0x32) = 0;
        break;

    case 7:
        WA(0x16264E) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 8;
        break;

    case 8:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 9;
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
                WCH(0x32) = 13;
            } else {
                WCH(0x32) = 10;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            WCH(0x32) = 15;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 10:
        WA(0x16283B) = 1;
        WA(0x162838) = 1;
        WA(0x16283C) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 11;
        break;

    case 11:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 12;
        }
        break;

    case 12:
        WA(0x1626D8) = 1;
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
            WCH(0x32) = 13;
            break;
        }
        WCH(0x32) = 0;
        break;

    case 13:
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 14;
        break;

    case 14:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 2;
        }
        break;

    case 15:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        WA(0x16283B) = 1;
        WA(0x16283C) = 1;
        WA(0x162836) = 1;
        WA(0x162838) = 1;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 0x10;
        break;

    case 16:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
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
    WA(0x162604) = 1;
    WA(0x162605) = 1;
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
    if (WA(0x162992) != 0) {
        largeMenuTable_hideEntries(item);
        fn_8000F8F4(item);
        text_freeAllBlocks();
        removeSceneElements(item);
        removeCurrentDrawingItem();
        NODE_U16(item, 0x1C) = 0;
        NODE_U16(item, 0x1E) = 0;
        WA(0x162992) = 0;
    }
}

// .text:0x0005A224 size:0xC30 mapped:0x806992B8
void records_mvpPageTask(void) {
    RecordCharacterFlags *status = &lbl_80354768;
    DrawingSceneStruct *item = currentDrawingItem;
    DrawingSceneStruct *child;
    E(u16, INPUT_BUTTON) pad;

    switch (WCH(0x32)) {
    case 0:
        menuWork->cameraUnbounded = 2;
        WA(0x162653) = 1;
        SET_MENU(0x54);
        WCH(0x32) = 1;
        break;
    case 1:
        menuWork->gridCharacter = 0;
        menuWork->gridColumn = 1;
        menuWork->gridRow = 0;
        menuCamera_setPreset(recordsCharacterCameraPresets[menuWork->gridCharacter] + 2);
        menuCamera_setFollowSlot(-1);
        menuCamera_setEyeFollowsSlot(0);
        menuCamera_snapToPreset();
        WCH(0x32) = 2;
        break;
    case 2:
        updateRecordGridCursor();
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            if (status->wasMvp[recordsCharacterToCharID[menuWork->gridCharacter]] != 0) {
                WAH(0x162600) = 0x10;
                sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
                WCH(0x32) = 13;
            } else {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            }
        } else if (pad & INPUT_BUTTON_B) {
            menuWork->listFirstEntry = 0;
            WCH(0x32) = 5;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 5:
        WA(0x16264E) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 6;
        break;
    case 6:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 7;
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
                WCH(0x32) = 11;
            } else {
                WCH(0x32) = 8;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            WCH(0x32) = 22;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 8:
        WA(0x16283D) = 1;
        WA(0x162838) = 1;
        WAH(0x162600) = 0x24;
        WCH(0x32) = 9;
        break;
    case 9:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 10;
        break;
    case 10:
        WA(0x1626D8) = 1;
        switch (menuWork->listFirstEntry) {
        case 0:
            menuWork->page = 5;
            WCH(0x32) = 11;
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
        WCH(0x32) = 0;
        break;
    case 11:
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 12;
        break;
    case 12:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 2;
        break;
    case 13:
        WCH(0x32) = 14;
        break;
    case 14:
        menuWork->modelCount = 1;
        child = insertSceneTask(fn_2_8E6A4, 2);
        NODE_U8(child, 0x28) = 0;
        NODE_S16(child, 0x16) = menuWork->gridCharacter;
        item->state = 0;
        WCH(0x32) = 15;
        break;
    case 15:
        if (item->state == 1) WCH(0x32) = 16;
        break;
    case 16:
        WAH(0x162600) = 0x14;
        WA(0x162654) = 1;
        menuCamera_setPreset(recordsCharacterCameraPresets[menuWork->gridCharacter] + 2);
        WCH(0x32) = 17;
        break;
    case 17:
        if (WAH(0x162600) == 0x10) fn_2_72054(0, 0x11);
        if (WAH(0x162600)-- == 0) WCH(0x32) = 18;
        break;
    case 18:
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            WAH(0x162600) = 0x14;
            WA(0x16283E) = 1;
            fn_2_72054(0, 0x12);
            WCH(0x32) = 19;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            WAH(0x162600) = 0x14;
            WA(0x16283E) = 1;
            fn_2_72054(0, 0x12);
            WCH(0x32) = 19;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 19:
        if (WAH(0x162600)-- == 0) {
            restoreMenuHeapMarks();
            WCH(0x32) = 20;
        }
        break;
    case 20:
        WCH(0x32) = 21;
        break;
    case 21:
        restoreMenuHeapMarks();
        WCH(0x32) = 2;
        break;
    case 22:
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        WA(0x16283D) = 1;
        WA(0x162836) = 1;
        WA(0x162838) = 1;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x24;
        WCH(0x32) = 23;
        break;
    case 23:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
        }
        break;
    case 24:
        child = insertSceneTask(records_mvpDebugMenuTask, 2);
        NODE_U8(child, 0x28) = 0;
        item->state = 0;
        WCH(0x32) = 25;
        break;
    case 25:
        if (item->state == 1) WCH(0x32) = 18;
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
