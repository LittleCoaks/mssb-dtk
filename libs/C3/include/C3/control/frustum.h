#ifndef _C3_CONTROL_FRUSTUM_H_
#define _C3_CONTROL_FRUSTUM_H_

#include "types.h"
#include "Dolphin/mtx.h"

// View frustum used to skip what is off screen, one entry per slot. The camera looks down -z.
typedef struct Frustum {
    Vec corners[8];   // 0x00: frustum corner points
    Mtx44 proj;       // 0x60: projection matrix
    f32 minZ;         // 0xA0: the far plane
    f32 maxZ;         // 0xA4: the near plane
} Frustum;            // size 0xA8

void setCullFrustum(s32 slot, f32 bottom, f32 top, f32 left, f32 right, f32 minZ, f32 maxZ, f32 dist);
s32 checkObjectVisibility(s32 slot, Vec* box, MtxPtr mtx);
s32 checkPlaneIntersection(Vec* face, Vec* pts);

#endif // _C3_CONTROL_FRUSTUM_H_
