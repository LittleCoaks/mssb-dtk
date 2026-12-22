#define SQRT2_LINKAGE static
#include "game/stadium/sta_c0.h"
#define REP_HEADER_DATA_FN getRepHeaderData_sta_c0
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
#include "stl/math.h"
#include "game/sound/m_sound.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/sub.h"
#include "main/model/actor_util.h"
#include "main/graphics/camera_projection.h"
#include "main/graphics/File_0x80052734.h"
#include "C3/actor/actorAnim.h"
#include "main/model/File_0x800bdc88.h"
#include "main/model/File_0x800bdd74.h"
#include "main/system/memory_stack.h"
#include "C3/light/light.h"
#include "main/model/File_0x800bd478.h"
#include "HugeAnimStruct.h"

// One entry per outfield tree (10 slots; `usedFlag == 4` ends the list).
typedef struct _MarioTreePlacement {
    /*0x00*/ Vec pos;
    /*0x0C*/ Vec scale;
    /*0x18*/ f32 rotation;
    /*0x1C*/ u8 usedFlag;
    /*0x1D*/ u8 _1D[3];
} MarioTreePlacement; // size: 0x20

typedef enum _MARIO_OBJ_TYPE {
    MARIO_OBJ_NONE = 0,
    MARIO_OBJ_WATER = 1,
    MARIO_OBJ_TREE = 2,
    MARIO_OBJ_MINIGAME = 3,
} MARIO_OBJ_TYPE;

#define MARIO_TREE_COUNT 10
#define MARIO_TREE_END 4

// Mario Stadium view of a stadiumObjectCollision.objects[] entry.
typedef struct _MarioStadiumObj {
    /*0x00*/ u8 _00[0xA1];
    /*0xA1*/ E(u8, MARIO_OBJ_TYPE) type;
    /*0xA2*/ E(u8, MARIO_OBJ_TYPE) variant;
    /*0xA3*/ u8 _A3;
    /*0xA4*/ s32 animOffset;
} MarioStadiumObj;

// One record of the crowd's frame table; `frame` selects the fan pose.
typedef struct _MarioCrowdRecord {
    /*0x00*/ u8 _00[0x1C];
    /*0x1C*/ u16 frame;
    /*0x1E*/ u8 _1E[2];
} MarioCrowdRecord; // size: 0x20

typedef struct _MarioActEffect {
    /*0x00*/ u32 file;
    /*0x04*/ u8 _04[0x58];
} MarioActEffect; // size: 0x5C

typedef struct _MarioCrowdSeat {
    /*0x00*/ u8 type;
    /*0x01*/ u8 frame;
    /*0x02*/ u8 phase;
} MarioCrowdSeat;

#define MARIO_ANIM_TABLE (((u8*)hugeAnimStruct.actorTables[3]))

extern u16 stadiumHazardSoundIDs[16];
static MarioTreePlacement marioStadiumTrees[MARIO_TREE_COUNT + 1] = {
    { { 24.4f, 0.0f, 117.2f }, { 1.0f, 1.0f, 1.0f }, -16.0f, 2, 1, 0, 0 },
    { { 5.549f, 0.0f, 111.0f }, { 1.0f, 1.0f, 1.0f }, 0.0f, 2, 1, 0, 0 },
    { { -22.0f, 0.0f, 109.8f }, { 0.9f, 0.9f, 0.9f }, 32.0f, 2, 1, 0, 0 },
    { { 98.0f, 0.0f, 73.0f }, { 1.0f, 1.0f, 1.0f }, 75.0f, 2, 1, 0, 0 },
    { { -112.0f, 0.0f, 66.0f }, { 1.0f, 1.0f, 1.0f }, -25.0f, 2, 1, 0, 0 },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, 4, 0, 0, 0 },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 0, 0, 0 },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 0, 0, 0 },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 0, 0, 0 },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 0, 0, 0 },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 0, 0, 0 },
};
static u8 marioStadiumInputArray[0x10] = { 1, 2, 4, 4, 4, 4, 2, 8, 9, 0, 0, 0, 0, 0, 0, 0 };
extern u8 lbl_3_data_10F7C[];
extern u8 lbl_3_data_10F84[];
extern u8 lbl_3_data_10F88[];
extern u8 lbl_3_data_11008[];
extern MarioCrowdSeat lbl_3_data_11048[32];
extern MarioCrowdSeat lbl_3_data_11108[16];
#if VERSION >= VERSION_US
extern void animateScoreBoardCheck(void* file, int arg);
#else
extern void animateScoreBoardCheck(void);
extern void fn_3_16E2FC(void* texture, int subTexture);
#endif

static const Vec crowdFacing = {0.0f, 0.0f, 1.0f};

static u8 lbl_3_bss_9FCC[0xC];
static MarioActEffect waterEffect;
static u8 emitterPaused;
static GXTexObj noiseTexObj;
static u8* noiseTex;
static int seagullEmitterID;
static int emitterID;
static u32 scrollDelay;
static u32 lbl_3_bss_9F38;

// .text:0x000C9DB4 size:0xE00 mapped:0x80708E48
void loadMarioStadium(void** files) {
    StadiumObject* object;
    MarioStadiumObj* prop;
    StadiumCrowdWave* wave;
    StadiumCrowdAnim* crowd;
    MarioTreePlacement* tree;
    u32* ids;
    s32 size;
    s32 i;
    u32 treeCount;
    s32 count;
    u8 endOfTrees = FALSE;
    s32 slot;

    stadiumObjectCollision.preUpdateFunc = updateGameStatusFlag;
    stadiumObjectCollision.updateFunc = manageMarioStadiumSoundEmmitters;
    emitterPaused = TRUE;
    ids = stadiumObjectCollision._34 = _OSAllocFromHeap(4, 9 * sizeof(*ids));
    processStadiumFileObjects(marioStadiumInputArray, 9, (u8*)files, ids);
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES &&
        g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
#if VERSION >= VERSION_US
        animateScoreBoardCheck(files[0], 0xB);
#else
        fn_3_16E2FC(files[0], 0xB);
        animateScoreBoardCheck();
#endif
    }

    tree = marioStadiumTrees;
    for (treeCount = 0; treeCount < MARIO_TREE_COUNT; treeCount++, tree++) {
        if (tree->usedFlag == MARIO_TREE_END) {
            break;
        }
    }
    stadiumObjectCollision.propCount = treeCount + 3;
    MARIO_ANIM_TABLE = ActorObjectInitTable(treeCount + 3);
    slot = 0;
    animateBallRelated(MARIO_ANIM_TABLE, slot, slot, files[ids[1]], 0, 0);
    slot++;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        animateBallRelated(MARIO_ANIM_TABLE, slot, slot, files[ids[4]], (int)files[ids[4] + 2], 0);
        actorSetAnimBank((ACTActor*)(MARIO_ANIM_TABLE + slot * 0x90 + 0x34), (u32)files[ids[4] + 2]);
    } else {
        animateBallRelated(MARIO_ANIM_TABLE, slot, slot, files[ids[2]], (int)files[ids[2] + 2], 0);
        actorSetAnimBank((ACTActor*)(MARIO_ANIM_TABLE + slot * 0x90 + 0x34), (u32)files[ids[2] + 2]);
    }
    slot++;
    for (i = 0; i < treeCount; slot++, i++) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
            animateBallRelated(MARIO_ANIM_TABLE, slot, slot, files[ids[5]], (int)files[ids[5] + 2], 0);
            actorSetAnimBank((ACTActor*)(MARIO_ANIM_TABLE + slot * 0x90 + 0x34), (u32)files[ids[5] + 2]);
        } else {
            animateBallRelated(MARIO_ANIM_TABLE, slot, slot, files[ids[3]], (int)files[ids[3] + 2], 0);
            actorSetAnimBank((ACTActor*)(MARIO_ANIM_TABLE + slot * 0x90 + 0x34), (u32)files[ids[3] + 2]);
        }
    }
    animateBallRelated(MARIO_ANIM_TABLE, slot, slot, files[ids[6]], 0, 0);
    for (i = 0; i < stadiumObjectCollision.propCount; i++) {
        storeActorDrawArgs(MARIO_ANIM_TABLE + i * 0x90 + 0x34, 4, stadiumObjectCollision.lights[0],
                    stadiumObjectCollision.lights[1], stadiumObjectCollision.lights[2],
                    stadiumObjectCollision.lights[3]);
    }
    if (files[ids[7]] != NULL) {
        adjustInternalPointers(files[ids[7]]);
        ACTActorRelated(files[ids[7]], MARIO_ANIM_TABLE + 0x34);
        waterEffect.file = (u32)files[ids[8]];
        actRelated(files[ids[7]], &waterEffect);
        actorRelated(&waterEffect, 0, 0);
    }

    size = 0x14 * sizeof(StadiumObject) + (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE ? 0xEC : 0);
    stadiumObjectCollision.objectCount = 0x14;
    stadiumObjectCollision.objects = _OSAllocFromHeap(0x20, size);
    memset(stadiumObjectCollision.objects, 0, size);
    stadiumObjectCollision.objectsRelated = _OSAllocFromHeap(0x20, size);
    memset(stadiumObjectCollision.objectsRelated, 0, size);
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
        stadiumObjectCollision.crowd = (StadiumCrowdAnim*)(stadiumObjectCollision.objectsRelated + 0x14);
        stadiumObjectCollision.crowdAlt = stadiumObjectCollision.crowd + 1;
        stadiumObjectCollision.crowd->fans = (u8*)(stadiumObjectCollision.crowdAlt + 1);
        stadiumObjectCollision.crowdAlt->fans = stadiumObjectCollision.crowd->fans + 0x60;
        stadiumObjectCollision.crowdWave = (StadiumCrowdWave*)(stadiumObjectCollision.crowdAlt->fans + 0x30);
    } else {
        stadiumObjectCollision.crowd = NULL;
        stadiumObjectCollision.crowdAlt = NULL;
        stadiumObjectCollision.crowdWave = NULL;
    }

    object = stadiumObjectCollision.objects;
    prop = (MarioStadiumObj*)object;
    prop->type = MARIO_OBJ_WATER;
    prop->variant = MARIO_OBJ_WATER;
    object->model = (StadiumModel*)(MARIO_ANIM_TABLE + 0xC4);
    object->triangles = NULL;
    object->callback = (void (*)(StadiumObject*))fn_3_C9A60;
    object->func = NULL;
    object->hasShadow = 1;
    object->_90b1 = object->hasShadow && object->triangles != NULL;
    ((Control*)object)->type = 0;
    CTRLSetTranslation((Control*)object, 0.0f, 0.0f, 0.0f);
    CTRLSetRotation((Control*)object, 0.0f, 0.0f, 0.0f);
    object->fadeByDepth = 1;
    object->alpha = 0xFF;
    object->effect = NULL;
    object->preDraw = NULL;
    object->animActive = 0;
    object->animIndex = -1;
    object->drawPass = 1;

    object++;
    prop = (MarioStadiumObj*)object;
    prop->type = MARIO_OBJ_NONE;
    prop->variant = MARIO_OBJ_NONE;
    object->model = (StadiumModel*)(MARIO_ANIM_TABLE + 0x34);
    object->triangles = NULL;
    object->callback = (void (*)(StadiumObject*))fn_3_C9B5C;
    object->func = NULL;
    object->hasShadow = 1;
    object->_90b1 = object->hasShadow && object->triangles != NULL;
    ((Control*)object)->type = 0;
    CTRLSetTranslation((Control*)object, 0.0f, 0.0f, 0.0f);
    CTRLSetRotation((Control*)object, 0.0f, 0.0f, 0.0f);
    object->fadeByDepth = 1;
    object->alpha = 0xFF;
    object->effect = (StadiumObjectEffect*)&waterEffect;
    object->preDraw = (void (*)(StadiumObject*))fn_3_C9AC8;
    object->animActive = 0;
    object->animIndex = -1;
    object->drawPass = 1;

    object++;
    prop = (MarioStadiumObj*)object;
    count = 2;
    for (i = 0; i < MARIO_TREE_COUNT; i++) {
        if (marioStadiumTrees[i].usedFlag == MARIO_TREE_END) {
            endOfTrees = TRUE;
        }
        if (endOfTrees) {
            for (; i < MARIO_TREE_COUNT; i++) {
                marioStadiumTrees[i].usedFlag = MARIO_TREE_END;
            }
            break;
        }
        prop->type = MARIO_OBJ_TREE;
        prop->variant = MARIO_OBJ_TREE;
        prop->animOffset = i * 100;
        object->model = (StadiumModel*)(MARIO_ANIM_TABLE + (i + 2) * 0x90 + 0x34);
        object->triangles = NULL;
        object->callback = (void (*)(StadiumObject*))fn_3_C99F8;
        object->func = NULL;
        object->hasShadow = 1;
        object->_90b1 = object->hasShadow && object->triangles != NULL;
        ((Control*)object)->type = 0;
        CTRLSetScale((Control*)object, marioStadiumTrees[i].scale.x, marioStadiumTrees[i].scale.y,
                     marioStadiumTrees[i].scale.z);
        CTRLSetTranslation((Control*)object, marioStadiumTrees[i].pos.x, marioStadiumTrees[i].pos.y, marioStadiumTrees[i].pos.z);
        CTRLSetRotation((Control*)object, 0.0f, marioStadiumTrees[i].rotation, 0.0f);
        object->fadeByDepth = 0;
        object->alpha = 0xFF;
        object->effect = NULL;
        object->preDraw = NULL;
        object->animActive = 0;
        object->animIndex = -1;
        object->drawPass = 1;
        prop = (MarioStadiumObj*)++object;
        count++;
    }

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        prop->type = MARIO_OBJ_MINIGAME;
        object->model = (StadiumModel*)(MARIO_ANIM_TABLE + slot * 0x90 + 0x34);
        object->triangles = NULL;
        object->callback = NULL;
        object->func = NULL;
        object->hasShadow = 1;
        object->_90b1 = object->hasShadow && object->triangles != NULL;
        ((Control*)object)->type = 0;
        CTRLSetTranslation((Control*)object, 0.0f, 0.0f, 0.0f);
        object->fadeByDepth = 0;
        object->alpha = 0xFF;
        object->effect = NULL;
        object->preDraw = NULL;
        object->animActive = 0;
        object->animIndex = -1;
        object->drawPass = 1;
        prop = (MarioStadiumObj*)++object;
        count++;
    }

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
        stadiumObjectCollision.crowd->layout = lbl_3_data_10F7C;
        stadiumObjectCollision.crowd->sequence = lbl_3_data_10F88;
        stadiumObjectCollision.crowd->frames = (u8*)g_UNK_StadiumDetails._00 + 0x60;
        stadiumObjectCollision.crowd->altFrames = (u8*)g_UNK_StadiumDetails._00 + 0x40;
        stadiumObjectCollision.crowd->fanCount = 0x20;
        stadiumObjectCollision.crowd->framesPerLoop = 6;
        stadiumObjectCollision.crowd->phaseRange = 5;
        for (i = 0; i < 0x20; i++) {
            stadiumObjectCollision.crowd->fans[i * 3] = lbl_3_data_11048[i].type;
            if (lbl_3_data_11048[i].frame < 6) {
                stadiumObjectCollision.crowd->fans[i * 3 + 1] = lbl_3_data_11048[i].frame;
            } else {
                stadiumObjectCollision.crowd->fans[i * 3 + 1] = rand() % 6;
            }
            if (lbl_3_data_11048[i].phase < 5) {
                stadiumObjectCollision.crowd->fans[i * 3 + 2] = lbl_3_data_11048[i].phase;
            } else {
                crowd = stadiumObjectCollision.crowd;
                crowd->fans[i * 3 + 2] = rand() % crowd->phaseRange;
            }
        }

        stadiumObjectCollision.crowdAlt->layout = lbl_3_data_10F84;
        stadiumObjectCollision.crowdAlt->sequence = lbl_3_data_11008;
        stadiumObjectCollision.crowdAlt->frames = (u8*)g_UNK_StadiumDetails._00 + 0xA0;
        stadiumObjectCollision.crowdAlt->altFrames = (u8*)g_UNK_StadiumDetails._00 + 0x80;
        stadiumObjectCollision.crowdAlt->fanCount = 0x10;
        stadiumObjectCollision.crowdAlt->framesPerLoop = 2;
        stadiumObjectCollision.crowdAlt->phaseRange = 8;
        for (i = 0; i < 0x10; i++) {
            stadiumObjectCollision.crowdAlt->fans[i * 3] = lbl_3_data_11108[i].type;
            if (lbl_3_data_11108[i].frame < 2) {
                stadiumObjectCollision.crowdAlt->fans[i * 3 + 1] = lbl_3_data_11108[i].frame;
            } else {
                stadiumObjectCollision.crowdAlt->fans[i * 3 + 1] = rand() % 6;
            }
            if (lbl_3_data_11108[i].phase < 8) {
                stadiumObjectCollision.crowdAlt->fans[i * 3 + 2] = lbl_3_data_11108[i].phase;
            } else {
                crowd = stadiumObjectCollision.crowdAlt;
                crowd->fans[i * 3 + 2] = rand() % crowd->phaseRange;
            }
        }

        fn_3_35E4((int)fanAnimationRelated);
        wave = stadiumObjectCollision.crowdWave;
        wave->frames = g_UNK_StadiumDetails._00;
        wave->rowCount = 2;
        wave->cosAngle = cos(1.3962634801864624);
        object++;
        prop = (MarioStadiumObj*)object;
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

    if (stadiumObjectCollision.objectCount > count) {
        for (i = count; i < stadiumObjectCollision.objectCount; i++) {
            prop->type = MARIO_OBJ_NONE;
            prop->variant = MARIO_OBJ_NONE;
            object->model = NULL;
            object->triangles = NULL;
            object->callback = NULL;
            object->func = NULL;
            object->hasShadow = 0;
            object->_90b1 = 0;
            object->fadeByDepth = 0;
            ((Control*)object)->type = 0;
            CTRLSetTranslation((Control*)object, 0.0f, 0.0f, 0.0f);
            CTRLSetRotation((Control*)object, 0.0f, 0.0f, 0.0f);
            object->alpha = 0;
            object->effect = NULL;
            object->animActive = 0;
            object->animIndex = -1;
            object++;
            prop = (MarioStadiumObj*)object;
        }
    }
    stadiumObjectCollision.vertexDataArray = NULL;
    sta_c0();
}

// .text:0x000C9C94 size:0x120 mapped:0x80708D28
void sta_c0(void) {
    f32 m[2][3];
    u32 x;
    u32 y;
    int offset;

    m[0][0] = 0.5f;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = 0.0f;
    m[1][2] = 0.0f;
    GXSetIndTexMtx(GX_ITM_0, m, 2);
    noiseTex = fn_3_B9534(128, 64, &noiseTexObj);
    if (noiseTex == NULL) {
        OSPanic("sta_c0.c", 0x29F, "error\n");
    }
    for (y = 0; y < 64; y++) {
        for (x = 0; x < 128; x++) {
            offset = getTiledTexelOffset(x, y, 128, 2);
            noiseTex[offset] = (u8)(rand() % 4) + 0x7E;
        }
    }
}

// .text:0x000C9B5C size:0x138 mapped:0x80708BF0
void fn_3_C9B5C(StadiumObject* obj) {
    u32 x;
    u32 y;
    int offset;
    s8 prev;
    s8 cur;

    if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT) {
        obj->hasShadow = 0;
    } else {
        obj->hasShadow = 1;
        if (scrollDelay < 3) {
            scrollDelay++;
        } else {
            for (x = 0; x < 128; x++) {
                for (y = 0; y < 64; y++) {
                    if (y == 0) {
                        prev = noiseTex[getTiledTexelOffset(x, 63, 128, 2)];
                    }
                    offset = getTiledTexelOffset(x, y, 128, 2);
                    cur = noiseTex[offset];
                    noiseTex[offset] = prev;
                    prev = cur;
                }
            }
            scrollDelay = 0;
            DCFlushRange(noiseTex, 128 * 64 * 2);
        }
    }
}

// .text:0x000C9AC8 size:0x94 mapped:0x80708B5C
void fn_3_C9AC8(void) {
    fn_3_B9510(0);
    fn_3_B9510(1);
    GXLoadTexObj(&noiseTexObj, GX_TEXMAP7);
    GXSetIndTexOrder(GX_IND_TEX_STAGE_0, GX_TEXCOORD0, GX_TEXMAP7);
    GXSetNumIndStages(1);
    GXSetIndTexCoordScale(GX_IND_TEX_STAGE_0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_IND_TEX_STAGE_0, GX_DISABLE, GX_DISABLE, GX_ITM_0);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_IND_TEX_STAGE_0, GX_DISABLE, GX_DISABLE, GX_ITM_0);
}

// .text:0x000C9A60 size:0x68 mapped:0x80708AF4
void fn_3_C9A60(StadiumObject* obj) {
    if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT) {
        obj->hasShadow = 0;
    } else {
        obj->hasShadow = 1;
        AnimateActorBones(((ACTActor*)obj->model)->actor);
    }
}

// .text:0x000C99F8 size:0x68 mapped:0x80708A8C
void fn_3_C99F8(StadiumObject* obj) {
    if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT) {
        obj->hasShadow = 0;
    } else {
        obj->hasShadow = 1;
        AnimateActorBones(((ACTActor*)obj->model)->actor);
    }
}

// .text:0x000C9878 size:0x180 mapped:0x8070890C
void fanAnimationRelated(void) {
    StadiumCrowdWave* wave = stadiumObjectCollision.crowdWave;
    Vec view;
    Vec facing = crowdFacing;
    camera_803c639c_s* cam;
    u32 mode;
    f32 reach;
    u8* state;
    u8* row;
    u8 pose;
    int i;

    if (wave == NULL) {
        return;
    }
    GXSetZCompLoc(GX_DISABLE);
    mode = returnsCurrentMode();
    switch (g_GameLogic.gameStatus) {
    default:
        if (g_Stats.replayInd == 0) {
            cam = returnFloatFromModeIndex(mode);
            PSVECSubtract(&cam->target, &cam->eye, &view);
            view.y = 0.0f;
            reach = wave->cosAngle * PSVECMag(&view);
            pose = PSVECDotProduct(&view, &facing) > reach;
            break;
        }
        // fallthrough
    case GAME_STATUS_PAUSED:
    case GAME_STATUS_INNING_TRANSITION:
    case GAME_STATUS_HOMERUN_END:
    case GAME_STATUS_HOMERUN_LAP:
    case GAME_STATUS_BATTER_CELEBRATION:
    case GAME_STATUS_STAR_CHANCE_VS:
    case GAME_STATUS_CHAMPIONSHIP:
        pose = 0;
        break;
    }
    row = &wave->pattern[mode * 12];
    state = row + pose;
    for (i = 0; i < wave->rowCount; i++) {
        ((MarioCrowdRecord*)wave->frames)[row[0]].frame = state[1];
        ((MarioCrowdRecord*)wave->frames)[row[3]].frame = state[4];
        row += 6;
        state += 6;
    }
}

// .text:0x000C9744 size:0x134 mapped:0x807087D8
void manageMarioStadiumSoundEmmitters(void) {
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE &&
        g_GameLogic.gameStatus != GAME_STATUS_MINIGAME_READY) {
        if (g_GameLogic.gameStatus == GAME_STATUS_PAUSED) {
            if (!emitterPaused) {
                updateAndRemoveStadiumEmitter(emitterID);
                if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES) {
                    updateAndRemoveStadiumEmitter(seagullEmitterID);
                }
                emitterPaused = TRUE;
            }
        } else if (emitterPaused) {
            emitterID =
                initializeStadiumObjectEmitter(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID] + 1, NULL, NULL, 1);
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES) {
                seagullEmitterID = randomizeAndLoadSoundEffect(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID], 0);
            }
            emitterPaused = FALSE;
        } else {
            updateOrRemoveEmitter(emitterID, NULL, NULL);
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES) {
                updateOrRemoveEmitter(seagullEmitterID, NULL, NULL);
            }
        }
    }
}
