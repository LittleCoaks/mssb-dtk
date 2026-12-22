#include "mssbTypes.h"
#include "main/system/system_state.h"

// 0x8006C3F0-0x8006C488: one translation unit by its .sbss pair (docs/splits.md,
// 2026-11-21): two per-frame effect hooks, each set by the scene setup code and forwarded
// to unless the stadium flag is set.

typedef void (*EffectHook)(u8* obj, s32 a, s32 b, f32 frame);


EffectHook lbl_803CBD3C;
EffectHook lbl_803CBD38;

void fn_8006C3F0(EffectHook hook) {
    lbl_803CBD38 = hook;
}

void fn_8006C3F8(u8* obj, s32 a, s32 b, f32 frame) {
    if (lbl_80366158.animationsFrozen != 1 && lbl_803CBD38 != NULL) {
        lbl_803CBD38(obj, a, b, frame);
    }
}

void fn_8006C43C(EffectHook hook) {
    lbl_803CBD3C = hook;
}

void fn_8006C444(u8* obj, s32 a, s32 b, f32 frame) {
    if (lbl_80366158.animationsFrozen != 1 && lbl_803CBD3C != NULL) {
        lbl_803CBD3C(obj, a, b, frame);
    }
}

void fn_8006C488(void) {
}
