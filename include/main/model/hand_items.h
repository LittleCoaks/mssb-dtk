#ifndef __MODEL_HAND_ITEMS_H_
#define __MODEL_HAND_ITEMS_H_

#include "mssbTypes.h"
#include "main/model/character_model.h"

extern u16 specialBatAttachSlots[4][2];

u32 getHandTrackFlags(void* track);

void updateGoombaBatAttach(CharacterModel* a);

#endif // !__MODEL_HAND_ITEMS_H_
