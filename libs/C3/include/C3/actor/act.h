#ifndef _C3_ACTOR_ACT_H_
#define _C3_ACTOR_ACT_H_

#include "Dolphin/vec.h"
#include "mssbTypes.h"
#include "C3/actor.h"
#include "charPipeline/structures/List.h"
#include "Dolphin/mtx.h"

void ProcessActorBonesForShadows(ActorLayoutFile* layout);

void ACTSetBlendStep(Actor* actor, f32 step);
void ACTSetBoneBlendFlags(Actor* actor, u16 index, u8 flags);
void ACTSetMirrorBoneMap(Actor* actor, s32 map);

void ACTAppendToDrawList(Actor* actor, u16 index);

void ACTGetBonePosition(void* actor, u16 boneIndex, Vec* out);

void ACTGetBoneMtx(Actor* actor, u16 bone, Mtx out);

void ACTBuildBoneChainMatrices(void* actor, void* bone, void* parentMtx);

void f_BuildBoneSkinOrientationMatrix(sBone* root, MtxPtr out);

BOOL ACTCreateWithID(Actor** actor, ActorLayout* layout, u16 actorID);

void InitBone(sBone* parent, ActorBone* node, Actor* actor, u16* index, sBone* bones);

Actor* ACTCreate(ActorLayout* layout);

// The draw task ACTDrawLayout is the callback of. It draws the display objects of a layout's bones
// without building an Actor.
typedef struct {
    /* 0x00 */ u8 unk00[0x8];
    /* 0x08 */ Mtx worldMtx;
    /* 0x38 */ Mtx camera;
    /* 0x68 */ ActorLayoutFile* layout;
} ACTLayoutDrawNode;

void ACTDrawLayout(ACTLayoutDrawNode* node);

void haveActLayoutPointToGeoHeader(void* layout, void* geo);
void LoadActorLayout(void* layout);
void AdjustActorPointers(void* layout);

struct DODisplayObj* ACTShareBoneDisplayObject(Actor* actor, u16 bone, Actor* src, u16 srcBone);
void ACTRestoreBoneDisplayObject(Actor* actor, u16 bone);
void ACTSetBoundsBone(Actor* actor, u16 bone);
void ACTSetRootMotionBones(Actor* actor, u16 startBone, u16 endBone);
void ACTTransformByBoneMtx(Actor* actor, u16 bone, Vec* vec);
void ACTApplySkinning(Actor* actor);
void ACTBuildBoneMatrices(Actor* actor, void* node);
// Tests the actor's box against a cull frustum. Returns ACT_DRAW_ON_SCREEN and ACT_DRAW_SHADOW_VISIBLE bits.
int ACTGetVisibility(s32 slot, Actor* actor, Mtx camera);
// Moves the actor so that the animation's own movement, from the start bone to the end bone, cancels out.
void ACTCancelRootMotion(Actor* actor);
void ACTFree(void* obj);
void ACTSetSkinHeader(Actor* actor, int value);

#endif // _C3_ACTOR_ACT_H_
