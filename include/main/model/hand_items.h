#ifndef __MODEL_HAND_ITEMS_H_
#define __MODEL_HAND_ITEMS_H_

#include "mssbTypes.h"
#include "main/model/character_model.h"
#include "main/model/actor_object.h"

extern u16 specialBatAttachSlots[4][2];

u32 getHandTrackFlags(void* track);

void updateGoombaBatAttach(CharacterModel* a);

void updateBowserJrHandParts(CharacterModel* a, ActorObjectEntry* entry);
BOOL hideBowserJrSpareHandPart(CharacterModel* a, ActorObjectEntry* entry);
void updateSpecialBatAttach(CharacterModel* a, void* unused);
s32 initSpecialHandBones(CharacterModel* a, ActorObjectEntry* entry);

#endif // !__MODEL_HAND_ITEMS_H_
