#define REP_HEADER_DATA_FN getRepHeaderData_rep7BA0
#define SQRT2_LINKAGE static
#include "debug/movie_player.h"
#include "header_rep_data.h"
#include "main/system/scene_task_list.h"
#include "main/system/memory_stack.h"
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "stl/mem.h"
#include "main/file/assets.h"

typedef struct RepLoadState {
    /* 0x00 */ u32 bufSize;
    /* 0x04 */ void *buf;
    /* 0x08 */ void *scratch;
    /* 0x0C */ void *ctx;
} RepLoadState;

typedef struct RepScene {
    /* 0x00 */ void (*func)(void);
    /* 0x04 */ struct DrawingSceneStruct *prev;
    /* 0x08 */ struct DrawingSceneStruct *next;
    /* 0x0C */ struct DrawingSceneStruct *parent;
    /* 0x10 */ s16 state;
    /* 0x12 */ u16 priority;
    /* 0x14 */ u8 step;
    /* 0x15 */ u8 index;
} RepScene;

u32 movie1FileDescriptorDebug[][4] = {
    {ASSET_MOVIE_MOVIE1},
};
// Zero-filled and never referenced by code; part of this file's .data.
u32 lbl_1_data_112E8[6] = {0};
extern MemoryStack g_System;

extern s32 movie_update(void);
extern void movie_init(void *buf, u32 size);
extern s32 movie_getWorkSize(void *ctx);
extern void movie_open(void *desc, void *ctx, s32 a, s32 b);
extern s32 movie_isOpen(void);
extern void movie_setWorkBuffer(void *ctx, void *mem);
extern void movie_play(void *ctx, s32 a);
extern void movie_stop(void *ctx);
extern s32 movie_isStopped(void *ctx);
extern void movie_close(void *ctx);
extern void movie_quit(void);

RepLoadState gMoviePlayer;


// .text:0x0002852C size:0x60
void moviePlayer_init(void) {
    RepScene *scene = (RepScene *)currentDrawingItem;

    setMemoryStackLo(g_System.hi);
    scene->step = 0;
    scene->index = 0;
    currentDrawingItem->func = moviePlayer_select;
}

// .text:0x000284A8 size:0x84
void moviePlayer_select(void) {
    E(u16, INPUT_BUTTON) input = *(u16 *)((u8 *)&g_PadInput + 4);
    RepScene *scene = (RepScene *)currentDrawingItem;

    if (input & (INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) {
        scene->index ^= 1;
    } else if (input & INPUT_BUTTON_A) {
        scene->step = 0;
        currentDrawingItem->func = moviePlayer_play;
    } else if (input & INPUT_BUTTON_B) {
        scene->parent->state = 1;
        removeCurrentDrawingItem();
    }
}

// .text:0x000282F4 size:0x1B4
void moviePlayer_play(void) {
    RepLoadState *st = &gMoviePlayer;
    RepScene *scene = (RepScene *)currentDrawingItem;
    s32 size;

    switch (scene->step) {
    case 0:
        st->ctx = _OSAllocFromHeap(0x20, 0x1C0);
        memset(st->ctx, 0, 0x1C0);
        st->bufSize = 0x400000;
        st->buf = _OSAllocFromHeap(0x20, 0x400000);
        movie_init(st->buf, st->bufSize);
        scene->step++;
        break;
    case 1:
        movie_open(movie1FileDescriptorDebug[scene->index], st->ctx, 1, 0);
        scene->step++;
    case 2:
        if (movie_isOpen() != 0) {
            size = movie_getWorkSize(st->ctx);
            st->scratch = _OSAllocFromHeap(0x20, size);
            movie_setWorkBuffer(st->ctx, st->scratch);
            movie_play(st->ctx, 1);
            scene->step++;
        }
        break;
    case 3:
        if (g_PadInput[0].trg & INPUT_BUTTON_B) {
            movie_stop(st->ctx);
            scene->step++;
        }
    case 4:
        if (movie_isStopped(st->ctx) != 0) {
            movie_close(st->ctx);
            movie_quit();
            setMemoryStackLo(g_System.hi);
            scene->step = 0;
            currentDrawingItem->func = moviePlayer_select;
        } else {
            movie_update();
        }
        break;
    }
}
