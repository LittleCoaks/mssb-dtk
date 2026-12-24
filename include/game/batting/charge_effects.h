#ifndef __GAME_BATTING_CHARGE_EFFECTS_H_
#define __GAME_BATTING_CHARGE_EFFECTS_H_

#include "mssbTypes.h"

struct _ChargeGlowEntry;

void chargeEffect_stopAll(void);
void chargeGlow_drawCallback(struct _ChargeGlowEntry* entry);
void chargeGlow_update(void);
void chargeGlow_start(int slot);
void queueStarHitEffect(int captain, f32 x, f32 y, f32 z);
void chargeTex_setRowColor(int row, u8 r, u8 g, u8 b, u8 a);
void chargeTex_init(void);
void chargeEffect_updateFade(void);
void chargeEffect_end(int actorIndex, BOOL immediate);
void applyChargeAnimationEffect(int actorIndex, f32 charge, f32 chargeDown, BOOL fullyCharged);
void chargeEffect_start(int actorIndex);
int chargeEffect_getSlot(int actorIndex);

#endif // !__GAME_BATTING_CHARGE_EFFECTS_H_
