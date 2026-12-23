#ifndef __MODEL_OBJINIT_H_
#define __MODEL_OBJINIT_H_

#include "mssbTypes.h"
#include "C3/actor.h"
#include "main/model/actor_object.h"

u8* f_InitBone(sBone* parent, ActorBone* node, Actor* actor, u16* index, sBone* bones, u8* cursor);

Actor* f_InitActorWithLayout(ActorLayout* layout, void* buffer);

void BuildBoneSkinOrientationMatrix(sBone* node, MtxPtr out);

void initHandItemActorEntry(ActorObjectTable* table, u16 index, u16 slot, ActorLayout* layout);

void initCharacterActorEntry(ActorObjectEntry* entry, u16 buffer, u16 slot, ActorLayout* layout, void* anim,
                                    int arg5);

void* initHandItemActorBuffers(void);

#endif // !__MODEL_OBJINIT_H_
