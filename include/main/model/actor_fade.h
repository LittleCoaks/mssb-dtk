#ifndef __MAIN_MODEL_ACTOR_FADE_H_
#define __MAIN_MODEL_ACTOR_FADE_H_

#include "mssbTypes.h"
#include "main/model/actor_object.h"
#include "main/model/character_model.h"

void actorFadeTask(void);
void updateBooFade(CharacterModel* obj, ActorObjectEntry* entry);

#endif // !__MAIN_MODEL_ACTOR_FADE_H_
