#define SQRT2_LINKAGE static
#include "game/stadium/sta_c4.h"
#define REP_HEADER_DATA_FN getRepHeaderData_sta_c4
#include "header_rep_data.h"
#include "game/stadium/stadium_framework.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "Dolphin/stl.h"
#include "Dolphin/rand.h"
#include "C3/control.h"
#include "C3/actor.h"
#include "stl/math.h"
#include "game/stadium/stadium_star.h"
#include "game/stadium/sta_c0.h"
#include "game/sound/m_sound.h"
#include "musyx/musyx.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "main/system/sub.h"
#include "main/model/actor_util.h"
#include "main/effects/particle_effects.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x80034e20.h"
#include "main/graphics/screen_capture.h"
#include "main/graphics/File_0x80052734.h"
#include "main/system/memory_stack.h"
#include "main/system/scene_task_list.h"
#include "C3/actor/act.h"
#include "C3/actor/actorAnim.h"
#include "main/model/File_0x800bdc88.h"
#include "main/model/File_0x800bdd74.h"
#include "Dolphin/OS/OSCache.h"
#include "C3/actor.h"
#include "C3/anim.h"
#include "C3/skinning.h"
#include "C3/light/light.h"
#include "main/model/File_0x800bd478.h"
#include "HugeAnimStruct.h"

// The kinds of block the garden places; `variant` is the kind a block turns
// into when hit (a mystery block rolls one at load).
typedef enum _GARDEN_BLOCK_TYPE {
    GARDEN_BLOCK_BRICK = 0,
    GARDEN_BLOCK_USED = 1,
    GARDEN_BLOCK_NOTE = 2,
    GARDEN_BLOCK_MYSTERY = 3,
    GARDEN_BLOCK_SHADOW = 4,
    GARDEN_BLOCK_DEBRIS = 5,
    GARDEN_BLOCK_FOUNTAIN = 6,
    GARDEN_BLOCK_FOUNTAIN_FX = 7,
    GARDEN_BLOCK_RANDOM = 8,
} GARDEN_BLOCK_TYPE;

#define GARDEN_BLOCK_COUNT 52
#define GARDEN_DEBRIS_COUNT 9
#define GARDEN_HIT_FX_COUNT 6
#define GARDEN_CROWD_SEAT_COUNT 32
#define GARDEN_CROWD_ALT_SEAT_COUNT 16

// The actor table: one model per kind of block, then the debris and the fountain.
#define GARDEN_ACTOR_FIRST_DEBRIS 5
#define GARDEN_ACTOR_FOUNTAIN 14
#define GARDEN_ACTOR_FOUNTAIN_FX 15
#define GARDEN_ACTOR_COUNT 16

// The crowd data after the last saved object, see loadPeachGarden.
#define GARDEN_CROWD_SIZE                                                                      \
    (2 * sizeof(StadiumCrowdAnim) + GARDEN_CROWD_SEAT_COUNT * sizeof(StadiumCrowdSeat) +       \
     GARDEN_CROWD_ALT_SEAT_COUNT * sizeof(StadiumCrowdSeat) + sizeof(StadiumCrowdTextureSwap))

typedef enum _HIT_FX_STATE {
    HIT_FX_IDLE,
    HIT_FX_START,
    HIT_FX_PLAYING,
} HIT_FX_STATE;

typedef struct _GardenSprayParticle {
    /*0x00*/ struct _GardenSprayParticle* next;
    /*0x04*/ Vec pos;
    /*0x10*/ Vec vel;
    /*0x1C*/ u8 _1C[0x38 - 0x1C];
    /*0x38*/ f32 sizeA;
    /*0x3C*/ f32 sizeB;
    /*0x40*/ u8 color[3];
    /*0x43*/ u8 alpha;
    /*0x44*/ u8 _44[4];
    /*0x48*/ s16 age;
    /*0x4A*/ s16 lifetime;
    /*0x4C*/ u8 _4C;
    /*0x4D*/ u8 _4D;
    /*0x4E*/ u8 _4E;
    /*0x4F*/ u8 index;
} GardenSprayParticle; // size: 0x50

typedef struct _GardenSprayEmitter {
    /*0x00*/ u8 _00[0x0C];
    /*0x0C*/ GardenSprayParticle* particles;
    /*0x10*/ u32 texture;
} GardenSprayEmitter;

// One entry of the block placement table.
typedef struct _GardenBlockPlacement {
    /*0x00*/ f32 x;
    /*0x04*/ f32 y;
    /*0x08*/ f32 z;
    /*0x0C*/ f32 rotation;
    /*0x10*/ E(u8, GARDEN_BLOCK_TYPE) type;
    /*0x11*/ u8 shown;
    /*0x12*/ u8 group;
    /*0x13*/ E(u8, GARDEN_BLOCK_TYPE) variant;
} GardenBlockPlacement; // size: 0x14

// Block view of a stadiumObjectCollision.objects[] entry.
typedef struct _GardenBlockObj {
    /*0x00*/ u8 _00[0x74];
    /*0x74*/ ACTActor* actor;
    /*0x78*/ u8 _78[0x9C - 0x78];
    /*0x9C*/ f32 debrisFrame;
    /*0xA0*/ u8 index;
    /*0xA1*/ E(u8, GARDEN_BLOCK_TYPE) type;
    /*0xA2*/ E(u8, GARDEN_BLOCK_TYPE) variant;
    /*0xA3*/ u8 frame;
} GardenBlockObj;

// The fountain object reuses variant/frame as its water-texture scroll state.
#define fountainScroll variant

// Drawing-script node that pushes a hit block along the ball's path.
typedef struct _GardenKnockNode {
    /*0x00*/ u8 _00[0x10];
    /*0x10*/ s16 state;
    /*0x12*/ u16 priority;
    /*0x14*/ Vec normal;
    /*0x20*/ Vec displacement;
    /*0x2C*/ s32 objIndex;
    /*0x30*/ u8 phase;
} GardenKnockNode;

// Drawing-script node that re-enables a hit block's depth fade after a delay.
typedef struct _GardenTimerNode {
    /*0x00*/ u8 _00[0x10];
    /*0x10*/ s16 timer;
    /*0x12*/ u16 priority;
    /*0x14*/ StadiumObject* obj;
} GardenTimerNode;

typedef struct _GardenHitFxScene {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
} GardenHitFxScene;

typedef void (*GardenHitFn)(int idx, int arg1, void* hit);

extern UIRecordDescriptor peachGardenRecords[];
extern void fn_80035750(void* a, void* b, int c);
extern void fn_8003403C(f32 w, f32 h);
extern void worldToScreen(f32 x, f32 y, f32 z, s16* outX, s16* outY);
extern void addDrawCallback(s32 arg0, void* arg1);

typedef struct _GardenCameraSlot {
    /*0x00*/ u32 _00;
    /*0x04*/ void (*draw)(void* view);
    /*0x08*/ u8 _08[0x30];
    /*0x38*/ Mtx mtx;
    /*0x68*/ u8 _68[4];
} GardenCameraSlot; // size: 0x6C

static GardenHitFn blockHitFuncs[4] = { peachGarden_onHitBrickBlock, peachGarden_onHitUsedBlock, peachGarden_onHitNoteBlock, peachGarden_onHitMysteryBlock };

// One entry per stadium object, indexed by object number. The loader builds
// 16 blocks, 9 debris pieces (from the first DEBRIS entry), then at the SHADOW
// entry one shadow object per block, placed from that block's entry, and
// plain objects after that, with the fountain first. The rest of the table
// is zero. Both the loader and the collision builder walk all
// GARDEN_BLOCK_COUNT objects, so their last two reads go past the end into
// gardenFileTypes and the first camera slot.
static GardenBlockPlacement blocks[50] = {
    { -12.0f, -12.0f, 55.0f, 350.0f, GARDEN_BLOCK_MYSTERY, 1, 1, GARDEN_BLOCK_RANDOM },
    { 12.0f, -12.0f, 55.0f, 10.0f, GARDEN_BLOCK_MYSTERY, 1, 1, GARDEN_BLOCK_RANDOM },
    { -20.0f, -9.0f, 73.0f, 350.0f, GARDEN_BLOCK_MYSTERY, 1, 1, GARDEN_BLOCK_RANDOM },
    { 20.0f, -9.0f, 73.0f, 10.0f, GARDEN_BLOCK_MYSTERY, 1, 1, GARDEN_BLOCK_RANDOM },
    { -25.0f, -9.0f, 45.0f, 320.0f, GARDEN_BLOCK_MYSTERY, 1, 2, GARDEN_BLOCK_RANDOM },
    { -51.0f, -9.0f, 65.0f, 315.0f, GARDEN_BLOCK_NOTE, 1, 2, GARDEN_BLOCK_RANDOM },
    { -39.0f, -10.0f, 52.0f, 315.0f, GARDEN_BLOCK_NOTE, 1, 3, GARDEN_BLOCK_RANDOM },
    { -30.0f, -12.0f, 62.0f, 325.0f, GARDEN_BLOCK_USED, 1, 3, GARDEN_BLOCK_RANDOM },
    { 25.0f, -9.0f, 45.0f, 40.0f, GARDEN_BLOCK_MYSTERY, 1, 4, GARDEN_BLOCK_RANDOM },
    { 51.0f, -9.0f, 65.0f, 45.0f, GARDEN_BLOCK_NOTE, 1, 4, GARDEN_BLOCK_RANDOM },
    { 39.0f, -10.0f, 52.0f, 45.0f, GARDEN_BLOCK_NOTE, 1, 5, GARDEN_BLOCK_RANDOM },
    { 30.0f, -12.0f, 62.0f, 35.0f, GARDEN_BLOCK_USED, 1, 5, GARDEN_BLOCK_RANDOM },
    { -29.0f, -9.0f, 26.0f, 265.0f, GARDEN_BLOCK_USED, 1, 6, GARDEN_BLOCK_RANDOM },
    { -39.0f, -10.0f, 36.0f, 265.0f, GARDEN_BLOCK_BRICK, 1, 6, GARDEN_BLOCK_RANDOM },
    { 29.0f, -9.0f, 26.0f, 85.0f, GARDEN_BLOCK_USED, 1, 7, GARDEN_BLOCK_RANDOM },
    { 39.0f, -10.0f, 36.0f, 85.0f, GARDEN_BLOCK_BRICK, 1, 7, GARDEN_BLOCK_RANDOM },
    { 0.0f, 0.0f, 0.0f, 0.0f, GARDEN_BLOCK_DEBRIS, 1, 9, GARDEN_BLOCK_RANDOM },
    { 0.0f, 0.0f, 0.0f, 0.0f, GARDEN_BLOCK_DEBRIS, 1, 9, GARDEN_BLOCK_RANDOM },
    { 0.0f, 0.0f, 0.0f, 0.0f, GARDEN_BLOCK_DEBRIS, 1, 9, GARDEN_BLOCK_RANDOM },
    { 0.0f, 0.0f, 0.0f, 0.0f, GARDEN_BLOCK_DEBRIS, 1, 9, GARDEN_BLOCK_RANDOM },
    { 0.0f, 0.0f, 0.0f, 0.0f, GARDEN_BLOCK_DEBRIS, 1, 9, GARDEN_BLOCK_RANDOM },
    { 0.0f, 0.0f, 0.0f, 0.0f, GARDEN_BLOCK_DEBRIS, 1, 9, GARDEN_BLOCK_RANDOM },
    { 0.0f, 0.0f, 0.0f, 0.0f, GARDEN_BLOCK_DEBRIS, 1, 9, GARDEN_BLOCK_RANDOM },
    { 0.0f, 0.0f, 0.0f, 0.0f, GARDEN_BLOCK_DEBRIS, 1, 9, GARDEN_BLOCK_RANDOM },
    { 0.0f, 0.0f, 0.0f, 0.0f, GARDEN_BLOCK_DEBRIS, 1, 9, GARDEN_BLOCK_RANDOM },
    { 0.0f, 0.0f, 0.0f, 0.0f, GARDEN_BLOCK_SHADOW, 1, 9, GARDEN_BLOCK_RANDOM },
};

static u8 gardenFileTypes[] = {
    STADIUM_FILE_TEXTURES,
    STADIUM_FILE_MODEL,      // brick block
    STADIUM_FILE_MODEL_ANIM, // brick debris
    STADIUM_FILE_MODEL,      // used block
    STADIUM_FILE_MODEL,      // note block
    STADIUM_FILE_MODEL,      // mystery block
    STADIUM_FILE_MODEL,      // block shadow
    STADIUM_FILE_MODEL,      // fountain
    STADIUM_FILE_MODEL,      // fountain effect
    STADIUM_FILE_COLLISION,  // brick block
    STADIUM_FILE_COLLISION,  // used block
    STADIUM_FILE_COLLISION,  // note block
    STADIUM_FILE_COLLISION,  // mystery block
    STADIUM_FILE_MORPH,      // fountain effect
    STADIUM_FILE_MORPH_TRACKS,
    STADIUM_FILE_OTHER, // hit effect textures
    STADIUM_FILE_OTHER, // hit effect layout
};

static GardenCameraSlot poolDrawTasks[2] = {
    { 2, peachGarden_drawFountainPool },
    { 2, peachGarden_drawFountainPool },
};

static Vec poolRimPoints[21] = {
    { 1.2209f, -0.1f, 67.7082f },
    { -1.2209f, -0.1f, 67.7082f },
    { -3.5431f, -0.1f, 66.9536f },
    { -5.5184f, -0.1f, 65.5184f },
    { -6.9536f, -0.1f, 63.5431f },
    { -7.7082f, -0.1f, 61.2209f },
    { -7.7082f, -0.1f, 58.7791f },
    { -6.9536f, -0.1f, 56.4569f },
    { -5.5184f, -0.1f, 54.4816f },
    { -3.5431f, -0.1f, 53.0464f },
    { -1.2209f, -0.1f, 52.2918f },
    { 1.2209f, -0.1f, 52.2918f },
    { 3.5431f, -0.1f, 53.0464f },
    { 5.5184f, -0.1f, 54.4816f },
    { 6.9536f, -0.1f, 56.4569f },
    { 7.7082f, -0.1f, 58.7791f },
    { 7.7082f, -0.1f, 61.2209f },
    { 6.9536f, -0.1f, 63.5431f },
    { 5.5184f, -0.1f, 65.5184f },
    { 3.5431f, -0.1f, 66.9536f },
    { 0.0f, -0.1f, 60.0f },
};

static u8 poolWedges[20][3] = {
    { 0x14, 0x13, 0 },
    { 0x14, 1, 2 },
    { 0x14, 0x10, 0x11 },
    { 0x14, 0xC, 0xD },
    { 0x14, 5, 6 },
    { 0x14, 0x12, 0x13 },
    { 0x14, 3, 4 },
    { 0x14, 0xE, 0xF },
    { 0x14, 0xA, 0xB },
    { 0x14, 7, 8 },
    { 0x14, 0x11, 0x12 },
    { 0x14, 8, 9 },
    { 0x14, 2, 3 },
    { 0x14, 0xB, 0xC },
    { 0x14, 0, 1 },
    { 0x14, 9, 0xA },
    { 0x14, 0xF, 0x10 },
    { 0x14, 6, 7 },
    { 0x14, 4, 5 },
    { 0x14, 0xD, 0xE },
};

static const Vec sprayOrigin = {0.0f, 0.5f, 60.0f};

static s32 lbl_3_bss_B668[4];
static u8 emitterPaused;
static u32 sprayTexture;
static GXTexObj noiseTexObj;
static u8* noiseTex;
static u8 debrisSlots[GARDEN_DEBRIS_COUNT];
static u16 firstDebrisObj;
static GardenHitFxScene* hitFxScene;
static E(u8, HIT_FX_STATE) hitFxState[GARDEN_HIT_FX_COUNT];
static Vec hitFxPos[GARDEN_HIT_FX_COUNT];
static u8 hitFxTeardown;
static StadiumObjectEffect fountainEffect;
static int emitterID;
static u8 lbl_3_bss_B570;

static inline void gardenActSetFrame(ACTActor* act, f32 frame) {
    act->frame = frame;
    act->framePending = 1;
}

static inline void gardenActSetSpeed(ACTActor* act, f32 speed) {
    act->speed = speed;
    act->speedPending = 1;
}

static inline BOOL gardenGfxFinished(UIRecord* obj) {
    return obj->unk69[0] == 2 ? TRUE : FALSE;
}

// .text:0x000FBCD0 size:0x88 mapped:0x8073AD64
void peachGarden_preUpdate(void) {
    updateGameStatusFlag();
    if (g_GameLogic.bOD_framesInLiveBallScene >= 0) {
        PSMTXCopy(getCameraByMode(0)->view, poolDrawTasks[drawBufferIndex].mtx);
        addDrawCallback(1, &poolDrawTasks[drawBufferIndex]);
    }
}

// .text:0x000FBBA0 size:0x130 mapped:0x8073AC34
void peachGarden_loadTexture(TextureBody* info) {
    GXTlutObj tlut;
    GXTexObj tex;

    if (info->tlut != NULL) {
        GXInitTexObjCI(&tex, info->pixels, info->width, info->height, info->gxFormat, info->wrapS, info->wrapT,
                       info->minLOD != info->maxLOD, 0);
        GXInitTlutObj(&tlut, info->tlut, info->tlutFormat, info->tlutEntries);
        GXLoadTlut(&tlut, 0);
    } else {
        GXInitTexObj(&tex, info->pixels, info->width, info->height, info->gxFormat, info->wrapS, info->wrapT,
                     info->minLOD != info->maxLOD);
    }
    GXInitTexObjLOD(&tex, info->minFilter, info->magFilter, info->minLOD, info->maxLOD, info->lodBias, GX_DISABLE,
                    GX_DISABLE, GX_ANISO_1);
    GXLoadTexObj(&tex, GX_TEXMAP0);
}

// .text:0x000FB3D8 size:0x7C8 mapped:0x8073A46C
void peachGarden_drawFountainPool(void* view) {
    f32 ringUV[21 * 2];
    Vec diff;
    Vec step;
    TextureBody* tex;
    f32* uv;
    Vec* pos;
    s32 n;
    MtxPtr mtx;
    camera_803c639c_s* camera;
    f32 minY;
    f32 minX;
    f32 maxY;
    f32 maxX;
    f32 y;
    f32 x;
    s32 b;
    s32 i;
    s32 j;
    s32 c;

    fn_8003A144();
    uv = _OSAllocFromHeap(4, 420 * (2 * sizeof(f32) + sizeof(Vec)));
    pos = (Vec*)(uv + 420 * 2);
    n = 0;
    for (i = 0; i < 21; i++) {
        if (i == 20) {
            continue;
        }
        PSVECSubtract(&poolRimPoints[i], &poolRimPoints[20], &diff);
        for (j = 1; j <= 20; j++) {
            PSVECScale(&diff, j / 22.0f, &step);
            PSVECAdd(&poolRimPoints[20], &step, &pos[n]);
            n++;
        }
    }

    camera = getCameraByMode(0);
    mtx = ((GardenCameraSlot*)view)->mtx;
    fn_800245EC(camera, mtx, poolRimPoints, ringUV, 21, 1);
    fn_800245EC(getCameraByMode(0), mtx, pos, uv, 400, 1);

    minY = minX = 16777215.0f;
    maxY = maxX = -minX;
    for (i = 0; i < 800; i += 2) {
        x = uv[i];
        if (minX > x) {
            minX = x;
        }
        if (maxX < x) {
            maxX = x;
        }
        y = uv[i + 1];
        if (minY > y) {
            minY = y;
        }
        if (maxY < y) {
            maxY = y;
        }
    }
    maxX -= minX;
    maxY -= minY;
    maxX = 0.005f * maxX;
    maxY = 0.005f * maxY;
    for (i = 0; i < 800; i += 2) {
        uv[i] += maxX * (rand() % 256) / 256.0f - 0.0025f;
        uv[i + 1] += maxY * (rand() % 256) / 256.0f - 0.0025f;
    }

    tex = returnTexture();
    peachGarden_loadTexture(tex);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    for (i = 0; i < 20; i++) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 43);
        GXPosition3f32(poolRimPoints[poolWedges[i][0]].x, 0.01f + poolRimPoints[poolWedges[i][0]].y,
                       poolRimPoints[poolWedges[i][0]].z);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(ringUV[poolWedges[i][0] * 2], ringUV[poolWedges[i][0] * 2 + 1]);
        b = poolWedges[i][1];
        c = poolWedges[i][2];
        for (j = 0; j < 20; j++) {
            GXPosition3f32(pos[b * 20 + j].x, 0.01f + pos[b * 20 + j].y, pos[b * 20 + j].z);
            GXColor1u32(0xFFFFFFFF);
            GXTexCoord2f32(uv[(b * 20 + j) * 2], uv[(b * 20 + j) * 2 + 1]);
            GXPosition3f32(pos[c * 20 + j].x, 0.01f + pos[c * 20 + j].y, pos[c * 20 + j].z);
            GXColor1u32(0xFFFFFFFF);
            GXTexCoord2f32(uv[(c * 20 + j) * 2], uv[(c * 20 + j) * 2 + 1]);
        }
        GXPosition3f32(poolRimPoints[b].x, 0.01f + poolRimPoints[b].y, poolRimPoints[b].z);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(ringUV[b * 2], ringUV[b * 2 + 1]);
        GXPosition3f32(poolRimPoints[c].x, 0.01f + poolRimPoints[c].y, poolRimPoints[c].z);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(ringUV[c * 2], ringUV[c * 2 + 1]);
    }
    freeMemoryBlock(uv);
}

// .text:0x000FA58C size:0xE4C mapped:0x80739620
void loadPeachGarden(void** files) {
    StadiumCrowdTextureSwap* wave;
    GardenBlockPlacement* cfg;
    s32 j;
    StadiumObject* o;
    GardenBlockObj* b;
    StadiumObject* f;
    u32* ids;
    s32 size;
    s32 i;
    s32 k;
    s32 nDebris;
    s32 fountainIdx;
    BOOL shadowsDone;

    fountainIdx = 0;
    stadiumObjectCollision.preUpdateFunc =
        g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES ? NULL : peachGarden_preUpdate;
    stadiumObjectCollision.updateFunc = peachGarden_updateFountainSound;
    emitterPaused = TRUE;
    ids = stadiumObjectCollision.fileEntryIndices = _OSAllocFromHeap(4, 17 * sizeof(u32));
    processStadiumFileObjects(gardenFileTypes, sizeof(gardenFileTypes), (u8*)files, ids);
    sprayTexture = (u32)files[0];
    fn_80035750(files[ids[16]], files[ids[15]], 5);
    hitFxScene = (GardenHitFxScene*)insertSceneTask(peachGarden_updateHitFx, 2);
    addGraphicsElementToScene((DrawingSceneStruct*)hitFxScene, peachGardenRecords);

    hugeAnimStruct.actorTables[3] = ActorObjectInitTable(GARDEN_ACTOR_COUNT);
    animateBallRelated(hugeAnimStruct.actorTables[3], GARDEN_BLOCK_BRICK, GARDEN_BLOCK_BRICK, files[ids[1]], 0, 0);
    animateBallRelated(hugeAnimStruct.actorTables[3], GARDEN_BLOCK_USED, GARDEN_BLOCK_USED, files[ids[3]], 0, 0);
    animateBallRelated(hugeAnimStruct.actorTables[3], GARDEN_BLOCK_NOTE, GARDEN_BLOCK_NOTE, files[ids[4]], 0, 0);
    animateBallRelated(hugeAnimStruct.actorTables[3], GARDEN_BLOCK_MYSTERY, GARDEN_BLOCK_MYSTERY, files[ids[5]], 0, 0);
    animateBallRelated(hugeAnimStruct.actorTables[3], GARDEN_BLOCK_SHADOW, GARDEN_BLOCK_SHADOW, files[ids[6]], 0, 0);
    for (i = 0; i < GARDEN_DEBRIS_COUNT; i++) {
        animateBallRelated(hugeAnimStruct.actorTables[3], i + GARDEN_ACTOR_FIRST_DEBRIS, i + GARDEN_ACTOR_FIRST_DEBRIS, files[ids[2]], (int)files[ids[2] + 2], 0);
        actorSetAnimBank(&hugeAnimStruct.actorTables[3]->entries[i + GARDEN_ACTOR_FIRST_DEBRIS], (u32)files[ids[2] + 2]);
        hugeAnimStruct.actorTables[3]->entries[i + GARDEN_ACTOR_FIRST_DEBRIS].animPending = FALSE;
    }
    animateBallRelated(hugeAnimStruct.actorTables[3], GARDEN_ACTOR_FOUNTAIN, GARDEN_ACTOR_FOUNTAIN, files[ids[7]], 0, 0);
    animateBallRelated(hugeAnimStruct.actorTables[3], GARDEN_ACTOR_FOUNTAIN_FX, GARDEN_ACTOR_FOUNTAIN_FX, files[ids[8]], 0, 0);
    stadiumObjectCollision.propCount = GARDEN_ACTOR_COUNT;
    for (i = 0; i < GARDEN_ACTOR_COUNT; i++) {
        storeActorDrawArgs(&hugeAnimStruct.actorTables[3]->entries[i], 4, stadiumObjectCollision.lights[0],
                    stadiumObjectCollision.lights[1], stadiumObjectCollision.lights[2],
                    stadiumObjectCollision.lights[3]);
    }
    if (files[ids[13]] != NULL) {
        adjustInternalPointers(files[ids[13]]);
        ACTActorRelated(files[ids[13]], &hugeAnimStruct.actorTables[3]->entries[GARDEN_ACTOR_FOUNTAIN_FX]);
        fountainEffect.header = files[ids[14]];
        actRelated(files[ids[13]], &fountainEffect);
        actorRelated(&fountainEffect, 0, 0);
    }

    size = GARDEN_BLOCK_COUNT * sizeof(StadiumObject) + (g_d_GameSettings.miniGameStadiumIndicator == 0 ? GARDEN_CROWD_SIZE : 0);
    stadiumObjectCollision.objectCount = GARDEN_BLOCK_COUNT;
    stadiumObjectCollision.objects = _OSAllocFromHeap(0x20, size);
    memset(stadiumObjectCollision.objects, 0, size);
    stadiumObjectCollision.savedObjects = _OSAllocFromHeap(0x20, size);
    memset(stadiumObjectCollision.savedObjects, 0, size);
    if (g_d_GameSettings.miniGameStadiumIndicator == 0) {
        stadiumObjectCollision.crowd = (StadiumCrowdAnim*)(stadiumObjectCollision.savedObjects + GARDEN_BLOCK_COUNT);
        stadiumObjectCollision.crowdAlt = stadiumObjectCollision.crowd + 1;
        stadiumObjectCollision.crowd->fans = (u8*)(stadiumObjectCollision.crowdAlt + 1);
        stadiumObjectCollision.crowdAlt->fans = stadiumObjectCollision.crowd->fans + GARDEN_CROWD_SEAT_COUNT * sizeof(StadiumCrowdSeat);
        stadiumObjectCollision.crowdTextureSwap = (StadiumCrowdTextureSwap*)(stadiumObjectCollision.crowdAlt->fans + GARDEN_CROWD_ALT_SEAT_COUNT * sizeof(StadiumCrowdSeat));
    } else {
        stadiumObjectCollision.crowd = NULL;
        stadiumObjectCollision.crowdAlt = NULL;
        stadiumObjectCollision.crowdTextureSwap = NULL;
    }

    o = stadiumObjectCollision.objects;
    b = (GardenBlockObj*)o;
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES) {
        nDebris = 0;
        shadowsDone = FALSE;
        firstDebrisObj = 0xFFFF;
        for (j = 0; j < GARDEN_BLOCK_COUNT; j++) {
            b->index = j;
            cfg = &blocks[j];
            if (cfg->type == GARDEN_BLOCK_DEBRIS) {
                b->type = cfg->type;
                if (firstDebrisObj == 0xFFFF) {
                    firstDebrisObj = j;
                }
                debrisSlots[nDebris] = 0xFF;
                nDebris++;
                // BUG: j is the object number (16 to 24), so this points past the end of the actor table.
                // Harmless: peachGarden_onHitBrickBlock sets the model before the piece is shown.
                o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[j + GARDEN_ACTOR_FIRST_DEBRIS];
                o->triangles = NULL;
                o->callback = NULL;
                o->func = NULL;
                o->isVisible = 0;
                o->hasCollision = 0;
                o->fadeByDepth = 0;
                ((Control*)o)->type = 0;
            } else if (shadowsDone) {
                b->type = GARDEN_BLOCK_BRICK;
                b->variant = GARDEN_BLOCK_BRICK;
                o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[GARDEN_BLOCK_BRICK];
                o->triangles = files[ids[9]];
                o->callback = NULL;
                o->func = NULL;
                o->isVisible = 0;
                o->hasCollision = 0;
                o->fadeByDepth = 1;
                ((Control*)o)->type = 0;
                CTRLSetTranslation((Control*)o, 0.0f, 0.0f, 0.0f);
                CTRLSetRotation((Control*)o, 0.0f, 0.0f, 0.0f);
            } else if (shadowsDone = (cfg->type == GARDEN_BLOCK_SHADOW)) {
                for (k = 0; k < firstDebrisObj; k++) {
                    b->type = GARDEN_BLOCK_BRICK;
                    b->variant = GARDEN_BLOCK_BRICK;
                    o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[GARDEN_BLOCK_SHADOW];
                    o->triangles = NULL;
                    o->callback = NULL;
                    o->func = NULL;
                    o->isVisible = blocks[k].shown;
                    o->hasCollision = 0;
                    ((Control*)o)->type = 0;
                    CTRLSetTranslation((Control*)o, blocks[k].x, -0.02f, blocks[k].z);
                    CTRLSetRotation((Control*)o, 0.0f, blocks[k].rotation, 0.0f);
                    o->alpha = 0xFF;
                    o->fadeByDepth = 0;
                    o->preDraw = NULL;
                    o->effect = NULL;
                    o->animActive = 0;
                    o->animIndex = -1;
                    o->drawPass = 1;
                    j++;
                    b = (GardenBlockObj*)++o;
                }
                fountainIdx = j;
                j--;
                o--;
            } else {
                b->type = cfg->type;
                b->variant = cfg->variant;
                if (b->type == GARDEN_BLOCK_MYSTERY) {
                    if (b->variant == GARDEN_BLOCK_RANDOM) {
                        b->variant = rand() % 3;
                    }
                } else if (b->type == GARDEN_BLOCK_BRICK &&
                           b->variant == GARDEN_BLOCK_RANDOM) {
                    b->variant = rand() % 3;
                } else {
                    b->variant = b->type;
                }
                o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[b->type];
                o->triangles = files[ids[b->variant + 9]];
                o->callback = NULL;
                o->func = (int (*)(int, int, void*))blockHitFuncs[b->type];
                o->isVisible = cfg->shown;
                o->hasCollision = o->isVisible && o->triangles != NULL;
                ((Control*)o)->type = 0;
                CTRLSetTranslation((Control*)o, cfg->x, cfg->y, cfg->z);
                CTRLSetRotation((Control*)o, 0.0f, cfg->rotation, 0.0f);
                o->fadeByDepth = 1;
            }
            o->alpha = 0xFF;
            o->preDraw = NULL;
            o->effect = NULL;
            o->animActive = 0;
            o->animIndex = -1;
            o->drawPass = 1;
            b = (GardenBlockObj*)++o;
        }
    }

    f = &stadiumObjectCollision.objects[fountainIdx];
    ((GardenBlockObj*)f)->index = 0x33;
    ((GardenBlockObj*)f)->type = GARDEN_BLOCK_FOUNTAIN;
    ((GardenBlockObj*)f)->variant = 10;
    peachGarden_spawnFountainSpray();
    f->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[GARDEN_ACTOR_FOUNTAIN];
    f->triangles = NULL;
    f->callback = (void (*)(StadiumObject*))peachGarden_updateFountain;
    f->func = NULL;
    f->isVisible = 1;
    f->hasCollision = f->isVisible && f->triangles != NULL;
    ((Control*)f)->type = 0;
    CTRLSetTranslation((Control*)f, 0.0f, 0.0f, 0.0f);
    CTRLSetRotation((Control*)f, 0.0f, 0.0f, 0.0f);
    f->fadeByDepth = 1;
    f->alpha = 0xFF;
    f->preDraw = (void (*)(StadiumObject*))peachGarden_setupFountainWarp;
    f->effect = NULL;
    f->animActive = 0;
    f->animIndex = -1;
    f->drawPass = 1;
    peachGarden_initNoiseTexture();

    f++;
    ((GardenBlockObj*)f)->index = 0x33;
    ((GardenBlockObj*)f)->type = GARDEN_BLOCK_FOUNTAIN_FX;
    f->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[GARDEN_ACTOR_FOUNTAIN_FX];
    f->triangles = NULL;
    f->callback = NULL;
    f->func = NULL;
    f->isVisible = 1;
    f->hasCollision = f->isVisible && f->triangles != NULL;
    ((Control*)f)->type = 0;
    CTRLSetTranslation((Control*)f, 0.0f, -0.01f, 0.0f);
    CTRLSetRotation((Control*)f, 0.0f, 0.0f, 0.0f);
    f->fadeByDepth = 1;
    f->alpha = 0xFF;
    f->preDraw = NULL;
    f->effect = &fountainEffect;
    f->animActive = 0;
    f->animIndex = -1;
    f->drawPass = 1;

    if (g_d_GameSettings.miniGameStadiumIndicator == 0) {
        stadiumObjectCollision.crowd->frameSequence = crowdFrameSequence;
        stadiumObjectCollision.crowd->frameTiles = crowdFrameTiles;
        stadiumObjectCollision.crowd->srcTexture = (TextureBody*)g_StadiumDetails._00 + 3;
        stadiumObjectCollision.crowd->dstTexture = (TextureBody*)g_StadiumDetails._00 + 2;
        stadiumObjectCollision.crowd->fanCount = GARDEN_CROWD_SEAT_COUNT;
        stadiumObjectCollision.crowd->framesPerLoop = 6;
        stadiumObjectCollision.crowd->ticksPerFrame = 5;
        for (i = 0; i < GARDEN_CROWD_SEAT_COUNT; i++) {
            ((StadiumCrowdSeat*)stadiumObjectCollision.crowd->fans)[i].type = gardenCrowdSeats[i].type;
            if (gardenCrowdSeats[i].frame < 6) {
                ((StadiumCrowdSeat*)stadiumObjectCollision.crowd->fans)[i].frame = gardenCrowdSeats[i].frame;
            } else {
                ((StadiumCrowdSeat*)stadiumObjectCollision.crowd->fans)[i].frame = rand() % 6;
            }
            if (gardenCrowdSeats[i].phase < 5) {
                ((StadiumCrowdSeat*)stadiumObjectCollision.crowd->fans)[i].phase = gardenCrowdSeats[i].phase;
            } else {
                ((StadiumCrowdSeat*)stadiumObjectCollision.crowd->fans)[i].phase = rand() % stadiumObjectCollision.crowd->ticksPerFrame;
            }
        }
        stadiumObjectCollision.crowdAlt->frameSequence = crowdAltFrameSequence;
        stadiumObjectCollision.crowdAlt->frameTiles = crowdAltFrameTiles;
        stadiumObjectCollision.crowdAlt->srcTexture = (TextureBody*)g_StadiumDetails._00 + 5;
        stadiumObjectCollision.crowdAlt->dstTexture = (TextureBody*)g_StadiumDetails._00 + 4;
        stadiumObjectCollision.crowdAlt->fanCount = GARDEN_CROWD_ALT_SEAT_COUNT;
        stadiumObjectCollision.crowdAlt->framesPerLoop = 2;
        stadiumObjectCollision.crowdAlt->ticksPerFrame = 8;
        for (i = 0; i < GARDEN_CROWD_ALT_SEAT_COUNT; i++) {
            ((StadiumCrowdSeat*)stadiumObjectCollision.crowdAlt->fans)[i].type = gardenCrowdAltSeats[i].type;
            // BUG: both checks are reversed (compare the main crowd above), so the table's values, which
            // are all in range, are replaced by random ones.
            if (gardenCrowdAltSeats[i].frame >= 2) {
                ((StadiumCrowdSeat*)stadiumObjectCollision.crowdAlt->fans)[i].frame = gardenCrowdAltSeats[i].frame;
            } else {
                ((StadiumCrowdSeat*)stadiumObjectCollision.crowdAlt->fans)[i].frame = rand() % 6;
            }
            if (gardenCrowdAltSeats[i].phase >= 8) {
                ((StadiumCrowdSeat*)stadiumObjectCollision.crowdAlt->fans)[i].phase = gardenCrowdAltSeats[i].phase;
            } else {
                ((StadiumCrowdSeat*)stadiumObjectCollision.crowdAlt->fans)[i].phase = rand() % stadiumObjectCollision.crowdAlt->ticksPerFrame;
            }
        }
        setCrowdTextureSwapFunc((int)fanAnimationRelated);
        wave = stadiumObjectCollision.crowdTextureSwap;
        wave->textureRecords = g_StadiumDetails._00;
        wave->rowCount = 2;
        wave->cosAngle = cos(1.3962634801864624);
        wave->pattern[0] = 8;
        wave->pattern[1] = 2;
        wave->pattern[2] = 7;
        wave->pattern[3] = 4;
        wave->pattern[4] = 7;
        wave->pattern[5] = 4;
        wave->pattern[6] = 9;
        wave->pattern[7] = 2;
        wave->pattern[8] = 7;
        wave->pattern[9] = 10;
        wave->pattern[10] = 7;
        wave->pattern[11] = 4;
        wave->pattern[12] = 8;
        wave->pattern[13] = 2;
        wave->pattern[14] = 7;
        wave->pattern[15] = 4;
        wave->pattern[16] = 7;
        wave->pattern[17] = 4;
        wave->pattern[18] = 9;
        wave->pattern[19] = 2;
        wave->pattern[20] = 7;
        wave->pattern[21] = 10;
        wave->pattern[22] = 7;
        wave->pattern[23] = 4;
    }

    stadiumObjectCollision.hazardBoxes = NULL;
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES) {
        peachGarden_buildBoundingBoxes();
    }
    setStadiumCleanupFunc(peachGarden_cleanup);
}

// .text:0x000FA3C0 size:0x1CC mapped:0x80739454
void peachGarden_buildBoundingBoxes(void) {
    Mtx m;
    GardenBlockPlacement* cfg;
    StadiumObject* obj;
    s32 i;
    s32 j;
    s32 count;
    s32 off;

    i = stadiumObjectCollision.objectCount * sizeof(u16) +
        stadiumObjectCollision.objectCount * sizeof(s32) +
        stadiumObjectCollision.objectCount * sizeof(f32) +
        stadiumObjectCollision.objectCount * sizeof(Vec) * 2;
    if (stadiumObjectCollision.hazardBoxes == NULL) {
        stadiumObjectCollision.hazardBoxes = (VecSrcDst*)_OSAllocFromHeap(4, i);
        stadiumObjectCollision.boxObjectCounts = (s32*)(stadiumObjectCollision.hazardBoxes + stadiumObjectCollision.objectCount);
        stadiumObjectCollision.boxObjectIndices = (f32*)(stadiumObjectCollision.boxObjectCounts + stadiumObjectCollision.objectCount);
        stadiumObjectCollision.boxObjectStarts = (u16*)(stadiumObjectCollision.boxObjectIndices + stadiumObjectCollision.objectCount);
    }
    memset(stadiumObjectCollision.hazardBoxes, 0, i);
    count = 0;
    for (i = 0; i < 10; i++) {
        // BUG: reads element -1 of both arrays for the first box. Harmless: those are the ends of
        // the zeroed boxObjectIndices and hazardBoxes.
        off = stadiumObjectCollision.boxObjectStarts[count] =
            stadiumObjectCollision.boxObjectStarts[count - 1] + stadiumObjectCollision.boxObjectCounts[count - 1];
        initBoundingBoxLimits();
        cfg = blocks;
        for (j = 0; j < stadiumObjectCollision.objectCount; j++) {
            if (i == cfg[j].group && stadiumObjectCollision.objects[j].hasCollision) {
                ((s32*)stadiumObjectCollision.boxObjectIndices)[off] = j;
                off++;
                stadiumObjectCollision.boxObjectCounts[count]++;
                obj = &stadiumObjectCollision.objects[j];
                CTRLBuildMatrix((Control*)obj, m);
                transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
            }
        }
        if ((u32)stadiumObjectCollision.boxObjectCounts[count] != 0) {
            // The .src and .dst members give different code here.
            storeBoundingBoxCoordinates(&((Vec*)stadiumObjectCollision.hazardBoxes)[count * 2],
                                        &((Vec*)stadiumObjectCollision.hazardBoxes)[count * 2 + 1]);
            count++;
        }
    }
    stadiumObjectCollision.boundingBoxCount = count;
}

// .text:0x000F9E78 size:0x548 mapped:0x80738F0C
void peachGarden_onHitBrickBlock(int idx, int arg1, void* hit) {
    StadiumObject* o = &stadiumObjectCollision.objects[idx];
    int i;
    StadiumObject* d;
    ACTActor* act;
    GardenTimerNode* node;
    Vec pos;
    int collides;

    peachGarden_playBlockHitEffects((GardenBlockObj*)o);
    if (((GardenBlockObj*)o)->variant == GARDEN_BLOCK_BRICK) {
        for (i = 0; i < GARDEN_DEBRIS_COUNT; i++) {
            if (debrisSlots[i] == 0xFF) {
                d = &stadiumObjectCollision.objects[firstDebrisObj + i];
                d->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[i + GARDEN_ACTOR_FIRST_DEBRIS];
                d->triangles = NULL;
                d->callback = (void (*)(StadiumObject*))peachGarden_updateDebris;
                d->func = NULL;
                d->hasCollision = 0;
                d->isVisible = 1;
                ((ACTActor*)d->model)->boneParam = 2;
                gardenActSetFrame((ACTActor*)d->model, 0.0f);
                gardenActSetSpeed((ACTActor*)d->model, 1.0f);
                ((ACTActor*)d->model)->unk68 = 0;
                act = (ACTActor*)d->model;
                ACTSetAnimation(act->actor, act->anim, NULL, act->seqNum, 0.0f, act->blendTime);
                setActorAnimFrame(act->actor, act->frame);
                ACTSetSpeed(act->actor, act->speed);
                updateBoneParam(act->actor, act->boneParam & 1);
                ((GardenBlockObj*)d)->debrisFrame = 0.0f;
                ((Control*)d)->type = 0;
                CTRLSetTranslation((Control*)d, blocks[idx].x, blocks[idx].y, blocks[idx].z);
                CTRLSetRotation((Control*)d, 0.0f, blocks[idx].rotation, 0.0f);
                debrisSlots[i] = ((GardenBlockObj*)d)->index;
                break;
            }
        }
        o = &stadiumObjectCollision.objects[idx];
        o->model = NULL;
        o->triangles = NULL;
        o->callback = NULL;
        o->func = NULL;
        o->isVisible = 0;
        o->hasCollision = 0;
        if (inningSetting.starSkillsSetting) {
            CTRLGetTranslation((Control*)o, &pos.x, &pos.y, &pos.z);
            stadiumStarAwarded(pos.x, pos.y, pos.z);
        }
        stadiumObjectCollision.objects[firstDebrisObj + GARDEN_DEBRIS_COUNT + idx].isVisible = 0;
    } else {
        if (((GardenBlockObj*)o)->variant == GARDEN_BLOCK_NOTE) {
            peachGarden_startBlockKnock(idx, hit);
        }
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[((GardenBlockObj*)o)->variant];
        o->func = (int (*)(int, int, void*))blockHitFuncs[((GardenBlockObj*)o)->variant];
        collides = 0;
        if (o->isVisible && o->triangles != NULL) {
            collides = 1;
        }
        o->hasCollision = collides;
        o->fadeByDepth = 0;
        node = (GardenTimerNode*)insertSceneTask(peachGarden_restoreDepthFade, 0);
        node->timer = 90;
        node->obj = o;
    }
}

// .text:0x000F9D94 size:0xE4 mapped:0x80738E28
void peachGarden_updateDebris(GardenBlockObj* obj) {
    StadiumObject* o = (StadiumObject*)obj;
    ACTActor* act = obj->actor;
    int i;

    if (obj->debrisFrame >= ((ANIMBank*)act->anim)->animSequences->trackArray[act->seqNum].animTime) {
        o->isVisible = 0;
        o->model = NULL;
        o->triangles = NULL;
        o->callback = NULL;
        o->func = NULL;
        o->hasCollision = 0;
        for (i = 0; i < GARDEN_DEBRIS_COUNT; i++) {
            if (debrisSlots[i] == obj->index) {
                debrisSlots[i] = 0xFF;
                return;
            }
        }
    } else {
        AnimateActorBones(act->actor);
        obj->debrisFrame += 1.0f;
    }
}

// .text:0x000F9B9C size:0x1F8 mapped:0x80738C30
void peachGarden_onHitMysteryBlock(int idx, int arg1, void* hit) {
    StadiumObject* o = &stadiumObjectCollision.objects[idx];
    GardenTimerNode* node;
    int collides;

    ((GardenBlockObj*)o)->type = ((GardenBlockObj*)o)->variant;
    if (((GardenBlockObj*)o)->type == GARDEN_BLOCK_BRICK) {
        peachGarden_onHitBrickBlock(idx, arg1, hit);
    } else {
        if (((GardenBlockObj*)o)->type == GARDEN_BLOCK_NOTE) {
            peachGarden_startBlockKnock(idx, hit);
        }
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[((GardenBlockObj*)o)->variant];
        o->func = (int (*)(int, int, void*))blockHitFuncs[((GardenBlockObj*)o)->variant];
        collides = 0;
        if (o->isVisible && o->triangles != NULL) {
            collides = 1;
        }
        o->hasCollision = collides;
        o->func(idx, arg1, hit);
        o->fadeByDepth = 0;
        node = (GardenTimerNode*)insertSceneTask(peachGarden_restoreDepthFade, 0);
        node->timer = 90;
        node->obj = o;
    }
}

// .text:0x000F99F0 size:0x1AC mapped:0x80738A84
void peachGarden_onHitUsedBlock(int idx, int arg1, void* hit) {
    peachGarden_playBlockHitEffects((GardenBlockObj*)&stadiumObjectCollision.objects[idx]);
}

// .text:0x000F976C size:0x284 mapped:0x80738800
void peachGarden_onHitNoteBlock(int idx, int arg1, void* hit) {
    peachGarden_playBlockHitEffects((GardenBlockObj*)&stadiumObjectCollision.objects[idx]);
    peachGarden_startBlockKnock(idx, hit);
}

// .text:0x000F963C size:0x130 mapped:0x807386D0
void peachGarden_startBlockKnock(int idx, void* hit) {
    GardenKnockNode* node;

    stadiumObjectCollision.hazardHitActive = TRUE;
    node = (GardenKnockNode*)insertSceneTask(peachGarden_updateBlockKnock, (u16)(currentDrawingItem->priority + 1));
    memcpy(&stadiumObjectCollision.hitBallPos, &g_Ball, sizeof(Vec));
    memcpy(&stadiumObjectCollision.hitBallVel, &g_Ball.physicsSubstruct.velocity, sizeof(Vec));
    stadiumObjectCollision.hitBallPos.y = -stadiumObjectCollision.hitBallPos.y;
    stadiumObjectCollision.hitBallVel.y = -stadiumObjectCollision.hitBallVel.y;
    if (hit != NULL) {
        PSVECScale(&((CollisionStruct*)hit)->normal, -1.0f, &node->normal);
    }
    memset(&node->displacement, 0, sizeof(Vec));
    node->objIndex = idx;
    node->phase = 0;
    stadiumObjectCollision.objects[node->objIndex].hasCollision = 0;
}

// .text:0x000F934C size:0x2F0 mapped:0x807383E0
void peachGarden_updateBlockKnock(void) {
    GardenKnockNode* node = (GardenKnockNode*)currentDrawingItem;
    Vec* vel = &stadiumObjectCollision.hitBallVel;
    Vec* pos = &stadiumObjectCollision.hitBallPos;
    Vec tmp;
    Vec disp;
    f32 mag;
    f32 speed;
    s32 shadow;

    memcpy(&tmp, vel, sizeof(Vec));
    PSVECScale(&node->normal, PSVECDotProduct(&node->normal, &tmp), &tmp);
    PSVECAdd(&node->displacement, &tmp, &disp);
    mag = PSVECMag(&disp);
    PSVECAdd(pos, vel, &tmp);
    if (node->phase != 0) {
        speed = PSVECMag(vel) + 0.1f * mag;
    } else {
        speed = PSVECMag(vel) - 0.1f * mag;
    }
    memcpy(&node->displacement, &disp, sizeof(Vec));
    memcpy(pos, &tmp, sizeof(Vec));
    if (node->phase != 0 &&
        (fabs(PSVECMag(&disp)) <= 1e-6f || !(node->normal.x * disp.x < 0.0f || node->normal.y * disp.y < 0.0f ||
                                             node->normal.z * disp.z < 0.0f))) {
        memset(&node->displacement, 0, sizeof(Vec));
        stadiumObjectCollision.hazardHitActive = FALSE;
        removeCurrentDrawingItem();
    } else if (speed <= 0.0f) {
        node->phase = 1;
        PSVECScale(&node->normal, -1.0f, &node->normal);
        PSVECScale(&node->normal, 0.1f * mag, vel);
    } else {
        PSVECNormalize(vel, &tmp);
        PSVECScale(&tmp, speed, vel);
    }
    CTRLSetTranslation((Control*)&stadiumObjectCollision.objects[node->objIndex],
                       node->displacement.x + blocks[node->objIndex].x,
                       node->displacement.y + blocks[node->objIndex].y,
                       node->displacement.z + blocks[node->objIndex].z);
    shadow = node->objIndex + firstDebrisObj + GARDEN_DEBRIS_COUNT;
    CTRLGetTranslation((Control*)&stadiumObjectCollision.objects[shadow], &tmp.x, &tmp.y, &tmp.z);
    CTRLSetTranslation((Control*)&stadiumObjectCollision.objects[shadow],
                       node->displacement.x + blocks[node->objIndex].x, tmp.y,
                       node->displacement.z + blocks[node->objIndex].z);
}

// .text:0x000F92FC size:0x50 mapped:0x80738390
void peachGarden_restoreDepthFade(void) {
    GardenTimerNode* node = (GardenTimerNode*)currentDrawingItem;

    if (node->timer-- == 0) {
        node->obj->fadeByDepth = 1;
        removeCurrentDrawingItem();
    }
}

// .text:0x000F9164 size:0x198 mapped:0x807381F8
void peachGarden_playBlockHitEffects(GardenBlockObj* obj) {
    int stadiumID;
    u32 slot;
    int sfx;
    SND_VOICEID voice;

    switch (obj->variant) {
    case GARDEN_BLOCK_BRICK:
        sfx = 2;
        slot = g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy;
        break;
    case GARDEN_BLOCK_USED:
        sfx = 1;
        slot = g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy + 2;
        break;
    case GARDEN_BLOCK_NOTE:
        sfx = 0;
        slot = g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy + 4;
        break;
    }
    stadiumID = g_d_GameSettings.StadiumID;
    voice = sndFXStartEx(stadiumHazardSoundIDs[stadiumID] + sfx,
                         g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD
                             ? lbl_3_data_84B8[sfx * 2]
                             : stadiumHazardSoundFxRelated[stadiumID * 0x1E + sfx * 2],
                         0x3F, 0);
    sndFXCtrl(voice, 0x5B,
              g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD
                  ? lbl_3_data_84B8[sfx * 2 + 1]
                  : stadiumHazardSoundFxRelated[stadiumID * 0x1E + sfx * 2 + 1]);
    hitFxState[slot] = HIT_FX_START;
    hitFxPos[slot].x = g_Ball.AtBat_Contact_BallPos.x;
    hitFxPos[slot].y = -g_Ball.AtBat_Contact_BallPos.y;
    hitFxPos[slot].z = g_Ball.AtBat_Contact_BallPos.z;
}

// .text:0x000F9088 size:0xDC mapped:0x8073811C
void peachGarden_placeHitFx(Vec* p, int idx) {
    s16 sx;
    s16 sy;

    worldToScreen(p->x, p->y, p->z, &sx, &sy);
    ((UIRecord*)graphicsRelatedArray[hitFxScene->firstHandle + idx].object)->pos.x = sx;
    ((UIRecord*)graphicsRelatedArray[hitFxScene->firstHandle + idx].object)->pos.y = sy;
    ((UIRecord*)graphicsRelatedArray[hitFxScene->firstHandle + idx].object)->pos.z = 0.0f;
}

// .text:0x000F8E20 size:0x268 mapped:0x80737EB4
void peachGarden_updateHitFx(void) {
    E(u8, HIT_FX_STATE)* state = hitFxState;
    Vec* v = hitFxPos;
    GardenHitFxScene* item = (GardenHitFxScene*)currentDrawingItem;
    int i;

    for (i = 0; i < GARDEN_HIT_FX_COUNT; i++, state++, v++) {
        switch (*state) {
        case HIT_FX_START: {
            s16 sy;
            s16 sx;

            worldToScreen(v->x, v->y, v->z, &sx, &sy);
            ((UIRecord*)graphicsRelatedArray[hitFxScene->firstHandle + i].object)->pos.x = sx;
            ((UIRecord*)graphicsRelatedArray[hitFxScene->firstHandle + i].object)->pos.y = sy;
            ((UIRecord*)graphicsRelatedArray[hitFxScene->firstHandle + i].object)->pos.z = 0.0f;
            ((UIRecord*)graphicsRelatedArray[item->firstHandle + i].object)->frame = 0;
            ((UIRecord*)graphicsRelatedArray[item->firstHandle + i].object)->flags |= UI_FLAG_VISIBLE;
            *state = HIT_FX_PLAYING;
            break;
        }
        case HIT_FX_PLAYING: {
            s16 sy;
            s16 sx;

            worldToScreen(v->x, v->y, v->z, &sx, &sy);
            ((UIRecord*)graphicsRelatedArray[hitFxScene->firstHandle + i].object)->pos.x = sx;
            ((UIRecord*)graphicsRelatedArray[hitFxScene->firstHandle + i].object)->pos.y = sy;
            ((UIRecord*)graphicsRelatedArray[hitFxScene->firstHandle + i].object)->pos.z = 0.0f;
            if (gardenGfxFinished((UIRecord*)graphicsRelatedArray[item->firstHandle + i].object)) {
                ((UIRecord*)graphicsRelatedArray[item->firstHandle + i].object)->flags &= ~UI_FLAG_VISIBLE;
                *state = HIT_FX_IDLE;
            }
            break;
        }
        }
    }
    if (hitFxTeardown) {
        removeCurrentDrawingItem();
        removeGraphicsElementFromScene((DrawingSceneStruct*)hitFxScene);
        hitFxTeardown = FALSE;
    }
}

// .text:0x000F8D00 size:0x120 mapped:0x80737D94
void peachGarden_initNoiseTexture(void) {
    f32 m[2][3];
    u32 x;
    u32 y;
    int offset;

    m[0][0] = 0.5f;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = 0.5f;
    m[1][2] = 0.0f;
    GXSetIndTexMtx(GX_ITM_0, m, 2);
    noiseTex = acquireIndirectTexBuffer(128, 128, &noiseTexObj);
    if (noiseTex == NULL) {
        OSPanic("sta_c4.c", 0x6DF, "error\n");
    }
    for (y = 0; y < 128; y++) {
        for (x = 0; x < 128; x++) {
            offset = getTiledTexelOffset(x, y, 128, 2);
            noiseTex[offset] = (u8)(rand() % 4) + 0x7E;
        }
    }
}

// .text:0x000F8BA8 size:0x158 mapped:0x80737C3C
void peachGarden_updateFountain(GardenBlockObj* obj) {
    u8 frame = obj->frame;
    // The low 13 bits of the setting pick the pool texture.
    DisplayStateList* state =
        ((Actor*)obj->actor->actor)->boneArray[0]->dispObj->displayData->displayStateList;
    u32 x;
    u32 y;
    int offset;
    s8 prev;
    s8 cur;

    if (frame != 0 && frame % 3 == 0) {
        obj->fountainScroll++;
        if (obj->fountainScroll > 25) {
            obj->fountainScroll = 10;
            obj->frame = 0;
        }
        state->setting &= ~0x1FFF;
        state->setting |= obj->fountainScroll;
        for (x = 0; x < 128; x++) {
            for (y = 0; y < 128; y++) {
                if (y == 0) {
                    prev = noiseTex[getTiledTexelOffset(x, 127, 128, 2)];
                }
                offset = getTiledTexelOffset(x, y, 128, 2);
                cur = noiseTex[offset];
                noiseTex[offset] = prev;
                prev = cur;
            }
        }
        DCFlushRange(noiseTex, 128 * 128 * 2);
    }
    obj->frame++;
}

// .text:0x000F8B34 size:0x74 mapped:0x80737BC8
void peachGarden_setupFountainWarp(void) {
    markIndirectTevStage(0);
    GXLoadTexObj(&noiseTexObj, GX_TEXMAP7);
    GXSetIndTexOrder(GX_IND_TEX_STAGE_0, GX_TEXCOORD0, GX_TEXMAP7);
    GXSetNumIndStages(1);
    GXSetIndTexCoordScale(GX_IND_TEX_STAGE_0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_IND_TEX_STAGE_0, GX_DISABLE, GX_DISABLE, GX_ITM_0);
}

// .text:0x000F8B30 size:0x4 mapped:0x80737BC4
void fn_3_F8B30(void) {
    return;
}

// .text:0x000F8B04 size:0x2C mapped:0x80737B98
void peachGarden_disableZWrite(void) {
    GXSetZMode(GX_ENABLE, GX_LEQUAL, GX_DISABLE);
}

// .text:0x000F8ABC size:0x48 mapped:0x80737B50
void peachGarden_spawnFountainSpray(void) {
    GardenSprayEmitter* emitter = allocParticleEffect((void*)peachGarden_updateFountainSpray, 0xF0, 0xD, 0x2A, 1, 0x7F);

    if (emitter != NULL) {
        peachGarden_initFountainSpray(emitter);
    }
}

// .text:0x000F8878 size:0x244 mapped:0x8073790C
void peachGarden_initFountainSpray(GardenSprayEmitter* emitter) {
    s16 delay;
    GardenSprayParticle* p = emitter->particles;
    u32 i;
    f32 prevAngle;
    f32 angle;

    emitter->texture = sprayTexture;
    i = 0;
    delay = 0;
    for (; p != NULL; p = p->next) {
        p->vel.y = 0.123f;
        if ((i & 1) == 0) {
            angle = (i % 6) * 60;
            if (((i / 6) & 1) == 1) {
                angle += 30.0f;
            }
        } else {
            angle = 180.0f + prevAngle;
        }
        prevAngle = angle;
        p->vel.x = 0.05 * cosf_kludge(0.017453292f * angle);
        p->vel.z = 0.05 * sinf_kludge(0.017453292f * angle);
        p->age = delay;
        delay += 3;
        p->index = i;
        i++;
        p->pos.x = sprayOrigin.x;
        p->pos.y = sprayOrigin.y - 2.0;
        p->pos.z = sprayOrigin.z;
        p->sizeA = 0.75f;
        p->sizeB = 4.0f;
        p->color[2] = 0xFF;
        p->color[1] = 0xFF;
        p->color[0] = 0xFF;
        p->alpha = 0xFF;
        p->lifetime = 0x80;
        p->_4D = 0x1B;
        p->_4E = 0;
    }
}

// .text:0x000F85B0 size:0x2C8 mapped:0x80737644
BOOL peachGarden_updateFountainSpray(GardenSprayEmitter* emitter) {
    GardenSprayParticle* p = emitter->particles;

    if (g_GameLogic.gameStatus >= GAME_STATUS_0x1B && g_GameLogic.gameStatus <= GAME_STATUS_MINIGAME_READY) {
        return FALSE;
    }
    fn_80033620(emitter);
    GXSetZMode(GX_ENABLE, GX_LEQUAL, GX_DISABLE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    do {
        if (p->age <= 0 && p->lifetime != 0) {
            fn_8003403C(p->sizeA, p->sizeB);
            fn_80033CC8(p, emitter->texture);
            if (-p->age < 64) {
                p->alpha += -2.390625;
                p->sizeA += 0.05078125;
            } else {
                p->sizeA += 0.046875;
                p->alpha += -1.59375f;
                if (p->alpha > 102.0) {
                    p->alpha = 0;
                }
            }
            p->pos.x += p->vel.x;
            p->pos.y -= p->vel.y;
            p->pos.z += p->vel.z;
            p->vel.y -= 0.003;
            p->lifetime--;
        }
        p->age--;
        if (p->lifetime == 0) {
            peachGarden_resetSprayParticle(p);
        }
        p = p->next;
    } while (p != NULL);
    return FALSE;
}

// .text:0x000F8524 size:0x8C mapped:0x807375B8
void peachGarden_resetSprayParticle(GardenSprayParticle* p) {
    if (p->index < 42) {
        p->vel.y = 0.123f;
        p->pos.x = sprayOrigin.x;
        p->pos.y = sprayOrigin.y - 2.0;
        p->pos.z = sprayOrigin.z;
        p->sizeA = 0.75f;
        p->sizeB = 4.0f;
    }
    p->color[2] = 0xFF;
    p->color[1] = 0xFF;
    p->color[0] = 0xFF;
    p->alpha = 0xFF;
    p->lifetime = 0x80;
    p->age = 0;
}

// .text:0x000F8454 size:0xD0 mapped:0x807374E8
void peachGarden_updateFountainSound(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_PAUSED) {
        if (!emitterPaused) {
            updateAndRemoveStadiumEmitter(emitterID);
            emitterPaused = TRUE;
        }
    } else if (emitterPaused) {
        emitterID = initializeStadiumObjectEmitter(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID] + 3, NULL, NULL, 2);
        emitterPaused = FALSE;
    } else {
        updateOrRemoveEmitter(emitterID, NULL, NULL);
    }
}

// .text:0x000F8444 size:0x10 mapped:0x807374D8
void peachGarden_cleanup(void) {
    hitFxTeardown = TRUE;
}
