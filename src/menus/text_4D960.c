#include "menus/text_4D960.h"
#include "game/challenge/challenge_state.h"
#include "Unknown/File_0x800b0a14.h"
#include "text/text.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/pad.h"
#include "musyx/musyx.h"
#include "menus/text_37F04.h"
#include "menus/rep_08E8.h"
#include "menus/menu_work.h"
#include "menus/text_50898.h"

typedef struct MenuScriptState {
    /* 0x000000 */ u8 _000000[0x195424];
    /* 0x195424 */ u32 memoryLow;
    /* 0x195428 */ u32 memoryHigh;
    /* 0x19542C */ u8 _19542C[0x196F1C - 0x19542C];
    /* 0x196F1C */ s32 *pc;
    /* 0x196F20 */ s32 savedOpcode;
    /* 0x196F24 */ s32 delay;
    /* 0x196F28 */ s32 waitCounter;
    /* 0x196F2C */ u8 _196F2C[0x196F30 - 0x196F2C];
    /* 0x196F30 */ s32 _196F30;
    /* 0x196F34 */ s32 _196F34;
    /* 0x196F38 */ s32 variables[0x20];
    /* 0x196FB8 */ s32 windowValues[2];
    /* 0x196FC0 */ s16 activeWindow;
    /* 0x196FC2 */ u8 _196FC2[0x196FCA - 0x196FC2];
    /* 0x196FCA */ s16 _196FCA[2];
    /* 0x196FCE */ u8 _196FCE[0x196FD2 - 0x196FCE];
    /* 0x196FD2 */ s16 _196FD2;
    /* 0x196FD4 */ s16 _196FD4;
    /* 0x196FD6 */ s16 scriptID;
    /* 0x196FD8 */ u8 _196FD8[0x196FE0 - 0x196FD8];
    /* 0x196FE0 */ s16 _196FE0;
    /* 0x196FE2 */ u8 _196FE2[0x196FE4 - 0x196FE2];
    /* 0x196FE4 */ s16 _196FE4;
    /* 0x196FE6 */ u8 _196FE6[0x196FE8 - 0x196FE6];
    /* 0x196FE8 */ s16 _196FE8[0xA8];
    /* 0x197138 */ u8 _197138[0x197294 - 0x197138];
    /* 0x197294 */ s16 glyphCounts[2];
    /* 0x197298 */ s16 _197298[2];
    /* 0x19729C */ s16 enableWindow[2];
    /* 0x1972A0 */ s16 textHandles[2];
    /* 0x1972A4 */ s16 _1972A4[2];
    /* 0x1972A8 */ u8 _1972A8[0x1972AA - 0x1972A8];
    /* 0x1972AA */ s16 _1972AA;
    /* 0x1972AC */ s16 _1972AC[2];
    /* 0x1972B0 */ s16 choice;
    /* 0x1972B2 */ s16 choosing;
    /* 0x1972B4 */ s16 _1972B4;
    /* 0x1972B6 */ u8 _1972B6;
    /* 0x1972B7 */ u8 _1972B7;
    /* 0x1972B8 */ u8 textBank;
    /* 0x1972B9 */ u8 windowVisible[2];
    /* 0x1972BB */ u8 _1972BB[0x1976DE - 0x1972BB];
    /* 0x1976DE */ s16 _1976DE;
    /* 0x1976E0 */ u8 _1976E0[0x1977A0 - 0x1976E0];
    /* 0x1977A0 */ s16 cancelScriptID;
    /* 0x1977A2 */ u8 _1977A2[0x19783F - 0x1977A2];
    /* 0x19783F */ u8 forceExit;
    /* 0x197840 */ u8 cancelled;
    /* 0x197841 */ u8 _197841;
    /* 0x197842 */ u8 canCancel;
    /* 0x197843 */ s8 _197843;
    /* 0x197844 */ u8 _197844[0x190000 + MENU_WORK_ACTIVE_PORT - 0x197844];
    /* 0x197863 */ s8 activePort;
} MenuScriptState;

extern MenuScriptState *lbl_2_bss_1A824C;
#define SCRIPT lbl_2_bss_1A824C

extern struct {
    /* 0x000000 */ u8 _000000[0x162658];
    /* 0x162658 */ u8 _162658;
    /* 0x162659 */ u8 _162659[0x162687 - 0x162659];
    /* 0x162687 */ u8 windowActive[2];
    /* 0x162689 */ u8 _162689;
    /* 0x16268A */ u8 _16268A[0x162842 - 0x16268A];
    /* 0x162842 */ u8 _162842;
    /* 0x162843 */ u8 _162843[0x162871 - 0x162843];
    /* 0x162871 */ u8 _162871;
    /* 0x162872 */ u8 _162872;
    /* 0x162873 */ u8 _162873;
} *lbl_2_bss_1A8234;

u16 lbl_2_bss_9A08[2][0x100];
u16 lbl_2_bss_9608[2][0x100];
u16 lbl_2_bss_9604[2];
u16 lbl_2_bss_9600[2];
s32 lbl_2_bss_5600[0x1000];
u8 lbl_2_bss_55E8[0x18];

extern void *lbl_2_data_1E99C[];
extern s16 lbl_2_data_38CC[];
extern u8 lbl_800EFBA4[];

void *memcpy(void *destination, const void *source, u32 size);
void *_OSAllocFromHeap(s32 alignment, s32 size);
void fn_800ACFB0(void *block);

extern u8 *lbl_2_bss_1A8248;
extern u8 lbl_2_data_12EA8[];
extern u8 lbl_2_data_1323C[];
extern u8 challengeCaptainCharIDs[];
extern u8 menuFontFileDescriptor[];
extern u8 ChallengeTexFiles[];
extern u8 stadiumPreviewsFileDescriptor[];
extern u8 menuBarsFileDescriptor[];
extern u32 memoryUsedOrStorage[];

void fn_8003BF54(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void fn_800AD054(s32 lo, s32 hi);
void fn_80035B50(s32 id);
s32 diskReadRelated(void *arg0, s32 arg1);
void removeGraphicsElementFromScene(void *node);
void addGraphicsElementToScene(void *node, const void *descriptors);
void fn_2_4C3EC(void);

static inline ChallengeTrackingStruct *getChallengeRecord(s32 index) {
    return &((ChallengeState *)lbl_2_bss_1A8248)->characters[index];
}

static inline void backupScoutFlags(void) {
    s32 i;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *record = getChallengeRecord(i);
        record->_7 = record->scoutFlagsAchieved;
    }
}

static inline void backupMissionRecords(void) {
    s32 i;
    s32 j;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *record = getChallengeRecord(i);
        for (j = 0; j < STAR_MISSIONS_PER_CHARACTER; j++) {
            record->saveFileMissionTracker[j].starMissionStatus = record->inGameMissionTracker[j].starMissionStatus;
            record->saveFileMissionTracker[j].shownOnPauseMenu = record->inGameMissionTracker[j].shownOnPauseMenu;
        }
    }
}

static inline void reloadMenuScript(void) {
    memcpy(lbl_2_bss_5600, lbl_2_data_1E99C[SCRIPT->scriptID], sizeof(lbl_2_bss_5600));
    SCRIPT->pc = lbl_2_bss_5600;
}

static inline void cancelMenuScript(void) {
    SCRIPT->cancelled = TRUE;
    SCRIPT->scriptID = SCRIPT->cancelScriptID;
    reloadMenuScript();
}

static inline void waitMenuScript(s32 waitOpcode) {
    SCRIPT->savedOpcode = SCRIPT->pc[0];
    SCRIPT->pc[0] = waitOpcode;
}

static inline void activateScriptScene(void) {
    lbl_2_bss_1A8234->_162842 = TRUE;
    lbl_2_bss_1A8234->_162871 = TRUE;
    lbl_2_bss_1A8234->_162872 = TRUE;
}

static inline void openScriptWindow(s32 window, s32 value, s32 waitOpcode) {
    SCRIPT->windowValues[window] = value;
    if (window == 0) {
        lbl_2_bss_1A8234->windowActive[0] = TRUE;
    } else {
        lbl_2_bss_1A8234->windowActive[1] = TRUE;
    }
    SCRIPT->_197298[window] = 0;
    SCRIPT->activeWindow = window;
    waitMenuScript(waitOpcode);
}

// .text:0x000512B8 size:0x8
u32 fn_2_512B8(void) {
    return 0;
}

// .text:0x000512B4 size:0x4
void fn_2_512B4(void) {
}

// .text:0x00051190 size:0x124
void fn_2_51190(u32 arg0, u32 arg1) {
    s32 i;

    SCRIPT->_196FE0 = 1;
    SCRIPT->_196FE4 = 1;
    for (i = 0; i < 0xA8; i++) {
        SCRIPT->_196FE8[i] = 0;
    }
    SCRIPT->windowValues[0] = arg0;
    SCRIPT->_196F30 = arg1;
    SCRIPT->_196FCA[0] = 0;
    SCRIPT->_197298[0] = 0;
    SCRIPT->enableWindow[0] = 0;
}

// .text:0x0005118C size:0x4
void fn_2_5118C(void) {
}

// .text:0x000510A8 size:0xE4
void fn_2_510A8(void) {
    s32 i;

    lbl_2_bss_9604[1] = 0;
    lbl_2_bss_9604[0] = 0;
    SCRIPT->_196FCA[1] = 1;
    SCRIPT->_196FCA[0] = 1;
    for (i = 0; i < 0x100; i++) {
        lbl_2_bss_9A08[0][i] = 0;
        lbl_2_bss_9A08[1][i] = 0;
    }
}

// .text:0x00050FC8 size:0xE0
void fn_2_50FC8(s32 idx) {
    s32 i;

    lbl_2_bss_9604[idx] = 0;
    SCRIPT->_196FCA[idx] = 1;
    for (i = 0; i < 0x100; i++) {
        lbl_2_bss_9A08[idx][i] = 0;
    }
}

// .text:0x00050F20 size:0xA8
void fn_2_50F20(s32 idx, s32 sel, u16 *p) {
    u16 **table = screenTextArray.textBanks[SCRIPT->textBank]->strings;
    u16 c;

    if (lbl_2_bss_9604[idx] != 0) {
        lbl_2_bss_9604[idx]--;
    }
    p = sel == -1 ? p : table[sel];
    do {
        c = *p++;
        lbl_2_bss_9A08[idx][lbl_2_bss_9604[idx]] = c;
        lbl_2_bss_9604[idx]++;
        if (lbl_2_bss_9604[idx] == 0x100) {
            return;
        }
    } while (!(c & 0x4000) || (c & 0x3FFF));
}

// .text:0x00050E5C size:0xC4
void fn_2_50E5C(s32 idx) {
    s32 i;

    lbl_2_bss_9600[idx] = 0;
    for (i = 0; i < 0x100; i++) {
        lbl_2_bss_9608[idx][i] = 0;
    }
}

// .text:0x00050DB4 size:0xA8
void fn_2_50DB4(s32 idx, s32 sel, u16 *p) {
    u16 **table = screenTextArray.textBanks[SCRIPT->textBank]->strings;
    u16 *src;
    u16 c;

    if (lbl_2_bss_9600[idx] != 0) {
        lbl_2_bss_9600[idx]--;
    }
    src = sel == -1 ? p : table[sel];
    do {
        c = *src++;
        lbl_2_bss_9608[idx][lbl_2_bss_9600[idx]] = c;
        lbl_2_bss_9600[idx]++;
        if (lbl_2_bss_9600[idx] == 0x100) {
            return;
        }
    } while (!(c & 0x4000) || (c & 0x3FFF));
}

// .text:0x00050D40 size:0x74
void fn_2_50D40(s32 idx) {
    u16 *src;
    u16 c;

    if (lbl_2_bss_9604[idx] != 0) {
        lbl_2_bss_9604[idx]--;
    }
    src = lbl_2_bss_9608[idx];
    do {
        c = *src++;
        lbl_2_bss_9A08[idx][lbl_2_bss_9604[idx]] = c;
        lbl_2_bss_9604[idx]++;
        if (lbl_2_bss_9604[idx] == 0x100) {
            return;
        }
    } while (!(c & 0x4000) || (c & 0x3FFF));
}

// .text:0x00050CC0 size:0x80
void fn_2_50CC0(s16 arg0) {
    DrawingSceneStruct *task;

    SCRIPT->scriptID = arg0;
    SCRIPT->_196FCA[1] = 0;
    SCRIPT->_196FCA[0] = 0;
    SCRIPT->enableWindow[1] = 0;
    SCRIPT->enableWindow[0] = 0;
    task = insertSceneTask(fn_2_509A4, 4);
    *(s8 *)&task->unk_28 = 0;
}

// .text:0x00050BF4 size:0xCC
void fn_2_50BF4(s16 arg0) {
    SCRIPT->_196FD4 = 0;
    SCRIPT->_196FD2 = 0;
    SCRIPT->scriptID = arg0;
    SCRIPT->_196FCA[1] = 0;
    SCRIPT->_196FCA[0] = 0;
    SCRIPT->enableWindow[1] = 0;
    SCRIPT->enableWindow[0] = 0;
    reloadMenuScript();
    fn_2_4EB9C();
}

// .text:0x00050B0C size:0xE8
void fn_2_50B0C(s16 arg0, s16 arg1) {
    SCRIPT->_196FD4 = 0;
    SCRIPT->_196FD2 = 0;
    SCRIPT->scriptID = arg0;
    SCRIPT->_196F30 = SCRIPT->_196F34 = arg1;
    SCRIPT->_196FCA[1] = 0;
    SCRIPT->_196FCA[0] = 0;
    SCRIPT->enableWindow[1] = 0;
    SCRIPT->enableWindow[0] = 0;
    reloadMenuScript();
    fn_2_4EB9C();
}

// .text:0x000509A4 size:0x168
void fn_2_509A4(void) {
    DrawingSceneStruct *task = currentDrawingItem;
    s16 result;

    switch (*(s8 *)&task->unk_28) {
    case 0:
        SCRIPT->_196FD4 = 0;
        SCRIPT->_196FD2 = 0;
        reloadMenuScript();
        (*(s8 *)&task->unk_28)++;
    case 1:
        result = fn_2_4EB9C();
        if (result != 0) {
            switch (result) {
            case 1:
                currentDrawingItem->currentDrawingItem->state = 1;
                removeCurrentDrawingItem();
                break;
            default:
                currentDrawingItem->currentDrawingItem->state = 1;
                removeCurrentDrawingItem();
                break;
            }
            *(s8 *)&task->unk_28 = 0;
        }
        break;
    case 2:
        break;
    }
    if (SCRIPT->forceExit == 1) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        *(s8 *)&task->unk_28 = 0;
    }
}

// .text:0x00050898 size:0x10C
void fn_2_50898(u32 arg0) {
    s32 i;

    SCRIPT->windowValues[0] = arg0;
    SCRIPT->_196FE0 = 1;
    SCRIPT->_196FE4 = 1;
    for (i = 0; i < 0xA8; i++) {
        SCRIPT->_196FE8[i] = 0;
    }
    SCRIPT->_196FD2 = 1;
    SCRIPT->_196F30 = 1;
    SCRIPT->_197298[0] = 0;
}

// .text:0x0004EB9C size:0x1CFC mapped:0x8068DC30
s16 fn_2_4EB9C(void) {
    DrawingSceneStruct *task = currentDrawingItem;
    DrawingSceneStruct *child;
    s32 textHandles[2];
    s32 idx;
    s32 val;
    s32 key;
    BOOL confirmed;
    s32 flags;
    u16 *text;

    if (SCRIPT->delay != 0) {
        SCRIPT->delay--;
        return 0;
    }
    textHandles[0] = SCRIPT->textHandles[0];
    textHandles[1] = SCRIPT->textHandles[1];
    for (;;) {
        switch (SCRIPT->pc[0]) {
        case 0x0:
            SCRIPT->choice = 0;
            SCRIPT->_197298[1] = 0;
            SCRIPT->_197298[0] = 0;
            SCRIPT->cancelScriptID = 0;
            SCRIPT->cancelled = FALSE;
            SCRIPT->pc++;
            continue;
        case 0x1:
            SCRIPT->cancelled = FALSE;
            return 1;
        case 0xB:
            openScriptWindow(SCRIPT->pc[1], SCRIPT->pc[2], 0xD);
            break;
        case 0x25:
            openScriptWindow(SCRIPT->pc[1], SCRIPT->pc[2], 0x26);
            break;
        case 0x8:
            SCRIPT->windowValues[0] = SCRIPT->pc[1];
            lbl_2_bss_1A8234->windowActive[0] = 1;
            SCRIPT->_197298[0] = 0;
            SCRIPT->pc += 2;
            continue;
        case 0x1C:
            idx = 0;
            SCRIPT->windowValues[idx] = SCRIPT->pc[1];
            if (idx == 0) {
                lbl_2_bss_1A8234->windowActive[0] = TRUE;
            } else {
                lbl_2_bss_1A8234->windowActive[1] = TRUE;
            }
            SCRIPT->_197298[idx] = 0;
            SCRIPT->activeWindow = idx;
            waitMenuScript(0x1D);
            break;
        case 0xD:
            if (screenTextArray.blocks[textHandles[SCRIPT->activeWindow]].unk34 == 1) {
                SCRIPT->pc[0] = 0xC;
            } else if ((g_PadInput[SCRIPT->activePort].trg & PAD_BUTTON_START) && SCRIPT->canCancel == 1) {
                cancelMenuScript();
            }
            break;
        case 0x26:
            if (screenTextArray.blocks[textHandles[SCRIPT->activeWindow]].unk34 == 1) {
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
                SCRIPT->pc += 3;
            } else if ((g_PadInput[SCRIPT->activePort].trg & PAD_BUTTON_START) && SCRIPT->canCancel == 1) {
                cancelMenuScript();
            }
            break;
        case 0x1D:
            if (screenTextArray.blocks[textHandles[SCRIPT->activeWindow]].unk34 == 1) {
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
                SCRIPT->pc += 2;
            } else if ((g_PadInput[SCRIPT->activePort].trg & PAD_BUTTON_START) && SCRIPT->canCancel == 1) {
                cancelMenuScript();
            }
            break;
        case 0xC:
            idx = SCRIPT->activeWindow;
            SCRIPT->_197298[idx] = 1;
            if (g_PadInput[SCRIPT->activePort].trg & PAD_BUTTON_A) {
                SCRIPT->_196FCA[1] = 0;
                SCRIPT->_196FCA[0] = 0;
                SCRIPT->_197298[idx] = 0;
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
                SCRIPT->pc += 3;
            } else if ((g_PadInput[SCRIPT->activePort].trg & PAD_BUTTON_START) && SCRIPT->canCancel == 1) {
                cancelMenuScript();
            }
            break;
        case 0x14:
            SCRIPT->choosing = TRUE;
            confirmed = FALSE;
            if (g_PadInput[SCRIPT->activePort].rep & PAD_BUTTON_UP) {
                SCRIPT->choice = (SCRIPT->choice + 1) % 2;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            } else if (g_PadInput[SCRIPT->activePort].rep & PAD_BUTTON_DOWN) {
                SCRIPT->choice = (SCRIPT->choice + 1) % 2;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
            if (g_PadInput[SCRIPT->activePort].trg & PAD_BUTTON_A) {
                sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                confirmed = TRUE;
            } else if (g_PadInput[SCRIPT->activePort].trg & PAD_BUTTON_B) {
                if (SCRIPT->choice == 0) {
                    SCRIPT->choice = 1;
                } else {
                    confirmed = TRUE;
                }
                sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            }
            if (confirmed) {
                SCRIPT->_196FCA[1] = 0;
                SCRIPT->_196FCA[0] = 0;
                SCRIPT->choosing = FALSE;
                SCRIPT->pc++;
            }
            break;
        case 0x19:
            SCRIPT->choosing = TRUE;
            confirmed = FALSE;
            if (g_PadInput[SCRIPT->activePort].rep & PAD_BUTTON_UP) {
                SCRIPT->choice = (SCRIPT->choice + 2) % 3;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            } else if (g_PadInput[SCRIPT->activePort].rep & PAD_BUTTON_DOWN) {
                SCRIPT->choice = (SCRIPT->choice + 1) % 3;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
            if (g_PadInput[SCRIPT->activePort].trg & PAD_BUTTON_A) {
                sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                confirmed = TRUE;
            } else if (g_PadInput[SCRIPT->activePort].trg & PAD_BUTTON_B) {
                if (SCRIPT->choice == 0 || SCRIPT->choice == 1) {
                    SCRIPT->choice = 2;
                } else {
                    confirmed = TRUE;
                }
                sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            }
            if (confirmed) {
                SCRIPT->_196FCA[1] = 0;
                SCRIPT->_196FCA[0] = 0;
                SCRIPT->choosing = FALSE;
                SCRIPT->pc++;
            }
            break;
        case 0x2:
            SCRIPT->delay = SCRIPT->pc[1];
            SCRIPT->pc += 2;
            break;
        case 0x15:
            if (SCRIPT->waitCounter-- == 0) {
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
            }
            break;
        case 0x16:
            if (task->state == 1) {
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
            }
            break;
        case 0x20:
            fn_2_510A8();
            SCRIPT->pc++;
            continue;
        case 0x3:
            val = SCRIPT->pc[1];
            fn_2_50FC8(val);
            SCRIPT->pc += 2;
            continue;
        case 0x4:
            fn_2_50F20(SCRIPT->pc[1], SCRIPT->pc[2], NULL);
            SCRIPT->pc += 3;
            continue;
        case 0x5:
            SCRIPT->_196F30 = 1;
            SCRIPT->pc++;
            continue;
        case 0x6:
            idx = SCRIPT->pc[1];
            fn_2_50F20(idx, SCRIPT->pc[2] + SCRIPT->variables[SCRIPT->pc[3]], NULL);
            SCRIPT->pc += 4;
            continue;
        case 0x7:
            fn_2_50F20(SCRIPT->pc[1], SCRIPT->pc[2] + SCRIPT->pc[3], NULL);
            SCRIPT->pc += 4;
            continue;
        case 0x9:
            SCRIPT->pc += 4;
            continue;
        case 0xE:
            child = insertSceneTask(fn_2_38A40, 2);
            *(s8 *)&child->unk_28 = 0;
            SCRIPT->enableWindow[0] = SCRIPT->pc[1];
            SCRIPT->enableWindow[1] = SCRIPT->pc[2];
            SCRIPT->_1972AA = SCRIPT->pc[3];
            task->state = 0;
            waitMenuScript(0xF);
            continue;
        case 0xF:
            if (task->state == 1) {
                if (SCRIPT->enableWindow[0] == 1) {
                    SCRIPT->windowVisible[0] = TRUE;
                }
                if (SCRIPT->enableWindow[1] == 1) {
                    SCRIPT->windowVisible[1] = TRUE;
                }
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
                SCRIPT->pc += 4;
            }
            break;
        case 0x1A:
            child = insertSceneTask(fn_2_38824, 2);
            *(s8 *)&child->unk_28 = 0;
            ((s16 *)&child->unk_18)[1] = 0;
            ((s16 *)&child->unk_18)[0] = 0;
            if (SCRIPT->pc[1] == 0) {
                SCRIPT->_1972A4[0] = 1;
                SCRIPT->_1972AC[0] = SCRIPT->pc[2];
                ((s16 *)&child->unk_18)[0] = 1;
            } else if (SCRIPT->pc[1] == 1) {
                SCRIPT->_1972A4[1] = 1;
                SCRIPT->_1972AC[1] = SCRIPT->pc[2];
                ((s16 *)&child->unk_18)[1] = 1;
            }
            task->state = 0;
            waitMenuScript(0x1B);
            continue;
        case 0x1B:
            if (task->state == 1) {
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
                SCRIPT->pc += 3;
            }
            break;
        case 0x10:
            if (SCRIPT->enableWindow[0] == 1) {
                SCRIPT->windowVisible[0] = FALSE;
            }
            if (SCRIPT->enableWindow[1] == 1) {
                SCRIPT->windowVisible[1] = FALSE;
            }
            activateScriptScene();
            child = insertSceneTask(fn_2_38538, 2);
            *(s8 *)&child->unk_28 = 0;
            task->state = 0;
            waitMenuScript(0x11);
            continue;
        case 0x11:
            if (task->state == 1) {
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
                SCRIPT->pc++;
            }
            break;
        case 0x12:
            lbl_2_bss_1A8234->_162658 = 1;
            SCRIPT->pc++;
            continue;
        case 0x13:
            lbl_2_bss_1A8234->_162842 = 1;
            SCRIPT->pc++;
            continue;
        case 0x2F:
            lbl_2_bss_1A8234->_162689 = 1;
            SCRIPT->pc++;
            continue;
        case 0x30:
            lbl_2_bss_1A8234->_162873 = 1;
            SCRIPT->pc++;
            continue;
        case 0x17:
            reloadMenuScript();
            break;
        case 0x18:
            SCRIPT->scriptID = SCRIPT->pc[1];
            reloadMenuScript();
            break;
        case 0x1E:
            if (SCRIPT->choice == 0) {
                SCRIPT->scriptID = SCRIPT->pc[1];
                reloadMenuScript();
            } else {
                SCRIPT->pc += 2;
            }
            break;
        case 0x21:
            idx = SCRIPT->pc[1];
            key = SCRIPT->pc[2];
            flags = SCRIPT->pc[3];
            fn_2_50E5C(idx);
            val = SCRIPT->variables[key];
            text = _OSAllocFromHeap(0x10, 0xC);
            fn_2_4917C(text, val, flags, 4, 1);
            fn_2_50DB4(idx, -1, text);
            fn_2_50D40(idx);
            if (text != NULL) {
                fn_800ACFB0(text);
            }
            SCRIPT->pc += 4;
            continue;
        case 0x22:
            SCRIPT->_1972B4 = SCRIPT->pc[1];
            SCRIPT->_1972B6 = lbl_2_data_38CC[SCRIPT->_1972B4];
            SCRIPT->_1972B7 = 0;
            child = insertSceneTask(fn_2_39408, 2);
            *(s8 *)&child->unk_28 = 0;
            task->state = 0;
            SCRIPT->pc += 2;
            continue;
        case 0x23:
            if (task->state != 0) {
                SCRIPT->pc++;
            }
            break;
        case 0x24:
            if (task->state == 1) {
                SCRIPT->scriptID = SCRIPT->pc[1];
                reloadMenuScript();
            } else if (task->state == 2 || task->state == 3) {
                SCRIPT->scriptID = SCRIPT->pc[2];
                reloadMenuScript();
            }
            break;
        case 0x27:
            if (SCRIPT->choice == 0) {
                SCRIPT->scriptID = SCRIPT->pc[1];
                reloadMenuScript();
            } else {
                SCRIPT->scriptID = SCRIPT->pc[2];
                reloadMenuScript();
            }
            break;
        case 0x1F:
            if (SCRIPT->choice == 0) {
                SCRIPT->scriptID = SCRIPT->pc[1];
                reloadMenuScript();
            } else if (SCRIPT->choice == 1) {
                SCRIPT->scriptID = SCRIPT->pc[2];
                reloadMenuScript();
            } else {
                SCRIPT->scriptID = SCRIPT->pc[3];
                reloadMenuScript();
            }
            break;
        case 0x28:
            val = SCRIPT->pc[1];
            child = insertSceneTask(fn_2_382A0, 2);
            *(s8 *)&child->unk_28 = 0;
            *(s16 *)((u8 *)child + 0x16) = val;
            task->state = 0;
            activateScriptScene();
            waitMenuScript(0x29);
            continue;
        case 0x29:
            if (task->state == 1) {
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
                SCRIPT->pc += 2;
            }
            break;
        case 0x32:
            child = insertSceneTask(fn_2_382A0, 2);
            *(s8 *)&child->unk_28 = 0;
            *(s16 *)((u8 *)child + 0x16) = 2;
            task->state = 0;
            activateScriptScene();
            waitMenuScript(0x33);
            continue;
        case 0x33:
            if (task->state == 1) {
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
                SCRIPT->pc++;
            }
            break;
        case 0x2A:
            child = insertSceneTask(fn_2_381A8, 2);
            *(s8 *)&child->unk_28 = 0;
            *(s16 *)((u8 *)child + 0x16) = 0;
            task->state = 0;
            activateScriptScene();
            waitMenuScript(0x2B);
            continue;
        case 0x2B:
            if (task->state == 1) {
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
                SCRIPT->pc++;
            }
            break;
        case 0x2C:
            SCRIPT->_1972AA = SCRIPT->pc[1];
            child = insertSceneTask(fn_2_380B0, 2);
            *(s8 *)&child->unk_28 = 0;
            *(s16 *)((u8 *)child + 0x16) = 0;
            task->state = 0;
            activateScriptScene();
            waitMenuScript(0x2D);
            continue;
        case 0x2D:
            if (task->state == 1) {
                SCRIPT->pc[0] = SCRIPT->savedOpcode;
                SCRIPT->pc += 2;
            }
            break;
        case 0x2E:
            SCRIPT->_1976DE = 1;
            SCRIPT->pc++;
            continue;
        case 0x34:
            SCRIPT->canCancel = SCRIPT->pc[1];
            if (SCRIPT->canCancel == 1) {
                SCRIPT->cancelScriptID = SCRIPT->pc[2];
            }
            SCRIPT->pc += 3;
            continue;
        case 0x35:
            SCRIPT->_197298[0] = 1;
            SCRIPT->pc++;
            continue;
        case 0x36:
            SCRIPT->_197298[0] = 0;
            SCRIPT->pc++;
            continue;
        case 0x37:
            SCRIPT->_197298[1] = 1;
            SCRIPT->pc++;
            continue;
        case 0x38:
            SCRIPT->_197298[1] = 1;
            SCRIPT->pc++;
            continue;
        case 0x39:
            SCRIPT->_197298[0] = 0;
            SCRIPT->_197298[1] = 0;
            SCRIPT->pc++;
            continue;
        }
        return 0;
    }
}

// .text:0x0004EB64 size:0x38 mapped:0x8068DBF8
BOOL fn_2_4EB64(void) {
    return diskReadRelated(lbl_2_data_1323C, 0x8) != 0;
}

// .text:0x0004EB2C size:0x38 mapped:0x8068DBC0
BOOL fn_2_4EB2C(void) {
    return diskReadRelated(menuBarsFileDescriptor, 0x15) != 0;
}

// .text:0x0004EAF4 size:0x38 mapped:0x8068DB88
BOOL fn_2_4EAF4(void) {
    return diskReadRelated(stadiumPreviewsFileDescriptor, 0xC) != 0;
}

// .text:0x0004EABC size:0x38 mapped:0x8068DB50
BOOL fn_2_4EABC(void) {
    return diskReadRelated(ChallengeTexFiles, 0x17) != 0;
}

// .text:0x0004E9A8 size:0x114 mapped:0x8068DA3C
BOOL fn_2_4E9A8(void) {
    u8 *base = lbl_2_data_12EA8;

    switch (((ChallengeState *)lbl_2_bss_1A8248)->captain) {
        case CHALLENGE_CAPTAIN_MARIO:
            if (diskReadRelated(base + 0x3D4, 0x18) == 0) {
                return FALSE;
            }
            break;
        case CHALLENGE_CAPTAIN_PEACH:
            if (diskReadRelated(base + 0x3E4, 0x18) == 0) {
                return FALSE;
            }
            break;
        case CHALLENGE_CAPTAIN_WARIO:
            if (diskReadRelated(base + 0x3F4, 0x18) == 0) {
                return FALSE;
            }
            break;
        case CHALLENGE_CAPTAIN_DK:
            if (diskReadRelated(base + 0x404, 0x18) == 0) {
                return FALSE;
            }
            break;
        case CHALLENGE_CAPTAIN_YOSHI:
            if (diskReadRelated(base + 0x414, 0x18) == 0) {
                return FALSE;
            }
            break;
        case CHALLENGE_CAPTAIN_BOWSER:
            if (diskReadRelated(base + 0x424, 0x18) == 0) {
                return FALSE;
            }
            break;
        default:
            break;
    }
    return TRUE;
}

// .text:0x0004E970 size:0x38 mapped:0x8068DA04
BOOL fn_2_4E970(void) {
    return diskReadRelated(menuFontFileDescriptor, 0x17) != 0;
}

// .text:0x0004E94C size:0x24 mapped:0x8068D9E0
void fn_2_4E94C(void) {
    fn_80035B50(0x8);
}

// .text:0x0004E928 size:0x24 mapped:0x8068D9BC
void fn_2_4E928(void) {
    fn_80035B50(0x15);
}

// .text:0x0004E904 size:0x24 mapped:0x8068D998
void fn_2_4E904(void) {
    fn_80035B50(0xC);
}

// .text:0x0004E8E0 size:0x24 mapped:0x8068D974
void fn_2_4E8E0(void) {
    fn_80035B50(0x17);
}

// .text:0x0004E8BC size:0x24 mapped:0x8068D950
void fn_2_4E8BC(void) {
    fn_80035B50(0x18);
}

// .text:0x0004E898 size:0x24 mapped:0x8068D92C
void fn_2_4E898(void) {
    fn_80035B50(0x17);
}

// .text:0x0004E878 size:0x20 mapped:0x8068D90C
void fn_2_4E878(void *node, const void *descriptors) {
    addGraphicsElementToScene(node, descriptors);
}

// .text:0x0004E858 size:0x20 mapped:0x8068D8EC
void fn_2_4E858(void *node) {
    removeGraphicsElementFromScene(node);
}

// .text:0x0004E824 size:0x34 mapped:0x8068D8B8
void fn_2_4E824(void) {
    SCRIPT->memoryLow = memoryUsedOrStorage[1];
    SCRIPT->memoryHigh = memoryUsedOrStorage[2];
}

// .text:0x0004E7EC size:0x38 mapped:0x8068D880
void fn_2_4E7EC(void) {
    fn_800AD054(SCRIPT->memoryLow, SCRIPT->memoryHigh);
}

// .text:0x0004E7A4 size:0x48 mapped:0x8068D838
void fn_2_4E7A4(void) {
    fn_8003BF54(0, 0, 0, 1, 1, 4, 1, 3, 0);
}

// .text:0x0004E1C0 size:0x5E4 mapped:0x8068D254
void fn_2_4E1C0(void) {
    if (((ChallengeState *)lbl_2_bss_1A8248)->_44EF == 0) {
        SCRIPT->_197843 = -1;
        ((ChallengeState *)lbl_2_bss_1A8248)->opponentCaptain =
            lbl_2_bss_1A8248[((ChallengeState *)lbl_2_bss_1A8248)->_16C2 * 10 + 0x40F3];
        ((ChallengeState *)lbl_2_bss_1A8248)->opponentCaptainCharID =
            challengeCaptainCharIDs[((ChallengeState *)lbl_2_bss_1A8248)->opponentCaptain];
        fn_2_4C3EC();
        lbl_2_bss_1A8248[0x444A] = 0;
        backupScoutFlags();
        backupMissionRecords();
    } else {
        SCRIPT->_197843 = -1;
        ((ChallengeState *)lbl_2_bss_1A8248)->opponentCaptain = CHALLENGE_CAPTAIN_MARIO;
        ((ChallengeState *)lbl_2_bss_1A8248)->opponentCaptainCharID = CHAR_ID_MARIO;
        fn_2_4C3EC();
        lbl_2_bss_1A8248[0x444A] = 0;
        backupScoutFlags();
        backupMissionRecords();
    }
}

// .text:0x0004DEE8 size:0x2D8 mapped:0x8068CF7C
void fn_2_4DEE8(void) {
    SCRIPT->_197843 = -1;
    ((ChallengeState *)lbl_2_bss_1A8248)->opponentCaptain = CHALLENGE_CAPTAIN_PEACH;
    ((ChallengeState *)lbl_2_bss_1A8248)->opponentCaptainCharID = CHAR_ID_BOWSERJR;
    lbl_2_bss_1A8248[0x444A] = 0;
    backupScoutFlags();
    backupMissionRecords();
}

// .text:0x0004DC24 size:0x2C4 mapped:0x8068CCB8
void fn_2_4DC24(void) {
    SCRIPT->_197843 = -1;
    ((ChallengeState *)lbl_2_bss_1A8248)->opponentCaptain = CHALLENGE_CAPTAIN_PEACH;
    backupScoutFlags();
    backupMissionRecords();
}

// .text:0x0004D960 size:0x2C4 mapped:0x8068C9F4
void fn_2_4D960(void) {
    SCRIPT->_197843 = -1;
    ((ChallengeState *)lbl_2_bss_1A8248)->opponentCaptain = CHALLENGE_CAPTAIN_PEACH;
    backupScoutFlags();
    backupMissionRecords();
}
