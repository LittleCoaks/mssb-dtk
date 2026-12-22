#include "mssbTypes.h"

// 0x8006C3F0-0x8006C488: one translation unit by its .sbss pair (docs/splits.md,
// 2026-11-21): two per-frame effect hooks, each set by the scene setup code and forwarded
// to unless the stadium flag is set.

typedef void (*EffectHook)(u8* obj, s32 a, s32 b, f32 frame);

extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;

EffectHook animEventOneShotHook;
EffectHook animEventLoopHook;

void setAnimEventLoopHook(EffectHook hook) {
    animEventLoopHook = hook;
}

void runAnimEventLoopHook(u8* obj, s32 a, s32 b, f32 frame) {
    if (lbl_80366158._28 != 1 && animEventLoopHook != NULL) {
        animEventLoopHook(obj, a, b, frame);
    }
}

void setAnimEventOneShotHook(EffectHook hook) {
    animEventOneShotHook = hook;
}

void runAnimEventOneShotHook(u8* obj, s32 a, s32 b, f32 frame) {
    if (lbl_80366158._28 != 1 && animEventOneShotHook != NULL) {
        animEventOneShotHook(obj, a, b, frame);
    }
}

void fn_8006C488(void) {
}
