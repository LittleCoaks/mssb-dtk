#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "main/system/system_state.h"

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
#include "C3/actor.h"
#include "C3/skinning.h"

// 0x80062BE4-0x80062F38: one translation unit by its .data run (docs/splits.md,
// 2026-11-21): small particle-effect front ends that skip when the stadium flag is set.
// 0x80062F38-0x80063028 joined by default rule (docs/splits.md, 2026-12-10): an actor
// bone callback and its installer, next to the bone-flip setup in fn_80062ED4.

ParticleBurstParams lbl_80108B90 = {
    NULL, 24, 30, 25, 1,
    {8, 10, 4000, 5000, 10000, 12000, 30000, 40000, 50000, 60000, 100},
    100,
    {50000, 50000, -1},
};

// Bone ids to try for the burst position, in order of preference.
u16 lbl_80108BE0[8] = {7, 8, 4, 5, 6, BONE_NONE};

s8 lbl_80108BF0[5][0x36] = {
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

// The callee (particle_effects.c) reads only `pos`; this caller passes the burst record too.
extern void fn_80032064(Vec* pos, ParticleBurstParams* params);
extern void fn_80032284(Vec* pos);
extern void fn_800324EC(u16 boneID, s32 objectIndex, s32 objectIndex2, ParticleBurstParams* params);
extern void fn_8004B1C0(s32 type, void* obj, s32 a, s32 b);
extern void fn_8006C3F8(AnimObject* obj, s32 a, s32 b, f32 frame);
extern void CTRLBuildMatrix_Flip(Control* control, Mtx m, u32 r5);

void fn_80062BE4(Vec* pos) {
    if (lbl_80366158.animationsFrozen != 1) {
        lbl_80108B90.texture = lbl_803CBD0C;
        fn_80032064(pos, &lbl_80108B90);
    }
}

void fn_80062C24(Vec* pos) {
    if (lbl_80366158.animationsFrozen != 1 && pos != NULL) {
        fn_80032284(pos);
    }
}

static inline int boneSlot(AnimObject* obj, int listIndex) {
    if (hugeAnimStruct.objectPtrs[obj->objectIndex] != NULL) {
        return hugeAnimStruct.objectPtrs[obj->objectIndex]->boneSlots[lbl_80108BE0[listIndex]];
    }
    return BONE_NONE;
}

// Finds the first bone of lbl_80108BE0 that the actor has; stops on the terminator if there is none.
static inline void findBurstBone(AnimObject* obj, int* listIndex) {
    *listIndex = 0;
    while (lbl_80108BE0[*listIndex] != BONE_NONE && boneSlot(obj, *listIndex) == BONE_NONE) {
        (*listIndex)++;
    }
}

static inline void spawnBurstAtBone(AnimObject* obj, int listIndex) {
    if (lbl_80108BE0[listIndex] != BONE_NONE) {
        lbl_80108B90.texture = lbl_803CBD0C;
        fn_800324EC(lbl_80108BE0[listIndex], obj->objectIndex, -1, &lbl_80108B90);
    }
}

// Inline copy of fn_80062D94 for fn_80062C60.
static inline void spawnBoneBurst(AnimObject* obj) {
    if (lbl_80366158.animationsFrozen != 1) {
        int listIndex;

        findBurstBone(obj, &listIndex);
        spawnBurstAtBone(obj, listIndex);
    }
}

void fn_80062C60(AnimObject* obj, s32 a, s32 b, f32 frame) {
    if (lbl_80366158.animationsFrozen != 1) {
        if (frame == 0.5f) {
            spawnBoneBurst(obj);
        }
        fn_8006C3F8(obj, a, b, frame);
    }
}

void fn_80062D94(AnimObject* obj) {
    if (lbl_80366158.animationsFrozen != 1) {
        int listIndex;

        findBurstBone(obj, &listIndex);
        spawnBurstAtBone(obj, listIndex);
    }
}

void fn_80062E6C(AnimObject* obj, s32 a, s32 b) {
    s32 row = a - 0x28;

    if (lbl_80366158.animationsFrozen != 1) {
        s8* base = lbl_80108BF0[row];

        fn_8004B1C0(base[obj->_252], obj, a, b);
    }
}

int fn_80062ED4(void* obj, Actor** actor) {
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

s32 fn_80062F38(sBone* bone, sBone* parentBone, MtxPtr local, f32 weight) {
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

int fn_80063010(void* obj, Actor** actor) {
    (*actor)->unk94 = fn_80062F38;
    return 0;
}
