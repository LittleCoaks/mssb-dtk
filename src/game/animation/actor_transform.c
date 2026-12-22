#define SQRT2_LINKAGE static
#include "game/animation/actor_transform.h"
#define REP_HEADER_DATA_FN getRepHeaderData_actorTransform
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/stadium/stadium_framework.h"
#include "C3/actor.h"
#include "Dolphin/mtx.h"
#include "stl/mem.h"
#include "main/system/scene_task_list.h"
#include "main/graphics/camera_projection.h"
#include "main/graphics/File_0x80052734.h"
#include "C3/actor/actorAnim.h"
#include "main/model/File_0x800bda94.h"
#include "HugeAnimStruct.h"

// One effect slot of the shared effects block (g_SceneEffects), 0x5C bytes each.
typedef struct _ActorFxSlot {
    /*0x00*/ f32 unk0;
    /*0x04*/ f32 frame;
    /*0x08*/ u8 _08[4];
    /*0x0C*/ s16 unkC;
    /*0x0E*/ u8 _0E[0x18 - 0xE];
    /*0x18*/ u16 frames;
    /*0x1A*/ u8 _1A[0x20 - 0x1A];
    /*0x20*/ void* handle;
    /*0x24*/ u8 _24[0x5C - 0x24];
} ActorFxSlot;

typedef struct _ActorFxBlock {
    /*0x000*/ u8 _000[0x10];
    /*0x010*/ u8* models;
    /*0x014*/ u8 _014[0x20 - 0x14];
    /*0x020*/ ActorFxSlot slots[12];
    /*0x470*/ u8 _470[0x479 - 0x470];
    /*0x479*/ u8 _479;
    /*0x47A*/ u8 _47A[0x480 - 0x47A];
} ActorFxBlock;

// A drawing entry of the sActorFxCharHeightOffsets table, 0x20 bytes.
typedef struct _ActorTransformEntry {
    /*0x00*/ u32 _00;
    /*0x04*/ void (*draw)(struct _ActorTransformEntry* entry);
    /*0x08*/ VecXYZ pos;
    /*0x14*/ f32 scale;
    /*0x18*/ u32 frame;
    /*0x1C*/ u8 modelIndex;
    /*0x1D*/ u8 offsetIndex;
    /*0x1E*/ u8 slotA;
    /*0x1F*/ u8 slotB;
} ActorTransformEntry;

// DrawingSceneStruct view: +0x14.. is scratch owned by the transform draw functions.
typedef struct _ActorTransformNode {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ VecXYZ pos;
    /*0x20*/ f32 scale;
    /*0x24*/ u16 frame;
    /*0x26*/ s16 arg;
    /*0x28*/ u8 modelIndex;
    /*0x29*/ u8 slot;
    /*0x2A*/ u8 offsetIndex;
    /*0x2B*/ u8 slotA;
    /*0x2C*/ u8 slotB;
} ActorTransformNode;

// The actor's child list; each child carries a world matrix at +0xEC.
typedef struct _ActorTransformChild {
    /*0x00*/ u8 _00[0xEC];
    /*0xEC*/ MtxPtr worldMtx;
} ActorTransformChild;

typedef struct _ActorTransformActorList {
    /*0x00*/ u8 _00[6];
    /*0x06*/ u16 count;
    /*0x08*/ u8 _08[0x10];
    /*0x18*/ ActorTransformChild** children;
} ActorTransformActorList;

typedef struct _ActorTransformActor {
    /*0x000*/ u8 _000[0x252];
    /*0x252*/ s8 charId;
    /*0x253*/ u8 _253;
    /*0x254*/ s8 animIndex;
} ActorTransformActor;

typedef struct _ActorTransformModel {
    /*0x00*/ ActorTransformActorList* root;
    /*0x04*/ void* animBank;
    /*0x08*/ u8 _08[0xE - 0x8];
    /*0x0E*/ u16 sequenceNum;
    /*0x10*/ u8 _10[0x60 - 0x10];
    /*0x60*/ f32 animTime;
} ActorTransformModel;

extern ActorFxBlock g_SceneEffects;
// Per-character vertical offset of the effect, in 1/100000 units.
static s32 sActorFxCharHeightOffsets[NUM_CHOOSABLE_CHARACTERS] = {
    -250000, -250000, -250000, -200000, -200000, -200000,
    -250000, -240000, -240000, -250000, -200000, -150000,
    -200000, -200000, -250000, -350000, -200000, -250000,
    -200000, -200000, -250000, -200000, -200000, -200000,
    -180000, -180000, -180000, -250000, -200000, -200000,
    -200000, -200000, -200000, -250000, -250000, -250000,
    -250000, -180000, -280000, -200000, -200000, -200000,
    -250000, -250000, -200000, -200000, -200000, -200000,
    -250000, -250000, -250000, -250000, -250000, -250000,
};

static s32 lbl_3_data_28680[18] = {
    0, 50000, 0,
    0, 50000, 0,
    0, 50000, 0,
    0, 0, 0,
    0, 300000, 100000, 300000, 100000, 300000,
};

#define E_ { 0, mUpdateActorTransformAndAnimation }
static ActorTransformEntry sActorFxDrawEntries[9][2] = {
    { E_, E_ }, { E_, E_ }, { E_, E_ }, { E_, E_ }, { E_, E_ },
    { E_, E_ }, { E_, E_ }, { E_, E_ }, { E_, E_ },
};
#undef E_

// Per-slot "already queued this frame" flags, cleared once per frame by actorFx_resetFrameFlags.
static E(u8, BOOL) sActorFxDrawnThisFrame[9] = { FALSE };
static u8 sActorFxLoopFlags[10] = { 0 };
static u16 lbl_3_data_2891E = 9;
static u16 lbl_3_data_28920 = 9;
static u16 lbl_3_data_28922 = 9;

#define ANIM_OBJ(i) ((ActorTransformActor*)hugeAnimStruct.objects[i])
extern u8 drawBufferIndex;
extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;

extern void addDrawCallback(s32 arg0, void* arg1);
extern void applyActorControl(void* arg);

// .text:0x00169150 size:0x2C
void actorFx_queueFrameReset(void) {
    insertSceneTask(actorFx_resetFrameFlags, 0);
}

// .text:0x001690C0 size:0x90
void actorFx_resetFrameFlags(void) {
    int i;

    memset(sActorFxDrawnThisFrame, 0, sizeof(sActorFxDrawnThisFrame));
    if (g_d_GameSettings._55 != 0 || g_SceneEffects._479 != 0) {
        removeCurrentDrawingItem();
    } else {
        u8* flags = &sActorFxLoopFlags[8];
        i = 8;
        do {
            *flags &= 0xFD;
            flags--;
        } while (i-- != 0);
        removeCurrentDrawingItem();
    }
}

// .text:0x00168FA0 size:0x120 mapped:0x807A8034
void displayChem_antiChemGraphics(int fielder, BOOL anti) {
    ActorTransformNode* node;

    if (ANIM_OBJ(fielder) != NULL) {
        node = (ActorTransformNode*)insertSceneTask(actorFx_updateOneShot, (u16)(currentDrawingItem->priority + 1));
        node->slot = fielder;
        node->frame = 0;
        node->scale = lbl_3_data_28680[13] / 100000.0f;
        getAnimRelatedCoordinates(fielder, lbl_3_data_2891E, &node->pos);
        if (anti) {
            node->offsetIndex = 1;
            node->modelIndex = 3;
            node->slotA = 6;
        } else {
            node->offsetIndex = 0;
            node->modelIndex = 2;
            node->slotA = 5;
        }
    }
}

// .text:0x00168DFC size:0x1A4 mapped:0x807A7E90
void actorFx_updateOneShot(void) {
    ActorTransformNode* node = (ActorTransformNode*)currentDrawingItem;
    ActorTransformEntry* entry;
    ActorTransformActor* actor;

    if (g_d_GameSettings._55 != 0 || g_SceneEffects._479 != 0) {
        removeCurrentDrawingItem();
    } else if (sActorFxDrawnThisFrame[node->slot] != 0) {
        removeCurrentDrawingItem();
    } else {
        sActorFxDrawnThisFrame[node->slot] = TRUE;
        actor = ANIM_OBJ(node->slot);
        entry = &sActorFxDrawEntries[node->slot][drawBufferIndex];
        entry->draw = mUpdateActorTransformAndAnimation;
        entry->frame = node->frame;
        entry->pos.x = node->pos.x;
        entry->pos.y = node->pos.y + sActorFxCharHeightOffsets[actor->charId] / 100000.0f;
        entry->pos.z = node->pos.z;
        entry->scale = node->scale;
        entry->modelIndex = node->modelIndex;
        entry->slotA = node->slotA;
        entry->offsetIndex = node->offsetIndex;
        if (lbl_80366158._28 == 0) {
            node->frame++;
        }
        addDrawCallback(0, entry);
        if (node->frame >= g_SceneEffects.slots[node->slotA].frames) {
            removeCurrentDrawingItem();
        }
    }
}

// .text:0x00168CD8 size:0x124 mapped:0x807A7D6C
void actorFx_onAnimEventOneShot(ActorTransformActor* actor, f32 value) {
    ActorTransformNode* node;
    int animIndex = actor->animIndex;

    if (value == lbl_3_data_28680[14] / 100000.0f && actor != NULL) {
        node = (ActorTransformNode*)insertSceneTask(actorFx_updateOneShot, (u16)(currentDrawingItem->priority + 1));
        node->slot = animIndex;
        node->frame = 0;
        node->scale = lbl_3_data_28680[15] / 100000.0f;
        getAnimRelatedCoordinates(animIndex, lbl_3_data_28920, &node->pos);
        node->offsetIndex = 2;
        node->modelIndex = 4;
        node->slotA = 7;
    }
}

// .text:0x00168A6C size:0x26C mapped:0x807A7B00
void mUpdateActorTransformAndAnimation(ActorTransformEntry* entry) {
    void* handle;
    ActorFxSlot* slot;
    ActorTransformModel* model;
    MtxPtr view;
    Mtx mtx;
    Mtx rot;

    model = (ActorTransformModel*)(g_SceneEffects.models + entry->modelIndex * 0x90 + 0x34);
    slot = &g_SceneEffects.slots[entry->slotA];
    handle = g_SceneEffects.slots[entry->slotA].handle;
    view = getDrawCamera(getCurrentDrawView())->view;
    PSMTXTrans(mtx,
               lbl_3_data_28680[entry->offsetIndex * 3 + 1] / 100000.0f,
               lbl_3_data_28680[entry->offsetIndex * 3 + 2] / 100000.0f,
               lbl_3_data_28680[entry->offsetIndex * 3 + 3] / 100000.0f);
    PSMTXInverse(view, rot);
    rot[2][3] = 0.0f;
    rot[1][3] = 0.0f;
    rot[0][3] = 0.0f;
    PSMTXConcat(rot, mtx, mtx);
    PSMTXScaleApply(mtx, mtx, entry->scale, entry->scale, entry->scale);
    PSMTXRotRad(rot, 'Y', 3.1415927f);
    PSMTXConcat(rot, mtx, mtx);
    PSMTXTransApply(mtx, mtx, entry->pos.x, entry->pos.y, entry->pos.z);
    PSMTXConcat(view, mtx, mtx);
    slot->unk0 = 0.0f;
    slot->unkC = 0;
    slot->frame = entry->frame;
    advanceMorphTrack((u8*)slot);
    applyMorphTrack((StadiumModel*)model, handle, (u8*)slot, -1);
    ((u8*)model->root)[0x99] = 1;
    ACTSetAnimation((Actor*)model->root, model->animBank, NULL, model->sequenceNum, 0.0f, model->animTime);
    setActorAnimFrame(model->root, entry->frame);
    ACTSetSpeed((Actor*)model->root, 1.0f);
    applyActorControl(model);
    ((u8*)model->root)[0x98] = 0xFF;
    drawActorObjectEntry(model, mtx);
}

// .text:0x0016892C size:0x140 mapped:0x807A79C0
void actorFx_onAnimEventLoop(ActorTransformActor* actor, f32 value, s16 arg) {
    ActorTransformNode* node;
    int animIndex = actor->animIndex;

    if (value == lbl_3_data_28680[16] / 100000.0f) {
        if ((sActorFxLoopFlags[animIndex] & 1) == 0) {
            sActorFxLoopFlags[animIndex] |= 1;
            if (actor != NULL) {
                node = (ActorTransformNode*)insertSceneTask(actorFx_updateLoop, (u16)(currentDrawingItem->priority + 1));
                node->slot = animIndex;
                node->frame = 0;
                node->scale = lbl_3_data_28680[17] / 100000.0f;
                node->arg = arg;
                node->offsetIndex = 3;
                node->modelIndex = 5;
                node->slotA = 8;
                node->slotB = 9;
            }
        }
    }
    sActorFxLoopFlags[animIndex] |= 2;
}

// .text:0x00168704 size:0x228 mapped:0x807A7798
void actorFx_updateLoop(void) {
    ActorTransformNode* node = (ActorTransformNode*)currentDrawingItem;
    ActorTransformEntry* entry;
    ActorTransformActor* actor;

    if (g_d_GameSettings._55 != 0 || g_SceneEffects._479 != 0) {
        removeCurrentDrawingItem();
    } else if (sActorFxDrawnThisFrame[node->slot] != 0) {
        if (lbl_80366158._28 != 0) {
            sActorFxLoopFlags[node->slot] &= ~1;
        }
        removeCurrentDrawingItem();
    } else if ((sActorFxLoopFlags[node->slot] & 2) == 0) {
        sActorFxLoopFlags[node->slot] &= ~1;
        removeCurrentDrawingItem();
    } else {
        sActorFxDrawnThisFrame[node->slot] = TRUE;
        actor = ANIM_OBJ(node->slot);
        entry = &sActorFxDrawEntries[node->slot][drawBufferIndex];
        entry->draw = actorFx_drawLoop;
        entry->frame = node->frame;
        getAnimRelatedCoordinates(node->slot, lbl_3_data_28922, &entry->pos);
        entry->pos.y += sActorFxCharHeightOffsets[actor->charId] / 100000.0f;
        entry->scale = lbl_3_data_28680[13] / 100000.0f;
        entry->modelIndex = node->modelIndex;
        entry->slotA = node->slotA;
        entry->slotB = node->slotB;
        entry->offsetIndex = node->offsetIndex;
        if (lbl_80366158._28 == 0) {
            node->frame++;
        }
        addDrawCallback(0, entry);
        node->frame = node->frame % 60;
    }
}

// .text:0x00168414 size:0x2F0 mapped:0x807A74A8
void actorFx_drawLoop(ActorTransformEntry* entry) {
    ActorTransformChild* child;
    void* handles[2];
    ActorFxSlot* slots[2];
    Mtx mtx;
    Mtx inv;
    ActorTransformModel* model;
    MtxPtr view;
    int i;

    model = (ActorTransformModel*)(g_SceneEffects.models + entry->modelIndex * 0x90 + 0x34);
    slots[0] = &g_SceneEffects.slots[entry->slotA];
    slots[1] = &g_SceneEffects.slots[entry->slotB];
    handles[0] = g_SceneEffects.slots[entry->slotA].handle;
    handles[1] = g_SceneEffects.slots[entry->slotB].handle;

    view = getDrawCamera(getCurrentDrawView())->view;
    PSMTXTrans(mtx,
               lbl_3_data_28680[entry->offsetIndex * 3 + 1] / 100000.0f,
               lbl_3_data_28680[entry->offsetIndex * 3 + 2] / 100000.0f,
               lbl_3_data_28680[entry->offsetIndex * 3 + 3] / 100000.0f);
    PSMTXScaleApply(mtx, mtx, entry->scale, entry->scale, entry->scale);
    PSMTXTransApply(mtx, mtx, entry->pos.x, entry->pos.y, entry->pos.z);
    PSMTXConcat(view, mtx, mtx);

    for (i = 0; i < 2; i++) {
        slots[i]->unk0 = 0.0f;
        slots[i]->unkC = 0;
        slots[i]->frame = entry->frame;
        advanceMorphTrack((u8*)slots[i]);
        applyMorphTrack((StadiumModel*)model, handles[i], (u8*)slots[i], -1);
    }

    ((u8*)model->root)[0x99] = 1;
    ACTSetAnimation((Actor*)model->root, model->animBank, NULL, model->sequenceNum, 0.0f, model->animTime);
    setActorAnimFrame(model->root, entry->frame + 15);
    ACTSetSpeed((Actor*)model->root, 1.0f);
    applyActorControl(model);

    for (i = 0; i < model->root->count; i++) {
        switch (i) {
        case 1:
        case 2:
        case 3:
        case 4:
            child = model->root->children[i];
            PSMTXConcat(view, child->worldMtx, inv);
            PSMTXInverse(inv, inv);
            inv[2][3] = 0.0f;
            inv[1][3] = 0.0f;
            inv[0][3] = 0.0f;
            PSMTXConcat(child->worldMtx, inv, child->worldMtx);
            break;
        }
    }

    ((u8*)model->root)[0x98] = 0xFF;
    drawActorObjectEntry(model, mtx);
}
