#ifndef __GAME_ANIMATION_ACTOR_TRANSFORM_H_
#define __GAME_ANIMATION_ACTOR_TRANSFORM_H_

#include "mssbTypes.h"

struct _ActorTransformEntry;
struct _ActorTransformActor;

void actorFx_drawLoop(struct _ActorTransformEntry* entry);
void actorFx_updateLoop(void);
void actorFx_onAnimEventLoop(struct _ActorTransformActor* actor, f32 value, s16 arg);
void actorFx_drawOneShot(struct _ActorTransformEntry* entry);
void actorFx_onAnimEventOneShot(struct _ActorTransformActor* actor, f32 value);
void actorFx_updateOneShot(void);
void displayChem_antiChemGraphics(int fielder, BOOL anti);
void actorFx_resetFrameFlags(void);
void actorFx_queueFrameReset(void);

#endif // !__GAME_ANIMATION_ACTOR_TRANSFORM_H_
