#include <string.h>
#include "mssbTypes.h"
#include "game/match_setup/match_loading.h"
#include "Dolphin/vi.h"
#include "main/ui/spani_default.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x800204cc.h"
#include "musyx/musyx.h"
#include "main/text/text.h"
#include "main/system/sub.h"
#include "Dolphin/GX/GXFifo.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXLight.h"
#include "Dolphin/GX/GXTev.h"
#include "Dolphin/GX/GXFrameBuffer.h"
#include "Dolphin/GX/GXTransform.h"
#include "Dolphin/GX/GXPixel.h"
#include "main/file/dvd_cancel.h"
#include "main/file/assets.h"
#include "main/system/system_state.h"

// .text 0x80069B68-0x8006C0D0: one translation unit by its literal pool (docs/splits.md,
// 2026-11-20). The title / boot-sequence scenes.

extern u8 g_FileLoader[];

/* Audio group load request (the layout requestAudioGroupLoad takes). */
typedef struct BootAudioRequest {
    /* 0x0 */ s32 fileIndex;
    /* 0x4 */ void (*onLoaded)(struct BootAudioRequest*);
    /* 0x8 */ void* status;
} BootAudioRequest;

void pushTitleSoundGroup(BootAudioRequest* request);

/* 608x448 render modes: interlaced double-field and progressive. */
struct _GXRenderModeObj videoModeInterlaced = {
    VI_TVMODE_NTSC_INT, 608, 448, 448, 27, 16, 666, 448, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    8, 8, 10, 12, 10, 8, 8,
};

struct _GXRenderModeObj videoModeProgressive = {
    VI_TVMODE_NTSC_PROG, 608, 448, 448, 27, 16, 666, 448, VI_XFBMODE_SF, GX_FALSE, GX_FALSE,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    0, 0, 21, 22, 21, 0, 0,
};

MatchFileDescriptor BootSequenceFiles[1] = {
    { ASSET_MOVIE_MOVIE1 },
};

/* The logo texture file (loaded by bootScenes_load). */
MatchFileDescriptor bootScreensFileDescriptor = { ASSET_TEX_BOOT_SCREENS_HEALTH_WARNING_NINTENDO_LOGO };

MatchFileDescriptor titleScreenTexturesFileDescriptor = { ASSET_TEX_TITLE_SCREEN_LOGO_AND_ARTWORK };

UIRecordDescriptor titleScreenUIRecords[4] = {
    { 0, 1, { 0 }, 0xFFFFFFFF, 2, 20, UI_NO_PARENT, 0x16, { 0 }, 1, 0 },
    { 0, 0, { 0 }, 0xFFFFFFFF, 3, 20, 0, 0x16, { 0 }, 1, 1 },
    { 0, 2, { 0 }, 0xFFFFFFFF, 3, 2, 0, 0x16, { 0 }, 1, 1 },
    { UI_DESC_END },
};

UIRecordDescriptor demoOverlayUIRecords[2] = {
    { 0, 3, { 0 }, 0xFFFFFFFF, 3, 1, UI_NO_PARENT, 0x16, { 0 }, 0, 0 },
    { UI_DESC_END },
};

BootAudioRequest titleSoundGroupRequest = { 0x2F, pushTitleSoundGroup, NULL };

s32 attractPlaysDemoNext = TRUE;
GXColor bootClearColor = { 0, 0, 0, 0 };

const struct _GXRenderModeObj* currentVideoMode;
DrawingSceneStruct* demoOverlayScene;

void demoOverlay_showWhenRunning(void);
void titleScreenUITask(void);
void updateFileLoadQueue(void);
void enableReset(void);
void setBlackScreenCallback(void (*func)(void));
void fn_800A7F10(void);
void bootScenes_draw(void* rec);
void bootScenes_drawHealthWarning(u32 a, u32 b, f32 alphaA, u32 c, f32 alphaB);

void bootScenes_drawLastLogo(u32 a, u32 b, f32 alpha);
void bootScenes_drawCenteredLogo(u32 a, u32 b, f32 alpha);
void bootScenes_drawRedLogo(u32 a, u32 b, f32 alpha);
void addDrawCallback(s32 arg0, void* arg1);
void* _OSAllocFromHeap(s32 alignment, s32 size);
void movie_init(void* a, void* b);
BOOL movie_open(void* src, void* dec, u8 a, u8 b);
void setActiveDecoder(void* arg);
BOOL movie_isOpen(void);
u32 movie_getWorkSize(void* dec);
void movie_setWorkBuffer(void* dec, u8* base);
void movie_play(void* dec, u8 flag);
BOOL movie_isStopped(void* dec);
void movie_close(void* dec);
void movie_quit(void);
void movie_stop(void* dec);
void movie_update(void);
void freeMemoryBlock(void* block);
void bootScenes_updateTitleScreen(void);
void initBootSequence(void);
void popSoundGroupChecked(void);
void freeAudioFile(s32 arg);
void freeAlignedMemoryBlock(void* arg);
extern u8 lbl_8037169C[];
extern u8 menuFxVolumes[];
void* allocateAlignedMemoryBlock(s32 align, s32 size);
void* ARAMTransfer(void* file, s32 arg1, s32 arg2, s32 arg3);
void requestAudioGroupLoad(void* arg);
void fn_80035750(void* buffer, void* textures, s32 id);
void convertTextureHeader(void* tex);
void bootScenes_updateLogos(void);
void bootScenes_updateHealthWarning(void);
void setBootVideoMode(BOOL widescreen);
extern u8 drawBufferIndex;

// One queued draw for bootScenes_draw, which picks the routine by mode.
typedef struct BootFadeRecord {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ void (*draw)(void*);
    /* 0x08 */ s32 mode;
    /* 0x0C */ u32 texA;
    /* 0x10 */ u32 texB;
    /* 0x14 */ u32 texC;
    /* 0x18 */ f32 alphaA;
    /* 0x1C */ f32 alphaB;
} BootFadeRecord;

// The scene item keeps one record per drawBufferIndex slot at +0x18.
#define BOOT_FADE_REC(it) (*(BootFadeRecord**)((it) + 0x18) + drawBufferIndex)

#define BOOT_ORTHO(t, b, l, r, n, f)       \
    do {                                   \
        Mtx ident;                         \
        Mtx44 proj;                        \
        PSMTXIdentity(ident);              \
        C_MTXOrtho(proj, t, b, l, r, n, f); \
        GXSetProjection(proj, 1);          \
        GXLoadPosMtxImm(ident, 0);         \
        GXSetCurrentMtx(0);                \
    } while (0)

#define BOOT_REC(n) ((UIRecord*)graphicsRelatedArray[((MenuScene*)item)->firstHandle + (n)].object)

#define BOOT_FADE_SETUP(m, extra)                                  \
    do {                                                           \
        BOOT_FADE_REC(it)->mode = (m);                             \
        BOOT_FADE_REC(it)->texA = **(u32**)(it + 0x14);            \
        BOOT_FADE_REC(it)->texB = (extra);                         \
        BOOT_FADE_REC(it)->alphaA = (f32)it[0x38] / 30.0f;         \
        BOOT_FADE_REC(it)->unk0 = 0;                               \
        BOOT_FADE_REC(it)->draw = bootScenes_draw;                     \
        addDrawCallback(0, BOOT_FADE_REC(it));                         \
    } while (0)

BOOL loadTitleScreenTextures(void) {
    if (diskReadRelated(&titleScreenTexturesFileDescriptor, 0x16)) {
        demoOverlayScene = insertSceneTask(demoOverlay_showWhenRunning, currentDrawingItem->priority);
        addGraphicsElementToScene(demoOverlayScene, demoOverlayUIRecords);
        g_System.demoState = DEMO_STATE_NONE;
        return TRUE;
    }
    return FALSE;
}

void bootScenes_drawHealthWarning(u32 a, u32 b, f32 alphaA, u32 c, f32 alphaB) {
    const struct _GXRenderModeObj* rm = &videoModeInterlaced;
    f32 ca;
    f32 cb;

    GXSetDispCopySrc(0, 0, ((u16*)rm)[2], ((u16*)rm)[3]);
    GXSetDispCopyDst(((u16*)rm)[2], ((u16*)rm)[3]);
    GXSetDispCopyYScale((f32)((u16*)rm)[4] / (f32)((u16*)rm)[3]);
    GXSetScissor(0, 0, 0x260, 0x1C0);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture((TextureBody*)(a + b * 0x20 + 4), 0, 0);
    SetDisplayStateTexture((TextureBody*)(a + c * 0x20 + 4), 1, 1);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 2, 0);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(0xC, 1);
    GXSetVtxAttrFmt(0, 0xC, 1, 5, 0);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 0xD, 1, 0, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetChanCtrl(5, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(2);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOrder(1, 0, 0, 5);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
    GXSetTevColorOp(0, 0, 0, 0, 1, 1);
    GXSetTevAlphaIn(0, 7, 7, 7, 5);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 1);
    GXSetTevColorIn(1, 2, 0xA, 8, 0xF);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(1, 4, 7, 7, 7);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetNumTevStages(2);
    GXBegin(0x80, 0, 4);
    ca = 255.0f * alphaA;
    GXPosition3s16(0, 0, 0);
    GXColor1u32(0);
    GXColor4u8(ca, ca, ca, 0xFF);
    GXTexCoord2s8(0, 0);
    GXPosition3s16(0x260, 0, 0);
    GXColor1u32(0);
    GXColor4u8(ca, ca, ca, 0xFF);
    GXTexCoord2s8(1, 0);
    GXPosition3s16(0x260, 0x1C0, 0);
    GXColor1u32(0);
    GXColor4u8(ca, ca, ca, 0xFF);
    GXTexCoord2s8(1, 1);
    GXPosition3s16(0, 0x1C0, 0);
    GXColor1u32(0);
    GXColor4u8(ca, ca, ca, 0xFF);
    GXTexCoord2s8(0, 1);
    GXSetTevOrder(1, 0, 1, 5);
    GXBegin(0x80, 0, 4);
    cb = 255.0f * alphaB;
    GXPosition3s16(0, 0x167, 0);
    GXColor1u32(0);
    GXColor4u8(cb, cb, cb, 0xFF);
    GXTexCoord2s8(0, 0);
    GXPosition3s16(0x260, 0x167, 0);
    GXColor1u32(0);
    GXColor4u8(cb, cb, cb, 0xFF);
    GXTexCoord2s8(1, 0);
    GXPosition3s16(0x260, 0x197, 0);
    GXColor1u32(0);
    GXColor4u8(cb, cb, cb, 0xFF);
    GXTexCoord2s8(1, 1);
    GXPosition3s16(0, 0x197, 0);
    GXColor1u32(0);
    GXColor4u8(cb, cb, cb, 0xFF);
    GXTexCoord2s8(0, 1);
}

void bootScenes_drawLastLogo(u32 a, u32 b, f32 alpha) {
    const struct _GXRenderModeObj* rm = &videoModeInterlaced;
    f32 c;

    GXSetDispCopySrc(0, 0, ((u16*)rm)[2], ((u16*)rm)[3]);
    GXSetDispCopyDst(((u16*)rm)[2], ((u16*)rm)[3]);
    GXSetDispCopyYScale((f32)((u16*)rm)[4] / (f32)((u16*)rm)[3]);
    GXSetScissor(0, 0, 0x260, 0x1C0);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture((TextureBody*)(a + b * 0x20 + 4), 0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 2, 0);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 0xD, 1, 0, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorIn(0, 0xA, 0xF, 0xF, 0xF);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 4, 7, 7, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetNumTevStages(1);
    GXBegin(0x80, 0, 4);
    c = 255.0f * alpha;
    GXPosition3s16(0xBD, 0x96, 0);
    GXColor4u8(c, c, c, 0xFF);
    GXTexCoord2s8(0, 0);
    GXPosition3s16(0x1A5, 0x96, 0);
    GXColor4u8(c, c, c, 0xFF);
    GXTexCoord2s8(1, 0);
    GXPosition3s16(0x1A5, 0x106, 0);
    GXColor4u8(c, c, c, 0xFF);
    GXTexCoord2s8(1, 1);
    GXPosition3s16(0xBD, 0x106, 0);
    GXColor4u8(c, c, c, 0xFF);
    GXTexCoord2s8(0, 1);
}

void bootScenes_drawCenteredLogo(u32 a, u32 b, f32 alpha) {
    const struct _GXRenderModeObj* rm = &videoModeInterlaced;
    s32 halfW;
    s32 halfH;
    f32 c;

    GXSetDispCopySrc(0, 0, ((u16*)rm)[2], ((u16*)rm)[3]);
    GXSetDispCopyDst(((u16*)rm)[2], ((u16*)rm)[3]);
    GXSetDispCopyYScale((f32)((u16*)rm)[4] / (f32)((u16*)rm)[3]);
    GXSetScissor(0, 0, 0x260, 0x1C0);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture((TextureBody*)((u8*)a + b * 0x20 + 4), 0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 2, 0);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 0xD, 1, 0, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetNumTevStages(1);
    halfW = (u32)*(u16*)(a + b * 0x20 + 0xE) >> 1;
    halfH = (u32)*(u16*)(a + b * 0x20 + 0xC) >> 1;
    GXBegin(0x80, 0, 4);
    c = 255.0f * alpha;
    GXPosition3s16(0x130 - halfW, 0xE0 - halfH, 0);
    GXColor4u8(c, c, c, 0xFF);
    GXTexCoord2s8(0, 0);
    GXPosition3s16(0x130 + halfW, 0xE0 - halfH, 0);
    GXColor4u8(c, c, c, 0xFF);
    GXTexCoord2s8(1, 0);
    GXPosition3s16(0x130 + halfW, 0xE0 + halfH, 0);
    GXColor4u8(c, c, c, 0xFF);
    GXTexCoord2s8(1, 1);
    GXPosition3s16(0x130 - halfW, 0xE0 + halfH, 0);
    GXColor4u8(c, c, c, 0xFF);
    GXTexCoord2s8(0, 1);
}

void bootScenes_drawRedLogo(u32 a, u32 b, f32 alpha) {
    const struct _GXRenderModeObj* rm = &videoModeInterlaced;
    f32 c;

    GXSetDispCopySrc(0, 0, ((u16*)rm)[2], ((u16*)rm)[3]);
    GXSetDispCopyDst(((u16*)rm)[2], ((u16*)rm)[3]);
    GXSetDispCopyYScale((f32)((u16*)rm)[4] / (f32)((u16*)rm)[3]);
    GXSetScissor(0, 0, 0x260, 0x1C0);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture((TextureBody*)(a + b * 0x20 + 4), 0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 2, 0);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(0xC, 1);
    GXSetVtxAttrFmt(0, 0xC, 1, 5, 0);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 0xD, 1, 0, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetChanCtrl(5, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(2);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOrder(1, 0, 0, 5);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
    GXSetTevColorOp(0, 0, 0, 0, 1, 1);
    GXSetTevAlphaIn(0, 7, 7, 7, 5);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 1);
    GXSetTevColorIn(1, 2, 0xA, 8, 0xF);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(1, 4, 7, 7, 7);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetNumTevStages(2);
    GXBegin(0x80, 0, 4);
    c = 220.0f * alpha;
    GXPosition3s16(0x75, 0x9A, 0);
    GXColor1u32(0);
    GXColor4u8(c, 0, 0, 0xFF);
    GXTexCoord2s8(0, 0);
    GXPosition3s16(0x1ED, 0x9A, 0);
    GXColor1u32(0);
    GXColor4u8(c, 0, 0, 0xFF);
    GXTexCoord2s8(1, 0);
    GXPosition3s16(0x1ED, 0x102, 0);
    GXColor1u32(0);
    GXColor4u8(c, 0, 0, 0xFF);
    GXTexCoord2s8(1, 1);
    GXPosition3s16(0x75, 0x101, 0);
    GXColor1u32(0);
    GXColor4u8(c, 0, 0, 0xFF);
    GXTexCoord2s8(0, 1);
}

void bootScenes_draw(void* recArg) {
    u8* rec = (u8*)recArg;

    switch (*(s32*)(rec + 8)) {
    case 0:
        BOOT_ORTHO(-23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        bootScenes_drawHealthWarning(*(u32*)(rec + 0xC), *(u32*)(rec + 0x10), *(f32*)(rec + 0x18), *(u32*)(rec + 0x14), *(f32*)(rec + 0x1C));
        break;
    case 1:
        BOOT_ORTHO(-23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        bootScenes_drawRedLogo(*(u32*)(rec + 0xC), *(u32*)(rec + 0x10), *(f32*)(rec + 0x18));
        break;
    case 2:
        BOOT_ORTHO(0.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        bootScenes_drawCenteredLogo(*(u32*)(rec + 0xC), *(u32*)(rec + 0x10), *(f32*)(rec + 0x18));
        break;
    case 3:
        BOOT_ORTHO(0.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        bootScenes_drawLastLogo(*(u32*)(rec + 0xC), *(u32*)(rec + 0x10), *(f32*)(rec + 0x18));
        break;
    case 4:
        BOOT_ORTHO(0.0f, 448.0f, 0.0f, 640.0f, 0.0f, 1.0f);
        gOz_GXSetTexture(4, 0, 0);
        GXBegin(0x80, 0, 4);
        GXPosition3f32(0.0f, 0.0f, -0.5f);
        GXColor4u8(0, 0, 0, (u8)(255.0f * *(f32*)(rec + 0x18) / 30.0f));
        GXPosition3f32(640.0f, 0.0f, -0.5f);
        GXColor4u8(0, 0, 0, (u8)(255.0f * *(f32*)(rec + 0x18) / 30.0f));
        GXPosition3f32(640.0f, 448.0f, -0.5f);
        GXColor4u8(0, 0, 0, (u8)(255.0f * *(f32*)(rec + 0x18) / 30.0f));
        GXPosition3f32(0.0f, 448.0f, -0.5f);
        GXColor4u8(0, 0, 0, (u8)(255.0f * *(f32*)(rec + 0x18) / 30.0f));
        break;
    }
}

void bootScenes_removeWhenDone(void) {
    if (((u8*)currentDrawingItem)[0x3B] == 0) {
        removeCurrentDrawingItem();
    }
}

void initBootSequence(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8* it = (u8*)item;
    s16 state = *(s16*)(it + 0x34);

    switch (state) {
    case 0:
        it[0x38] = 0;
        *(s16*)(it + 0x36) = 0;
        *(void**)(it + 0x1C) = _OSAllocFromHeap(0x20, 0x1C0);
        memset(*(void**)(it + 0x1C), 0, 0x1C0);
        *(void**)(it + 0x20) = _OSAllocFromHeap(0x20, 0x400000);
        movie_init(*(void**)(it + 0x20), (void*)0x400000);
        *(s16*)(it + 0x34) = *(s16*)(it + 0x34) + 1;
        break;
    case 1:
        if (movie_open(BootSequenceFiles, *(void**)(it + 0x1C), 0, 0)) {
            setActiveDecoder(*(void**)(it + 0x1C));
            *(s16*)(it + 0x34) = *(s16*)(it + 0x34) + 1;
        }
        break;
    case 2:
        if (movie_isOpen()) {
            u32 size = movie_getWorkSize(*(void**)(it + 0x1C));
            *(void**)(it + 0x24) = _OSAllocFromHeap(0x20, size);
            movie_setWorkBuffer(*(void**)(it + 0x1C), *(u8**)(it + 0x24));
            movie_play(*(void**)(it + 0x1C), 1);
            *(s16*)(it + 0x34) = *(s16*)(it + 0x34) + 1;
        }
        break;
    case 3:
        if (*(u16*)((u8*)&g_PadInput + 4) & 0x1000) {
            *(s16*)(it + 0x34) = 5;
            break;
        }
    case 4:
        if (movie_isStopped(*(void**)(it + 0x1C))) {
            setActiveDecoder(NULL);
            movie_close(*(void**)(it + 0x1C));
            movie_quit();
            freeMemoryBlock(*(void**)(it + 0x24));
            freeMemoryBlock(*(void**)(it + 0x20));
            freeMemoryBlock(*(void**)(it + 0x1C));
            *(s16*)(it + 0x34) = 0;
            ((u8*)currentDrawingItem)[0x3B] = 0;
            currentDrawingItem->func = bootScenes_updateTitleScreen;
            return;
        }
        break;
    case 5:
        if (++it[0x38] == 0x1E) {
            movie_stop(*(void**)(it + 0x1C));
            *(s16*)(it + 0x34) = 4;
        }
        break;
    }

    if (*(s16*)(it + 0x34) >= 3) {
        movie_update();
    }
    if (it[0x38] != 0) {
        BOOT_FADE_REC(it)->mode = 4;
        BOOT_FADE_REC(it)->alphaA = (f32)it[0x38];
        BOOT_FADE_REC(it)->unk0 = 0;
        BOOT_FADE_REC(it)->draw = bootScenes_draw;
        addDrawCallback(0xE, BOOT_FADE_REC(it));
    }
}

void titleScreenUITask(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8* parent = (u8*)item->currentDrawingItem;
    s32 i;
    s32 vol;
    u32 h;

    switch (*(s16*)(parent + 0x34)) {
    case 1:
        if (*(u16*)(parent + 0x36) != 0) {
            *(u16*)(parent + 0x36) = 0;
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
            BOOT_REC(0)->flags |= UI_FLAG_VISIBLE;
            BOOT_REC(1)->frame = 0;
            BOOT_REC(2)->frame = 0;
            BOOT_REC(1)->flags |= UI_FLAG_VISIBLE;
            BOOT_REC(2)->flags |= UI_FLAG_VISIBLE;
            BOOT_REC(1)->playMode = 0;
            BOOT_REC(2)->playMode = 0;
        } else if (lbl_8037169C[0x12] != 0) {
            BOOT_REC(1)->playMode = 1;
            BOOT_REC(2)->playMode = 1;
            parent[0x3C] = 8;
            *(u32*)(parent + 0x30) = sndFXStartEx(0x318, 0x6E, 0xFF, 0);
            *(u16*)(parent + 0x36) = 0x12C;
            *(s16*)(parent + 0x34) = *(s16*)(parent + 0x34) + 1;
        }
        break;
    case 2:
        if ((BOOT_REC(2)->frame >> 16) == 0x64) {
            *(s16*)(parent + 0x34) = *(s16*)(parent + 0x34) + 1;
        }
        break;
    case 3:
        if (*(u16*)((u8*)&g_PadInput + 2) & 0x1100) {
            for (i = 0; i < 4; i++) {
                if (*(u16*)((u8*)&g_PadInput + i * 0x20 + 2) & 0x1100) {
                    g_System.titlePort = i;
                    break;
                }
            }
            *(s16*)(parent + 0x34) = 4;
            sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
        } else if (sndFXCheck(*(u32*)(parent + 0x30)) == SND_ID_ERROR) {
            if (attractPlaysDemoNext != 0) {
                *(s16*)(parent + 0x34) = 6;
            } else {
                *(s16*)(parent + 0x34) = 5;
            }
            attractPlaysDemoNext = attractPlaysDemoNext ^ 1;
        }
        if (*(s16*)(parent + 0x34) != 3) {
            BOOT_REC(1)->playMode = 0;
            BOOT_REC(2)->playMode = 0;
            BOOT_REC(0)->frame = 0;
            BOOT_REC(0)->playMode = 1;
        }
        break;
    case 4:
    case 5:
    case 6:
        if (sndFXCheck(*(u32*)(parent + 0x30)) != SND_ID_ERROR) {
            if (((s8*)parent)[0x3C] > 0) {
                if (sndFXCtrl(*(u32*)(parent + 0x30), 7, (u8)((--((s8*)parent)[0x3C] * 0x6E) / 8)) != 0) {
                    break;
                }
            }
            if (((s8*)parent)[0x3C] >= 0) {
                ((s8*)parent)[0x3C] = -1;
                sndFXKeyOff(*(u32*)(parent + 0x30));
            }
        }
        if ((BOOT_REC(0)->frame >> 16) == 0x14) {
            removeGraphicsElementFromScene(item);
            switch (*(s16*)(parent + 0x34)) {
            case 4:
                popSoundGroupChecked();
                freeAudioFile(0x2F);
                freeAlignedMemoryBlock(*(void**)(parent + 0x14));
                unregisterObjectByID(0x16);
                freeAlignedMemoryBlock(*(void**)(parent + 0x28));
                freeAlignedMemoryBlock(*(void**)(parent + 0x18));
                parent[0x3B] = 2;
                break;
            case 5:
                parent[0x3B] = 1;
                break;
            case 6:
                popSoundGroupChecked();
                freeAudioFile(0x2F);
                popSoundGroupChecked();
                freeAudioFile(0x25);
                freeAlignedMemoryBlock(*(void**)(parent + 0x14));
                unregisterObjectByID(0x16);
                freeAlignedMemoryBlock(*(void**)(parent + 0x28));
                freeAlignedMemoryBlock(*(void**)(parent + 0x18));
                parent[0x3B] = 3;
                break;
            }
            removeCurrentDrawingItem();
        }
        break;
    }
}

void bootScenes_updateTitleScreen(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    DrawingSceneStruct* node;

    if (g_FileLoader[0x1E9] == 0 && *(s16*)((u8*)item + 0x34) != 6) {
        updateFileLoadQueue();
    }

    switch (*(s16*)((u8*)item + 0x34)) {
    case 0:
        if (item->state != 0) {
            node = insertSceneTask(titleScreenUITask, currentDrawingItem->priority);
            addGraphicsElementToScene(node, titleScreenUIRecords);
            changeScene(SCENE_TRANSITION_FADE_OUT, 0);
            ((u8*)item)[0x38] = 0;
            *(s16*)((u8*)item + 0x36) = 1;
            *(s16*)((u8*)item + 0x34) = *(s16*)((u8*)item + 0x34) + 1;
        }
        break;
    case 5:
        if (((u8*)currentDrawingItem)[0x3B] != 0) {
            *(s16*)((u8*)item + 0x34) = 0;
            currentDrawingItem->func = initBootSequence;
        }
        break;
    case 4:
    case 6:
        if (((u8*)currentDrawingItem)[0x3B] != 0) {
            *(s16*)((u8*)item + 0x34) = 0;
            currentDrawingItem->func = bootScenes_removeWhenDone;
        }
        break;
    }
}

void bootScenes_updateLogos(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8* it = (u8*)item;
    BOOL flag = TRUE;
    s16 state = *(s16*)(it + 0x34);

    switch (state) {
    case 0:
        enableReset();
        g_System.resetAllowed = 1;
    case 3:
    case 6:
        if (++it[0x38] == 0x1E) {
            *(s16*)(it + 0x36) = 0x3C;
            (*(s16*)(it + 0x34))++;
        }
        break;
    case 1:
    case 4:
    case 7:
        if (*(u16*)(it + 0x36) != 0) {
            *(u16*)(it + 0x36) = *(u16*)(it + 0x36) - 1;
        } else {
            (*(s16*)(it + 0x34))++;
        }
        break;
    case 8:
        flag = FALSE;
    case 2:
    case 5:
        if (it[0x38] != 0) {
            it[0x38]--;
            flag = TRUE;
        } else if (state != 8 || g_DiskLoader.loadStatus.bytes[1] == 1) {
            (*(s16*)(it + 0x34))++;
        }
        break;
    }

    if (flag) {
        updateFileLoadQueue();
    }
    if (*(s16*)(it + 0x34) == 9) {
        *(s16*)(it + 0x36) = 0;
        *(s16*)(it + 0x34) = 0;
        setBlackScreenCallback(fn_800A7F10);
        currentDrawingItem->func = initBootSequence;
    } else {
        switch (*(s16*)(it + 0x34)) {
        case 6:
        case 7:
        case 8:
            BOOT_FADE_SETUP(3, 0);
            break;
        case 3:
        case 4:
        case 5:
            BOOT_FADE_SETUP(2, 2);
            break;
        case 0:
        case 1:
        case 2:
            BOOT_FADE_SETUP(1, 1);
            break;
        }
    }
}

void bootScenes_updateHealthWarning(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8* it = (u8*)item;

    updateFileLoadQueue();
    switch (*(s16*)(it + 0x34)) {
    case 0:
        if (++it[0x38] == 0x1E) {
            *(u16*)(it + 0x36) = 0x5A;
            *(s16*)(it + 0x34) = *(s16*)(it + 0x34) + 1;
        }
        break;
    case 1:
        if ((*(u16*)(it + 0x36))-- == 0) {
            enableReset();
            g_System.resetAllowed = 1;
            *(u16*)(it + 0x36) = 0xD98;
            *(s16*)(it + 0x34) = *(s16*)(it + 0x34) + 1;
        }
        break;
    case 2:
    case 3:
        if (*(s16*)(it + 0x34) == 2 && ++it[0x39] == 0x1E) {
            *(s16*)(it + 0x34) = 3;
        } else if (*(s16*)(it + 0x34) == 3 && --it[0x39] == 0) {
            *(s16*)(it + 0x34) = 2;
        }
        if (--*(u16*)(it + 0x36) == 0 || *(u16*)&g_PadInput != 0) {
            *(s16*)(it + 0x34) = 4;
        }
        break;
    case 4:
        if (--it[0x38] == 0) {
            *(s16*)(it + 0x34) = 0;
            currentDrawingItem->func = bootScenes_updateLogos;
        }
        break;
    }

    BOOT_FADE_REC(it)->mode = 0;
    BOOT_FADE_REC(it)->texA = **(u32**)(it + 0x14);
    BOOT_FADE_REC(it)->texB = 6;
    BOOT_FADE_REC(it)->alphaA = (f32)it[0x38] / 30.0f;
    BOOT_FADE_REC(it)->texC = 7;
    BOOT_FADE_REC(it)->alphaB = ((f32)it[0x39] / 30.0f) * (f32)it[0x38] / 30.0f;
    BOOT_FADE_REC(it)->unk0 = 0;
    BOOT_FADE_REC(it)->draw = bootScenes_draw;
    addDrawCallback(0, BOOT_FADE_REC(it));
}

void bootScenes_load(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8* it = (u8*)item;
    u8* p;

    switch (*(s16*)(it + 0x34)) {
    case 0:
        if ((it[0x3A] = lbl_8037169C[0x13]) != 0) {
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
        }
        GXSetCopyClear(bootClearColor, 0xFFFFFF);
        *(u16*)(it + 0x36) = 0;
        *(void**)(it + 0x18) = allocateAlignedMemoryBlock(0x20, 0x40);
        *(void**)(it + 0x28) = allocateAlignedMemoryBlock(0x20, titleScreenTexturesFileDescriptor._4 & 0x0FFFFFFF);
        ARAMTransfer(&titleScreenTexturesFileDescriptor, *(s32*)(it + 0x28), 0, 0);
        *(s16*)(it + 0x34) = *(s16*)(it + 0x34) + 1;
    case 1:
        if (g_DiskLoader.loadStatus.bytes[1] == 1) {
            p = *(u8**)(it + 0x28);
            *(u32*)p = *(u32*)p + (u32)p;
            p = *(u8**)(it + 0x28);
            *(u32*)(p + 4) = *(u32*)(p + 4) + (u32)p;
            fn_80035750(*(void**)(*(u8**)(it + 0x28) + 4), *(void**)*(u8**)(it + 0x28), 0x16);
            *(void**)(it + 0x14) = allocateAlignedMemoryBlock(0x20, bootScreensFileDescriptor._4 & 0x0FFFFFFF);
            ARAMTransfer(&bootScreensFileDescriptor, *(s32*)(it + 0x14), 0, 0);
            *(s16*)(it + 0x34) = *(s16*)(it + 0x34) + 1;
        }
        break;
    case 2:
        if (*(u16*)(it + 0x36) != 0) {
            *(u16*)(it + 0x36) = *(u16*)(it + 0x36) - 1;
            break;
        }
        if (it[0x3A] != 0 && lbl_8037169C[0x12] == 0) {
            break;
        }
        if (g_DiskLoader.loadStatus.bytes[1] != 1) {
            break;
        }
        if (g_System.bootEntry == BOOT_ENTRY_COLD || g_System.bootEntry == BOOT_ENTRY_RESET) {
            setBlackScreenCallback((void (*)(void))setBootVideoMode);
        }
        titleSoundGroupRequest.status = currentDrawingItem;
        requestAudioGroupLoad(&titleSoundGroupRequest);
        p = *(u8**)(it + 0x14);
        *(u32*)p = *(u32*)p + (u32)p;
        convertTextureHeader(*(void**)*(u8**)(it + 0x14));
        *(s16*)(it + 0x34) = 0;
        it[0x38] = 0;
        it[0x39] = 0;
        switch (g_System.bootEntry) {
        case 0:
            currentDrawingItem->func = bootScenes_updateHealthWarning;
            break;
        case 1:
            currentDrawingItem->func = bootScenes_updateLogos;
            break;
        case 2:
            currentDrawingItem->func = bootScenes_updateTitleScreen;
            break;
        }
        break;
    }
}

void setBootVideoMode(BOOL widescreen) {
    if (widescreen) {
        currentVideoMode = &videoModeProgressive;
    } else {
        currentVideoMode = &videoModeInterlaced;
    }
    VIConfigure(currentVideoMode);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();
}

DrawingSceneStruct* startBootScenes(void) {
    return insertSceneTask(bootScenes_load, currentDrawingItem->priority);
}
