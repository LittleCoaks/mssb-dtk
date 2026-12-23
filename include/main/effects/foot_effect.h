#ifndef __MAIN_EFFECTS_FOOT_EFFECT_H_
#define __MAIN_EFFECTS_FOOT_EFFECT_H_

#include "mssbTypes.h"
#include "main/model/character_model.h"
#include "main/effects/hand_foot_effects.h"

extern u8 surfaceDustColors[SURFACE_COUNT][3];
void spawnSlideDust(CharacterModel* obj, int kind, int surface, f32 frame);

#endif // !__MAIN_EFFECTS_FOOT_EFFECT_H_
