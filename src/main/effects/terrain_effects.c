#include "mssbTypes.h"
#include "Dolphin/vec.h"

#define BONE_NONE 0xFFFF

// One animation object of hugeAnimStruct (this file's view of it).
typedef struct AnimObject {
    /* 0x000 */ u8 _000[0x162];
    /* 0x162 */ u16 boneSlots[0x78]; // by bone id; BONE_NONE if the actor has no such bone
    /* 0x252 */ s8 _252;
    /* 0x253 */ u8 _253;
    /* 0x254 */ s8 objectIndex; // own index in hugeAnimStruct.objects
    /* 0x255 */ u8 _255[0x27C - 0x255];
} AnimObject; // size: 0x27C

#define HUGE_ANIM_OBJECT_T AnimObject
#include "HugeAnimStruct.h"
#include "main/effects/dust.h"
#include "main/effects/particle_effects.h"
#include "C3/actor.h"
#include "C3/skinning.h"

// 0x80062BE4-0x80062F38: one translation unit by its .data run (docs/splits.md,
// 2026-11-21): small particle-effect front ends that skip when the stadium flag is set.
// 0x80062F38-0x80063028 joined by default rule (docs/splits.md, 2026-12-10): an actor
// bone callback and its installer, next to the bone-flip setup in setShyGuyMirrorBones.

RadialParticleParams flareBurstParams = {
    NULL, 24, 30, 25, 1,
    {8, 10}, {4000, 5000}, {10000, 12000},
    {30000, 40000}, {50000, 60000}, {100, 100}, {50000, 50000},
    0xFFFFFFFF,
};

// Bone ids to try for the burst position, in order of preference.
u16 flareBurstBones[8] = {7, 8, 4, 5, 6, BONE_NONE};

s8 characterAnimEffectTypes[5][0x36] = {
    {0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB},
    {0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB},
    {0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB},
    {0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB},
    {0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB},
};
extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;

// The callee (particle_effects.c) reads only `pos`; this caller passes the burst record too.
extern void spawnFlareBurst(Vec* pos, RadialParticleParams* params);
extern void spawnFadingFlare(Vec* pos);
extern void spawnFlareBurstAtBone(u16 boneID, s32 objectIndex, s32 objectIndex2, RadialParticleParams* params);
extern void runAnimEffectOfType(s32 type, void* obj, s32 a, s32 b);
extern void runAnimEventLoopHook(AnimObject* obj, s32 a, s32 b, f32 frame);
extern void CTRLBuildMatrix_Flip(Control* control, Mtx m, u32 r5);

void spawnImpactFlare(Vec* pos) {
    if (lbl_80366158._28 != 1) {
        flareBurstParams.texture = effectTexture;
        spawnFlareBurst(pos, &flareBurstParams);
    }
}

void spawnPitchingMachineFlash(Vec* pos) {
    if (lbl_80366158._28 != 1 && pos != NULL) {
        spawnFadingFlare(pos);
    }
}

static inline int boneSlot(AnimObject* obj, int listIndex) {
    if (hugeAnimStruct.objectPtrs[obj->objectIndex] != NULL) {
        return hugeAnimStruct.objectPtrs[obj->objectIndex]->boneSlots[flareBurstBones[listIndex]];
    }
    return BONE_NONE;
}

// Finds the first bone of flareBurstBones that the actor has; stops on the terminator if there is none.
static inline void findBurstBone(AnimObject* obj, int* listIndex) {
    *listIndex = 0;
    while (flareBurstBones[*listIndex] != BONE_NONE && boneSlot(obj, *listIndex) == BONE_NONE) {
        (*listIndex)++;
    }
}

static inline void spawnBurstAtBone(AnimObject* obj, int listIndex) {
    if (flareBurstBones[listIndex] != BONE_NONE) {
        flareBurstParams.texture = effectTexture;
        spawnFlareBurstAtBone(flareBurstBones[listIndex], obj->objectIndex, -1, &flareBurstParams);
    }
}

// Inline copy of spawnActorFlareBurst for knockoutEffect.
static inline void spawnBoneBurst(AnimObject* obj) {
    if (lbl_80366158._28 != 1) {
        int listIndex;

        findBurstBone(obj, &listIndex);
        spawnBurstAtBone(obj, listIndex);
    }
}

void knockoutEffect(AnimObject* obj, s32 a, s32 b, f32 frame) {
    if (lbl_80366158._28 != 1) {
        if (frame == 0.5f) {
            spawnBoneBurst(obj);
        }
        runAnimEventLoopHook(obj, a, b, frame);
    }
}

void spawnActorFlareBurst(AnimObject* obj) {
    if (lbl_80366158._28 != 1) {
        int listIndex;

        findBurstBone(obj, &listIndex);
        spawnBurstAtBone(obj, listIndex);
    }
}

void runCharacterAnimEffect(AnimObject* obj, s32 a, s32 b) {
    s32 row = a - 0x28;

    if (lbl_80366158._28 != 1) {
        s8* base = characterAnimEffectTypes[row];

        runAnimEffectOfType(base[obj->_252], obj, a, b);
    }
}

int setShyGuyMirrorBones(void* obj, Actor** actor) {
    sBone* bone;
    Actor* a = *actor;
    int i;

    for (i = 0; i < a->totalBones; i++) {
        bone = a->boneArray[i];

        switch (bone->boneID) {
        case 'A':
        case 'C':
        case 'E':
        case 'G':
        case 'I':
        case 'K':
            bone->unk137 = 2;
            break;
        }
    }
    return 0;
}

s32 magikoopaMirrorBoneCallback(sBone* bone, sBone* parentBone, MtxPtr local, f32 weight) {
    switch (bone->boneID) {
    case 'F':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 0);
        return TRUE;
    case 'J':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 0);
        return TRUE;
    case 'L':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 0);
        return TRUE;
    }
    return FALSE;
}

int setMagikoopaMirrorCallback(void* obj, Actor** actor) {
    (*actor)->unk94 = magikoopaMirrorBoneCallback;
    return 0;
}
