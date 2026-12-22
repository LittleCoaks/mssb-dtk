#ifndef __MODEL_ACTOR_OBJECT_H_
#define __MODEL_ACTOR_OBJECT_H_

#include "mssbTypes.h"
#include "main/model/File_0x800bdd74.h"
#include "main/model/File_0x800bda94.h"
#include "main/model/File_0x800bdc88.h"

void updateActorObjectTable(ActorObjectTable* table, Mtx m);
void applyActorControl(ActorObjectEntry* entry);

#endif // !__MODEL_ACTOR_OBJECT_H_
