#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "stl/math.h"
#include "main/model/bone_matrix.h"

// .text 0x80063028-0x80063718: one translation unit by its literal pool (docs/splits.md,
// 2026-11-20): two builders of a transform matrix from a bone-like description.

#define BONE_SCALE 0x01
#define BONE_EULER 0x02
#define BONE_QUAT 0x04
#define BONE_TRANS 0x08
#define BONE_MATRIX 0x10
#define BONE_SCALE_ROT 0x20

// flipAxes bits
#define FLIP_X 0x01
#define FLIP_Y 0x02
#define FLIP_Z 0x04

#define DEG_TO_RAD 0.017453292f

/* Builds m from Euler angles in degrees, applied X, then Y, then Z. */
static inline void eulerToMatrix(Mtx m, Vec* euler, Mtx out) {
    f32 angle;
    f32 s;
    f32 c;

    if (0.0f != euler->x) {
        angle = DEG_TO_RAD * euler->x;
        s = (f32)sin(angle);
        c = (f32)cos(angle);
        m[0][0] = 1.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = c;
        m[1][2] = -s;
        m[1][3] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = s;
        m[2][2] = c;
        m[2][3] = 0.0f;
    }
    if (0.0f != euler->y) {
        angle = DEG_TO_RAD * euler->y;
        s = (f32)sin(angle);
        c = (f32)cos(angle);
        m[0][0] = c;
        m[0][1] = m[2][1] * s;
        m[0][2] = m[2][2] * s;
        m[2][0] = -s;
        m[2][1] = m[2][1] * c;
        m[2][2] = m[2][2] * c;
    }
    if (0.0f != euler->z) {
        angle = DEG_TO_RAD * euler->z;
        s = (f32)sin(angle);
        c = (f32)cos(angle);
        {
            f32 m11 = m[1][1];
            f32 out12;

            m[1][0] = m[0][0] * s;
            m[0][0] = m[0][0] * c;
            m[1][1] = m[0][1] * s + m11 * c;
            m[0][1] = m[0][1] * c - m11 * s;
            // Reads out[1][2], not m[1][2]; out is still the identity here, so this term is 0.
            out12 = out[1][2];
            m[1][2] = m[0][2] * s + m[1][2] * c;
            m[0][2] = m[0][2] * c - out12 * s;
        }
    }
}

/* Composes `out` from the bone, optionally pre-rotating by PI about the axes in `flipAxes`
 * (FLIP_X, FLIP_Y, FLIP_Z). The translation lives in a matrix of its own. */
void buildBoneMtxSeparateTrans(BoneXform* bone, Mtx out, u32 flipAxes) {
    Mtx transM;
    Mtx rotM;
    Mtx scaleM;
    Mtx scaleRotM;
    Mtx scaleRotInv;
    Mtx acc;
    Mtx mirror;
    Mtx flip;

    if (bone->flags & BONE_MATRIX) {
        PSMTXCopy(bone->u.matrix, out);
        return;
    }
    PSMTXScale(mirror, 1.0f, -1.0f, 1.0f);
    PSMTXIdentity(flip);
    if (flipAxes & FLIP_X) {
        PSMTXRotRad(flip, 'X', PI);
    }
    if (flipAxes & FLIP_Y) {
        PSMTXRotRad(flip, 'Y', PI);
    }
    if (flipAxes & FLIP_Z) {
        PSMTXRotRad(flip, 'Z', PI);
    }
    PSMTXIdentity(out);
    PSMTXIdentity(transM);
    PSMTXIdentity(rotM);
    PSMTXIdentity(scaleM);
    PSMTXIdentity(scaleRotM);
    PSMTXIdentity(scaleRotInv);
    PSMTXIdentity(acc);

    if (bone->flags & BONE_QUAT) {
        PSMTXQuat(rotM, &bone->u.parts.rot.quat);
    } else if (bone->flags & BONE_EULER) {
        eulerToMatrix(rotM, &bone->u.parts.rot.euler, out);
    }

    if (bone->flags & BONE_SCALE) {
        scaleM[0][0] = bone->u.parts.scale.x;
        scaleM[1][1] = bone->u.parts.scale.y;
        scaleM[2][2] = bone->u.parts.scale.z;
        if (bone->flags & BONE_SCALE_ROT) {
            PSMTXQuat(scaleRotM, &bone->u.parts.scaleRot);
            PSMTXInverse(scaleRotM, scaleRotInv);
        }
    }
    if (bone->flags & BONE_TRANS) {
        transM[0][3] = bone->u.parts.trans.x;
        transM[1][3] = bone->u.parts.trans.y;
        transM[2][3] = bone->u.parts.trans.z;
    }
    PSMTXConcat(acc, flip, acc);
    PSMTXConcat(scaleRotInv, acc, acc);
    PSMTXConcat(scaleM, acc, acc);
    PSMTXConcat(scaleRotM, acc, acc);
    PSMTXConcat(rotM, mirror, rotM);
    PSMTXConcat(mirror, rotM, rotM);
    PSMTXConcat(rotM, acc, acc);
    PSMTXConcat(transM, acc, acc);
    PSMTXCopy(acc, out);
}

/* Same as buildBoneMtxSeparateTrans, but the translation goes straight into the rotation matrix. */
void buildBoneMtx(BoneXform* bone, Mtx out, u32 flipAxes) {
    Mtx rotM;
    Mtx scaleM;
    Mtx scaleRotM;
    Mtx scaleRotInv;
    Mtx acc;
    Mtx mirror;
    Mtx flip;

    if (bone->flags & BONE_MATRIX) {
        PSMTXCopy(bone->u.matrix, out);
        return;
    }
    PSMTXScale(mirror, 1.0f, -1.0f, 1.0f);
    PSMTXIdentity(flip);
    if (flipAxes & FLIP_X) {
        PSMTXRotRad(flip, 'X', PI);
    }
    if (flipAxes & FLIP_Y) {
        PSMTXRotRad(flip, 'Y', PI);
    }
    if (flipAxes & FLIP_Z) {
        PSMTXRotRad(flip, 'Z', PI);
    }
    PSMTXIdentity(out);
    PSMTXIdentity(rotM);
    PSMTXIdentity(scaleM);
    PSMTXIdentity(scaleRotM);
    PSMTXIdentity(scaleRotInv);
    PSMTXIdentity(acc);

    if (bone->flags & BONE_QUAT) {
        PSMTXQuat(rotM, &bone->u.parts.rot.quat);
    } else if (bone->flags & BONE_EULER) {
        eulerToMatrix(rotM, &bone->u.parts.rot.euler, out);
    }

    if (bone->flags & BONE_SCALE) {
        scaleM[0][0] = bone->u.parts.scale.x;
        scaleM[1][1] = bone->u.parts.scale.y;
        scaleM[2][2] = bone->u.parts.scale.z;
        if (bone->flags & BONE_SCALE_ROT) {
            PSMTXQuat(scaleRotM, &bone->u.parts.scaleRot);
            PSMTXInverse(scaleRotM, scaleRotInv);
        }
    }
    if (bone->flags & BONE_TRANS) {
        rotM[0][3] = bone->u.parts.trans.x;
        rotM[1][3] = bone->u.parts.trans.y;
        rotM[2][3] = bone->u.parts.trans.z;
    }
    PSMTXConcat(acc, flip, acc);
    PSMTXConcat(scaleRotInv, acc, acc);
    PSMTXConcat(scaleM, acc, acc);
    PSMTXConcat(scaleRotM, acc, acc);
    PSMTXConcat(rotM, acc, acc);
    PSMTXConcat(acc, mirror, acc);
    PSMTXConcat(mirror, acc, acc);
    PSMTXCopy(acc, out);
}
