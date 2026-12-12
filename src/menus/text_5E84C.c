#include "menus/text_5E84C.h"
#include "menus/records_work.h"
#include "text/text.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x80034e20.h"
#include "Unknown/File_0x800a7568.h"

// Local prototypes for symbols owned by other units.
s16 fn_2_53BC8(void *arg0);
void load_Icon(void *scene, s32 handle, u32 part, u32 element, s32 frame);
void resetGameStadiumStateOnExit(void);
void fn_80035B50(s32 arg0);
void fn_800ACFB0(void *block);
void fn_800111B4(void *block);
s32 diskReadRelated(void *desc, s32 arg1);
void *ARAMTransfer(void *file, s32 arg1, s32 arg2, s32 arg3);
s16 fn_8006C268(void *p);
u32 fn_8006C100(s32 value);

extern u8 *lbl_2_bss_1A823C;
extern u8 lbl_2_bss_33FBF0[];
extern u8 lbl_2_bss_33FBF5[];
extern u8 recordsScreenTextFileDescriptor[];
extern u8 menuBarsFileDescriptorRecordsScreen[];

#define SCREEN_TEXT_7A0 (*(void **)((u8 *)&screenTextArray + 0x7A0))
#define ITEM_STATE(item) (*(s8 *)((u8 *)(item) + 0x28))
#define REC_UNK6(rec) (*(s16 *)((u8 *)(rec) + 0x6))
#define NUMBER_BLANK_FRAME 10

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

static inline void nodeSetElement(TextGraphicsObject *node, u16 element) {
    ((UIRecord *)node)->elementIndex = element;
}

static inline u32 nodeFrame(TextGraphicsObject *node) {
    return ((UIRecord *)node)->frame;
}

static inline void nodeSetFrame(TextGraphicsObject *node, u32 value) {
    ((UIRecord *)node)->frame = value;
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
    REC_UNK6(rec) = 10;
    rec->state = 6;
}

static inline void tickCountdown(TextScene *scene, TextHandleRec *rec) {
    s16 remaining = REC_UNK6(rec);
    REC_UNK6(rec) = remaining - 1;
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
void fn_2_60DF4(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
void fn_2_60C78(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2:
        nodeShow(nodeOf(scene, rec));
        nodeSetFrame(nodeOf(scene, rec), (u32)lbl_2_bss_1A824C->character._14 << 16);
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
    s16 result = fn_2_53BC8(rec);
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
    s16 result = fn_2_53BC8(rec);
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
void fn_2_607DC(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2: {
        s16 value = fn_8006C268(lbl_2_bss_1A824C->summary);
        nodeSetFrame(nodeOf(scene, rec), (fn_8006C100(value) & 0xFF) << 16);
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
void fn_2_6051C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2: {
        drawBlanked4(scene, rec, fn_8006C268(lbl_2_bss_1A824C->summary), 0x74);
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
    s16 result = fn_2_53BC8(rec);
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
void fn_2_6020C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
void fn_2_60084(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
void fn_2_5FDC4(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
            value = lbl_2_bss_1A824C->summary[unitIndex];
        } else if (unitIndex == 6) {
            value = lbl_2_bss_1A824C->summary[6];
        } else if (unitIndex == 7) {
            value = lbl_2_bss_1A824C->summary[7];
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
void fn_2_5F458(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
            s32 value = lbl_2_bss_1A824C->character.values[unitIndex];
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
void fn_2_5F2A8(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2:
        load_Icon(scene, rec->handle, 1, 0x71, lbl_2_bss_1A824C->character._12);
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
void fn_2_5F08C(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
    if (result != -1) {
        rec->state = result;
    }
    switch (rec->state) {
    case 0:
        hideRecord(scene, rec);
        break;
    case 2: {
        s32 value = lbl_2_bss_1A824C->character._13;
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
void fn_2_5EEBC(TextScene *scene, TextHandleRec *rec) {
    s16 result = fn_2_53BC8(rec);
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
void fn_2_5EE34(void) {
    lbl_2_bss_1A824C->_1972BC = 1;
    lbl_2_bss_1A824C->_1972C0 = 1;
    resetGameStadiumStateOnExit();
    fn_80035B50(10);
    if (SCREEN_TEXT_7A0 != NULL) {
        fn_800ACFB0(SCREEN_TEXT_7A0);
        SCREEN_TEXT_7A0 = NULL;
    }
    lbl_2_bss_1A823C[0x34] = 0;
}

// .text:0x0005ED3C size:0xF8 mapped:0x8069DDD0
void fn_2_5ED3C(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s8 state = ITEM_STATE(item);

    switch (state) {
    case 0:
        SCREEN_TEXT_7A0 = ARAMTransfer(recordsScreenTextFileDescriptor, 0, 1, 0);
        ITEM_STATE(item) = 1;
        break;
    case 1:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            fn_800111B4(SCREEN_TEXT_7A0);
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
void fn_2_5EB78(void) {
    u8 flags[4];
    s32 i;
    s32 j;

    lbl_2_bss_33FBF5[0] = 0;
    for (i = 0; i < 4; i++) {
        flags[i] = FALSE;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            if (lbl_2_bss_1A8244->flags[j][i] != 0) {
                flags[i] = TRUE;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_2_bss_33FBF0[i] = flags[i];
    }

    if (lbl_2_bss_1A824C->showSampleRecords == TRUE) {
        lbl_2_bss_1A8240->rankings.overall[0].value = 9999;
        lbl_2_bss_1A8240->rankings.overall[1].value = 123;
        lbl_2_bss_1A8240->rankings.overall[2].value = 45;
        lbl_2_bss_1A8240->rankings.overall[3].value = 6;
        lbl_2_bss_1A8240->rankings.overall[4].value = 0;
        lbl_2_bss_1A8240->rankings.overall[0].index = 0;
        lbl_2_bss_1A8240->rankings.overall[1].index = 1;
        lbl_2_bss_1A8240->rankings.overall[2].index = 2;
        lbl_2_bss_1A8240->rankings.overall[3].index = 3;
        lbl_2_bss_1A8240->rankings.overall[4].index = 4;
        lbl_2_bss_1A8240->rankings.groups[0][0].value = 9876;
        lbl_2_bss_1A8240->rankings.groups[0][1].value = 543;
        lbl_2_bss_1A8240->rankings.groups[0][2].value = 21;
        lbl_2_bss_1A8240->rankings.groups[0][3].value = 1;
        lbl_2_bss_1A8240->rankings.groups[0][4].value = 0;
        lbl_2_bss_1A8240->rankings.groups[0][0].index = 0;
        lbl_2_bss_1A8240->rankings.groups[0][1].index = 1;
        lbl_2_bss_1A8240->rankings.groups[0][2].index = 2;
        lbl_2_bss_1A8240->rankings.groups[0][3].index = 3;
        lbl_2_bss_1A8240->rankings.groups[0][4].index = 4;
    }
}

// .text:0x0005E84C size:0x32C mapped:0x8069D8E0
void fn_2_5E84C(void) {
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
