#include "main/ui/bezier.h"
#include "main/ui/ui_draw.h"

void computeBezierControlPoints(s32 index, InterpPoint* points, u32 hasPrev, u32 hasNext) {
    InterpPoint* a = &points[index - 3];
    InterpPoint* b = &points[index];
    InterpPoint* c = &points[index + 3];
    InterpPoint* prev = &points[index - 2];
    InterpPoint* left = &points[index - 1];
    InterpPoint* right = &points[index + 1];
    InterpPoint* next = &points[index + 2];

    if (hasPrev) {
        prev->x = ((7.0f * a->x + 6.0f * b->x) - c->x) / 12.0f;
        prev->y = ((7.0f * a->y + 6.0f * b->y) - c->y) / 12.0f;
    }

    left->x = ((6.0f * b->x + a->x) - c->x) / 6.0f;
    left->y = ((6.0f * b->y + a->y) - c->y) / 6.0f;
    right->x = (c->x + (-1.0f * a->x + 6.0f * b->x)) / 6.0f;
    right->y = (c->y + (-1.0f * a->y + 6.0f * b->y)) / 6.0f;

    if (!hasNext) {
        return;
    }

    next->x = (7.0f * c->x + (-1.0f * a->x + 6.0f * b->x)) / 12.0f;
    next->y = (7.0f * c->y + (-1.0f * a->y + 6.0f * b->y)) / 12.0f;
}

void BezierInterpolate(Vec2f* out, Vec2f* p0, Vec2f* p1, Vec2f* p2, Vec2f* p3, f32 t) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;

    out->x = p0->x * (-t3 + 3.0f * t2 + -3.0f * t + 1.0f) + p1->x * (3.0f * t3 + -6.0f * t2 + 3.0f * t) +
             p2->x * (-3.0f * t3 + 3.0f * t2) + t3 * p3->x;
    out->y = p0->y * (-t3 + 3.0f * t2 + -3.0f * t + 1.0f) + p1->y * (3.0f * t3 + -6.0f * t2 + 3.0f * t) +
             p2->y * (-3.0f * t3 + 3.0f * t2) + t3 * p3->y;
}

UIAttachCallback setUIAttachCallback(UIAttachCallback callback) {
    UIAttachCallback old = uiSprite.attachCallback;
    uiSprite.attachCallback = callback;
    return old;
}
