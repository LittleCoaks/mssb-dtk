#include "mssbTypes.h"
#include "main/system/system_state.h"

// 0x8006C3F0-0x8006C488: one translation unit by its .sbss pair (docs/splits.md,
// 2026-11-21): two per-frame effect hooks, each set by the scene setup code and forwarded
// to unless the stadium flag is set.

typedef void (*EffectHook)(u8* obj, s32 a, s32 b, f32 frame);


EffectHook animEventOneShotHook;
EffectHook animEventLoopHook;

void setAnimEventLoopHook(EffectHook hook) {
    animEventLoopHook = hook;
}

void runAnimEventLoopHook(u8* obj, s32 a, s32 b, f32 frame) {
    if (g_System.animationsFrozen != 1 && animEventLoopHook != NULL) {
        animEventLoopHook(obj, a, b, frame);
    }
}

void setAnimEventOneShotHook(EffectHook hook) {
    animEventOneShotHook = hook;
}

void runAnimEventOneShotHook(u8* obj, s32 a, s32 b, f32 frame) {
    if (g_System.animationsFrozen != 1 && animEventOneShotHook != NULL) {
        animEventOneShotHook(obj, a, b, frame);
    }
}

void fn_8006C488(void) {
}
