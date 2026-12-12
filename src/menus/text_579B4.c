#include "menus/text_579B4.h"
#include "text/text.h"
#include "Unknown/File_0x80034e20.h"
#define SQRT2_LINKAGE static
#include "game/UnknownHomes_Game.h"
#include "Unknown/File_0x800b0a14.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "menus/records_work.h"
#include "menus/text_5E84C.h"
#include "static/UnknownHomes_Static.h"

// Local prototypes for symbols owned by other units.
s16 fn_2_53BC8(void *arg0);
void fn_2_1FF10(s32 arg0);
void fn_2_1FFC4(s32 arg0);
void fn_80036134(void *scene, s32 a, s32 b, s32 c);
void fn_8006C2B4(void *dst, void *src);

extern s16 lbl_2_data_1FD84[];
extern u8 lbl_800E869C[];

typedef struct RecordCharacterFlags {
    u8 _0000[0xCF18];
    /* 0xCF18 */ u8 flags[NUM_CHOOSABLE_CHARACTERS];
    u8 _CF4E[0xCF64 - 0xCF4E];
} RecordCharacterFlags;

extern RecordCharacterFlags lbl_80354768;

#define ITEM_STATE(item) (*(u8 *)((u8 *)(item) + 0x28))

static inline u16 recordsButtons(void) {
    return g_PadInput[lbl_2_bss_1A824C->activePort].trg;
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

static inline u32 nodeFrame(TextGraphicsObject *node) {
    return ((UIRecord *)node)->frame;
}

static inline void nodeSetFrame(TextGraphicsObject *node, u32 value) {
    ((UIRecord *)node)->frame = value;
}

static inline s16 workTableLookup(void) {
    return lbl_2_data_1FD84[lbl_2_bss_1A824C->selectedGroup + lbl_2_bss_1A824C->_1976FE];
}

static inline void copyRecordRankings(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        if (i == 6) {
            for (j = 0; j < 5; j++) {
                copyLastScore(i, j);
            }
        } else {
            for (j = 0; j < 5; j++) {
                copyMappedScore(i, j);
            }
        }
    }
    copyOverallRecords();
}

// .text:0x000587F8 size:0xFA4 mapped:0x8069788C
void fn_2_587F8(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    GameInitVariables *settings = &g_d_GameSettings;
    RecordCharacterFlags *characterFlags = &lbl_80354768;
    s32 i;
    u8 idx;

    switch ((s8)ITEM_STATE(item)) {
    case 0:
        lbl_2_bss_1A824C->_1976A4 = 0;
        lbl_2_bss_1A824C->debugSelection = 0;
        ITEM_STATE(item) = 1;
        break;
    case 1:
        fn_2_1FFC4(8);
        for (i = 0; i < 8; i++) {
            fn_2_1FF10(i);
            switch (i) {
            case 0:
                if (lbl_2_bss_1A824C->debugSelection == i) {
                    if ((recordsButtons() & INPUT_BUTTON_A) || g_PadInput[0].substickY > 50) {
                        ITEM_STATE(item) = 4;
                    }
                }
                break;
            case 1:
                if (lbl_2_bss_1A824C->debugSelection == i && (recordsButtons() & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT))) {
                    lbl_2_bss_1A8244->_F4 ^= 1;
                    fn_2_5EB78();
                }
                break;
            case 2:
                if (lbl_2_bss_1A824C->debugSelection == i) {
                    if (recordsButtons() & INPUT_BUTTON_LEFT) {
                        for (i = 0; i < 32; i++) {
                            lbl_2_bss_1A8240->_400[i] = (lbl_2_bss_1A8240->_400[i] + 3) % 4;
                        }
                    } else if (recordsButtons() & INPUT_BUTTON_RIGHT) {
                        for (i = 0; i < 32; i++) {
                            lbl_2_bss_1A8240->_400[i] = (lbl_2_bss_1A8240->_400[i] + 1) % 4;
                        }
                    }
                }
                if (recordsButtons() & INPUT_TRIGGER_R) {
                    for (i = 0; i < 32; i++) {
                        lbl_2_bss_1A8240->characters[i]._13 = 70;
                    }
                }
                if (recordsButtons() & INPUT_TRIGGER_L) {
                    for (i = 0; i < 32; i++) {
                        lbl_2_bss_1A8240->characters[i]._13 = 0;
                    }
                }
                break;
            case 3:
                if (lbl_2_bss_1A824C->debugSelection == i && (recordsButtons() & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT))) {
                    lbl_2_bss_1A824C->_19785E = (lbl_2_bss_1A824C->_19785E + 1) % 5;
                    fn_2_5EB78();
                }
                break;
            case 4:
                if (lbl_2_bss_1A824C->debugSelection == i && (recordsButtons() & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT))) {
                    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                        characterFlags->flags[i] = (characterFlags->flags[i] + 1) % 2;
                    }
                }
                break;
            case 5:
                if (lbl_2_bss_1A824C->debugSelection == i) {
                    if (recordsButtons() & INPUT_BUTTON_LEFT) {
                        settings->_12 = (settings->_12 + 2) % 3;
                        fn_2_5EB78();
                    } else if (recordsButtons() & INPUT_BUTTON_RIGHT) {
                        settings->_12 = (settings->_12 + 1) % 3;
                        fn_2_5EB78();
                    }
                }
                break;
            case 6:
                if (lbl_2_bss_1A824C->debugSelection == i && (recordsButtons() & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT))) {
                    lbl_2_bss_1A824C->showSampleRecords ^= 1;
                    fn_2_5EB78();
                    copyRecordRankings();
                }
                break;
            case 7:
                if (lbl_2_bss_1A824C->debugSelection == i && (recordsButtons() & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT))) {
                    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                        idx = lbl_800E869C[i];
                        lbl_2_bss_1A8244->starUnlocked[idx] = (lbl_2_bss_1A8244->starUnlocked[idx] + 1) % 2;
                    }
                }
                break;
            }
        }

        if ((recordsButtons() & INPUT_BUTTON_B) || g_PadInput[0].substickY > 50) {
            ITEM_STATE(item) = 4;
        }
        break;
    case 4:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ITEM_STATE(item) = 0;
        break;
    }
}

// .text:0x0005853C size:0x2BC mapped:0x806975D0
void fn_2_5853C(void) {
    s32 i = lbl_2_bss_1A824C->selectedCharacter;
    s32 j;

    for (j = 0; j < 6; j++) {
        lbl_2_bss_1A824C->character.values[j] = lbl_2_bss_1A8240->characters[i].values[j];
        lbl_2_bss_1A824C->character.flags[j] = lbl_2_bss_1A8240->characters[i].flags[j];
    }
    lbl_2_bss_1A824C->character._13 = lbl_2_bss_1A8240->characters[i]._13;
    lbl_2_bss_1A824C->character._14 = lbl_2_bss_1A8240->characters[i]._14;
    lbl_2_bss_1A824C->character._12 = lbl_2_bss_1A8240->characters[i]._12;
    fn_8006C2B4(lbl_2_bss_1A824C->summary, &lbl_2_bss_1A824C->character);
    memcpy(&lbl_2_bss_1A824C->original, &lbl_2_bss_1A824C->character, sizeof(CharacterRecord));
    memcpy(lbl_2_bss_1A824C->originalSummary, lbl_2_bss_1A824C->summary, sizeof(lbl_2_bss_1A824C->summary));
    lbl_2_bss_1A824C->character.values[0] = lbl_2_bss_1A824C->original.values[0];
    lbl_2_bss_1A824C->character.values[1] = lbl_2_bss_1A824C->original.values[1];
    lbl_2_bss_1A824C->character.values[2] = lbl_2_bss_1A824C->original.values[3];
    lbl_2_bss_1A824C->character.values[3] = lbl_2_bss_1A824C->original.values[4];
    lbl_2_bss_1A824C->character.values[4] = lbl_2_bss_1A824C->original.values[2];
    lbl_2_bss_1A824C->character.values[5] = lbl_2_bss_1A824C->original.values[5];
    lbl_2_bss_1A824C->summary[0] = lbl_2_bss_1A824C->originalSummary[0];
    lbl_2_bss_1A824C->summary[1] = lbl_2_bss_1A824C->originalSummary[1];
    lbl_2_bss_1A824C->summary[2] = lbl_2_bss_1A824C->originalSummary[3];
    lbl_2_bss_1A824C->summary[3] = lbl_2_bss_1A824C->originalSummary[4];
    lbl_2_bss_1A824C->summary[4] = lbl_2_bss_1A824C->originalSummary[2];
    lbl_2_bss_1A824C->summary[5] = lbl_2_bss_1A824C->originalSummary[5];
}

// .text:0x00058510 size:0x2C mapped:0x806975A4
void fn_2_58510(TextScene *scene, TextHandleRec *rec) {
    nodeHide(nodeOf(scene, rec));
}

// .text:0x00058470 size:0xA0 mapped:0x80697504
void fn_2_58470(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        rec->state = 0x26;
        break;
    case 1:
    case 5:
    case 8:
    case 0x24:
    case 0x25:
        break;
    case 2:
        rec->state = 0x25;
        break;
    }
}

// .text:0x00058328 size:0x148 mapped:0x806973BC
void fn_2_58328(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
    case 8:
    case 0x24:
    case 0x25:
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 0x26;
        break;
    }
}

// .text:0x000581E0 size:0x148 mapped:0x80697274
void fn_2_581E0(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
    case 8:
    case 0x24:
    case 0x25:
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 0x26;
        break;
    }
}

// .text:0x00058098 size:0x148 mapped:0x8069712C
void fn_2_58098(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
    case 8:
    case 0x24:
    case 0x25:
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 0x26;
        break;
    }
}

// .text:0x00057F50 size:0x148 mapped:0x80696FE4
void fn_2_57F50(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
    case 8:
    case 0x24:
    case 0x25:
        break;
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 0x26;
        break;
    }
}

// .text:0x00057BF8 size:0x358 mapped:0x80696C8C
void fn_2_57BF8(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
        nodeSetFrame(nodeOf(scene, rec), 0);
        fn_80036134(scene, 0x1E, rec->unkA, rec->unkA + 5);
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
        rec->state = 3;
        break;
    case 3: {
        s32 selected = lbl_2_bss_1A824C->selectedGroup;
        if (selected == rec->unkA) {
            if ((nodeFrame(nodeOf(scene, rec)) >> 16) >= 0x14) {
                nodeSetFrame(nodeOf(scene, rec), 0x140000);
                nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
                rec->state = 0x25;
            }
        } else {
            if ((nodeFrame(nodeOf(scene, rec)) >> 16) >= 0xA) {
                nodeSetFrame(nodeOf(scene, rec), 0xA0000);
                nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_STOP);
                rec->state = 0x25;
            }
        }
        break;
    }
    case 0x25: {
        s32 selected = lbl_2_bss_1A824C->selectedGroup;
        if (selected == rec->unkA) {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_FORWARD);
            if ((nodeFrame(nodeOf(scene, rec)) >> 16) >= 0x14) {
                nodeSetFrame(nodeOf(scene, rec), 0x140000);
            }
        } else {
            nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
            if ((nodeFrame(nodeOf(scene, rec)) >> 16) <= 0xA) {
                nodeSetFrame(nodeOf(scene, rec), 0xA0000);
            }
        }
        break;
    }
    case 5:
        nodeSetPlayMode(nodeOf(scene, rec), UI_PLAY_BACKWARD);
        rec->state = 6;
        break;
    case 6:
        if ((nodeFrame(nodeOf(scene, rec)) >> 16) == 0) {
            nodeSetFrame(nodeOf(scene, rec), 0);
        }
        break;
    }
}

// .text:0x000579B4 size:0x244 mapped:0x80696A48
void fn_2_579B4(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
        if (workTableLookup() >= 2) {
            nodeShow(nodeOf(scene, rec));
        } else {
            nodeHide(nodeOf(scene, rec));
        }
        rec->state = 0x25;
        break;
    case 0x25:
        if (workTableLookup() >= 2) {
            nodeShow(nodeOf(scene, rec));
        } else {
            nodeHide(nodeOf(scene, rec));
        }
        break;
    case 5:
        nodeHide(nodeOf(scene, rec));
        rec->state = 0x26;
        break;
    }
}
