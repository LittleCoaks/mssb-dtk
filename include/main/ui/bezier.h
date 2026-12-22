#ifndef __UI_BEZIER_H_
#define __UI_BEZIER_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct UISprite;
/* Called for each element another one can be attached to. The result is not used. */
typedef int (*UIAttachCallback)(struct UISprite* sprite, Mtx mtx);

typedef struct InterpPoint {
    /*0x00*/ f32 x;
    /*0x04*/ f32 y;
    /*0x08*/ u8 _08[0x8];
} InterpPoint;

typedef struct Vec2f {
    /*0x00*/ f32 x;
    /*0x04*/ f32 y;
} Vec2f;

void computeBezierControlPoints(s32 index, InterpPoint* points, u32 hasPrev, u32 hasNext);
void BezierInterpolate(Vec2f* out, Vec2f* p0, Vec2f* p1, Vec2f* p2, Vec2f* p3, f32 t);
UIAttachCallback setUIAttachCallback(UIAttachCallback callback);

#endif // !__UI_BEZIER_H_
