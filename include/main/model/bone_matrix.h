#ifndef __MAIN_MODEL_BONE_MATRIX_H_
#define __MAIN_MODEL_BONE_MATRIX_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

typedef struct BoneXform {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 _01[3];
    union {
        /* 0x04 */ Mtx matrix; // BONE_MATRIX: ready-made matrix
        struct {
            /* 0x04 */ Vec scale;
            union {
                /* 0x10 */ Quaternion quat; // BONE_QUAT
                /* 0x10 */ Vec euler;       // BONE_EULER, degrees
            } rot;
            /* 0x20 */ Vec trans;
            /* 0x2C */ Quaternion scaleRot; // BONE_SCALE_ROT: orientation of the scale axes
        } parts;
    } u;
} BoneXform;

void buildBoneMtxSeparateTrans(BoneXform* bone, Mtx out, u32 flipAxes);
void buildBoneMtx(BoneXform* bone, Mtx out, u32 flipAxes);

#endif // !__MAIN_MODEL_BONE_MATRIX_H_
