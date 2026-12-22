#include "menus/challenge/challenge_movie.h"
#include "game/challenge/challenge_state.h"
#include "main/system/scene_task_list.h"
#include "Dolphin/GX/GXFrameBuffer.h"
#include "game/match_setup/match_loading.h"
#include "Dolphin/pad.h"
#include "menus/system/menu_work.h"
#include "menus/system/menu_work_buffer.h"
#include "static/UnknownHomes_Static.h"
#include "main/ui/scene_transition.h"
#include "main/file/assets.h"
#include "main/text/text.h"
#include "menus/challenge/challenge_tables.h"

void restoreMenuHeapMarks(void);
void saveMenuHeapMarks(void);
void freeChallengeTextures(void);
s32 loadChallengeTextures(void);
void menuMessage_init(s32 arg);
void menuTables_reset(void);
void fn_2_245C8(void);
void challengeScript_load(s32 arg);
void challengeScript_runTask(void);
void changeScene(u8 request, u16 duration);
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

extern u8 *menuWork;
extern ChallengeState *challengeState;
extern u8 *largeMenuTable;
extern u8 *smallMenuTable;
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

MatchFileDescriptor movie2FileDescriptor = {ASSET_MOVIE_MOVIE2};
MatchFileDescriptor movie3FileDescriptor = {ASSET_MOVIE_MOVIE3};
s32 lbl_2_data_12190[] = {1, 0, 0x12, 0, 0, 0x6E, 0x16, 0, 0, -0x80, S32_MAX};
MovieCallbackTable movieCueCallbacks = {
    lbl_2_data_12190,
    -1,
    {&lbl_803CB850[2], &lbl_803CB850[2], &lbl_803CB850[2], &lbl_803CB850[2]},
    &movieCueCallbacks,
    {&lbl_803CB850[2], &lbl_803CB850[2], &lbl_803CB850[2]},
    {
        {fn_2_37D94, 0, 0x10064, 0x800000, 0, 0, 9, 0},
        {fn_2_37D8C, 1, 0x10010, 0, 0, 0, 0x80000005, 0},
        {fn_2_37D90, 0, 0x10064, 0x800000, 0, 0, 9, 0},
        {fn_2_37D88, 1, 0x10010, 0, 0, 0, 0x20000005, 0},
    },
    {0x000A0019, 0x002D0000, 0x11775500},
};
GXColor challengeOpeningCopyClearColor = {0, 0, 0, 0};


typedef struct MovieWork {
    /* 0x00 */ E(u8, BOOL) skipped;
    /* 0x04 */ u32 bufSize;
    /* 0x08 */ void *buf;
    /* 0x0C */ void *unkC;
    /* 0x10 */ void *decoder;
    /* 0x14 */ u8 _14[4];
} MovieWork;

MovieWork movieWork;

// Work area behind menuWork (the 0x190000 window).
#define WORK_BASE()   (menuWork + 0x190000)
#define MENU_WORK     ((MenuWorkBuffer *)menuWork)
#define UI_1A8234()   (largeMenuTable + 0x160000)
#define UI_1A8230()   (smallMenuTable + 0x30000)
#define ITEM_STATE(item) (*(u8 *)((u8 *)(item) + 0x28))
#define ITEM_S16(item, off) (*(s16 *)((u8 *)(item) + (off)))

#define CURRENT_MOVIE_CUE \
    (challengeMovieCues[challengeState->captain == CHALLENGE_CAPTAIN_BOWSER][MENU_WORK->movieCueIndex])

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
void challenge_openingTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    switch ((s8)ITEM_STATE(item)) {
    case 0:
        if (loadChallengeTextures() == TRUE) {
            ITEM_STATE(item) = 1;
        }
        break;
    case 1: {
        GXColor clear = challengeOpeningCopyClearColor;
        GXSetCopyClear(clear, 0x00FFFFFF);
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        menuMessage_init(TEXT_BANK_CHALLENGE);
        *(u8 *)(UI_1A8234() + 0x2992) = 0;
        *(u8 *)(UI_1A8230() + 0x2A86) = 0;
        menuTables_reset();
        fn_2_245C8();
        *(s16 *)(WORK_BASE() + 0x76E4) = 0x168;
        movieWork.skipped = FALSE;
        ITEM_STATE(item) = 2;
        break;
    }
    case 2:
        ITEM_STATE(item) = 3;
        break;
    case 3:
        if (lbl_8037169C[0x12] != 0) {
            DrawingSceneStruct *node = insertSceneTask(challenge_playMovie2Task, 2);
            ITEM_STATE(node) = 0;
            ITEM_S16(item, 0x10) = 0;
            ITEM_STATE(item) = 4;
        }
        break;
    case 4:
        if (ITEM_S16(item, 0x10) != 0) {
            if (movieWork.skipped) {
                changeScene(SCENE_TRANSITION_FADE_OUT, 6);
                *(u8 *)(UI_1A8234() + 0x2838) = TRUE;
                *(u8 *)(UI_1A8234() + 0x2839) = TRUE;
                *(u8 *)(UI_1A8234() + 0x2835) = TRUE;
                *(u8 *)(UI_1A8234() + 0x2837) = TRUE;
                ITEM_STATE(item) = 7;
            } else {
                playStream(0xB);
                if (challengeState->captain == CHALLENGE_CAPTAIN_BOWSER) {
                    challengeScript_load(TRUE);
                } else {
                    challengeScript_load(FALSE);
                }
                {
                    DrawingSceneStruct *node = insertSceneTask(challengeScript_runTask, 2);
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
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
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
            clear = challengeOpeningCopyClearColor;
            GXSetCopyClear(clear, 0x00FFFFFF);
            *(u8 *)(UI_1A8234() + 0x2992) = TRUE;
            *(u8 *)(UI_1A8230() + 0x2A86) = 1;
            ITEM_STATE(item) = 8;
        }
        break;
    case 8:
        freeChallengeTextures();
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ITEM_STATE(item) = 0;
        break;
    }
}

// .text:0x00037630 size:0x3A0 mapped:0x806766C4
void challenge_playMovie2Task(void) {
    MovieWork *work = &movieWork;
    DrawingSceneStruct *item = currentDrawingItem;

    switch ((s8)ITEM_STATE(item)) {
    case 0:
        MENU_WORK->movieFrame = 0;
        MENU_WORK->movieTicks = 0;
        MENU_WORK->movieCueIndex = 0;
        MENU_WORK->movieCueActive = FALSE;
        saveMenuHeapMarks();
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
            MENU_WORK->movieTicks += 1;
            fn_800AD070();
            if (fn_800AED24() == 1) {
                MENU_WORK->movieFrame += 1;
                if (MENU_WORK->movieFrame == CURRENT_MOVIE_CUE.startFrame && MENU_WORK->movieCueActive == FALSE &&
                    CURRENT_MOVIE_CUE.startFrame != -1) {
                    *(s16 *)(WORK_BASE() + 0x774C) = CURRENT_MOVIE_CUE.value;
                    MENU_WORK->movieCueActive = TRUE;
                    *(u8 *)(UI_1A8234() + 0x264E) = TRUE;
                } else if (MENU_WORK->movieFrame == CURRENT_MOVIE_CUE.endFrame && MENU_WORK->movieCueActive == TRUE &&
                           CURRENT_MOVIE_CUE.startFrame != -1) {
                    *(u8 *)(UI_1A8234() + 0x2838) = TRUE;
                    MENU_WORK->movieCueIndex += 1;
                    MENU_WORK->movieCueActive = FALSE;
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
        restoreMenuHeapMarks();
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ITEM_STATE(item) = 0;
        break;
    }
}

// .text:0x00037460 size:0x1D0 mapped:0x806764F4
void challenge_playMovie3Task(void) {
    MovieWork *work = &movieWork;
    DrawingSceneStruct *item = currentDrawingItem;

    switch ((s8)ITEM_STATE(item)) {
    case 0:
        saveMenuHeapMarks();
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
        restoreMenuHeapMarks();
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        ITEM_STATE(item) = 0;
        break;
    }
}
