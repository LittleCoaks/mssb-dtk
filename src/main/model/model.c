#define SQRT2_LINKAGE static
#include "main/model/File_0x800127f8.h"
#include "main/ui/File_0x80034e20.h"
#include "Dolphin/os.h"
#include "C3/actor/act.h"
#include "C3/geoPalette/geoPalette.h"
#include "main/file/File_0x80021ca4.h"
#include "main/model/actor_util.h"
#include "main/file/dvd_cancel.h"
#include "main/model/File_0x80013680.h"
#include "main/model/File_0x80014d4c.h"
#include "main/file/dvdsys.h"
#include "static/UnknownHomes_Static.h"
#include "main/model/File_0x80014e50.h"
#include "main/model/File_0x80014f40.h"
#include "main/model/File_0x8001594c.h"
#include "game/UnknownHomes_Game.h"
#include "main/model/File_0x80018024.h"
#include "main/system/memory_stack.h"
#include "main/model/File_0x80018270.h"
#include "main/model/File_0x8001a6b0.h"
#include "main/system/scene_task_list.h"
#include "main/graphics/shadow_map.h"
#include "main/graphics/File_0x8003a538.h"
#include "main/model/File_0x8001f4c0.h"
#include "main/model/File_0x8001b2d0.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "main/model/File_0x8001b728.h"
#include "main/model/File_0x8001b80c.h"
#include "main/model/File_0x800bdd74.h"
#include "main/model/File_0x8001b918.h"
#include "main/model/File_0x8001c588.h"
#include "C3/anim.h"
#include "main/model/File_0x8001c67c.h"
#include "C3/actor.h"
#include "main/model/File_0x8001c920.h"
#include <stdarg.h>
#include "main/model/File_0x8001cbd4.h"
#include "main/model/character_lighting.h"
#include "main/model/File_0x8001ce74.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"
#include "C3/actor/actorAnim.h"
#include "C3/light/light.h"
#include "main/model/File_0x800bd478.h"
#include "main/model/File_0x8001d0d0.h"
#include "C3/control.h"
#include "main/model/File_0x8001d110.h"
#include "main/model/File_0x8001d148.h"
#include "main/model/File_0x8001d180.h"
#include "C3/skinning.h"
#include "main/model/File_0x8001e460.h"
#include "main/model/File_0x8001f228.h"
#include "main/model/File_0x8001f5e8.h"
#include "main/model/File_0x800bdc88.h"
#include "main/graphics/texture_header.h"
#include "game/minigame/minigame_models.h"
#include "main/model/File_0x8001fc4c.h"
#include "game/match_setup/match_loading.h"
#include "main/model/hand_items.h"
#include "main/model/stadium_lights.h"
#include "main/model/actor_object.h"
#include "main/graphics/File_0x80052734.h"
#include "main/text/text.h"

typedef struct _StadiumLightInput {
    Vec pos;
    GXColor color;
} StadiumLightInput;

typedef struct StadiumLights {
    /* 0x00 */ StadiumLightInput lights[4];
    /* 0x40 */ u8 _40[4]; // no reader; StadiumLightParams has its ambient colour here
} StadiumLights; // size: 0x44

struct HandModelEntry;
struct ModelSlotBlock;

extern Mtx yScale15Over14Mtx;
extern Mtx yScale14Over15Mtx;

static u8 handPoseBlocks[0x520];

/* .sbss is laid out in reverse declaration order. */
u8 highLevelSimulationFlag[4];
u8 handPoseGroupWanted[8];
void* handPoseMemory;
u8 firstHandPoseIndex;
s32 freeHandPoseBlock;
void* handItemMemory;
u8* handItemLoadOwner;
u8* handItemLoadBlock;
u32 drawingActorObject;
u8 loadModelHandSlot;
u8 loadModelStarted;
struct ModelSlotBlock* loadModelBlock;
u8 handItemReadStarted;
u32 handItemSetTexPalette;
u8 handItemSetStep;
u32 handItemTexPalette;
u8 evenHandItemLoaded;
u8 oddHandItemLoaded;
u8 handItemLoadActive;
u8 handPoseReadStarted;
u8 handPoseSearchDone;
u8 handPoseLoadCount;
void (*afterShadowMapCallback)(void);
s32 practiceLoadIndex;

typedef struct ModelSlotBlock {
    /* 0x00 */ void** loaded; // relocated part table: four offsets at [0..3]
    /* 0x04 */ union {
        MorphEffect effect;
        struct {
            void* _04;
            u8 _08[0x10 - 0x08];
            MorphTrackState control;
            void* file;
            u8 _34[0x5C - 0x34];
            s8 _5C;
            u8 _5D[3];
        };
    };
    /* 0x60 */ u8 slot;
    /* 0x61 */ s8 objIndex;
    /* 0x62 */ u8 _62[2];
} ModelSlotBlock;

typedef struct ModelOwner {
    /* 0x00 */ ModelSlotBlock blocks[2];
    /* 0xC8 */ void* texPalette;
    /* 0xCC */ u8 _CC;
    /* 0xCD */ u8 flag;
    /* 0xCE */ u8 _CE;
    /* 0xCF */ E(s8, CHAR_ID) charId;
    /* 0xD0 */ s8 _D0;
    /* 0xD1 */ s8 _D1;
    /* 0xD2 */ u8 _D2[2];
} ModelOwner;

typedef struct ModelLoadTask {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u8 state;
    /* 0x15 */ u8 objIndex;
    /* 0x16 */ E(u8, CHAR_ID) charId;
    /* 0x17 */ u8 _17[2];
    /* 0x19 */ u8 team;
    /* 0x1A */ s8 player;
    /* 0x1B */ u8 mode;
    /* 0x1C */ u8 slot;
    /* 0x1D */ u8 variant;
    /* 0x1E */ u8 _1E[0x40 - 0x1E];
} ModelLoadTask;

typedef struct ModelLoadObject {
    /* 0x000 */ u8 _000[8];
    /* 0x008 */ void* modelData;
    /* 0x00C */ void* secondaryModelData;
    /* 0x010 */ ANIMBank* animBank;
    /* 0x014 */ ANIMBank* runnerBank;
    /* 0x018 */ ANIMBank* fielderBank;
    /* 0x01C */ u8 _01C[0x2C - 0x1C];
    /* 0x02C */ ModelSlotBlock* effect;
    /* 0x030 */ ModelOwner* owner;
    /* 0x034 */ Vec pos;
    /* 0x040 */ Vec rotation;
    /* 0x04C */ f32 speed;
    /* 0x050 */ u8 _050[0x62 - 0x50];
    /* 0x062 */ s16 animId;
    /* 0x064 */ s16 nextAnimId;
    /* 0x066 */ s16 queuedAnimId;
    /* 0x068 */ s16 _068;
    /* 0x06A */ s16 frame;
    /* 0x06C */ s16 _6C;
    /* 0x06E */ s16 _6E;
    /* 0x070 */ u8 _070[0x162 - 0x70];
    /* 0x162 */ u16 partBones[(0x252 - 0x162) / 2];
    /* 0x252 */ E(s8, CHAR_ID) charId;
    /* 0x253 */ u8 _253;
    /* 0x254 */ s8 objIndex;
    /* 0x255 */ s8 actorSlot;
    /* 0x256 */ u8 team;
    /* 0x257 */ s8 player;
    /* 0x258 */ u8 mode;
    /* 0x259 */ u8 variant;
    /* 0x25A */ u8 fieldingArm;
    /* 0x25B */ u8 battingStance;
    /* 0x25C */ u8 _25C;
    /* 0x25D */ u8 _25D;
    /* 0x25E */ u8 _25E;
    /* 0x25F */ u8 _25F;
    /* 0x260 */ u8 _260;
    /* 0x261 */ u8 _261;
    /* 0x262 */ u8 _262;
    /* 0x263 */ u8 _263;
    /* 0x264 */ u8 _264;
    /* 0x265 */ u8 _265;
    /* 0x266 */ u8 _266;
    /* 0x267 */ u8 _267;
    /* 0x268 */ u8 _268;
    /* 0x269 */ u8 _269;
    /* 0x26A */ u8 _26A;
    /* 0x26B */ u8 _26B;
    /* 0x26C */ u8 _26C;
    /* 0x26D */ u8 _26D;
    /* 0x26E */ u8 _26E;
    /* 0x26F */ u8 _26F;
    /* 0x270 */ u8 _270[0x277 - 0x270];
    /* 0x277 */ u8 shadowAlpha;
    /* 0x278 */ u8 isSlotNine;
    /* 0x279 */ u8 _279[0x27C - 0x279];
} ModelLoadObject;

#define HUGE_ANIM_RECORD_T ModelOwner
#define HUGE_ANIM_OBJECT_T ModelLoadObject
#include "HugeAnimStruct.h"
#include "main/file/assets.h"
#undef HUGE_ANIM_OBJECT_T
#undef HUGE_ANIM_RECORD_T

int fn_800B3C04(s32 slot, StadiumModelNode* node, Mtx camera);

/* Commons. The linker counts all three in the first one's slot:
 * 0x44 + 0x204C + 0x3154 = 0x51E4. */
StadiumLights sceneLights;
u8 destAnimStructs[0x204C]; // copy of hugeAnimStruct.pool
HugeAnimStruct hugeAnimStruct;

// The linker lays out a file's commons in first-use order. This unreferenced
// leaf uses the first two before any function uses hugeAnimStruct; mwld
// dead-strips it.
static void model_commonOrder(void) {
    sceneLights.lights[0].color.r = 0;
    destAnimStructs[0] = 0;
}

extern u8 lbl_803716B8[0x578];

/* initMirrorBoneMap addresses its tables as offsets from the
 * start of this unit's .data, which begins at lbl_800EE800, so the objects ahead
 * of the swap tables are defined first, before any function's jump table. */

u8 lbl_800EE800[0x110] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};

MatchFileDescriptor BallModelFiles[2] = {
    { ASSET_PROP_BALL },
    { ASSET_PROP_TOY_BALL },
};

MatchFileDescriptor MinigameCommonFiles[3] = {
    { ASSET_PROP_COIN },
    { ASSET_PROP_BALL_SHADOW },
    { ASSET_TEXT_MATCH },
};

static u16 mirrorBonePairs[][2] = {
    {0x16, 0x10}, {0x17, 0x11}, {0x18, 0x12}, {0x19, 0x13}, {0x1A, 0x14},
    {0x1B, 0x15}, {0x20, 0x1C}, {0x21, 0x1D}, {0x22, 0x1E}, {0x23, 0x1F},
    {0x26, 0x25}, {0x28, 0x27}, {0x3D, 0x3C}, {SHORT_TABLE_END, 0},
};

static u16 paragoombaMirrorPairs[][2] = {
    {0x2F, 0x34}, {0x30, 0x35}, {0x31, 0x36}, {0x32, 0x37}, {0x33, 0x38},
    {SHORT_TABLE_END, 0},
};

static u16 shyGuyMirrorPairs[][2] = {
    {0x41, 0x47}, {0x42, 0x48}, {0x43, 0x49}, {0x44, 0x4A}, {0x45, 0x4B},
    {0x46, 0x4C}, {SHORT_TABLE_END, 0},
};

u16 fullMirrorBoneMap[70] = {
    0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9,
    0xE, 0xF, 0xD, 0xC, 0xB, 0xA, 0x16, 0x17, 0x18, 0x19,
    0x1A, 0x1B, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x20, 0x21,
    0x22, 0x23, 0x1C, 0x1D, 0x1E, 0x1F, 0x24, 0x26, 0x25, 0x28,
    0x27, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31,
    0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B,
    0x3D, 0x3C, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
};

u8 ballModelFileSets[0x54] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 0, 14,
    15, 16, 17, 18, 19, 20, 21, 22, 23, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 0, 0,
};

s16 handItemFileBase[0x36] = {
    0x0, 0x6, 0xC, 0x12, 0x18, 0x1E, 0x24, 0x2A, 0x30,
    0x36, 0x3C, 0x42, 0x48, 0x4E, 0x54, 0x5A, 0x60, 0x66,
    0x6C, 0x72, 0x78, 0x7E, 0x84, 0x8A, 0x90, 0x96, 0x9C,
    0xA2, 0xA8, 0xAE, 0xB4, 0xBA, 0xC0, 0xC6, 0xCC, 0xD2,
    0xD8, 0xDE, 0xE4, 0xEA, 0xF0, 0xF6, 0xFC, 0x102, 0x108,
    0x10E, 0x114, 0x11A, 0x120, 0x126, 0x12C, 0x132, 0x138, 0x13E,
};

s16 handPoseFileByCharacter[0x36] = {
    0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8,
    0x9, 0xA, 0xB, 0xC, 0xD, -1, 0xE, -1, 0xF,
    0x10, 0x11, 0x12, 0x13, 0x13, 0x13, 0x14, 0x14, 0x14,
    0x15, 0x16, 0xD, 0xD, 0xD, 0xD, 0x17, 0x17, 0x17,
    0x17, -1, -1, 0x19, 0x1A, 0x1B, 0xC, 0x12, -1,
    -1, -1, -1, 0x1C, 0x1C, 0x1C, 0x1C, 0x15, 0x15,
};

extern MatchFileDescriptor CharacterFiles[];
extern MatchFileDescriptor HandPoseEventSetFiles[];
extern MatchFileDescriptor CharacterHandFiles[];

void* characterFiles = CharacterFiles;
void* handPoseFiles = HandPoseEventSetFiles;

static u16 paratroopaMirrorPairs[][2] = {
    {0x4A, 0x4B}, {SHORT_TABLE_END, 0},
};

static u16 birdoMirrorPairs[][2] = {
    {0x2F, 0x34}, {SHORT_TABLE_END, 0},
};

void* characterHandFiles = CharacterHandFiles;
void (*stadiumDrawHooks[2])(Mtx view, int flag, u32 pass) = { NULL, NULL };
u8 handAttachBoneIDs[8] = { 0x13, 0x19, 0x14, 0x1A, 0x4A, 0x4B, 0x3C, 0x3D };
f32 shadowFadeHeight = 2.0f;
u8 toyFieldShadowAlpha = 0x20;
u8 toyFieldShadowGrey = 0xFF;
u8 handPoseRangePending = 1;
u8 handItemPartOrder[4] = { 0, 1, 2, 3 };

typedef struct ModelObject {
    /* 0x000 */ void* actors[1];
    /* 0x004 */ u8 _004[0x30 - 0x04];
    /* 0x030 */ ModelOwner* owner;
    /* 0x034 */ u8 _034[0x162 - 0x34];
    /* 0x162 */ u16 partBones[(0x252 - 0x162) / 2];
    /* 0x252 */ E(s8, CHAR_ID) charId;
    /* 0x253 */ u8 _253[0x254 - 0x253];
    /* 0x254 */ s8 slot;
} ModelObject;

typedef struct {
    /* 0x000 */ u8 _000[0x1E8];
    /* 0x1E8 */ u8 unk1E8;
    /* 0x1E9 */ u8 _1E9[0x578 - 0x1E9];
} lbl_803716B8_view_800127f8;
#define lbl_803716B8 (*(lbl_803716B8_view_800127f8*)&lbl_803716B8)

typedef u8 handItemPartOrder_view_800127f8[];
#define handItemPartOrder (*(handItemPartOrder_view_800127f8*)&handItemPartOrder)
extern u8 handAttachBoneIDs[8];

extern void initHandItemActorEntry(void* entries, s32 slot, s32 slot2, void* layout);

#define FIELD_U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define FIELD_S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define FIELD_U16(p, off) (*(u16*)((u8*)(p) + (off)))
#define FIELD_U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FIELD_PTR(p, off) (*(u8**)((u8*)(p) + (off)))
#define RECORD_COUNT 13
#define OBJECT_TABLE_OFFSET 0x2C50
#define CHAR_RECORD_COUNT 54
#define HAND_FILES_PER_CHARACTER 6
#define CHARACTER_FILE_COUNT 19
#define FIRST_RUNNER_SLOT 9
#define TOY_FIELD_PLAYER_COUNT 4
#define STADIUM_POOL_OBJECT_SIZE 0x27C
#define STADIUM_POOL_COUNT 13
#define BALL_MODEL_COUNT 25
#define HA(off)       (((u8*)&hugeAnimStruct) + (off))
#define HA_OBJ(index) (*(u8**)(HA((index) * 4) + 0x2C50))
#define MODEL_RECORD_BASE 0xC04
#define MODEL_RECORD_SIZE 0x27C
#define MODEL_RECORD(index) (HA(MODEL_RECORD_BASE + (index) * MODEL_RECORD_SIZE))
#define HA_U32(off) (*(u32*)HA(off))
#define HA_SLOTS (*(hugeAnimStruct_view_8001a3fc*)&hugeAnimStruct)
#define MODEL_BONE_FLAGGED(actor, bone) \
    (*(u8*)(((u8**)*(u8**)((u8*)(actor) + 0x18))[bone] + 0x136))
#define CHAR_RECORD_FIELD(i, off) (*(u32*)((u8*)characterFiles + (i) * 0x130 + (off)) & 0x0FFFFFFF)
#define ROUND_UP_32(v) (((v) + 0x1F) & ~0x1F)
#define OBJ_S16(o, off) (*(s16*)((u8*)(o) + (off)))
#define OBJ_U8(o, off)  (*(u8*)((u8*)(o) + (off)))
#define OBJ_F32(o, off) (*(f32*)((u8*)(o) + (off)))
#define OFFSET_TABLE ((u32*)HA_U32(0x2C84))
#define MODEL_ARAM_FILE(rec, offset) ((u8*)characterFiles + ((s8)(rec)[0x252] * 0x13 + (offset)) * 16)
#define MODEL_RECORD_BUFFER(rec, offset) (((u32*)HA(offset))[(s8)(rec)[0x255] * 5])
#define MODEL_LOAD_STATE (*HA(0x2D8D))
#define MODEL_ANIM_READY ((s8)((u8*)&lbl_803C6CF8)[0x715] == 1)
#define MODEL_STATE_VIEW(p) ((u8*)(p))
#define REC_FIELD(rec, off) (*(u32*)((u8*)(rec) + (off)) & 0x0FFFFFFF)
#define TRACK_MAX(maxVar, rec, off)         \
    do {                                    \
        u32 v_ = REC_FIELD(rec, off);       \
        if ((maxVar) < v_) {                \
            (maxVar) = v_;                  \
        }                                   \
    } while (0)
#define STADIUM_HOOK() (stadiumDrawHooks[drawBufferIndex == 0])
#define CAMERA_VIEW(mode) ((MtxPtr)((u8*)getDrawCamera(mode) + 0x40))
#define RUN_STADIUM_HOOK(mode, arg)                      \
    if (STADIUM_HOOK() != NULL) {                        \
        STADIUM_HOOK()(CAMERA_VIEW(mode), (arg), 1);     \
    }
#define RUN_AND_CLEAR_STADIUM_HOOK(mode)                 \
    if (STADIUM_HOOK() != NULL) {                        \
        STADIUM_HOOK()(CAMERA_VIEW(mode), 1, 1);         \
        STADIUM_HOOK() = NULL;                           \
    }
#define DRAW_OVERLAY_TABLE(overlay)                                                                        \
    do {                                                                                               \
        u16 k;                                                                                         \
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);                                                       \
        GXSetCullMode(GX_CULL_BACK);                                                                   \
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);                   \
        for (k = 0; k < hugeAnimStruct.actorTables[2]->count; k++) {                                   \
            overlay = &hugeAnimStruct.actorTables[2]->entries[k];                                      \
            if (overlay->actor != NULL && hugeAnimStruct.actorTables[2]->entries[k].applyControl != 0) { \
                PMEffect* effect = &((PMEffect*)hugeAnimStruct.actorEntries)[k];                       \
                if (effect->update != NULL) {                                                          \
                    effect->update(k);                                                                 \
                }                                                                                      \
                drawActorObjectEntry(overlay, CAMERA_VIEW(0));                                                   \
            }                                                                                          \
        }                                                                                              \
    } while (0)

#undef handItemPartOrder
#undef lbl_803716B8
extern void initHandItemActorEntry(void* entries, s32 slot, s32 slot2, void* layout);
extern u8 handItemLoadActive;
extern u8 oddHandItemLoaded;
extern u8 evenHandItemLoaded;
extern u32 handItemTexPalette;
extern u8 handItemReadStarted;
extern u8* handItemLoadBlock;
extern u8* handItemLoadOwner;
extern u8 handAttachBoneIDs[8];
typedef struct CompressedFileEntry {
    /*0x00*/ u8 _00[0x10];
} CompressedFileEntry;
typedef struct {
    /*0x0000*/ u8 _0000[0x2D48];
    /*0x2D48*/ s32 modelDest;
    /*0x2D4C*/ u8 _2D4C[0x2D50 - 0x2D4C];
    /*0x2D50*/ s16 modelIndex;
    /*0x2D52*/ u8 modelLoadState;
    /*0x2D53*/ u8 _2D53[0x3154 - 0x2D53];
} hugeAnimStruct_view_80014d4c;

#define hugeAnimStruct (*(hugeAnimStruct_view_80014d4c*)&hugeAnimStruct)
typedef CompressedFileEntry* characterFiles_view_80014d4c;

#undef hugeAnimStruct
typedef struct {
    /*0x0000*/ u8 _0000[0x2D54];
    /*0x2D54*/ s32 fileDest;
    /*0x2D58*/ u8 _2D58[0x2D5C - 0x2D58];
    /*0x2D5C*/ u16 fileIndex;
    /*0x2D5E*/ u8 fileLoadState;
    /*0x2D5F*/ u8 _2D5F[0x3154 - 0x2D5F];
} hugeAnimStruct_view_80014e50;

#define hugeAnimStruct (*(hugeAnimStruct_view_80014e50*)&hugeAnimStruct)
typedef struct {
    /*0x000*/ u8 _000[0x1E8];
    /*0x1E8*/ u8 unk1E8;
    /*0x1E9*/ u8 _1E9[0x578 - 0x1E9];
} lbl_803716B8_view_80014e50;

#define lbl_803716B8 (*(lbl_803716B8_view_80014e50*)&lbl_803716B8)
typedef CompressedFileEntry* characterFiles_view_80014e50;

#define characterFiles (*(characterFiles_view_80014e50*)&characterFiles)
void* fn_8002204C(int index, s32 dest);

#undef lbl_803716B8
#undef characterFiles
#undef hugeAnimStruct
typedef struct {
    /*0x0000*/ u8 _0000[0x2D3C];
    /*0x2D3C*/ s32 batterModelDest;
    /*0x2D40*/ u8 _2D40[0x2D44 - 0x2D40];
    /*0x2D44*/ u16 batterModelIndex;
    /*0x2D46*/ u8 batterModelLoadState;
    /*0x2D47*/ u8 _2D47[0x3154 - 0x2D47];
} hugeAnimStruct_view_80014f40;

#define hugeAnimStruct (*(hugeAnimStruct_view_80014f40*)&hugeAnimStruct)
typedef CompressedFileEntry* characterFiles_view_80014f40;

#undef hugeAnimStruct
extern LineUpInfo lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
extern s16 handPoseFileByCharacter[];
typedef u8 lbl_803C6CF8_view_8001594c[0x708];

#define lbl_803C6CF8 (*(lbl_803C6CF8_view_8001594c*)&lbl_803C6CF8)
extern u8 handPoseRangePending;
extern u8 handPoseGroupWanted[8];
extern u8 firstHandPoseIndex;
extern u8 handPoseLoadCount;
extern u8 handPoseSearchDone;
extern u8 handPoseReadStarted;
extern s32 practiceLoadIndex;
extern s32 freeHandPoseBlock;
int loadLineupFieldingBanks(int team);
int loadLineupEndOfGameBanks(int team);
BOOL requestCharacterModel(int team, int player, int mode, int objIndex, int variant, CHAR_ID charId);
void loadHandPoseEventSetFile(int value, void *entry);
BOOL loadHandItems(void *object);
void bindMorphFile(void *file, void *effect);
static inline u8 loadPracticeEffect(u8 *obj, u8 typeId, u8 idxByte)
{
    s32 n = freeHandPoseBlock;
    s16 file;
    u8 ret;

    (handPoseBlocks + n * 0x64)[0x5D] = 0;
    file = handPoseFileByCharacter[typeId];
    if (file == -1 || *(u32 *)(*(u8 **)(obj + 0x08) + 0x10) == 0) {
        *(u8 **)(obj + 0x2C) = NULL;
        ret = TRUE;
    } else {
        if (handPoseReadStarted == 0) {
            loadHandPoseEventSetFile(file, *(void **)(handPoseBlocks + n * 0x64));
            handPoseReadStarted = 1;
        }
        if ((s8)lbl_803C6CF8[0x715] == 1) {
            u8 *entry = handPoseBlocks + n * 0x64;

            entry[0x60] = typeId;
            entry[0x61] = idxByte;
            *(u32 *)(entry + 4) = *(u32 *)entry;
            bindMorphFile(*(void **)(*(u8 **)(obj + 0x08) + 0x10), entry + 4);
            *(u8 **)(obj + 0x2C) = entry;
            handPoseReadStarted = 0;
            ret = TRUE;
        } else {
            ret = FALSE;
        }
    }
    return ret;
}
static inline u8 stepPracticeArms(void)
{
    u8 ret;

    if ((u8)loadHandItems(hugeAnimStruct.objectPtrs[practiceLoadIndex])) {
        practiceLoadIndex = practiceLoadIndex + 1;
    }
    if ((u32)practiceLoadIndex == 9) {
        practiceLoadIndex = 0;
        ret = TRUE;
    } else {
        ret = FALSE;
    }
    return ret;
}

#undef lbl_803C6CF8
extern void *_OSAllocFromHeap(s32 alignment, s32 size);
/* Node of the challenge map drawing script (the object currentDrawingItem points at). */
typedef struct ChallengeMapNode {
    /* 0x00 */ u8 _00[0x0C];
    /* 0x0C */ DrawingSceneStruct *child;
    /* 0x10 */ u8 _10[0x14 - 0x10];
    /* 0x14 */ u8 step;
    /* 0x15 */ u8 _15;
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 _17;
    /* 0x18 */ u8 _18;
} ChallengeMapNode;
/* This unit's view of hugeAnimStruct (0x3154 bytes). */
typedef struct {
    /* 0x0000 */ u8 _0000[0x2C84];
    /* 0x2C84 */ u32 *offsetTable;
    /* 0x2C88 */ u8 _2C88[0x2D77 - 0x2C88];
    /* 0x2D77 */ u8 _2D77;
    /* 0x2D78 */ u8 _2D78[0x2D7A - 0x2D78];
    /* 0x2D7A */ u8 _2D7A;
    /* 0x2D7B */ u8 _2D7B;
    /* 0x2D7C */ u8 _2D7C;
    /* 0x2D7D */ u8 _2D7D[0x307B - 0x2D7D];
    /* 0x307B */ u8 _307B;
    /* 0x307C */ u8 _307C;
    /* 0x307D */ u8 _307D;
    /* 0x307E */ u8 _307E[0x3082 - 0x307E];
    /* 0x3082 */ u8 _3082;
    /* 0x3083 */ u8 _3083[0x3086 - 0x3083];
    /* 0x3086 */ u8 _3086;
    /* 0x3087 */ u8 _3087;
} hugeAnimStruct_view_8001a6b0;

#define hugeAnimStruct (*(hugeAnimStruct_view_8001a6b0*)&hugeAnimStruct)
typedef Vec sceneLights_view_8001a6b0;

#define sceneLights (*(sceneLights_view_8001a6b0*)&sceneLights)
static inline void enableStadiumShadows(void) {
    Vec dir;
    f32 len;
    s32 i;
    u32 base;

    dir.x = -sceneLights.x;
    dir.y = -sceneLights.y;
    dir.z = -sceneLights.z;
    len = dolsqrtf2((dir.x * dir.x) + (dir.y * dir.y) + (dir.z * dir.z));
    hugeAnimStruct._3087 = 1;
    dir.x /= len;
    dir.y /= len;
    dir.z /= len;
    setShadowMapSuppressed(0);
    hugeAnimStruct._3086 = 1;
    DrawShadows(1);
    setShadowLightDir(0, dir);
    setShadowCallback(shadowMapBeginCallback);
    setShadowModelCallback(drawActorShadow);
    base = (u32)hugeAnimStruct.offsetTable;
    for (i = 0; i < 80; i++) {
        hugeAnimStruct.offsetTable[i] = base + ((u32*)base)[i];
    }
}

#undef sceneLights
#undef hugeAnimStruct
typedef u8 hugeAnimStruct_view_8001b2d0[0x3154];
typedef struct CollisionObject {
    /*0x000*/ u8 _000[0x34];
    /*0x034*/ Vec offset;
    /*0x040*/ u8 _040[0x162 - 0x40];
    /*0x162*/ u16 bones[1];
    /*0x164*/ u8 _164[0x255 - 0x164];
    /*0x255*/ s8 slot;
} CollisionObject;
typedef u8 hugeAnimStruct_view_8001b728[0x3154];

#define hugeAnimStruct (*(hugeAnimStruct_view_8001b728*)&hugeAnimStruct)
extern void ACTTransformByBoneMtx(void* actor, u16 bone, Vec* vec);

#undef hugeAnimStruct
#define NO_BONE 0xFFFF
/* An entry of the hugeAnimStruct object table at +0x2C50. */
typedef struct AnimObject {
    /* 0x000 */ u8 _000[0x34];
    /* 0x034 */ Vec pos;
    /* 0x040 */ u8 _040[0x162 - 0x40];
    /* 0x162 */ u16 partBones[(0x254 - 0x162) / 2];
    /* 0x254 */ s8 animIdx;
    /* 0x255 */ s8 actorIdx;
} AnimObject;
/* This unit's view of hugeAnimStruct (0x3154 bytes). */


static inline int getPartBone(AnimObject* obj, int part) {
    if (obj != NULL) {
        return obj->partBones[part];
    }
    return NO_BONE;
}

#undef NO_BONE
typedef struct {
    /*0x00*/ u8 _00[0x20];
    /*0x20*/ ANIMBank* animBank;
} FielderActorData;
typedef struct {
    /*0x0000*/ u8 _0000[0x2C54];
    /*0x2C54*/ FielderActorData* fielderActorData;
    /*0x2C58*/ u8 _2C58[0x2CE8 - 0x2C58];
    /*0x2CE8*/ ANIMBank* fielderAnimBank;
    /*0x2CEC*/ u8 _2CEC[0x3154 - 0x2CEC];
} hugeAnimStruct_view_8001c588;

#define hugeAnimStruct (*(hugeAnimStruct_view_8001c588*)&hugeAnimStruct)
typedef CompressedFileEntry* characterFiles_view_8001c588;

#undef hugeAnimStruct
typedef u32 characterFiles_view_8001c67c;

#define characterFiles (*(characterFiles_view_8001c67c*)&characterFiles)

#undef characterFiles
#undef hugeAnimStruct
typedef struct {
    /*0x00*/ u8 _00[0x1C];
    /*0x1C*/ ANIMBank* animBank;
} AnimObjectView;
typedef struct {
    /*0x0000*/ u8 _0000[0x2C50];
    /*0x2C50*/ AnimObjectView* objects;
    /*0x2C54*/ u8 _2C54[0x2CE4 - 0x2C54];
    /*0x2CE4*/ ANIMBank* characterAnimBank;
} hugeAnimStruct_view_8001c920;

#define hugeAnimStruct (*(hugeAnimStruct_view_8001c920*)&hugeAnimStruct)
typedef CompressedFileEntry* characterFiles_view_8001c920;

#define characterFiles (*(characterFiles_view_8001c920*)&characterFiles)
typedef u8 highLevelSimulationFlag_view_8001c920[2];

#undef characterFiles
#undef hugeAnimStruct
typedef struct {
    /* 0x00 */ u8 data[0xA];
} LightInput;
/* Per-stadium light settings; the mini-game variants follow the six stadiums. */
typedef struct {
    /* 0x00 */ LightInput lights[4];
    /* 0x28 */ u8 _28[4];
} StadiumLightInput_8001cbd4; // size: 0x2C
typedef struct {
    /* 0x00 */ Vec dir;
    /* 0x0C */ u8 _0C[4];
} LightState; // size: 0x10
typedef StadiumLightInput_8001cbd4 inputParams_view_8001cbd4[];

#define inputParams (*(inputParams_view_8001cbd4*)&inputParams)
typedef LightState sceneLights_view_8001cbd4[4];

#define sceneLights (*(sceneLights_view_8001cbd4*)&sceneLights)
static inline void setLightDirection(LightState* light) {
    Vec dir;

    dir.x = light->dir.x;
    dir.y = light->dir.y;
    dir.z = light->dir.z;
    PSVECNormalize(&dir, &dir);
    setShadowLightDir(0, dir);
}
static inline void loadStadiumLights(u8 stadium) {
    int i;

    for (i = 0; i < 4; i++) {
        unpackLightParams(&inputParams[stadium].lights[i], &sceneLights[i]);
    }
}

#undef inputParams
#undef sceneLights
typedef struct {
    /*0x0000*/ u8 _00[0x6C];
    /*0x006C*/ void* propEntries;
    /*0x0070*/ u8 _70[0xAC - 0x70];
    /*0x00AC*/ void* lights[4];
    /*0x00BC*/ u8 _BC[0x3085 - 0xBC];
    /*0x3085*/ u8 _3085;
    /*0x3086*/ u8 _3086[0x3154 - 0x3086];
} hugeAnimStruct_view_8001ce74;

#define hugeAnimStruct (*(hugeAnimStruct_view_8001ce74*)&hugeAnimStruct)
static inline void applyStadiumLightParams(void) {
    StadiumLightParams* params;
    s32 stadium;
    s32 i;
    Vec dir;

    hugeAnimStruct._3085 = 4;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        stadium = g_d_GameSettings.StadiumID + 7;
    } else {
        stadium = g_d_GameSettings.StadiumID;
    }
    params = &inputParams[(u8)stadium];
    g_d_GameSettings._54 = stadium;

    for (i = 0; i < 4; i++) {
        unpackLightParams(&params->lights[i], &sceneLights.lights[i]);
    }

    dir.x = sceneLights.lights[0].pos.x;
    dir.y = sceneLights.lights[0].pos.y;
    dir.z = sceneLights.lights[0].pos.z;
    PSVECNormalize(&dir, &dir);
    setShadowLightDir(0, dir);
    LITClearAmbientOverride();

    if (inputParams[g_d_GameSettings._54].ambient.a != 0) {
        adjustLightingParams(1, inputParams[g_d_GameSettings._54].ambient);
    }
}
static inline void initStadiumLights(StadiumLightInput* light) {
    s32 i;
    GXColor color;

    for (i = 0; i < 4; i++) {
        LITAlloc(&hugeAnimStruct.lights[i]);
        LITInitAttn(hugeAnimStruct.lights[i], 1.0f, 0.0f, 0.0f, 1.0f,
                    0.0f, 0.0f);
        LITInitPos(hugeAnimStruct.lights[i], light[i].pos.x, light[i].pos.y, light[i].pos.z);
        color = light[i].color;
        LITInitColor(hugeAnimStruct.lights[i], &color);
    }
}
static inline void setupStadiumLighting(void) {
    StadiumLightInput* light = sceneLights.lights;
    s32 i;
    GXColor color;

    applyStadiumLightParams();
    for (i = 0; i < 4; i++) {
        LITAlloc(&hugeAnimStruct.lights[i]);
        LITInitAttn(hugeAnimStruct.lights[i], 1.0f, 0.0f, 0.0f, 1.0f,
                    0.0f, 0.0f);
        LITInitPos(hugeAnimStruct.lights[i], light[i].pos.x, light[i].pos.y, light[i].pos.z);
        color = light[i].color;
        LITInitColor(hugeAnimStruct.lights[i], &color);
    }
}
extern void initMatchModelsTask(void);
extern void initMinigameModelsTask(void);

#undef hugeAnimStruct
typedef struct {
    u8 _00[0x68];
    u8* models;
} hugeAnimStruct_view_8001d0d0;
typedef struct {
    u8 _00[0x68];
    u8* models;
} hugeAnimStruct_view_8001d110;
typedef struct {
    u8 _00[0x64];
    u8* balls;
} hugeAnimStruct_view_8001d148;

#define NO_BONE 0xFFFF
typedef struct HandModelEntry {
    /* 0x00 */ u8 _00[0x34];
    /* 0x34 */ Actor* actor;
    /* 0x38 */ u8 _38[0x90 - 0x38];
} HandModelEntry;
typedef struct HandOwner {
    /* 0x00 */ u8 _00[0x60];
    /* 0x60 */ u8 evenSlotModel;
    /* 0x61 */ u8 _61[0xC4 - 0x61];
    /* 0xC4 */ u8 oddSlotModel;
} HandOwner;
/* An entry of the hugeAnimStruct object table at +0x2C50. */
typedef struct HandObject {
    /* 0x000 */ Actor* actors[1];
    /* 0x004 */ u8 _004[0x30 - 0x04];
    /* 0x030 */ HandOwner* owner;
    /* 0x034 */ u8 _034[0x162 - 0x34];
    /* 0x162 */ u16 partBones[(0x252 - 0x162) / 2];
    /* 0x252 */ E(s8, CHAR_ID) charId;
} HandObject;
extern u8 handAttachBoneIDs[8];
typedef s16 handItemFileBase_view_8001d180[NUM_CHOOSABLE_CHARACTERS];

#define handItemFileBase (*(handItemFileBase_view_8001d180*)&handItemFileBase)
static inline s32 getHandBone(s32 playerIdx, s32 slot) {
    HandObject* obj = ((HandObject*)hugeAnimStruct.objects[playerIdx]);
    if (obj != NULL) {
        return obj->partBones[handAttachBoneIDs[slot]];
    }
    return NO_BONE;
}
// Gives `bone` the display object of the last bone of `src` that has one.
static inline void copyLastDispObj(sBone* bone, Actor* src) {
    s32 n = src->totalBones;
    sBone** p = src->boneArray + n;

    do {
        sBone* b = *--p;
        n--;
        if (b->dispObj != NULL) {
            bone->dispObj = b->dispObj;
            return;
        }
    } while (n != 0);
}

static inline void linkHandAttachBone(s32 index, s32 which) {
    ModelLoadObject* obj;
    s16 handIndex;
    s32 boneCount;
    Actor* parts;
    sBone* node;
    u32 actorAddr;
    Actor* act;
    s32 bone;
    s32 actorIndex;
    sBone* candidate;

    obj = hugeAnimStruct.objectPtrs[index];
    if (obj != NULL) {
        bone = obj->partBones[handAttachBoneIDs[which]];
    } else {
        bone = NO_BONE;
    }
    if (bone != NO_BONE) {
        handIndex = handItemFileBase[obj->charId];
        actorAddr = (u32)obj;
        actorIndex = 0;
        do {
            act = *(Actor**)actorAddr;
            if (handIndex >= 0 && obj->owner != NULL) {
                node = act->boneArray[bone];
                parts = hugeAnimStruct.modelEntries[obj->owner->blocks[which].slot].actor;
                if (parts != NULL) {
                    boneCount = parts->totalBones;
                    do {
                        candidate = parts->boneArray[boneCount - 1];
                        boneCount--;
                        if (candidate->dispObj != NULL) {
                            node->dispObj = candidate->dispObj;
                            break;
                        }
                    } while (boneCount != 0);
                }
                return;
            }
            actorAddr -= sizeof(Actor*);
        } while (actorIndex-- != 0);
    }
}

#undef NO_BONE
#undef handItemFileBase
extern u8 drawBufferIndex;
extern void (*stadiumDrawHooks[2])(Mtx view, int flag, u32 pass);
typedef struct StadiumResetView {
    /*0x0000*/ u8 _0000[0x0004];
    /*0x0004*/ s32 _0004;
    /*0x0008*/ s32 _0008;
    /*0x000C*/ s32 _000C[0x15];
    /*0x0060*/ s32 _0060[5];
    /*0x0074*/ u8 _0074[0x0C04 - 0x0074];
    /*0x0C04*/ u8 pool[STADIUM_POOL_COUNT][STADIUM_POOL_OBJECT_SIZE];
    /*0x2C50*/ void* objects[STADIUM_POOL_COUNT];
    /*0x2C84*/ s32 _2C84[(0x2D68 - 0x2C84) / 4];
    /*0x2D68*/ u8 _2D68[0x2D6A - 0x2D68];
    /*0x2D6A*/ s8 _2D6A[0x2D90 - 0x2D6A];
    /*0x2D90*/ s32 _2D90[4];
    /*0x2DA0*/ u8 _2DA0[0x307A - 0x2DA0];
    /*0x307A*/ u8 _307A;
    /*0x307B*/ u8 _307B[0x307C - 0x307B];
    /*0x307C*/ u8 _307C;
    /*0x307D*/ u8 _307D;
    /*0x307E*/ u8 _307E;
    /*0x307F*/ u8 _307F[0x3085 - 0x307F];
    /*0x3085*/ u8 _3085;
    /*0x3086*/ u8 _3086;
    /*0x3087*/ u8 _3087;
    /*0x3088*/ u8 _3088[0x308C - 0x3088];
    /*0x308C*/ s32 _308C;
} StadiumResetView;
typedef StadiumResetView hugeAnimStruct_view_8001f228;

#define hugeAnimStruct (*(hugeAnimStruct_view_8001f228*)&hugeAnimStruct)
void DrawShadows(u8 enable);

#undef hugeAnimStruct
/* One animation-driven object in hugeAnimStruct's object pool. */
typedef struct AnimObject_8001f4c0 {
    /* 0x000 */ u8 _000[0x34];
    /* 0x034 */ f32 _34[6];
    /* 0x04C */ f32 _4C;
    /* 0x050 */ u8 _050[0x5C - 0x50];
    /* 0x05C */ u32 _5C;
    /* 0x060 */ s16 _60;
    /* 0x062 */ s16 animId;
    /* 0x064 */ s16 _64;
    /* 0x066 */ u8 _066[0x6A - 0x66];
    /* 0x06A */ s16 _6A;
    /* 0x06C */ u8 _06C[0x70 - 0x6C];
    /* 0x070 */ s16 _70;
    /* 0x072 */ u8 _072[0x25C - 0x72];
    /* 0x25C */ u8 _25C;
    /* 0x25D */ u8 _25D;
    /* 0x25E */ u8 _25E;
    /* 0x25F */ u8 _25F[0x268 - 0x25F];
    /* 0x268 */ u8 _268;
    /* 0x269 */ u8 _269[0x273 - 0x269];
    /* 0x273 */ u8 _273;
    /* 0x274 */ u8 _274;
    /* 0x275 */ u8 _275[0x278 - 0x275];
    /* 0x278 */ u8 _278;
    /* 0x279 */ u8 _279[0x27C - 0x279];
} AnimObject_8001f4c0; // size 0x27C
/* One entry of the hugeAnimStruct ball model table at +0x2D90. */
typedef struct BallModel {
    /* 0x00 */ u8 _00[4];
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec rot;
    /* 0x1C */ u8 _1C[0x26 - 0x1C];
    /* 0x26 */ E(u8, BOOL) visible;
    /* 0x27 */ u8 _27;
} BallModel; // size 0x28
/* This unit's view of hugeAnimStruct (0x3154 bytes). */
typedef struct {
    /* 0x0000 */ u8 _0000[0xC04];
    /* 0x0C04 */ AnimObject_8001f4c0 pool[HUGE_ANIM_OBJECT_COUNT];
    /* 0x2C50 */ AnimObject_8001f4c0* objects[HUGE_ANIM_OBJECT_COUNT];
    /* 0x2C84 */ u8 _2C84[0x2D90 - 0x2C84];
    /* 0x2D90 */ BallModel* ballModels;
    /* 0x2D94 */ u8 _2D94[0x3078 - 0x2D94];
    /* 0x3078 */ u16 _3078;
} hugeAnimStruct_view_8001f4c0;
typedef struct {
    void* data;
    void* geo;
    void* tex;
} PMModelSource;
typedef struct {
    u8 _0000[0x68];
    ActorObjectTable* modelTable;
    u8 _006C[0xAC - 0x6C];
    void* _AC[4];
    u8 _00BC[0x2D94 - 0xBC];
    PMEffect* effects;
    u8 _2D98[0x2D9C - 0x2D98];
    u32* archive;
    PMModelSource sources[27];
    u8 _2EE4[0x3078 - 0x2EE4];
    u16 effectCount;
    u8 _307A[4];
    u8 _307E;
} PMHugeAnimStruct;
typedef PMHugeAnimStruct hugeAnimStruct_view_8001f5e8;
/* Small accessors over the animation/model state block, addressed by raw offset. */
extern u32 drawingActorObject;
BOOL stepCharacterModelLoad(u8* state, s32 slot, E(u8, CHAR_ID) charId, u8 team, u8 player, u8 mode, u8 objIndex, u8 variant);
static inline void clearObjectField5C(s8 index) {
    u8* obj;

    if (index < 0 || index >= 13) {
        return;
    }
    obj = (u8*)hugeAnimStruct.objects[index];
    if (obj == NULL) {
        return;
    }
    *(u32*)(obj + 0x5C) = 0;
}
typedef struct ModelStateObject {
    /* 0x00 */ u8 _00[0x62];
    /* 0x62 */ s16 frame;
    /* 0x64 */ u8 _64[0x252 - 0x64];
    /* 0x252 */ E(s8, CHAR_ID) charId;
    /* 0x253 */ u8 _253[0x255 - 0x253];
    /* 0x255 */ s8 slot;
} ModelStateObject;
extern void updateBowserJrHandParts(void* obj, void* entry);
extern void updateSpecialBatAttach(void* obj, void* entry);
extern void updateBooFade(void* obj, void* entry);
typedef struct ModelOffsetObject {
    /* 0x000 */ u8 _000[0x34];
    /* 0x034 */ Vec pos;
    /* 0x040 */ u8 _040[0x162 - 0x40];
    /* 0x162 */ u16 partBones[5];
    /* 0x16C */ u8 _16C[0x255 - 0x16C];
    /* 0x255 */ s8 slot;
    /* 0x256 */ u8 _256[0x268 - 0x256];
    /* 0x268 */ u8 offsetApplied;
} ModelOffsetObject;
static inline s32 getOffsetBone(ModelOffsetObject* obj, int part) {
    if (obj != NULL) {
        return obj->partBones[part];
    }
    return 0xFFFF;
}

static inline Vec setActorBoneRange(u16 slot, u16 start, u16 end) {
    Vec offset;
    ActorObjectTable* table = hugeAnimStruct.actorTables[0];
    Actor* actor = table->entries[slot].actor;

    maybeTransformVectorByAnimationMatrix(actor, actor->unk80, &offset);
    table->entries[slot].unk64 = start;
    table->entries[slot].unk66 = end;
    return offset;
}

extern BOOL loadMinigameAnimBanks(void* record);
/* The per-slot arrays of hugeAnimStruct: the 0x27C-byte animation objects, the
 * pointer to each, and the byte flags from +0x2D6A. */
typedef struct hugeAnimStruct_view_8001a3fc {
    /* 0x0000 */ u8 _0000[0xC04];
    /* 0x0C04 */ union {
        u8 pool[STADIUM_POOL_COUNT][MODEL_RECORD_SIZE];
        ModelLoadObject actors[STADIUM_POOL_COUNT];
    };
    /* 0x2C50 */ void* objects[13];
    /* 0x2C84 */ u8 _2C84[0x2D6A - 0x2C84];
    /* 0x2D6A */ s8 flags[0x2D90 - 0x2D6A];
} hugeAnimStruct_view_8001a3fc;
extern void ACTShareBoneDisplayObject(Actor* actor, u16 bone, Actor* src, u16 srcBone);
extern void fn_800B2C08(Actor* actor, u16 value);
extern void fn_800B2B54(UnkB2B4C* obj, u16 index, u8 value);
extern void setDonkeyKongMirrorCallback(void* obj, void* entry);
extern void setMagikoopaMirrorCallback(void* obj, void* entry);
extern void hideBowserJrSpareHandPart(void* obj, void* entry);
extern void setParatroopaMirrorCallback(void* obj, void* entry);
extern void setParagoombaMirrorCallback(void* obj, void* entry);
extern void startActorFadeTask(void* obj, void* entry);
extern void setShyGuyMirrorBones(void* obj, void* entry);
extern void initSpecialHandBones(void* obj, void* entry);
extern void (*afterShadowMapCallback)(void);
extern void captureShadowTexture(void);
extern void characterModelLoadTask(void);
extern void* handPoseFiles;
extern void* handPoseMemory;
extern void allocMatchHandItems(BOOL allCharacters);
extern void* initHandItemActorBuffers(void);
extern void allocMatchAnimBanks(int mode);
static inline void clearBankFlags(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        HA_SLOTS.flags[0x2D7F - 0x2D6A + i] = -1;
    }
    HA_SLOTS.flags[0x2D89 - 0x2D6A] = -1;
    HA_SLOTS.flags[0x2D8A - 0x2D6A] = -1;
    HA_SLOTS.flags[0x2D8B - 0x2D6A] = -1;
    HA_SLOTS.flags[0x2D8C - 0x2D6A] = -1;
}
/* Largest (low 28 bits of the +4 word) of the file entries named by
 * handPoseFileByCharacter; negative ids are unused. */
static inline u32 maxListedFileSize(void) {
    s32 i;
    MatchFileDescriptor* files = handPoseFiles;
    s16* ids = handPoseFileByCharacter;
    u32 fileSize;
    u32 maxSize = 0;

    for (i = 0; i < CHAR_RECORD_COUNT; ids++, i++) {
        s32 id = *ids;
        if (id >= 0) {
            fileSize = files[id]._4 & 0x0FFFFFFF;
            if (maxSize < fileSize) {
                maxSize = fileSize;
            }
        }
    }
    return maxSize;
}
extern u8 lbl_80366158[];
extern void applyOrClearCharacterAnimation(s32 index, int a, u8 b, u8 c, s16 d, u8 e, s32 f);
extern void runAnimEffect(void* obj, s16 anim, int collision, f32 time);
void applyCharacterAnimation(s32 index, int a, u8 b, u8 c, s16 d, u8 e, s32 f);
/* For the object in slot 0x2D88: starts the ARAM transfer of its record's
 * animation bank into the first free bank slot, then on later calls polls
 * for the transfer and returns TRUE once the bank is in place. */
static inline BOOL loadRecordAnimBank(void) {
    u8* obj = (u8*)hugeAnimStruct.objects[(s8)*HA(0x2D88)];
    u8* rec = HA((s8)obj[0x255] * MODEL_RECORD_SIZE) + MODEL_RECORD_BASE;

    if (*HA(0x2D8D) == 0) {
        s32 k;

        for (k = 0; k < 9; k++) {
            if ((s8)*HA(0x2D7F + k) < 0) {
                break;
            }
        }
        *HA(0x2D7F + k) = rec[0x252];
        if (*HA(0x2D7C) == 0) {
            *(u32*)(rec + 0x18) = ((u32*)HA(0x2CC0))[k];
            ARAMTransfer((u8*)characterFiles + ((s8)rec[0x252] * 0x13 + 4) * 16, *(s32*)(rec + 0x18), 0, 0);
        } else {
            *(u32*)(rec + 0x24) = ((u32*)HA(0x2CC0))[k];
            ARAMTransfer((u8*)characterFiles + ((s8)rec[0x252] * 0x13 + 0x11) * 16, *(s32*)(rec + 0x24), 0, 0);
        }
        *HA(0x2D8D) = 1;
    } else if ((s8)((u8*)&lbl_803C6CF8)[0x715] == 1) {
        if (*HA(0x2D7C) == 0) {
            ANIMGet(*(void**)(rec + 0x18));
        } else {
            ANIMGet(*(void**)(rec + 0x24));
        }
        return TRUE;
    }
    return FALSE;
}
extern void initBallModels(void);
extern void* characterHandFiles;
extern void* handItemMemory;
/* One 16-byte entry of the file table at characterHandFiles; the low 28 bits of
 * `size` are the file size. */
typedef struct FileTableEntry {
    u32 _00;
    u32 size;
    u32 _08;
    u32 _0C;
} FileTableEntry;
/* Largest of the six consecutive file entries starting at `idx`. */
static inline u32 maxFileSizeOfSix(u32 maxSize, s32 idx) {
    s32 k;

    for (k = 0; k < HAND_FILES_PER_CHARACTER; k++) {
        u32 v = ((FileTableEntry*)characterHandFiles)[idx + k].size & 0x0FFFFFFF;
        if (maxSize < v) {
            maxSize = v;
        }
    }
    return maxSize;
}
extern u8 ballModelFileSets[];
extern void fn_80021BBC(int charId, int dest);
static inline int loadSlotAnimBank(int slot) {
    u8* rec = HA_SLOTS.pool[slot];

    if (*HA(0x2D8D) == 0) {
        *HA(0x2D8D) = 1;
        HA_SLOTS.flags[0x2D7F - 0x2D6A + slot] = rec[0x252];
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            *(u32*)(rec + 0x24) = HA_U32(0x2CAC);
            fn_80021BBC(((ModelLoadObject*)rec)->charId, *(s32*)(rec + 0x24));
        } else if (slot >= 9) {
            *(u32*)(rec + 0x24) = HA_U32(0x2CAC);
            ARAMTransfer((u8*)characterFiles + ((s8)rec[0x252] * 0x13 + 0x10) * 16, *(s32*)(rec + 0x24), 0, 0);
        } else {
            *(u32*)(rec + 0x24) = ((u32*)HA(0x2CFC))[slot * 5];
            fn_80021BBC(((ModelLoadObject*)rec)->charId, *(s32*)(rec + 0x24));
        }
    } else if ((s8)((u8*)&lbl_803C6CF8)[0x715] == 1) {
        ANIMGet(*(void**)(rec + 0x24));
        return 1;
    }
    return 0;
}
static inline int loadExtraSlotAnimBank(int slot) {
    u8* rec = HA_SLOTS.pool[slot];

    if (*HA(0x2D8D) == 0) {
        *HA(0x2D8D) = 1;
        HA_SLOTS.flags[0x2D7F - 0x2D6A + slot] = rec[0x252];
        *(u32*)(rec + 0x24) = HA_U32(0x2CBC);
        ARAMTransfer((u8*)characterFiles + ((s8)rec[0x252] * 0x13 + 0x11) * 16, *(s32*)(rec + 0x24), 0, 0);
    } else if ((s8)((u8*)&lbl_803C6CF8)[0x715] == 1) {
        ANIMGet(*(void**)(rec + 0x24));
        return 1;
    }
    return 0;
}
typedef struct ModelAnimObject {
    /* 0x00 */ UnkB2B4C* actor;
    /* 0x04 */ u8 _04[0x10 - 0x04];
    /* 0x10 */ ANIMBank* banks[6];
    /* 0x28 */ u8 _28[0x2C - 0x28];
    /* 0x2C */ u8* effectA;
    /* 0x30 */ u8* effectB;
    /* 0x34 */ u8 _34[0x4C - 0x34];
    /* 0x4C */ f32 frameScale;
    /* 0x50 */ u8 _50[0x72 - 0x50];
    /* 0x72 */ u8 attachPoint[1];
    /* 0x73 */ u8 _73[0x162 - 0x73];
    /* 0x162 */ u16 partBones[5];
    /* 0x16C */ u8 _16C[0x255 - 0x16C];
    /* 0x255 */ s8 slot;
    /* 0x256 */ u8 _256[0x268 - 0x256];
    /* 0x268 */ u8 mode;
    /* 0x269 */ u8 _269[0x26C - 0x269];
    /* 0x26C */ u8 flag26C;
} ModelAnimObject;
static inline s32 getAnimBone(ModelAnimObject* obj, int which) {
    if (obj != NULL) {
        return obj->partBones[which];
    }
    return 0xFFFF;
}
BOOL selectHandItems(void* objPtr, s32 kind, s32 seq);
/* The slot's buffer for one animation file: five words per model slot from hugeAnimStruct+0x2CEC. */
extern BOOL loadCharacterHandItemSets(void* record);
extern u8 handPoseSearchDone;
extern f32 shadowFadeHeight;
extern u8 toyFieldShadowAlpha;
extern u8 toyFieldShadowGrey;
extern u8 getShadowGreyLevel(void);
void initCharacterActorEntry(ActorObjectEntry* entry, u16 buffer, u16 slot, ActorLayout* layout, void* anim, int arg5);
static inline void swapMirrorPair(MirrorBoneOwner* owner, u16 first, u16 second) {
    u16 b;
    u16 a;

    a = owner->slot[first];
    b = owner->slot[second];
    if (a != SHORT_TABLE_END && b != SHORT_TABLE_END) {
        owner->order[a] = b;
        owner->order[b] = a;
    }
}
static inline void swapMirrorPairs(MirrorBoneOwner* owner, u16 (*pairs)[2]) {
    for (; (*pairs)[0] != SHORT_TABLE_END; pairs++) {
        swapMirrorPair(owner, (*pairs)[0], (*pairs)[1]);
    }
}
static inline void swapMirrorPairsNonEmpty(MirrorBoneOwner* owner, u16 (*pairs)[2]) {
    s32 i;
    u16(*p)[2];

    p = pairs;
    i = 0;
    do {
        swapMirrorPair(owner, (*p)[0], (*p)[1]);
        p++;
    } while (pairs[++i][0] != SHORT_TABLE_END);
}
void advanceCharacterAnimations(u32* changedMask);
extern int fn_80024C6C(void* obj, int which);
extern void ACTGetBoneMtx(Actor* actor, u16 bone, Mtx out);
extern void GXSetCurrentGXThread(void);
extern void setParticleViewMtx(MtxPtr camera);
static inline void copyBankDesc(ModelSlotBlock* dst, ModelSlotBlock* src) {
    dst->loaded = src->loaded;
    dst->slot = src->slot;
    dst->effect.header = src->effect.header;
    dst->effect.tracks = src->effect.tracks;
    dst->effect.categories = src->effect.categories;
    dst->effect.file = src->effect.file;
    dst->effect.cur = src->effect.cur;
    memcpy(&dst->effect.ctl, &src->effect.ctl, sizeof(dst->effect.ctl));
    memcpy(dst->effect.seqTables, src->effect.seqTables, sizeof(dst->effect.seqTables));
}

static inline void saveBankDesc(ModelSlotBlock* bankCopy, ModelSlotBlock* src) {
    copyBankDesc(&bankCopy[src->slot % 6], src);
}

extern u8 handItemSetStep;
extern u32 handItemSetTexPalette;
static inline u8 finishHandItemLoad(u32 tex) {
    ModelSlotBlock* block;
    s32 i;
    void* layout;
    void* geo;
    Actor** partSlot;
    u8 ret;

    if (lbl_803716B8[0x1E8] == 0) {
        block = (ModelSlotBlock*)handItemLoadBlock;
        handItemReadStarted = 0;
        for (i = 0; i < 4; i++) {
            if (block->loaded[i] != NULL) {
                block->loaded[i] = (void*)((u8*)block->loaded + (u32)block->loaded[i]);
            }
        }
        partSlot = &hugeAnimStruct.modelEntries[block->slot].actor;
        layout = block->loaded[handItemPartOrder[0]];
        geo = block->loaded[handItemPartOrder[1]];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        UpdateTexturePalettePointers(geo, (void*)tex);
        initHandItemActorEntry(hugeAnimStruct.modelEntries, block->slot, block->slot, layout);
        if (block->loaded[2] != NULL) {
            relocateMorphFile(block->loaded[handItemPartOrder[2]]);
            bindMorphTracksToActor(block->loaded[handItemPartOrder[2]], partSlot);
        }
        block->_04 = block->loaded[handItemPartOrder[3]];
        bindMorphFile(block->loaded[handItemPartOrder[2]], &block->_04);
        handItemLoadBlock = NULL;
        ret = TRUE;
    } else {
        ret = FALSE;
    }
    return ret;
}

static inline u8 loadAlternatingHandItems(ModelOwner* owner) {
    u8 isFlagClear;
    s32 kind;
    ModelSlotBlock* target;
    u32 tex;

    tex = handItemSetTexPalette;
    isFlagClear = (owner->flag == 0);
    if (handItemReadStarted == 0 && (s8)((u8*)&lbl_803C6CF8)[0x715] == 1) {
        kind = 1 - isFlagClear;
        if (isFlagClear != owner->flag) {
            kind = 3 - isFlagClear;
        }
        if (isFlagClear != 0) {
            target = &owner->blocks[0];
        } else {
            target = &owner->blocks[1];
        }
        handItemLoadBlock = (u8*)target;
        handItemReadStarted = 1;
        loadCharacterHandItem(owner->charId, kind, ((ModelSlotBlock*)handItemLoadBlock)->loaded);
    }
    return finishHandItemLoad(tex);
}

static inline u8 loadSecondHandItem(ModelOwner* owner, s32 itemKind) {
    ModelSlotBlock* target;
    u32 tex;

    tex = handItemSetTexPalette;
    if (handItemReadStarted == 0 && (s8)((u8*)&lbl_803C6CF8)[0x715] == 1) {
        target = &owner->blocks[1];
        handItemLoadBlock = (u8*)target;
        handItemReadStarted = 1;
        loadCharacterHandItem(owner->charId, itemKind, ((ModelSlotBlock*)handItemLoadBlock)->loaded);
    }
    return finishHandItemLoad(tex);
}

static inline u8 loadFirstHandItem(ModelOwner* owner, s32 itemKind) {
    ModelSlotBlock* target;
    u32 tex;

    tex = handItemSetTexPalette;
    if (handItemReadStarted == 0 && (s8)((u8*)&lbl_803C6CF8)[0x715] == 1) {
        target = &owner->blocks[0];
        handItemLoadBlock = (u8*)target;
        handItemReadStarted = 1;
        loadCharacterHandItem(owner->charId, itemKind, target->loaded);
    }
    return finishHandItemLoad(tex);
}

extern void setupCharacterModel(u8* record, s32 slot, s32 mode, void (*callback)(u8*));
extern void characterDrawCallback(u8* obj);
void applyCharacterAnimation(s32 index, int a, u8 b, u8 c, s16 d, u8 e, s32 f);
void fn_800B2D5C(void* ptr);
typedef struct MtxCopy {
    Mtx m;
} MtxCopy;
static inline void applyActorControls(ActorObjectTable* table) {
    ActorObjectEntry* entry;
    s32 i;
    u8* obj;

    for (i = 0; i < table->count; i++) {
        obj = (u8*)hugeAnimStruct.objects[i];
        if (obj == NULL) {
            continue;
        }
        entry = &hugeAnimStruct.actorTables[0]->entries[(s8)obj[0x255]];
        if (entry->actor == NULL) {
            continue;
        }
        if (entry->applyControl != 0) {
            fn_800B2D5C(entry->actor);
        }
    }
}

/* Forward declarations: functions are defined below in address order. */
void updateSpecialCharacterParts(void);
u32 getDrawingActorObject(void);
void clearAllActorTevCallbacks(void);
void clearActorTevCallback(s8 index);
void setActorTevCallback(s8 index, u32 value);
void applyYScale14Over15(void* a, void* b);
void billboardModelBone(StadiumModel* a, Mtx m, u16 index);
void makeBillboardMtx(Mtx a, Mtx m, Mtx out);
f32 (*makeBillboardRotation(Mtx a, Mtx out))[4];
void releaseFielderObjects(void);
void releaseRunnerObjects(void);
void releaseObjectParts(int index);
void releaseAnimObject(int index);
BOOL selectHandItems(void* objPtr, s32 kind, s32 seq);
void setupHandItemModel(ModelSlotBlock* block, void* texPalette, u8* partIndex);
BOOL LoadModel(void* objPtr);
BOOL loadCharacterHandItemSets(void* objPtr);
BOOL loadHandItems(void* actorPtr);
void allocHandItemSets(s32 count);
void allocMatchHandItems(BOOL allCharacters);
void bindObjectHandPose(int index, void* file, void* data);
int loadLineupEndOfGameBanks(int team);
BOOL preloadBatterAnimBank(int index);
BOOL preloadBatterModel(int index);
BOOL preloadBatterSecondaryModel(int index);
int loadRunnerActor(int team, int idx, int slot);
int loadLineupFieldingBanks(int team);
BOOL practice_loadAllGraphics(int team);
int loadSingleCharacter(int charId, int slot, int handedness, int lineupIndex);
int loadMinigameCharacter(int charId, int slot);
BOOL loadMinigameAnimBanks(void* record);
BOOL loadAllMinigameAnimBanks(void);
BOOL requestCharacterModel(int team, int player, int mode, int objIndex, int variant, CHAR_ID charId);
BOOL loadRunnerAnimBank(int slot);
BOOL stepCharacterModelLoad(u8* state, s32 slot, E(u8, CHAR_ID) charId, u8 team, u8 player, u8 mode, u8 objIndex, u8 variant);
void characterModelLoadTask(void);
void setupCharacterModel(u8* rec, s32 slot, s32 mode, void (*callback)(u8*));
void setupToyFieldSecondaryModel(u8* obj);
void fn_80017DBC(ModelOffsetObject* obj, int slot);
void setupAnimationModelMemory(void);
void allocMatchModelMemory(int mode);
void loadBallModelsTask(void);
void freeAnimBankMemory(void);
void allocToyFieldAnimBanks(void);
void freeMinigameAnimBanks(void);
void allocMinigameAnimBanks(void);
void allocMatchAnimBanks(int mode);
void initMatchModelsTask(void);
void startMatchModelInit(void);
void initMinigameModelsTask(void);
void startMinigameModelInit(void);
void initMatchModelMemory(int mode);
void lineupModelLoadTask(void);
void startLineupModelLoad(void);
void drawActorShadow(StadiumModel* model, Mtx camera);
void drawShadowMap(void);
void clearExtraShadowCallback(void);
void setExtraShadowCallback(void (*func)(void));
void restoreAnimationStructures(void);
void copyAnimationStructures(void);
void setCharacterMirrored(int index, int attach);
s32 countHalfUnitStepsToGround(int index, int mode);
void applyRootBoneOffset(int index, BOOL apply);
void setCharacterRootMotion(int index, BOOL alt);
BOOL getAnimationCollisionOffset(int animIdx, int node, Vec* out);
BOOL getAnimRelatedCoordinates(int objIndex, int part, VecXYZ* out);
void QueueCharacterAnimation(int objIndex, int animId, int a2, int a3, int a4, int a5, int a6);
void AnimateCharacter(int objIndex, int animId, int a2, int a3, int a4, int a5, int a6, int a7);
void applyOrClearCharacterAnimation(s32 index, int anim, u8 boneParam, u8 mode, s16 frame, u8 attach, s32 speedDivisor);
void applyCharacterAnimation(s32 index, int anim, u8 boneParam, u8 mode, s16 frame, u8 attach, s32 speedDivisor);
void advanceCharacterAnimations(u32* changedMask);
void resetCharacterAnimStates(void);
BOOL loadFielderActors(int charID);
int loadAndAnimateCharacter(int charSlot, int objSlot);
BOOL loadCharacterAnimation(int charID);
void setLightsForStadium(u8 stadium);
void setCustomLights(u8 (*lights)[10], int count);
void initStadiumLighting(void);
void initLightsFromStadiumParams(void);
void setupStadiumAndPropLights(void);
void setCharacterCastsShadow(int index, int enable);
void applyUniformScaleToObject(f32 scale, int model);
void applyNonUniformScaleToObject(f32 x, f32 y, f32 z, int model);
void baseballCTRLSetScale(f32 x, f32 y, f32 z, int model);
void setHandModelAttached(s32 playerIdx, s32 slot, BOOL attach);
void updateModelAnimations(void);
void updateCharacterActors(ActorObjectTable* table);
void renderActorInView(Actor* actor, int group, MtxPtr camera, u8 numLights, ...);
void drawActorEntryInView(ActorObjectEntry* entry, int group, MtxPtr camera);
void drawCharacterActors(ActorObjectTable* table, int group, MtxPtr camera);
void setStadiumDrawHook(void (*func)(Mtx view, int flag, u32 pass));
void clearStadiumDrawHooks(void);
void drawActorsOffCenter(void);
void drawScene3D(void);
void applyCharacterActorControls(void);
void resetGameStadiumStateOnExit(void);
void resetAnimObjects(void);
void initToyFieldProps(void);
void initBallModels(void);
void initMirrorBoneMap(MirrorBoneOwner* owner);
void characterDrawCallback(u8* obj);

/* Runs the entry's callback, then draws its actor with the stored light arguments.
 * drawActorShadow is defined before drawActorEntryInView but has this body inlined, so it lives here. */
static inline void drawActorEntry(ActorObjectEntry* entry, int group, MtxPtr camera) {
    Actor* actor = entry->actor;
    u32* args = entry->drawArgs;

    if (entry->callback != NULL) {
        entry->callback(entry);
    }
    switch (entry->drawArgCount) {
    case 0:
        renderActorInView(actor, group, camera, 0);
        break;
    case 1:
        renderActorInView(actor, group, camera, 1, args[0]);
        break;
    case 2:
        renderActorInView(actor, group, camera, 2, args[0], args[1]);
        break;
    case 3:
        renderActorInView(actor, group, camera, 3, args[0], args[1], args[2]);
        break;
    case 4:
        renderActorInView(actor, group, camera, 4, args[0], args[1], args[2], args[3]);
        break;
    case 5:
        renderActorInView(actor, group, camera, 5, args[0], args[1], args[2], args[3], args[4]);
        break;
    case 6:
        renderActorInView(actor, group, camera, 6, args[0], args[1], args[2], args[3], args[4], args[5]);
        break;
    case 7:
        renderActorInView(actor, group, camera, 7, args[0], args[1], args[2], args[3], args[4], args[5], args[6]);
        break;
    case 8:
        renderActorInView(actor, group, camera, 8, args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7]);
        break;
    }
}

/* convertTextureHeader stores each index one record after its image header. */
typedef struct FontTextureFile {
    /* 0x00 */ u8 _00[sizeof(TextureRecord)];
    /* 0x20 */ TextureRecord entries[1];
} FontTextureFile;

static inline TextBank* fontTextureBank(FontTextureFile* file, int index) {
    return (TextBank*)((u8*)file + file->entries[index].index * sizeof(TextureRecord) + 4);
}

void initFontTextureBanks(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        screenTextArray.unk784[i] = screenTextArray.unk780 + ((u32*)screenTextArray.unk780)[i];
    }
    for (i = 0; i < 4; i++) {
        convertTextureHeader(screenTextArray.unk784[i]);
        screenTextArray.textBanks[8 + i] = fontTextureBank((FontTextureFile*)screenTextArray.unk784[i], 0);
    }
    convertTextureHeader(screenTextArray.unk794);
    for (i = 0; i < 9; i++) {
        screenTextArray.textBanks[12 + i] = fontTextureBank((FontTextureFile*)screenTextArray.unk794, i);
    }
    screenTextArray.texCoordScaleX = 1;
    screenTextArray.texCoordScaleY = 1;
}

void resetScreenTextBlocks(void) {
    s32 i;

    for (i = 0; i < 30; i++) {
        screenTextArray.blocks[i].state = 0;
        screenTextArray.channels[i].graphics = NULL;
    }
    screenTextArray.skipFlags = 0;
}

void relocateTextBank(TextBank* bank) {
    s32 count = bank->count;
    u32* p = (u32*)bank->strings;

    do {
        *p += (u32)bank;
        p++;
    } while (--count != 0);
}

ActorObjectEntry* getAnimObjectActor(ModelStateObject* obj) {
    return &hugeAnimStruct.actorTables[0]->entries[obj->slot];
}

ModelLoadObject* selectToyFieldActor(ModelLoadObject* obj, BOOL second) {
    ModelLoadObject* other;
    s32 idx;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
        return obj;
    }
    idx = obj->actorSlot % TOY_FIELD_PLAYER_COUNT;
    hugeAnimStruct.poolObjects[idx + TOY_FIELD_PLAYER_COUNT]._25D = 0;
    hugeAnimStruct.poolObjects[idx]._25D = 0;
    other = hugeAnimStruct.objectPtrs[idx] = &hugeAnimStruct.poolObjects[idx + (second != 0) * TOY_FIELD_PLAYER_COUNT];
    if (other->actorSlot != obj->actorSlot) {
        applyOrClearCharacterAnimation(idx, obj->animId, obj->_25F, obj->_262, 0, obj->_265, obj->_269);
        other->nextAnimId = obj->nextAnimId;
        other->_6C = obj->_6C;
        other->_25E = obj->_25E;
        other->_260 = obj->_260;
        other->_263 = obj->_263;
        other->_266 = obj->_266;
        other->_26A = obj->_26A;
        other->_26D = obj->_26D;
        other->queuedAnimId = obj->queuedAnimId;
        other->_6E = obj->_6E;
        other->_261 = obj->_261;
        other->_264 = obj->_264;
        other->_267 = obj->_267;
        other->_26B = obj->_26B;
        other->_26E = obj->_26E;
    }
    return other;
}

void attachPropToBone36(s32 index, s32 hand) {
    Actor* src;
    ActorObjectTable* ballTable;
    u8* obj;
    ActorObjectTable* table;
    ActorObjectEntry* entry;
    u16 bone;
    s32 i;

    if (index < 0 || index >= HUGE_ANIM_OBJECT_COUNT) {
        return;
    }
    if ((obj = hugeAnimStruct.objects[index]) == NULL || (table = hugeAnimStruct.actorTables[0]) == NULL ||
        (ballTable = hugeAnimStruct.actorTables[1]) == NULL) {
        return;
    }
    bone = *(u16*)(obj + 0x1AA);
    if (bone == 0xFFFF) {
        return;
    }
    if (hand < 0 || hand >= 5) {
        hand = 4;
    }
    entry = &table->entries[(s8)obj[0x255]];
    if (hand == 4) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
        return;
    }
    src = ballTable->entries[21 + hand].actor;
    for (i = 0; i < src->totalBones; i++) {
        if (src->boneArray[i]->dispObj != NULL) {
            ACTShareBoneDisplayObject(entry->actor, bone, src, i);
            return;
        }
    }
}

void updateSpecialCharacterParts(void) {
    s32 i;

    for (i = 0; i < 13; i++) {
        ModelStateObject* obj = hugeAnimStruct.objects[i];
        ActorObjectEntry* entry;

        if (obj == NULL) {
            continue;
        }
        entry = &hugeAnimStruct.actorTables[0]->entries[obj->slot];
        switch (obj->charId) {
        case CHAR_ID_BOWSERJR:
            updateBowserJrHandParts(obj, entry);
            break;
        case CHAR_ID_GOOMBA:
        case CHAR_ID_PARAGOOMBA:
            updateGoombaBatAttach((CharacterStateActor*)obj);
            break;
        case CHAR_ID_PETEY:
            entry->actor->unk99 = 1;
        case CHAR_ID_MONTY:
            updateSpecialBatAttach(obj, entry);
            break;
        case CHAR_ID_BOO:
        case CHAR_ID_KINGBOO:
            updateBooFade(obj, entry);
            break;
        case CHAR_ID_YOSHI:
        case CHAR_ID_WARIO:
        case CHAR_ID_KOOPA_GREEN:
        case CHAR_ID_NOKI_BLUE:
        case CHAR_ID_NOKI_RED:
        case CHAR_ID_NOKI_GREEN:
        case CHAR_ID_KOOPA_RED:
            entry->actor->unk99 = 1;
            break;
        case CHAR_ID_PARATROOPA_RED:
        case CHAR_ID_PARATROOPA_GREEN:
            if (obj->frame == 0x40) {
                entry->actor->unk99 = 0;
            } else {
                entry->actor->unk99 = 1;
            }
            break;
        }
    }
}

u32 getDrawingActorObject(void) {
    return drawingActorObject;
}

void clearAllActorTevCallbacks(void) {
    s32 i;

    for (i = 0; i < 13; i++) {
        clearObjectField5C(i);
    }
}

void clearActorTevCallback(s8 index) {
    clearObjectField5C(index);
}

void setActorTevCallback(s8 index, u32 value) {
    u8* obj;

    if (index < 0 || index >= 13) {
        return;
    }
    obj = (u8*)hugeAnimStruct.objects[index];
    if (obj == NULL) {
        return;
    }
    *(u32*)(obj + 0x5C) = value;
}

void applyYScale14Over15(void* a, void* b) {
    MtxCopy tmp = *(const MtxCopy*)yScale14Over15Mtx;

    PSMTXConcat(tmp.m, (f32(*)[4])a, (f32(*)[4])b);
}

void billboardModelBone(StadiumModel* a, Mtx m, u16 index) {
    Mtx local;
    MtxCopy tmp = *(const MtxCopy*)yScale15Over14Mtx;
    f32(*dst)[4];

    PSMTXConcat(tmp.m, m, local);
    local[0][3] = 0.0f;
    local[1][3] = 0.0f;
    local[2][3] = 0.0f;
    PSMTXInverse(local, local);
    dst = *(f32(**)[4])(*(u8**)(*(u8**)(*(u8**)a + 0x18) + index * 4) + 0xEC);
    local[0][3] = dst[0][3];
    local[1][3] = dst[1][3];
    local[2][3] = dst[2][3];
    PSMTXCopy(local, dst);
}

void makeBillboardMtx(Mtx a, Mtx m, Mtx out) {
    Mtx local;
    MtxCopy tmp = *(const MtxCopy*)yScale15Over14Mtx;

    PSMTXConcat(tmp.m, m, local);
    local[0][3] = 0.0f;
    local[1][3] = 0.0f;
    local[2][3] = 0.0f;
    PSMTXInverse(local, local);
    local[0][3] = a[0][3];
    local[1][3] = a[1][3];
    local[2][3] = a[2][3];
    PSMTXCopy(local, out);
}

f32 (*makeBillboardRotation(Mtx a, Mtx out))[4] {
    MtxCopy tmp = *(const MtxCopy*)yScale15Over14Mtx;

    PSMTXConcat(tmp.m, a, out);
    out[2][3] = out[1][3] = out[0][3] = 0.0f;
    PSMTXInverse(out, out);
    return out;
}

void releaseFielderObjects(void) {
    s32 idx;
    s32 i;
    s8* part;

    for (idx = 0; idx < 9; idx++) {
        if (HA_SLOTS.objects[idx] != NULL && *(u8**)((u8*)HA_SLOTS.objects[idx] + 0x2C) != NULL &&
            ((s8*)HA_SLOTS.objects[idx])[0x254] == idx) {
            part = *(s8**)((u8*)HA_SLOTS.objects[idx] + 0x2C);
            part[0x61] = -1;
            part[0x5C] = -2;
            *(u8**)((u8*)HA_SLOTS.objects[idx] + 0x2C) = NULL;
        }
        if (HA_SLOTS.objects[idx] != NULL && *(u8**)((u8*)HA_SLOTS.objects[idx] + 0x30) != NULL &&
            ((s8*)HA_SLOTS.objects[idx])[0x254] == idx) {
            part = *(s8**)((u8*)HA_SLOTS.objects[idx] + 0x30);
            part[0xD1] = part[0xD0];
            part[0xD0] = -1;
            part[0x5C] = -2;
            part[0xC0] = -2;
            *(u8**)((u8*)HA_SLOTS.objects[idx] + 0x30) = NULL;
        }
        ((u8*)HA_SLOTS.objects[idx])[0x25C] = 0;
        HA_SLOTS.objects[idx] = NULL;
        for (i = 0; i < 13; i++) {
            if (HA_SLOTS.flags[i] == idx) {
                HA_SLOTS.flags[i] = -1;
            }
        }
    }
}

void releaseRunnerObjects(void) {
    ModelSlotBlock* effect;
    ModelOwner* owner;
    int i;
    int j;
    int idx;

    for (i = 0; i < HUGE_ANIM_RUNNER_COUNT; i++) {
        idx = i + FIRST_RUNNER_SLOT;
        if (hugeAnimStruct.objectPtrs[idx] != NULL) {
            effect = hugeAnimStruct.objectPtrs[idx]->effect;
            if (effect != NULL && hugeAnimStruct.objectPtrs[idx]->objIndex == idx) {
                effect->objIndex = -1;
                effect->_5C = -2;
                hugeAnimStruct.objectPtrs[idx]->effect = NULL;
            }
        }
        if (hugeAnimStruct.objectPtrs[idx] != NULL) {
            owner = hugeAnimStruct.objectPtrs[idx]->owner;
            if (owner != NULL && hugeAnimStruct.objectPtrs[idx]->objIndex == idx) {
                owner->_D1 = owner->_D0;
                owner->_D0 = -1;
                owner->blocks[0]._5C = -2;
                owner->blocks[1]._5C = -2;
                hugeAnimStruct.objectPtrs[idx]->owner = NULL;
            }
        }
        if (hugeAnimStruct.objectPtrs[idx] != NULL) {
            hugeAnimStruct.objectPtrs[idx]->_25C = 0;
            hugeAnimStruct.objectPtrs[idx] = NULL;
        }
        for (j = 0; j < HUGE_ANIM_OBJECT_COUNT; j++) {
            if (hugeAnimStruct.slotOwner[j] == idx) {
                hugeAnimStruct.slotOwner[j] = -1;
            }
        }
    }
}

void releaseObjectParts(int index) {
    u8** slot = &((u8**)HA(0x2C50))[index];
    s8* part;
    s8* part2;

    if (*slot == NULL) {
        return;
    }
    part = *(s8**)(*slot + 0x2C);
    if (part != NULL) {
        part[0x61] = -1;
        part[0x5C] = -2;
        *(u8**)(*slot + 0x2C) = NULL;
    }
    part2 = *(s8**)(*slot + 0x30);
    if (part2 == NULL) {
        return;
    }
    part2[0xD1] = part2[0xD0];
    part2[0xD0] = -1;
    part2[0x5C] = -2;
    part2[0xC0] = -2;
    *(u8**)(*slot + 0x30) = NULL;
}

void releaseAnimObject(int index) {
    u8** slot = &((u8**)HA(0x2C50))[index];
    s8* part;
    s8* part2;
    s32 i;

    if (*slot != NULL) {
        part = *(s8**)(*slot + 0x2C);
        if (part != NULL) {
            part[0x61] = -1;
            part[0x5C] = -2;
            *(u8**)(*slot + 0x2C) = NULL;
        }
        part2 = *(s8**)(*slot + 0x30);
        if (part2 != NULL) {
            part2[0xD1] = part2[0xD0];
            part2[0xD0] = -1;
            part2[0x5C] = -2;
            part2[0xC0] = -2;
            *(u8**)(*slot + 0x30) = NULL;
        }
        (*slot)[0x25C] = 0;
    }
    *slot = NULL;
    for (i = 0; i < 13; i++) {
        if (HA_SLOTS.flags[i] == index) {
            HA_SLOTS.flags[i] = -1;
        }
    }
}

BOOL selectHandItems(void* objPtr, s32 kind, s32 seq) {
    ModelLoadObject* obj = objPtr;
    ModelSlotBlock bankCopy[6];
    u8 used[6] = {0, 0, 0, 0, 0, 0};
    int idx = obj->objIndex;
    s32 i;
    s32 first;
    s32 second;
    s32 spare;

    saveBankDesc(bankCopy, &hugeAnimStruct.recordObjects[idx * 3].blocks[0]);
    saveBankDesc(bankCopy, &hugeAnimStruct.recordObjects[idx * 3].blocks[1]);
    saveBankDesc(bankCopy, &hugeAnimStruct.recordObjects[idx * 3 + 1].blocks[0]);
    saveBankDesc(bankCopy, &hugeAnimStruct.recordObjects[idx * 3 + 1].blocks[1]);
    saveBankDesc(bankCopy, &hugeAnimStruct.recordObjects[idx * 3 + 2].blocks[0]);
    saveBankDesc(bankCopy, &hugeAnimStruct.recordObjects[idx * 3 + 2].blocks[1]);

    if ((u32)(kind - 2) > 2) {
        if (obj->battingStance != 0) {
            first = 2;
            second = 3;
        } else {
            first = 4;
            second = 5;
        }
    } else if (obj->fieldingArm != 0) {
        first = 4;
        second = 1;
    } else {
        first = 0;
        second = 3;
    }

    copyBankDesc(&obj->owner->blocks[0], &bankCopy[first]);
    copyBankDesc(&obj->owner->blocks[1], &bankCopy[second]);
    used[first] = 1;
    used[second] = 1;

    spare = 0;
    for (i = 0; i < 6; i++) {
        if (used[i] == 0) {
            switch (spare) {
            case 0:
                copyBankDesc(&hugeAnimStruct.recordObjects[idx * 3 + 1].blocks[0], &bankCopy[i]);
                break;
            case 1:
                copyBankDesc(&hugeAnimStruct.recordObjects[idx * 3 + 1].blocks[1], &bankCopy[i]);
                break;
            case 2:
                copyBankDesc(&hugeAnimStruct.recordObjects[idx * 3 + 2].blocks[0], &bankCopy[i]);
                break;
            case 3:
                copyBankDesc(&hugeAnimStruct.recordObjects[idx * 3 + 2].blocks[1], &bankCopy[i]);
                break;
            }
            spare++;
        }
    }

    linkHandAttachBone(obj->objIndex, 0);
    linkHandAttachBone(obj->objIndex, 1);

    selectMorphTrack(&obj->owner->blocks[0].effect, kind, seq);
    selectMorphTrack(&obj->owner->blocks[1].effect, kind, seq);
    return TRUE;
}

void setupHandItemModel(ModelSlotBlock* block, void* texPalette, u8* partIndex) {
    void* layout;
    void* geo;
    u8* partSlot;

    partSlot = (u8*)hugeAnimStruct.modelEntries + block->slot * 0x90 + 0x34;
    layout = block->loaded[partIndex[0]];
    geo = block->loaded[partIndex[1]];

    LoadActorLayout(layout);
    convertGeometryAndSknHeader(geo, NULL);
    haveActLayoutPointToGeoHeader(layout, geo);
    UpdateTexturePalettePointers(geo, texPalette);
    initHandItemActorEntry(hugeAnimStruct.modelEntries, block->slot, block->slot, layout);

    if (block->loaded[2] != NULL) {
        relocateMorphFile(block->loaded[partIndex[2]]);
        bindMorphTracksToActor(block->loaded[partIndex[2]], partSlot);
    }

    block->_04 = block->loaded[partIndex[3]];
    bindMorphFile(block->loaded[partIndex[2]], &block->_04);
}

#define handItemPartOrder (*(handItemPartOrder_view_800127f8*)&handItemPartOrder)
#define lbl_803716B8 (*(lbl_803716B8_view_800127f8*)&lbl_803716B8)
#define NO_BONE          0xFFFF

static inline void linkHandItemNode(s32 playerIdx) {
    s32 count;
    HandObject* obj;
    s16 handIndex;
    u32 actorAddr;
    s32 slot;
    s32 i;
    s32 boneID;
    Actor* actor;
    sBone* bone;
    Actor* src;

    obj = hugeAnimStruct.objects[playerIdx];
    slot = loadModelHandSlot;
    boneID = obj != NULL ? obj->partBones[handAttachBoneIDs[slot]] : NO_BONE;
    if (boneID == NO_BONE) {
        return;
    }

    handIndex = handItemFileBase[obj->charId];
    actorAddr = (u32)obj->actors;
    i = 0;
    do {
        actor = *(Actor**)actorAddr;
        if (handIndex >= 0 && obj->owner != NULL) {
            bone = actor->boneArray[boneID];
            if (slot & 1) {
                src = hugeAnimStruct.modelEntries[obj->owner->oddSlotModel].actor;
            } else {
                src = hugeAnimStruct.modelEntries[obj->owner->evenSlotModel].actor;
            }
            if (src == NULL) {
                return;
            }
            count = src->totalBones;
            do {
                sBone* candidate = src->boneArray[count - 1];

                count--;
                if (candidate->dispObj != NULL) {
                    bone->dispObj = candidate->dispObj;
                    return;
                }
            } while (count != 0);
            return;
        }
        actorAddr -= sizeof(Actor*);
    } while (i-- != 0);
}

/* Scale a colour channel by a fade factor. */
static u8 fadeColorChannel(f32 fade, u8 value) {
    return fade * (f32)value;
}

BOOL LoadModel(void* objPtr) {
    void* texPalette;
    ModelObject* obj = objPtr;
    ModelSlotBlock* block;
    void* partSlot;
    void* geo;
    void* layout;
    u8* partIndex;
    s32 i;

    if (obj == NULL) {
        OSPanic("model.c", 0x22E6, " Character Data None \n");
        return FALSE;
    }
    if (obj->owner == NULL) {
        OSPanic("model.c", 0x22EA, " Character Parts Data None \n");
        return FALSE;
    }

    if (loadModelStarted == 0 && (s8)lbl_803C6CF8.cancel.bytes[1] == 1) {
        ModelOwner* owner = obj->owner;

        if (owner->flag != 0) {
            block = &owner->blocks[1];
            loadModelBlock = block;
            loadCharacterHandItem(obj->owner->charId, 5, block->loaded);
            loadModelHandSlot = 1;
        } else {
            block = &owner->blocks[0];
            loadModelBlock = block;
            loadCharacterHandItem(obj->owner->charId, 0, block->loaded);
            loadModelHandSlot = 0;
        }
        loadModelStarted = 1;
    }

    if (lbl_803716B8.unk1E8 == 0) {
        block = loadModelBlock;
        texPalette = obj->owner->texPalette;
        for (i = 0; i < 4; i++) {
            if (block->loaded[i] != NULL) {
                block->loaded[i] = (void*)((u8*)block->loaded + (u32)block->loaded[i]);
            }
        }
        partSlot = &hugeAnimStruct.modelEntries[block->slot].actor;
        layout = block->loaded[handItemPartOrder[0]];
        geo = block->loaded[handItemPartOrder[1]];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        UpdateTexturePalettePointers(geo, texPalette);
        initHandItemActorEntry(hugeAnimStruct.modelEntries, block->slot, block->slot, layout);
        if (block->loaded[2] != NULL) {
            partIndex = handItemPartOrder;
            relocateMorphFile(block->loaded[partIndex[2]]);
            bindMorphTracksToActor(block->loaded[partIndex[2]], partSlot);
        }
        block->_04 = block->loaded[handItemPartOrder[3]];
        bindMorphFile(block->loaded[handItemPartOrder[2]], &block->_04);

        linkHandItemNode(obj->slot);

        loadModelStarted = 0;
        loadModelBlock = NULL;
        return TRUE;
    }
    return FALSE;
}

#undef handItemPartOrder
#undef lbl_803716B8
#undef NO_BONE

BOOL loadCharacterHandItemSets(void* objPtr) {
    ModelLoadObject* obj = objPtr;
    s32 charId = obj->charId;
    s32 slot = obj->objIndex;
    u8 phase = handItemSetStep;
    ModelOwner* owner;
    u32 tex;
    s32 groupIndex;

    if (phase < 3) {
        owner = (ModelOwner*)(HA(slot * 0x27C) + 0x140);
    } else if (phase < 6) {
        owner = (ModelOwner*)(HA((slot * 3 + 1) * 0xD4) + 0x140);
    } else if (phase < 9) {
        owner = (ModelOwner*)(HA((slot * 3 + 2) * 0xD4) + 0x140);
    }

    switch (phase) {
    case 0:
    case 3:
    case 6:
        tex = (u32)*(void**)obj->modelData;
        owner->texPalette = (void*)tex;
        handItemSetTexPalette = tex;
        owner->charId = charId;
        if (handItemSetStep == 0) {
            owner->_D1 = owner->_D0;
            owner->_D0 = obj->objIndex;
        } else {
            owner->_D1 = 9;
            owner->_D0 = 9;
        }
        owner->flag = obj->fieldingArm;
        owner->_CE = obj->battingStance;
        owner->_CC = 1;
        groupIndex = slot * 3;
        groupIndex = handItemSetStep / 3 + groupIndex;
        handItemSetStep++;
        owner->blocks[0].slot = groupIndex * 2;
        owner->blocks[1].slot = groupIndex * 2 + 1;
        break;
    case 1:
    case 2:
        if (loadAlternatingHandItems(owner)) {
            owner->flag = !owner->flag;
            handItemSetStep++;
        }
        break;
    case 4:
        if (loadSecondHandItem(owner, 1)) {
            handItemSetStep = 5;
        }
        break;
    case 5:
        if (loadFirstHandItem(owner, 0)) {
            handItemSetStep = 6;
        }
        break;
    case 7:
        if (loadSecondHandItem(owner, 5)) {
            handItemSetStep = 8;
        }
        break;
    case 8:
        if (loadFirstHandItem(owner, 4)) {
            obj->owner = (ModelOwner*)(HA(slot * 0x27C) + 0x140);
            handItemSetStep = 0;
            handItemSetTexPalette = 0;
            return TRUE;
        }
        break;
    default:
        break;
    }
    return FALSE;
}

#define NO_BONE 0xFFFF

static inline u8 loadEvenHandItem(s32 lowPart, u8 selSet) {
    s32 kind;
    u32 tex;
    u8 match;
    ModelOwner* sub;

    tex = handItemTexPalette;
    sub = (ModelOwner*)handItemLoadOwner;
    match = (u8)(lowPart == selSet);
    if (handItemReadStarted == 0 && ((s8*)&lbl_803C6CF8)[0x715] == 1) {
        if (lowPart && sub->flag != 1) {
            kind = 2;
        } else if ((int)match != 0) {
            kind = 4;
        } else {
            kind = 0;
        }
        handItemLoadBlock = (u8*)sub;
        handItemReadStarted = 1;
        loadCharacterHandItem(sub->charId, kind, sub->blocks[0].loaded);
    }
    return finishHandItemLoad(tex);
}

static inline u8 loadOddHandItem(s32 lowPart, u8 selSet) {
    s32 kind;
    u32 tex;
    u8 match;
    ModelOwner* sub;

    tex = handItemTexPalette;
    sub = (ModelOwner*)handItemLoadOwner;
    match = (u8)(lowPart == selSet);
    if (handItemReadStarted == 0 && ((s8*)&lbl_803C6CF8)[0x715] == 1) {
        if (lowPart && sub->flag != 0) {
            kind = 3;
        } else if ((int)match != 0) {
            kind = 5;
        } else {
            kind = 1;
        }
        handItemLoadBlock = (u8*)&sub->blocks[1];
        handItemReadStarted = 1;
        loadCharacterHandItem(sub->charId, kind, ((ModelSlotBlock*)handItemLoadBlock)->loaded);
    }
    return finishHandItemLoad(tex);
}

BOOL loadHandItems(void* actorPtr) {
    ModelLoadObject* actor = actorPtr;
    s32 charSlot = actor->charId;
    s32 part = actor->objIndex;
    u8 selSet;
    s32 sel;
    ModelOwner* rec;
    u8 i;
    u8 k;
    void* palette;
    u8 ready;

    if (handItemLoadActive == 0) {
        handItemLoadActive = 1;
        palette = *(void**)actor->modelData;
        handItemTexPalette = (u32)palette;

        for (i = 0; i < RECORD_COUNT; i++) {
            if (hugeAnimStruct.recordObjects[i].charId != charSlot) {
                continue;
            }
            if (hugeAnimStruct.recordObjects[i].flag != actor->fieldingArm) {
                continue;
            }
            if (hugeAnimStruct.recordObjects[i]._CE != actor->battingStance) {
                continue;
            }
            if (hugeAnimStruct.recordObjects[i]._D0 != -1) {
                continue;
            }
            if (hugeAnimStruct.recordObjects[i].texPalette != (void*)handItemTexPalette) {
                continue;
            }
            if (!((actor->objIndex < 9 && hugeAnimStruct.recordObjects[i]._D1 < 9) ||
                  (actor->objIndex >= 9 && hugeAnimStruct.recordObjects[i]._D1 >= 9))) {
                continue;
            }
            hugeAnimStruct.recordObjects[i]._D0 = part;
            actor->owner = &hugeAnimStruct.recordObjects[i];
            actor->owner->_CC = TRUE;
            linkHandAttachBone(actor->objIndex, 0);
            linkHandAttachBone(actor->objIndex, 1);
            evenHandItemLoaded = 0;
            oddHandItemLoaded = 0;
            handItemLoadActive = 0;
            handItemTexPalette = 0;
            return TRUE;
        }
        if (oddHandItemLoaded == 0 && evenHandItemLoaded == 0) {
            for (i = 0; i < RECORD_COUNT; i++) {
                if (hugeAnimStruct.recordObjects[i]._D0 == actor->objIndex &&
                    hugeAnimStruct.recordObjects[i]._D0 < 9) {
                    hugeAnimStruct.recordObjects[i]._D0 = -1;
                    break;
                }
            }
            for (i = 0; i < RECORD_COUNT; i++) {
                if (hugeAnimStruct.recordObjects[i]._D0 == -1) {
                    handItemLoadOwner = (u8*)&hugeAnimStruct.recordObjects[i];
                    FIELD_U32(handItemLoadOwner, 0xC8) = (u32)palette;
                    hugeAnimStruct.recordObjects[i].charId = charSlot;
                    hugeAnimStruct.recordObjects[i]._D1 = hugeAnimStruct.recordObjects[i]._D0;
                    hugeAnimStruct.recordObjects[i]._D0 = part;
                    hugeAnimStruct.recordObjects[i].flag = actor->fieldingArm;
                    hugeAnimStruct.recordObjects[i]._CE = actor->battingStance;
                    break;
                }
            }
            if (i == RECORD_COUNT) {
                for (i = 0; i < RECORD_COUNT; i++) {
                    rec = &hugeAnimStruct.recordObjects[i];
                    handItemLoadOwner = (u8*)rec;
                    for (k = 0; k < RECORD_COUNT; k++) {
                        if (hugeAnimStruct.objectPtrs[k] != NULL &&
                            ((ModelOwner*)handItemLoadOwner)->charId == hugeAnimStruct.objectPtrs[k]->charId) {
                            break;
                        }
                    }
                    if (k == RECORD_COUNT) {
                        FIELD_U32(handItemLoadOwner, 0xC8) = handItemTexPalette;
                        hugeAnimStruct.recordObjects[i].charId = charSlot;
                        hugeAnimStruct.recordObjects[i]._D1 = hugeAnimStruct.recordObjects[i]._D0;
                        hugeAnimStruct.recordObjects[i]._D0 = part;
                        hugeAnimStruct.recordObjects[i].flag = actor->fieldingArm;
                        hugeAnimStruct.recordObjects[i]._CE = actor->battingStance;
                        break;
                    }
                }
            }
        }
        FIELD_U8(handItemLoadOwner, 0xC1) = 0;
        FIELD_U8(handItemLoadOwner, 0x5D) = 0;
    }

    if (handItemLoadActive != 0) {
        if (part < 9) {
            sel = actor->fieldingArm;
        } else {
            sel = actor->battingStance;
        }
        selSet = sel != 0;

        for (;;) {
            if (oddHandItemLoaded == 0) {
                ready = loadOddHandItem(part < 9, selSet);
                if (!ready) {
                    break;
                }
                oddHandItemLoaded = 1;
            } else {
                if (evenHandItemLoaded == 0) {
                    ready = loadEvenHandItem(part < 9, selSet);
                    if (ready) {
                        evenHandItemLoaded = 1;
                    }
                }
                break;
            }
        }

        if (oddHandItemLoaded && evenHandItemLoaded) {
            actor->owner = (ModelOwner*)handItemLoadOwner;
            linkHandAttachBone(actor->objIndex, 0);
            linkHandAttachBone(actor->objIndex, 1);
            actor->owner->_CC = TRUE;
            handItemLoadOwner = NULL;
            handItemLoadActive = 0;
            evenHandItemLoaded = 0;
            oddHandItemLoaded = 0;
            handItemTexPalette = 0;
            return TRUE;
        }
    }
    return FALSE;
}

#undef NO_BONE

void allocHandItemSets(s32 count) {
    s32 maxSize = 0;
    s32 size;
    s32 i;
    s32 group;
    s32 k;

    /* This path packs six files per enabled character in table order. */
    for (i = 0, group = 0; i < CHAR_RECORD_COUNT; i++) {
        if (handItemFileBase[i] >= 0) {
            for (k = 0; k < HAND_FILES_PER_CHARACTER; k++) {
                size = ((FileTableEntry*)characterHandFiles)[group * HAND_FILES_PER_CHARACTER + k].size & 0x0FFFFFFF;
                if (maxSize < size) {
                    maxSize = size;
                }
            }
            group++;
        }
    }
    maxSize = (maxSize + 31) & ~31;
    handItemMemory = _OSAllocFromHeap(32, count * (maxSize * 6));
    for (i = 0; i < count * 3; i++) {
        hugeAnimStruct.recordObjects[i].blocks[0].loaded = (void**)((u8*)handItemMemory + maxSize * (i * 2));
        hugeAnimStruct.recordObjects[i].blocks[1].loaded = (void**)((u8*)handItemMemory + maxSize * (i * 2 + 1));
    }
    for (i = 0; i < count * 3; i++) {
        hugeAnimStruct.recordObjects[i]._D0 = -1;
        hugeAnimStruct.recordObjects[i]._D1 = -1;
        hugeAnimStruct.recordObjects[i].charId = CHAR_ID_NONE;
        hugeAnimStruct.recordObjects[i]._CE = 0xFF;
        hugeAnimStruct.recordObjects[i].flag = 0xFF;
        hugeAnimStruct.recordObjects[i].texPalette = NULL;
        hugeAnimStruct.recordObjects[i]._CC = 0;
        hugeAnimStruct.recordObjects[i].blocks[0].slot = i * 2;
        hugeAnimStruct.recordObjects[i].blocks[1].slot = i * 2 + 1;
    }
}

void allocMatchHandItems(BOOL allCharacters) {
    u32 size;
    s16 idx;
    u32 t;
    u32 maxSize = 0;
    s32 p;
    u32 i;

    if (!allCharacters) {
        for (t = 0; t < TEAMS_PER_GAME; t++) {
            for (p = 0; p < PLAYERS_PER_TEAM; p++) {
                idx = handItemFileBase[inMemRoster[t][p].stats.CharID];
                if (idx >= 0) {
                    maxSize = maxFileSizeOfSix(maxSize, idx);
                }
            }
        }
    } else {
        for (i = 0; i < CHAR_RECORD_COUNT; i++) {
            idx = handItemFileBase[i];
            if (idx >= 0) {
                maxSize = maxFileSizeOfSix(maxSize, idx);
            }
        }
    }
    size = (maxSize + 31) & ~31;
    handItemMemory = _OSAllocFromHeap(32, size * (HUGE_ANIM_OBJECT_COUNT * 2));
    for (i = 0; i < HUGE_ANIM_OBJECT_COUNT; i++) {
        hugeAnimStruct.recordObjects[i].blocks[0].loaded = (void**)((u8*)handItemMemory + size * (i * 2));
        hugeAnimStruct.recordObjects[i].blocks[1].loaded = (void**)((u8*)handItemMemory + size * (i * 2 + 1));
    }
    for (i = 0; i < HUGE_ANIM_OBJECT_COUNT; i++) {
        hugeAnimStruct.recordObjects[i].charId = CHAR_ID_NONE;
        hugeAnimStruct.recordObjects[i]._D1 = -1;
        hugeAnimStruct.recordObjects[i]._D0 = -1;
        hugeAnimStruct.recordObjects[i].flag = 0xFF;
        hugeAnimStruct.recordObjects[i]._CE = 0xFF;
        hugeAnimStruct.recordObjects[i].texPalette = NULL;
        hugeAnimStruct.recordObjects[i]._CC = 0;
        hugeAnimStruct.recordObjects[i].blocks[0].slot = i * 2;
        hugeAnimStruct.recordObjects[i].blocks[1].slot = i * 2 + 1;
    }
}

void bindObjectHandPose(int index, void* file, void* data) {
    ModelLoadObject* obj;
    ModelSlotBlock* effect;

    if (index < 0 || index >= HUGE_ANIM_OBJECT_COUNT || (obj = hugeAnimStruct.objectPtrs[index]) == NULL) {
        return;
    }
    effect = &((ModelSlotBlock*)handPoseBlocks)[index];
    obj->effect = effect;
    effect->slot = obj->charId;
    effect->objIndex = obj->objIndex;
    effect->_04 = data;
    effect->file = file;
    bindMorphFile(file, &effect->_04);
}

int loadLineupEndOfGameBanks(int team) {
    s32 i;
    s32 j;

    if (*HA(0x2D8E) == 0) {
        *HA(0x2D8E) = 1;
        *(s8*)HA(0x2D88) = -1;
        for (j = 0; j < 9; j++) {
            *(s8*)HA(0x2D7F + j) = -1;
        }
    }

    if (*HA(0x2D8E) == 1) {
        for (i = 0; i <= 8; i++) {
            for (j = 0; j < 9; j++) {
                if ((s8)((u8*)HA_SLOTS.objects[i])[0x252] == (s8)*HA(0x2D7F + j)) {
                    *(u32*)(((u8*)HA_SLOTS.objects[i]) + 0x24) = *(u32*)(HA(j * 4) + 0x2CC0);
                    break;
                }
            }
            if (j >= 9) {
                *HA(0x2D8D) = 0;
                *HA(0x2D8E) = 2;
                *HA(0x2D88) = i;
                break;
            }
        }
        if (i > 8) {
            return TRUE;
        }
    }

    if (*HA(0x2D8E) == 2) {
        if (loadRecordAnimBank()) {
            *HA(0x2D8E) = 1;
        }
    }
    return FALSE;
}

#define characterFiles (*(characterFiles_view_80014d4c*)&characterFiles)
#define hugeAnimStruct (*(hugeAnimStruct_view_80014d4c*)&hugeAnimStruct)

BOOL preloadBatterAnimBank(int index) {
    if (index < 0) {
        return TRUE;
    }
    if (hugeAnimStruct.modelIndex == index) {
        return TRUE;
    }
    if (hugeAnimStruct.modelLoadState <= 1) {
        int file;

        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            file = index * 0x13 + 10;
        } else {
            file = index * 0x13 + 2;
        }
        if (lbl_803C6CF8.cancel.bytes[1] != 1) {
            hugeAnimStruct.modelLoadState = 1;
            return FALSE;
        }
        ARAMTransfer(&characterFiles[file], hugeAnimStruct.modelDest, 0, 0);
        hugeAnimStruct.modelLoadState = 2;
    } else if (lbl_803C6CF8.cancel.bytes[1] == 1) {
        hugeAnimStruct.modelIndex = index;
        hugeAnimStruct.modelLoadState = 0;
        return TRUE;
    }
    return FALSE;
}

#undef characterFiles
#undef hugeAnimStruct
#define lbl_803716B8 (*(lbl_803716B8_view_80014e50*)&lbl_803716B8)
#define characterFiles (*(characterFiles_view_80014e50*)&characterFiles)
#define hugeAnimStruct (*(hugeAnimStruct_view_80014e50*)&hugeAnimStruct)

BOOL preloadBatterModel(int index) {
    if (index < 0) {
        return TRUE;
    }
    if (hugeAnimStruct.fileLoadState <= 1) {
        int file = index * 0x13;

        if (lbl_803C6CF8.cancel.bytes[1] != 1) {
            hugeAnimStruct.fileLoadState = 1;
            return FALSE;
        }
        if (fn_8002204C(index, hugeAnimStruct.fileDest) == NULL) {
            ARAMTransfer(&characterFiles[file], hugeAnimStruct.fileDest, 0, 0);
        }
        hugeAnimStruct.fileLoadState = 2;
    } else if (lbl_803716B8.unk1E8 == 0 && lbl_803C6CF8.cancel.bytes[1] == 1) {
        hugeAnimStruct.fileIndex = index;
        hugeAnimStruct.fileLoadState = 0;
        return TRUE;
    }
    return FALSE;
}

#undef lbl_803716B8
#undef characterFiles
#undef hugeAnimStruct
#define characterFiles (*(characterFiles_view_80014f40*)&characterFiles)
#define hugeAnimStruct (*(hugeAnimStruct_view_80014f40*)&hugeAnimStruct)

BOOL preloadBatterSecondaryModel(int index) {
    if (index < 0) {
        return TRUE;
    }
    if (hugeAnimStruct.batterModelLoadState <= 1) {
        int file = index * 0x13 + 1;

        if (lbl_803C6CF8.cancel.bytes[1] != 1) {
            hugeAnimStruct.batterModelLoadState = 1;
            return FALSE;
        }
        ARAMTransfer(&characterFiles[file], hugeAnimStruct.batterModelDest, 0, 0);
        hugeAnimStruct.batterModelLoadState = 2;
    } else if (lbl_803C6CF8.cancel.bytes[1] == 1) {
        hugeAnimStruct.batterModelIndex = index;
        hugeAnimStruct.batterModelLoadState = 0;
        return TRUE;
    }
    return FALSE;
}

#undef characterFiles
#undef hugeAnimStruct

static inline u8 findOrLoadPracticeEffect(ModelLoadObject* obj, u8 typeId, u8 slot) {
    u8 found;
    int i;

    if (handPoseSearchDone == 0) {
        for (i = 0; ((ModelSlotBlock*)handPoseBlocks)[i].objIndex != -2; i++) {
            if (typeId == (s8)((ModelSlotBlock*)handPoseBlocks)[i].slot && ((ModelSlotBlock*)handPoseBlocks)[i].objIndex == -1) {
                ModelSlotBlock* entry = &((ModelSlotBlock*)handPoseBlocks)[i];
                obj->effect = entry;
                found = TRUE;
                entry->slot = typeId;
                entry->objIndex = slot;
                entry->file = ((void**)obj->modelData)[4];
                return found;
            }
        }
        handPoseSearchDone = 1;
        for (i = 0; ((ModelSlotBlock*)handPoseBlocks)[i].objIndex != -2; i++) {
            if (((ModelSlotBlock*)handPoseBlocks)[i].objIndex == -1) {
                break;
            }
        }
        freeHandPoseBlock = i;
    }
    if (loadPracticeEffect((u8*)obj, typeId, slot)) {
        handPoseSearchDone = 0;
        found = TRUE;
    } else {
        found = FALSE;
    }
    return found;
}

int loadRunnerActor(int team, int idx, int slot) {
    s32 result;

    if (*HA(0x2D77) == 1) {
        return 0;
    }
    if (*HA(0x2D77) == 2) {
        hugeAnimStruct.objects[slot] = HA(*HA(0x2D79) * MODEL_RECORD_SIZE) + MODEL_RECORD_BASE;
        *HA(0x2D8D) = 0;
        *HA(0x2D77) = 3;
    }

    if (*HA(0x2D77) == 3) {
        if (loadRunnerAnimBank(*HA(0x2D79))) {
            if (*HA(0x2D78) != 0 && *(u32*)(((u8*)hugeAnimStruct.objects[slot]) + 0x2C) != 0) {
                if (*(u32*)(((u8*)hugeAnimStruct.objects[slot]) + 0x30) == 0) {
                    *HA(0x2D77) = 5;
                    return 0;
                }
                *HA(0x2D77) = 0;
                return 1;
            }
            if (handPoseGroupWanted[3] != 0) {
                *HA(0x2D77) = 4;
            } else if (handPoseGroupWanted[4] != 0 && slot == 9) {
                *HA(0x2D77) = 4;
            } else {
                *HA(0x2D77) = 5;
            }
        } else {
            return 0;
        }
    }

    if (*HA(0x2D77) == 4) {
        if (findOrLoadPracticeEffect((ModelLoadObject*)hugeAnimStruct.objects[slot],
                                     ((ModelLoadObject*)hugeAnimStruct.objects[slot])->charId, slot)) {
            if (*HA(0x2D78) != 0 && *(u32*)((u8*)hugeAnimStruct.objects[slot] + 0x30) != 0) {
                *HA(0x2D77) = 0;
                return 1;
            }
            *HA(0x2D77) = 5;
        } else {
            return 0;
        }
    }

    if (*HA(0x2D77) == 5) {
        if ((u8)loadHandItems(((u8*)hugeAnimStruct.objects[slot]))) {
            *HA(0x2D77) = 0;
            return 1;
        }
        return 0;
    }

    if (slot == 9) {
        *HA(0x2D78) = requestCharacterModel(team, idx, 1, slot, 1, CHAR_ID_NONE);
    } else {
        *HA(0x2D78) = requestCharacterModel(team, idx, 1, slot, 0, CHAR_ID_NONE);
    }
    result = *HA(0x2D78);
    if (*HA(0x2D78) != 0) {
        if (slot == 9) {
            *HA(0x2D77) = 2;
            return 0;
        }
        if (*(u32*)(((u8*)hugeAnimStruct.objects[slot]) + 0x30) == 0) {
            *HA(0x2D77) = 5;
            return 0;
        }
    }
    return result;
}

int loadLineupFieldingBanks(int team) {
    s32 i;
    s32 j;

    if (*HA(0x2D8E) == 0) {
        s32 used[9];

        *HA(0x2D8E) = 1;
        *(s8*)HA(0x2D88) = -1;
        for (j = 0; j < 9; j++) {
            used[j] = 0;
        }
        for (i = 0; i <= 8; i++) {
            for (j = 0; j < 9; j++) {
                if (((u8*)HA_SLOTS.objects[i]) != NULL && (s8)((u8*)HA_SLOTS.objects[i])[0x252] == (s8)*HA(0x2D7F + j)) {
                    used[j] = 1;
                    break;
                }
            }
        }
        for (j = 0; j < 9; j++) {
            if (used[j] == 0) {
                ((s8*)HA(j))[0x2D7F] = -1;
            }
        }
    }

    if (*HA(0x2D8E) == 1) {
        for (i = 0; i <= 8; i++) {
            for (j = 0; j < 9; j++) {
                if ((s8)((u8*)HA_SLOTS.objects[i])[0x252] == (s8)*HA(0x2D7F + j)) {
                    *(u32*)(((u8*)HA_SLOTS.objects[i]) + 0x18) = *(u32*)(HA(j * 4) + 0x2CC0);
                    break;
                }
            }
            if (j >= 9) {
                *HA(0x2D8D) = 0;
                *HA(0x2D8E) = 2;
                *HA(0x2D88) = i;
                break;
            }
        }
        if (i > 8) {
            return TRUE;
        }
    }

    if (*HA(0x2D8E) == 2) {
        if (loadRecordAnimBank()) {
            *HA(0x2D8E) = 1;
        }
    }
    return FALSE;
}

static inline void selectPracticeEffectRange(void) {
    if (handPoseRangePending != 0) {
        u8 flag0 = handPoseGroupWanted[0];

        handPoseRangePending = 0;
        if (flag0 != 0) {
            firstHandPoseIndex = 0;
            handPoseLoadCount = 9;
        } else {
            if (handPoseGroupWanted[1] != 0) {
                u8 count = handPoseLoadCount;

                firstHandPoseIndex = 0;
                handPoseLoadCount = count + 1;
            }
            if (handPoseGroupWanted[2] != 0) {
                handPoseLoadCount = handPoseLoadCount + 1;
                if (handPoseGroupWanted[1] == 0) {
                    firstHandPoseIndex = 1;
                }
            }
        }
    }
}

static inline u8 stepPracticeEffects(void) {
    u8 ret;

    if (handPoseLoadCount == 0) {
        ret = TRUE;
    } else {
        ModelLoadObject* obj = hugeAnimStruct.objectPtrs[practiceLoadIndex + firstHandPoseIndex];

        if (findOrLoadPracticeEffect(obj, hugeAnimStruct.objectPtrs[practiceLoadIndex + firstHandPoseIndex]->charId,
                                     practiceLoadIndex + firstHandPoseIndex)) {
            practiceLoadIndex = practiceLoadIndex + 1;
        }
        if ((u32)handPoseLoadCount == (u32)practiceLoadIndex) {
            practiceLoadIndex = 0;
            ret = TRUE;
        } else {
            ret = FALSE;
        }
    }
    return ret;
}

#define PRACTICE_LOAD_BC_STEPS() \
    do { \
        if (*HA(0x2D7B) == 0xB) { \
            selectPracticeEffectRange(); \
            if (!stepPracticeEffects()) { \
                return FALSE; \
            } \
            *HA(0x2D7B) = 0xC; \
        } \
        if (*HA(0x2D7B) == 0xC) { \
            if (!stepPracticeArms()) { \
                return FALSE; \
            } \
            return TRUE; \
        } \
    } while (0)

BOOL practice_loadAllGraphics(int team) {
    s32 i;
    int k;

    if (hugeAnimStruct.loadState == 1) {
        return FALSE;
    }

    if (hugeAnimStruct.loadState == 2) {
        hugeAnimStruct.objectPtrs[*HA(0x2D7B)] = &hugeAnimStruct.poolObjects[hugeAnimStruct.currentSlot];
        hugeAnimStruct.loadState = 0;
        (*HA(0x2D7B))++;
    }

    if (*HA(0x2D7B) == 9) {
        *HA(0x2D8E) = 0;
        *HA(0x2D7B) = 0xA;
    }

    if (*HA(0x2D7C) == 0) {
        if (*HA(0x2D7B) == 0xA) {
            if (!loadLineupFieldingBanks(team)) {
                return FALSE;
            }
            *HA(0x2D7B) = 0xB;
        }
        PRACTICE_LOAD_BC_STEPS();
    } else {
        if (*HA(0x2D7B) == 0xA) {
            if (!loadLineupEndOfGameBanks(team)) {
                return FALSE;
            }
            *HA(0x2D7B) = 0xB;
        }
        PRACTICE_LOAD_BC_STEPS();
    }

    for (i = 0; i < 9; i++) {
        if (hugeAnimStruct.objectPtrs[i] == NULL) {
            continue;
        }

        for (k = 0; k < 9; k++) {
            if (inMemRoster[team][lineUpInfoStruct[team][k].rosterSlot].stats.CharID == hugeAnimStruct.objectPtrs[i]->charId) {
                break;
            }
        }
        if (k < 9) {
            continue;
        }

        if (hugeAnimStruct.objectPtrs[i] != NULL) {
            ModelSlotBlock* entry = hugeAnimStruct.objectPtrs[i]->effect;
            ModelOwner* owner;

            if (entry != NULL) {
                entry->objIndex = -1;
                entry->_5C = -2;
                hugeAnimStruct.objectPtrs[i]->effect = NULL;
            }
            owner = hugeAnimStruct.objectPtrs[i]->owner;
            if (owner != NULL) {
                owner->_D1 = owner->_D0;
                owner->_D0 = -1;
                owner->blocks[0]._5C = -2;
                owner->blocks[1]._5C = -2;
                hugeAnimStruct.objectPtrs[i]->owner = NULL;
            }
            hugeAnimStruct.objectPtrs[i]->_25C = 0;
        }
        hugeAnimStruct.objectPtrs[i] = NULL;
        {
            s32 j;

            for (j = 0; j < 13; j++) {
                if (hugeAnimStruct.slotOwner[j] == i) {
                    hugeAnimStruct.slotOwner[j] = -1;
                }
            }
        }
    }

    {
        u8 state = *HA(0x2D7B);
        for (k = 0; k < 9; k++) {
            if ((s8)state == lineUpInfoStruct[team][k].fieldingPosition) {
                break;
            }
        }
        if (requestCharacterModel(team, k, 0, state, 0, CHAR_ID_NONE)) {
            hugeAnimStruct.loadState = 2;
        }
    }

    return FALSE;
}

static inline u8 loadSlotEffect(s16 charId, int slot, int index) {
    s32 fileIndex = handPoseFileByCharacter[(u8)charId];

    if (fileIndex == -1 || ((void**)hugeAnimStruct.poolObjects[slot].modelData)[4] == NULL) {
        hugeAnimStruct.poolObjects[slot].effect = NULL;
        return TRUE;
    }

    if (handPoseReadStarted == 0) {
        loadHandPoseEventSetFile(fileIndex, ((ModelSlotBlock*)handPoseBlocks)[index].loaded);
        handPoseReadStarted = 1;
    }
    if (MODEL_ANIM_READY) {
        ModelSlotBlock* effect = &((ModelSlotBlock*)handPoseBlocks)[index];

        effect->slot = charId;
        effect->objIndex = slot;
        effect->_04 = effect->loaded;
        bindMorphFile(((void**)hugeAnimStruct.poolObjects[slot].modelData)[4], &effect->_04);
        hugeAnimStruct.poolObjects[slot].effect = &((ModelSlotBlock*)handPoseBlocks)[index];
        handPoseReadStarted = 0;
        return TRUE;
    }
    return FALSE;
}

int loadSingleCharacter(int charId, int slot, int handedness, int lineupIndex) {
    if (hugeAnimStruct.loadState == 6) {
        return TRUE;
    }
    if (hugeAnimStruct.loadState == 1) {
        return FALSE;
    }
    if (hugeAnimStruct.loadState == 2) {
        hugeAnimStruct.objectPtrs[slot] = &hugeAnimStruct.poolObjects[slot];
        hugeAnimStruct.objectPtrs[slot]->fieldingArm = handedness;
        hugeAnimStruct.objectPtrs[slot]->battingStance = handedness;
        hugeAnimStruct.bankLoadStep = 0;
        hugeAnimStruct.loadState = 3;
    }

    if (hugeAnimStruct.loadState == 3) {
        if (slot == 12) {
            if (!loadExtraSlotAnimBank(slot)) {
                return FALSE;
            }
        } else {
            if (!loadSlotAnimBank(slot)) {
                return FALSE;
            }
        }
        hugeAnimStruct.loadState = 4;
    }

    if (hugeAnimStruct.loadState == 4) {
        if (!loadSlotEffect(charId, slot, 0)) {
            return FALSE;
        }
        hugeAnimStruct.loadState = 5;
    }

    if (hugeAnimStruct.loadState == 5) {
        if (!(u8)loadHandItems(hugeAnimStruct.pool[slot])) {
            return FALSE;
        }
        hugeAnimStruct.loadState = 0;
        return TRUE;
    }
    requestCharacterModel(0, lineupIndex, 1, slot, 1, charId);
    return FALSE;
}

int loadMinigameCharacter(int charId, int slot) {
    s32 objIndex;

    if (hugeAnimStruct.loadState == 6) {
        return TRUE;
    }
    if (hugeAnimStruct.loadState == 1) {
        return FALSE;
    }
    objIndex = slot;
    if (hugeAnimStruct.loadState == 2) {
        hugeAnimStruct.objectPtrs[slot] = &hugeAnimStruct.poolObjects[slot];
        hugeAnimStruct.bankLoadStep = 0;
        hugeAnimStruct.loadState = 3;
    }

    if (hugeAnimStruct.loadState == 3) {
        if (!loadSlotAnimBank(slot)) {
            return FALSE;
        }
        hugeAnimStruct.loadState = 4;
    }

    if (hugeAnimStruct.loadState == 4) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            if (!loadSlotEffect(charId, slot, 0)) {
                return FALSE;
            }
        } else {
            if (!loadSlotEffect(charId, slot, slot)) {
                return FALSE;
            }
        }
        hugeAnimStruct.loadState = 5;
    }

    if (hugeAnimStruct.loadState == 5) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            if (!(u8)loadHandItems(hugeAnimStruct.pool[slot])) {
                return FALSE;
            }
        } else {
            if (!(u8)loadCharacterHandItemSets(hugeAnimStruct.pool[slot])) {
                return FALSE;
            }
        }
        return TRUE;
    }
    requestCharacterModel(0, 0, 0, objIndex, 1, charId);
    return FALSE;
}

BOOL loadMinigameAnimBanks(void* record) {
    u8* rec = record;
    s32 fileIndex;

    if (MODEL_LOAD_STATE == 0) {
        MODEL_LOAD_STATE = 1;
    }
    if (MODEL_LOAD_STATE == 1) {
        *(u32*)(rec + 0x18) = MODEL_RECORD_BUFFER(rec, 0x2CEC);
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
            fileIndex = (s8)rec[0x252] * 0x13 + 0xD;
        } else {
            fileIndex = (s8)rec[0x252] * 0x13 + 4;
        }
        ARAMTransfer((u8*)characterFiles + fileIndex * 16, *(s32*)(rec + 0x18), 0, 0);
        MODEL_LOAD_STATE = 2;
    } else if (MODEL_LOAD_STATE == 2) {
        if (MODEL_ANIM_READY) {
            ANIMGet(*(void**)(rec + 0x18));
            MODEL_LOAD_STATE = 3;
        }
    } else if (MODEL_LOAD_STATE == 3) {
        *(u32*)(rec + 0x14) = MODEL_RECORD_BUFFER(rec, 0x2CF0);
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            fileIndex = (s8)rec[0x252] * 0x13 + 0xB;
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            fileIndex = (s8)rec[0x252] * 0x13 + 0xE;
        } else {
            fileIndex = (s8)rec[0x252] * 0x13 + 0xC;
        }
        ARAMTransfer((u8*)characterFiles + fileIndex * 16, *(s32*)(rec + 0x14), 0, 0);
        MODEL_LOAD_STATE = 4;
    } else if (MODEL_LOAD_STATE == 4) {
        if (MODEL_ANIM_READY) {
            ANIMGet(*(void**)(rec + 0x14));
            MODEL_LOAD_STATE = 5;
        }
    } else if (MODEL_LOAD_STATE == 5) {
        *(u32*)(rec + 0x1C) = MODEL_RECORD_BUFFER(rec, 0x2CF4);
        if (g_d_GameSettings.minigamesEnabled != 0 || g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            fileIndex = (s8)rec[0x252] * 0x13 + 0x12;
        } else {
            fileIndex = (s8)rec[0x252] * 0x13 + 5;
        }
        ARAMTransfer((u8*)characterFiles + fileIndex * 16, *(s32*)(rec + 0x1C), 0, 0);
        MODEL_LOAD_STATE = 6;
    } else if (MODEL_LOAD_STATE == 6) {
        if (MODEL_ANIM_READY) {
            ANIMGet(*(void**)(rec + 0x1C));
            *(u32*)(rec + 0x10) = HA_U32(0x2CF8);
            MODEL_LOAD_STATE = 9;
        }
    } else if (MODEL_LOAD_STATE == 7) {
        *(u32*)(rec + 0x10) = MODEL_RECORD_BUFFER(rec, 0x2CF8);
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
            fileIndex = (s8)rec[0x252] * 0x13 + 9;
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            fileIndex = (s8)rec[0x252] * 0x13 + 0xA;
        } else {
            fileIndex = (s8)rec[0x252] * 0x13 + 2;
        }
        ARAMTransfer((u8*)characterFiles + fileIndex * 16, *(s32*)(rec + 0x10), 0, 0);
        MODEL_LOAD_STATE = 8;
    } else if (MODEL_LOAD_STATE == 8) {
        if (MODEL_ANIM_READY) {
            ANIMGet(*(void**)(rec + 0x10));
            MODEL_LOAD_STATE = 9;
        }
    } else if (MODEL_LOAD_STATE == 9) {
        *(u32*)(rec + 0x24) = MODEL_RECORD_BUFFER(rec, 0x2CFC);
        ARAMTransfer(MODEL_ARAM_FILE(rec, 0x10), *(s32*)(rec + 0x24), 0, 0);
        MODEL_LOAD_STATE = 10;
    } else if (MODEL_LOAD_STATE == 10) {
        if (MODEL_ANIM_READY) {
            ANIMGet(*(void**)(rec + 0x24));
            MODEL_LOAD_STATE = 0;
            return TRUE;
        }
    }
    return FALSE;
}

BOOL loadAllMinigameAnimBanks(void) {
    if (*HA(0x2D8E) == 0) {
        *HA(0x2D8E) = 1;
        *HA(0x2D8D) = 0;
        *HA(0x2D88) = 0;
    }
    for (;;) {
        s8 cur = *HA(0x2D88);

        if (!loadMinigameAnimBanks(HA(cur * MODEL_RECORD_SIZE) + MODEL_RECORD_BASE)) {
            break;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            u32* src = (u32*)(HA((s8)*HA(0x2D88) * MODEL_RECORD_SIZE) + MODEL_RECORD_BASE);
            u32* dst = (u32*)(HA(((s8)*HA(0x2D88) + 4) * MODEL_RECORD_SIZE) + MODEL_RECORD_BASE);

            dst[4] = src[4];
            dst[5] = src[5];
            dst[6] = src[6];
            dst[7] = src[7];
            dst[8] = src[8];
            dst[9] = src[9];
            dst[10] = src[10];
        }
        (*HA(0x2D88))++;
        if ((s8)*HA(0x2D88) >= 4) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL requestCharacterModel(int team, int player, int mode, int objIndex, int variant, CHAR_ID charId) {
    ModelLoadTask* task;
    ModelLoadObject* obj;
    BOOL same;
    s32 slot;
    s32 j;

    if (charId >= 0) {
        task = (ModelLoadTask*)insertSceneTask(characterModelLoadTask, 0);
        slot = objIndex;
    } else {
        for (slot = 0; slot < HUGE_ANIM_OBJECT_COUNT; slot++) {
            same = FALSE;
            if (hugeAnimStruct.poolObjects[slot].charId == inMemRoster[team][player].stats.CharID &&
                hugeAnimStruct.poolObjects[slot].fieldingArm == inMemRoster[team][player].stats.FieldingArm &&
                hugeAnimStruct.poolObjects[slot].battingStance == inMemRoster[team][player].stats.BattingStance &&
                hugeAnimStruct.poolObjects[slot].player == (s8)player) {
                same = TRUE;
            }
            if (hugeAnimStruct.poolObjects[slot].team == team && same &&
                hugeAnimStruct.poolObjects[slot].mode == mode && hugeAnimStruct.poolObjects[slot].variant == variant) {
                hugeAnimStruct.loadState = 0;
                hugeAnimStruct.slotOwner[slot] = objIndex;
                hugeAnimStruct.currentSlot = slot;
                obj = &hugeAnimStruct.poolObjects[slot];
                hugeAnimStruct.poolObjects[slot].objIndex = objIndex;
                for (j = 0; j < HUGE_ANIM_OBJECT_COUNT; j++) {
                    if (hugeAnimStruct.objects[j] == obj) {
                        hugeAnimStruct.objects[j] = NULL;
                        break;
                    }
                }
                hugeAnimStruct.objects[objIndex] = obj;
                return TRUE;
            }
        }
        task = (ModelLoadTask*)insertSceneTask(characterModelLoadTask, 0);
        if (objIndex >= FIRST_RUNNER_SLOT) {
            for (slot = FIRST_RUNNER_SLOT; slot < HUGE_ANIM_OBJECT_COUNT; slot++) {
                if (hugeAnimStruct.slotOwner[slot] < 0) {
                    break;
                }
            }
        } else {
            for (slot = 0; slot < HUGE_ANIM_OBJECT_COUNT; slot++) {
                if (hugeAnimStruct.slotOwner[slot] < 0) {
                    break;
                }
            }
        }
    }
    task->state = 0;
    task->slot = slot;
    task->team = team;
    task->player = player;
    task->mode = mode;
    task->objIndex = objIndex;
    task->variant = variant;
    if (charId < 0) {
        task->charId = inMemRoster[team][player].stats.CharID;
    } else {
        task->charId = charId;
    }
    hugeAnimStruct.slotOwner[slot] = objIndex;
    hugeAnimStruct.loadState = 1;
    hugeAnimStruct.currentSlot = slot;
    return FALSE;
}

BOOL loadRunnerAnimBank(int slot) {
    ModelLoadObject* obj = &hugeAnimStruct.poolObjects[slot];
    BOOL used[HUGE_ANIM_RUNNER_COUNT];
    s32 fileIndex;
    ModelLoadObject* other;
    s32 j;
    s32 i;

    if (hugeAnimStruct.bankLoadStep == 0) {
        for (i = 0; i < HUGE_ANIM_RUNNER_COUNT; i++) {
            used[i] = FALSE;
        }
        for (i = 0; i < HUGE_ANIM_RUNNER_COUNT; i++) {
            s32 index = i + FIRST_RUNNER_SLOT;

            for (j = 0; j < HUGE_ANIM_RUNNER_COUNT; j++) {
                other = hugeAnimStruct.objectPtrs[index];
                if (other != NULL) {
                    if (obj->charId == hugeAnimStruct.runnerCharId[j]) {
                        obj->runnerBank = hugeAnimStruct.runnerBanks[j];
                        return TRUE;
                    }
                    if (other->charId == hugeAnimStruct.runnerCharId[j]) {
                        used[j] = TRUE;
                        break;
                    }
                }
            }
        }
        for (i = 0; i < HUGE_ANIM_RUNNER_COUNT; i++) {
            if (!used[i]) {
                hugeAnimStruct.runnerCharId[i] = CHAR_ID_NONE;
            }
        }
        for (i = 0; i < HUGE_ANIM_RUNNER_COUNT; i++) {
            if (hugeAnimStruct.runnerCharId[i] < 0) {
                break;
            }
        }
        hugeAnimStruct.runnerCharId[i] = obj->charId;
        obj->runnerBank = hugeAnimStruct.runnerBanks[i];
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            fileIndex = obj->charId * CHARACTER_FILE_COUNT + 11;
        } else {
            fileIndex = obj->charId * CHARACTER_FILE_COUNT + 3;
        }
        ARAMTransfer(&((MatchFileDescriptor*)characterFiles)[fileIndex], (s32)obj->runnerBank, 0, 0);
        hugeAnimStruct.bankLoadStep = 1;
    } else if (MODEL_ANIM_READY) {
        ANIMGet(obj->runnerBank);
        return TRUE;
    }
    return FALSE;
}

BOOL stepCharacterModelLoad(u8* state, s32 slot, E(u8, CHAR_ID) charId, u8 team, u8 player, u8 mode, u8 objIndex, u8 variant) {
    ModelLoadObject* obj = &hugeAnimStruct.poolObjects[slot];
    s32 fileIndex;
    CharacterStats* roster;

    switch (*state) {
    case 0:
        if (MODEL_ANIM_READY) {
            obj->_25C = 1;
            obj->team = team;
            obj->player = player;
            obj->objIndex = objIndex;
            obj->charId = charId;
            obj->mode = mode;
            obj->variant = variant;
            fileIndex = obj->charId * CHARACTER_FILE_COUNT;
            roster = &inMemRoster[team][player];
            obj->fieldingArm = roster->stats.FieldingArm;
            obj->battingStance = roster->stats.BattingStance;
            obj->isSlotNine = (objIndex == 9);
            if (variant == 0) {
                fileIndex++;
            }
            if (obj->isSlotNine && variant == 1 && hugeAnimStruct.loadSlots[2].index == charId) {
                memcpy(obj->modelData, hugeAnimStruct.loadSlots[2].dest, hugeAnimStruct.loadSlots[2]._4);
                goto finish;
            }
            if (objIndex >= 10 && objIndex <= 12 && variant == 0 && hugeAnimStruct.loadSlots[0].index == charId) {
                memcpy(obj->modelData, hugeAnimStruct.loadSlots[0].dest, hugeAnimStruct.loadSlots[0]._4);
                goto finish;
            }
            if (variant == 0 || fn_8002204C(obj->charId, (s32)obj->modelData) == NULL) {
                ARAMTransfer(&((MatchFileDescriptor*)characterFiles)[fileIndex], (s32)obj->modelData, 0, 0);
            }
            *state = 1;
        }
        break;
    case 1:
        if (lbl_803716B8[0x1E8] == 0 && MODEL_ANIM_READY) {
        finish:
            setupCharacterModel((u8*)obj, obj->actorSlot, objIndex, characterDrawCallback);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

void characterModelLoadTask(void) {
    ModelLoadTask* task = (ModelLoadTask*)currentDrawingItem;

    if (stepCharacterModelLoad(&task->state, task->slot, task->charId, task->team, task->player,
                    task->mode, task->objIndex, task->variant)) {
        hugeAnimStruct.loadState = 2;
        removeCurrentDrawingItem();
    }
}

void setupCharacterModel(u8* rec, s32 slot, s32 mode, void (*callback)(u8*)) {
    ModelLoadObject* obj = (ModelLoadObject*)rec;
    ActorObjectEntry* entry = &hugeAnimStruct.actorTables[0]->entries[slot];
    u32* header = obj->modelData;
    ActorLayout* layout;
    u32 geo;
    u32 skn;
    u32 tex;
    void* anim;
    s8 actorSlot;
    u16 boneCount;
    s32 bone;
    u16 boneId;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (((u32*)obj->modelData)[i] == 0) {
            break;
        }
        ((u32*)obj->modelData)[i] = (u32)header + header[i];
    }
    tex = ((u32*)obj->modelData)[0];
    convertTextureHeader((void*)tex);
    if (((u32*)obj->modelData)[1] != 0) {
        layout = (ActorLayout*)((u32*)obj->modelData)[1];
        geo = ((u32*)obj->modelData)[2];
        skn = ((u32*)obj->modelData)[3];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader((void*)geo, (void*)skn);
        haveActLayoutPointToGeoHeader(layout, (void*)geo);
        UpdateTexturePalettePointers((void*)geo, (void*)tex);
    } else {
        return;
    }

    if (mode < 9) {
        anim = obj->fielderBank;
    } else {
        anim = obj->runnerBank;
    }
    actorSlot = obj->actorSlot;
    initCharacterActorEntry(entry, actorSlot, (u16)slot, layout, anim, skn);
    if (((u32*)obj->modelData)[4] != 0) {
        relocateMorphFile((void*)((u32*)obj->modelData)[4]);
        bindMorphTracksToActor((void*)((u32*)obj->modelData)[4], entry);
    }

    boneCount = entry->actor->totalBones;
    memset(obj->partBones, 0xFF, sizeof(obj->partBones));
    for (i = 0; i < boneCount; i++) {
        boneId = entry->actor->boneArray[i]->boneID;
        if (boneId != 0xFFFF) {
            obj->partBones[boneId] = i;
        }
    }
    bone = obj->partBones[19];
    callDSInsertListObject((UnkB2B4C*)entry->actor, bone);
    bone = obj->partBones[25];
    callDSInsertListObject((UnkB2B4C*)entry->actor, bone);
    bone = obj->partBones[36];
    callDSInsertListObject((UnkB2B4C*)entry->actor, bone);
    *(Actor**)rec = entry->actor;
    bone = obj->partBones[3];
    if (bone != 0xFFFF) {
        fn_800B2B54(*(UnkB2B4C**)rec, bone, 13);
    }
    storeActorDrawArgs(entry, 4, HA_U32(0xAC), HA_U32(0xB0), HA_U32(0xB4), HA_U32(0xB8));
    CTRLSetTranslation(&entry->control, 0.0f, 0.0f, 0.0f);
    CTRLSetRotation(&entry->control, 0.0f, 0.0f, 0.0f);
    entry->speed = 0.5f;
    entry->speedPending = 1;
    bone = obj->partBones[3];
    if (bone != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
        MODEL_BONE_FLAGGED(entry->actor, (u16)bone) = 1;
    }
    bone = obj->partBones[2];
    if (bone != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
        MODEL_BONE_FLAGGED(entry->actor, (u16)bone) = 1;
    }
    bone = obj->partBones[1];
    if (bone != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
        MODEL_BONE_FLAGGED(entry->actor, (u16)bone) = 1;
    }
    bone = obj->partBones[36];
    if (bone != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
    }
    bone = obj->partBones[46];
    if (bone != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
        MODEL_BONE_FLAGGED(entry->actor, (u16)bone) = 1;
    }
    fn_800B2C08(entry->actor, obj->partBones[4]);
    initMirrorBoneMap((MirrorBoneOwner*)rec);
    entry->callback = (void (*)(ActorObjectEntry*))callback;

    for (i = 0; i < 8; i++) {
        *(s16*)(rec + 0x60 + i * 2) = -1;
    }
    rec[0x25D] = 0;
    rec[0x25E] = 0;
    rec[0x25F] = 0;
    rec[0x260] = 0;
    rec[0x261] = 0;
    rec[0x262] = 0;
    rec[0x263] = 0;
    rec[0x264] = 0;
    rec[0x265] = 0;
    rec[0x266] = 0;
    rec[0x267] = 0;
    rec[0x268] = 0;
    rec[0x269] = 0;
    rec[0x26A] = 0;
    rec[0x26B] = 0;
    rec[0x26C] = 0;
    rec[0x26D] = 0;
    rec[0x26E] = 0;
    rec[0x270] = 0;
    rec[0x271] = 0;
    rec[0x272] = 0;
    rec[0x273] = 0;
    rec[0x277] = 0xFF;

    switch (obj->charId) {
    case CHAR_ID_DK:
        setDonkeyKongMirrorCallback(rec, entry);
        break;
    case CHAR_ID_MAGIKOOPA_BLUE:
    case CHAR_ID_MAGIKOOPA_RED:
    case CHAR_ID_MAGIKOOPA_GREEN:
    case CHAR_ID_MAGIKOOPA_YELLOW:
        setMagikoopaMirrorCallback(rec, entry);
        break;
    case CHAR_ID_BOWSERJR:
        hideBowserJrSpareHandPart(rec, entry);
        break;
    case CHAR_ID_KOOPA_GREEN:
    case CHAR_ID_PIANTA_BLUE:
    case CHAR_ID_PIANTA_RED:
    case CHAR_ID_PIANTA_YELLOW:
    case CHAR_ID_KOOPA_RED:
        entry->actor->unk99 = 1;
        break;
    case CHAR_ID_NOKI_BLUE:
    case CHAR_ID_NOKI_RED:
    case CHAR_ID_NOKI_GREEN:
        entry->actor->unk99 = 1;
        break;
    case CHAR_ID_PARATROOPA_RED:
    case CHAR_ID_PARATROOPA_GREEN:
        setParatroopaMirrorCallback(rec, entry);
        break;
    case CHAR_ID_PETEY:
        entry->actor->unk99 = 1;
        initSpecialHandBones(rec, entry);
        break;
    case CHAR_ID_PARAGOOMBA:
        setParagoombaMirrorCallback(rec, entry);
        /* fallthrough */
    case CHAR_ID_MONTY:
    case CHAR_ID_GOOMBA:
        initSpecialHandBones(rec, entry);
        break;
    case CHAR_ID_BOO:
    case CHAR_ID_KINGBOO:
        startActorFadeTask(rec, entry);
        break;
    case CHAR_ID_SHYGUY_RED:
    case CHAR_ID_SHYGUY_BLUE:
    case CHAR_ID_SHYGUY_YELLOW:
    case CHAR_ID_SHYGUY_GREEN:
    case CHAR_ID_SHYGUY_BLACK:
        setShyGuyMirrorBones(rec, entry);
        break;
    }
}

void setupToyFieldSecondaryModel(u8* obj) {
    s32 slot = (s8)obj[0x255] + 4;
    u8* rec = HA(0) + slot * MODEL_RECORD_SIZE;
    u8* p;

    rec[MODEL_RECORD_BASE + 0x252] = obj[0x252];
    p = rec + MODEL_RECORD_BASE;
    p[0x254] = obj[0x254];
    p[0x255] = slot;
    p[0x25C] = 1;
    p[0x25D] = 0;
    *(u32*)(p + 0x30) = *(u32*)(obj + 0x30);
    p[0x25A] = obj[0x25A];
    p[0x25B] = obj[0x25B];
    *(u32*)(p + 8) = *(u32*)(obj + 0xC);
    setupCharacterModel(p, slot, 0, characterDrawCallback);
}

void fn_80017DBC(ModelOffsetObject* obj, int slot) {
    ActorObjectEntry* entry = &hugeAnimStruct.actorTables[0]->entries[slot];
    s32 bone;

    bone = *(u16*)((u8*)obj + 0x188);
    callDSInsertListObject((UnkB2B4C*)entry->actor, bone);
    bone = *(u16*)((u8*)obj + 0x194);
    callDSInsertListObject((UnkB2B4C*)entry->actor, bone);
    bone = *(u16*)((u8*)obj + 0x1AA);
    callDSInsertListObject((UnkB2B4C*)entry->actor, bone);
    bone = *(u16*)((u8*)obj + 0x168);
    if (bone != 0xFFFF) {
        fn_800B2B54(*(UnkB2B4C**)obj, bone, 13);
    }
    bone = *(u16*)((u8*)obj + 0x168);
    if (bone != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
        MODEL_BONE_FLAGGED(entry->actor, (u16)bone) = 1;
    }
    bone = *(u16*)((u8*)obj + 0x166);
    if (bone != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
        MODEL_BONE_FLAGGED(entry->actor, (u16)bone) = 1;
    }
    bone = *(u16*)((u8*)obj + 0x164);
    if (bone != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
        MODEL_BONE_FLAGGED(entry->actor, (u16)bone) = 1;
    }
    bone = *(u16*)((u8*)obj + 0x1AA);
    if (bone != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
    }
    bone = *(u16*)((u8*)obj + 0x1BE);
    if (bone != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, bone, NULL, 0);
        MODEL_BONE_FLAGGED(entry->actor, (u16)bone) = 1;
    }
    fn_800B2C08(entry->actor, *(u16*)((u8*)obj + 0x16A));

    switch ((s8)*((u8*)obj + 0x252)) {
    case CHAR_ID_DK:
        setDonkeyKongMirrorCallback(obj, entry);
        break;
    case CHAR_ID_MAGIKOOPA_BLUE:
    case CHAR_ID_MAGIKOOPA_RED:
    case CHAR_ID_MAGIKOOPA_GREEN:
    case CHAR_ID_MAGIKOOPA_YELLOW:
        setMagikoopaMirrorCallback(obj, entry);
        break;
    case CHAR_ID_BOWSERJR:
        hideBowserJrSpareHandPart(obj, entry);
        break;
    case CHAR_ID_PARATROOPA_RED:
    case CHAR_ID_PARATROOPA_GREEN:
        setParatroopaMirrorCallback(obj, entry);
        break;
    case CHAR_ID_PETEY:
        entry->actor->unk99 = 1;
        initSpecialHandBones(obj, entry);
        break;
    case CHAR_ID_PARAGOOMBA:
        setParagoombaMirrorCallback(obj, entry);
    case CHAR_ID_MONTY:
    case CHAR_ID_GOOMBA:
        initSpecialHandBones(obj, entry);
        break;
    case CHAR_ID_BOO:
    case CHAR_ID_KINGBOO:
        startActorFadeTask(obj, entry);
        break;
    case CHAR_ID_SHYGUY_RED:
    case CHAR_ID_SHYGUY_BLUE:
    case CHAR_ID_SHYGUY_YELLOW:
    case CHAR_ID_SHYGUY_GREEN:
    case CHAR_ID_SHYGUY_BLACK:
        setShyGuyMirrorBones(obj, entry);
        break;
    }
}

void setupAnimationModelMemory(void) {
    u32 modelSize;
    u32 i;
    u32 j;
    u32 size;
    u32 secondarySize;
    u8* cursor;
    u32 entry;

    modelSize = 0;
    secondarySize = 0;
    for (i = 0; i < CHAR_RECORD_COUNT; i++) {
        entry = i * CHARACTER_FILE_COUNT;
        size = *(u32*)((u8*)characterFiles + entry * 16 + 4) & 0x0FFFFFFF;
        if (modelSize < size) {
            modelSize = size;
        }
        size = *(u32*)((u8*)characterFiles + (entry + 1) * 16 + 4) & 0x0FFFFFFF;
        if (secondarySize < size) {
            secondarySize = size;
        }
    }

    hugeAnimStruct._2D64 = modelSize = ROUND_UP_32(modelSize);
    secondarySize = ROUND_UP_32(secondarySize);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        hugeAnimStruct.modelData = _OSAllocFromHeap(0x20, (modelSize + secondarySize) * TOY_FIELD_PLAYER_COUNT);
    } else {
        hugeAnimStruct.modelData = _OSAllocFromHeap(0x20, modelSize * TOY_FIELD_PLAYER_COUNT);
    }

    cursor = hugeAnimStruct.modelData;
    for (j = 0; j < TOY_FIELD_PLAYER_COUNT; j++) {
        hugeAnimStruct.poolObjects[j].modelData = cursor;
        cursor += modelSize;
        hugeAnimStruct.poolObjects[j].effect = NULL;
        hugeAnimStruct.poolObjects[j].owner = NULL;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            hugeAnimStruct.poolObjects[j].secondaryModelData = cursor;
            cursor += secondarySize;
            hugeAnimStruct.poolObjects[j + TOY_FIELD_PLAYER_COUNT].effect = NULL;
            hugeAnimStruct.poolObjects[j + TOY_FIELD_PLAYER_COUNT].owner = NULL;
        }
    }
}

void allocMatchModelMemory(int mode) {
    u32 fixedBlockSize;
    u32 secondarySize;
    u32 size;
    u32 entry;
    u32 modelSize;
    s32 i;
    u8* cursor;
    int k;
    u32 blockSize;

    secondarySize = modelSize = 0;

    if (mode == 2) {
        cursor = _OSAllocFromHeap(32, 0x13E80);
        hugeAnimStruct.modelData = cursor;
        hugeAnimStruct.poolObjects[0].modelData = cursor;
        for (i = 1; i < PLAYERS_PER_TEAM; i++) {
            hugeAnimStruct.poolObjects[i].modelData = _OSAllocFromHeap(32, 0x12C40);
        }

        for (k = 0; k < CHAR_RECORD_COUNT; k++) {
            size = *(u32*)((u8*)characterFiles + (k * CHARACTER_FILE_COUNT) * 16 + 4) & 0x0FFFFFFF;
            if (modelSize < size) {
                modelSize = size;
            }
        }
        modelSize = ROUND_UP_32(modelSize);
        fixedBlockSize = modelSize * HUGE_ANIM_RUNNER_COUNT + 0x13E80;
        cursor = _OSAllocFromHeap(32, fixedBlockSize);
        hugeAnimStruct._2D64 = fixedBlockSize;
        hugeAnimStruct.poolObjects[PLAYERS_PER_TEAM].modelData = cursor;
        for (k = PLAYERS_PER_TEAM + 1; k < HUGE_ANIM_OBJECT_COUNT; k++) {
            cursor += modelSize;
            hugeAnimStruct.poolObjects[k].modelData = cursor;
        }
        cursor += modelSize;
        hugeAnimStruct.loadSlots[0].dest = cursor;
        hugeAnimStruct.loadSlots[0]._4 = 0x13E80;
        hugeAnimStruct.loadSlots[0].index = -1;
        hugeAnimStruct.loadSlots[0].state = 0;
    } else {
        if (mode == 0) {
            for (i = 0; i < TEAMS_PER_GAME; i++) {
                for (k = 0; k < PLAYERS_PER_TEAM; k++) {
                    size = *(u32*)((u8*)characterFiles + (inMemRoster[i][k].stats.CharID * CHARACTER_FILE_COUNT) * 16 + 4) & 0x0FFFFFFF;
                    if (modelSize < size) {
                        modelSize = size;
                    }
                }
            }
            for (i = 0; i < TEAMS_PER_GAME; i++) {
                for (k = 0; k < PLAYERS_PER_TEAM; k++) {
                    entry = inMemRoster[i][k].stats.CharID * CHARACTER_FILE_COUNT + 1;
                    size = *(u32*)((u8*)characterFiles + entry * 16 + 4) & 0x0FFFFFFF;
                    if (secondarySize < size) {
                        secondarySize = size;
                    }
                }
            }
        } else {
            for (i = 0; i < CHAR_RECORD_COUNT; i++) {
                size = *(u32*)((u8*)characterFiles + (i * CHARACTER_FILE_COUNT) * 16 + 4) & 0x0FFFFFFF;
                if (modelSize < size) {
                    modelSize = size;
                }
            }
            for (i = 0; i < CHAR_RECORD_COUNT; i++) {
                entry = i * CHARACTER_FILE_COUNT + 1;
                size = *(u32*)((u8*)characterFiles + entry * 16 + 4) & 0x0FFFFFFF;
                if (secondarySize < size) {
                    secondarySize = size;
                }
            }
        }
        modelSize = ROUND_UP_32(modelSize);
        secondarySize = ROUND_UP_32(secondarySize);
        blockSize = PLAYERS_PER_TEAM * secondarySize;
        blockSize += HUGE_ANIM_RUNNER_COUNT * modelSize;
        blockSize += modelSize;
        blockSize += secondarySize;
        cursor = _OSAllocFromHeap(32, blockSize);
        hugeAnimStruct.modelData = cursor;
        hugeAnimStruct._2D64 = blockSize;
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            hugeAnimStruct.poolObjects[i].modelData = cursor;
            cursor += secondarySize;
        }
        for (k = PLAYERS_PER_TEAM; k < HUGE_ANIM_OBJECT_COUNT; k++) {
            hugeAnimStruct.poolObjects[k].modelData = cursor;
            cursor += modelSize;
        }
        hugeAnimStruct.loadSlots[2].dest = cursor;
        cursor += modelSize;
        hugeAnimStruct.loadSlots[2]._4 = modelSize;
        hugeAnimStruct.loadSlots[2].index = -1;
        hugeAnimStruct.loadSlots[2].state = 0;
        hugeAnimStruct.loadSlots[0].dest = cursor;
        hugeAnimStruct.loadSlots[0]._4 = secondarySize;
        hugeAnimStruct.loadSlots[0].index = -1;
        hugeAnimStruct.loadSlots[0].state = 0;
    }
    for (i = 0; i < HUGE_ANIM_OBJECT_COUNT; i++) {
        hugeAnimStruct.poolObjects[i].effect = NULL;
        hugeAnimStruct.poolObjects[i].owner = NULL;
    }
}

void loadBallModelsTask(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    switch (((u8*)item)[0x14]) {
    case 0:
        if (g_d_GameSettings.GameModeSelected == 6) {
            *(void**)HA(0x2C84) = ARAMTransfer(&BallModelFiles[1], 0, 0, 0);
        } else {
            *(void**)HA(0x2C84) = ARAMTransfer(BallModelFiles, 0, 0, 0);
        }
        ((u8*)item)[0x14]++;
        break;
    case 1:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            ((u8*)item)[0x14]++;
        }
        break;
    case 2:
        *HA(0x307B) = 0;
        removeCurrentDrawingItem();
        break;
    }
}

void freeAnimBankMemory(void) {
    freeMemoryBlock(*(void**)HA(0x2C88));
}

void allocToyFieldAnimBanks(void) {
    u32 maxSize = 0;
    u32 size;
    u8* base;
    s32 i;
    u32 cursor;

    for (i = 0; i < 54; i++) {
        u32 v = *(u32*)((u8*)characterFiles + i * 0x130 + 0xF4) & 0x0FFFFFFF;

        if (maxSize < v) {
            maxSize = v;
        }
    }

    size = (maxSize + 0x1F) & ~0x1F;
    HA_U32(0x2CA4) = size;
    base = _OSAllocFromHeap(0x20, size * 4);
    cursor = (u32)base + size;
    HA_U32(0x2D10) = cursor;
    cursor += size;
    HA_U32(0x2D24) = cursor;
    cursor += size;
    HA_U32(0x2C88) = (u32)base;
    HA_U32(0x2CFC) = (u32)base;
    *(u32*)(MODEL_RECORD(0) + 0x24) = 0;
    *(u32*)(MODEL_RECORD(1) + 0x24) = 0;
    *(u32*)(MODEL_RECORD(2) + 0x24) = 0;
    HA_U32(0x2D38) = cursor;
    *(u32*)(MODEL_RECORD(3) + 0x24) = 0;
}

void freeMinigameAnimBanks(void) {
    freeMemoryBlock(*(void**)HA(0x2C88));
    *(s16*)HA(0x2D68) = -1;
}

void allocMinigameAnimBanks(void) {
    u8 mode = g_d_GameSettings.GameModeSelected;
    u32 maxA;
    u32 maxB;
    u32 maxC;
    u32 maxD;
    u32 maxE;
    s32 i;
    u32 v;
    u32 cursor;

    maxE = 0;
    maxB = 0;
    maxD = 0;
    maxC = 0;
    maxA = 0;

    for (i = 0; i < 54; i++) {
        if (mode == GAME_TYPE_MINIGAMES) {
            v = CHAR_RECORD_FIELD(i, 0xD4);
            if (maxA < v) {
                maxA = v;
            }
        } else {
            v = CHAR_RECORD_FIELD(i, 0x44);
            if (maxA < v) {
                maxA = v;
            }
        }
        if (mode == GAME_TYPE_TOY_FIELD) {
            v = CHAR_RECORD_FIELD(i, 0xE4);
            if (maxB < v) {
                maxB = v;
            }
        } else {
            v = CHAR_RECORD_FIELD(i, 0xC4);
            if (maxB < v) {
                maxB = v;
            }
        }
        v = CHAR_RECORD_FIELD(i, 0x124);
        if (maxC < v) {
            maxC = v;
        }
        if (mode == GAME_TYPE_MINIGAMES) {
            v = CHAR_RECORD_FIELD(i, 0x94);
            if (maxD < v) {
                maxD = v;
            }
        } else {
            v = CHAR_RECORD_FIELD(i, 0x24);
            if (maxD < v) {
                maxD = v;
            }
        }
        v = CHAR_RECORD_FIELD(i, 0x104);
        if (maxE < v) {
            maxE = v;
        }
    }

    hugeAnimStruct._2C94[1] = maxA = ROUND_UP_32(maxA);
    hugeAnimStruct._2C94[0] = maxB = ROUND_UP_32(maxB);
    hugeAnimStruct._2C94[2] = maxC = ROUND_UP_32(maxC);
    hugeAnimStruct._2C90 = maxD = ROUND_UP_32(maxD);
    hugeAnimStruct._2C94[4] = maxE = ROUND_UP_32(maxE);
    hugeAnimStruct._2D60 = maxD + (maxA + maxB + maxC + maxE) * 4;
    hugeAnimStruct.animBank = _OSAllocFromHeap(0x20, hugeAnimStruct._2D60);
    cursor = (u32)hugeAnimStruct.animBank;

    for (i = 0; i < 4; i++) {
        u8* set = HA(i * 0x14);
        u8* rec = HA(i * MODEL_RECORD_SIZE);

        *(u32*)(set + 0x2CEC) = cursor;
        cursor += maxA;
        *(u32*)(set + 0x2CF0) = cursor;
        cursor += maxB;
        *(u32*)(set + 0x2CF4) = cursor;
        cursor += maxC;
        if (i == 0) {
            *(u32*)(set + 0x2CF8) = cursor;
            cursor += maxD;
        } else {
            *(u32*)(set + 0x2CF8) = HA_U32(0x2CF8);
        }
        *(u32*)(set + 0x2CFC) = cursor;
        cursor += maxE;
        *(u32*)(rec + MODEL_RECORD_BASE + 0x10) = 0;
        *(u32*)(rec + MODEL_RECORD_BASE + 0x1C) = 0;
        *(u32*)(rec + MODEL_RECORD_BASE + 0x20) = 0;
        *(u32*)(rec + MODEL_RECORD_BASE + 0x14) = 0;
        *(u32*)(rec + MODEL_RECORD_BASE + 0x18) = 0;
        *(u32*)(rec + MODEL_RECORD_BASE + 0x24) = 0;
    }
    *(s16*)HA(0x2D68) = -1;
}

void allocMatchAnimBanks(int mode) {
    u32 bankSize = 0;
    u32 runnerSize = 0;
    u32 playerSize = 0;
    u32 bank14Size = 0;
    u32 bank15Size = 0;
    u32 specialSize = 0;
    u32 total;
    u8* files;
    u8* cursor;
    s32 i;
    int k;

    if (mode == 2) {
        for (k = 0; k < CHAR_RECORD_COUNT; k++) {
            files = (u8*)characterFiles + k * CHARACTER_FILE_COUNT * 16;
            TRACK_MAX(bankSize, files, 0xA4);
            TRACK_MAX(runnerSize, files, 0xB4);
            TRACK_MAX(bank14Size, files, 0x124);
            TRACK_MAX(specialSize, files, 0x44);
        }
        for (i = 1; i < PLAYERS_PER_TEAM; i++) {
            files = (u8*)characterFiles + inMemRoster[0][i].stats.CharID * CHARACTER_FILE_COUNT * 16;
            TRACK_MAX(playerSize, files, 0x44);
            TRACK_MAX(bank15Size, files, 0x64);
        }
    } else if (mode == 0) {
        for (k = 0; k < TEAMS_PER_GAME; k++) {
            for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                files = (u8*)characterFiles + inMemRoster[k][i].stats.CharID * CHARACTER_FILE_COUNT * 16;
                TRACK_MAX(bankSize, files, 0x24);
                TRACK_MAX(runnerSize, files, 0x34);
                TRACK_MAX(playerSize, files, 0x44);
                TRACK_MAX(bank14Size, files, 0x54);
                TRACK_MAX(bank15Size, files, 0x64);
            }
        }
    } else {
        for (k = 0; k < CHAR_RECORD_COUNT; k++) {
            files = (u8*)characterFiles + k * CHARACTER_FILE_COUNT * 16;
            TRACK_MAX(bankSize, files, 0x24);
            TRACK_MAX(runnerSize, files, 0x34);
            TRACK_MAX(playerSize, files, 0x44);
            TRACK_MAX(bank14Size, files, 0x54);
            TRACK_MAX(bank15Size, files, 0x64);
        }
    }

    bankSize = ROUND_UP_32(bankSize);
    runnerSize = ROUND_UP_32(runnerSize);
    hugeAnimStruct._2C90 = bankSize;
    bank14Size = ROUND_UP_32(bank14Size);
    bank15Size = ROUND_UP_32(bank15Size);
    playerSize = ROUND_UP_32(playerSize);
    hugeAnimStruct._2C94[0] = runnerSize;
    hugeAnimStruct._2C94[2] = bank14Size;
    hugeAnimStruct._2C94[3] = bank15Size;
    specialSize = ROUND_UP_32(specialSize);
    hugeAnimStruct._2C94[1] = playerSize;
    if (mode == 2) {
        total = bankSize + runnerSize * HUGE_ANIM_RUNNER_COUNT + playerSize * (PLAYERS_PER_TEAM - 1) +
                specialSize + bank14Size + bank15Size;
        total += bankSize;
        hugeAnimStruct.animBank = _OSAllocFromHeap(32, total);
    } else {
        total = bankSize + runnerSize * HUGE_ANIM_RUNNER_COUNT + playerSize * PLAYERS_PER_TEAM + bank14Size + bank15Size;
        total += bankSize;
        hugeAnimStruct.animBank = _OSAllocFromHeap(32, total);
    }
    hugeAnimStruct._2D60 = total;

    cursor = hugeAnimStruct.animBank;
    for (i = HUGE_ANIM_BANK_COUNT; i > HUGE_ANIM_BANK_COUNT - 1; i--) {
        hugeAnimStruct.animBanks[i - 1] = (ANIMBank*)cursor;
        cursor += bank15Size;
    }
    for (; i > HUGE_ANIM_BANK_COUNT - 2; i--) {
        hugeAnimStruct.animBanks[i - 1] = (ANIMBank*)cursor;
        cursor += bank14Size;
    }
    if (mode == 2) {
        for (; i > 6; i--) {
            hugeAnimStruct.animBanks[i - 1] = (ANIMBank*)cursor;
            cursor += playerSize;
        }
        i--;
        hugeAnimStruct.animBanks[i] = (ANIMBank*)cursor;
        cursor += specialSize;
    } else {
        for (; i > 5; i--) {
            hugeAnimStruct.animBanks[i - 1] = (ANIMBank*)cursor;
            cursor += playerSize;
        }
    }
    for (; i > 1; i--) {
        hugeAnimStruct.animBanks[i - 1] = (ANIMBank*)cursor;
        cursor += runnerSize;
    }
    for (; i > 0; i--) {
        hugeAnimStruct.animBanks[i - 1] = (ANIMBank*)cursor;
        cursor += bankSize;
    }
    hugeAnimStruct.loadSlots[1].dest = cursor;
    hugeAnimStruct.loadSlots[1]._4 = bankSize;
    hugeAnimStruct.loadSlots[1].index = -1;
    hugeAnimStruct.loadSlots[1].state = 0;

    for (i = 0; i < HUGE_ANIM_OBJECT_COUNT; i++) {
        u8* rec = HA(i * MODEL_RECORD_SIZE) + MODEL_RECORD_BASE;

        *(u32*)(rec + 0x10) = 0;
        *(u32*)(rec + 0x1C) = 0;
        *(u32*)(rec + 0x20) = 0;
        *(u32*)(rec + 0x14) = 0;
        *(u32*)(rec + 0x18) = 0;
        *(u32*)(rec + 0x24) = 0;
    }
    hugeAnimStruct._2D68 = -1;
}

void initMatchModelsTask(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8* itemState = (u8*)item + 0x14;
    DrawingSceneStruct* fresh;

    switch (*itemState) {
    case 0:
        fresh = insertSceneTask(loadBallModelsTask, 0);
        *((u8*)fresh + 0x14) = 0;
        *((u8*)fresh + 0x16) = 0;
        *((u8*)fresh + 0x17) = 0xFF;
        *HA(0x307B) = 1;
        (*itemState)++;
        break;
    case 1:
        if (*HA(0x307B) == 0) {
            *itemState = *itemState + 1;
        }
        break;
    case 2:
        enableStadiumShadows();
        *HA(0x307C) = 0;
        *HA(0x307D) = 0;
        *HA(0x3082) = 0;
        initBallModels();
        (*itemState)++;
        break;
    default:
        resetAnimObjects();
        *HA(0x2D7D) = 1;
        *HA(0x307C) = 1;
        removeCurrentDrawingItem();
        break;
    }
}

#define hugeAnimStruct (*(hugeAnimStruct_view_8001ce74*)&hugeAnimStruct)

void startMatchModelInit(void) {
    StadiumLightInput* light = sceneLights.lights;
    DrawingSceneStruct* task;
    s32 i;

    task = insertSceneTask(initMatchModelsTask, 0);
    *(u8*)&task->unk_14 = 0;
    task->currentDrawingItem->state = 0;

    for (i = 0; i < 4; i++) {
        unpackLightParams(&inputParams[g_d_GameSettings._54].lights[i], &sceneLights.lights[i]);
    }

    LITClearAmbientOverride();

    if (inputParams[g_d_GameSettings._54].ambient.a != 0) {
        adjustLightingParams(1, inputParams[g_d_GameSettings._54].ambient);
    }

    initStadiumLights(light);

    if (hugeAnimStruct.propEntries != NULL) {
        for (i = 0; i < *(u16*)hugeAnimStruct.propEntries; i++) {
            storeActorDrawArgs((u8*)hugeAnimStruct.propEntries + i * 0x90 + 0x34, 4, hugeAnimStruct.lights[0],
                        hugeAnimStruct.lights[1], hugeAnimStruct.lights[2], hugeAnimStruct.lights[3]);
        }
    }
}

#undef hugeAnimStruct

static inline void resetActorSlot(s32 slot) {
    HA_SLOTS.actors[slot].actorSlot = slot;
    HA_SLOTS.objects[slot] = NULL;
    HA_SLOTS.flags[slot] = -1;
    HA_SLOTS.actors[slot].player = -1;
}

void initMinigameModelsTask(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8* itemState = (u8*)item + 0x14;
    DrawingSceneStruct* fresh;
    s32 k;
    u32 effect;
    u32 maxSize;
    u32 size;
    u8* pool;

    switch (*itemState) {
    case 0:
        setupAnimationModelMemory();
        initActorArray(((g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) + 1) * 4);
        for (effect = 4; effect < STADIUM_POOL_COUNT; effect++) {
            ((s8*)handPoseBlocks)[effect * 0x64 + 0x61] = -1;
        }
        maxSize = maxListedFileSize();
        size = (maxSize + 0x1F) & ~0x1F;
        pool = _OSAllocFromHeap(0x20, size * 4);
        handPoseMemory = pool;
        *(u8**)handPoseBlocks = pool;
        ((s8*)handPoseBlocks)[0x61] = -1;
        ((s8*)handPoseBlocks)[0x60] = -1;
        *(u32*)(handPoseBlocks + 0x64) = (u32)pool + size;
        ((s8*)handPoseBlocks)[0xC5] = -1;
        ((s8*)handPoseBlocks)[0xC4] = -1;
        *(u32*)(handPoseBlocks + 0xC8) = (u32)pool + size * 2;
        ((s8*)handPoseBlocks)[0x129] = -1;
        ((s8*)handPoseBlocks)[0x128] = -1;
        *(u32*)(handPoseBlocks + 0x12C) = (u32)pool + size * 3;
        ((s8*)handPoseBlocks)[0x18D] = -1;
        ((s8*)handPoseBlocks)[0x18C] = -1;
        allocHandItemSets(4);
        HA_U32(0x13C) = (u32)initHandItemActorBuffers();
        for (k = 0; k < 4; k++) {
            resetActorSlot(k);
        }
        clearBankFlags();
        *HA(0x2D77) = 0;
        *HA(0x2D7B) = 0;
        *HA(0x2D7C) = 0;
        (*itemState)++;
        break;
    case 1:
        fresh = insertSceneTask(loadBallModelsTask, 0);
        *((u8*)fresh + 0x14) = 0;
        *((u8*)fresh + 0x16) = 0;
        *((u8*)fresh + 0x17) = 0xFF;
        *HA(0x307B) = 1;
        (*itemState)++;
        break;
    case 2:
        if (*HA(0x307B) == 0) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                *itemState = *itemState + 1;
            } else {
                *itemState = 5;
            }
        }
        break;
    case 3:
        HA_U32(0x2D9C) = (u32)ARAMTransfer(MinigameCommonFiles, 0, 0, 0);
        (*itemState)++;
        break;
    case 4:
        if ((s8)lbl_803C6CF8.cancel.bytes[1] == 1) {
            *itemState = *itemState + 1;
        }
        break;
    case 5:
        enableStadiumShadows();
        *HA(0x307C) = 0;
        *HA(0x307D) = 0;
        *HA(0x3082) = 0;
        initBallModels();
        (*itemState)++;
        break;
    case 6:
        resetAnimObjects();
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            initToyFieldProps();
        }
        (*itemState)++;
        break;
    default:
        *HA(0x2D7D) = 1;
        *HA(0x307C) = 1;
        removeCurrentDrawingItem();
        break;
    }
}

#define hugeAnimStruct (*(hugeAnimStruct_view_8001ce74*)&hugeAnimStruct)

void startMinigameModelInit(void) {
    StadiumLightInput* light = sceneLights.lights;
    DrawingSceneStruct* task;
    s32 i;

    task = insertSceneTask(initMinigameModelsTask, 0);
    *(u8*)&task->unk_14 = 0;
    task->currentDrawingItem->state = 0;

    for (i = 0; i < 4; i++) {
        unpackLightParams(&inputParams[g_d_GameSettings._54].lights[i], &sceneLights.lights[i]);
    }

    LITClearAmbientOverride();

    if (inputParams[g_d_GameSettings._54].ambient.a != 0) {
        adjustLightingParams(1, inputParams[g_d_GameSettings._54].ambient);
    }

    initStadiumLights(light);

    if (hugeAnimStruct.propEntries != NULL) {
        for (i = 0; i < *(u16*)hugeAnimStruct.propEntries; i++) {
            storeActorDrawArgs((u8*)hugeAnimStruct.propEntries + i * 0x90 + 0x34, 4, hugeAnimStruct.lights[0],
                        hugeAnimStruct.lights[1], hugeAnimStruct.lights[2], hugeAnimStruct.lights[3]);
        }
    }
}

#undef hugeAnimStruct

static inline void initHandPool(void) {
    s32 i;
    u32 maxSize;
    u8* pool;
    s32 count;

    handPoseGroupWanted[0] = 0;
    handPoseGroupWanted[1] = 0;
    handPoseGroupWanted[2] = 0;
    handPoseGroupWanted[3] = 0;
    count = 1;
    handPoseGroupWanted[4] = count;
    for (i = count; i < STADIUM_POOL_COUNT; i++) {
        ((s8*)handPoseBlocks)[i * 0x64 + 0x61] = -2;
    }
    if (count != 0) {
        maxSize = maxListedFileSize();
        pool = _OSAllocFromHeap(0x20, (maxSize + 0x1F) & ~0x1F);
        *(u8**)handPoseBlocks = pool;
        handPoseMemory = pool;
        ((s8*)handPoseBlocks)[0x61] = -1;
        ((s8*)handPoseBlocks)[0x60] = -1;
    }
}

void initMatchModelMemory(int mode) {
    s32 k;
    s32 slot;

    allocMatchModelMemory(mode);
    initHandPool();
    allocMatchHandItems(mode);
    hugeAnimStruct.modelEntries = initHandItemActorBuffers();
    allocMatchAnimBanks(mode);
    initActorArray(STADIUM_POOL_COUNT);
    slot = 0;
    for (k = 0; k < FIRST_RUNNER_SLOT; k++, slot++) {
        resetActorSlot(slot);
    }
    for (k = 0; k < STADIUM_POOL_COUNT - FIRST_RUNNER_SLOT; k++, slot++) {
        resetActorSlot(slot);
    }
    clearBankFlags();
}

#define sceneLights (*(sceneLights_view_8001a6b0*)&sceneLights)
#define hugeAnimStruct (*(hugeAnimStruct_view_8001a6b0*)&hugeAnimStruct)

void lineupModelLoadTask(void) {
    ChallengeMapNode *node = (ChallengeMapNode *)currentDrawingItem;

    if (hugeAnimStruct._3082 != 0) {
        return;
    }

    switch (node->step) {
    case 0:
        hugeAnimStruct._2D77 = 0;
        hugeAnimStruct._2D7B = 0;
        hugeAnimStruct._2D7C = 0;
        hugeAnimStruct._2D7A = 0;
        node->_16 = 0;
        node->_18 = 0;
        node->step = 1;
        break;
    case 1:
        if (practice_loadAllGraphics(g_d_GameSettings.home_AwaySetting ^ 1) != FALSE) {
            node->step = 2;
        }
        break;
    case 2: {
        ChallengeMapNode *fresh =
            (ChallengeMapNode *)insertSceneTask(loadBallModelsTask, 0);

        fresh->step = 0;
        fresh->_16 = 0;
        fresh->_17 = 0xFF;
        hugeAnimStruct._307B = 1;
        node->step++;
        break;
    }
    case 3:
        if (hugeAnimStruct._307B == 0) {
            node->step = 6;
        }
        break;
    case 6:
        enableStadiumShadows();
        hugeAnimStruct._3082 = 0;
        hugeAnimStruct._307C = 0;
        hugeAnimStruct._307D = 0;
        initBallModels();
        node->step++;
        break;
    case 7:
        resetAnimObjects();
        node->step++;
        break;
    case 8:
        hugeAnimStruct._307C = 1;
        node->child->state = 1;
        removeCurrentDrawingItem();
        break;
    default:
        break;
    }
}

#undef sceneLights
#undef hugeAnimStruct

void startLineupModelLoad(void) {
    DrawingSceneStruct* item = insertSceneTask(lineupModelLoadTask, 0);

    ((u8*)item)[0x14] = 0;
    item->currentDrawingItem->state = 0;
    *HA(0x3082) = 0;
    practiceLoadIndex = 0;
}

void shadowMapBeginCallback(ActorObjectTable** table, ShadowState* state) {
    setupFlatShadowTev();
}

void drawActorShadow(StadiumModel* model, Mtx camera) {
    Mtx world;
    Mtx trans;
    GXColor color;
    Actor* skinActor;
    sBone* bone;
    ModelLoadObject* obj;
    BOOL isToyField;
    u16 index = ((ActorObjectEntry*)model)->slot;

    isToyField = g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD;
    obj = &hugeAnimStruct.poolObjects[index];
    if (obj->_25D == 3) {
        f32 height = obj->pos.y;
        f32 fade;

        if (height < 0.0f) {
            height = -height;
        }
        fade = (shadowFadeHeight - height) / shadowFadeHeight;
        if (fade > 1.0f) {
            fade = 1.0f;
        } else if (fade < 0.0f) {
            fade = 0.0f;
        }
        color.r = color.g = color.b = fadeColorChannel(fade, getShadowGreyLevel());
        color.a = 0xFF;
    } else {
        if (obj->_25D != 1 || obj->shadowAlpha == 0) {
            return;
        }
        color.r = color.g = color.b = getShadowGreyLevel();
        color.a = obj->shadowAlpha;
    }
    GXSetChanMatColor(GX_COLOR0A0, color);
    if (isToyField) {
        PSMTXTrans(trans, obj->pos.x, obj->pos.y, obj->pos.z);
    } else {
        PSMTXTrans(trans, obj->pos.x, obj->pos.y, obj->pos.z);
    }
    if (!isToyField) {
        PSMTXConcat(camera, trans, world);
        skinActor = ((ActorObjectEntry*)model)->actor;
        for (bone = (sBone*)skinActor->drawPriorityList.Head; bone != NULL; bone = (sBone*)bone->drawPriorityLink.Next) {
            if (bone->dispObj != NULL) {
                DOSetWorldMatrix(bone->dispObj, bone->forwardMtx);
                drawDisplayObjectFlat(bone->dispObj, world, 1);
            }
        }
        skinActor = ((ActorObjectEntry*)model)->actor;
        if (skinActor->skinObject != NULL) {
            if (skinActor->skHeader != NULL) {
                drawDisplayObjectFlat(skinActor->skinObject, world, 0);
            } else {
                DOVARenderSkin(skinActor->skinObject, camera, skinActor->skinMtxArray, skinActor->skinInvTransposeMtxArray,
                               0, NULL);
            }
        }
        color.r = color.g = color.b = getShadowGreyLevel();
        color.a = 0xFF;
        GXSetChanMatColor(GX_COLOR0A0, color);
        return;
    }

    color.r = color.g = color.b = toyFieldShadowGrey;
    color.a = toyFieldShadowAlpha;
    adjustLightingParams(1, color);
    PSMTXConcat(camera, trans, world);
    drawActorEntry((ActorObjectEntry*)model, 0, world);
}

void drawShadowMap(void) {
    BOOL isToyField = g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD;
    ShadowCamera cam;
    f32 projection[7];
    f32 viewport[6];
    Vec toEye;
    Vec dir;
    u32 scissorLeft;
    u32 scissorTop;
    u32 scissorWidth;
    u32 scissorHeight;
    camera_803c639c_s* view;
    f32 mag;

    if (*HA(0x3087) != 0 && getShadowMapSuppressed() == 0) {
        DrawShadows(*HA(0x3086));
    } else {
        DrawShadows(FALSE);
        return;
    }

    GXGetProjectionv(projection);
    GXGetViewportv(viewport);
    GXGetScissor(&scissorLeft, &scissorTop, &scissorWidth, &scissorHeight);
    setShadowUpFlipped(isToyField);
    if (isToyField) {
        view = getDrawCamera(getCurrentDrawView());
        PSVECSubtract(&view->eye, &view->target, &toEye);
        toEye.y = 2.0f * -toEye.y;
        mag = PSVECMag(&toEye);
        if (mag) {
            PSVECNormalize(&toEye, &toEye);
            dir = toEye;
            setShadowLightDir(0, dir);
        }
    } else {
        fn_800BD1E8(NULL);
    }

    if (GetDrawShadows()) {
        ((Vec*)&cam)[0] = getDrawCamera(0)->eye;
        ((Vec*)&cam)[2] = getDrawCamera(0)->target;
        ((Vec*)&cam)[1] = getDrawCamera(0)->Up;
        PSMTXCopy(getDrawCamera(0)->view, cam.viewMtx);
        setShadowViewport(hugeAnimStruct.actorTables[0], &cam);
        setShadowModelCallback(drawActorShadow);
        drawActorTableShadows(hugeAnimStruct.actorTables[0]);
        if (*(void (**)(void))HA(0x308C) != NULL) {
            (*(void (**)(void))HA(0x308C))();
        }
        if (isToyField) {
            captureShadowTexture();
        } else {
            copyShadowTexture();
        }
    }

    if (afterShadowMapCallback != NULL) {
        afterShadowMapCallback();
        afterShadowMapCallback = NULL;
    }
    GXSetScissor(scissorLeft, scissorTop, scissorWidth, scissorHeight);
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    GXSetProjectionv(projection);
    GXInvalidateTexAll();
}

void clearExtraShadowCallback(void) {
    *(u32*)HA(0x308C) = 0;
}

void setExtraShadowCallback(void (*func)(void)) {
    *(void (**)(void))HA(0x308C) = func;
}

void restoreAnimationStructures(void) {
    s32 i;
    u8* obj;

    memcpy(HA_SLOTS.pool, destAnimStructs, sizeof(HA_SLOTS.pool));
    for (i = 0; i < 13; i++) {
        obj = (u8*)HA_SLOTS.objects[i];
        if (obj != NULL) {
            if (obj[0x25D] != 0 || i <= 8) {
                applyCharacterAnimation(i, *(s16*)(obj + 0x62), obj[0x25F], obj[0x262], *(s16*)(obj + 0x6A) + 1, obj[0x265], 0);
            }
        }
    }
}

#define hugeAnimStruct (*(hugeAnimStruct_view_8001b2d0*)&hugeAnimStruct)

void copyAnimationStructures(void) {
    memcpy(destAnimStructs, hugeAnimStruct + 0xC04, sizeof(destAnimStructs));
}

#undef hugeAnimStruct

static inline void setActorAttachment(ModelAnimObject* obj, int attach) {
    ActorObjectEntry* entry = &hugeAnimStruct.actorTables[0]->entries[obj->slot];

    if (attach == 0) {
        entry->unk68 = 0;
    } else {
        entry->unk68 = (u32)obj->attachPoint;
    }
}

void setCharacterMirrored(int index, int attach) {
    ModelAnimObject* obj = hugeAnimStruct.objects[index];

    if (obj != NULL) {
        setActorAttachment(obj, attach);
    }
}

s32 countHalfUnitStepsToGround(int index, int mode) {
    ModelOffsetObject* obj = hugeAnimStruct.objects[index];
    s32 part = 1;
    s32 steps = 0;
    f32 diff;
    f32 limit;
    s32 bone;
    Vec v;

    if (obj == NULL) {
        return 0;
    }
    switch (mode) {
    case 1:
        part = 2;
        break;
    case 0:
        part = 3;
        break;
    case 2:
        part = 1;
        break;
    }
    if (obj != NULL) {
        if (obj != NULL) {
            bone = obj->partBones[part];
        } else {
            bone = 0xFFFF;
        }
        if (bone == 0xFFFF) {
            diff = 0.0f;
        } else {
            maybeTransformVectorByAnimationMatrix(*(void**)((u8*)hugeAnimStruct.actorTables[0] + obj->slot * 0x90 + 0x34), bone, &v);
            diff = v.y;
            diff += obj->pos.y;
        }
    }
    diff = diff - obj->pos.y;
    if (diff < 0.0f && diff >= -30.0f) {
        limit = -0.5f;
        steps = 1;
        for (;;) {
            if (diff > limit) break;
            limit -= 0.5f;
            steps++;
        }
    } else if (diff >= 0.5f && diff < 30.0f) {
        limit = 0.5f;
        for (;;) {
            if (diff < limit) break;
            limit += 0.5f;
            steps--;
        }
    }
    return steps;
}

void applyRootBoneOffset(int index, BOOL apply) {
    ModelOffsetObject* obj = hugeAnimStruct.objects[index];
    Vec moved;

    if (obj != NULL) {
        int slot = obj->slot;

        if (apply && obj->offsetApplied == 0) {
            moved = setActorBoneRange(slot, getOffsetBone(obj, 0), getOffsetBone(obj, 0));
            obj->pos.x = obj->pos.x + moved.x;
            obj->pos.y = obj->pos.y + moved.y;
            obj->pos.z = obj->pos.z + moved.z;
            obj->offsetApplied = 1;
        }
    }
}

void setCharacterRootMotion(int index, BOOL alt) {
    ModelOffsetObject* obj = hugeAnimStruct.objects[index];

    if (obj != NULL) {
        int slot = obj->slot;

        if (!alt) {
            setActorBoneRange(slot, getOffsetBone(obj, 0), getOffsetBone(obj, 4));
        } else {
            setActorBoneRange(slot, getOffsetBone(obj, 0), getOffsetBone(obj, 0));
        }
    }
}

#define hugeAnimStruct (*(hugeAnimStruct_view_8001b728*)&hugeAnimStruct)

BOOL getAnimationCollisionOffset(int animIdx, int node, Vec* out) {
    CollisionObject* obj;
    int bone;
    u8* trackBlock;
    void* actor;

    obj = ((CollisionObject**)(hugeAnimStruct + 0x2C50))[animIdx];
    if (obj == NULL) {
        return FALSE;
    }

    if (obj != NULL) {
        bone = obj->bones[node];
    } else {
        bone = 0xFFFF;
    }
    if (bone == 0xFFFF) {
        return FALSE;
    }

    trackBlock = *(u8**)(hugeAnimStruct + 0x60);
    actor = *(void**)(trackBlock + obj->slot * 0x90 + 0x34);
    ACTTransformByBoneMtx(actor, (u16)bone, out);

    out->x = out->x + obj->offset.x;
    out->y = out->y + obj->offset.y;
    out->z = out->z + obj->offset.z;
    return TRUE;
}

#undef hugeAnimStruct
#define NO_BONE 0xFFFF

BOOL getAnimRelatedCoordinates(int objIndex, int part, VecXYZ* out) {
    AnimObject* obj = ((AnimObject*)hugeAnimStruct.objects[objIndex]);
    int bone;
    Vec v;

    if (obj == NULL) {
        return FALSE;
    }
    bone = getPartBone(obj, part);
    if (bone == NO_BONE) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return FALSE;
    }
    maybeTransformVectorByAnimationMatrix(*(Actor**)((u8*)hugeAnimStruct.actorTables[0] + obj->actorIdx * sizeof(ActorObjectEntry) + 0x34), bone, &v);
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
    out->x += obj->pos.x;
    out->y += obj->pos.y;
    out->z += obj->pos.z;
    return TRUE;
}

#undef NO_BONE

/* This unit's view of hugeAnimStruct (0x3154 bytes). */


void QueueCharacterAnimation(int objIndex, int animId, int a2, int a3, int a4, int a5, int a6) {
    ModelLoadObject* obj = hugeAnimStruct.objectPtrs[objIndex];

    obj->queuedAnimId = animId;
    obj->_6E = a4;
    obj->_261 = a2;
    obj->_264 = a3;
    obj->_267 = a5;
    obj->_26E = 0;
    if (a6 == -1) {
        obj->_26B = 5;
    } else {
        obj->_26B = a6;
    }
    if ((animId >= 0x3F && animId < 0x4B) || (animId >= 0x4B && animId < 0x69)) {
        hugeAnimStruct.objectPtrs[objIndex]->_26E = 1;
    }
}

void AnimateCharacter(int objIndex, int animId, int a2, int a3, int a4, int a5, int a6, int a7) {
    ModelLoadObject* obj = hugeAnimStruct.objectPtrs[objIndex];

    if (obj == NULL) {
        return;
    }
    if ((u8)a3 == 1 && obj->animId == animId) {
        return;
    }
    if ((u8)a3 == 3) {
        a3 = 1;
    }
    obj->nextAnimId = animId;
    obj->_6C = a5;
    obj->_260 = a2;
    obj->_25E = a3;
    obj->_263 = a4;
    obj->_266 = a6;
    obj->_26D = 0;
    if (a7 == -1) {
        obj->_26A = 5;
    } else {
        obj->_26A = a7;
    }
    obj->queuedAnimId = -1;
    if ((animId >= 0x3F && animId < 0x4B) || (animId >= 0x4B && animId < 0x69)) {
        hugeAnimStruct.objectPtrs[objIndex]->_26D = 1;
    }
}

#define NO_BONE 0xFFFF
static inline s32 getAnimBoneAt(s32 index, int which) {
    return hugeAnimStruct.objects[index] != NULL
               ? ((ModelAnimObject*)hugeAnimStruct.objects[index])->partBones[which]
               : NO_BONE;
}
#undef NO_BONE

void applyOrClearCharacterAnimation(s32 index, int anim, u8 boneParam, u8 mode, s16 frame, u8 attach, s32 speedDivisor) {
    f32 blend = 0.0f;
    ModelAnimObject* obj;
    ActorObjectEntry* entry;
    s32 kind;
    s32 seq;
    ANIMBank* bank;
    s32 slot;
    ModelAnimObject* cur;
    BOOL valid;

    obj = hugeAnimStruct.objects[index];
    if (obj == NULL) {
        return;
    }
    entry = getAnimObjectActor((ModelStateObject*)obj);
    if ((u8)speedDivisor != 0) {
        blend = 1.0f / (f32)(u8)speedDivisor;
    }
    if (obj->flag26C == 0) {
        fn_800B2B54(obj->actor, getAnimBoneAt(index, 4), 13);
    } else {
        fn_800B2B54(obj->actor, getAnimBoneAt(index, 4), 1);
        fn_800B2B54((UnkB2B4C*)entry->actor, getAnimBoneAt(index, 4), 1);
        fn_800B2B4C((UnkB2B4C*)entry->actor, 0.125f);
        entry->actor->unk8C = 0.0f;
    }

    if (anim < 0) {
        valid = FALSE;
    } else {
        if (anim < 45) {
            seq = anim;
            kind = 2;
        } else if (anim < 61) {
            seq = anim - 45;
            kind = 1;
        } else if (anim < 63) {
            seq = anim - 61;
            kind = 4;
        } else if (anim < 75) {
            seq = anim - 63;
            kind = 3;
        } else if (anim < 105) {
            seq = anim - 75;
            kind = 0;
        } else {
            kind = 5;
            seq = anim - 105;
        }
        valid = TRUE;
    }
    if (valid) {
        bank = obj->banks[kind];
        if (bank != NULL) {
            if (seq >= bank->numSequences) {
                return;
            }
            if (seq < 0) {
                return;
            }
            entry->anim = bank;
            entry->seqNum = seq;
            entry->frame = 0.0f;
            entry->animPending = TRUE;
            entry->speedPending = entry->framePending = (bank != NULL);
            entry->blendTime = blend;
        }
    } else {
        entry->anim = NULL;
        entry->seqNum = 0;
        entry->frame = 0.0f;
        entry->animPending = TRUE;
        entry->framePending = FALSE;
        entry->speedPending = FALSE;
        entry->blendTime = 0.0f;
        return;
    }
    if (obj->effectA != NULL) {
        selectMorphTrack(obj->effectA + 4, kind, seq);
    }
    if (obj->effectB != NULL) {
        selectHandItems(obj, kind, seq);
    }
    if (boneParam != 0) {
        entry->boneParam = 3;
    } else {
        entry->boneParam = 2;
    }
    entry->frame = (f32)frame * obj->frameScale;
    entry->framePending = TRUE;

    cur = hugeAnimStruct.objects[index];
    if (cur != NULL) {
        slot = cur->slot;
        if (mode == 0) {
            setActorBoneRange(slot, getAnimBone(cur, 0), getAnimBone(cur, 4));
        } else {
            setActorBoneRange(slot, getAnimBone(cur, 0), getAnimBone(cur, 0));
        }
    }
    cur = hugeAnimStruct.objects[index];
    if (cur != NULL) {
        setActorAttachment(cur, attach);
    }
    obj->mode = mode;
}

void applyCharacterAnimation(s32 index, int anim, u8 boneParam, u8 mode, s16 frame, u8 attach, s32 speedDivisor) {
    f32 blend = 0.0f;
    ModelAnimObject* obj;
    ActorObjectEntry* entry;
    s32 kind;
    s32 seq;
    ANIMBank* bank;
    s32 slot;
    ModelAnimObject* cur;

    obj = hugeAnimStruct.objects[index];
    if (obj == NULL) {
        return;
    }
    entry = getAnimObjectActor((ModelStateObject*)obj);
    if ((u8)speedDivisor != 0) {
        blend = 1.0f / (f32)(u8)speedDivisor;
    }
    if (obj->flag26C == 0) {
        fn_800B2B54(obj->actor, getAnimBoneAt(index, 4), 13);
    } else {
        fn_800B2B54(obj->actor, getAnimBoneAt(index, 4), 1);
        fn_800B2B54((UnkB2B4C*)entry->actor, getAnimBoneAt(index, 4), 1);
        fn_800B2B4C((UnkB2B4C*)entry->actor, 0.125f);
        entry->actor->unk8C = 0.0f;
    }

    if (anim >= 0) {
        if (anim < 45) {
            seq = anim;
            kind = 2;
        } else if (anim < 61) {
            seq = anim - 45;
            kind = 1;
        } else if (anim < 63) {
            seq = anim - 61;
            kind = 4;
        } else if (anim < 75) {
            seq = anim - 63;
            kind = 3;
        } else if (anim < 105) {
            seq = anim - 75;
            kind = 0;
        } else {
            kind = 5;
            seq = anim - 105;
        }
    }
    bank = obj->banks[kind];
    if (bank != NULL) {
        if (seq >= bank->numSequences) {
            return;
        }
        if (seq < 0) {
            return;
        }
        entry->anim = bank;
        entry->seqNum = seq;
        entry->frame = 0.0f;
        entry->animPending = TRUE;
        entry->speedPending = entry->framePending = (bank != NULL);
        entry->blendTime = blend;
    }
    if (obj->effectA != NULL) {
        selectMorphTrack(obj->effectA + 4, kind, seq);
    }
    if (obj->effectB != NULL && obj->effectB[0xCC] != 0) {
        selectMorphTrack(obj->effectB + 0x68, kind, seq);
        selectMorphTrack(obj->effectB + 4, kind, seq);
    }
    if (boneParam != 0) {
        entry->boneParam = 3;
    } else {
        entry->boneParam = 2;
    }
    entry->frame = (f32)frame * obj->frameScale;
    entry->framePending = TRUE;

    cur = hugeAnimStruct.objects[index];
    if (cur != NULL) {
        slot = cur->slot;
        if (mode == 0) {
            setActorBoneRange(slot, getAnimBone(cur, 0), getAnimBone(cur, 4));
        } else {
            setActorBoneRange(slot, getAnimBone(cur, 0), getAnimBone(cur, 0));
        }
    }
    cur = hugeAnimStruct.objects[index];
    if (cur != NULL) {
        setActorAttachment(cur, attach);
    }
    obj->mode = mode;
}

void advanceCharacterAnimations(u32* changedMask) {
    u8* obj;
    s32 i;

    *changedMask = 0;
    for (i = 0; i < 13; i++) {
        f32 time;
        f32 animTime;
        s32 bone;
        s16 next;
        s16 frame;

        obj = (u8*)hugeAnimStruct.objects[i];
        if (obj == NULL) {
            continue;
        }
        if (obj[0x25D] == 0) {
            continue;
        }
        if (OBJ_S16(obj, 0x6A) < 600 && lbl_80366158[0x28] == 0 && highLevelSimulationFlag[0] == 0 &&
            obj[0x26F] == 0) {
            OBJ_S16(obj, 0x6A)++;
        }
        animTime = 1.0f;
        if (hugeAnimStruct.objects[i] != NULL) {
            bone = *(u16*)((u8*)hugeAnimStruct.objects[i] + 0x16A);
        } else {
            bone = 0xFFFF;
        }
        if (bone != 0xFFFF) {
            animTime = getActorBoneAnimTime(*(Actor**)((u8*)hugeAnimStruct.actorTables[0] + (s8)obj[0x255] * 0x90 + 0x34), bone);
        }
        OBJ_S16(obj, 0x68) = (s16)(animTime / OBJ_F32(obj, 0x4C));
        next = OBJ_S16(obj, 0x70);
        if (next >= 0) {
            OBJ_S16(obj, 0x68) = next;
        }
        OBJ_S16(obj, 0x70) = -1;

        if (obj[0x25E] == 1 || (obj[0x25E] == 2 && OBJ_S16(obj, 0x68) == 0 && OBJ_S16(obj, 0x6A) > 1) ||
            OBJ_S16(obj, 0x62) == -1) {
            *changedMask |= 1 << i;
            next = OBJ_S16(obj, 0x64);
            if (next >= 0) {
                frame = OBJ_S16(obj, 0x6C);
                time = frame;
                if (g_d_GameSettings.minigamesEnabled != 0 && g_d_GameSettings._06 == 2) {
                    applyOrClearCharacterAnimation(i, next, obj[0x260], obj[0x263], frame, obj[0x266], obj[0x26A]);
                } else {
                    applyCharacterAnimation(i, next, obj[0x260], obj[0x263], frame, obj[0x266], obj[0x26A]);
                }
                OBJ_S16(obj, 0x60) = OBJ_S16(obj, 0x62);
                OBJ_S16(obj, 0x62) = OBJ_S16(obj, 0x64);
                OBJ_S16(obj, 0x64) = -1;
                obj[0x25F] = obj[0x260];
                obj[0x262] = obj[0x263];
                obj[0x265] = obj[0x266];
                obj[0x269] = obj[0x26A];
                obj[0x26C] = obj[0x26D];
                OBJ_S16(obj, 0x6A) = 0;
                next = OBJ_S16(obj, 0x66);
                if (next >= 0) {
                    OBJ_S16(obj, 0x64) = next;
                    OBJ_S16(obj, 0x6C) = OBJ_S16(obj, 0x6E);
                    obj[0x260] = obj[0x261];
                    obj[0x263] = obj[0x264];
                    obj[0x25E] = 2;
                    obj[0x266] = obj[0x267];
                    obj[0x26A] = obj[0x26B];
                    obj[0x26D] = obj[0x26E];
                    OBJ_S16(obj, 0x66) = -1;
                    continue;
                }
            } else {
                time = 0.0f;
            }
            obj[0x25E] = 0;
        } else {
            time = ACTGetAnimTime(*(Actor**)((u8*)hugeAnimStruct.actorTables[0] + (s8)obj[0x255] * 0x90 + 0x34));
        }
        if (highLevelSimulationFlag[0] == 0) {
            runAnimEffect(obj, OBJ_S16(obj, 0x62), getStadiumSurface(g_d_GameSettings.StadiumID, obj[0x275]), time);
        }
    }
}

void resetCharacterAnimStates(void) {
    s32 i;

    for (i = 0; i < 13; i++) {
        u8* p = HA(i * MODEL_RECORD_SIZE);

        *(s16*)(p + MODEL_RECORD_BASE + 0x60) = -1;
        *(s16*)(p + MODEL_RECORD_BASE + 0x62) = -1;
        *(s16*)(p + MODEL_RECORD_BASE + 0x64) = -1;
        *(s16*)(p + MODEL_RECORD_BASE + 0x66) = -1;
        *(s16*)(p + MODEL_RECORD_BASE + 0x68) = 0;
        *(s16*)(p + MODEL_RECORD_BASE + 0x6A) = 0;
        p[MODEL_RECORD_BASE + 0x25E] = 1;
        p[MODEL_RECORD_BASE + 0x25F] = 0;
        p[MODEL_RECORD_BASE + 0x262] = 0;
        p[MODEL_RECORD_BASE + 0x268] = 0;
        p[MODEL_RECORD_BASE + 0x269] = 0;
        p[MODEL_RECORD_BASE + 0x26A] = 0;
        p[MODEL_RECORD_BASE + 0x26B] = 0;
        p[MODEL_RECORD_BASE + 0x26F] = 0;
    }
}

#define characterFiles (*(characterFiles_view_8001c588*)&characterFiles)
#define hugeAnimStruct (*(hugeAnimStruct_view_8001c588*)&hugeAnimStruct)

BOOL loadFielderActors(int charID) {
    do {
        if (highLevelSimulationFlag[3] == 0) {
            if (lbl_803C6CF8.cancel.bytes[1] != 1) {
                break;
            }
            highLevelSimulationFlag[3] = 1;
        }
        if (highLevelSimulationFlag[3] == 1) {
            ARAMTransfer(&characterFiles[charID * 0x13 + 6], (s32)hugeAnimStruct.fielderAnimBank, 0, 0);
            highLevelSimulationFlag[3] = 2;
        } else if (highLevelSimulationFlag[3] == 2 && lbl_803C6CF8.cancel.bytes[1] == 1) {
            ANIMGet(hugeAnimStruct.fielderAnimBank);
            if (hugeAnimStruct.fielderActorData->animBank == NULL) {
                hugeAnimStruct.fielderActorData->animBank = hugeAnimStruct.fielderAnimBank;
            }
            return TRUE;
        }
    } while (0);
    highLevelSimulationFlag[0] = 0;
    return FALSE;
}

#undef characterFiles
#undef hugeAnimStruct
#define characterFiles (*(characterFiles_view_8001c67c*)&characterFiles)

int loadAndAnimateCharacter(int charSlot, int objSlot) {
    if (highLevelSimulationFlag[2] == 0) {
        if (lbl_803C6CF8.cancel.bytes[1] != 1) {
            return 0;
        }
        {
            ActorObjectTable* table = hugeAnimStruct.actorTables[1];
            int offset;
            Actor* actor = table->entries[4].actor;
            struct ANIMPipe* pipe = actor->boneArray[0]->animPipe;

            if (pipe != NULL && pipe->currentTrack != NULL) {
                int i;
                f32 threshold = 1.0f;

                for (i = 0, offset = 0; i < actor->totalBones; offset += sizeof(*actor->boneArray), i++) {
                    ACTSetBoneTrack(*(sBone**)((u8*)actor->boneArray + offset), NULL, 0.0f, actor->unk8C < threshold);
                }
                table->entries[4].animPending = 0;
                table->entries[4].framePending = 0;
                table->entries[4].speedPending = 0;
                table->entries[4].blendTime = 0.0f;
            }
        }
        highLevelSimulationFlag[2] = 1;
    }

    if (highLevelSimulationFlag[2] == 1) {
        if (g_d_GameSettings.minigamesEnabled) {
            s32 idx;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
                idx = charSlot * 0x13 + 9;
            } else {
                idx = charSlot * 0x13 + 2;
            }
            ARAMTransfer((void*)(characterFiles + (idx << 4)), hugeAnimStruct._2CEC[3], 0, 0);
        } else if (charSlot == hugeAnimStruct.loadSlots[1].index) {
            memcpy(hugeAnimStruct.animBanks[0], hugeAnimStruct.loadSlots[1].dest, hugeAnimStruct.loadSlots[1]._4);
            goto attach;
        } else {
            s32 idx;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
                idx = charSlot * 0x13 + 10;
            } else {
                idx = charSlot * 0x13 + 2;
            }
            ARAMTransfer((void*)(characterFiles + (idx << 4)), (s32)hugeAnimStruct.animBanks[0], 0, 0);
        }
        highLevelSimulationFlag[2] = 2;
    } else if (highLevelSimulationFlag[2] == 2 && lbl_803C6CF8.cancel.bytes[1] == 1) {
        if (g_d_GameSettings.minigamesEnabled) {
            ANIMGet((ANIMBank*)hugeAnimStruct._2CEC[3]);
            {
                ModelLoadObject* obj = hugeAnimStruct.objectPtrs[objSlot];
                if (obj->animBank == NULL) {
                    obj->animBank = (ANIMBank*)hugeAnimStruct._2CEC[3];
                }
            }
        } else {
        attach:
            ANIMGet(hugeAnimStruct.animBanks[0]);
            {
                ModelLoadObject* obj = hugeAnimStruct.objectPtrs[objSlot];
                if (obj->animBank == NULL) {
                    obj->animBank = hugeAnimStruct.animBanks[0];
                }
            }
        }
        hugeAnimStruct._2D68 = (s16)charSlot;
        return 1;
    }

    highLevelSimulationFlag[0] = 0;
    return 0;
}

#undef characterFiles
#undef hugeAnimStruct
#define characterFiles (*(characterFiles_view_8001c920*)&characterFiles)
#define highLevelSimulationFlag (*(highLevelSimulationFlag_view_8001c920*)&highLevelSimulationFlag)
#define hugeAnimStruct (*(hugeAnimStruct_view_8001c920*)&hugeAnimStruct)

BOOL loadCharacterAnimation(int charID) {
    if (highLevelSimulationFlag[1] == 0) {
        if (lbl_803C6CF8.cancel.bytes[1] != 1) {
            goto fail;
        }
        highLevelSimulationFlag[1] = 1;
    }
    if (highLevelSimulationFlag[1] == 1) {
        int file;

        if (g_d_GameSettings.minigamesEnabled || g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            file = charID * 0x13 + 0x12;
        } else {
            file = charID * 0x13 + 5;
        }
        ARAMTransfer(&characterFiles[file], (s32)hugeAnimStruct.characterAnimBank, 0, 0);
        highLevelSimulationFlag[1] = 2;
    } else if (highLevelSimulationFlag[1] == 2 && lbl_803C6CF8.cancel.bytes[1] == 1) {
        ANIMGet(hugeAnimStruct.characterAnimBank);
        if (hugeAnimStruct.objects->animBank == NULL) {
            hugeAnimStruct.objects->animBank = hugeAnimStruct.characterAnimBank;
        }
        return TRUE;
    }
fail:
    highLevelSimulationFlag[0] = 0;
    return FALSE;
}

#undef characterFiles
#undef highLevelSimulationFlag
#undef hugeAnimStruct
#define inputParams (*(inputParams_view_8001cbd4*)&inputParams)
#define sceneLights (*(sceneLights_view_8001cbd4*)&sceneLights)

void setLightsForStadium(u8 stadium) {
    g_d_GameSettings._54 = stadium;
    loadStadiumLights(stadium);
    setLightDirection(&sceneLights[0]);
}

void setCustomLights(u8 (*lights)[10], int count) {
    int i;

    for (i = 0; i < count; i++) {
        unpackLightParams(lights[i], &sceneLights[i]);
    }
    setLightDirection(&sceneLights[0]);
}

void initStadiumLighting(void) {
    int stadium;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        stadium = g_d_GameSettings.StadiumID + 7;
    } else {
        stadium = g_d_GameSettings.StadiumID;
    }
    g_d_GameSettings._54 = stadium;
    loadStadiumLights(stadium);
    setLightDirection(&sceneLights[0]);
}

#undef inputParams
#undef sceneLights
#define hugeAnimStruct (*(hugeAnimStruct_view_8001ce74*)&hugeAnimStruct)

void initLightsFromStadiumParams(void) {
    StadiumLightInput* light = sceneLights.lights;

    applyStadiumLightParams();
    initStadiumLights(light);
}

void setupStadiumAndPropLights(void) {
    s32 i;

    setupStadiumLighting();

    if (hugeAnimStruct.propEntries != NULL) {
        for (i = 0; i < *(u16*)hugeAnimStruct.propEntries; i++) {
            storeActorDrawArgs((u8*)hugeAnimStruct.propEntries + i * 0x90 + 0x34, 4, hugeAnimStruct.lights[0],
                        hugeAnimStruct.lights[1], hugeAnimStruct.lights[2], hugeAnimStruct.lights[3]);
        }
    }
}

#undef hugeAnimStruct

void setCharacterCastsShadow(int index, int enable) {
    u8* obj = (u8*)hugeAnimStruct.objects[index];
    Actor* actor;

    if (obj == NULL) {
        return;
    }
    actor = hugeAnimStruct.actorTables[0]->entries[(s8)obj[0x255]].actor;
    if (enable != 0) {
        actor->unk98 |= 4;
    } else {
        actor->unk98 &= 0xFB;
    }
}

#define hugeAnimStruct (*(hugeAnimStruct_view_8001d0d0*)&hugeAnimStruct)

void applyUniformScaleToObject(f32 scale, int model) {
    CTRLSetScale((Control*)(hugeAnimStruct.models + model * 0x90 + 0x44), scale, scale, scale);
}

#undef hugeAnimStruct
#define hugeAnimStruct (*(hugeAnimStruct_view_8001d110*)&hugeAnimStruct)

void applyNonUniformScaleToObject(f32 x, f32 y, f32 z, int model) {
    CTRLSetScale((Control*)(hugeAnimStruct.models + model * 0x90 + 0x44), x, y, z);
}

#undef hugeAnimStruct
#define hugeAnimStruct (*(hugeAnimStruct_view_8001d148*)&hugeAnimStruct)

void baseballCTRLSetScale(f32 x, f32 y, f32 z, int model) {
    CTRLSetScale((Control*)(hugeAnimStruct.balls + model * 0x90 + 0x44), x, y, z);
}

#undef hugeAnimStruct
#define NO_BONE 0xFFFF
#define handItemFileBase (*(handItemFileBase_view_8001d180*)&handItemFileBase)

void setHandModelAttached(s32 playerIdx, s32 slot, BOOL attach) {
    HandOwner* owner;
    HandObject* obj = ((HandObject*)hugeAnimStruct.objects[playerIdx]);
    s32 boneID;
    Actor* actor;
    sBone* bone;
    Actor* src;
    s32 i;

    boneID = getHandBone(playerIdx, slot);
    if (boneID == NO_BONE) {
        return;
    }

    i = 0;
    do {
        actor = obj->actors[i];
        if (!attach) {
            if (actor != NULL && (bone = actor->boneArray[boneID]) != NULL) {
                bone->dispObj = NULL;
            }
        } else if (handItemFileBase[obj->charId] >= 0) {
            owner = obj->owner;
            if (owner != NULL) {
                bone = actor->boneArray[boneID];
                if (slot & 1) {
                    src = hugeAnimStruct.modelEntries[owner->oddSlotModel].actor;
                } else {
                    src = hugeAnimStruct.modelEntries[owner->evenSlotModel].actor;
                }
                if (src == NULL) {
                    return;
                }
                copyLastDispObj(bone, src);
                return;
            }
        }
    } while (i-- != 0);
}

#undef NO_BONE
#undef handItemFileBase

static inline void applyModelEffects(ModelLoadObject* obj, ActorObjectEntry* entry) {
    ModelOwner* current;
    StadiumModel* modelEntry;
    ModelOwner* owner;

    if (obj->effect != NULL) {
        applyMorphTrack((StadiumModel*)entry, obj->effect->file, (u8*)&obj->effect->control, -1);
    }
    owner = obj->owner;
    if (owner != NULL && owner->blocks[0]._04 != NULL && owner->blocks[1]._04 != NULL &&
        owner->_CC != 0) {
        s16 anim = obj->animId;

        if (anim >= 0x3A && anim <= 0x3C && obj->battingStance == 0) {
            modelEntry = (StadiumModel*)&hugeAnimStruct.modelEntries[owner->blocks[0].slot].actor;
            applyMorphTrack(modelEntry, owner->blocks[0].file, (u8*)&owner->blocks[1].control,
                        fn_80024C6C(obj, 0));

            /* The second file still comes from the original owner. */
            current = obj->owner;
            modelEntry = (StadiumModel*)&hugeAnimStruct.modelEntries[current->blocks[1].slot].actor;
            applyMorphTrack(modelEntry, owner->blocks[1].file, (u8*)&current->blocks[0].control,
                        fn_80024C6C(obj, 1));
        } else {
            modelEntry = (StadiumModel*)&hugeAnimStruct.modelEntries[owner->blocks[0].slot].actor;
            applyMorphTrack(modelEntry, owner->blocks[0].file, (u8*)&owner->blocks[0].control,
                        fn_80024C6C(obj, 1));
            owner = obj->owner;
            modelEntry = (StadiumModel*)&hugeAnimStruct.modelEntries[owner->blocks[1].slot].actor;
            applyMorphTrack(modelEntry, owner->blocks[1].file, (u8*)&owner->blocks[1].control,
                        fn_80024C6C(obj, 0));
        }
    }
}

static inline void updateModelControl(ModelLoadObject* obj) {
    f32 scale;
    MorphTrackState* secondControl;
    MorphTrackState* firstControl;
    MorphTrackState* effectControl;
    ActorObjectEntry* entry;

    entry = &hugeAnimStruct.actorTables[0]->entries[obj->actorSlot];
    if (obj->effect != NULL) {
        effectControl = &obj->effect->control;
    } else {
        effectControl = NULL;
    }
    if (obj->owner != NULL) {
        firstControl = &obj->owner->blocks[0].control;
        secondControl = &obj->owner->blocks[1].control;
    } else {
        firstControl = NULL;
        secondControl = NULL;
    }

    entry->applyControl = obj->_25D;
    CTRLSetRotation(&entry->control, RAD2DEG * obj->rotation.x, RAD2DEG * obj->rotation.y,
                    RAD2DEG * obj->rotation.z);
    scale = charSizeMultipliers[obj->charId][hugeAnimStruct._307A == 5];
    CTRLSetScale(&entry->control, scale, scale, scale);
    if (highLevelSimulationFlag[0] != 0) {
        entry->speed = 0.0f;
        entry->speedPending = TRUE;
        if (effectControl != NULL) {
            effectControl->active = FALSE;
        }
        if (firstControl != NULL) {
            firstControl->active = FALSE;
        }
        if (secondControl != NULL) {
            secondControl->active = FALSE;
        }
    } else if (obj->_26F != 0) {
        entry->speed = 0.0f;
        entry->speedPending = TRUE;
        obj->_26F = 0;
        if (effectControl != NULL) {
            effectControl->active = FALSE;
        }
        if (firstControl != NULL) {
            firstControl->active = FALSE;
        }
        if (secondControl != NULL) {
            secondControl->active = FALSE;
        }
    } else {
        entry->speed = obj->speed;
        entry->speedPending = TRUE;
        if (effectControl != NULL) {
            effectControl->f04 = obj->speed;
        }
        if (firstControl != NULL) {
            firstControl->f04 = obj->speed;
        }
        if (secondControl != NULL) {
            secondControl->f04 = obj->speed;
        }
        if (effectControl != NULL) {
            effectControl->active = TRUE;
        }
        if (firstControl != NULL) {
            firstControl->active = TRUE;
        }
        if (secondControl != NULL) {
            secondControl->active = TRUE;
        }
    }

}

void updateModelAnimations(void) {
    u32 changedMask;
    ModelLoadObject* obj;
    s32 i;
    Actor* actor;
    Vec point;
    Vec transformed;
    Mtx mtx;
    u8* item;

    if (hugeAnimStruct._307A != 0 && hugeAnimStruct._307C != 0) {
        if (lbl_80366158[0x28] != 0) {
            highLevelSimulationFlag[0] = 1;
        }
        advanceCharacterAnimations(&changedMask);
        updateSpecialCharacterParts();

        for (i = 0; i < hugeAnimStruct.actorTables[0]->count; i++) {
            hugeAnimStruct.actorTables[0]->entries[i].applyControl = 0;
        }

        for (i = 0; i < HUGE_ANIM_OBJECT_COUNT; i++) {
            ModelOwner* owner;
            ModelLoadObject* model = hugeAnimStruct.objectPtrs[i];

            if (model == NULL) {
                continue;
            }
            updateModelControl(model);
            if (model->_068 != 0) {
                if (model->effect != NULL) {
                    advanceMorphTrack((u8*)&model->effect->control);
                }
                owner = model->owner;
                if (owner != NULL && owner->blocks[0]._04 != NULL && owner->blocks[1]._04 != NULL &&
                    owner->_CC != 0) {
                    advanceMorphTrack((u8*)&owner->blocks[0].control);
                    advanceMorphTrack((u8*)&model->owner->blocks[1].control);
                }
            }
        }

        updateCharacterActors(hugeAnimStruct.actorTables[0]);

        for (i = 0; i < HUGE_ANIM_OBJECT_COUNT; i++) {
            ActorObjectEntry* entry;

            obj = hugeAnimStruct.objectPtrs[i];

            if (obj == NULL) {
                continue;
            }
            if (obj->_25D == 0) {
                continue;
            }
            entry = &hugeAnimStruct.actorTables[0]->entries[obj->actorSlot];
            actor = entry->actor;
            if ((actor->unk98 & 9) == 0) {
                continue;
            }
            if (actor != NULL) {
                point.x = point.y = point.z = 0.0f;
                ACTGetBoneMtx(actor, actor->unk84, mtx);
                PSMTXTransApply(mtx, mtx, obj->pos.x, obj->pos.y, obj->pos.z);
                PSMTXMultVec(mtx, &point, &point);
                transformed = point;
                addShadowBoundsPoint(transformed);
            }
            applyModelEffects(obj, entry);
        }

        if (hugeAnimStruct._307A == 2) {
            highLevelSimulationFlag[0] = 0;
            return;
        }
        highLevelSimulationFlag[0] = 0;
        if (hugeAnimStruct.starAnimRelated != 0) {
            u8* base = (u8*)hugeAnimStruct.starAnimRelated;

            if (base[0xEE] != 0) {
                advanceMorphTrack(HA(0x30A8));
                applyMorphTrack((StadiumModel*)((u8*)HA_U32(0x64) + 0x304), (void*)HA_U32(0x30C8), HA(0x30A8), -1);
            }
            if (((u8*)hugeAnimStruct.starAnimRelated)[0x116] != 0) {
                advanceMorphTrack(HA(0x3104));
                applyMorphTrack((StadiumModel*)((u8*)HA_U32(0x64) + 0x394), (void*)HA_U32(0x3124), HA(0x3104), -1);
            }
            for (i = 0; i < 25; i++) {
                item = (u8*)hugeAnimStruct.starAnimRelated + i * 0x28;
                if (i == 4) {
                    item[0x26] = 0;
                    hugeAnimStruct.actorTables[1]->entries[i].applyControl = item[0x26];
                }
                hugeAnimStruct.actorTables[1]->entries[i].applyControl = item[0x26] & 1;
                if (item[0x26] != 0) {
                    CTRLSetTranslation(&hugeAnimStruct.actorTables[1]->entries[i].control, *(f32*)(item + 4), *(f32*)(item + 8),
                                       *(f32*)(item + 0xC));
                    CTRLSetRotation(&hugeAnimStruct.actorTables[1]->entries[i].control, RAD2DEG * *(f32*)(item + 0x10),
                                    RAD2DEG * *(f32*)(item + 0x14), RAD2DEG * *(f32*)(item + 0x18));
                }
            }
            updateActorObjectTable(hugeAnimStruct.actorTables[1], (MtxPtr)((u8*)getDrawCamera(0) + 0x40));
        }
        if (hugeAnimStruct.actorCount != 0) {
            for (i = 0; i < hugeAnimStruct.actorCount; i++) {
                item = (u8*)hugeAnimStruct.actorEntries + i * 0x28;
                hugeAnimStruct.actorTables[2]->entries[i].applyControl = item[0x26] & 1;
                if (item[0x26] != 0) {
                    CTRLSetTranslation(&hugeAnimStruct.actorTables[2]->entries[i].control, *(f32*)(item + 4), *(f32*)(item + 8),
                                       *(f32*)(item + 0xC));
                    CTRLSetRotation(&hugeAnimStruct.actorTables[2]->entries[i].control, RAD2DEG * *(f32*)(item + 0x10),
                                    RAD2DEG * *(f32*)(item + 0x14), RAD2DEG * *(f32*)(item + 0x18));
                }
            }
            updateActorObjectTable(hugeAnimStruct.actorTables[2], (MtxPtr)((u8*)getDrawCamera(0) + 0x40));
        }
        if (HA_U32(0x3070) != 0) {
            ((void (*)(MtxPtr))HA_U32(0x3070))((MtxPtr)((u8*)getDrawCamera(0) + 0x40));
            HA_U32(0x3070) = 0;
        }
    }
}

void updateCharacterActors(ActorObjectTable* table) {
    Mtx trans;
    ActorObjectEntry* entry;
    u16 i;
    s32 viewIndex;
    s32 shift;
    MtxPtr view;
    u16 mode;
    ModelLoadObject* obj;
    Actor* actor;
    u8 mask;

    for (i = 0; i < table->count; i++) {
        obj = hugeAnimStruct.objectPtrs[i];
        if (obj != NULL && obj->_25D != 0) {
            entry = &hugeAnimStruct.actorTables[0]->entries[obj->actorSlot];
            if (entry->actor != NULL) {
                if (entry->animPending != 0) {
                    ACTSetAnimation(entry->actor, entry->anim, NULL, entry->seqNum, 0.0f, entry->blendTime);
                }
                if (entry->framePending != 0) {
                    setActorAnimFrame(entry->actor, entry->frame);
                }
                if (entry->speedPending != 0) {
                    ACTSetSpeed(entry->actor, entry->speed);
                }
                if (entry->boneParam & 2) {
                    updateBoneParam(entry->actor, (u8)(entry->boneParam & 1));
                }
                Set_FUN_800b2b6c((UnkB2B4C*)entry->actor, entry->unk68);
                if (entry->applyControl != 0) {
                    applyActorControl(entry);
                }
                for (mode = 0; mode < getScissorMode(); mode++) {
                    viewIndex = mode;
                    view = getDrawCamera(viewIndex)->view;
                    shift = mode * 3;
                    mask = ~(3 << shift);
                    if (hugeAnimStruct._307A == 5) {
                        entry->actor->unk98 = 1;
                    } else {
                        PSMTXTrans(trans, obj->pos.x, obj->pos.y, obj->pos.z);
                        PSMTXConcat(view, trans, trans);
                        actor = entry->actor;
                        actor->unk98 = (actor->unk98 & mask) |
                                       ((u8)fn_800B3C04(viewIndex, (StadiumModelNode*)actor, trans) << shift);
                    }
                }
                entry->animPending = 0;
                entry->framePending = 0;
                entry->speedPending = 0;
                entry->boneParam &= 1;
            }
        }
    }
}

void renderActorInView(Actor* actor, int group, MtxPtr camera, u8 numLights, ...) {
    va_list list;
    sBone* bone;

    if (actor->unk98 & (1 << (group * 3))) {
        if (actor->skinObject != NULL) {
            GXInvalidateVtxCache();
            va_start(list, numLights);
            if (actor->skHeader != NULL) {
                DOVARender(actor->skinObject, camera, numLights, &list);
            } else {
                DOVARenderSkin(actor->skinObject, camera, actor->skinMtxArray, actor->skinInvTransposeMtxArray, numLights, &list);
            }
            va_end(list);
        }

        for (bone = (sBone*)actor->drawPriorityList.Head; bone != NULL; bone = (sBone*)bone->drawPriorityLink.Next) {
            if (bone->dispObj != NULL) {
                DOSetWorldMatrix(bone->dispObj, bone->forwardMtx);
            }
            va_start(list, numLights);
            DOVARender(bone->dispObj, camera, numLights, &list);
            va_end(list);
        }
    }
}

void drawActorEntryInView(ActorObjectEntry* entry, int group, MtxPtr camera) {
    drawActorEntry(entry, group, camera);
}

void drawCharacterActors(ActorObjectTable* table, int group, MtxPtr camera) {
    ActorObjectEntry* entry;
    u8* obj;
    u16 i;
    u8 lightLevel = 0xFF;
    GXColor ambient = inputParams[g_d_GameSettings._54].ambient;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    for (i = 0; i < table->count; i++) {
        Mtx trans;

        obj = (u8*)hugeAnimStruct.objects[i];
        if (obj == NULL) {
            continue;
        }
        if (obj[0x25D] == 2) {
            continue;
        }
        entry = &hugeAnimStruct.actorTables[0]->entries[(s8)obj[0x255]];
        if (entry->actor == NULL) {
            continue;
        }
        if (entry->applyControl == 0) {
            continue;
        }
        if (lightLevel != obj[0x277]) {
            lightLevel = obj[0x277];
            if (0xFF - lightLevel != 0) {
                ambient.a = lightLevel;
                if (lightLevel == 0) {
                    continue;
                }
                adjustLightingParams(1, ambient);
            } else {
                adjustLightingParams(1, inputParams[g_d_GameSettings._54].ambient);
            }
        }
        PSMTXTrans(trans, *(f32*)(obj + 0x34), *(f32*)(obj + 0x38), *(f32*)(obj + 0x3C));
        PSMTXConcat(camera, trans, trans);
        DOSetTevSetupCallback(*(DOTevSetupCallback*)(obj + 0x5C));
        drawingActorObject = (u32)obj;
        drawActorEntryInView(entry, group, trans);
    }
    DOClearTevSetupCallback();
}

void setStadiumDrawHook(void (*func)(Mtx view, int flag, u32 pass)) {
    stadiumDrawHooks[drawBufferIndex] = func;
}

void clearStadiumDrawHooks(void) {
    stadiumDrawHooks[0] = NULL;
    stadiumDrawHooks[1] = NULL;
}

void drawActorsOffCenter(void) {
    ActorObjectEntry* entry;
    s32 i;
    Mtx44 proj;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    for (i = 0; i < hugeAnimStruct.actorTables[0]->count; i++) {
        u8* obj = (u8*)hugeAnimStruct.objects[i];
        f32 x;
        f32 y;

        if (obj == NULL) {
            continue;
        }
        entry = &hugeAnimStruct.actorTables[0]->entries[i];
        if (entry->actor == NULL) {
            continue;
        }
        if (entry->applyControl == 0) {
            continue;
        }
        x = *(f32*)(obj + 0x34) / 1280.0f;
        y = *(f32*)(obj + 0x38) / 1280.0f;
        C_MTXFrustum(proj, -0.175f + y, 0.175f + y, 0.25f + x, -0.25f + x, 1.0f, 512.0f);
        GXSetProjection(proj, GX_PERSPECTIVE);
        drawActorEntry(entry, 0, CAMERA_VIEW(0));
    }
}

static inline void initStadiumLightColor(void* light, GXColor color) {
    LITInitColor(light, &color);
}

static inline void applyStadiumLights(void) {
    s32 i;
    StadiumLightInput* light;
    Vec dir;

    light = sceneLights.lights;
    if (*HA(0x3085) != 0) {
        adjustLightingParams(inputParams[g_d_GameSettings._54].ambient.a != 0, inputParams[g_d_GameSettings._54].ambient);
        for (i = 0; i < 4; i++) {
            LITInitAttn(hugeAnimStruct.lights[i], 1.0f, 0.0f, 0.0f, 1.0f,
                        0.0f, 0.0f);
            LITInitPos(hugeAnimStruct.lights[i], light[i].pos.x, light[i].pos.y, light[i].pos.z);
            initStadiumLightColor(hugeAnimStruct.lights[i], light[i].color);
            dir.x = light[i].pos.x;
            dir.y = light[i].pos.y;
            dir.z = light[i].pos.z;
            PSVECNormalize(&dir, &dir);
            LITInitDir(hugeAnimStruct.lights[i], dir.x, dir.y, dir.z);
            LITXForm(hugeAnimStruct.lights[i], CAMERA_VIEW(0));
        }
    }
}

void drawScene3D(void) {
    int mode;
    ActorObjectEntry* overlay;

    GXSetCurrentGXThread();
    if (*HA(0x307A) != 0) {
        applyStadiumLights();
        mode = getScissorMode() - 1;
        do {
            setScissorAndProjection(mode);
            if (*HA(0x307A) == 3) {
                RUN_STADIUM_HOOK(mode, 0);
                RUN_AND_CLEAR_STADIUM_HOOK(mode);
                if (*(u16*)HA(0x3078) != 0) {
                    DRAW_OVERLAY_TABLE(overlay);
                }
                if (*HA(0x307E) != 0) {
                    setParticleViewMtx(CAMERA_VIEW(getCurrentDrawView()));
                    updateAndDrawParticles();
                }
            } else if (*HA(0x307A) == 5) {
                drawActorsOffCenter();
            } else if (*HA(0x307A) == 2) {
                GXSetZCompLoc(0);
                drawCharacterActors(hugeAnimStruct.actorTables[0], mode, CAMERA_VIEW(mode));
            } else if (*HA(0x307A) == 4) {
                drawCharacterActors(hugeAnimStruct.actorTables[0], mode, CAMERA_VIEW(mode));
                if (*(u16*)HA(0x3078) != 0) {
                    DRAW_OVERLAY_TABLE(overlay);
                }
                setParticleViewMtx(CAMERA_VIEW(getCurrentDrawView()));
                updateAndDrawParticles();
            } else if (*HA(0x307A) != 0) {
                RUN_STADIUM_HOOK(mode, 0);
                if (*HA(0x307C) != 0) {
                    drawCharacterActors(hugeAnimStruct.actorTables[0], mode, CAMERA_VIEW(mode));
                    drawActorObjectTable(hugeAnimStruct.actorTables[1], CAMERA_VIEW(mode));
                    if (*(u16*)HA(0x3078) != 0) {
                        DRAW_OVERLAY_TABLE(overlay);
                    }
                    if (HA_U32(0x3074) != 0) {
                        ((void (*)(MtxPtr))HA_U32(0x3074))(CAMERA_VIEW(mode));
                        HA_U32(0x3074) = 0;
                    }
                }
                RUN_AND_CLEAR_STADIUM_HOOK(mode);
                if (*HA(0x307E) != 0) {
                    setParticleViewMtx(CAMERA_VIEW(getCurrentDrawView()));
                    updateAndDrawParticles();
                }
            }
        } while (mode-- != 0);
        GXSetScissor(0, 0, 0x280, 0x1C0);
    } else {
        if (*HA(0x3088) != 0 && *HA(0x307E) != 0) {
            RUN_STADIUM_HOOK(0, 0);
            if (STADIUM_HOOK() != NULL) {
                STADIUM_HOOK()(CAMERA_VIEW(0), 1, 1);
                STADIUM_HOOK() = NULL;
            }
        }
        setParticleViewMtx(CAMERA_VIEW(getCurrentDrawView()));
        updateAndDrawParticles();
    }
}

void applyCharacterActorControls(void) {
    if (*HA(0x307A) != 0 && *HA(0x307A) != 3) {
        applyActorControls(hugeAnimStruct.actorTables[0]);
    }
}

#define hugeAnimStruct (*(hugeAnimStruct_view_8001f228*)&hugeAnimStruct)

void resetGameStadiumStateOnExit(void) {
    s32 i;
    s32 j;

    hugeAnimStruct._307A = 0;
    hugeAnimStruct._0004 = 0;
    hugeAnimStruct._0008 = 0;
    for (i = 0; i < 0x15; i++) {
        hugeAnimStruct._000C[i] = 0;
    }

    for (i = 0; i < 5; i++) {
        hugeAnimStruct._0060[i] = 0;
    }
    for (i = 0; i < STADIUM_POOL_COUNT; i++) {
        hugeAnimStruct.pool[i][0x25C] = 0;
        hugeAnimStruct.objects[i] = NULL;
    }

    for (i = 0; i < 3; i++) {
        hugeAnimStruct._2C84[i] = 0;
    }

    for (i = 0; i < 16; i++) {
        hugeAnimStruct._2C84[10 + i] = 0;
        for (j = 0; j < 4; j++) {
            *(s32*)(HA((u32)(i * 4)) + j * 0x14 + 0x2CEC) = 0;
        }
    }

    for (i = 0; i < STADIUM_POOL_COUNT; i++) {
        hugeAnimStruct._2D6A[i] = -1;
    }

    for (i = 0; i < 4; i++) {
        hugeAnimStruct._2D90[i] = 0;
    }

    hugeAnimStruct._307C = 0;
    hugeAnimStruct._3085 = 0;
    hugeAnimStruct._308C = 0;
    hugeAnimStruct._3087 = 0;
    hugeAnimStruct._3086 = 0;
    DrawShadows(0);
}

#undef hugeAnimStruct
#define hugeAnimStruct (*(hugeAnimStruct_view_8001f4c0*)&hugeAnimStruct)

void resetAnimObjects(void) {
    int i;

    for (i = 0; i < 13; i++) {
        AnimObject_8001f4c0* obj = &hugeAnimStruct.pool[i];

        obj->_25C = 0;
        obj->_25D = 0;
        obj->_4C = 0.5f;
        obj->_60 = 0;
        obj->animId = 0;
        obj->_64 = 0;
        obj->_6A = 0;
        obj->_25E = 1;
        obj->_268 = 0;
        obj->_273 = 0;
        obj->_274 = 0;
        obj->_278 = 0;
        obj->_5C = 0;
        obj->_34[0] = 0.0f;
        obj->_34[1] = 0.0f;
        obj->_34[2] = 0.0f;
        obj->_34[3] = 0.0f;
        obj->_34[4] = 0.0f;
        obj->_34[5] = 0.0f;
        obj->_70 = -1;
    }
    for (i = 0; i < 13; i++) {
        if (hugeAnimStruct.objects[i] != NULL) {
            hugeAnimStruct.objects[i]->_25C = 1;
        }
    }
    for (i = 0; i < BALL_MODEL_COUNT; i++) {
        hugeAnimStruct.ballModels[i].visible = FALSE;
        hugeAnimStruct.ballModels[i].pos.x = 0.0f;
        hugeAnimStruct.ballModels[i].pos.y = 0.0f;
        hugeAnimStruct.ballModels[i].pos.z = 0.0f;
        hugeAnimStruct.ballModels[i].rot.x = 0.0f;
        hugeAnimStruct.ballModels[i].rot.y = 0.0f;
        hugeAnimStruct.ballModels[i].rot.z = 0.0f;
    }
    hugeAnimStruct._3078 = 0;
}

#undef hugeAnimStruct
#define hugeAnimStruct (*(hugeAnimStruct_view_8001f5e8*)&hugeAnimStruct)

void initToyFieldProps(void) {
    enum { MODEL_COUNT = 1, EFFECT_COUNT = 30 };
    u32* archive;
    void* data;
    void* geo;
    void* tex;
    int i;
    s32 count;

    count = hugeAnimStruct.effectCount = EFFECT_COUNT;

    archive = hugeAnimStruct.archive;
    hugeAnimStruct.sources[0].data = (u8*)archive + archive[0];
    hugeAnimStruct.sources[0].geo = (u8*)archive + archive[1];
    hugeAnimStruct.sources[0].tex = (u8*)archive + archive[2];

    for (i = 0; i < MODEL_COUNT; i++) {
        data = hugeAnimStruct.sources[i].data;
        geo = hugeAnimStruct.sources[i].geo;
        tex = hugeAnimStruct.sources[i].tex;

        LoadActorLayout(data);
        convertGeometryAndSknHeader(geo, 0);
        haveActLayoutPointToGeoHeader(data, geo);
        convertTextureHeader(tex);
        UpdateTexturePalettePointers(geo, tex);
    }

    hugeAnimStruct.modelTable = ActorObjectInitTable(count);

    for (i = 0; i < EFFECT_COUNT; i++) {
        initActorObjectEntry(hugeAnimStruct.modelTable, i, i, hugeAnimStruct.sources[0].data, 0, 0);
        storeActorDrawArgs(&hugeAnimStruct.modelTable->entries[i], 4, hugeAnimStruct._AC[0], hugeAnimStruct._AC[1],
                           hugeAnimStruct._AC[2], hugeAnimStruct._AC[3]);
        CTRLSetTranslation(&hugeAnimStruct.modelTable->entries[i].control, 0.0f, 0.0f, 0.0f);
        CTRLSetRotation(&hugeAnimStruct.modelTable->entries[i].control, 0.0f, 0.0f, 0.0f);
    }

    hugeAnimStruct.effects = _OSAllocFromHeap(0x20, count * sizeof(PMEffect));
    for (i = 0; i < count; i++) {
        hugeAnimStruct.effects[i].pos.x = 0.0f;
        hugeAnimStruct.effects[i].pos.y = 0.0f;
        hugeAnimStruct.effects[i].pos.z = 0.0f;
        hugeAnimStruct.effects[i].rot.x = 0.0f;
        hugeAnimStruct.effects[i].rot.y = 0.0f;
        hugeAnimStruct.effects[i].rot.z = 0.0f;
        hugeAnimStruct.effects[i].visible = FALSE;
        hugeAnimStruct.effects[i].update = NULL;
    }
}

#undef hugeAnimStruct

static inline void setEntrySequence(ActorObjectEntry* entry, void* anim, int seq, f32 blend) {
    entry->anim = anim;
    entry->seqNum = seq;
    entry->frame = 0.0f;
    entry->animPending = TRUE;
    entry->speedPending = entry->framePending = (anim != NULL);
    entry->blendTime = blend;
}

void initBallModels(void) {
    void* geo;
    void* tex;
    u8 set;
    s32 i;
    void* layout;
    s32 idx;
    f32 zero;

    for (i = 0; i < 24; i++) {
        layout = (void*)OFFSET_TABLE[i * 3];
        geo = (void*)OFFSET_TABLE[i * 3 + 1];
        tex = (void*)OFFSET_TABLE[i * 3 + 2];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        if (i == 11) {
            tex = (void*)OFFSET_TABLE[0x80 / 4];
        } else {
            convertTextureHeader(tex);
        }
        UpdateTexturePalettePointers(geo, tex);
    }
    ANIMGet((void*)OFFSET_TABLE[0x120 / 4]);
    relocateMorphFile((void*)OFFSET_TABLE[0x130 / 4]);
    HA_U32(0x309C) = OFFSET_TABLE[0x134 / 4];
    bindMorphFile((void*)OFFSET_TABLE[0x130 / 4], HA(0x309C));
    selectMorphTrack(HA(0x309C), 0, 0);
    relocateMorphFile((void*)OFFSET_TABLE[0x138 / 4]);
    HA_U32(0x30F8) = OFFSET_TABLE[0x13C / 4];
    bindMorphFile((void*)OFFSET_TABLE[0x138 / 4], HA(0x30F8));
    selectMorphTrack(HA(0x30F8), 0, 0);

    HA_U32(0x64) = (u32)ActorObjectInitTable(BALL_MODEL_COUNT);
    for (i = 0; i < BALL_MODEL_COUNT; i++) {
        ActorObjectEntry* entry;

        idx = (set = ballModelFileSets[i]) * 3;
        layout = (void*)OFFSET_TABLE[idx];
        if (set < 16) {
            initActorObjectEntry((void*)HA_U32(0x64), (u16)i, (u16)i, layout, 0, 0);
        } else {
            initActorObjectEntry((void*)HA_U32(0x64), (u16)i, (u16)i, layout, OFFSET_TABLE[0x120 / 4], 0);
            entry = &((ActorObjectTable*)HA_U32(0x64))->entries[i];
            setEntrySequence(entry, entry->anim, 0, 0.0f);
            ACTSetAnimation(entry->actor, entry->anim, NULL, entry->seqNum, 0.0f, entry->blendTime);
            updateBoneParam(entry->actor, 0);
        }
        set = ballModelFileSets[i];
        if (set == 0 || set == 4 || (u8)(set - 7) <= 3 || (u8)(set - 12) <= 6 || set == 0x13) {
            storeActorDrawArgs(&((ActorObjectTable*)HA_U32(0x64))->entries[i], 4, HA_U32(0xAC), HA_U32(0xB0), HA_U32(0xB4),
                        HA_U32(0xB8));
        } else {
            storeActorDrawArgs(&((ActorObjectTable*)HA_U32(0x64))->entries[i], 0, 0, 0, 0);
        }
        CTRLSetTranslation(&((ActorObjectTable*)HA_U32(0x64))->entries[i].control, 0.0f, 0.0f,
                           0.0f);
        CTRLSetRotation(&((ActorObjectTable*)HA_U32(0x64))->entries[i].control, 0.0f, 0.0f,
                        0.0f);
        if (i == 5) {
            bindMorphTracksToActor((void*)HA_U32(0x30C8), &((ActorObjectTable*)HA_U32(0x64))->entries[i]);
        } else if (i == 6) {
            bindMorphTracksToActor((void*)HA_U32(0x3124), &((ActorObjectTable*)HA_U32(0x64))->entries[i]);
        }
    }

    HA_U32(0x2D90) = (u32)_OSAllocFromHeap(0x20, BALL_MODEL_COUNT * 0x28);
    zero = 0.0f;
    for (i = 0; i < BALL_MODEL_COUNT; i++) {
        *(f32*)((u8*)HA_U32(0x2D90) + i * 0x28 + 4) = zero;
        *(f32*)((u8*)HA_U32(0x2D90) + i * 0x28 + 8) = zero;
        *(f32*)((u8*)HA_U32(0x2D90) + i * 0x28 + 0xC) = zero;
        *(f32*)((u8*)HA_U32(0x2D90) + i * 0x28 + 0x10) = zero;
        *(f32*)((u8*)HA_U32(0x2D90) + i * 0x28 + 0x14) = zero;
        *(f32*)((u8*)HA_U32(0x2D90) + i * 0x28 + 0x18) = zero;
        ((u8*)HA_U32(0x2D90))[i * 0x28 + 0x26] = 0;
        *(u32*)((u8*)HA_U32(0x2D90) + i * 0x28) = 0;
    }
}

void initMirrorBoneMap(MirrorBoneOwner* owner) {
    s32 i;
    u16(*pairs)[2];

    for (i = 0; i < SHORT_TABLE_COUNT; i++) {
        owner->order[i] = i;
    }

    swapMirrorPairsNonEmpty(owner, mirrorBonePairs);

    switch (owner->charId) {
    case CHAR_ID_PARATROOPA_RED:
    case CHAR_ID_PARATROOPA_GREEN:
        pairs = paratroopaMirrorPairs;
        break;
    case CHAR_ID_PARAGOOMBA:
        pairs = paragoombaMirrorPairs;
        break;
    case CHAR_ID_BIRDO:
        pairs = birdoMirrorPairs;
        break;
    case CHAR_ID_SHYGUY_RED:
    case CHAR_ID_SHYGUY_BLUE:
    case CHAR_ID_SHYGUY_YELLOW:
    case CHAR_ID_SHYGUY_GREEN:
    case CHAR_ID_SHYGUY_BLACK:
        pairs = shyGuyMirrorPairs;
        break;
    default:
        pairs = NULL;
        break;
    }

    if (pairs != NULL) {
        swapMirrorPairs(owner, pairs);
    }
}

void characterDrawCallback(u8* obj) {
    if (*(void**)(obj + 0x70) != NULL) {
        setLITLightPtr(*(void**)(obj + 0x70));
    }
}

