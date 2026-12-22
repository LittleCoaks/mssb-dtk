#ifndef __MODEL_ACTOR_ARRAY_H_
#define __MODEL_ACTOR_ARRAY_H_

#include "mssbTypes.h"

#define ACTOR_BUFFER_SIZE 0x86A0

extern u8* actorBuffers[20];
extern u32 actorSize;

void initActorArray(int count);

#endif // !__MODEL_ACTOR_ARRAY_H_
