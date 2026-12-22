#include "game/pitching/perfect_pitch_gfx.h"
#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_perfect_pitch_gfx
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/batting/charge_effects.h"
#include "game/batting/star_swing_peach_daisy.h"
#include "game/stadium/stadium_framework.h"
#include "C3/actor.h"
#include "Dolphin/mtx.h"
#include "Dolphin/stl.h"
#include "stl/math.h"
#include "main/system/scene_task_list.h"
#include "main/graphics/camera_projection.h"
#include "main/graphics/File_0x80052734.h"
#include "C3/actor/actorAnim.h"
#include "main/model/File_0x800bda94.h"
#include "HugeAnimStruct.h"
#include "menus/records/rep_0DE0.h"

// The perfect-pitch trail model: a stadium model whose root actor is driven
// by ACTSetAnimation.
typedef struct _PerfectPitchModel {
    /*0x00*/ u8* root;
    /*0x04*/ void* animBank;
    /*0x08*/ u8 _08[0xE - 0x8];
    /*0x0E*/ u16 sequenceNum;
    /*0x10*/ u8 _10[0x60 - 0x10];
    /*0x60*/ f32 animTime;
} PerfectPitchModel;

// Per-camera-slot drawing entry; _04 is the draw callback that receives the entry.
typedef struct _PerfectPitchEntry {
    /*0x00*/ u32 _00;
    /*0x04*/ void (*_04)(PerfectPitchTrail* trail);
    /*0x08*/ VecXYZ pos;
    /*0x14*/ Quaternion rot;
    /*0x24*/ u32 frame;
} PerfectPitchEntry;

// Two entries per camera slot, plus two trailing words.
typedef struct _PerfectPitchEntryTable {
    /*0x00*/ PerfectPitchEntry entries[2][2];
    /*0xA0*/ u32 _A0[2];
} PerfectPitchEntryTable;

// DrawingSceneStruct view: +0x14.. is scratch owned by perfectPitchTrail_update.
typedef struct _PerfectPitchNode {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ VecXYZ pos;
    /*0x20*/ Quaternion rot;
    /*0x30*/ u16 frame;
    /*0x32*/ u8 slot;
    /*0x33*/ u8 actorIndex;
    /*0x34*/ E(u8, BOOL) stop;
} PerfectPitchNode;

typedef struct _PerfectPitchActor {
    /*0x00*/ u8 _00[0x34];
    /*0x34*/ VecXYZ pos;
} PerfectPitchActor;

typedef struct _PerfectPitchState {
    /*0x00*/ f32 unk0;
    /*0x04*/ f32 frame;
    /*0x08*/ u8 _08[4];
    /*0x0C*/ s16 unkC;
    /*0x0E*/ u8 _0E[0x18 - 0xE];
    /*0x18*/ u16 trailFrames;
    /*0x1A*/ u8 _1A[0x20 - 0x1A];
    /*0x20*/ void* handle;
    /*0x24*/ u8 _24[0x5C - 0x24];
} PerfectPitchState;

// The part of the shared effects block (g_SceneEffects, used by ~30 units) that this
// unit touches.
typedef struct _PerfectPitchSharedBlock {
    /*0x000*/ u8 _000[0x10];
    /*0x010*/ u8* trailOwner;
    /*0x014*/ u8 _014[0xD8 - 0x14];
    /*0x0D8*/ PerfectPitchState states[3];
    /*0x1EC*/ u8 _1EC[0x3AC - 0x1EC];
    /*0x3AC*/ u32 flags;
    /*0x3B0*/ u8 _3B0[0x428 - 0x3B0];
    /*0x428*/ VecXYZ starHitPos;
    /*0x434*/ u8 _434[0x467 - 0x434];
    /*0x467*/ s8 starHitPitch;
    /*0x468*/ u8 _468[0x480 - 0x468];
} PerfectPitchSharedBlock;

extern PerfectPitchSharedBlock g_SceneEffects;
#define ANIM_OBJ(i) ((PerfectPitchActor*)hugeAnimStruct.objects[i])
extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;

static int perfectPitchTrailParams[2] = { 0x59D8, 8 };
static PerfectPitchNode* perfectPitchTrailNodes[2] = { NULL, NULL };
static PerfectPitchEntryTable perfectPitchTrailEntries = {
    {
        { { 0, perfectPitchTrail_draw, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f }, 0 },
          { 0, perfectPitchTrail_draw, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f }, 0 } },
        { { 0, perfectPitchTrail_draw, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f }, 0 },
          { 0, perfectPitchTrail_draw, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f }, 0 } },
    },
    { 3, 0 },
};

extern void addDrawCallback(s32 arg0, void* arg1);
extern void fn_800BDA24(void* arg);

// .text:0x000CB344 size:0x68
void pitcherCharge_start(int actorIndex, int starType) {
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES
        || (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BOBOMB_DERBY
            && g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BARREL_BATTER)) {
        chargeEffect_start(actorIndex);
    }
    g_SceneEffects.starHitPitch = starType;
}

// .text:0x000CB284 size:0xC0 mapped:0x8070A318
void pitcherCharge_update(int actorIndex, int frame, f32 charge) {
    PerfectPitchActor* actor;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES
        || (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BOBOMB_DERBY
            && g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BARREL_BATTER)) {
        if (g_SceneEffects.starHitPitch != 0 && frame == 0x23) {
            actor = ANIM_OBJ(actorIndex);
            g_SceneEffects.starHitPos.x = actor->pos.x;
            g_SceneEffects.starHitPos.y = -actor->pos.y;
            g_SceneEffects.starHitPos.z = actor->pos.z;
            g_SceneEffects.flags |= 0x10;
        }
        applyChargeAnimationEffect(actorIndex, 100.0f * charge, 100.0f, frame == 0x1E);
    }
}

// .text:0x000CB234 size:0x50 mapped:0x8070A2C8
void pitcherCharge_end(int actorIndex, BOOL immediate) {
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES
        || (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BOBOMB_DERBY
            && g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BARREL_BATTER)) {
        chargeEffect_end(actorIndex, immediate);
    }
}

// .text:0x000CB1B0 size:0x84 mapped:0x8070A244
void queueStarPitchEffect(int actorIndex, u8 pitch, int frame) {
    PerfectPitchActor* actor;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES
        || (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BOBOMB_DERBY
            && g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BARREL_BATTER)) {
        if (frame == 0x23) {
            g_SceneEffects.starHitPitch = pitch;
            actor = ANIM_OBJ(actorIndex);
            g_SceneEffects.starHitPos.x = actor->pos.x;
            g_SceneEffects.starHitPos.y = -actor->pos.y;
            g_SceneEffects.starHitPos.z = actor->pos.z;
            g_SceneEffects.flags |= 0x10;
        }
    }
}

// .text:0x000CAF9C size:0x214 mapped:0x8070A030
void perfectPitchGraphicsRelated(void) {
    VecXYZ pos;
    VecXYZ vel;
    VecXYZ accel;
    PerfectPitchNode* node;
    int count;
    int i;

    node = (PerfectPitchNode*)insertSceneTask(perfectPitchTrail_update, 1);
    node->frame = 0;
    node->actorIndex = g_Pitcher.rosterID;
    memcpy(&pos, &g_Pitcher.ballCurrentPosition, sizeof(VecXYZ));
    memcpy(&vel, &g_Pitcher.ballVelocity, sizeof(VecXYZ));
    memcpy(&accel, &g_Pitcher.pitchCurveAccelX, sizeof(VecXYZ));
    count = perfectPitchTrailParams[1];
    while (count-- != 0) {
        peachDaisyStarPitch_stepPhysics(&pos, &vel, &accel, FALSE);
    }
    node->pos.x = pos.x;
    node->pos.y = -pos.y;
    node->pos.z = pos.z;
    pos.x -= g_Pitcher.ballCurrentPosition.x;
    pos.y -= g_Pitcher.ballCurrentPosition.y;
    pos.z -= g_Pitcher.ballCurrentPosition.z;
    pos.y = -pos.y;
    PSVECNormalize((Vec*)&pos, (Vec*)&pos);
    vel.x = -1.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    PSVECCrossProduct((Vec*)&vel, (Vec*)&pos, (Vec*)&node->rot);
    node->rot.w = acos(PSVECDotProduct((Vec*)&vel, (Vec*)&pos)) / 2.0;
    if (PSVECMag((Vec*)&node->rot)) {
        PSVECNormalize((Vec*)&node->rot, (Vec*)&node->rot);
        PSVECScale((Vec*)&node->rot, sin(node->rot.w), (Vec*)&node->rot);
    }
    node->rot.w = cos(node->rot.w);
    node->stop = i = 0;
    for (; i < ARRAY_SIZE(perfectPitchTrailNodes); i++) {
        if (perfectPitchTrailNodes[i] == NULL) {
            perfectPitchTrailNodes[i] = node;
            node->slot = i;
            break;
        }
    }
}

// .text:0x000CAE00 size:0x19C mapped:0x80709E94
void perfectPitchTrail_update(void) {
    PerfectPitchNode* node = (PerfectPitchNode*)currentDrawingItem;
    PerfectPitchActor* actor = ANIM_OBJ(node->actorIndex);

    if (node->stop == FALSE && actor != NULL) {
        addDrawCallback(0, &perfectPitchTrailEntries.entries[node->slot][drawBufferIndex]);
        perfectPitchTrailEntries.entries[node->slot][drawBufferIndex].frame = node->frame;
        perfectPitchTrailEntries.entries[node->slot][drawBufferIndex].pos.x = node->pos.x;
        perfectPitchTrailEntries.entries[node->slot][drawBufferIndex].pos.y = node->pos.y;
        perfectPitchTrailEntries.entries[node->slot][drawBufferIndex].pos.z = node->pos.z;
        perfectPitchTrailEntries.entries[node->slot][drawBufferIndex].rot = node->rot;
        if (lbl_80366158._28 == 0) {
            node->frame++;
        }
    } else {
        perfectPitchTrailNodes[node->slot] = NULL;
        removeCurrentDrawingItem();
    }
    if (node->frame >= g_SceneEffects.states[0].trailFrames) {
        perfectPitchTrailNodes[node->slot] = NULL;
        removeCurrentDrawingItem();
    }
}

// .text:0x000CABF0 size:0x210 mapped:0x80709C84
void perfectPitchTrail_draw(PerfectPitchTrail* trail) {
    Mtx mtx;
    void* handles[3];
    PerfectPitchState* states[3];
    PerfectPitchModel* model;
    f32 scale;
    PerfectPitchState** state;
    void** handle;
    s32 i;

    scale = perfectPitchTrailParams[0] / 100000.0f;
    model = (PerfectPitchModel*)(g_SceneEffects.trailOwner + 0xC4);
    for (i = 0; i < 3; i++) {
        handles[i] = g_SceneEffects.states[i].handle;
        states[i] = &g_SceneEffects.states[i];
    }

    PSMTXQuat(mtx, &trail->rot);
    PSMTXScaleApply(mtx, mtx, scale, scale, scale);
    PSMTXTransApply(mtx, mtx, trail->pos.x, trail->pos.y, trail->pos.z);
    PSMTXConcat(returnFloatFromModeIndex(returnsCurrentMode())->view, mtx, mtx);

    state = &states[2];
    handle = &handles[2];
    i = 2;
    do {
        (*state)->unk0 = 0.0f;
        (*state)->unkC = 0;
        (*state)->frame = trail->frame;
        fn_80024DB0((u8*)*state);
        fn_80024FA4((StadiumModel*)model, *handle, (u8*)*state, -1);
        state--;
        handle--;
    } while (i-- != 0);

    model->root[0x99] = 1;
    ACTSetAnimation((Actor*)model->root, model->animBank, NULL, model->sequenceNum, 0.0f, model->animTime);
    setActorAnimFrame(model->root, trail->frame);
    ACTSetSpeed((Actor*)model->root, 1.0f);
    fn_800BDA24(model);
    model->root[0x98] = 0xFF;
    sknRelated(model, mtx);
}

// .text:0x000CABB4 size:0x3C
void perfectPitchTrail_stopAll(void) {
    if (perfectPitchTrailNodes[0] != NULL) {
        perfectPitchTrailNodes[0]->stop = TRUE;
    }
    if (perfectPitchTrailNodes[1] != NULL) {
        perfectPitchTrailNodes[1]->stop = TRUE;
    }
}
