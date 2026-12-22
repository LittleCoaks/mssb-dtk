#define SQRT2_LINKAGE static
#include "game/stadium/sta_c2.h"
#define REP_HEADER_DATA_FN getRepHeaderData_staC2
#include "header_rep_data.h"
#include "game/stadium/stadium_framework.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"
#include "Dolphin/gx.h"
#include "stl/math.h"
#include "Dolphin/rand.h"
#include "game/math/game_math.h"
#include "game/ball/collision_primitives.h"
#include "Dolphin/mtxext.h"
#include "main/graphics/camera_projection.h"
#include "main/graphics/File_0x80052734.h"
#include "Dolphin/stl.h"
#include "C3/control.h"
#include "Dolphin/os.h"
#include "game/fielding/fielder.h"
#include "C3/actor/actorAnim.h"
#include "main/text/text.h"
#include "main/model/actor_util.h"
#include "main/effects/particle_effects.h"
#include "main/effects/dust.h"
#include "main/ui/File_0x80034cec.h"
#include "game/stadium/stadium_star.h"
#include "static/UnknownHomes_Static.h"
#include "musyx/musyx.h"
#include "game/ball/ball_physics.h"
#include "game/sound/m_sound.h"
#include "main/system/memory_stack.h"
#include "main/model/File_0x800bdc88.h"
#include "main/model/File_0x800bdd74.h"
#include "main/ui/File_0x80034e20.h"
#include "main/system/scene_task_list.h"
#include "C3/light/light.h"
#include "main/model/File_0x800bd478.h"
#include "HugeAnimStruct.h"

typedef struct _PalaceMaterialFlags {
    /*0x00*/ u8 _00[0x74];
    /*0x74*/ u32 flags;
} PalaceMaterialFlags;

typedef struct _PalaceModelLevel4 {
    /*0x00*/ u8 _00[4];
    /*0x04*/ PalaceMaterialFlags* next;
} PalaceModelLevel4;

typedef struct _PalaceModelLevel3 {
    /*0x00*/ u8 _00[0x10];
    /*0x10*/ PalaceModelLevel4* next;
} PalaceModelLevel3;

typedef struct _PalaceModelLevel2 {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ PalaceModelLevel3* next;
} PalaceModelLevel2;

typedef struct _PalaceModelLevel1 {
    /*0x00*/ PalaceModelLevel2* next;
    /*0x04*/ u8 _04[8];
    /*0x0C*/ u8* ctrlBlock;
} PalaceModelLevel1;

typedef struct _PalaceModelRoot {
    /*0x00*/ u8 _00[0x18];
    /*0x18*/ PalaceModelLevel1* next;
} PalaceModelRoot;

typedef struct _PalaceGfxObject {
    /*0x00*/ u8 _00[0x48];
    /*0x48*/ Vec pos;
    /*0x54*/ u32 flags;
    /*0x58*/ u8 _58[4];
    /*0x5C*/ u32 frameIndex;
    /*0x60*/ u8 _60[9];
    /*0x69*/ u8 scale;
} PalaceGfxObject;

typedef struct _PalaceGfxScene {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
} PalaceGfxScene;

typedef struct _PalaceAnimObject {
    /*0x00*/ u8 _00[0x34];
    /*0x34*/ Vec pos;
} PalaceAnimObject;

extern u8 lbl_80366158[0x30];
extern u16 stadiumHazardSoundIDs[16];
extern u8 stadiumHazardSoundFxRelated[0xB4];
extern u8 lbl_3_data_84B8[0x3C];

typedef struct _PalaceActEffect {
    /*0x00*/ u32 file;
    /*0x04*/ u8 _04[0x28];
    /*0x2C*/ u32 srcFile;
    /*0x30*/ u8 _30[0x2C];
} PalaceActEffect; // size: 0x5C

static u32 palaceTextures[12];
static StadiumLink chompChainLinksLeft[8];
static StadiumLink chompChainLinksRight[8];
static StadiumLink ccsChompChainLinks[4];
static ChainChompPhysicsParams chainChompPhysicsParams;
static PalaceGfxScene* palaceHitMarkerScene;
static u8 palaceHitMarkerStates[12];
static Vec palaceHitMarkerPositions[10];
static u8 palaceHitMarkersStopped;
static PalaceActEffect chompMorphs[2];
static PalaceActEffect palaceDustMorphs[10];
static PalaceActEffect sandStarMorphs[10];
static f32 palaceNadoCarryAngle;
static u8 palaceChompCount;
static u8 palaceFirstChomp;
static u8 palaceNadoCount;
static u8 palaceFirstNado;
static u8 palaceNadoRingCount;
static u8 palaceFirstNadoRing;
static u8 palaceNadoSandCount;
static u8 palaceFirstNadoSand;
static u8 palaceUnusedHazardCount;
static u8 palaceFirstUnusedHazard;
static u8 palaceSandStarCount;
static u8 palaceFirstSandStar;
static u8 pad_A021;
static u8 palaceSingleBoxObject;
static const u8* palaceFlameColor;
static u8 lbl_3_bss_A018;

typedef struct _PalaceObjControl {
    Control ctrl;
} PalaceObjControl;

typedef struct _PalaceSandStarPlacement {
    /*0x00*/ Vec pos;
    /*0x0C*/ u8 usedFlag;
    /*0x0D*/ u8 _0D;
    /*0x0E*/ u8 group;
    /*0x0F*/ u8 _0F;
} PalaceSandStarPlacement;

typedef struct _PalaceSlotPlacement {
    /*0x00*/ f32 x;
    /*0x04*/ f32 y;
    /*0x08*/ f32 z;
    /*0x0C*/ u8 usedFlag;
    /*0x0D*/ u8 _0D;
    /*0x0E*/ u8 group;
    /*0x0F*/ u8 _0F;
    /*0x10*/ f32 _10[3];
} PalaceSlotPlacement; // size: 0x1C


typedef struct _PalaceSandPlacement {
    /*0x00*/ Vec pos;
    /*0x0C*/ u8 kind;
    /*0x0D*/ u8 _0D[3];
    /*0x10*/ Vec scale;
    /*0x1C*/ f32 rotY;
} PalaceSandPlacement; // size: 0x20

static SND_VOICEID tornadoVoice = -1;
static int activeStadiumEmitterID = -1;

static PalaceChompPlacement chompPlacementConfig[3] = {
    {{55.0f, 0.0f, 40.0f}, 0, {1, 1, 0}, {0.0f, 180.0f, 0.0f}, {0.0f, 180.0f, 0.0f}, {160.0f, 120.0f}, 1, {0, 0, 0}},
    {{-55.0f, 0.0f, 40.0f}, 0, {1, 2, 0}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {290.0f, 100.0f}, 0, {0, 0, 0}},
    {{0.0f, 0.0f, 0.0f}, 13, {0, 0, 0}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}, 0, {0, 0, 0}},
};

static PalaceTornadoPlacement TornadoPlacementConfig[6] = {
    {{28.5f, 7.0f, 37.5f}, 3, 1, 1, 0, 30.0f, {1.0f, 1.0f, 1.0f}, -60.0f, 45.0f, 60.0f, 10.0f, 4.0f},
    {{-28.5f, 7.0f, 37.5f}, 3, 1, 3, 0, 330.0f, {1.0f, 1.0f, 1.0f}, -60.0f, -10.0f, 60.0f, -45.0f, 4.0f},
    {{0.0f, 0.0f, 0.0f}, 13, 0, 0, 0, 0.0f, {0.0f, 0.0f, 0.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0, 0.0f, {0.0f, 0.0f, 0.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0, 0.0f, {0.0f, 0.0f, 0.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0, 0.0f, {0.0f, 0.0f, 0.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};

PalaceSlotPlacement palaceUnusedHazardPlacements[11] = {
    {0.0f, -5.0f, 40.0f, 6, 1, 1, 0, {10.0f, 0.0f, 360.0f}},
    {20.0f, -5.0f, 40.0f, 6, 1, 2, 0, {10.0f, 0.0f, 360.0f}},
    {-20.0f, -5.0f, 40.0f, 6, 1, 3, 0, {10.0f, 0.0f, 360.0f}},
    {0.0f, 0.0f, 0.0f, 13, 0, 0, 0, {0.0f, 0.0f, 0.0f}},
    {0.0f, 0.0f, 0.0f, 0, 0, 0, 0, {0.0f, 0.0f, 0.0f}},
    {0.0f, 0.0f, 0.0f, 0, 0, 0, 0, {0.0f, 0.0f, 0.0f}},
    {0.0f, 0.0f, 0.0f, 0, 0, 0, 0, {0.0f, 0.0f, 0.0f}},
    {0.0f, 0.0f, 0.0f, 0, 0, 0, 0, {0.0f, 0.0f, 0.0f}},
    {0.0f, 0.0f, 0.0f, 0, 0, 0, 0, {0.0f, 0.0f, 0.0f}},
    {0.0f, 0.0f, 0.0f, 0, 0, 0, 0, {0.0f, 0.0f, 0.0f}},
    {0.0f, 0.0f, 0.0f, 0, 0, 0, 0, {0.0f, 0.0f, 0.0f}},
};

static PalaceSandPlacement palaceTreePlacements[11] = {
    {{37.400001525878906f, 0.0f, 8.0f}, 7, {1, 1, 0}, {1.0f, 1.0f, 1.0f}, -35.0f},
    {{22.5f, 0.0f, -7.300000190734863f}, 7, {1, 1, 0}, {1.0f, 1.0f, 1.0f}, -25.0f},
    {{-22.5f, 0.0f, -7.300000190734863f}, 7, {1, 1, 0}, {1.0f, 1.0f, 1.0f}, 20.0f},
    {{-37.400001525878906f, 0.0f, 8.0f}, 7, {1, 1, 0}, {1.0f, 1.0f, 1.0f}, 0.0f},
    {{-43.34000015258789f, -3.5999999046325684f, 87.7969970703125f}, 7, {1, 1, 0}, {1.0f, 0.8500000238418579f, 1.0f}, -25.0f},
    {{-32.05500030517578f, -3.5999999046325684f, 101.77100372314453f}, 7, {1, 1, 0}, {1.0f, 0.800000011920929f, 1.0f}, -15.0f},
    {{31.884000778198242f, -3.5999999046325684f, 101.24600219726562f}, 7, {1, 1, 0}, {1.0f, 0.800000011920929f, 1.0f}, 20.0f},
    {{43.625999450683594f, -3.5999999046325684f, 87.91500091552734f}, 7, {1, 1, 0}, {1.0f, 0.8799999952316284f, 1.0f}, 25.0f},
    {{0.0f, 0.0f, 0.0f}, 13, {0, 0, 0}, {0.0f, 0.0f, 0.0f}, 0.0f},
    {{0.0f, 0.0f, 0.0f}, 0, {0, 0, 0}, {0.0f, 0.0f, 0.0f}, 0.0f},
    {{0.0f, 0.0f, 0.0f}, 0, {0, 0, 0}, {0.0f, 0.0f, 0.0f}, 0.0f},
};

static PalaceSandStarPlacement sandStarPlacementConfig[11] = {
    {{0.0f, 0.15000000596046448f, 60.0f}, 8, 1, 1, 0},
    {{20.0f, 0.15000000596046448f, 60.0f}, 8, 1, 2, 0},
    {{-20.0f, 0.15000000596046448f, 60.0f}, 8, 1, 3, 0},
    {{0.0f, 0.0f, 0.0f}, 13, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
};

static PalaceSandStarPlacement palaceDustPlacements[11] = {
    {{0.0f, 0.0f, 0.0f}, 11, 1, 1, 0},
    {{0.0f, 0.0f, 0.0f}, 13, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0, 0, 0, 0},
};

PalaceChompPlacement lbl_3_data_18890 = {
    {0.0f, 0.0f, 10.0f}, 0, {1, 1, 0}, {0.0f, -90.0f, 0.0f}, {30.0f, -120.0f, 0.0f}, {0.0f, 360.0f}, 0,
};

static u8 palaceFileTypes[26] = {
    1, 2, 2, 4, 2, 2, 2, 2, 4, 2, 2, 2, 2, 6, 6, 8, 8, 9, 8, 9, 8, 8, 8, 9, 0, 0,
};

f32 chompChainLinkWeight = 0.1f;

extern UIRecordDescriptor warioPalaceRecords[];
extern void fn_80035750(void* a, void* b, int c);

typedef struct _PalaceSandObj {
    /*0x00*/ u8 _00[0xA0];
    /*0xA0*/ s32 phase;
} PalaceSandObj;

typedef struct _PalaceIdObj {
    /*0x00*/ u8 _00[0xC0];
    /*0xC0*/ u8 id;
} PalaceIdObj;

typedef struct _PalaceLinkedObj {
    /*0x00*/ u8 _00[0xA0];
    /*0xA0*/ StadiumObject* nado;
    /*0xA4*/ PalaceIdObj* other;
    /*0xA8*/ u8 _A8[4];
    /*0xAC*/ u8 animPhase;
} PalaceLinkedObj;

static const u8 palaceFlameGlowColor[4] = {0x80, 0x20, 0x00, 0x00};
static const u8 palaceFlameShadeColor[4] = {'F', 'F', 'F', 0};
static const Vec palaceFlamePositions[4] = {
    {-49.05f, -42.19f, 131.5f}, {49.05f, -42.19f, 131.5f}, {73.5f, -42.19f, 108.5f}, {-73.5f, -42.19f, 108.5f}};
static const Vec chompRightHomePos = {60.0f, 0.0f, 40.0f};
static const Vec chompLeftHomePos = {-60.0f, 0.0f, 40.0f};
static const Vec chompChainAttachOffset[3] = {{-4.5f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}};

void palaceNado_setPosition(PalaceNadoObj* obj, f32 x, f32 y, f32 z, f32 restYaw, f32 yaw);

static inline SND_VOICEID palacePlayHazardSfx(s32 sound) {
    SND_VOICEID voice;
    u8 vol;
    s32 stadium = g_d_GameSettings.StadiumID;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        vol = lbl_3_data_84B8[sound * 2];
    } else {
        vol = stadiumHazardSoundFxRelated[stadium * 0x1E + sound * 2];
    }
    voice = sndFXStartEx(stadiumHazardSoundIDs[stadium] + sound, vol, 63, 0);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        vol = lbl_3_data_84B8[sound * 2 + 1];
    } else {
        vol = stadiumHazardSoundFxRelated[stadium * 0x1E + sound * 2 + 1];
    }
    sndFXCtrl(voice, 91, vol);
    return voice;
}

// .text:0x000D67CC size:0x2244 mapped:0x80715860
void loadWarioPalace(void** files) {
    Mtx m;
    Vec v;
    StadiumObject* o;
    PalaceTornadoPlacement* tornadoCfg;
    PalaceChompPlacement* chompCfg;
    PalaceSandPlacement* sandCfg;
    PalaceSandStarPlacement* starCfg;
    PalaceSandStarPlacement* sunCfg;
    u32 j;
    StadiumLink* chain;
    PalaceActEffect* effect;
    u32* ids;
    u32 n;
    u32 idx;
    u32 chompCount;
    u32 tornadoCount;
    u32 sandCount;
    u32 starCount;
    u32 sunCount;
    u32 propCount;
    u32 chompAnims;
    u32 i;
    u32 k;
    u32 chompBase;
    u32 chompBodyBase;
    u32 linkAnim;
    u32 tornadoBase;
    u32 ringAnim;
    u32 hazeAnim;
    u32 sandBase;
    u32 starBase;
    u32 sunBase;
    StadiumObject* entry;
    StadiumObject* link;
    PalaceNadoObj* nado;
    PalaceChompObj* chomp;
    f32 rot;
    u8 done;

    stadiumObjectCollision.preUpdateFunc = updateGameStatusFlag;
    done = FALSE;
    n = 0;
    ids = stadiumObjectCollision._34 = _OSAllocFromHeap(4, sizeof(palaceFileTypes) * sizeof(u32));
    processStadiumFileObjects(palaceFileTypes, sizeof(palaceFileTypes), (u8*)files, ids);
    palaceTextures[0] = (u32)files[0];
    tornadoVoice = -1;
    activeStadiumEmitterID = -1;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        palaceMinigameObjectLoading(files, ids);
        return;
    }

    starCount = 0;
    sunCount = 0;
    sandCount = 0;
    tornadoCount = 0;
    chompCount = 0;
    idx = 0;
    chompCfg = chompPlacementConfig;
    for (; chompCount < 2; chompCount++) {
        if (chompCfg[chompCount].usedFlag == 0xD) {
            break;
        }
    }
    tornadoCfg = TornadoPlacementConfig;
    chompAnims = chompCount * 3;
    propCount = chompCount + chompAnims;
    propCount += 1;
    for (; tornadoCount < 5; tornadoCount++) {
        if (tornadoCfg[tornadoCount].usedFlag == 0xD) {
            break;
        }
    }
    propCount += tornadoCount;
    propCount += 3;
    sandCfg = palaceTreePlacements;
    for (; sandCount < 10; sandCount++) {
        if (sandCfg[sandCount].kind == 0xD) {
            break;
        }
    }
    propCount += sandCount;
    starCfg = sandStarPlacementConfig;
    for (; starCount < 10; starCount++) {
        if (starCfg[starCount].usedFlag == 0xD) {
            break;
        }
    }
    propCount += starCount;
    sunCfg = palaceDustPlacements;
    for (; sunCount < 10; sunCount++) {
        if (sunCfg[sunCount].usedFlag == 0xD) {
            break;
        }
    }
    propCount += sunCount;
    stadiumObjectCollision.propCount = propCount;
    hugeAnimStruct.actorTables[3] = ActorObjectInitTable(propCount);

    for (i = 0; i < chompCount; idx++, i++) {
        chompBase = 0;
        animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[i + 1]], 0, 0);
    }
    chompBodyBase = idx;
    for (j = 0; j < chompAnims; idx++, j++) {
        animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[3]], 0, 0);
        actorSetAnimBank((ACTActor*)&hugeAnimStruct.actorTables[3]->entries[idx], (u32)files[ids[3] + 2]);
    }
    linkAnim = idx;
    animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[4]], 0, 0);
    idx++;
    tornadoBase = idx;
    for (i = 0; i < tornadoCount; idx++, i++) {
        animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[5]], 0, 0);
    }
    ringAnim = idx;
    animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[6]], 0, 0);
    idx++;
    hazeAnim = idx;
    animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[7]], 0, 0);
    idx++;
    sandBase = idx;
    for (i = 0; i < sandCount; idx++, i++) {
        animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[8]], 0, 0);
        actorSetAnimBank((ACTActor*)&hugeAnimStruct.actorTables[3]->entries[idx], (u32)files[ids[8] + 2]);
    }
    starBase = idx;
    for (i = 0; i < starCount; idx++, i++) {
        animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[i + 9]], 0, 0);
    }
    sunBase = idx;
    for (i = 0; i < sunCount; idx++, i++) {
        animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[12]], 0, 0);
    }
    for (i = 0; i < propCount; i++) {
        storeActorDrawArgs(&hugeAnimStruct.actorTables[3]->entries[i], 4, stadiumObjectCollision.lights[0],
                    stadiumObjectCollision.lights[1], stadiumObjectCollision.lights[2],
                    stadiumObjectCollision.lights[3]);
    }

    if (files[ids[15]] != NULL && files[ids[16]] != NULL && files[ids[17]] != NULL) {
        adjustInternalPointers(files[ids[15]]);
        adjustInternalPointers(files[ids[16]]);
        for (i = 0; i < chompCount; i++) {
            ACTActorRelated(files[ids[i + 15]], &hugeAnimStruct.actorTables[3]->entries[chompBase + i]);
        }
        for (i = 0; i < chompCount; i++) {
            effect = &chompMorphs[i];
            if (i == 0) {
                effect->file = (u32)files[ids[17]];
                actRelated(files[ids[15]], effect);
            } else {
                memcpy(effect, &chompMorphs[i - 1], sizeof(PalaceActEffect));
                effect->srcFile = (u32)files[ids[i + 15]];
            }
            actorRelated(effect, 0, 1);
        }
    }
    if (files[ids[18]] != NULL && files[ids[19]] != NULL) {
        adjustInternalPointers(files[ids[18]]);
        for (i = 0; i < sunCount; i++) {
            ACTActorRelated(files[ids[i + 18]], &hugeAnimStruct.actorTables[3]->entries[sunBase + i]);
        }
        for (i = 0; i < sunCount; i++) {
            effect = &palaceDustMorphs[i];
            if (i == 0) {
                effect->file = (u32)files[ids[19]];
                actRelated(files[ids[18]], effect);
            } else {
                memcpy(effect, &palaceDustMorphs[i - 1], sizeof(PalaceActEffect));
                effect->srcFile = (u32)files[ids[i + 18]];
            }
            actorRelated(effect, 0, 0);
        }
    }
    if (files[ids[20]] != NULL && files[ids[21]] != NULL && files[ids[22]] != NULL && files[ids[23]] != NULL) {
        adjustInternalPointers(files[ids[20]]);
        adjustInternalPointers(files[ids[21]]);
        adjustInternalPointers(files[ids[22]]);
        for (i = 0; i < starCount; i++) {
            ACTActorRelated(files[ids[i + 20]], &hugeAnimStruct.actorTables[3]->entries[starBase + i]);
        }
        for (i = 0; i < starCount; i++) {
            effect = &sandStarMorphs[i];
            if (i == 0) {
                effect->file = (u32)files[ids[23]];
                actRelated(files[ids[20]], effect);
            } else {
                memcpy(effect, &sandStarMorphs[i - 1], sizeof(PalaceActEffect));
                effect->srcFile = (u32)files[ids[i + 20]];
            }
            actorRelated(effect, 0, 0);
        }
    }
    fn_80035750(files[ids[25]], files[ids[24]], 5);
    palaceHitMarkerScene = (PalaceGfxScene*)insertSceneTask(palaceHitMarker_update, 2);
    addGraphicsElementToScene((DrawingSceneStruct*)palaceHitMarkerScene, warioPalaceRecords);
    chainChomp_initChains();

    stadiumObjectCollision.objectCount = 67;
    stadiumObjectCollision.objects = _OSAllocFromHeap(32, 67 * sizeof(StadiumObject));
    memset(stadiumObjectCollision.objects, 0, 67 * sizeof(StadiumObject));
    stadiumObjectCollision.objectsRelated = _OSAllocFromHeap(32, 67 * sizeof(StadiumObject));
    memset(stadiumObjectCollision.objectsRelated, 0, 67 * sizeof(StadiumObject));
    o = stadiumObjectCollision.objects;
    entry = o;
    palaceFirstChomp = 0;
    idx = 0;
    for (i = 0; i < 2; chompCfg++, i++) {
        if (chompCfg->usedFlag == 0xD) {
            done = TRUE;
        }
        if (done) {
            for (k = i; k < 2; k++) {
                chompPlacementConfig[k].usedFlag = 0xD;
            }
            break;
        }
        chomp = (PalaceChompObj*)entry;
        chomp->_9D[0] = chompCfg->usedFlag;
        if (chompCfg->sideSelector == 0) {
            chomp->homePos = (Vec*)&chompLeftHomePos;
        } else {
            chomp->homePos = (Vec*)&chompRightHomePos;
        }
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[chompBase + i];
        o->triangles = files[ids[13]];
        o->callback = palaceChainChompControl;
        o->func = (int (*)(int, int, void*))chomp_ballHit;
        o->_90b1 = 1;
        o->fadeByDepth = TRUE;
        chomp->index = i;
        o->alpha = 0xFF;
        o->preDraw = chomp_setEyeTexture;
        o->effect = (StadiumObjectEffect*)&chompMorphs[i];
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = 1;
        if (chompCfg->sideSelector == 0) {
            chomp->links = chompChainLinksLeft;
        } else {
            chomp->links = chompChainLinksRight;
        }
        chomp_resetForInning(chomp);
        entry = ++o;
        palaceChompCount++;
        n++;
        idx++;
    }

    done = FALSE;
    for (i = 0; i < 6; i++) {
        if (chompPlacementConfig[i / 3].usedFlag == 0xD) {
            done = TRUE;
        }
        if (done) {
            break;
        }
        link = &stadiumObjectCollision.objects[i / 3];
        rot = -chompPlacementConfig[i / 3].sleepRotation.y;
        entry->_9D[0] = 1;
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[chompBodyBase + i];
        o->triangles = NULL;
        o->callback = (void (*)(StadiumObject*))chompZzz_update;
        o->func = NULL;
        o->hasShadow = FALSE;
        o->_90b1 = 0;
        ((PalaceSpinObj*)entry)->rate = ((ACTActor*)o->model)->animSpeed;
        o->fadeByDepth = FALSE;
        ((Control*)o)->type = 0;
        PSMTXRotRad(m, 'Y', 0.017453292f * rot);
        v.x = 4.5f;
        v.y = 9.0f;
        v.z = 0.0f;
        PSMTXMultVec(m, &v, &v);
        CTRLSetTranslation((Control*)o, v.x + chompPlacementConfig[i / 3].position.x,
                           chompPlacementConfig[i / 3].position.y - v.y, v.z + chompPlacementConfig[i / 3].position.z);
        CTRLSetScale((Control*)o, 0.75f, 0.75f, 0.75f);
        o->alpha = 0xFF;
        o->preDraw = chompZzz_faceCamera;
        o->effect = NULL;
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = 1;
        ((PalaceSpinObj*)entry)->stateFlag = &link->_CA;
        entry->_9C = i;
        ((PalaceSpinObj*)entry)->timer = i % 3 * 30;
        ((PalaceSpinObj*)entry)->_AD = 0;
        n++;
        idx++;
        entry = ++o;
    }

    for (i = 0; i < 14; i++) {
        link = (void*)entry;
        chain = chompChainLinksRight;
        if (i / 7 == 0) {
            chain = chompChainLinksLeft;
        }
        link->anchorA = &chain[i % 7];
        link->anchorB = &chain[i % 7 + 1];
        link->_9D[0] = 2;
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[linkAnim];
        if (linkAnim != idx) {
            idx++;
        }
        o->triangles = NULL;
        o->callback = chainChomp_updateLink;
        o->func = NULL;
        o->hasShadow = TRUE;
        o->_90b1 = 0;
        o->fadeByDepth = TRUE;
        chainChomp_orientLink(link);
        PSVECAdd(&link->anchorB->pos, &link->anchorA->pos, &link->pos);
        PSVECScale(&link->pos, 0.5f, &link->pos);
        CTRLSetTranslation((Control*)o, link->pos.x, -link->pos.y, link->pos.z);
        CTRLSetScale((Control*)o, 0.75f, 0.75f, 0.75f);
        o->alpha = 0xFF;
        o->preDraw = (void (*)(StadiumObject*))chainChomp_preDrawLink;
        o->effect = NULL;
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = 1;
        n++;
        entry = ++o;
        link->_9C = i;
    }

    done = FALSE;
    palaceFirstNado = n;
    for (i = 0; i < 5; i++, tornadoCfg++) {
        if (tornadoCfg->usedFlag == 0xD) {
            done = TRUE;
        }
        if (done) {
            for (k = i; k < 6; k++) {
                TornadoPlacementConfig[i].usedFlag = 0xD;
            }
            break;
        }
        nado = (PalaceNadoObj*)entry;
        nado->_9D[0] = tornadoCfg->usedFlag;
        nado->index = i;
        nado->_D2[0] = n;
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[tornadoBase + i];
        o->triangles = NULL;
        o->callback = palaceNado_update;
        o->func = NULL;
        o->hasShadow = TRUE;
        o->_90b1 = o->hasShadow && o->triangles != NULL;
        CTRLGetQuat((Control*)(((PalaceModelRoot*)nado->model->root)->next->ctrlBlock + 0x1C),
                    &nado->quat.x, &nado->quat.y, &nado->quat.z, &nado->quat.w);
        palaceNado_reset(nado);
        o->fadeByDepth = TRUE;
        o->alpha = 0xFF;
        o->effect = NULL;
        o->preDraw = (void (*)(StadiumObject*))palaceNado_preDraw;
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = 1;
        o->shadowEnabled = 1;
        entry = ++o;
        n++;
        palaceNadoCount++;
    }

    palaceFirstNadoRing = n;
    for (i = 0; i < palaceNadoCount; i++) {
        entry->_9D[0] = 4;
        entry->_9C = i;
        ((PalaceNadoRingObj*)entry)->source = &stadiumObjectCollision.objects[palaceFirstNado + i];
        ((PalaceIdObj*)entry)->id = n;
        ((PalaceNadoRingObj*)entry)->radius = 1.0f;
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[ringAnim];
        o->triangles = NULL;
        o->callback = palaceNadoRing_update;
        o->func = NULL;
        o->hasShadow = TRUE;
        o->_90b1 = o->hasShadow && o->triangles != NULL;
        ((Control*)o)->type = 0;
        CTRLSetTranslation((Control*)o, ((PalaceNadoRingObj*)entry)->source->pos.x, 0.0f,
                           ((PalaceNadoRingObj*)entry)->source->pos.z);
        *(Vec*)&((PalaceNadoRingObj*)entry)->baseX = ((PalaceNadoRingObj*)entry)->source->pos;
        *(f32*)&((PalaceNadoRingObj*)entry)->_A8 = 0.0f;
        o->fadeByDepth = ((PalaceNadoRingObj*)entry)->source->fadeByDepth;
        o->alpha = 0xFF;
        o->effect = NULL;
        o->preDraw = (void (*)(StadiumObject*))palaceNadoRing_preDraw;
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = ((PalaceNadoRingObj*)entry)->source->drawPass;
        entry = ++o;
        palaceNadoRingCount++;
        n++;
    }

    palaceFirstNadoSand = n;
    for (i = 0; i < palaceNadoCount; i++) {
        entry->_9D[0] = 5;
        entry->_9C = i;
        ((PalaceLinkedObj*)entry)->nado = &stadiumObjectCollision.objects[palaceFirstNado + i];
        ((PalaceLinkedObj*)entry)->other = (PalaceIdObj*)&stadiumObjectCollision.objects[palaceFirstNadoRing + i];
        ((PalaceLinkedObj*)entry)->animPhase = n;
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[hazeAnim];
        o->triangles = NULL;
        o->callback = palaceNadoSand_update;
        o->func = NULL;
        o->hasShadow = TRUE;
        o->_90b1 = 0;
        ((Control*)o)->type = 0;
        CTRLSetTranslation((Control*)o, ((PalaceLinkedObj*)entry)->nado->pos.x, 0.0f,
                           ((PalaceLinkedObj*)entry)->nado->pos.z);
        o->fadeByDepth = ((PalaceLinkedObj*)entry)->nado->fadeByDepth;
        o->alpha = 0xFF;
        o->effect = NULL;
        o->preDraw = (void (*)(StadiumObject*))palaceNadoSand_preDraw;
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = ((PalaceLinkedObj*)entry)->nado->fadeByDepth;
        entry = ++o;
        palaceNadoSandCount++;
        n++;
    }

    done = FALSE;
    for (i = 0; i < 10; sandCfg++, i++) {
        if (sandCfg->kind == 0xD) {
            done = TRUE;
        }
        if (done) {
            for (k = i; k < 11; k++) {
                palaceTreePlacements[k].kind = 0xD;
            }
            break;
        }
        entry->_9D[0] = sandCfg->kind;
        ((PalaceSandObj*)entry)->phase = i * 30;
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[sandBase + i];
        o->triangles = NULL;
        o->callback = palaceTree_update;
        o->func = NULL;
        o->hasShadow = TRUE;
        o->_90b1 = o->hasShadow && o->triangles != NULL;
        ((Control*)o)->type = 0;
        CTRLSetScale((Control*)o, sandCfg->scale.x, sandCfg->scale.y, sandCfg->scale.z);
        CTRLSetTranslation((Control*)o, sandCfg->pos.x, sandCfg->pos.y, sandCfg->pos.z);
        CTRLSetRotation((Control*)o, 0.0f, -sandCfg->rotY, 0.0f);
        o->fadeByDepth = FALSE;
        o->alpha = 0xFF;
        o->effect = NULL;
        o->preDraw = (void (*)(StadiumObject*))palaceTree_preDraw;
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = 1;
        entry = ++o;
        n++;
    }

    palaceFirstSandStar = n;
    done = FALSE;
    for (i = 0; i < 10; i++, starCfg++) {
        if (starCfg->usedFlag == 0xD) {
            done = TRUE;
        }
        if (done) {
            for (k = i; k < 11; k++) {
                memset(&sandStarPlacementConfig[k], 0, sizeof(PalaceSandStarPlacement));
                sandStarPlacementConfig[k].usedFlag = 0xD;
            }
            break;
        }
        entry->_9D[0] = i + 8;
        entry->_9C = i;
        ((PalaceStarObj*)entry)->awarded = 0;
        ((PalaceStarObj*)entry)->effect = NULL;
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[starBase + i];
        o->triangles = files[ids[14]];
        o->callback = (void (*)(StadiumObject*))palaceSandStar_update;
        o->func = (int (*)(int, int, void*))palaceSandStar_ballHit;
        o->hasShadow = TRUE;
        o->_90b1 = o->hasShadow && o->triangles != NULL;
        ((Control*)o)->type = 0;
        CTRLSetTranslation((Control*)o, starCfg->pos.x, -starCfg->pos.y, starCfg->pos.z);
        o->fadeByDepth = TRUE;
        o->alpha = 0xFF;
        n++;
        o->effect = NULL;
        o->preDraw = (void (*)(StadiumObject*))palaceSandStar_preDraw;
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = 1;
        entry = ++o;
        palaceSandStarCount++;
    }

    done = FALSE;
    for (i = 0; i < 10; i++, sunCfg++) {
        if (sunCfg->usedFlag == 0xD) {
            done = TRUE;
        }
        if (done) {
            for (k = i; k < 11; k++) {
                palaceTreePlacements[k].kind = 0xD;
            }
            break;
        }
        entry->_9D[0] = sunCfg->usedFlag;
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[sunBase + i];
        o->triangles = NULL;
        o->callback = (void (*)(StadiumObject*))palaceDust_update;
        o->func = NULL;
        o->hasShadow = TRUE;
        o->_90b1 = o->hasShadow && o->triangles != NULL;
        ((Control*)o)->type = 0;
        CTRLSetTranslation((Control*)o, sunCfg->pos.x, sunCfg->pos.y, sunCfg->pos.z);
        o->fadeByDepth = TRUE;
        o->alpha = 0xFF;
        n++;
        o->effect = (StadiumObjectEffect*)&palaceDustMorphs[i];
        o->preDraw = (void (*)(StadiumObject*))palaceDust_preDraw;
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = 1;
        o->customZMode = 1;
        o->zCompare = 1;
        o->zAlways = 1;
        o->zUpdate = 0;
        entry = ++o;
    }

    stadiumObjectCollision.vertexDataArray = NULL;
    initWarioPalaceCollisionBoxes();
    palaceFlame_spawnAll();
    fn_3_B97C8(palaceHitMarker_stop);
}


// .text:0x000D6514 size:0x2B8 mapped:0x807155A8
void initWarioPalaceCollisionBoxes(void) {
    s32 idx;
    int size;

    size = stadiumObjectCollision.objectCount * sizeof(u16) + stadiumObjectCollision.objectCount * sizeof(s32) +
           stadiumObjectCollision.objectCount * sizeof(f32) + stadiumObjectCollision.objectCount * sizeof(Vec) * 2;
    if (stadiumObjectCollision.vertexDataArray == NULL) {
        stadiumObjectCollision.vertexDataArray = _OSAllocFromHeap(4, size);
        stadiumObjectCollision.hazardData = (s32*)(stadiumObjectCollision.vertexDataArray + stadiumObjectCollision.objectCount);
        stadiumObjectCollision.vertexData = (f32*)(stadiumObjectCollision.hazardData + stadiumObjectCollision.objectCount);
        stadiumObjectCollision.vertexOffsets =
            (u16*)(stadiumObjectCollision.vertexData + stadiumObjectCollision.objectCount);
    }
    memset(stadiumObjectCollision.vertexDataArray, 0, size);
    idx = 0;
    processPalaceChompBoundingBoxes(&idx);
    processPalaceSandStarBoundingBoxes(&idx);
    stadiumObjectCollision.boundingBoxCount = idx;
}

// .text:0x000D62F0 size:0x224 mapped:0x80715384
void processPalaceChompBoundingBoxes(s32* idx) {
    PalaceObjControl ctrl;
    Mtx m;
    int off;
    StadiumObject* obj;
    int i;
    int k;

    for (i = 0; i < palaceChompCount; i++) {
        off = (u16)(stadiumObjectCollision.vertexOffsets[*idx - 1] + stadiumObjectCollision.hazardData[*idx - 1]);
        stadiumObjectCollision.vertexOffsets[*idx] = off;
        k = palaceFirstChomp + i;
        ((s32*)stadiumObjectCollision.vertexData)[off] = k;
        stadiumObjectCollision.hazardData[*idx]++;
        obj = &stadiumObjectCollision.objects[k];
        ctrl = *(PalaceObjControl*)obj;
        CTRLBuildMatrix(&ctrl.ctrl, m);
        transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
        CTRLSetTranslation(&ctrl.ctrl, 14.250000447034836 + chompPlacementConfig[obj->_9C].position.x,
                           -(9.375f + chompPlacementConfig[obj->_9C].position.y),
                           14.250000447034836 + chompPlacementConfig[obj->_9C].position.z);
        CTRLBuildMatrix(&ctrl.ctrl, m);
        transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
        CTRLSetTranslation(&ctrl.ctrl, chompPlacementConfig[obj->_9C].position.x - 14.250000447034836,
                           -(9.375f + chompPlacementConfig[obj->_9C].position.y),
                           chompPlacementConfig[obj->_9C].position.z - 14.250000447034836);
        CTRLBuildMatrix(&ctrl.ctrl, m);
        transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
        if ((u32)stadiumObjectCollision.hazardData[*idx] != 0) {
            storeBoundingBoxCoordinates(&((Vec*)stadiumObjectCollision.vertexDataArray)[*idx * 2],
                                        &((Vec*)stadiumObjectCollision.vertexDataArray)[*idx * 2 + 1]);
            (*idx)++;
        }
    }
}

// .text:0x000D60C0 size:0x230 mapped:0x80715154
void processPalaceTornadoBoundingBoxes(s32* idx) {
    PalaceObjControl ctrl;
    Mtx m;
    int off;
    PalaceTornadoPlacement* cfg;
    StadiumObject* obj;
    int i;
    int j;
    int k;

    for (i = 0; i < 3; i++) {
        off = (u16)(stadiumObjectCollision.vertexOffsets[*idx - 1] + stadiumObjectCollision.hazardData[*idx - 1]);
        stadiumObjectCollision.vertexOffsets[*idx] = off;
        initBoundingBoxLimits();
        for (j = 0; j < palaceNadoCount; j++) {
            cfg = &TornadoPlacementConfig[j];
            if (i == cfg->group && cfg->usedFlag != 0xD) {
                if (stadiumObjectCollision.objects[j + palaceFirstNado]._90b1) {
                    k = j + palaceFirstNado;
                    ((s32*)stadiumObjectCollision.vertexData)[off] = k;
                    stadiumObjectCollision.hazardData[*idx]++;
                    obj = &stadiumObjectCollision.objects[k];
                    off++;
                    ctrl = *(PalaceObjControl*)obj;
                    CTRLSetTranslation(&ctrl.ctrl, TornadoPlacementConfig[obj->_9C].restPos.x,
                                       -(TornadoPlacementConfig[obj->_9C].restPos.y - 0.5),
                                       TornadoPlacementConfig[obj->_9C].restPos.z);
                    CTRLBuildMatrix(&ctrl.ctrl, m);
                    transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
                    CTRLSetTranslation(&ctrl.ctrl, TornadoPlacementConfig[obj->_9C].restPos.x,
                                       -(0.5 + TornadoPlacementConfig[obj->_9C].restPos.y),
                                       TornadoPlacementConfig[obj->_9C].restPos.z);
                    CTRLBuildMatrix(&ctrl.ctrl, m);
                    transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
                }
            }
        }
        if ((u32)stadiumObjectCollision.hazardData[*idx] != 0) {
            storeBoundingBoxCoordinates(&((Vec*)stadiumObjectCollision.vertexDataArray)[*idx * 2],
                                        &((Vec*)stadiumObjectCollision.vertexDataArray)[*idx * 2 + 1]);
            (*idx)++;
        }
    }
}

// .text:0x000D5E80 size:0x240 mapped:0x80714F14
void processPalaceUnusedHazardBoundingBoxes(s32* idx) {
    PalaceObjControl ctrl;
    Mtx m;
    int off;
    PalaceSlotPlacement* cfg;
    StadiumObject* obj;
    int i;
    int j;
    int k;
    f32 r;

    for (i = 0; i < 5; i++) {
        off = (u16)(stadiumObjectCollision.vertexOffsets[*idx - 1] + stadiumObjectCollision.hazardData[*idx - 1]);
        stadiumObjectCollision.vertexOffsets[*idx] = off;
        initBoundingBoxLimits();
        for (j = 0; j < palaceUnusedHazardCount; j++) {
            cfg = &palaceUnusedHazardPlacements[j];
            if (i == cfg->group && cfg->usedFlag != 0xD) {
                k = j + palaceFirstUnusedHazard;
                if (stadiumObjectCollision.objects[k]._90b1) {
                    ((s32*)stadiumObjectCollision.vertexData)[off] = k;
                    stadiumObjectCollision.hazardData[*idx]++;
                    obj = &stadiumObjectCollision.objects[k];
                    off++;
                    ctrl = *(PalaceObjControl*)obj;
                    CTRLBuildMatrix(&ctrl.ctrl, m);
                    transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
                    r = *(f32*)&obj->anchorA;
                    CTRLSetTranslation(&ctrl.ctrl, r + palaceUnusedHazardPlacements[obj->_9C].x, 0.0f,
                                       r + palaceUnusedHazardPlacements[obj->_9C].z);
                    CTRLBuildMatrix(&ctrl.ctrl, m);
                    transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
                    r = *(f32*)&obj->anchorA;
                    CTRLSetTranslation(&ctrl.ctrl, palaceUnusedHazardPlacements[obj->_9C].x - r, 0.0f,
                                       palaceUnusedHazardPlacements[obj->_9C].z - r);
                    CTRLBuildMatrix(&ctrl.ctrl, m);
                    transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
                }
            }
        }
        if ((u32)stadiumObjectCollision.hazardData[*idx] != 0) {
            storeBoundingBoxCoordinates(&((Vec*)stadiumObjectCollision.vertexDataArray)[*idx * 2],
                                        &((Vec*)stadiumObjectCollision.vertexDataArray)[*idx * 2 + 1]);
            (*idx)++;
        }
    }
}

// .text:0x000D5C8C size:0x1F4 mapped:0x80714D20
void processPalaceSandStarBoundingBoxes(s32* idx) {
    Mtx m;
    Mtx scale;
    PalaceObjControl ctrl;
    int off;
    PalaceSandStarPlacement* cfg;
    StadiumObject* obj;
    int i;
    int j;
    int k;

    PSMTXIdentity(scale);
    PSMTXScale(scale, 2.0f, 2.0f, 2.0f);
    for (i = 0; i < 5; i++) {
        off = (u16)(stadiumObjectCollision.vertexOffsets[*idx - 1] + stadiumObjectCollision.hazardData[*idx - 1]);
        stadiumObjectCollision.vertexOffsets[*idx] = off;
        initBoundingBoxLimits();
        for (j = 0; j < palaceSandStarCount; j++) {
            cfg = &sandStarPlacementConfig[j];
            if (i == cfg->group && cfg->usedFlag != 0xD) {
                k = j + palaceFirstSandStar;
                if (stadiumObjectCollision.objects[k]._90b1) {
                    ((s32*)stadiumObjectCollision.vertexData)[off] = k;
                    stadiumObjectCollision.hazardData[*idx]++;
                    obj = &stadiumObjectCollision.objects[k];
                    off++;
                    ctrl = *(PalaceObjControl*)obj;
                    CTRLBuildMatrix(&ctrl.ctrl, m);
                    PSMTXConcat(m, scale, m);
                    transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
                    m[1][3] *= 100.0f;
                    transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
                }
            }
        }
        if ((u32)stadiumObjectCollision.hazardData[*idx] != 0) {
            storeBoundingBoxCoordinates(&((Vec*)stadiumObjectCollision.vertexDataArray)[*idx * 2],
                                        &((Vec*)stadiumObjectCollision.vertexDataArray)[*idx * 2 + 1]);
            (*idx)++;
        }
    }
}

// .text:0x000D5B6C size:0x120 mapped:0x80714C00
void processPalaceSingleBoundingBox(s32* idx) {
    PalaceObjControl ctrl;
    Mtx m;
    int off;
    StadiumObject* obj;

    off = (u16)(stadiumObjectCollision.vertexOffsets[*idx - 1] + stadiumObjectCollision.hazardData[*idx - 1]);
    stadiumObjectCollision.vertexOffsets[*idx] = off;
    ((s32*)stadiumObjectCollision.vertexData)[off] = palaceSingleBoxObject;
    stadiumObjectCollision.hazardData[*idx]++;
    obj = &stadiumObjectCollision.objects[palaceSingleBoxObject];
    ctrl = *(PalaceObjControl*)obj;
    CTRLBuildMatrix(&ctrl.ctrl, m);
    transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
    storeBoundingBoxCoordinates(&((Vec*)stadiumObjectCollision.vertexDataArray)[*idx * 2],
                                &((Vec*)stadiumObjectCollision.vertexDataArray)[*idx * 2 + 1]);
    (*idx)++;
}

// .text:0x000D55EC size:0x580 mapped:0x80714680
void palace_sortObjectsByDepth(Mtx view, struct _StadiumDrawOrder* order) {
    s32 slots[3];
    Vec pos;
    StadiumDrawOrder sorted[3];
    PalaceLinkedObj* linked;
    StadiumObject* obj;
    void* scratch;
    s32 count;
    s32 remaining;
    s32 i;

    if (stadiumObjectCollision.gameStatusIsLiveBall) {
        count = 0;
        obj = &stadiumObjectCollision.objects[stadiumObjectCollision.objectCount - 1];
        i = stadiumObjectCollision.objectCount - 1;
        do {
            if (!obj->hasShadow) {
                order[count].depth = -512.0f;
                order[count].index = i;
                count++;
            }
            obj--;
        } while (i-- != 0);
        obj = &stadiumObjectCollision.objects[stadiumObjectCollision.objectCount - 1];
        i = stadiumObjectCollision.objectCount - 1;
        remaining = stadiumObjectCollision.objectCount;
        do {
            if (obj->hasShadow) {
                if (obj->fadeByDepth) {
                    CTRLGetTranslation((Control*)obj, &pos.x, &pos.y, &pos.z);
                    PSMTXMultVec(view, &pos, &pos);
                    remaining--;
                    order[remaining].depth = pos.z;
                    order[remaining].index = i;
                } else {
                    order[count].depth = -512.0f;
                    order[count].index = i;
                    count++;
                }
            }
            obj--;
        } while (i-- != 0);
        scratch = allocateAlignedMemoryBlock(0x20, (stadiumObjectCollision.objectCount - remaining) * sizeof(StadiumDrawOrder));
        mergeSort(&order[remaining], scratch, stadiumObjectCollision.objectCount - remaining, sizeof(StadiumDrawOrder),
                    (s32(*)(const f32*, const f32*))palace_compareF32);
        freeAlignedMemoryBlock(scratch);
        scratch = allocateAlignedMemoryBlock(0x20, (stadiumObjectCollision.objectCount - remaining) * sizeof(StadiumDrawOrder));
        for (i = 0; i < palaceNadoSandCount; i++) {
            linked = (PalaceLinkedObj*)&stadiumObjectCollision.objects[palaceFirstNadoSand + i];
            if (linked->nado->_D1 != 0) {
                slots[0] = palace_findObjectIndexById(linked->animPhase);
                slots[1] = palace_findObjectIndexById(linked->nado->_D2[0]);
                slots[2] = palace_findObjectIndexById(linked->other->id);
                sorted[0] = order[slots[0]];
                sorted[1] = order[slots[1]];
                sorted[2] = order[slots[2]];
                mergeSort(slots, scratch, 3, sizeof(s32), (s32(*)(const f32*, const f32*))palace_compareU32);
                order[slots[0]] = sorted[0];
                order[slots[1]] = sorted[1];
                order[slots[2]] = sorted[2];
            }
        }
        freeAlignedMemoryBlock(scratch);
        palace_fadeObjectsInFrontOfBall(view);
    } else {
        obj = stadiumObjectCollision.objects;
        for (i = 0; i < stadiumObjectCollision.objectCount; i++) {
            CTRLGetTranslation((Control*)obj, &pos.x, &pos.y, &pos.z);
            order[i].depth = 1.0f;
            order[i].index = i;
        }
    }
}

// .text:0x000D5494 size:0x158 mapped:0x80714528
void palace_fadeObjectsInFrontOfBall(Mtx view) {
    Vec pos;
    StadiumObject* obj;
    StadiumDrawOrder* entry;
    u32 i;

    memcpy(&pos, &g_Ball, sizeof(Vec));
    PSMTXMultVec(view, &pos, &pos);
    for (i = 0; i < stadiumObjectCollision.objectCount; i++) {
        entry = &stadiumObjectCollision.objectScratch[i];
        obj = &stadiumObjectCollision.objects[entry->index];

        if (obj->hasShadow) {
            u8 kind = obj->_9D[0];

            if (kind == 0 || kind == 4 || kind == 5 || (kind > 7 && kind < 11)) {
                entry->depth = 1.0f;
            } else if (entry->depth < 2.0f + pos.z) {
                entry->depth = 1.0f;
            } else if (entry->depth > 10.0f + pos.z) {
                entry->depth = 0.25f;
            } else {
                entry->depth = 1.0 - 0.75f * ((entry->depth - (2.0f + pos.z)) / 8.0f);
            }
        }
    }
}

// .text:0x000D5470 size:0x24 mapped:0x80714504
int palace_compareF32(const f32* a, const f32* b) {
    f32 x = *a;
    f32 y = *b;

    if (x < y) {
        return -1;
    }
    return x > y;
}

// .text:0x000D5444 size:0x2C mapped:0x807144D8
int palace_compareU32(const u32* a, const u32* b) {
    u32 x = *a;
    u32 y = *b;

    if (x < y) {
        return -1;
    }
    return x > y;
}

// .text:0x000D53C0 size:0x84 mapped:0x80714454
int palace_findObjectIndexById(u8 id) {
    u32 i;

    for (i = stadiumObjectCollision.objectCount; i != 0; i--) {
        if (id == stadiumObjectCollision.objectScratch[i - 1].index) {
            return i - 1;
        }
    }
    OSPanic("sta_c2.c", 0x863,
            "//OZ \x96\xDF\x82\xE8\x92\x6C\x82\xCC\x96\xB3\x82\xA2\x95\x94\x95\xAA\x82\xC9\x97\x88\x82\xDC\x82\xB5\x82\xBD\x81\x42\n");
    return 0;
}

// .text:0x000D511C size:0x2A4 mapped:0x807141B0
void chainChomp_initChains(void) {
    memset(&chainChompPhysicsParams, 0, sizeof(ChainChompPhysicsParams));
    chainChompPhysicsParams.restLength = 1.755f;
    chainChompPhysicsParams.restitution = 0.5f;
    chainChompPhysicsParams.stiffness = 300.0f;
    chainChompPhysicsParams.damping = 20.0f;
    chainChompPhysicsParams.groundFriction = 1.5f;
    chainChompPhysicsParams.dragCoefficient = 0.001f;
    chainChompPhysicsParams.solverIterations = 8;
    chainChompPhysicsParams.externalForceScale = 1.0f / chainChompPhysicsParams.solverIterations / 60.0f;
    chainChompPhysicsParams.dampingA = chainChompPhysicsParams.externalForceScale * chainChompPhysicsParams.externalForceScale;
    chainChompPhysicsParams.dampingB = 1.0f / (2.0f * chainChompPhysicsParams.externalForceScale);
    chainChomp_initLinks(chompChainLinksLeft);
    chainChomp_initLinks(chompChainLinksRight);
}

// .text:0x000D501C size:0x100 mapped:0x807140B0
void chainChomp_initLinks(StadiumLink* links) {
    u32 i;

    if (links != NULL) {
        memset(links, 0, sizeof(StadiumLink));
        for (i = 0; i < 8; i++) {
            if (i == 7) {
                links[i].weight = chompChainLinkWeight;
                links[i].radius = 0.504375f;
                links[i].pinned = TRUE;
            } else {
                if (i == 0) {
                    links[i].pinned = TRUE;
                }
                links[i].weight = chompChainLinkWeight;
                links[i].radius = 0.504375f;
            }
            links[i].mobility = 1.0f / links[i].weight;
            memset(&links[i].pos, 0, sizeof(Vec) * 2);
            memset(&links[i].vel, 0, sizeof(Vec));
            memset(&links[i].accel, 0, sizeof(Vec));
        }
    }
}

// .text:0x000D4E00 size:0x21C mapped:0x80713E94
void chomp_resetForInning(PalaceChompObj* obj) {
    obj->state = rand() % 10;
    if (obj->state < 3) {
        obj->state = PALACE_CHOMP_ASLEEP;
        actorRelated(obj->effect, 0, 2);
    } else {
        obj->state = PALACE_CHOMP_AWAKE;
        actorRelated(obj->effect, 0, 1);
    }
    obj->priorState = obj->state;
    obj->hasShadow = TRUE;
    ((Control*)obj)->type = 0;
    CTRLSetScale((Control*)obj, 0.75f, 0.75f, 0.75f);
    if (obj->state == PALACE_CHOMP_ASLEEP) {
        CTRLSetRotation((Control*)obj, chompPlacementConfig[obj->index].sleepRotation.x,
                        -chompPlacementConfig[obj->index].sleepRotation.y,
                        chompPlacementConfig[obj->index].sleepRotation.z);
        obj->yaw = -chompPlacementConfig[obj->index].sleepRotation.y;
    } else {
        CTRLSetRotation((Control*)obj, chompPlacementConfig[obj->index].awakeRotation.x,
                        -chompPlacementConfig[obj->index].awakeRotation.y,
                        chompPlacementConfig[obj->index].awakeRotation.z);
        obj->yaw = -chompPlacementConfig[obj->index].awakeRotation.y;
    }
    CTRLSetTranslation((Control*)obj, chompPlacementConfig[obj->index].position.x,
                       chompPlacementConfig[obj->index].position.y, chompPlacementConfig[obj->index].position.z);
    obj->pos.x = chompPlacementConfig[obj->index].position.x;
    obj->pos.y = -chompPlacementConfig[obj->index].position.y;
    obj->pos.z = chompPlacementConfig[obj->index].position.z;
    chainChomp_layOutChain((StadiumObject*)obj);
    obj->flags = 0;
    obj->attacksRemaining = 1;
    if (activeStadiumEmitterID != -1) {
        updateAndRemoveStadiumEmitter(activeStadiumEmitterID);
        activeStadiumEmitterID = -1;
    }
    obj->_CD = 1;
}

// .text:0x000D4CA4 size:0x15C mapped:0x80713D38
void chomp_resetPosition(PalaceChompObj* obj) {
    ((Control*)obj)->type = 0;
    CTRLSetScale((Control*)obj, 0.75f, 0.75f, 0.75f);
    if (obj->state == PALACE_CHOMP_ASLEEP) {
        CTRLSetRotation((Control*)obj, chompPlacementConfig[obj->index].sleepRotation.x,
                        -chompPlacementConfig[obj->index].sleepRotation.y,
                        chompPlacementConfig[obj->index].sleepRotation.z);
        obj->yaw = -chompPlacementConfig[obj->index].sleepRotation.y;
    } else {
        CTRLSetRotation((Control*)obj, chompPlacementConfig[obj->index].awakeRotation.x,
                        -chompPlacementConfig[obj->index].awakeRotation.y,
                        chompPlacementConfig[obj->index].awakeRotation.z);
        obj->yaw = -chompPlacementConfig[obj->index].awakeRotation.y;
    }
    CTRLSetTranslation((Control*)obj, chompPlacementConfig[obj->index].position.x,
                       chompPlacementConfig[obj->index].position.y, chompPlacementConfig[obj->index].position.z);
    obj->pos.x = chompPlacementConfig[obj->index].position.x;
    obj->pos.y = -chompPlacementConfig[obj->index].position.y;
    obj->pos.z = chompPlacementConfig[obj->index].position.z;
    chainChomp_layOutChain((StadiumObject*)obj);
}

// .text:0x000D4780 size:0x524 mapped:0x80713814
void chainChomp_layOutChain(StadiumObject* obj) {
    Control ctrl;
    Mtx m;
    Vec far;
    Vec near = chompChainAttachOffset[0];
    Vec diff;
    u32 i;
    f32 mag;

    memcpy(&near, &chompChainAttachOffset[0], sizeof(Vec));
    if (chompPlacementConfig[obj->_9C].sideSelector == 0) {
        memcpy(&far, &chompLeftHomePos, sizeof(Vec));
    } else {
        memcpy(&far, &chompRightHomePos, sizeof(Vec));
    }
    far.y = 0.5f;
    near.y = -0.5f;
    ctrl.type = 0;
    if (obj->_CA == 0) {
        CTRLSetRotation(&ctrl, chompPlacementConfig[obj->_9C].sleepRotation.x,
                        -chompPlacementConfig[obj->_9C].sleepRotation.y,
                        chompPlacementConfig[obj->_9C].sleepRotation.z);
    } else {
        CTRLSetRotation(&ctrl, chompPlacementConfig[obj->_9C].awakeRotation.x,
                        -chompPlacementConfig[obj->_9C].awakeRotation.y,
                        chompPlacementConfig[obj->_9C].awakeRotation.z);
    }
    CTRLBuildMatrix(&ctrl, m);
    PSMTXMultVec(m, &near, &near);
    near.y *= -1.0f;
    near.x += obj->pos.x;
    near.y += obj->pos.y;
    near.z += obj->pos.z;
    PSVECSubtract(&near, &far, &diff);
    mag = PSVECMag(&diff);
    for (i = 0; i < 8; i++) {
        obj->links[i].pos.x = (i / 7.0f) * diff.x + far.x;
        obj->links[i].pos.y = (i / 7.0f) * diff.y + far.y;
        obj->links[i].pos.z = (i / 7.0f) * diff.z + far.z;
    }
    for (i = 0; i < 8; i++) {
        obj->links[i].pos.y -= (7.125f - mag / 2) * sinf_kludge(3.1415927f * (i / 7.0f));
        if (obj->links[i].pos.y < obj->links[i].radius) {
            obj->links[i].pos.y = obj->links[i].radius;
        }
    }
    for (i = 0; i < 8; i++) {
        memcpy(&obj->links[i].prevPos, &obj->links[i].pos, sizeof(Vec));
        memset(&obj->links[i].vel, 0, sizeof(Vec));
        memset(&obj->links[i].accel, 0, sizeof(Vec));
    }
}

// .text:0x000D3F54 size:0x82C mapped:0x80712FE8
void palaceChainChompControl(StadiumObject* o) {
    PalaceChompObj* obj = (PalaceChompObj*)o;
    if (g_GameLogic.gameStatus == GAME_STATUS_INNING_TRANSITION) {
        if (obj->_CD == 0) {
            chomp_resetForInning(obj);
        }
    } else {
        if (obj->_CD != 0) {
            obj->_CD = 0;
        }
        if (g_GameLogic.gameStatus == GAME_STATUS_DEFAULT) {
            if (obj->state != PALACE_CHOMP_ASLEEP) {
                obj->state = PALACE_CHOMP_AWAKE;
                actorRelated(obj->effect, 0, 1);
            }
            chomp_resetPosition(obj);
            obj->attacksRemaining = 1;
        } else {
            if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
                obj->hasShadow = 1;
            }
            switch (obj->state) {
            case PALACE_CHOMP_ASLEEP:
                chompState0_asleep(obj);
                break;
            case PALACE_CHOMP_AWAKE:
                chompState1_awake(obj);
                break;
            case PALACE_CHOMP_WAKING:
                chompState2_waking(obj);
                break;
            case PALACE_CHOMP_STALKING:
                chompState3_longDistanceAttack_Stalk(obj);
                break;
            case PALACE_CHOMP_ATTACKING:
                chomp_attack(obj);
                break;
            case PALACE_CHOMP_HOPPING_HOME:
                chompState5_hopHome(obj);
                break;
            }
        }
    }
}

// .text:0x000D3CDC size:0x278 mapped:0x80712D70
void chompState0_asleep(PalaceChompObj* obj) {
    Vec d;
    u8 right[4] = {2, 3, 7, 8};
    u8 left[4] = {4, 5, 6, 7};
    u8* sel;
    u8* p;
    PalaceAnimObject* a;
    u32 i;

    if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
        if (obj->flags & 2) {
            obj->flags &= 0xFD;
        }
    } else if ((obj->flags & 2) == 0) {
        if (obj->pos.x > 0.0f) {
            sel = right;
        } else {
            sel = left;
        }
        p = sel;
        for (i = 0; i < 4; i++) {
            a = (PalaceAnimObject*)hugeAnimStruct.objects[p[i]];
            if (a != 0) {
                PSVECSubtract(&obj->pos, &a->pos, &d);
                if (PSVECMag(&d) <= 12.5f) {
                    obj->flags |= 2;
                    if (rng(10) < 4) {
                        obj->flags &= 0xFB;
                        obj->_CC = 5;
                        obj->priorState = obj->state;
                        obj->state = PALACE_CHOMP_WAKING;
                        obj->velo.y = 0.5f;
                        actorRelated(obj->effect, 0, 3);
                    }
                    break;
                }
            }
        }
    }
    chainChomp_updateChain((StadiumObject*)obj);
}

// .text:0x000D3880 size:0x45C mapped:0x80712914
void chompState1_awake(PalaceChompObj* obj) {
    Vec diff;
    Vec dir;
    Vec pos;
    Vec yawAxis = {1.0f, 0.0f, 0.0f};
    Vec facing;
    Vec sndPos;
    Vec sndVel;
    f32 ang;
    f32 dot;
    f32 mag;
    BOOL isZero;

    memcpy(&pos, &obj->pos, sizeof(Vec));
    pos.y += 4.5;
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && !(g_Ball.AtBat_Contact_BallPos.y > 10.0)) {
        PSVECSubtract((Vec*)&g_Ball.AtBat_Contact_BallPos, &pos, &diff);
        memcpy(&dir, &diff, sizeof(Vec));
        dir.y = 0.0f;
        isZero = !PSVECMag(&dir);
        if (isZero) {
            dir.x = 1.0f;
        }
        PSVECNormalize(&dir, &dir);
        memset(&facing, 0, sizeof(Vec));
        facing.x = cos(0.017453292f * -obj->yaw);
        facing.z = sin(0.017453292f * -obj->yaw);
        PSVECNormalize(&facing, &facing);
        dot = PSVECDotProduct(&dir, &facing);
        dot = acos(dot);
        if (57.29578f * dot <= 60.0f) {
            PSVECNormalize(&yawAxis, &yawAxis);
            dot = PSVECDotProduct(&dir, &yawAxis);
            if (dot > 1.0f) {
                dot = 1.0f;
            } else if (dot < -1.0f) {
                dot = -1.0f;
            }
            dot = acos(dot);
            ang = 57.29578f * dot;
            if (dir.z < 0.0f) {
                ang *= -1.0f;
            }
            obj->yaw = -ang;
            mag = PSVECMag(&diff);
            if (mag <= 21.250000447034836 && obj->attacksRemaining > 0) {
                obj->targetYaw = ang;
                if (mag <= 12.5f || g_Ball.ballState == BALL_STATE_HELD) {
                    obj->state = PALACE_CHOMP_ATTACKING;
                    obj->velo.x = 0.26f * (f32)cos(0.017453292f * obj->targetYaw);
                    obj->velo.y = 0.3f;
                    obj->velo.z = 0.26f * (f32)sin(0.017453292f * obj->targetYaw);
                    obj->attacksRemaining--;
                } else {
                    obj->state = PALACE_CHOMP_STALKING;
                    obj->velo.y = 0.4f;
                }
                actorRelated(obj->effect, 0, 4);
                initializeStadiumObjectEmitter(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID] + 4, &sndPos,
                                               &sndVel, 12);
            }
        }
    }
    CTRLSetRotation((Control*)obj, 0.0f, obj->yaw, 0.0f);
    chainChomp_updateChain((StadiumObject*)obj);
}

// .text:0x000D36B0 size:0x1D0 mapped:0x80712744
void chompState2_waking(PalaceChompObj* obj) {
    obj->pos.y = obj->pos.y + obj->velo.y;
    obj->velo.y = obj->velo.y - 0.04f;
    if (obj->pos.y < 0.0f) {
        obj->pos.y = 0.0f;
        if ((obj->flags & 4) == 0) {
            obj->priorState = obj->state;
            obj->state = PALACE_CHOMP_AWAKE;
            actorRelated(obj->effect, 0, 1);
        }
        obj->flags &= 0xFB;
        spawnDust(&obj->pos);
    }
    chainChomp_updateChain((StadiumObject*)obj);
    CTRLSetRotation((Control*)obj, 0.0f, obj->yaw, 0.0f);
    CTRLSetTranslation((Control*)obj, obj->pos.x, -obj->pos.y, obj->pos.z);
}

// .text:0x000D30D0 size:0x5E0 mapped:0x80712164
void chompState3_longDistanceAttack_Stalk(PalaceChompObj* obj) {
    Vec axisX = {1.0f, 0.0f, 0.0f};
    Vec ballFlat;
    Vec chompFlat;
    Vec d;
    Vec dir;
    Vec snd;
    f32 prevVy;
    f32 vy;
    s8 hit;
    f32 deg;
    f32 ang;
    f32 dot;

    prevVy = obj->velo.y;
    obj->pos.y = obj->pos.y + obj->velo.y;
    vy = obj->velo.y - 0.04f;
    obj->velo.y = vy;
    vy = obj->velo.y;
    if (prevVy > 0.0f && vy <= 0.0f) {
        memcpy(&snd, &obj->pos, sizeof(Vec));
        snd.y *= -1.0f;
        initializeStadiumObjectEmitter(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID] + 3, &snd, 0, 11);
    }
    if (obj->pos.y < 0.0f) {
        obj->pos.y = 0.0f;
        obj->velo.y = 0.4f;
        chompFlat.x = obj->pos.x;
        chompFlat.y = 0.0f;
        chompFlat.z = obj->pos.z;
        ballFlat.x = g_Ball.AtBat_Contact_BallPos.x;
        ballFlat.y = 0.0f;
        ballFlat.z = g_Ball.AtBat_Contact_BallPos.z;
        PSVECSubtract(&ballFlat, &chompFlat, &d);
        if (!PSVECMag(&d)) {
            d.z = 0.0f;
            d.y = 0.0f;
            d.x = 1.0f;
        }
        PSVECNormalize(&d, &dir);
        dot = PSVECDotProduct(&axisX, &dir);
        if (dot > 1.0f) {
            dot = 1.0f;
        } else if (dot < -1.0f) {
            dot = -1.0f;
        }
        dot = acos(dot);
        ang = dot;
        if (dir.z < 0.0f) {
            ang = 6.2831855f - ang;
        }
        deg = 57.29578f * ang;
        if ((PSVECMag(&d) <= 12.5f || g_Ball.ballState == BALL_STATE_HELD) && obj->attacksRemaining > 0 &&
            g_Ball.AtBat_Contact_BallPos.y <= 10.0) {
            obj->state = PALACE_CHOMP_ATTACKING;
            obj->targetYaw = deg;
            obj->velo.x = 0.26f * (f32)cos(0.017453292f * obj->targetYaw);
            obj->velo.y = 0.0f;
            obj->velo.z = 0.26f * (f32)sin(0.017453292f * obj->targetYaw);
            obj->attacksRemaining--;
        } else if (PSVECMag(&d) > 21.250000447034836) {
            obj->state = PALACE_CHOMP_AWAKE;
            obj->velo.y = 0.0f;
            actorRelated(obj->effect, 0, 1);
        }
        memcpy(&snd, &obj->pos, sizeof(Vec));
        snd.y *= -1.0f;
        initializeStadiumObjectEmitter(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID] + 2, &snd, 0, 10);
        obj->yaw = -deg;
        spawnDust(&obj->pos);
    }
    CTRLSetTranslation((Control*)obj, obj->pos.x, -obj->pos.y, obj->pos.z);
    CTRLSetRotation((Control*)obj, 0.0f, obj->yaw, 0.0f);
    chainChomp_updateChain((StadiumObject*)obj);
    hit = chomp_findTargetFielder(obj);
    if (hit >= 0) {
        chomp_knockOutFielder(obj, hit);
    }
}

// .text:0x000D2A0C size:0x6C4 mapped:0x80711AA0
void chomp_attack(PalaceChompObj* obj) {
    Vec chompPos;
    Vec d;
    Vec knockDir;
    Vec dir;
    Vec axisX = {1.0f, 0.0f, 0.0f};
    Vec axisX2 = {1.0f, 0.0f, 0.0f};
    Vec snd;
    Vec snd2;
    f32 prevVy;
    f32 vy;
    s8 hit;
    f32 ang;

    prevVy = obj->velo.y;
    obj->pos.x += obj->velo.x;
    obj->pos.y += obj->velo.y;
    obj->pos.z += obj->velo.z;
    obj->velo.y -= 0.04f;
    vy = obj->velo.y;
    if (prevVy > 0.0f && vy <= 0.0f) {
        memcpy(&snd, &obj->pos, sizeof(Vec));
        snd.y *= -1.0f;
        initializeStadiumObjectEmitter(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID] + 3, &snd, NULL, 11);
    }
    if (obj->pos.y < 0.0f) {
        obj->pos.y = 0.0f;
        obj->velo.y = 0.3f;
        memcpy(&snd, &obj->pos, sizeof(Vec));
        snd.y *= -1.0f;
        initializeStadiumObjectEmitter(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID] + 2, &snd, NULL, 10);
        spawnDust(&obj->pos);
    }
    CTRLSetTranslation((Control*)obj, obj->pos.x, -obj->pos.y, obj->pos.z);
    CTRLSetRotation((Control*)obj, 0.0f, obj->yaw, 0.0f);
    chainChomp_updateChain((StadiumObject*)obj);

    if (g_Ball.AtBat_ContactResult < BALL_RESULT_TYPE_FIELDED) {
        chompPos = obj->pos;
        chompPos.y += 4.5;
        PSVECSubtract((Vec*)&g_Ball.AtBat_Contact_BallPos, &chompPos, &d);
        if (g_Ball.AtBat_Contact_BallPos.y < chompPos.y) {
            d.y = 0.0f;
        }
        if (PSVECMag(&d) < 4.5) {
            PSVECNormalize(&d, &knockDir);
            g_Ball.AtBat_Contact_BallPos.x = 4.5 * knockDir.x + chompPos.x;
            g_Ball.AtBat_Contact_BallPos.z = 4.5 * knockDir.z + chompPos.z;
            g_Ball.physicsSubstruct.velocity.x = 0.3 * knockDir.x;
            g_Ball.physicsSubstruct.velocity.y = 0.3 * knockDir.y;
            g_Ball.physicsSubstruct.velocity.z = 0.3 * knockDir.z;
            obj->state = PALACE_CHOMP_HOPPING_HOME;
            memcpy(&snd2, &g_Ball, sizeof(Vec));
            snd2.y *= -1.0f;
            initializeStadiumObjectEmitter(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID] + 5, &snd2, NULL, 13);
            processFielderAutoCatch();
            g_FieldingLogic.knockoutFinished = TRUE;
            chompCollision_processStarHitVariables();
            palaceHitMarkerStates[1] = 1;
            palaceHitMarkerPositions[1].x = g_Ball.AtBat_Contact_BallPos.x;
            palaceHitMarkerPositions[1].y = -g_Ball.AtBat_Contact_BallPos.y;
            palaceHitMarkerPositions[1].z = g_Ball.AtBat_Contact_BallPos.z;
        }
    }
    if (chomp_isChainStretched((StadiumObject*)obj)) {
        obj->state = PALACE_CHOMP_HOPPING_HOME;
    }
    hit = chomp_findTargetFielder(obj);
    if (hit >= 0) {
        chomp_knockOutFielder(obj, hit);
        obj->state = PALACE_CHOMP_HOPPING_HOME;
    }
    if (obj->state == PALACE_CHOMP_HOPPING_HOME) {
        PSVECNormalize(&obj->velo, &dir);
        dir.x *= -1.0f;
        dir.z *= -1.0f;
        obj->velo.x = 0.15 * dir.x;
        obj->velo.y = 0.2f;
        obj->velo.z = 0.15 * dir.z;
        ang = -(57.29578f * (f32)acos(PSVECDotProduct(&axisX, &dir)));
        if (dir.z < 0.0f) {
            ang *= -1.0f;
        }
        obj->yaw = ang;
        actorRelated(obj->effect, 0, 1);
    }
}

// .text:0x000D278C size:0x280 mapped:0x80711820
void chompState5_hopHome(PalaceChompObj* obj) {
    Vec d;
    Vec snd;

    obj->pos.x = obj->pos.x + obj->velo.x;
    obj->pos.y = obj->pos.y + obj->velo.y;
    obj->pos.z = obj->pos.z + obj->velo.z;
    obj->velo.y = obj->velo.y - 0.04f;
    if (obj->pos.y < 0.0f) {
        obj->pos.y = 0.0f;
        PSVECSubtract(obj->homePos, &obj->pos, &d);
        if (5.0f >= PSVECMag(&d)) {
            obj->state = PALACE_CHOMP_AWAKE;
            if (obj->homePos->x < 0.0f) {
                obj->yaw = 0.0f;
            } else {
                obj->yaw = 180.0f;
            }
        } else {
            obj->velo.y = 0.2f;
        }
        memcpy(&snd, &obj->pos, sizeof(Vec));
        snd.y *= -1.0f;
        initializeStadiumObjectEmitter(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID] + 2, &snd, 0, 10);
        spawnDust(&obj->pos);
    }
    CTRLSetTranslation((Control*)obj, obj->pos.x, -obj->pos.y, obj->pos.z);
    CTRLSetRotation((Control*)obj, 0.0f, obj->yaw, 0.0f);
    chainChomp_updateChain((StadiumObject*)obj);
}

// .text:0x000D2684 size:0x108 mapped:0x80711718
Vec* chomp_findActorInRange(StadiumObject* obj) {
    Vec d;
    u8 right[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    u8 left[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    u8* sel;
    u8* p;
    u32 i;
    PalaceAnimObject* a;

    if (obj->pos.x > 0.0f) {
        sel = right;
    } else {
        sel = left;
    }
    p = sel;
    for (i = 0; i < 4; i++) {
        a = (PalaceAnimObject*)hugeAnimStruct.objects[p[i]];
        if (a != 0) {
            PSVECSubtract(&obj->pos, &a->pos, &d);
            if (PSVECMag(&d) <= 12.5f) {
                return &a->pos;
            }
        }
    }
    return 0;
}

// .text:0x000D255C size:0x128 mapped:0x807115F0
s8 chomp_findTargetFielder(PalaceChompObj* obj) {
    Vec d;
    u8 right[9] = {
        FIELDING_POSITION_PITCHER, FIELDING_POSITION_CATCHER, FIELDING_POSITION_FIRST_BASE,
        FIELDING_POSITION_SECOND_BASE, FIELDING_POSITION_THIRD_BASE, FIELDING_POSITION_SHORTSTOP,
        FIELDING_POSITION_LEFT_FIELD, FIELDING_POSITION_CENTER_FIELD, FIELDING_POSITION_RIGHT_FIELD
    };
    u8 left[9] = {
        FIELDING_POSITION_PITCHER, FIELDING_POSITION_CATCHER, FIELDING_POSITION_FIRST_BASE,
        FIELDING_POSITION_SECOND_BASE, FIELDING_POSITION_THIRD_BASE, FIELDING_POSITION_SHORTSTOP,
        FIELDING_POSITION_LEFT_FIELD, FIELDING_POSITION_CENTER_FIELD, FIELDING_POSITION_RIGHT_FIELD
    };
    Vec axis = {1.0f, 0.0f, 0.0f};
    u32 i;
    u8* sel;
    InMemFielder* f;

    if (obj->pos.y > 3.0) {
        return FIELDING_POSITION_NONE;
    }
    if (obj->pos.x > 0.0f) {
        sel = right;
    } else {
        sel = left;
    }
    for (i = 0; i < 9; i++) {
        f = &g_Fielders[sel[i]];
        if (f != NULL && f->knockoutStatus == 0) {
            PSVECSubtract(&obj->pos, (Vec*)&f->pos, &d);
            if (PSVECMag(&d) <= 4.5) {
                return sel[i];
            }
        }
    }
    return FIELDING_POSITION_NONE;
}

// .text:0x000D24E8 size:0x74 mapped:0x8071157C
void chomp_knockOutFielder(PalaceChompObj* obj, s8 fielderIdx) {
    Vec d;
    int idx = fielderIdx;
    int ang;

    PSVECSubtract((Vec*)&g_Fielders[idx].pos, &obj->pos, &d);
    d.y = 0.0f;
    PSVECNormalize(&d, &d);
    ang = calculateAngleFromCoordinates(d.x, d.z);
    processFielderKnockout(idx, ang);
}

// .text:0x000D249C size:0x4C mapped:0x80711530
BOOL chomp_isChainStretched(StadiumObject* obj) {
    Vec d;

    PSVECSubtract(&obj->links[7].pos, &obj->links[0].pos, &d);
    return PSVECMag(&d) > 14.250000447034836;
}

// .text:0x000D233C size:0x160 mapped:0x807113D0
InMemBallType* chomp_getBallInSight(StadiumObject* obj) {
    Mtx m;
    Vec d;
    Vec rot;
    Vec base = {1.0f, 0.0f, 0.0f};
    Vec axis = {0.0f, 1.0f, 0.0f};
    Vec zero1 = {0.0f, 0.0f, 0.0f};
    Vec zero2 = {0.0f, 0.0f, 0.0f};
    Vec p;

    p = obj->pos;
    if (g_Ball.AtBat_ContactResult >= 2) {
        return 0;
    }
    p.y = 4.5f;
    PSVECSubtract((Vec*)&g_Ball, &p, &d);
    d.y = 0.0f;
    if (PSVECMag(&d) < 23.0f) {
        f32 a;
        PSVECNormalize(&d, &d);
        PSMTXRotAxisRad(m, &axis, 0.017453292f * obj->yaw);
        PSMTXMultVec(m, &base, &rot);
        a = acos(PSVECDotProduct(&d, &rot));
        if (57.29578f * a <= 60.0f) {
            return &g_Ball;
        }
    }
    return 0;
}

// .text:0x000D2220 size:0x11C mapped:0x807112B4
void chainChomp_updateChain(StadiumObject* obj) {
    StadiumLink* links = obj->links;
    Mtx m;
    Vec axis = {0.0f, 1.0f, 0.0f};
    Vec force = {0.0f, 0.0f, 0.0f};
    Vec v;

    PSMTXRotAxisRad(m, &axis, 0.017453292f * obj->yaw);
    PSMTXMultVec(m, &chompChainAttachOffset[0], &v);
    PSVECAdd(&v, &obj->pos, &v);
    v.y += 4.5;
    links[7].pos = v;
    links[7].prevPos = links[7].pos;
    chainChomp_simulateAndCollide(&chainChompPhysicsParams, obj->links, 8, &force, obj);
}

// .text:0x000D1F2C size:0x2F4 mapped:0x80710FC0
void chainChomp_simulateAndCollide(ChainChompPhysicsParams* params, StadiumLink* links, int count, Vec* force,
                                   StadiumObject* owner) {
    Vec accelScaled;
    Vec scaledForce;
    Vec chompPos;
    Vec diff;
    Vec normal;
    Vec push;
    Vec tmp2;
    Vec tmp1;
    StadiumLink* link;
    int i;
    int iter;
    f32 mag;
    f32 dampA;
    f32 dampB;
    f32 pen;

    chompPos = owner->pos;
    chompPos.y += 4.5;
    PSVECScale(force, params->externalForceScale, &scaledForce);
    for (iter = 0; iter < params->solverIterations; iter++) {
        chainChomp_solveSpringForces(params, links, count, &scaledForce);
        link = links;
        for (i = 0; i < count; link++, i++) {
            PSVECScale(&link->accel, link->mobility, &accelScaled);
            dampB = params->dampingB;
            dampA = params->dampingA;
            PSVECScale(&link->pos, 2.0f, &tmp1);
            PSVECSubtract(&tmp1, &link->prevPos, &tmp1);
            PSVECScale(&accelScaled, dampA, &tmp2);
            PSVECAdd(&tmp1, &tmp2, &tmp1);
            PSVECSubtract(&tmp1, &link->prevPos, &link->vel);
            PSVECScale(&link->vel, dampB, &link->vel);
            memcpy(&link->prevPos, &link->pos, sizeof(Vec));
            memcpy(&link->pos, &tmp1, sizeof(Vec));
            if (link->pinned == 0) {
                pen = link->pos.y - link->radius;
                if (pen < 0.0f) {
                    link->pos.y = link->pos.y - pen * params->restitution;
                    pen = link->prevPos.y - link->radius;
                    link->prevPos.y = link->prevPos.y - pen * params->restitution;
                }
                PSVECSubtract(&link->pos, &chompPos, &diff);
                mag = PSVECMag(&diff);
                if (4.5 + link->radius > mag) {
                    PSVECNormalize(&diff, &normal);
                    PSVECScale(&normal, (f32)(4.5 + link->radius - mag), &push);
                    link->pos.x += push.x * params->restitution;
                    link->pos.y += push.y * params->restitution;
                    link->pos.z += push.z * params->restitution;
                    PSVECSubtract(&link->prevPos, &chompPos, &diff);
                    mag = PSVECMag(&diff);
                    PSVECNormalize(&diff, &normal);
                    PSVECScale(&normal, (f32)(4.5 + link->radius - mag), &push);
                    link->prevPos.x += push.x * params->restitution;
                    link->prevPos.y += push.y * params->restitution;
                    link->prevPos.z += push.z * params->restitution;
                }
            }
        }
    }
}

// .text:0x000D1B24 size:0x408 mapped:0x80710BB8
void chainChomp_solveSpringForces(ChainChompPhysicsParams* params, StadiumLink* links, int count, Vec* force) {
    Vec vel;
    Vec dir;
    Vec sum;
    StadiumLink* cursor;
    int i;
    int prev;
    f32 mag;
    f32 damp;
    f32 amount;
    f32 spring;
    f32 velMag;

    for (i = 0; i < count; i++) {
        cursor = &links[i];
        memset(&cursor->accel, 0, sizeof(Vec));
        if (cursor->pinned == 0 && i != count - 1) {
            cursor->accel.y = -9.80665f * cursor->weight;
        }
        if (i == count - 1) {
            PSVECAdd(&cursor->accel, force, &cursor->accel);
        }
    }

    i = count;
    while (--i != 0) {
        prev = i - 1;
        PSVECSubtract(&links[i].pos, &links[prev].pos, &dir);
        PSVECSubtract(&links[i].vel, &links[prev].vel, &vel);
        mag = PSVECMag(&dir);
        spring = params->stiffness * (mag - params->restLength);
        damp = params->damping * (PSVECDotProduct(&vel, &dir) / mag);
        amount = -(spring + damp);
        if (!PSVECMag(&dir)) {
            dir.x = dir.z = 0.0f;
            dir.y = -1.0f;
        }
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, amount, &dir);
        if (links[i].pinned == 0) {
            PSVECAdd(&links[i].accel, &dir, &links[i].accel);
        }
        PSVECScale(&dir, -1.0f, &dir);
        if (links[prev].pinned == 0) {
            PSVECAdd(&links[prev].accel, &dir, &links[prev].accel);
        }
    }

    for (i = 0; i < count; i++) {
        cursor = &links[i];
        if (cursor->pinned != 0) {
            continue;
        }
        memcpy(&vel, &cursor->vel, sizeof(Vec));
        memcpy(&dir, &cursor->accel, sizeof(Vec));
        PSVECScale(&dir, cursor->mobility, &dir);
        PSVECScale(&dir, params->externalForceScale, &dir);
        PSVECAdd(&vel, &dir, &vel);
        memset(&sum, 0, sizeof(Vec));
        mag = PSVECMag(&vel);
        if (mag) {
            PSVECScale(&vel, -1.0f, &dir);
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, params->dragCoefficient * (mag * mag), &dir);
            PSVECAdd(&sum, &dir, &sum);
        }
        if (cursor->pos.y <= cursor->radius && cursor->accel.y < 0.0f) {
            amount = cursor->accel.y * params->groundFriction;
            if (amount < 0.0f) {
                amount = -amount;
            }
            memcpy(&dir, &cursor->accel, sizeof(Vec));
            dir.y = 0.0f;
            mag = PSVECMag(&dir);
            vel.y = 0.0f;
            velMag = PSVECMag(&vel);
            if (velMag || mag > amount) {
                if (velMag) {
                    PSVECNormalize(&vel, &dir);
                } else {
                    PSVECNormalize(&dir, &dir);
                }
                PSVECScale(&dir, -amount, &dir);
                PSVECAdd(&sum, &dir, &sum);
            } else {
                PSVECScale(&cursor->accel, -1.0f, &dir);
                PSVECAdd(&sum, &dir, &sum);
            }
        }
        PSVECAdd(&cursor->accel, &sum, &cursor->accel);
    }
}

// .text:0x000D1AC4 size:0x60 mapped:0x80710B58
void chomp_setEyeTexture(StadiumObject* obj) {
    StadiumModel* model = obj->model;
    PalaceMaterialFlags* mat = ((PalaceModelRoot*)model->root)->next->next->next->next->next;

    if (obj->_CA == 0) {
        mat->flags &= ~0x1FFF;
        mat->flags |= 3;
    } else {
        mat->flags &= ~0x1FFF;
        mat->flags |= 2;
    }
}

// .text:0x000D196C size:0x158 mapped:0x80710A00
void chomp_ballHit(int idx) {
    StadiumObject* obj = &stadiumObjectCollision.objects[idx];
    Vec v;
    int i;

    if (g_Ball.ballState != BALL_STATE_HELD) {
        if (obj->_CA == 0) {
            obj->_99 &= 0xFB;
            obj->_CB[1] = 5;
            obj->_CB[0] = obj->_CA;
            obj->_CA = 2;
            *(f32*)&obj->anchorB = 0.5f;
            actorRelated(obj->effect, 0, 3);
        }
        memcpy(&v, &g_Ball, sizeof(Vec));
        v.y *= -1.0f;
        initializeStadiumObjectEmitter(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID] + 5, &v, NULL, 0xD);
        i = g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy != 0;
        palaceHitMarkerStates[i] = 1;
        palaceHitMarkerPositions[i].x = g_Ball.AtBat_Contact_BallPos.x;
        palaceHitMarkerPositions[i].y = -g_Ball.AtBat_Contact_BallPos.y;
        palaceHitMarkerPositions[i].z = g_Ball.AtBat_Contact_BallPos.z;
        ballState_thrown_to_holding();
        processFielderAutoCatch();
        g_FieldingLogic.knockoutFinished = 1;
    }
}

// .text:0x000D1848 size:0x124 mapped:0x807108DC
void chompZzz_update(PalaceSpinObj* obj) {
    ACTActor* actor = obj->model;

    if (*obj->stateFlag != 0) {
        if (obj->hasShadow) {
            obj->hasShadow = 0;
            obj->timer = obj->index % 3 * 30;
            obj->frame = 0.0f;
            actor->animFrame = obj->frame;
            actor->applyFrame = TRUE;
            setActorAnimFrame(actor->actor, actor->animFrame);
        }
    } else if (obj->timer != 0) {
        if (obj->hasShadow) {
            obj->hasShadow = 0;
        }
        obj->timer--;
    } else {
        if (!obj->hasShadow) {
            obj->hasShadow = 1;
        }
        obj->frame += obj->rate;
        if (obj->frame > 100.0f) {
            obj->frame -= 100.0f;
            obj->timer = 90;
        }
        AnimateActorBones(actor->actor);
    }
}

// .text:0x000D173C size:0x10C mapped:0x807107D0
void chompZzz_faceCamera(StadiumObject* obj) {
    Mtx inv;
    Mtx rot;
    camera_803c639c_s* cam;
    u32 i;
    f32 ang = 3.1415927f;

    cam = returnFloatFromModeIndex(returnsCurrentMode());
    PSMTXInverse(cam->view, inv);
    PSMTXIdentity(rot);
    rot[0][0] = cos(ang);
    rot[0][2] = -(f32)sin(ang);
    rot[2][0] = sin(ang);
    rot[2][2] = cos(ang);
    PSMTXConcat(inv, rot, inv);
    inv[2][3] = 0.0f;
    inv[1][3] = 0.0f;
    inv[0][3] = 0.0f;
    for (i = 0; i < ((StadiumAnimObjectList*)obj->model->root)->objectCount; i++) {
        MtxPtr m = ((StadiumModelNode*)((StadiumAnimObjectList*)obj->model->root)->objects[i])->worldMtx;

        PSMTXConcat(inv, m, m);
    }
}

// .text:0x000D141C size:0x320 mapped:0x807104B0
void chainChomp_orientLink(StadiumObject* obj) {
    Vec dir;
    Vec f;
    Vec e;
    Quaternion q;
    Quaternion qX;
    Quaternion qY;
    Quaternion qZ;
    Vec axisX = {1.0f, 0.0f, 0.0f};
    Vec axisY = {0.0f, 1.0f, 0.0f};
    Vec axisZ = {0.0f, 0.0f, 1.0f};
    Vec axisW = {1.0f, 0.0f, 0.0f};
    f32 angX;
    f32 angY;
    f32 angZ;
    f32 mag;
    f32 a;

    angX = angY = angZ = 0.0f;
    PSVECSubtract(&obj->anchorB->pos, &obj->anchorA->pos, &dir);
    f = e = dir;
    e.x = sqrt(pow(e.x, 2.0) + pow(e.z, 2.0));
    e.z = 0.0f;
    f.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    mag = PSVECMag(&f);
    if (mag) {
        PSVECNormalize(&f, &f);
        a = acos(PSVECDotProduct(&axisX, &f));
        angY = a;
        if (f.z > 0.0f) {
            angY *= -1.0f;
        }
    }
    mag = PSVECMag(&e);
    if (mag) {
        PSVECNormalize(&e, &e);
        a = acos(PSVECDotProduct(&axisX, &e));
        angZ = a;
        if (e.y > 0.0f) {
            angZ *= -1.0f;
        }
    }
    if (angX || angY || angZ) {
        C_QUATRotAxisRad(&qY, &axisY, angY);
        C_QUATRotAxisRad(&qZ, &axisZ, angZ);
        if (obj->_9C % 2 == 0) {
            angX = 1.5707964f;
        }
        C_QUATRotAxisRad(&qX, &axisX, angX);
        q = qY;
        PSQUATMultiply(&q, &qZ, &q);
        PSQUATMultiply(&q, &qX, &q);
        PSQUATNormalize(&q, &q);
        if (!PSQUATDotProduct(&q, &q)) {
            C_QUATRotAxisRad(&q, &axisX, 0.0f);
        }
        CTRLSetQuat((Control*)obj, q.x, q.y, q.z, q.w);
    }
}

// .text:0x000D1280 size:0x19C mapped:0x80710314
void chainChomp_updateLink(StadiumObject* obj) {
    Vec mid;
    Vec delta;
    Vec snd;
    f32 dist;
    int count;

    if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT) {
        ((Control*)obj)->type = 0;
    }
    chainChomp_orientLink(obj);
    PSVECAdd(&obj->anchorB->pos, &obj->anchorA->pos, &mid);
    PSVECScale(&mid, 0.5f, &mid);
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && g_GameLogic.bOD_framesInLiveBallScene >= 0) {
        PSVECSubtract(&mid, &obj->pos, &delta);
        dist = PSVECMag(&delta);
        count = obj->_B4[0] + 1;
        if (count < 0x100) {
            obj->_B4[0] = count;
        }
        if (dist >= 0.3f && obj->_B4[0] > 10) {
            memcpy(&snd, &obj->pos, sizeof(Vec));
            snd.y *= -1.0f;
            initializeStadiumObjectEmitter(stadiumHazardSoundIDs[g_d_GameSettings.StadiumID] + 6, &snd, NULL, 0xE);
            obj->_B4[0] = 0;
        }
    }
    PSVECScale(&mid, 1.0f, &obj->pos);
    CTRLSetTranslation((Control*)obj, obj->pos.x, -obj->pos.y, obj->pos.z);
    CTRLSetScale((Control*)obj, 0.75f, 0.75f, 0.75f);
}

// .text:0x000D127C size:0x4 mapped:0x80710310
void chainChomp_preDrawLink(void) {
    return;
}

// .text:0x000D1110 size:0x16C mapped:0x807101A4
void palaceNado_reset(PalaceNadoObj* obj) {
    f32 restYaw = TornadoPlacementConfig[obj->index].restYaw;

    palaceNado_setPosition(obj, TornadoPlacementConfig[obj->index].restPos.x, TornadoPlacementConfig[obj->index].restPos.y,
               TornadoPlacementConfig[obj->index].restPos.z, restYaw, 0.0f);
    obj->_C8 = TornadoPlacementConfig[obj->index].restPos.y;
    obj->speed = 0.0f;
    obj->_C4 = 0.0f;
    obj->state = 0;
}

// .text:0x000D1004 size:0x10C mapped:0x80710098
void palaceNado_setPosition(PalaceNadoObj* obj, f32 x, f32 y, f32 z, f32 restYaw, f32 yaw) {
    u8* ctrlBlock = ((PalaceModelRoot*)obj->model->root)->next->ctrlBlock;
    Vec axis = {0.0f, 1.0f, 0.0f};
    Quaternion q;

    obj->pos.x = x;
    obj->pos.y = y;
    obj->pos.z = z;
    obj->yaw = yaw;
    ((Control*)obj)->type = 0;
    CTRLSetTranslation((Control*)obj, obj->pos.x, -obj->pos.y, obj->pos.z);
    CTRLSetRotation((Control*)obj, 0.0f, restYaw, 0.0f);
    C_QUATRotAxisRad(&q, &axis, 0.017453292f * obj->yaw);
    PSQUATMultiply(&q, &obj->quat, &q);
    PSQUATNormalize(&q, &q);
    CTRLSetQuat((Control*)(ctrlBlock + 0x1C), q.x, q.y, q.z, q.w);
}

// .text:0x000D0918 size:0x6EC mapped:0x8070F9AC
void palaceNado_update(StadiumObject* o) {
    PalaceNadoObj* obj = (PalaceNadoObj*)o;
    u8* ctrlBlock = ((PalaceModelRoot*)obj->model->root)->next->ctrlBlock;
    Vec ball;
    Vec d;
    Vec axis = {0.0f, 1.0f, 0.0f};
    Vec axisY = {0.0f, 0.0f, 1.0f};
    Vec axisZ = {1.0f, 0.0f, 0.0f};
    Vec force = {0.0f, 0.0f, 0.0f};
    Vec force2 = {0.0f, 0.0f, 0.0f};
    Quaternion q;
    f32 mag;

    obj->_C4 += 0.03;
    if (obj->_C4 >= 6.2831855f) {
        obj->_C4 = 0.0f;
    }
    obj->pos.y = 0.5 * (f32)sin(obj->_C4) + obj->_C8;
    if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
        if (obj->state != 0) {
            if (obj->state == 2) {
                setBallInactiveVariables();
                stadiumObjectCollision.hazardHitActive = 0;
                palaceNadoCarryAngle = 0.0f;
                sndFXKeyOff(tornadoVoice);
                sndFXCtrl(tornadoVoice, 7, 0);
            }
            obj->state = 0;
        }
        if (tornadoVoice != -1) {
            sndFXKeyOff(tornadoVoice);
            sndFXCtrl(tornadoVoice, 7, 0);
        }
    }
    switch (obj->state) {
    case 0:
        ball.x = g_Ball.AtBat_Contact_BallPos.x;
        ball.y = g_Ball.AtBat_Contact_BallPos.y;
        ball.z = g_Ball.AtBat_Contact_BallPos.z;
        PSVECSubtract(&ball, &obj->pos, &d);
        d.y = 0.0f;
        if (!((g_Ball.currentStarSwing2 == 3) | (g_Ball.currentStarSwing2 == 4) | (g_Ball.currentStarSwing2 == 0xB) |
              (g_Ball.currentStarSwing2 == 0xC)) &&
            PSVECMag(&d) < 5.0f && ball.y > 5.5 && ball.y < 10.0f &&
            g_Ball.AtBat_ContactResult < BALL_RESULT_TYPE_FIELDED) {
            obj->state = 1;
            obj->dir = obj->dir = (rng(2) * -2) + 1;
            obj->speed = TornadoPlacementConfig[obj->index].spinRate;
        }
        break;
    case 1:
        obj->yaw += (f32)obj->dir * obj->speed;
        ball.x = g_Ball.AtBat_Contact_BallPos.x;
        ball.y = 0.0f;
        ball.z = g_Ball.AtBat_Contact_BallPos.z;
        PSVECSubtract(&ball, &obj->pos, &d);
        d.y = 0.0f;
        mag = PSVECMag(&d);
        if (mag < 5.0f) {
            PSVECNormalize(&d, &d);
            PSVECScale(&d, 5.0f, &d);
            g_Ball.AtBat_Contact_BallPos.x = obj->pos.x + d.x;
            g_Ball.AtBat_Contact_BallPos.z = obj->pos.z + d.z;
            obj->state = 2;
            setValsForPlantCatches();
            stadiumObjectCollision.hazardHitActive = 1;
            obj->spread = palaceNado_pickReleaseAngle((StadiumObject*)obj);
            if (obj->spread < 0.0f) {
                obj->spread = 360.0 + obj->spread;
            }
            tornadoVoice = palacePlayHazardSfx(1);
        } else {
            ball.x = g_Ball.pastCoordinates[0].x;
            ball.y = 0.0f;
            ball.z = g_Ball.pastCoordinates[0].z;
            PSVECSubtract(&ball, &obj->pos, &d);
            d.y = 0.0f;
            if (mag > PSVECMag(&d)) {
                obj->state = 3;
            }
        }
        break;
    case 2:
        obj->yaw += (f32)obj->dir * obj->speed;
        palaceNado_carryBall(obj);
        break;
    case 3:
        obj->speed -= TornadoPlacementConfig[obj->index].spinRate / 150.0f;
        obj->yaw += (f32)obj->dir * obj->speed;
        if (obj->speed <= 0.0f) {
            obj->state = 0;
        }
        break;
    }
    C_QUATRotAxisRad(&q, &axis, 0.017453292f * obj->yaw);
    PSQUATMultiply(&obj->quat, &q, &q);
    PSQUATNormalize(&q, &q);
    CTRLSetTranslation((Control*)obj, obj->pos.x, -obj->pos.y, obj->pos.z);
    CTRLSetQuat((Control*)(ctrlBlock + 0x1C), q.x, q.y, q.z, q.w);
}

// .text:0x000D0854 size:0xC4 mapped:0x8070F8E8
f32 palaceNado_pickReleaseAngle(StadiumObject* obj) {
    f32 base;
    f32 span;

    if (obj->_D0 > 0) {
        base = TornadoPlacementConfig[obj->_9C].rangeBaseA;
        span = TornadoPlacementConfig[obj->_9C].rangeSpanA;
    } else {
        base = TornadoPlacementConfig[obj->_9C].rangeBaseB;
        span = TornadoPlacementConfig[obj->_9C].rangeSpanB;
    }
    return span * (rng(1000) / 1000.0) + base;
}

// .text:0x000D0534 size:0x320 mapped:0x8070F5C8
void palaceNado_carryBall(PalaceNadoObj* obj) {
    Mtx m;
    Vec ball;
    Vec d;
    Vec a;
    Vec b;
    Vec e;
    Vec c;
    f32 angle;
    f32 zSum;
    f32 xSum;

    palaceNadoCarryAngle += obj->speed;
    ball.x = g_Ball.AtBat_Contact_BallPos.x;
    ball.y = g_Ball.AtBat_Contact_BallPos.y;
    ball.z = g_Ball.AtBat_Contact_BallPos.z;
    PSVECSubtract(&ball, &obj->pos, &d);
    d.y = 0.0f;
    e = d;
    PSMTXRotRad(m, 'Y', 0.017453292f * ((f32)obj->dir * obj->speed));
    PSMTXMultVec(m, &d, &d);
    if (palaceNadoCarryAngle / 360.0f >= 1.0f) {
        b.y = 0.0f;
        a.y = 0.0f;
        if (obj->dir > 0) {
            a.x = e.z;
            a.z = -e.x;
        } else {
            a.x = -e.z;
            a.z = e.x;
        }
        if (obj->dir > 0) {
            b.x = d.z;
            b.z = -d.x;
        } else {
            b.x = -d.z;
            b.z = d.x;
        }
        PSVECNormalize(&a, &a);
        PSVECNormalize(&b, &b);
        angle = acos(PSVECDotProduct(&a, &b));
        c.x = sin(0.017453292f * obj->spread);
        c.y = 0.0f;
        c.z = cos(0.017453292f * obj->spread);
        if ((f32)acos(PSVECDotProduct(&a, &c)) <= angle) {
            f32 mag;

            PSVECSubtract(&d, &e, &d);
            mag = PSVECMag(&d);
            g_Ball.physicsSubstruct.velocity.x = c.x * mag;
            g_Ball.physicsSubstruct.velocity.y = 0.0f;
            g_Ball.physicsSubstruct.velocity.z = c.z * mag;
            obj->state = 3;
            setBallInactiveVariables();
            stadiumObjectCollision.hazardHitActive = 0;
            palaceNadoCarryAngle = 0.0f;
            sndFXKeyOff(tornadoVoice);
            sndFXCtrl(tornadoVoice, 7, 0);
            tornadoVoice = -1;
            return;
        }
    }
    zSum = d.z + obj->pos.z;
    xSum = d.x + obj->pos.x;
    g_Ball.AtBat_Contact_BallPos.y = ball.y;
    g_Ball.AtBat_Contact_BallPos.x = xSum;
    g_Ball.AtBat_Contact_BallPos.z = zSum;
}

// .text:0x000D052C size:0x8 mapped:0x8070F5C0
int fn_3_D052C(void) {
    return 0;
}

// .text:0x000D0528 size:0x4 mapped:0x8070F5BC
void palaceNado_preDraw(void) {
    return;
}

// .text:0x000D0490 size:0x98 mapped:0x8070F524
void palaceHitMarker_queueSlot2(void) {
    int idx = (g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy != 0) + 2;

    palaceHitMarkerStates[idx] = 1;
    ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + idx].object)->pos.x =
        g_Ball.AtBat_Contact_BallPos.x;
    ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + idx].object)->pos.y =
        -g_Ball.AtBat_Contact_BallPos.y;
    ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + idx].object)->pos.z =
        g_Ball.AtBat_Contact_BallPos.z;
}

// .text:0x000D0284 size:0x20C mapped:0x8070F318
void palaceNadoRing_update(StadiumObject* o) {
    PalaceNadoRingObj* obj = (PalaceNadoRingObj*)o;
    u8 state = obj->source->_D1;
    f32 ang;
    int a;

    if (state == 0) {
        if (obj->hasShadow) {
            obj->hasShadow = 0;
        }
        if (obj->alpha != 0xFF) {
            obj->alpha = 0xFF;
        }
        if (1.0 != obj->radius) {
            obj->radius = 1.0f;
        }
    } else {
        if (!obj->hasShadow) {
            obj->hasShadow = 1;
        }
        CTRLSetRotation((Control*)obj, 0.0f, obj->source->yaw, 0.0f);
        ang = 0.017453292f * (f32)(rand() % 360);
        obj->offsetX = obj->radius * (f32)cos(ang);
        obj->offsetZ = obj->radius * (f32)sin(ang);
        CTRLSetTranslation((Control*)obj, obj->baseX + obj->offsetX, 0.0f, obj->baseZ + obj->offsetZ);
        if (state == 3) {
            a = obj->alpha;
            a -= 1.7f;
            if (a < 0) {
                a = 0;
            }
            obj->alpha = a;
            obj->radius -= 0.006666666666666667;
            if (obj->radius < 0.0f) {
                obj->radius = 0.0f;
            }
        }
    }
}

// .text:0x000D0280 size:0x4 mapped:0x8070F314
void palaceNadoRing_preDraw(void) {
    return;
}

// .text:0x000D00D0 size:0x1B0 mapped:0x8070F164
void palaceNadoSand_update(StadiumObject* o) {
    PalaceHazeObj* obj = (PalaceHazeObj*)o;
    Vec v;
    u8 state = obj->source->_D1;
    Control* ctrl = (Control*)obj->scaleSrc;

    if (state == 0) {
        if (obj->hasShadow) {
            obj->hasShadow = 0;
        }
        if (obj->alpha != 0xFF) {
            obj->alpha = 0xFF;
        }
        if (obj->effect != NULL) {
            freeParticleEffect(obj->effect);
            obj->effect = NULL;
        }
    } else {
        if (!obj->hasShadow) {
            obj->hasShadow = 1;
        }
        if (obj->effect == NULL) {
            obj->effect = allocParticleEffect((void*)palaceNadoSand_updateParticles, 0x80, 0, 0x1E, 0, 1);
            if (obj->effect != NULL) {
                palaceNadoSand_initParticles(obj);
            }
        }
        CTRLSetRotation((Control*)obj, 0.0f, obj->source->yaw, 0.0f);
        if (state == 3) {
            obj->alpha = (f32)obj->alpha - 1.7f;
            if ((f32)obj->alpha > 253.3f) {
                obj->alpha = 0;
            }
        }
    }
    CTRLGetTranslation(ctrl, &v.x, &v.y, &v.z);
    CTRLSetTranslation((Control*)obj, v.x, v.y, v.z);
}

// .text:0x000D00CC size:0x4 mapped:0x8070F160
void palaceNadoSand_preDraw(void) {
    return;
}

// .text:0x000CFD58 size:0x374 mapped:0x8070EDEC
void palaceNadoSand_initParticles(PalaceHazeObj* obj) {
    PalaceEffect* effect = obj->effect;
    PalaceEffectParticle* p = effect->particles;
    s32 i;
    f32 angle;
    s32 alpha;

    effect->owner = obj;
    effect->_10 = palaceTextures[0];
    for (i = 0; p != NULL; i++, p = p->next) {
        angle = 360.0 * (i % 5) / 5.0;
        angle += -obj->source->_D0 * (i / 5) * 10;
        angle = 0.017453292f * angle;
        p->prevPos.x = p->pos.x = 6.0f * cosf_kludge(angle) + obj->source->pos.x;
        p->prevPos.y = p->pos.y = 0.0f;
        p->prevPos.z = p->pos.z = 6.0f * sinf_kludge(angle) + obj->source->pos.z;
        rand();
        p->vel.x = 0.0f;
        p->vel.y = 0.03f;
        p->vel.z = 0.0f;
        p->lifetime = (i / 5 + 1) * 5;
        p->pos.x += p->vel.x * (30 - p->lifetime);
        p->pos.y += p->vel.y * (30 - p->lifetime);
        p->pos.z += p->vel.z * (30 - p->lifetime);
        p->sizeA = p->sizeB = 3.0 + 3.0 * ((30 - p->lifetime) / 30.0f);
        p->colorR = p->colorG = p->colorB = 255;
        alpha = 255.0f + -255.0f * ((30 - p->lifetime) / 30.0f);
        if (alpha < 0) {
            alpha = 0;
        }
        p->alpha = alpha;
        p->age = 0;
        p->kind = 9;
        p->_4E = 0;
    }
}

// .text:0x000CFB44 size:0x214 mapped:0x8070EBD8
BOOL palaceNadoSand_updateParticles(PalaceEffect* effect) {
    PalaceEffectParticle* p = effect->particles;
    PalaceHazeObj* owner = (PalaceHazeObj*)effect->owner;

    fn_80033620(effect);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    do {
        if (p->age <= 0 && p->lifetime != 0) {
            int a;

            fn_8003403C(p->sizeA, p->sizeB);
            fn_80033CC8(p, effect->_10);
            p->sizeA += 0.1;
            if (p->sizeA < 0.0f) {
                p->sizeA = 0.0f;
            }
            p->sizeB += 0.1;
            if (p->sizeB < 0.0f) {
                p->sizeB = 0.0f;
            }
            a = p->alpha;
            a -= 8;
            if (a < 0) {
                a = 0;
            }
            p->alpha = a;
            p->pos.x += p->vel.x;
            p->pos.y -= p->vel.y;
            p->pos.z += p->vel.z;
            p->lifetime--;
        }
        p->age--;
        if (p->lifetime == 0) {
            palaceNadoSand_respawnParticle(p, effect);
        }
        p = p->next;
    } while (p != NULL);
    if (owner->source->_D1 == 0) {
        owner->effect = NULL;
        return 1;
    }
    return 0;
}

// .text:0x000CFAB4 size:0x90 mapped:0x8070EB48
void palaceNadoSand_respawnParticle(PalaceEffectParticle* p, PalaceEffect* effect) {
    PalaceScaleSource* src = ((PalaceHazeObj*)effect->owner)->scaleSrc;

    p->pos.x = p->prevPos.x;
    p->pos.y = p->prevPos.y;
    p->pos.z = p->prevPos.z;
    p->sizeA = p->sizeB = 3.0 * src->scale;
    p->colorR = p->colorG = p->colorB = 255;
    p->alpha = 255.0 * src->scale;
    p->lifetime = 30;
    p->age = 0;
}

// .text:0x000CFA8C size:0x28 mapped:0x8070EB20
void palaceTree_update(StadiumObject* obj) {
    AnimateActorBones(obj->model->root);
}

// .text:0x000CFA88 size:0x4 mapped:0x8070EB1C
void palaceTree_preDraw(void) {
    return;
}

// .text:0x000CF930 size:0x158 mapped:0x8070E9C4
void palaceSandStar_update(PalaceStarObj* obj) {
    PalaceStarActor* actor = obj->actor;
    u16 endFrame;
    f32 rate;
    f32 step;

    if (actor != NULL) {
        endFrame = actor->endFrame;
        rate = actor->rate;
        if (actor->frame == (f32)endFrame) {
            CTRLSetTranslation((Control*)obj, sandStarPlacementConfig[obj->index].pos.x, 5.0f,
                               sandStarPlacementConfig[obj->index].pos.z);
            obj->actor = NULL;
            obj->hasShadow = 0;
        }
        step = 255.0f / ((f32)endFrame / rate);
        if ((f32)obj->alpha <= step) {
            obj->alpha = 0;
        } else {
            obj->alpha -= step;
        }
    }
    if (obj->effect != NULL && obj->effect->link == NULL) {
        obj->effect = NULL;
    }
}

// .text:0x000CF92C size:0x4 mapped:0x8070E9C0
void palaceSandStar_preDraw(void) {
    return;
}

// .text:0x000CF72C size:0x200 mapped:0x8070E7C0
void palaceSandStar_ballHit(int idx) {
    PalaceStarObj* obj = (PalaceStarObj*)(stadiumObjectCollision.objects + idx);
    Vec trans;
    Vec ballPos;
    Vec pos;

    if (g_Ball.AtBat_ContactResult < BALL_RESULT_TYPE_FIELDED && obj->awarded != 1) {
        if (inningSetting.starSkillsSetting != 0) {
            CTRLGetTranslation((Control*)obj, &trans.x, &trans.y, &trans.z);
            stadiumStarAwarded(trans.x, trans.y - 5.0f, trans.z);
            obj->awarded = TRUE;
        }
        if (obj->effect != NULL) {
            freeParticleEffect(obj->effect);
            obj->effect = NULL;
        }
        obj->effect = allocParticleEffect((void*)palaceSandStar_updateBurst, 0x80, 0, 0x1E, 1, 0);
        if (obj->effect != NULL) {
            ballPos.x = g_Ball.AtBat_Contact_BallPos.x;
            ballPos.y = g_Ball.AtBat_Contact_BallPos.y;
            ballPos.z = g_Ball.AtBat_Contact_BallPos.z;
            pos = ballPos;
            palaceSandStar_initBurst(obj, pos);
        }
        obj->actor = (PalaceStarActor*)&sandStarMorphs[obj->index];
        actorRelated(obj->actor, 0, 0);
        obj->actor->_1A = 1;
        obj->actor->_58 = -1;
        palacePlayHazardSfx(0);
    }
}

// .text:0x000CF278 size:0x4B4 mapped:0x8070E30C
void palaceSandStar_initBurst(PalaceStarObj* obj, Vec pos) {
    PalaceEffect* effect = obj->effect;
    PalaceEffectParticle* p = effect->particles;
    u32 j;
    u32 i;
    f32 angle;
    f32 c;

    effect->_10 = palaceTextures[0];
    effect->_18 = 100;
    effect->owner = obj;
    i = 0;
    j = 0;
    for (; p != NULL; i++, p = p->next) {
        if (i < 10) {
            p->sizeA = p->sizeB = 0.1f;
            angle = 0.017453292f * (rand() % 360);
            p->vel.x = 0.01 * cosf_kludge(angle);
            p->vel.z = 0.01 * sinf_kludge(angle);
            p->vel.y = -0.01f;
            p->pos.x = pos.x + (rand() % 200 - 100) / 100.0f;
            p->pos.y = -pos.y;
            p->pos.z = pos.z + (rand() % 200 - 100) / 100.0f;
            p->age = 0;
            p->colorR = p->colorG = p->colorB = 255;
            p->alpha = 0;
            p->_4F = 0;
            p->lifetime = 30;
        } else {
            p->sizeA = p->sizeB = 0.1f;
            angle = 0.017453292f * (18.0f * j + rand() % 33 - 16.0f);
            p->vel.x = 0.02 * cosf_kludge(angle);
            p->vel.z = 0.02 * sinf_kludge(angle);
            p->vel.y = -0.01f;
            c = cosf_kludge(angle);
            c = 3.0 * c + (rand() % 100 - 50) / 100.0f;
            p->pos.x = c + sandStarPlacementConfig[obj->index].pos.x;
            p->pos.y = -sandStarPlacementConfig[obj->index].pos.y;
            c = sinf_kludge(angle);
            c = 3.0 * c + (rand() % 100 - 50) / 100.0f;
            p->pos.z = c + sandStarPlacementConfig[obj->index].pos.z;
            p->age = 15;
            p->colorR = p->colorG = p->colorB = 255;
            p->alpha = 0;
            p->_4F = 1;
            p->lifetime = 45;
            j++;
        }
        p->kind = 9;
        p->_4E = 0;
    }
}

// .text:0x000CEFA8 size:0x2D0 mapped:0x8070E03C
BOOL palaceSandStar_updateBurst(PalaceEffect* effect) {
    PalaceEffectParticle* p;

    p = effect->particles;
    fn_80033620(effect);
    do {
        if (p->age <= 0 && p->lifetime != 0) {
            if (p->_4F == 0) {
                palaceSandStar_updateImpactPuff(p, effect->_10);
            } else {
                palaceSandStar_updateRingPuff(p, effect->_10);
            }
            p->lifetime -= (lbl_80366158[0x28] == 0);
        }
        p->age -= (lbl_80366158[0x28] == 0);
        p = p->next;
    } while (p != NULL);
    effect->_18 -= (lbl_80366158[0x28] == 0);
    return !effect->_18;
}

// .text:0x000CEE5C size:0x14C mapped:0x8070DEF0
void palaceSandStar_updateImpactPuff(PalaceEffectParticle* p, u32 arg) {
    fn_8003403C(p->sizeA, p->sizeB);
    fn_80033CC8(p, arg);
    if (lbl_80366158[0x28] == 0) {
        if (-p->age < 5) {
            p->sizeA += 0.38;
            p->sizeB += 0.38;
            p->alpha += 34.0;
        } else {
            p->alpha += -6.8;
        }
        p->pos.x = p->pos.x + p->vel.x;
        p->pos.y = p->pos.y + p->vel.y;
        p->pos.z = p->pos.z + p->vel.z;
    }
}

// .text:0x000CED40 size:0x11C mapped:0x8070DDD4
void palaceSandStar_updateRingPuff(PalaceEffectParticle* p, u32 arg) {
    fn_8003403C(p->sizeA, p->sizeB);
    fn_80033CC8(p, arg);
    if (lbl_80366158[0x28] == 0) {
        if (-p->age < 5) {
            p->sizeA += 0.38;
            p->sizeB += 0.38;
            p->alpha += 34.0;
        } else {
            p->alpha -= 4;
        }
        p->pos.x = p->pos.x + p->vel.x;
        p->pos.y = p->pos.y + p->vel.y;
        p->pos.z = p->pos.z + p->vel.z;
    }
}

// .text:0x000CED3C size:0x4 mapped:0x8070DDD0
void palaceDust_update(void) {
    return;
}

// .text:0x000CED38 size:0x4 mapped:0x8070DDCC
void palaceDust_preDraw(void) {
    return;
}

// .text:0x000CED34 size:0x4 mapped:0x8070DDC8
void fn_3_CED34(void) {
    return;
}

// .text:0x000CED30 size:0x4 mapped:0x8070DDC4
void fn_3_CED30(void) {
    return;
}

// .text:0x000CEC98 size:0x98 mapped:0x8070DD2C
void palaceHitMarker_queueSlot8(void) {
    int idx = (g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy != 0) + 8;

    palaceHitMarkerStates[idx] = 1;
    ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + idx].object)->pos.x =
        g_Ball.AtBat_Contact_BallPos.x;
    ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + idx].object)->pos.y =
        -g_Ball.AtBat_Contact_BallPos.y;
    ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + idx].object)->pos.z =
        g_Ball.AtBat_Contact_BallPos.z;
}

// .text:0x000CEBBC size:0xDC mapped:0x8070DC50
void palaceHitMarker_setScreenPos(Vec* p, int idx) {
    s16 sx;
    s16 sy;

    worldToScreen(p->x, p->y, p->z, &sx, &sy);
    ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + idx].object)->pos.x = sx;
    ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + idx].object)->pos.y = sy;
    ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + idx].object)->pos.z = 0.0f;
}

// .text:0x000CE954 size:0x268 mapped:0x8070D9E8
void palaceHitMarker_update(void) {
    u8* state = palaceHitMarkerStates;
    Vec* v = palaceHitMarkerPositions;
    PalaceGfxScene* item = (PalaceGfxScene*)currentDrawingItem;
    int i;

    for (i = 0; i < 10; i++, state++, v++) {
        switch (*state) {
        case 1: {
            s16 sy;
            s16 sx;
            worldToScreen(v->x, v->y, v->z, &sx, &sy);
            ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + i].object)->pos.x = sx;
            ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + i].object)->pos.y = sy;
            ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + i].object)->pos.z = 0.0f;
            ((PalaceGfxObject*)graphicsRelatedArray[item->firstHandle + i].object)->frameIndex = 0;
            ((PalaceGfxObject*)graphicsRelatedArray[item->firstHandle + i].object)->flags |= 2;
            *state = 2;
            break;
        }
        case 2: {
            s16 sy;
            s16 sx;
            worldToScreen(v->x, v->y, v->z, &sx, &sy);
            ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + i].object)->pos.x = sx;
            ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + i].object)->pos.y = sy;
            ((PalaceGfxObject*)graphicsRelatedArray[palaceHitMarkerScene->firstHandle + i].object)->pos.z = 0.0f;
            {
                int diff = 2 - ((PalaceGfxObject*)graphicsRelatedArray[item->firstHandle + i].object)->scale;
                BOOL isZero = diff ? 0 : 1;
                if (isZero) {
                    ((PalaceGfxObject*)graphicsRelatedArray[item->firstHandle + i].object)->flags &= ~2;
                    *state = 0;
                }
            }
            break;
        }
        }
    }
    if (palaceHitMarkersStopped != 0) {
        removeCurrentDrawingItem();
        removeGraphicsElementFromScene((DrawingSceneStruct*)palaceHitMarkerScene);
        palaceHitMarkersStopped = 0;
    }
}

// .text:0x000CE8E4 size:0x70 mapped:0x8070D978
void palaceFlame_spawnAll(void) {
    PalaceHazeEmitter* emitter;
    u32 i;

    for (i = 0; i < 4; i++) {
        emitter = allocParticleEffect((void*)palaceFlame_update, 0x80, 0, 0x15, 1, 0);
        if (emitter != NULL) {
            palaceFlame_init(emitter, i);
        }
    }
}

// .text:0x000CE56C size:0x378 mapped:0x8070D600
void palaceFlame_init(PalaceHazeEmitter* emitter, u8 kind) {
    PalaceHazeParticle* p;
    int i;
    f32 ang;
    f32 alpha;

    p = emitter->particles;
    emitter->_10 = palaceTextures[0];
    emitter->origin = palaceFlamePositions[kind];
    emitter->kind = kind;
    emitter->_25 = 1;
    alpha = 255.0f;
    i = 0;
    for (; p != NULL; p = p->next) {
        ang = 0.017453292f * (f32)(rand() % 360);
        p->velX = 0.01 * cosf_kludge(ang);
        p->velZ = 0.01 * sinf_kludge(ang);
        p->_14 = 0.12f;
        p->_48 = i * 4;
        p->scale = 0.5f;
        p->scale = p->scale + (f64)((u32)rand() % 2500) / 1000.0;
        p->_38 = 2.0 * p->scale;
        p->_3C = 6.0 * p->scale;
        p->_20 = (f64)(rand() % 101) / 100.0;
        p->origin.x = emitter->origin.x;
        p->origin.y = emitter->origin.y;
        p->origin.z = emitter->origin.z;
        p->alpha = alpha;
        p->alphaByte = alpha;
        p->_4F = p->_4A = rand() % 24 + 0x48;
        p->_4D = 0x15;
        p->_4E = 0;
        p->index = i;
        i++;
    }
}

// .text:0x000CDFA4 size:0x5C8 mapped:0x8070D038
BOOL palaceFlame_update(PalaceHazeEmitter* emitter) {
    PalaceHazeParticle* p;

    p = emitter->particles;
    if (g_GameLogic.gameStatus >= GAME_STATUS_0x1B && g_GameLogic.gameStatus <= GAME_STATUS_MINIGAME_READY) {
        return 0;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL || g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
        if (palaceFlame_isOnScreen(emitter->origin, 6.0f, 4.0f) == 0) {
            return 0;
        }
    }
    fn_80033620(emitter);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    do {
        if (p->_48 <= 0 && p->_4A != 0) {
            if (p->index % 3 == 0) {
                GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
                palaceFlameColor = palaceFlameShadeColor;
            } else {
                GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
                palaceFlameColor = palaceFlameGlowColor;
            }
            fn_8003403C(p->_38, p->_3C);
            fn_80033CC8(p, emitter->_10);
            if ((u32)returnsCurrentMode() == 0) {
                palaceFlame_updateParticle(p);
            }
        }
        p->_48 -= (returnsCurrentMode() == 0);
        if (p->_4A == 0) {
            palaceFlame_respawnParticle(p, emitter);
        }
        p = p->next;
    } while (p != NULL);
    emitter->_25 = 1;
    return 0;
}

// .text:0x000CDD90 size:0x214 mapped:0x8070CE24
void palaceFlame_updateParticle(PalaceHazeParticle* p) {
    p->_38 = p->_20 * (4.0 * p->scale / p->_4F) + p->_38;
    p->_3C = p->_20 * (-2.0 * p->scale / p->_4F) + p->_3C;
    p->alpha = p->alpha + -255.0f / (f32)p->_4F;
    if (p->alpha < 0.0f) {
        p->alpha = 0.0f;
    }
    p->alphaByte = p->alpha;
    p->_40[0] = palaceFlameColor[0] * (p->alphaByte / 255.0);
    p->_40[1] = palaceFlameColor[1] * (p->alphaByte / 255.0);
    p->_40[2] = palaceFlameColor[2] * (p->alphaByte / 255.0);
    p->origin.x = p->origin.x + p->velX;
    p->origin.y = p->origin.y - p->_14;
    p->origin.z = p->origin.z + p->velZ;
    p->_4A--;
}

// .text:0x000CDB48 size:0x248 mapped:0x8070CBDC
void palaceFlame_respawnParticle(PalaceHazeParticle* p, PalaceHazeEmitter* emitter) {
    f32 ang;
    f32 alpha;

    ang = 0.017453292f * (f32)(rand() % 360);
    p->velX = 0.01 * cosf_kludge(ang);
    p->velZ = 0.01 * sinf_kludge(ang);
    p->_14 = 0.12f;
    p->scale = 0.5f;
    p->scale = p->scale + (f64)((u32)rand() % 2500) / 1000.0;
    p->_38 = 2.0 * p->scale;
    p->_3C = 6.0 * p->scale;
    p->_20 = (f64)(rand() % 101) / 100.0;
    alpha = 255.0f;
    p->_4F = p->_4A = rand() % 24 + 0x48;
    p->origin.x = emitter->origin.x;
    p->origin.y = emitter->origin.y;
    p->origin.z = emitter->origin.z;
    p->alpha = alpha;
    p->alphaByte = alpha;
    p->_4A = p->_4F;
    p->_48 = 0;
}

// .text:0x000CD968 size:0x1E0 mapped:0x8070C9FC
E(u8, BOOL) palaceFlame_isOnScreen(Vec pos, f32 width, f32 height) {
    Vec out;
    Vec corners[4];
    camera_803c639c_s* camera;
    u32 i;
    u8 code;
    u8 combined = 0;
    f32 left;
    f32 right;
    f32 bottom;
    f32 top;

    camera = returnFloatFromModeIndex(returnsCurrentMode());
    PSMTXMultVec(camera->view, &pos, &pos);
    if (pos.z > -1.0f || pos.z < -512.0f) {
        return FALSE;
    }
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = pos.z;
    left = pos.x - width / 2.0f;
    corners[0].x = corners[3].x = left;
    right = pos.x + width / 2.0f;
    corners[1].x = corners[2].x = right;
    bottom = pos.y - height / 2.0f;
    corners[0].y = corners[1].y = bottom;
    top = pos.y + height / 2.0f;
    corners[3].y = corners[2].y = top;
    for (i = 0; i < 4; i++) {
        PSMTX44MultVec(camera->proj, &corners[i], &out);
        code = out.x < -1.0f;
        code |= (out.x > 1.0f) << 1;
        code |= (out.y < -1.0f) << 2;
        code |= (out.y > 1.0f) << 3;
        if (code == 0) {
            return TRUE;
        }
        combined &= code;
    }
    if ((combined & 3U) == 1 || (combined & 3U) == 2) {
        return FALSE;
    }
    if ((combined & 0xCU) == 4 || (combined & 0xCU) == 8) {
        return FALSE;
    }
    return TRUE;
}

// .text:0x000CD958 size:0x10 mapped:0x8070C9EC
void palaceHitMarker_stop(void) {
    palaceHitMarkersStopped = 1;
}

// .text:0x000CCC24 size:0xD34 mapped:0x8070BCB8
void palaceMinigameObjectLoading(void** files, u32* ids) {
    StadiumObject* o;
    StadiumObject* entry;
    StadiumObject* obj;
    PalaceChompObj* chomp;
    u32 sandCount;
    u32 i;
    u32 idx;
    u32 propCount;
    StadiumObject* head;
    u32 firstProp;
    u32 count;
    u8 done = FALSE;
    u32 chompIdx;
    u32 j;

    for (sandCount = 0; sandCount < 10; sandCount++) {
        if (palaceTreePlacements[sandCount].kind == 0xD) {
            break;
        }
    }
    propCount = sandCount + 5;
    stadiumObjectCollision.propCount = propCount;
    hugeAnimStruct.actorTables[3] = ActorObjectInitTable(propCount);

    idx = 0;
    animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[1]], 0, 0);
    idx++;
    for (i = 0; i < 3; i++, idx++) {
        animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[3]], 0, 0);
        actorSetAnimBank((ACTActor*)&hugeAnimStruct.actorTables[3]->entries[idx], (u32)files[ids[3] + 2]);
    }
    chompIdx = idx;
    animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[4]], 0, 0);
    idx++;
    firstProp = idx;
    for (i = 0; i < sandCount; idx++, i++) {
        animateBallRelated(hugeAnimStruct.actorTables[3], idx, idx, files[ids[8]], 0, 0);
        actorSetAnimBank((ACTActor*)&hugeAnimStruct.actorTables[3]->entries[idx], (u32)files[ids[8] + 2]);
    }
    for (i = 0; i < propCount; i++) {
        storeActorDrawArgs(&hugeAnimStruct.actorTables[3]->entries[i], 4, stadiumObjectCollision.lights[0],
                    stadiumObjectCollision.lights[1], stadiumObjectCollision.lights[2],
                    stadiumObjectCollision.lights[3]);
    }
    if (files[ids[15]] != NULL && files[ids[17]] != NULL) {
        adjustInternalPointers(files[ids[15]]);
        ACTActorRelated(files[ids[15]], &hugeAnimStruct.actorTables[3]->entries[0]);
        chompMorphs[0].file = (u32)files[ids[17]];
        actRelated(files[ids[15]], &chompMorphs[0]);
        actorRelated(&chompMorphs[0], 0, 1);
    }
    fn_80035750(files[ids[25]], files[ids[24]], 5);
    palaceHitMarkerScene = (PalaceGfxScene*)insertSceneTask(palaceHitMarker_update, 2);
    addGraphicsElementToScene((DrawingSceneStruct*)palaceHitMarkerScene, warioPalaceRecords);
    chainChomp_initChains();

    stadiumObjectCollision.objectCount = 67;
    stadiumObjectCollision.objects = _OSAllocFromHeap(32, 67 * sizeof(StadiumObject));
    stadiumObjectCollision.objectsRelated = _OSAllocFromHeap(32, 67 * sizeof(StadiumObject));
    memset(obj = stadiumObjectCollision.objects, 0, 0x28D4);
    palaceFirstChomp = 0;
    obj->links = ccsChompChainLinks;
    obj->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[0];
    obj->triangles = files[ids[13]];
    obj->callback = ccsChompModel_update;
    obj->func = NULL;
    obj->_90b1 = 0;
    obj->fadeByDepth = TRUE;
    obj->_9C = 0;
    obj->alpha = 0xFF;
    obj->preDraw = ccsChompModel_setEyeTexture;
    obj->effect = (StadiumObjectEffect*)&chompMorphs[0];
    obj->animActive = 0;
    obj->animIndex = -1;
    obj->drawPass = 1;
    chomp = (PalaceChompObj*)obj;
    ccsChompModel_reset(chomp);
    ((Control*)obj)->type = 0;
    obj->_CA = 0xFF;
    palaceChompCount++;

    o = obj + 1;
    entry = o;
    count = 1;
    for (i = 0; i < 3; i++) {
        head = stadiumObjectCollision.objects;
        entry->_9D[0] = 1;
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[i + 1];
        o->triangles = NULL;
        o->callback = (void (*)(StadiumObject*))chompZzz_update;
        o->func = NULL;
        o->hasShadow = FALSE;
        o->_90b1 = 0;
        ((PalaceSpinObj*)entry)->rate = ((ACTActor*)o->model)->animSpeed;
        o->fadeByDepth = FALSE;
        ((Control*)o)->type = 0;
        CTRLSetScale((Control*)o, 0.75f, 0.75f, 0.75f);
        o->alpha = 0xFF;
        o->preDraw = chompZzz_faceCamera;
        o->effect = NULL;
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = 1;
        ((PalaceSpinObj*)entry)->stateFlag = &head->_CA;
        entry->_9C = i;
        ((PalaceSpinObj*)entry)->timer = i % 3 * 30;
        ((PalaceSpinObj*)entry)->_AD = 0;
        count++;
        entry = ++o;
    }

    for (i = 0; i < 3; i++) {
        entry->anchorA = &ccsChompChainLinks[i];
        entry->anchorB = &ccsChompChainLinks[i + 1];
        entry->_9D[0] = 2;
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[chompIdx];
        o->triangles = NULL;
        o->callback = chainChomp_updateLink;
        o->func = NULL;
        o->hasShadow = TRUE;
        o->_90b1 = 0;
        o->fadeByDepth = TRUE;
        ((Control*)o)->type = 0;
        memset(&o->pos, 0, sizeof(Vec));
        o->alpha = 0xFF;
        o->preDraw = (void (*)(StadiumObject*))chainChomp_preDrawLink;
        o->effect = NULL;
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = 1;
        entry->_9C = i;
        entry = ++o;
        count++;
    }

    for (i = 0; i < 10; i++, o++, count++) {
        if (palaceTreePlacements[i].kind == 0xD) {
            done = TRUE;
        }
        if (done) {
            for (j = i; j < 11; j++) {
                palaceTreePlacements[j].kind = 0xD;
            }
            break;
        }
        o->_9D[0] = palaceTreePlacements[i].kind;
        ((PalaceSandObj*)o)->phase = i * 30;
        o->model = (StadiumModel*)&hugeAnimStruct.actorTables[3]->entries[firstProp + i];
        o->triangles = NULL;
        o->callback = palaceTree_update;
        o->func = NULL;
        o->hasShadow = TRUE;
        o->_90b1 = o->hasShadow && o->triangles != NULL;
        ((Control*)o)->type = 0;
        CTRLSetScale((Control*)o, palaceTreePlacements[i].scale.x, palaceTreePlacements[i].scale.y, palaceTreePlacements[i].scale.z);
        CTRLSetTranslation((Control*)o, palaceTreePlacements[i].pos.x, palaceTreePlacements[i].pos.y, palaceTreePlacements[i].pos.z);
        CTRLSetRotation((Control*)o, 0.0f, -palaceTreePlacements[i].rotY, 0.0f);
        o->fadeByDepth = FALSE;
        o->alpha = 0xFF;
        o->effect = NULL;
        o->preDraw = (void (*)(StadiumObject*))palaceTree_preDraw;
        o->animActive = FALSE;
        o->animIndex = -1;
        o->drawPass = 1;
        done = FALSE;
    }

    if (stadiumObjectCollision.objectCount > count) {
        for (i = count; i < stadiumObjectCollision.objectCount; i++, o++) {
            o->_9D[0] = 0xFF;
            o->model = NULL;
            o->triangles = NULL;
            o->callback = NULL;
            o->func = NULL;
            o->hasShadow = FALSE;
            o->_90b1 = 0;
            o->fadeByDepth = FALSE;
            ((Control*)o)->type = 0;
            CTRLSetTranslation((Control*)o, 0.0f, 0.0f, 0.0f);
            CTRLSetRotation((Control*)o, 0.0f, 0.0f, 0.0f);
            o->alpha = 0;
            o->effect = NULL;
            o->animActive = FALSE;
            o->animIndex = -1;
        }
    }
    stadiumObjectCollision.vertexDataArray = NULL;
    fn_3_B97C8(palaceHitMarker_stop);
}

// .text:0x000CC81C size:0x408 mapped:0x8070B8B0
void ccs_resetPalaceObjects(void) {
    PalaceChompObj* obj;
    u32 i;

    for (i = 0; i < stadiumObjectCollision.objectCount; i++) {
        obj = (PalaceChompObj*)&stadiumObjectCollision.objects[i];
        if (stadiumObjectCollision.objects[i]._9D[0] == 0) {
            ccsChompModel_reset(obj);
            break;
        }
    }
    ccsChompModel_resetZzz();
    palaceFlame_spawnAll();
}

// .text:0x000CC5C4 size:0x258 mapped:0x8070B658
void ccsChompModel_reset(PalaceChompObj* obj) {
    obj->state = g_Minigame.ccs.chompState;
    actorRelated(obj->effect, 0, 2);
    obj->priorState = obj->state;
    obj->hasShadow = TRUE;
    ((Control*)obj)->type = 0;
    CTRLSetScale((Control*)obj, 0.75f, 0.75f, 0.75f);
    obj->pos.x = g_Minigame.ccs.chompPos.x;
    obj->pos.y = g_Minigame.ccs.chompPos.y;
    obj->pos.z = g_Minigame.ccs.chompPos.z;
    obj->yaw = shortAngleToRad(g_Minigame.ccs.chompYaw);
    CTRLSetRotation((Control*)obj, 0.0f, obj->yaw, 0.0f);
    CTRLSetTranslation((Control*)obj, obj->pos.x, -obj->pos.y, obj->pos.z);
    ccsChompModel_initChain();
    ccsChompModel_layOutChain((StadiumObject*)obj);
}

// .text:0x000CC438 size:0x18C mapped:0x8070B4CC
void ccsChompModel_initChain(void) {
    f32 t;

    chainChompPhysicsParams.restLength = 1.755f;
    chainChompPhysicsParams.restitution = 0.5f;
    chainChompPhysicsParams.stiffness = 300.0f;
    chainChompPhysicsParams.damping = 20.0f;
    chainChompPhysicsParams.groundFriction = 1.5f;
    chainChompPhysicsParams.dragCoefficient = 0.001f;
    chainChompPhysicsParams.solverIterations = 8;
    t = 1.0f / chainChompPhysicsParams.solverIterations;
    chainChompPhysicsParams.externalForceScale = t / 60.0f;
    chainChompPhysicsParams.dampingA = chainChompPhysicsParams.externalForceScale * chainChompPhysicsParams.externalForceScale;
    chainChompPhysicsParams.dampingB = 1.0f / (2.0f * chainChompPhysicsParams.externalForceScale);
    ccsChompModel_initLinks(ccsChompChainLinks);
}

// .text:0x000CC354 size:0xE4 mapped:0x8070B3E8
void ccsChompModel_initLinks(StadiumLink* links) {
    StadiumLink* link;
    u32 i;

    if (links != NULL) {
        for (i = 0, link = links; i < 4; i++, link++) {
            if (i == 3) {
                link->weight = chompChainLinkWeight;
                link->radius = 0.504375f;
                link->pinned = 1;
            } else {
                link->weight = chompChainLinkWeight;
                link->radius = 0.504375f;
            }
            link->mobility = 1.0f / link->weight;
            memset(&link->pos, 0, 0x18);
            memset(&link->vel, 0, sizeof(Vec));
            memset(&link->accel, 0, sizeof(Vec));
        }
    }
}

// .text:0x000CC1D4 size:0x180 mapped:0x8070B268
void ccsChompModel_resetZzz(void) {
    Mtx m;
    Vec v;
    StadiumObject* obj;
    ACTActor* actor;
    u32 i;
    u32 first;
    f32 ang;

    ang = shortAngleToRad(g_Minigame.ccs.chompYaw);
    PSMTXRotRad(m, 'Y', 0.017453292f * -ang);
    v.x = 4.5f;
    v.y = 9.0f;
    v.z = 0.0f;
    PSMTXMultVec(m, &v, &v);
    for (first = 0; first < stadiumObjectCollision.objectCount; first++) {
        if (stadiumObjectCollision.objects[first]._9D[0] == 1) {
            break;
        }
    }
    for (i = first; i < first + 3; i++) {
        obj = &stadiumObjectCollision.objects[i];
        CTRLSetTranslation((Control*)obj, g_Minigame.ccs.chompPos.x + v.x, g_Minigame.ccs.chompPos.y - v.y, g_Minigame.ccs.chompPos.z + v.z);
        actor = (ACTActor*)obj->model;
        ((PalaceSlotObject*)obj)->animPhase = i % 3 * 30;
        obj->pos.x = 0.0f;
        actor->animFrame = obj->pos.x;
        actor->applyFrame = TRUE;
        setActorAnimFrame(actor->actor, actor->animFrame);
    }
}

// .text:0x000CBF80 size:0x254 mapped:0x8070B014
void ccsChompModel_layOutChain(StadiumObject* obj) {
    Vec v;
    Vec w;
    Mtx m;
    PalaceObjControl ctrl;
    u32 i;
    f32 t;
    f32 a;
    f32 dz;

    v = chompChainAttachOffset[0];
    v.y = -4.5f;
    ctrl.ctrl.type = 0;
    CTRLSetRotation(&ctrl.ctrl, 0.0f, obj->yaw, 0.0f);
    CTRLBuildMatrix(&ctrl.ctrl, m);
    PSMTXMultVec(m, &v, &v);
    v.y *= -1.0f;
    v.x = v.x + obj->pos.x;
    v.y = v.y + obj->pos.y;
    v.z = v.z + obj->pos.z;
    w = v;
    for (i = 4; i != 0; i--) {
        obj->links[i - 1].pos.x = w.x;
        obj->links[i - 1].pos.y = w.y;
        w.y = w.y - 2.4f;
        obj->links[i - 1].pos.z = w.z;
        if ((f64)w.y - 0.15000000223517418 < 0.0) {
            t = (f32)(0.15000000223517418 - w.y) / 2.4f;
            a = acos(t);
            t = cos(a);
            dz = 2.4f * t;
            w.y = 0.15f;
            w.z = w.z + dz;
        }
    }
    for (i = 0; i < 4; i++) {
        obj->links[i].prevPos = obj->links[i].pos;
        memset(&obj->links[i].vel, 0, sizeof(Vec));
        memset(&obj->links[i].accel, 0, sizeof(Vec));
    }
}

// .text:0x000CBC18 size:0x368 mapped:0x8070ACAC
void ccsChompModel_update(StadiumObject* obj) {
    obj->pos.x = g_Minigame.ccs.chompPos.x;
    obj->pos.y = g_Minigame.ccs.chompPos.y;
    obj->pos.z = g_Minigame.ccs.chompPos.z;
    obj->yaw = -(57.29578f * shortAngleToRad(g_Minigame.ccs.chompYaw));
    CTRLSetTranslation((Control*)obj, obj->pos.x, -obj->pos.y, obj->pos.z);
    CTRLSetRotation((Control*)obj, 0.0f, obj->yaw, 0.0f);
    ccsChompModel_updateChain(obj);
    if (g_Minigame.ccs.chompState != obj->_CA) {
        obj->_CA = g_Minigame.ccs.chompState;
        ccsChompModel_setAnimForState(obj);
        ccsChompModel_layOutChain(obj);
    }
}

// .text:0x000CBAFC size:0x11C mapped:0x8070AB90
void ccsChompModel_updateChain(StadiumObject* obj) {
    StadiumLink* lastLink = &obj->links[3];
    Mtx m;
    Vec axis = {0.0f, 1.0f, 0.0f};
    Vec force = {0.0f, 0.0f, 0.0f};
    Vec v;

    PSMTXRotAxisRad(m, &axis, 0.017453292f * obj->yaw);
    PSMTXMultVec(m, &chompChainAttachOffset[0], &v);
    PSVECAdd(&v, &obj->pos, &v);
    v.y += 4.5;
    lastLink->pos = v;
    lastLink->prevPos = lastLink->pos;
    chainChomp_simulateAndCollide(&chainChompPhysicsParams, obj->links, 4, &force, obj);
}

// .text:0x000CBA9C size:0x60 mapped:0x8070AB30
void ccsChompModel_setEyeTexture(StadiumObject* obj) {
    StadiumModel* model = obj->model;
    PalaceMaterialFlags* mat = ((PalaceModelRoot*)model->root)->next->next->next->next->next;

    if (obj->_CA == 0) {
        mat->flags &= ~0x1FFF;
        mat->flags |= 3;
    } else {
        mat->flags &= ~0x1FFF;
        mat->flags |= 2;
    }
}

// .text:0x000CB8A8 size:0x1F4 mapped:0x8070A93C
void ccsChompModel_setAnimForState(StadiumObject* obj) {
    switch (obj->_CA) {
    case 0:
        actorRelated(obj->effect, 0, 2);
        ccsChompModel_resetZzz();
        break;
    case 3:
        actorRelated(obj->effect, 0, 4);
        break;
    case 1:
        actorRelated(obj->effect, 0, 3);
        break;
    case 2:
    default:
        actorRelated(obj->effect, 0, 1);
        break;
    }
}
