#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "stl/math.h"
#include "string.h"
#include "C3/actor.h"
#include "C3/skinning.h"
#include "main/model/character_model.h"
#define HUGE_ANIM_OBJECT_T CharacterModel
#include "HugeAnimStruct.h"
#include "main/model/File_0x800bdd74.h"

// 0x80026134-0x800263FC: one translation unit by its own literal pool (docs/splits.md,
// 2026-11-21): aims one bone of an animation object at a point (head look-at).

#define LOOK_AT_BONE_ID 9
#define LOOK_AT_SELF_TURN_MAX 1.256637f   // 72 degrees
#define LOOK_AT_PARENT_TURN_MAX 0.94247776f // 54 degrees

const Vec boneForwardAxis = {0.0f, 0.0f, 1.0f};
extern void fn_800B2DD0(Actor* actor, void* bone);

// Turns the bone selected by the animation object's bone id LOOK_AT_BONE_ID toward `target`,
// first by up to 72 degrees about its own axis and then by up to 54 degrees in the parent's frame.
void aimBoneAtTarget(s32 index, Vec* target) {
    Control saved;
    Mtx m;
    Vec ref = boneForwardAxis;
    Vec dir;
    Vec axis;
    Quaternion q;
    Quaternion t;
    CharacterModel* obj;
    CharacterModel* data;
    ActorObjectEntry* entry;
    Actor* actor;
    sBone* bone;
    sBone* parent;
    f32 angle;
    f32 half;
    f32 s;
    f32 c;
    int slot;

    obj = hugeAnimStruct.objectPtrs[index];
    if (obj != NULL) {
        entry = &hugeAnimStruct.actorTables[0]->entries[obj->actorSlot];
        data = obj;
    } else {
        data = &hugeAnimStruct.poolObjects[index];
        entry = &hugeAnimStruct.actorTables[0]->entries[index];
    }
    actor = entry->actor;
    slot = data->partBones[LOOK_AT_BONE_ID];
    if (slot == 0xFFFF) {
        return;
    }

    bone = actor->boneArray[slot];
    memcpy(&saved, &bone->animationCtrl, sizeof(Control));
    parent = (sBone*)bone->branch.Parent;
    PSMTXInverse(bone->forwardMtx, m);
    PSMTXMultVec(m, target, &dir);
    dir.x = 0.0f;
    PSVECNormalize(&dir, &dir);
    angle = acos(PSVECDotProduct(&ref, &dir));
    if (angle < 0.000001f) {
        axis.x = 1.0f;
    } else {
        PSVECCrossProduct(&ref, &dir, &axis);
    }
    if (angle > LOOK_AT_SELF_TURN_MAX) {
        angle = LOOK_AT_SELF_TURN_MAX;
    }
    angle /= 2.0f;
    q.x = axis.x * sin(angle);
    q.y = 0.0f;
    q.z = 0.0f;
    q.w = cos(angle);
    CTRLSetQuat(&saved, q.x, q.y, q.z, q.w);
    CTRLBuildMatrix(&saved, m);
    PSMTXConcat(parent->forwardMtx, m, m);
    PSMTXInverse(m, m);
    PSMTXMultVec(m, target, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&ref, &dir, &axis);
    angle = acos(PSVECDotProduct(&ref, &dir));
    if (angle > LOOK_AT_PARENT_TURN_MAX) {
        angle = LOOK_AT_PARENT_TURN_MAX;
    }
    half = angle / 2.0f;
    s = sin(half);
    c = cos(half);
    t.x = axis.x * s;
    t.y = axis.y * s;
    t.z = axis.z * s;
    t.w = c;
    PSQUATMultiply(&q, &t, &q);
    CTRLSetQuat(&bone->animationCtrl, q.x, q.y, q.z, q.w);
    fn_800B2DD0(actor, bone);
}
