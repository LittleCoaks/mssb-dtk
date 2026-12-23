#ifndef __MAIN_EFFECTS_FRAME_EFFECT_HOOKS_H_
#define __MAIN_EFFECTS_FRAME_EFFECT_HOOKS_H_

#include "mssbTypes.h"

typedef void (*EffectHook)(u8* obj, s32 a, s32 b, f32 frame);

void setAnimEventLoopHook(EffectHook hook);
void runAnimEventLoopHook(u8* obj, s32 a, s32 b, f32 frame);
void setAnimEventOneShotHook(EffectHook hook);
void runAnimEventOneShotHook(u8* obj, s32 a, s32 b, f32 frame);
void fn_8006C488(void);

#endif // !__MAIN_EFFECTS_FRAME_EFFECT_HOOKS_H_
