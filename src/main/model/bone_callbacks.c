#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "C3/actor.h"
#include "C3/skinning.h"

// 0x80063718-0x800638CC: two actor bone callbacks with their installers, and the
// .sdata word that only paratroopaMirrorBoneCallback reads (docs/splits.md, round 4).

// model/bone_matrix.c; Control has the same layout as the BoneXform it takes there.
extern void buildBoneMtxSeparateTrans(Control* bone, Mtx out, u32 flipAxes);
extern void buildBoneMtx(Control* bone, Mtx out, u32 flipAxes);
extern void CTRLBuildMatrix_Flip(Control* control, Mtx m, u32 r5);

// Flip axes for paratroopaMirrorBoneCallback's bones: bit 0 = X, bit 1 = Y, bit 2 = Z.
u32 paratroopaFlipAxes = 1;

s32 paratroopaMirrorBoneCallback(sBone* bone, sBone* parentBone, MtxPtr local, f32 weight) {
    switch (bone->boneID) {
    case 'J':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        buildBoneMtx(&parentBone->animationCtrl, local, paratroopaFlipAxes);
        return TRUE;
    case 'K':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        buildBoneMtx(&parentBone->animationCtrl, local, paratroopaFlipAxes);
        return TRUE;
    }
    return FALSE;
}

int setParatroopaMirrorCallback(void* obj, Actor** actor) {
    (*actor)->unk94 = paratroopaMirrorBoneCallback;
    return 0;
}

int setParagoombaMirrorCallback(void) {
    return 0;
}

s32 donkeyKongMirrorBoneCallback(sBone* bone, sBone* parentBone, MtxPtr local, f32 weight) {
    switch (bone->boneID) {
    case 'G':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 0);
        return TRUE;
    case '@':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        buildBoneMtxSeparateTrans(&parentBone->animationCtrl, local, 4);
        return TRUE;
    case 'A':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 1);
        return TRUE;
    }
    return FALSE;
}

int setDonkeyKongMirrorCallback(void* obj, Actor** actor) {
    (*actor)->unk94 = donkeyKongMirrorBoneCallback;
    return 0;
}
