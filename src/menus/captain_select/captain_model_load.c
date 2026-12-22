#include "menus/captain_select/captain_model_load.h"
#include "main/challenge/unlocks.h"
#include "menus/captain_select/captain_select.h"
#include "menus/system/yd_step.h"
#define REP_HEADER_DATA_FN getRepHeaderData_captainModelLoad
#include "header_rep_data.h"
#include "menus/system/debug_menu_text.h"
#include "static/UnknownHomes_Static.h"
#include "menus/system/menu_screen.h"
#define SQRT2_LINKAGE static
#include "game/UnknownHomes_Game.h"
#include "main/system/scene_task_list.h"
#include "main/model/File_0x800bdd74.h"
#include "main/file/dvd_cancel.h"
#include "main/system/memory_stack.h"
#include "main/model/actor_util.h"
#include "main/model/File_0x8001d180.h"
#include "main/model/File_0x8001fc4c.h"
#include "main/model/actor_array.h"
#include "main/model/File_0x800bd478.h"
#include "main/model/actor_object.h"
#include "main/model/File_0x800bda94.h"
#include "main/graphics/texture_header.h"
#include "main/model/objinit.h"
#include "C3/skinning.h"
#include "main/file/dvdsys.h"
#include "C3/actor.h"
#include "C3/actor/act.h"
#include "C3/actor/actorAnim.h"
#include "C3/control.h"
#include "C3/anim.h"
#include "C3/geoPalette/geoPalette.h"
#include "C3/geoPalette/DisplayObject.h"
#include "Dolphin/mtx.h"
#include "Dolphin/GX/GXPixel.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXTransform.h"
#include "Dolphin/stl.h"
#include "menus/character_select/css_work.h"
#include "menus/captain_select/captain_state.h"

#define CAP_MODEL_COUNT 13
#define BONE_SLOT_NONE 0xFFFF

typedef struct {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 sizeFlags; // low 28 bits: size of the file
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0C;
} ModelFileEntry; // size: 0x10

typedef struct {
    /* 0x00 */ CapBuffer bufs[2];
    /* 0xC8 */ u32 _C8;
    /* 0xCC */ u8 _CC;
    /* 0xCD */ u8 _CD;
    /* 0xCE */ u8 _CE;
    /* 0xCF */ s8 _CF;
    /* 0xD0 */ s8 _D0;
    /* 0xD1 */ s8 _D1;
    /* 0xD2 */ u8 _D2[2];
} CapEntry; // size: 0xD4

/* One loaded captain model. */
typedef struct {
    /* 0x000 */ void *actor;
    /* 0x004 */ u8 _004[4];
    /* 0x008 */ u32 *files;
    /* 0x00C */ u8 _00C[4];
    /* 0x010 */ void *_10[6];
    /* 0x028 */ u8 _028[4];
    /* 0x02C */ u8 *_2C;
    /* 0x030 */ CapEntry *entry;
    /* 0x034 */ f32 _34;
    /* 0x038 */ f32 _38;
    /* 0x03C */ f32 _3C;
    /* 0x040 */ f32 _40;
    /* 0x044 */ f32 _44;
    /* 0x048 */ f32 _48;
    /* 0x04C */ f32 _4C;
    /* 0x050 */ u8 _050[0x62 - 0x50];
    /* 0x062 */ s16 _62;
    /* 0x064 */ u8 _064[4];
    /* 0x068 */ s16 _68;
    /* 0x06A */ u8 _06A[0x162 - 0x6A];
    /* 0x162 */ u16 boneSlots[0x32];
    /* 0x1C6 */ u8 _1C6[0x252 - 0x1C6];
    /* 0x252 */ E(s8, CHAR_ID) charID;
    /* 0x253 */ u8 _253;
    /* 0x254 */ u8 _254;
    /* 0x255 */ s8 entryIdx;
    /* 0x256 */ u8 _256[0x25C - 0x256];
    /* 0x25C */ u8 _25C;
    /* 0x25D */ u8 visible;
    /* 0x25E */ u8 _25E[0x265 - 0x25E];
    /* 0x265 */ u8 _265;
    /* 0x266 */ u8 _266[0x268 - 0x266];
    /* 0x268 */ u8 _268;
    /* 0x269 */ u8 _269[3];
    /* 0x26C */ u8 _26C;
    /* 0x26D */ u8 _26D[0x27C - 0x26D];
} CapSlot; // size: 0x27C

/* Scene state of the load-screen tasks; shares the DrawingSceneStruct header. */
typedef struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
    /* 0x12 */ u8 _12[2];
    /* 0x14 */ CapSlot *slot;
    /* 0x18 */ E(s8, CHAR_ID) charIDs[CAP_PORT_COUNT];
    /* 0x1C */ u8 stage;
    /* 0x1D */ u8 step;
    /* 0x1E */ u8 index;
    /* 0x1F */ u8 _1F;
    /* 0x20 */ u8 showOnLoad;
    /* 0x21 */ u8 loadStep;
} CapLoadTask;

#define HUGE_ANIM_OBJECT_T CapSlot
#define HUGE_ANIM_RECORD_T CapEntry
#include "HugeAnimStruct.h"
#include "main/file/assets.h"
extern CapSelectState capSelectState;
extern CaptainLoadFlags captainLoadFlags;
extern CaptainSelectCamera captainSelectCamera;
static u8 lbl_2_bss_1230[0x368];
static u8 *captainHandPoseFileBuffer;
static u8 *captainHandFileBuffer;
static CapLoadTask *captainLoadQueueTask;
static u8 lbl_2_bss_1220[4];
CapBuffer captainHandPoseBuffers[CAP_PORT_COUNT];

extern ModelFileEntry CharacterHandFiles[];
extern ModelFileEntry HandPoseEventSetFiles[];

DebugMenuText debugMenuText_captainModelLoad = {
    { "BAT FIRST", "BAT LAST" },
    "FL",
    "PC",
    { "RR", "RL", "LR", "LL" },
    { "OFF", "ON" },
    { "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET" },
    { "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>" },
    { 0x0000FF0F, 0x0000880F, 0x00000FFF, 0x0000088F, 0x0000F0FF, 0x0000808F, 0x0000F00F, 0x0000800F },
    { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 },
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7, 0, 0, 0 },
};

/* Read by captain_select.c. */
f32 captainSelectCameraStart[3] = { 0.8f, -1.1f, -4.9f };

/* Captain-select model positions, one per team (read by captain_select.c). */
f32 captainModelScreenOffsets[2][3] = {
    { -225.0f, -35.0f, 0.0f },
    { 95.0f, -35.0f, 0.0f },
};

/* Unreferenced: u16 and u8 index tables followed by f32 scales (0.7, 0.4, ...). */
u32 lbl_2_data_2110[0xC3] = {
    0x00160010, 0x00170011, 0x00180012, 0x00190013, 0x001A0014, 0x001B0015,
    0x0020001C, 0x0021001D, 0x0022001E, 0x0023001F, 0x00260025, 0x00280027,
    0x003D003C, 0xFFFF0000, 0x004A004B, 0xFFFF0000, 0x002F0034, 0x00300035,
    0x00310036, 0x00320037, 0x00330038, 0xFFFF0000, 0x00410047, 0x00420048,
    0x00430049, 0x0044004A, 0x0045004B, 0x0046004C, 0xFFFF0000, 0x002F0034,
    0xFFFF0000, 0x00000001, 0x00020003, 0x00040005, 0x00060007, 0x00080009,
    0x000E000F, 0x000D000C, 0x000B000A, 0x00160017, 0x00180019, 0x001A001B,
    0x00100011, 0x00120013, 0x00140015, 0x00200021, 0x00220023, 0x001C001D,
    0x001E001F, 0x00240026, 0x00250028, 0x00270029, 0x002A002B, 0x002C002D,
    0x002E002F, 0x00300031, 0x00320033, 0x00340035, 0x00360037, 0x00380039,
    0x003A003B, 0x003D003C, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00010203, 0x04050607, 0x08090A0B, 0x0C0D000E, 0x0F101112, 0x13141516,
    0x17000000, 0x00000000, 0x00000000, 0x00000000, 0x00000100, 0x00000000,
    0x01000000, 0x01010101, 0x00000000, 0x00000000, 0x00010000, 0x00000101,
    0x00000000, 0x00000000, 0x01010000, 0x3F333333, 0x3F333333, 0x3F333333,
    0x3F333333, 0x3F333333, 0x3F333333, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3E800000, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3E800000, 0x3E99999A, 0x3E99999A, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3E99999A, 0x3E99999A, 0x3E99999A, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3E4CCCCD, 0x3E4CCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
    0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD,
};

/* One Captain Select model per character, indexed by CHAR_ID. */
ModelFileEntry CharacterCaptainSelectModelFiles[NUM_CHOOSABLE_CHARACTERS] = {
    { ASSET_PROP_CAPTAIN_SELECT_MARIO },
    { ASSET_PROP_CAPTAIN_SELECT_LUIGI },
    { ASSET_PROP_CAPTAIN_SELECT_DONKEY_KONG },
    { ASSET_PROP_CAPTAIN_SELECT_DIDDY_KONG },
    { ASSET_PROP_CAPTAIN_SELECT_PEACH },
    { ASSET_PROP_CAPTAIN_SELECT_DAISY },
    { ASSET_PROP_CAPTAIN_SELECT_YOSHI },
    { ASSET_PROP_CAPTAIN_SELECT_BABY_MARIO },
    { ASSET_PROP_CAPTAIN_SELECT_BABY_LUIGI },
    { ASSET_PROP_CAPTAIN_SELECT_BOWSER },
    { ASSET_PROP_CAPTAIN_SELECT_WARIO },
    { ASSET_PROP_CAPTAIN_SELECT_WALUIGI },
    { ASSET_PROP_CAPTAIN_SELECT_KOOPA_TROOPA_GREEN },
    { ASSET_PROP_CAPTAIN_SELECT_TOAD_RED },
    { ASSET_PROP_CAPTAIN_SELECT_BOO },
    { ASSET_PROP_CAPTAIN_SELECT_TOADETTE },
    { ASSET_PROP_CAPTAIN_SELECT_SHY_GUY_RED },
    { ASSET_PROP_CAPTAIN_SELECT_BIRDO },
    { ASSET_PROP_CAPTAIN_SELECT_MONTY_MOLE },
    { ASSET_PROP_CAPTAIN_SELECT_BOWSER_JR },
    { ASSET_PROP_CAPTAIN_SELECT_PARATROOPA_RED },
    { ASSET_PROP_CAPTAIN_SELECT_PIANTA_BLUE },
    { ASSET_PROP_CAPTAIN_SELECT_PIANTA_RED },
    { ASSET_PROP_CAPTAIN_SELECT_PIANTA_YELLOW },
    { ASSET_PROP_CAPTAIN_SELECT_NOKI_BLUE },
    { ASSET_PROP_CAPTAIN_SELECT_NOKI_RED },
    { ASSET_PROP_CAPTAIN_SELECT_NOKI_GREEN },
    { ASSET_PROP_CAPTAIN_SELECT_HAMMER_BRO },
    { ASSET_PROP_CAPTAIN_SELECT_TOADSWORTH },
    { ASSET_PROP_CAPTAIN_SELECT_TOAD_BLUE },
    { ASSET_PROP_CAPTAIN_SELECT_TOAD_YELLOW },
    { ASSET_PROP_CAPTAIN_SELECT_TOAD_GREEN },
    { ASSET_PROP_CAPTAIN_SELECT_TOAD_PURPLE },
    { ASSET_PROP_CAPTAIN_SELECT_MAGIKOOPA_BLUE },
    { ASSET_PROP_CAPTAIN_SELECT_MAGIKOOPA_RED },
    { ASSET_PROP_CAPTAIN_SELECT_MAGIKOOPA_GREEN },
    { ASSET_PROP_CAPTAIN_SELECT_MAGIKOOPA_YELLOW },
    { ASSET_PROP_CAPTAIN_SELECT_KING_BOO },
    { ASSET_PROP_CAPTAIN_SELECT_PETEY_PIRANHA },
    { ASSET_PROP_CAPTAIN_SELECT_DIXIE_KONG },
    { ASSET_PROP_CAPTAIN_SELECT_GOOMBA },
    { ASSET_PROP_CAPTAIN_SELECT_PARAGOOMBA },
    { ASSET_PROP_CAPTAIN_SELECT_KOOPA_TROOPA_RED },
    { ASSET_PROP_CAPTAIN_SELECT_PARATROOPA_GREEN },
    { ASSET_PROP_CAPTAIN_SELECT_SHY_GUY_BLUE },
    { ASSET_PROP_CAPTAIN_SELECT_SHY_GUY_YELLOW },
    { ASSET_PROP_CAPTAIN_SELECT_SHY_GUY_GREEN },
    { ASSET_PROP_CAPTAIN_SELECT_SHY_GUY_BLACK },
    { ASSET_PROP_CAPTAIN_SELECT_DRY_BONES_GRAY },
    { ASSET_PROP_CAPTAIN_SELECT_DRY_BONES_GREEN },
    { ASSET_PROP_CAPTAIN_SELECT_DRY_BONES_RED },
    { ASSET_PROP_CAPTAIN_SELECT_DRY_BONES_BLUE },
    { ASSET_PROP_CAPTAIN_SELECT_FIRE_BRO },
    { ASSET_PROP_CAPTAIN_SELECT_BOOMERANG_BRO },
};

ModelFileEntry *captainHandModelFiles = CharacterHandFiles;
ModelFileEntry *captainHandPoseFiles[3] = { HandPoseEventSetFiles, (ModelFileEntry *)1, (ModelFileEntry *)1 };
s32 captainHandPartFileIndexes[2] = { 0x0506090B, 0x07080A0C };
u8 captainAnimHandSeqs[4] = { 0, 1, 2, 0 };
extern MenuCursors menuCursors;
extern menuControlStruct *menuControlVariables;
extern u8 challengeCaptainCharIDArray[12];

extern GameSetUpStep gameSetUpStep;

void *getAnimObjectActor(void *obj);
void fn_800B2C08(void *actor, u16 arg1);
void ACTShareBoneDisplayObject(void *actor, u16 boneIdx, s32 arg2, s32 arg3);
void fn_800126EC(void *buf, void *tex, s32 *arg);
void fn_80014990(s32 idx, void *file0, void *file1);
void fn_800638B4(void *slot, void *entry);
void fn_8004B7B4(void *slot, void *entry);
void fn_80014204(s32 count);
void *initObjectBuffers(void);

void captainSelectLoad_drawPreviews(ActorObjectTable *table, Mtx cam);
void captainSelectLoad_applyVisibleActorAnims(ActorObjectTable *table);
void captainSelectLoad_applyActorAnims(ActorObjectTable *table);
void captainSelectLoad_allocModelFileBuffers(void);
void captainSelectLoad_allocHandPoseBuffers(void);
void captainSelectLoad_allocHandFileBuffers(void);
void captainSelectLoad_initHandRecord(u8 idx);
void captainSelectLoad_clearModelFiles(void);
void captainSelectLoad_setActorLight(ActorObjectEntry *entry);
void captainSelectLoad_loadQueuedModelsTask(void);
void captainSelectLoad_loadInitialModelsTask(void);
void captainSelectLoad_drawTask(void);
BOOL captainSelectLoad_queuePort(s32 port);
void captainSelectLoad_transferModel(CapLoadTask *task);
void captainSelectLoad_initModelBuffers(void);
void captainSelectLoad_setupModel(u8 idx);
void captainSelectLoad_resetModelSlots(void);
void captainSelectLoad_checkModelAnimsSettled(void);
void captainSelectLoad_playModelAnim(s32 idx, s32 anim, u8 loop, s8 val, s16 frameScale, s32 unused, u8 speedDiv);
void captainSelect_setModelVisible(int idx, int flag);
u8 captainSelect_isModelVisible(int idx);
u8 captainSelect_getShowModelOnLoad(int port);
void captainSelectLoad_updateModels(void);

#define TASK ((CapLoadTask *)currentDrawingItem)

// .text:0x0001937C size:0x140 mapped:0x80658410
void captainSelectLoad_drawPreviews(ActorObjectTable *table, Mtx cam) {
    Mtx44 proj;
    u16 i;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    for (i = 0; i < table->count; i++) {
        CapSlot *obj = hugeAnimStruct.objectPtrs[i];
        if (obj != NULL) {
            ActorObjectEntry *e = &table->entries[i];
            if (e->actor != NULL && e->applyControl != 0) {
                f32 w = obj->_34 / 1280.0f;
                f32 h = obj->_38 / 1280.0f;
                C_MTXFrustum(proj, -0.175f + h, 0.175f + h, 0.25f + w, -0.25f + w, 1.0f, 512.0f);
                GXSetProjection(proj, GX_PERSPECTIVE);
                sknRelated(e, cam);
            }
        }
    }
}

// .text:0x00019224 size:0x158 mapped:0x806582B8
void captainSelectLoad_applyVisibleActorAnims(ActorObjectTable *table) {
    int i;

    for (i = 0; (u16)i < table->count; i++) {
        CapSlot *obj = hugeAnimStruct.objectPtrs[(u16)i];
        if (obj != NULL && obj->visible != 0) {
            ActorObjectEntry *e = &table->entries[(u16)i];
            u8 bp;
            if (e->actor != NULL) {
                if (e->animPending != 0) {
                    ACTSetAnimation(e->actor, e->anim, NULL, e->seqNum, 0.0f, e->blendTime);
                }
                if (e->framePending != 0) {
                    setActorAnimFrame(e->actor, e->frame);
                }
                if (e->speedPending != 0) {
                    ACTSetSpeed(e->actor, e->speed);
                }
                bp = e->boneParam;
                if (bp & 2) {
                    updateBoneParam(e->actor, (u8)(bp & 1));
                }
                Set_FUN_800b2b6c((UnkB2B4C *)e->actor, e->unk68);
                if (e->applyControl != 0) {
                    fn_800BDA24(e);
                }
                e->actor->unk98 = 1;
                e->animPending = 0;
                e->framePending = 0;
                e->speedPending = 0;
                e->boneParam &= 1;
            }
        }
    }
}

// .text:0x000190DC size:0x148 mapped:0x80658170
void captainSelectLoad_applyActorAnims(ActorObjectTable *table) {
    int i;
    u16 idx;

    for (i = 0; (u16)i < table->count; i++) {
        idx = i;
        if ((*(u8**)&hugeAnimStruct.actorEntries) + idx * 0x28 != NULL) {
            ActorObjectEntry *e = &table->entries[idx];
            u8 bp;
            if (e->actor != NULL) {
                if (e->animPending != 0) {
                    ACTSetAnimation(e->actor, e->anim, NULL, e->seqNum, 0.0f, e->blendTime);
                }
                if (e->framePending != 0) {
                    setActorAnimFrame(e->actor, e->frame);
                }
                if (e->speedPending != 0) {
                    ACTSetSpeed(e->actor, e->speed);
                }
                bp = e->boneParam;
                if (bp & 2) {
                    updateBoneParam(e->actor, (u8)(bp & 1));
                }
                Set_FUN_800b2b6c((UnkB2B4C *)e->actor, e->unk68);
                if (e->applyControl != 0) {
                    fn_800BDA24(e);
                }
                e->actor->unk98 = 1;
                e->animPending = 0;
                e->framePending = 0;
                e->speedPending = 0;
                e->boneParam &= 1;
            }
        }
    }
}

// .text:0x000190B8 size:0x24 mapped:0x8065814C
void captainSelectLoad_setActorLight(ActorObjectEntry *entry) {
    setLITLightPtr((void *)entry->drawArgs[0]);
}

// .text:0x00018FBC size:0xFC mapped:0x80658050
void captainSelectLoadScreen(void) {
    DrawingSceneStruct *task = insertSceneTask(captainSelectLoad_drawTask, 0x6000);
    int i;

    capSelectState.initialModelsLoaded = 0;
    capSelectState.modelLoaderIdle = TRUE;
    if (Static_Stats_Tables._4700[1] == 0) {
        for (i = 0; i < capSelectState.modelSlotCount; i++) {
            capSelectState.loadingSlot[i] = -1;
        }
        ((CapLoadTask *)task)->stage = 0;
    } else {
        for (i = 0; i < capSelectState.modelSlotCount; i++) {
            capSelectState.modelLoadRequested[i] = FALSE;
        }
        ((CapLoadTask *)task)->stage = 0;
    }
    capSelectState.loadQueueHead = 0;
    capSelectState.loadQueueTail = 0;
    if (capSelectState.loadQueueHead < 10) {
        capSelectState.loadQueue[0] = -1;
        capSelectState.loadQueue[1] = -1;
        capSelectState.loadQueue[2] = -1;
        capSelectState.loadQueue[3] = -1;
        capSelectState.loadQueue[4] = -1;
        capSelectState.loadQueue[5] = -1;
        capSelectState.loadQueue[6] = -1;
        capSelectState.loadQueue[7] = -1;
        capSelectState.loadQueue[8] = -1;
        capSelectState.loadQueue[9] = -1;
    }
}

// .text:0x000188EC size:0x6D0 mapped:0x80657980
void captainSelectLoad_drawTask(void) {
    CapLoadTask *task = TASK;
    CapLoadTask *t;
    s32 i;

    hugeAnimStruct._307A = 0;
    hugeAnimStruct._307C = 0;
    switch (task->stage) {
    case 0:
        captainSelect_loadLights();
        captainSelect_setupCameraProjection();
        captainSelectLoad_initModelBuffers();
        captainSelectLoad_resetModelSlots();
        task->stage++;
        break;
    case 1:
        t = (CapLoadTask *)insertSceneTask(captainSelectLoad_loadInitialModelsTask, 0);
        t->step = 0;
        t->_1F = 0;
        t->index = 0;
        task->stage++;
        break;
    case 2:
        if (captainLoadFlags.leaving != 0) {
            for (i = 0; i < capSelectState.modelSlotCount; i++) {
                if (capSelectState.modelAnimSettled[i] == 0) {
                    goto notDone;
                }
            }
            for (i = 0; i < capSelectState.modelSlotCount; i++) {
                hugeAnimStruct.objectPtrs[i] = NULL;
            }
            removeCurrentDrawingItem();
            break;
        }
    notDone:
        if (capSelectState.initialModelsLoaded != 0) {
            captainSelectLoad_updateModels();
        }
        break;
    }
}

// .text:0x00018748 size:0x1A4 mapped:0x806577DC
void captainSelectLoad_loadInitialModelsTask(void) {
    CapLoadTask *task = TASK;
    int i;

    switch (task->step) {
    case 0:
        for (i = 0; i < capSelectState.modelSlotCount; i++) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                task->charIDs[i] = (&challengeCaptainCharIDArray[superstarUnlocked[UNLOCK_CHALLENGE_BOWSER] * 6])[menuCursors.captain[task->index]];
            } else {
                task->charIDs[i] = mapCaptainCursorPositionToCharID[menuCursors.captain[task->index]];
            }
            if (task->index == 2) {
                task->index = 0;
            }
        }
        task->_10 = 0;
        task->loadStep = 0;
        task->step++;
    case 1:
        captainSelectLoad_transferModel(task);
        if (capSelectState.modelLoadDone != 0) {
            capSelectState.modelLoadDone = FALSE;
            capSelectState._32 = 0;
            task->loadStep = 0;
            task->_10 = 0;
            task->index++;
            if (task->index >= capSelectState.modelSlotCount) {
                task->index = 0;
                task->step = 0;
                capSelectState.initialModelsLoaded = 1;
                removeCurrentDrawingItem();
            } else {
                task->step = 0;
            }
        } else if (captainLoadFlags.leaving != 0) {
            task->index = 0;
            task->step = 0;
            removeCurrentDrawingItem();
        }
        break;
    }
}

// .text:0x00018650 size:0xF8 mapped:0x806576E4
BOOL captainSelectLoad_queuePort(s32 port) {
    int head = ((s8)capSelectState.loadQueueHead + 1) % 10;

    if (head != (s8)capSelectState.loadQueueTail) {
        if (captainLoadQueueTask == NULL) {
            if ((captainLoadQueueTask = (CapLoadTask *)insertSceneTask(captainSelectLoad_loadQueuedModelsTask, 0xFFFF)) != NULL) {
                captainLoadQueueTask->stage = 0;
                captainLoadQueueTask->step = 0;
            } else {
                return FALSE;
            }
        }
        capSelectState.loadQueue[(s8)capSelectState.loadQueueHead] = port;
        capSelectState.loadQueueHead = head;
        capSelectState.modelLoadQueued[port] = 1;
        return TRUE;
    }
    return FALSE;
}

// .text:0x00018398 size:0x2B8 mapped:0x8065742C
void captainSelectLoad_loadQueuedModelsTask(void) {
    CapLoadTask *task = TASK;
    u8 gameMode;
    u8 mode;

    switch (task->step) {
    case 0: {
        s8 port = capSelectState.loadQueue[(s8)capSelectState.loadQueueTail];
        if (port == -1) {
            capSelectState.modelLoadDone = FALSE;
            capSelectState.modelLoaderIdle = TRUE;
            capSelectState.modelLoadBusy = FALSE;
            capSelectState._32 = 0;
            captainLoadQueueTask = NULL;
            removeCurrentDrawingItem();
            break;
        }
        task->index = port;
        capSelectState.loadQueue[(s8)capSelectState.loadQueueTail] = -1;
        capSelectState.loadQueueTail = ((s8)capSelectState.loadQueueTail + 1) % 10;
        capSelectState.modelLoadBusy = TRUE;
        capSelectState.modelLoaderIdle = FALSE;
        capSelectState.loadingSlot[task->index] = task->index;
        task->step = 1;
        task->_10 = 0;
        gameMode = g_d_GameSettings.GameModeSelected;
        mode = Static_Stats_Tables._4744[0x11];
        if (mode == 0) {
            if (gameMode == GAME_TYPE_CHALLENGE) {
                task->charIDs[task->index] = (&challengeCaptainCharIDArray[superstarUnlocked[UNLOCK_CHALLENGE_BOWSER] * 6])[menuCursors.captain[(u8)task->index]];
            } else {
                task->charIDs[task->index] = mapCaptainCursorPositionToCharID[menuCursors.captain[(u8)task->index]];
            }
            if (task->index == 2) {
                task->index = 0;
            }
        } else if (mode == 1) {
            int idx = task->index;

            switch (idx) {
            case 0:
            case 1:
                task->charIDs[idx] = inMemRoster[idx][menuCursors._28[2 + idx] - (idx * 11 + 2)].stats.CharID;
                break;
            case 2:
            case 3:
                task->charIDs[idx] = menuCursors.captain[2 + idx];
                break;
            }
        }
    }
    case 1:
        captainSelectLoad_transferModel(task);
        if (captainLoadFlags.leaving != 0 && captainLoadFlags.loading == 0) {
            capSelectState.modelLoadDone = FALSE;
            capSelectState.modelLoaderIdle = TRUE;
            capSelectState.modelLoadBusy = FALSE;
            capSelectState._32 = 0;
            captainLoadQueueTask = NULL;
            task->step = 0;
            removeCurrentDrawingItem();
        } else if (capSelectState.modelLoadDone != 0) {
            capSelectState.modelLoadDone = FALSE;
            capSelectState.modelLoadBusy = FALSE;
            task->step = 0;
        }
        break;
    }
}

// .text:0x00018148 size:0x250 mapped:0x806571DC
void captainSelectLoad_transferModel(CapLoadTask *task) {
    switch (task->loadStep) {
    case 0:
        task->slot = &hugeAnimStruct.poolObjects[task->index];
        task->slot->charID = task->charIDs[task->index];
        task->showOnLoad = capSelectState.showModelOnLoad[task->index];
        hugeAnimStruct.poolObjects[task->index].visible = 0;
        task->slot->_68 = -1;
        captainLoadFlags.loading = 1;
        task->loadStep++;
        break;
    case 1:
        ARAMTransfer(&CharacterCaptainSelectModelFiles[(s8)task->charIDs[task->index]], (s32)task->slot->files, 0, 0);
        task->loadStep++;
        break;
    case 2:
        if (lbl_803C6CF8.cancel.bytes[1] == TRUE) {
            u8 cpuCode;

            captainSelectLoad_setupModel(task->index);
            cpuCode = g_d_GameSettings.p2_CPU_match_code;
            if (cpuCode == P2_CPU_CODE_1_PLAYER_GAME && gameSetUpStep.portCaptainSlot[0] == 0 && task->index == 1) {
                hugeAnimStruct.poolObjects[task->index].visible = 0;
            } else {
                hugeAnimStruct.poolObjects[task->index].visible = task->showOnLoad != 0;
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE || cpuCode != 0 ||
                menuControlVariables->previousScreen == MENU_SCREEN_MAIN_MENU) {
                captainSelect_setModelAnim(task->index, 1);
            } else if (capSelectState.captainLocked[0] != 0) {
                captainSelect_setModelAnim(task->index, task->index != 0);
            }
            task->loadStep = 0;
            capSelectState._32 = 1;
            capSelectState.modelLoadDone = TRUE;
            captainLoadFlags.loading = 0;
            capSelectState.modelLoadQueued[task->index] = 0;
        }
        break;
    }
}

// .text:0x00017ED8 size:0x270 mapped:0x80656F6C
void captainSelectLoad_initModelBuffers(void) {
    captainSelectLoad_allocModelFileBuffers();
    fn_80014204(capSelectState.modelSlotCount);
    hugeAnimStruct._013C = initObjectBuffers();
    initActorArray(4);
}

// .text:0x00017C88 size:0x250 mapped:0x80656D1C
void captainSelectLoad_allocModelFileBuffers(void) {
    s32 i, j;
    u32 maxSize = 0;
    u32 size;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 9; j++) {
            if (i * 9 + j == CHAR_ID_MAX) {
                goto done;
            }
            size = CharacterCaptainSelectModelFiles[Static_Stats_Tables.characterStats[i][j].stats.CharID].sizeFlags & 0x0FFFFFFF;
            if (maxSize < size) {
                maxSize = size;
            }
        }
    }
done:
    size = (maxSize + 31) & ~31;
    hugeAnimStruct.modelData = _OSAllocFromHeap(32, size * capSelectState.modelSlotCount);
    for (i = 0; i < capSelectState.modelSlotCount; i++) {
        hugeAnimStruct.poolObjects[i].files = (u32 *)((u8 *)hugeAnimStruct.modelData + size * i);
    }
}

// .text:0x00017AB8 size:0x1D0 mapped:0x80656B4C
void captainSelectLoad_allocHandPoseBuffers(void) {
    int size = ((captainHandPoseFiles[0]->sizeFlags & 0x0FFFFFFF) + 31) & ~31;
    int i;

    captainHandPoseFileBuffer = _OSAllocFromHeap(32, size * capSelectState.modelSlotCount);
    for (i = 0; i < capSelectState.modelSlotCount; i++) {
        captainHandPoseBuffers[i].buffer = captainHandPoseFileBuffer + size * i;
        captainHandPoseBuffers[i].objIndex = -1;
        captainHandPoseBuffers[i].index = -1;
    }
}

// .text:0x00017648 size:0x470 mapped:0x806566DC
void captainSelectLoad_allocHandFileBuffers(void) {
    s32 i, j, k;
    u32 maxSize = 0;
    u32 size;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 9; j++) {
            if (i * 9 + j == CHAR_ID_MAX || j != 0) {
                goto done;
            }
            for (k = 0; k < 6; k++) {
                size = captainHandModelFiles[Static_Stats_Tables.characterStats[i][j].stats.CharID + k].sizeFlags & 0x0FFFFFFF;
                if (maxSize < size) {
                    maxSize = size;
                }
            }
        }
    }
done:
    size = (maxSize + 31) & ~31;
    captainHandFileBuffer = _OSAllocFromHeap(32, size * capSelectState.modelSlotCount * 2);
    for (i = 0; i < capSelectState.modelSlotCount; i++) {
        hugeAnimStruct.recordObjects[i].bufs[0].buffer = captainHandFileBuffer + size * (i * 2);
        hugeAnimStruct.recordObjects[i].bufs[1].buffer = captainHandFileBuffer + size * (i * 2 + 1);
    }
    for (i = 0; i < capSelectState.modelSlotCount; i++) {
        hugeAnimStruct.recordObjects[i]._CF = -1;
        hugeAnimStruct.recordObjects[i]._D1 = -1;
        hugeAnimStruct.recordObjects[i]._D0 = -1;
        hugeAnimStruct.recordObjects[i]._CD = 0xFF;
        hugeAnimStruct.recordObjects[i]._C8 = 0;
        hugeAnimStruct.recordObjects[i]._CC = 0;
        hugeAnimStruct.recordObjects[i].bufs[0].index = i * 2;
        hugeAnimStruct.recordObjects[i].bufs[1].index = i * 2 + 1;
    }
}

static inline u8 isSpecialHandChar(s8 id) {
    BOOL result = FALSE;

    if (id == CHAR_ID_MONTY || id == CHAR_ID_PETEY || id == CHAR_ID_GOOMBA || id == CHAR_ID_PARAGOOMBA) {
        result = TRUE;
    }
    return result != FALSE;
}

static inline ActorObjectEntry *captainActor(u8 index) {
    return &hugeAnimStruct.actorTables[0]->entries[index];
}

// .text:0x00016F78 size:0x6D0 mapped:0x8065600C
void captainSelectLoad_setupModel(u8 idx) {
    CapSlot *slot = &hugeAnimStruct.poolObjects[idx];
    void *tex;
    void *layout;
    void *geo;
    void *skn;
    void *anim;
    ActorObjectEntry *entry;
    u16 bones;
    s32 id;
    u16 boneID;
    s32 k;
    s32 handL;
    u32 *base;
    s32 handR;
    CapEntry *capEntry;
    VecXYZ *pos;
    void *file13;
    void *file14;
    ActorObjectEntry *e;
    void *bank;

    slot->entryIdx = idx;
    base = slot->files;
    for (k = 0; k < 15; k++) {
        if (slot->files[k] == 0) {
            break;
        }
        slot->files[k] = (u32)base + base[k];
    }
    tex = (void *)slot->files[0];
    layout = (void *)slot->files[1];
    geo = (void *)slot->files[2];
    skn = (void *)slot->files[3];
    convertTextureHeader(tex);
    LoadActorLayout(layout);
    convertGeometryAndSknHeader(geo, skn);
    haveActLayoutPointToGeoHeader(layout, geo);
    UpdateTexturePalettePointers(geo, tex);
    anim = slot->_10[5] = (void *)slot->files[4];
    ANIMGet(slot->_10[5]);
    entry = getAnimObjectActor(slot);
    characterAndBallDisplayRelated(entry, idx, idx, layout, anim, (int)skn);

    e = &hugeAnimStruct.actorTables[0]->entries[idx];
    bank = slot->_10[5];
    e->anim = bank;
    e->seqNum = 0;
    e->frame = 0.0f;
    e->animPending = 1;
    e->speedPending = e->framePending = bank != NULL;
    e->blendTime = 0.0f;
    bones = hugeAnimStruct.actorTables[0]->entries[idx].actor->totalBones;
    memset(slot->boneSlots, 0xFF, sizeof(slot->boneSlots));
    for (k = 0; k < bones; k++) {
        boneID = hugeAnimStruct.actorTables[0]->entries[idx].actor->boneArray[k]->boneID;
        if (boneID != BONE_SLOT_NONE) {
            slot->boneSlots[boneID] = k;
        }
    }
    storeActorDrawArgs(&hugeAnimStruct.actorTables[0]->entries[idx], 4, ((u32*)hugeAnimStruct.lights)[0], ((u32*)hugeAnimStruct.lights)[1],
                ((u32*)hugeAnimStruct.lights)[2], ((u32*)hugeAnimStruct.lights)[3]);
    slot->_40 = slot->_44 = slot->_48 = 0.0f;
    CTRLSetTranslation(&hugeAnimStruct.actorTables[0]->entries[idx].control, 0.0f, 0.0f, 0.0f);
    CTRLSetRotation(&hugeAnimStruct.actorTables[0]->entries[idx].control, 0.0f, 0.0f, 0.0f);
    e = &hugeAnimStruct.actorTables[0]->entries[idx];
    e->speed = 0.5f;
    e->speedPending = 1;
    fn_800B2C08(hugeAnimStruct.actorTables[0]->entries[idx].actor,
                hugeAnimStruct.objectPtrs[idx] != NULL ? hugeAnimStruct.objectPtrs[idx]->boneSlots[4] : BONE_SLOT_NONE);
    initShortsHandleCompressedDiskReads((ShortsTableOwner *)hugeAnimStruct.objectPtrs[idx]);
    pos = (VecXYZ *)captainModelScreenOffsets[idx];
    slot->_34 = pos->x;
    slot->_38 = pos->y;
    slot->_3C = pos->z;
    slot->_4C = 0.5f;
    slot->visible = FALSE;
    captainActor(idx)->callback = captainSelectLoad_setActorLight;
    slot->actor = entry->actor;
    id = slot->boneSlots[19];
    callDSInsertListObject((UnkB2B4C *)entry->actor, id);
    id = slot->boneSlots[25];
    callDSInsertListObject((UnkB2B4C *)entry->actor, id);

    id = slot->boneSlots[3];
    if (id != BONE_SLOT_NONE) {
        fn_800B2B54(slot->actor, id, 13);
    }
    id = slot->boneSlots[3];
    if (id != BONE_SLOT_NONE) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
        entry->actor->boneArray[(u16)id]->unk136 = TRUE;
    }
    id = slot->boneSlots[2];
    if (id != BONE_SLOT_NONE) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
        entry->actor->boneArray[(u16)id]->unk136 = TRUE;
    }
    id = slot->boneSlots[1];
    if (id != BONE_SLOT_NONE) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
        entry->actor->boneArray[(u16)id]->unk136 = TRUE;
    }
    id = slot->boneSlots[36];
    if (id != BONE_SLOT_NONE) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
    }
    id = slot->boneSlots[46];
    if (id != BONE_SLOT_NONE) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
        entry->actor->boneArray[(u16)id]->unk136 = TRUE;
    }

    capEntry = &hugeAnimStruct.recordObjects[slot->entryIdx];
    if (slot->files[5] != 0) {
        slot->entry = &hugeAnimStruct.recordObjects[idx];
        capEntry->bufs[0].buffer = slot->files;
        fn_800126EC(capEntry, tex, &captainHandPartFileIndexes[0]);
        capEntry->bufs[1].buffer = slot->files;
        fn_800126EC(&capEntry->bufs[1], tex, &captainHandPartFileIndexes[1]);
    }

    if (isSpecialHandChar(slot->charID) & 1) {
        switch (slot->charID) {
        case CHAR_ID_MONTY:
            handL = 4;
            handR = 5;
            break;
        case CHAR_ID_PETEY:
            handL = 2;
            handR = 3;
            break;
        case CHAR_ID_GOOMBA:
        case CHAR_ID_PARAGOOMBA:
            handL = 6;
            handR = 7;
            break;
        }
    } else {
        handL = 1;
        handR = 0;
    }
    setHandModelAttached(idx, handL, TRUE);
    setHandModelAttached(idx, handR, TRUE);
    file13 = (void *)slot->files[13];
    if (file13 != NULL) {
        file14 = (void *)slot->files[14];
        if (file14 != NULL) {
            adjustInternalPointers(file13);
            fn_80014990(idx, file13, file14);
            ACTActorRelated(file13, entry);
        }
    }
    slot->entry->_CC = 1;
    slot->entry->bufs[1].effect.ctl.f04 = 0.5f;
    slot->entry->bufs[0].effect.ctl.f04 = 0.5f;
    switch (slot->charID) {
    case CHAR_ID_DK:
        fn_800638B4(slot, entry);
        break;
    case CHAR_ID_BOWSERJR:
        slot->_25C = 1;
        fn_8004B7B4(slot, entry);
        break;
    }
    captainSelectLoad_playModelAnim(idx, 0, TRUE, 0, 0, 0, 0);
}

// .text:0x00016F0C size:0x6C mapped:0x80655FA0
void captainSelectLoad_initHandRecord(u8 idx) {
    CapSlot *slot;
    E(u8, CHAR_ID) charID;
    u8 anim;

    slot = &hugeAnimStruct.poolObjects[idx];
    charID = slot->charID;
    anim = slot->_254;

    if (hugeAnimStruct.recordObjects[idx]._D0 == -1) {
        hugeAnimStruct.recordObjects[idx]._CF = charID;
        hugeAnimStruct.recordObjects[idx]._D1 = hugeAnimStruct.recordObjects[idx]._D0;
        hugeAnimStruct.recordObjects[idx]._D0 = anim;
        hugeAnimStruct.recordObjects[idx]._CD = slot->_265;
    }
    slot->entry = &hugeAnimStruct.recordObjects[idx];
}

// .text:0x00016DA8 size:0x164 mapped:0x80655E3C
void captainSelectLoad_resetModelSlots(void) {
    int i;
    u8 *p;

    hugeAnimStruct.actorCount = 0;
    for (i = 0; i < capSelectState.modelSlotCount; i++) {
        hugeAnimStruct.objectPtrs[i] = &hugeAnimStruct.poolObjects[i];
    }
    i = 3;
    p = (u8 *)&capSelectState + 3; /* walks modelLoadQueued[3..0] */
    do {
        p[CAP_STATE_MODEL_LOAD_QUEUED] = 0;
        p--;
    } while (i-- != 0);
    if (menuControlVariables->previousScreen == MENU_SCREEN_MAIN_MENU || g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        capSelectState.showModelOnLoad[0] = TRUE;
        capSelectState.showModelOnLoad[1] = FALSE;
    } else {
        capSelectState.showModelOnLoad[0] = TRUE;
        capSelectState.showModelOnLoad[1] = TRUE;
    }
}

// .text:0x00016D38 size:0x70 mapped:0x80655DCC
void captainSelectLoad_clearModelFiles(void) {
    int i;

    for (i = 0; i < capSelectState.modelSlotCount; i++) {
        memset(hugeAnimStruct.poolObjects[i].files, 0, 0x5C);
    }
}

// .text:0x00016CE0 size:0x58 mapped:0x80655D74
void captainSelectLoad_checkModelAnimsSettled(void) {
    CapSlot *slot;
    s32 i;

    for (i = 0; i < capSelectState.modelSlotCount; i++) {
        slot = hugeAnimStruct.objectPtrs[i];
        if (slot != NULL && slot->_62 == 0x6B) {
            capSelectState.modelAnimSettled[i] = TRUE;
        }
    }
}

static inline void checkCaptainEffect(const ActRelatedEffect *effect) {
    if (effect == NULL) {
        return;
    }
    ASSERT(effect->seqTables[5] != NULL);
}

// .text:0x00016A98 size:0x248 mapped:0x80655B2C
void captainSelectLoad_playModelAnim(s32 idx, s32 anim, u8 loop, s8 val, s16 frameScale, s32 unused, u8 speedDiv) {
    CapSlot *obj;
    ActorObjectEntry *e;
    f32 speed = 0.0f;
    int boneKind;
    int animIdx;
    u8 seq;

    obj = hugeAnimStruct.objectPtrs[idx];
    if (obj != NULL) {
        e = getAnimObjectActor(obj);
        if (speedDiv != 0) {
            speed = 1.0f / speedDiv;
        }
        if (obj->_26C == 0) {
            fn_800B2B54(obj->actor,
                        hugeAnimStruct.objectPtrs[idx] != NULL ? hugeAnimStruct.objectPtrs[idx]->boneSlots[4] : BONE_SLOT_NONE, 13);
        } else {
            fn_800B2B54(obj->actor,
                        hugeAnimStruct.objectPtrs[idx] != NULL ? hugeAnimStruct.objectPtrs[idx]->boneSlots[4] : BONE_SLOT_NONE, 1);
        }
        if (anim < 3) {
            boneKind = 5;
            animIdx = anim;
        }
        seq = captainAnimHandSeqs[animIdx];
        if (obj->_2C != NULL) {
            actorRelated(obj->_2C + 4, 5, seq);
        }
        if (obj->entry != NULL && obj->entry->_CC != 0) {
            checkCaptainEffect(&obj->entry->bufs[1].effect);
            actorRelated(&obj->entry->bufs[1].effect, 5, seq);
            checkCaptainEffect(&obj->entry->bufs[0].effect);
            actorRelated(&obj->entry->bufs[0].effect, 5, seq);
        }
        if (idx < capSelectState.modelSlotCount) {
            void *bank = obj->_10[boneKind];
            if (bank != NULL) {
                if (animIdx >= *(u16 *)((u8 *)bank + 0xA)) {
                    return;
                }
                e->anim = bank;
                e->seqNum = animIdx;
                e->frame = 0.0f;
                e->animPending = TRUE;
                e->framePending = bank != NULL;
                e->speedPending = bank != NULL;
                e->blendTime = speed;
            }
        }
        if (loop != 0) {
            e->boneParam = 3;
        } else {
            e->boneParam = 2;
        }
        e->frame = frameScale * obj->_4C;
        e->framePending = TRUE;
        obj->_268 = val;
    }
}

// .text:0x00016A74 size:0x24 mapped:0x80655B08
void captainSelect_setModelVisible(int idx, int flag) {
    hugeAnimStruct.poolObjects[idx].visible = flag != 0;
}

// .text:0x00016A5C size:0x18 mapped:0x80655AF0
u8 captainSelect_isModelVisible(int idx) {
    return hugeAnimStruct.poolObjects[idx].visible;
}

// .text:0x00016A48 size:0x14 mapped:0x80655ADC
void captainSelect_setShowModelOnLoad(int port, int value) {
    capSelectState.showModelOnLoad[port] = value;
}

// .text:0x00016A34 size:0x14 mapped:0x80655AC8
u8 captainSelect_getShowModelOnLoad(int port) {
    return capSelectState.showModelOnLoad[port];
}

// .text:0x00016870 size:0x1C4 mapped:0x80655904
void captainSelectLoad_updateModels(void) {
    s32 i;

    for (i = 0; i < capSelectState.modelSlotCount; i++) {
        if (capSelectState.modelLoadRequested[i] != 0 && captainSelectLoad_queuePort(i)) {
            capSelectState.modelLoadRequested[i] = FALSE;
        }
    }
    hugeAnimStruct._307A = 5;
    hugeAnimStruct._307C = 1;
    captainSelect_updateCamera();
    PSMTXCopy(captainSelectCamera.viewMtx, getCameraByMode(0)->view);
    captainSelectLoad_checkModelAnimsSettled();
}
