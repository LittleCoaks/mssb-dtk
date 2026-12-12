#include "menus/rep_07F0.h"
#include "game/challenge/challenge_state.h"
#include "Unknown/File_0x800b0a14.h"
#include "Dolphin/GX/GXFrameBuffer.h"
#include "game/match_setup/match_loading.h"
#include "Dolphin/pad.h"
#include "menus/menu_work.h"
#include "static/UnknownHomes_Static.h"

void fn_2_4E7EC(void);
void fn_2_4E824(void);
void fn_2_4E8E0(void);
s32 fn_2_4EABC(void);
void fn_2_515DC(s32 arg);
void fn_2_54474(void);
void fn_2_245C8(void);
void fn_2_422FC(s32 arg);
void fn_2_42388(void);
void changeScene(u8 scene, u16 arg1);
BOOL fn_80068514(u32 frames, u32 target);
BOOL fn_8006862C(u32 frames, u32 target);
void playStream(u8 streamId);
void jukeboxCmd(u32 cmd);
void *_OSAllocFromHeap(s32 heap, u32 size);
void *memset(void *dst, s32 c, u32 n);
void setActiveDecoder(void *p);
BOOL fn_800ADB04(void *src, void *dec, u8 a, u8 b);
BOOL fn_800ADAFC(void);
u32 fn_800AD6BC(void *dec);
void fn_800AD500(void *dec, void *base);
void fn_800AD95C(void *dec, u8 flag);
void fn_800AD070(void);
s32 fn_800AED24(void);
BOOL fn_800AD780(void *dec);
void fn_800AD9F4(void *dec);
void fn_800ADBFC(void);
void fn_800AD830(void *dec);
void fn_800ADC40(void *buf, u32 size);

extern u8 *lbl_2_bss_1A824C;
extern ChallengeState *lbl_2_bss_1A8248;
extern u8 *lbl_2_bss_1A8234;
extern u8 *lbl_2_bss_1A8230;
extern u8 lbl_8037169C[];

extern u32 lbl_803CB850[4];

typedef struct MovieCallback {
    void (*callback)(void);
    s32 unk04;
    u32 unk08;
    u32 unk0C;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
} MovieCallback;

typedef struct MovieCallbackTable {
    s32 *params;
    s32 unk04;
    u32 *unk08[4];
    struct MovieCallbackTable *self;
    u32 *unk1C[3];
    MovieCallback entries[4];
    u32 unkA8[3];
} MovieCallbackTable;

const f32 lbl_2_rodata_7F0[2][10] = {
    {1.0f, 1.5707964f, 1.0f, -1.0f, 4.712389f, 3.1415927f, -1.0f, 0.0f, -1.0f, 1.0f},
    {1.0f, 1.5707964f, 1.0f, -1.0f, 4.712389f, 3.1415927f, -1.0f, 0.0f, -1.0f, 1.0f},
};

MatchFileDescriptor movie2FileDescriptor = {0, 0x33452C, 0x5245800, 0x33452C};
MatchFileDescriptor movie3FileDescriptor = {0, 0x1700804, 0x557A000, 0x1700804};
s32 lbl_2_data_12190[] = {1, 0, 0x12, 0, 0, 0x6E, 0x16, 0, 0, -0x80, S32_MAX};
MovieCallbackTable lbl_2_data_121BC = {
    lbl_2_data_12190,
    -1,
    {&lbl_803CB850[2], &lbl_803CB850[2], &lbl_803CB850[2], &lbl_803CB850[2]},
    &lbl_2_data_121BC,
    {&lbl_803CB850[2], &lbl_803CB850[2], &lbl_803CB850[2]},
    {
        {fn_2_37D94, 0, 0x10064, 0x800000, 0, 0, 9, 0},
        {fn_2_37D8C, 1, 0x10010, 0, 0, 0, 0x80000005, 0},
        {fn_2_37D90, 0, 0x10064, 0x800000, 0, 0, 9, 0},
        {fn_2_37D88, 1, 0x10010, 0, 0, 0, 0x20000005, 0},
    },
    {0x000A0019, 0x002D0000, 0x11775500},
};
GXColor lbl_2_data_12270 = {0, 0, 0, 0};

typedef struct MovieCue {
    s32 startFrame;
    s32 endFrame;
    s32 value;
} MovieCue;

extern MovieCue lbl_2_data_34E0[2][8];

typedef struct MovieWork {
    /* 0x00 */ E(u8, BOOL) skipped;
    /* 0x04 */ u32 bufSize;
    /* 0x08 */ void *buf;
    /* 0x0C */ void *unkC;
    /* 0x10 */ void *decoder;
    /* 0x14 */ u8 _14[4];
} MovieWork;

MovieWork lbl_2_bss_15A0;

// Work area behind lbl_2_bss_1A824C (the 0x190000 window).
#define WORK_BASE()   (lbl_2_bss_1A824C + 0x190000)
#define UI_1A8234()   (lbl_2_bss_1A8234 + 0x160000)
#define UI_1A8230()   (lbl_2_bss_1A8230 + 0x30000)
#define ITEM_STATE(item) (*(u8 *)((u8 *)(item) + 0x28))
#define ITEM_S16(item, off) (*(s16 *)((u8 *)(item) + (off)))

#define CURRENT_MOVIE_CUE \
    (lbl_2_data_34E0[lbl_2_bss_1A8248->captain == CHALLENGE_CAPTAIN_BOWSER][*(u32 *)(WORK_BASE() + 0x76B8)])

static inline u16 moviePressedButtons(void) {
    return g_PadInput[(s8)WORK_BASE()[MENU_WORK_ACTIVE_PORT]].trg;
}

// .text:0x00037D94 size:0x4 mapped:0x80676E28
void fn_2_37D94(void) {
    return;
}

// .text:0x00037D90 size:0x4 mapped:0x80676E24
void fn_2_37D90(void) {
    return;
}

// .text:0x00037D8C size:0x4 mapped:0x80676E20
void fn_2_37D8C(void) {
    return;
}

// .text:0x00037D88 size:0x4 mapped:0x80676E1C
void fn_2_37D88(void) {
    return;
}

// .text:0x00037D84 size:0x4 mapped:0x80676E18
void fn_2_37D84(void) {
    return;
}

// .text:0x00037D80 size:0x4 mapped:0x80676E14
void fn_2_37D80(void) {
    return;
}

// .text:0x00037D7C size:0x4 mapped:0x80676E10
void fn_2_37D7C(void) {
    return;
}

// .text:0x00037D78 size:0x4 mapped:0x80676E0C
void fn_2_37D78(void) {
    return;
}

// .text:0x00037D74 size:0x4 mapped:0x80676E08
void fn_2_37D74(void) {
    return;
}

// .text:0x00037D70 size:0x4 mapped:0x80676E04
void fn_2_37D70(void) {
    return;
}

// .text:0x000379D0 size:0x3A0 mapped:0x80676A64
void fn_2_379D0(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    switch ((s8)ITEM_STATE(item)) {
    case 0:
        if (fn_2_4EABC() == TRUE) {
            ITEM_STATE(item) = 1;
        }
        break;
    case 1: {
        GXColor clear = lbl_2_data_12270;
        GXSetCopyClear(clear, 0x00FFFFFF);
        changeScene(1, 6);
        fn_2_515DC(4);
        *(u8 *)(UI_1A8234() + 0x2992) = 0;
        *(u8 *)(UI_1A8230() + 0x2A86) = 0;
        fn_2_54474();
        fn_2_245C8();
        *(s16 *)(WORK_BASE() + 0x76E4) = 0x168;
        lbl_2_bss_15A0.skipped = FALSE;
        ITEM_STATE(item) = 2;
        break;
    }
    case 2:
        ITEM_STATE(item) = 3;
        break;
    case 3:
        if (lbl_8037169C[0x12] != 0) {
            DrawingSceneStruct *node = insertSceneTask(fn_2_37630, 2);
            ITEM_STATE(node) = 0;
            ITEM_S16(item, 0x10) = 0;
            ITEM_STATE(item) = 4;
        }
        break;
    case 4:
        if (ITEM_S16(item, 0x10) != 0) {
            if (lbl_2_bss_15A0.skipped) {
                changeScene(3, 6);
                *(u8 *)(UI_1A8234() + 0x2838) = TRUE;
                *(u8 *)(UI_1A8234() + 0x2839) = TRUE;
                *(u8 *)(UI_1A8234() + 0x2835) = TRUE;
                *(u8 *)(UI_1A8234() + 0x2837) = TRUE;
                ITEM_STATE(item) = 7;
            } else {
                playStream(0xB);
                if (lbl_2_bss_1A8248->captain == CHALLENGE_CAPTAIN_BOWSER) {
                    fn_2_422FC(TRUE);
                } else {
                    fn_2_422FC(FALSE);
                }
                {
                    DrawingSceneStruct *node = insertSceneTask(fn_2_42388, 2);
                    ITEM_STATE(node) = 0;
                }
                ITEM_S16(item, 0x10) = 0;
                ITEM_STATE(item) = 5;
            }
        }
        break;
    case 5: {
        BOOL result = fn_80068514(0x78, 0x7F);

        if (ITEM_S16(item, 0x10) == 1) {
            WORK_BASE()[0x783F] = FALSE;
            changeScene(3, 6);
            *(u8 *)(UI_1A8234() + 0x2838) = TRUE;
            *(u8 *)(UI_1A8234() + 0x2839) = TRUE;
            *(u8 *)(UI_1A8234() + 0x2835) = TRUE;
            *(u8 *)(UI_1A8234() + 0x2837) = TRUE;
            ITEM_STATE(item) = 6;
        }
        {
            if (moviePressedButtons() & PAD_BUTTON_START) {
                if ((u8)result == 0) {
                    WORK_BASE()[0x783F] = TRUE;
                }
            }
        }
        break;
    }
    case 6:
        if ((u8)fn_8006862C(0x78, 0) == 0) {
            ITEM_STATE(item) = 7;
        }
        break;
    case 7:
        if (lbl_8037169C[0x13] != 0) {
            GXColor clear;
            jukeboxCmd(3);
            clear = lbl_2_data_12270;
            GXSetCopyClear(clear, 0x00FFFFFF);
            *(u8 *)(UI_1A8234() + 0x2992) = TRUE;
            *(u8 *)(UI_1A8230() + 0x2A86) = 1;
            ITEM_STATE(item) = 8;
        }
        break;
    case 8:
        fn_2_4E8E0();
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ITEM_STATE(item) = 0;
        break;
    }
}

// .text:0x00037630 size:0x3A0 mapped:0x806766C4
void fn_2_37630(void) {
    MovieWork *work = &lbl_2_bss_15A0;
    DrawingSceneStruct *item = currentDrawingItem;

    switch ((s8)ITEM_STATE(item)) {
    case 0:
        *(u32 *)(WORK_BASE() + 0x76B0) = 0;
        *(u32 *)(WORK_BASE() + 0x76B4) = 0;
        *(u32 *)(WORK_BASE() + 0x76B8) = 0;
        *(s32 *)(WORK_BASE() + 0x76BC) = 0;
        fn_2_4E824();
        work->decoder = _OSAllocFromHeap(0x20, 0x1C0);
        memset(work->decoder, 0, 0x1C0);
        work->bufSize = 0x400000;
        work->buf = _OSAllocFromHeap(0x20, 0x400000);
        fn_800ADC40(work->buf, work->bufSize);
        ITEM_STATE(item)++;
        break;
    case 1:
        if (fn_800ADB04(&movie2FileDescriptor, work->decoder, 1, 0)) {
            setActiveDecoder(work->decoder);
            ITEM_STATE(item)++;
        }
        break;
    case 2:
        if (fn_800ADAFC()) {
            u32 size = fn_800AD6BC(work->decoder);
            work->unkC = _OSAllocFromHeap(0x20, size);
            fn_800AD500(work->decoder, work->unkC);
            fn_800AD95C(work->decoder, 1);
            ITEM_STATE(item)++;
        }
        break;
    case 3: {
        if (moviePressedButtons() & PAD_BUTTON_START) {
            work->skipped = TRUE;
            fn_800AD830(work->decoder);
            ITEM_STATE(item)++;
        } else {
            *(u32 *)(WORK_BASE() + 0x76B4) += 1;
            fn_800AD070();
            if (fn_800AED24() == 1) {
                *(s32 *)(WORK_BASE() + 0x76B0) += 1;
                if (*(s32 *)(WORK_BASE() + 0x76B0) == CURRENT_MOVIE_CUE.startFrame && *(s32 *)(WORK_BASE() + 0x76BC) == 0 && CURRENT_MOVIE_CUE.startFrame != -1) {
                    *(s16 *)(WORK_BASE() + 0x774C) = CURRENT_MOVIE_CUE.value;
                    *(s32 *)(WORK_BASE() + 0x76BC) = 1;
                    *(u8 *)(UI_1A8234() + 0x264E) = TRUE;
                } else if (*(s32 *)(WORK_BASE() + 0x76B0) == CURRENT_MOVIE_CUE.endFrame && *(s32 *)(WORK_BASE() + 0x76BC) == 1 &&
                           CURRENT_MOVIE_CUE.startFrame != -1) {
                    *(u8 *)(UI_1A8234() + 0x2838) = TRUE;
                    *(u32 *)(WORK_BASE() + 0x76B8) += 1;
                    *(s32 *)(WORK_BASE() + 0x76BC) = 0;
                }
            }
            if (fn_800AD780(work->decoder)) {
                ITEM_STATE(item)++;
            }
        }
        break;
    }
    case 4:
        if (fn_800AD780(work->decoder)) {
            setActiveDecoder(0);
            fn_800AD9F4(work->decoder);
            fn_800ADBFC();
            ITEM_STATE(item)++;
        }
        break;
    case 5:
        fn_2_4E7EC();
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ITEM_STATE(item) = 0;
        break;
    }
}

// .text:0x00037460 size:0x1D0 mapped:0x806764F4
void fn_2_37460(void) {
    MovieWork *work = &lbl_2_bss_15A0;
    DrawingSceneStruct *item = currentDrawingItem;

    switch ((s8)ITEM_STATE(item)) {
    case 0:
        fn_2_4E824();
        work->decoder = _OSAllocFromHeap(0x20, 0x1C0);
        memset(work->decoder, 0, 0x1C0);
        work->bufSize = 0x400000;
        work->buf = _OSAllocFromHeap(0x20, 0x400000);
        fn_800ADC40(work->buf, work->bufSize);
        ITEM_STATE(item)++;
        break;
    case 1:
        if (fn_800ADB04(&movie3FileDescriptor, work->decoder, 1, 0)) {
            setActiveDecoder(work->decoder);
            ITEM_STATE(item)++;
        }
        break;
    case 2:
        if (fn_800ADAFC()) {
            u32 size = fn_800AD6BC(work->decoder);
            work->unkC = _OSAllocFromHeap(0x20, size);
            fn_800AD500(work->decoder, work->unkC);
            fn_800AD95C(work->decoder, 1);
            ITEM_STATE(item)++;
        }
        break;
    case 3:
        fn_800AD070();
        if (fn_800AD780(work->decoder)) {
            ITEM_STATE(item)++;
        }
        break;
    case 4:
        if (fn_800AD780(work->decoder)) {
            setActiveDecoder(0);
            fn_800AD9F4(work->decoder);
            fn_800ADBFC();
            ITEM_STATE(item)++;
        }
        break;
    case 5:
        fn_2_4E7EC();
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ITEM_STATE(item) = 0;
        break;
    }
}
