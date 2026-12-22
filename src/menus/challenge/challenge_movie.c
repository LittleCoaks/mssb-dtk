#include "menus/challenge/challenge_movie.h"
#include "game/challenge/challenge_state.h"
#include "main/system/scene_task_list.h"
#include "Dolphin/GX/GXFrameBuffer.h"
#include "game/match_setup/match_loading.h"
#include "Dolphin/pad.h"
#include "menus/challenge/challenge_work.h"
#include "menus/system/menu_work_buffer.h"
#include "static/UnknownHomes_Static.h"
#include "main/ui/scene_transition.h"
#include "main/file/assets.h"
#include "main/text/text.h"
#include "menus/challenge/challenge_tables.h"
#include "main/sound/jukebox.h"

void restoreMenuHeapMarks(void);
void saveMenuHeapMarks(void);
void freeChallengeTextures(void);
s32 loadChallengeTextures(void);
void menuMessage_init(s32 arg);
void menuTables_reset(void);
void challengeMovie_startUI(void);
void challengeScript_load(s32 arg);
void challengeScript_runTask(void);
void changeScene(u8 request, u16 duration);
BOOL fadeInStream(u32 frames, u32 target);
BOOL fadeOutStream(u32 frames, u32 target);
void playStream(u8 streamId);
void jukeboxCmd(u32 cmd);
void *_OSAllocFromHeap(s32 heap, u32 size);
void *memset(void *dst, s32 c, u32 n);
void setActiveDecoder(void *p);
BOOL movie_open(void *src, void *dec, u8 a, u8 b);
BOOL movie_isOpen(void);
u32 movie_getWorkSize(void *dec);
void movie_setWorkBuffer(void *dec, void *base);
void movie_play(void *dec, u8 flag);
void movie_update(void);
s32 movie_lastDecodeOk(void);
BOOL movie_isStopped(void *dec);
void movie_close(void *dec);
void movie_quit(void);
void movie_stop(void *dec);
void movie_init(void *buf, u32 size);

extern u8 sceneTransition[];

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

// Steps of challenge_openingTask.
typedef enum ChallengeOpeningPhase {
    OPENING_PHASE_LOAD_TEXTURES = 0,
    OPENING_PHASE_START = 1,
    OPENING_PHASE_DELAY = 2,
    OPENING_PHASE_WAIT_SCENE = 3,
    OPENING_PHASE_MOVIE = 4,
    OPENING_PHASE_SCRIPT = 5,
    OPENING_PHASE_FADE_OUT_STREAM = 6,
    OPENING_PHASE_WAIT_TRANSITION = 7,
    OPENING_PHASE_FINISH = 8,
} ChallengeOpeningPhase;

#define CURRENT_MOVIE_CUE \
    (challengeMovieCues[challengeState->captain == CHALLENGE_CAPTAIN_BOWSER][menuWork->movieCueIndex])

static inline u16 moviePressedButtons(void) {
    return g_PadInput[menuWork->activePort].trg;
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
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;

    switch (item->phase) {
    case OPENING_PHASE_LOAD_TEXTURES:
        if (loadChallengeTextures() == TRUE) {
            item->phase = OPENING_PHASE_START;
        }
        break;
    case OPENING_PHASE_START: {
        GXColor clear = challengeOpeningCopyClearColor;
        GXSetCopyClear(clear, 0x00FFFFFF);
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        menuMessage_init(TEXT_BANK_CHALLENGE);
        largeMenuTable->closeRequested = 0;
        smallMenuTable->closeRequested = 0;
        menuTables_reset();
        challengeMovie_startUI();
        menuWork->eventTimer = 0x168;
        movieWork.skipped = FALSE;
        item->phase = OPENING_PHASE_DELAY;
        break;
    }
    case OPENING_PHASE_DELAY: // one frame, nothing else happens here
        item->phase = OPENING_PHASE_WAIT_SCENE;
        break;
    case OPENING_PHASE_WAIT_SCENE:
        if (sceneTransition[0x12] != 0) {
            ChallengeTask *node = (ChallengeTask *)insertSceneTask(challenge_playMovie2Task, 2);
            node->phase = 0;
            item->childResult = 0;
            item->phase = OPENING_PHASE_MOVIE;
        }
        break;
    case OPENING_PHASE_MOVIE:
        if (item->childResult != 0) {
            if (movieWork.skipped) {
                changeScene(SCENE_TRANSITION_FADE_OUT, 6);
                HIDE_GROUP(OPENING_GROUP_TEXT_0) = TRUE;
                HIDE_GROUP(OPENING_GROUP_TEXT_1) = TRUE;
                HIDE_GROUP(OPENING_GROUP_ANIM) = TRUE;
                HIDE_GROUP(3) = TRUE;
                item->phase = OPENING_PHASE_WAIT_TRANSITION;
            } else {
                playStream(0xB);
                if (challengeState->captain == CHALLENGE_CAPTAIN_BOWSER) {
                    challengeScript_load(TRUE);
                } else {
                    challengeScript_load(FALSE);
                }
                {
                    ChallengeTask *node = (ChallengeTask *)insertSceneTask(challengeScript_runTask, 2);
                    node->phase = 0;
                }
                item->childResult = 0;
                item->phase = OPENING_PHASE_SCRIPT;
            }
        }
        break;
    case OPENING_PHASE_SCRIPT: {
        BOOL result = fadeInStream(0x78, 0x7F);

        if (item->childResult == 1) {
            menuWork->skipEvent = FALSE;
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            HIDE_GROUP(OPENING_GROUP_TEXT_0) = TRUE;
            HIDE_GROUP(OPENING_GROUP_TEXT_1) = TRUE;
            HIDE_GROUP(OPENING_GROUP_ANIM) = TRUE;
            HIDE_GROUP(3) = TRUE;
            item->phase = OPENING_PHASE_FADE_OUT_STREAM;
        }
        {
            if (moviePressedButtons() & PAD_BUTTON_START) {
                if ((u8)result == 0) {
                    menuWork->skipEvent = TRUE;
                }
            }
        }
        break;
    }
    case OPENING_PHASE_FADE_OUT_STREAM:
        if ((u8)fadeOutStream(0x78, 0) == 0) {
            item->phase = OPENING_PHASE_WAIT_TRANSITION;
        }
        break;
    case OPENING_PHASE_WAIT_TRANSITION:
        if (sceneTransition[0x13] != 0) {
            GXColor clear;
            jukeboxCmd(JUKEBOX_CMD_STOP);
            clear = challengeOpeningCopyClearColor;
            GXSetCopyClear(clear, 0x00FFFFFF);
            largeMenuTable->closeRequested = TRUE;
            smallMenuTable->closeRequested = 1;
            item->phase = OPENING_PHASE_FINISH;
        }
        break;
    case OPENING_PHASE_FINISH:
        freeChallengeTextures();
        currentDrawingItem->currentDrawingItem->state = SCENE_STATE_DONE;
        removeCurrentDrawingItem();
        item->phase = OPENING_PHASE_LOAD_TEXTURES;
        break;
    }
}

// item->phase of the movie tasks challenge_playMovie2Task and challenge_playMovie3Task.
typedef enum ChallengeMoviePhase {
    CHALLENGE_MOVIE_PHASE_SETUP = 0,
    CHALLENGE_MOVIE_PHASE_OPEN = 1,
    CHALLENGE_MOVIE_PHASE_START = 2,
    CHALLENGE_MOVIE_PHASE_PLAY = 3,
    CHALLENGE_MOVIE_PHASE_CLOSE = 4,
    CHALLENGE_MOVIE_PHASE_FINISH = 5,
} ChallengeMoviePhase;

#define CHALLENGE_MOVIE_DECODER_SIZE 0x1C0
#define CHALLENGE_MOVIE_BUFFER_SIZE 0x400000

// .text:0x00037630 size:0x3A0 mapped:0x806766C4
void challenge_playMovie2Task(void) {
    MovieWork *work = &movieWork;
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;

    switch (item->phase) {
    case CHALLENGE_MOVIE_PHASE_SETUP:
        menuWork->movieFrame = 0;
        menuWork->movieTicks = 0;
        menuWork->movieCueIndex = 0;
        menuWork->movieCueActive = FALSE;
        saveMenuHeapMarks();
        work->decoder = _OSAllocFromHeap(0x20, CHALLENGE_MOVIE_DECODER_SIZE);
        memset(work->decoder, 0, CHALLENGE_MOVIE_DECODER_SIZE);
        work->bufSize = CHALLENGE_MOVIE_BUFFER_SIZE;
        work->buf = _OSAllocFromHeap(0x20, CHALLENGE_MOVIE_BUFFER_SIZE);
        movie_init(work->buf, work->bufSize);
        item->phase++;
        break;
    case CHALLENGE_MOVIE_PHASE_OPEN:
        if (movie_open(&movie2FileDescriptor, work->decoder, 1, 0)) {
            setActiveDecoder(work->decoder);
            item->phase++;
        }
        break;
    case CHALLENGE_MOVIE_PHASE_START:
        if (movie_isOpen()) {
            u32 size = movie_getWorkSize(work->decoder);
            work->unkC = _OSAllocFromHeap(0x20, size);
            movie_setWorkBuffer(work->decoder, work->unkC);
            movie_play(work->decoder, 1);
            item->phase++;
        }
        break;
    case CHALLENGE_MOVIE_PHASE_PLAY: {
        if (moviePressedButtons() & PAD_BUTTON_START) {
            work->skipped = TRUE;
            movie_stop(work->decoder);
            item->phase++;
        } else {
            menuWork->movieTicks += 1;
            movie_update();
            if (movie_lastDecodeOk() == 1) {
                menuWork->movieFrame += 1;
                if (menuWork->movieFrame == CURRENT_MOVIE_CUE.startFrame && menuWork->movieCueActive == FALSE &&
                    CURRENT_MOVIE_CUE.startFrame != -1) {
                    menuWork->captionText = CURRENT_MOVIE_CUE.value;
                    menuWork->movieCueActive = TRUE;
                    SHOW_GROUP(OPENING_GROUP_TEXT_0) = TRUE;
                } else if (menuWork->movieFrame == CURRENT_MOVIE_CUE.endFrame && menuWork->movieCueActive == TRUE &&
                           CURRENT_MOVIE_CUE.startFrame != -1) {
                    HIDE_GROUP(OPENING_GROUP_TEXT_0) = TRUE;
                    menuWork->movieCueIndex += 1;
                    menuWork->movieCueActive = FALSE;
                }
            }
            if (movie_isStopped(work->decoder)) {
                item->phase++;
            }
        }
        break;
    }
    case CHALLENGE_MOVIE_PHASE_CLOSE:
        if (movie_isStopped(work->decoder)) {
            setActiveDecoder(0);
            movie_close(work->decoder);
            movie_quit();
            item->phase++;
        }
        break;
    case CHALLENGE_MOVIE_PHASE_FINISH:
        restoreMenuHeapMarks();
        currentDrawingItem->currentDrawingItem->state = SCENE_STATE_DONE;
        removeCurrentDrawingItem();
        item->phase = CHALLENGE_MOVIE_PHASE_SETUP;
        break;
    }
}

// .text:0x00037460 size:0x1D0 mapped:0x806764F4
void challenge_playMovie3Task(void) {
    MovieWork *work = &movieWork;
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;

    switch (item->phase) {
    case CHALLENGE_MOVIE_PHASE_SETUP:
        saveMenuHeapMarks();
        work->decoder = _OSAllocFromHeap(0x20, CHALLENGE_MOVIE_DECODER_SIZE);
        memset(work->decoder, 0, CHALLENGE_MOVIE_DECODER_SIZE);
        work->bufSize = CHALLENGE_MOVIE_BUFFER_SIZE;
        work->buf = _OSAllocFromHeap(0x20, CHALLENGE_MOVIE_BUFFER_SIZE);
        movie_init(work->buf, work->bufSize);
        item->phase++;
        break;
    case CHALLENGE_MOVIE_PHASE_OPEN:
        if (movie_open(&movie3FileDescriptor, work->decoder, 1, 0)) {
            setActiveDecoder(work->decoder);
            item->phase++;
        }
        break;
    case CHALLENGE_MOVIE_PHASE_START:
        if (movie_isOpen()) {
            u32 size = movie_getWorkSize(work->decoder);
            work->unkC = _OSAllocFromHeap(0x20, size);
            movie_setWorkBuffer(work->decoder, work->unkC);
            movie_play(work->decoder, 1);
            item->phase++;
        }
        break;
    case CHALLENGE_MOVIE_PHASE_PLAY:
        movie_update();
        if (movie_isStopped(work->decoder)) {
            item->phase++;
        }
        break;
    case CHALLENGE_MOVIE_PHASE_CLOSE:
        if (movie_isStopped(work->decoder)) {
            setActiveDecoder(0);
            movie_close(work->decoder);
            movie_quit();
            item->phase++;
        }
        break;
    case CHALLENGE_MOVIE_PHASE_FINISH:
        restoreMenuHeapMarks();
        currentDrawingItem->currentDrawingItem->state = SCENE_STATE_DONE;
        removeCurrentDrawingItem();
        item->phase = CHALLENGE_MOVIE_PHASE_SETUP;
        break;
    }
}
