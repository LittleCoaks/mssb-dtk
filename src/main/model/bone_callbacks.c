#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "C3/actor.h"
#include "C3/skinning.h"
#include "main/model/bone_matrix.h"
#include "C3/control.h"

// 0x80063718-0x800638CC: two actor bone callbacks with their installers, and the
// .sdata word that only paratroopaMirrorBoneCallback reads (docs/splits.md, round 4).

// Flip axes for paratroopaMirrorBoneCallback's bones: bit 0 = X, bit 1 = Y, bit 2 = Z.
u32 paratroopaFlipAxes = 1;

s32 paratroopaMirrorBoneCallback(sBone* bone, sBone* parentBone, MtxPtr local, f32 weight) {
    switch (bone->boneID) {
    case 'J':
        CTRLBlend(&parentBone->animationCtrl, &parentBone->blendFromCtrl, &parentBone->animationCtrl, weight);
        buildBoneMtx((BoneXform*)&parentBone->animationCtrl, (MtxPtr)local, paratroopaFlipAxes);
        return TRUE;
    case 'K':
        CTRLBlend(&parentBone->animationCtrl, &parentBone->blendFromCtrl, &parentBone->animationCtrl, weight);
        buildBoneMtx((BoneXform*)&parentBone->animationCtrl, (MtxPtr)local, paratroopaFlipAxes);
        return TRUE;
    }
    return FALSE;
}

int setParatroopaMirrorCallback(void* obj, Actor** actor) {
    (*actor)->mirrorBoneCallback = paratroopaMirrorBoneCallback;
    return 0;
}

int setParagoombaMirrorCallback(void* obj, Actor** actor) {
    return 0;
}

s32 donkeyKongMirrorBoneCallback(sBone* bone, sBone* parentBone, MtxPtr local, f32 weight) {
    switch (bone->boneID) {
    case 'G':
        CTRLBlend(&parentBone->animationCtrl, &parentBone->blendFromCtrl, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 0);
        return TRUE;
    case '@':
        CTRLBlend(&parentBone->animationCtrl, &parentBone->blendFromCtrl, &parentBone->animationCtrl, weight);
        buildBoneMtxSeparateTrans((BoneXform*)&parentBone->animationCtrl, (MtxPtr)local, 4);
        return TRUE;
    case 'A':
        CTRLBlend(&parentBone->animationCtrl, &parentBone->blendFromCtrl, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 1);
        return TRUE;
    }
    return FALSE;
}

int setDonkeyKongMirrorCallback(void* obj, Actor** actor) {
    (*actor)->mirrorBoneCallback = donkeyKongMirrorBoneCallback;
    return 0;
}
