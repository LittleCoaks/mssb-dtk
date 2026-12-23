#ifndef __MAIN_MODEL_ACTOR_DRAW_TABLE_H_
#define __MAIN_MODEL_ACTOR_DRAW_TABLE_H_

#include "mssbTypes.h"
#include "main/model/actor_object.h"
#include "C3/actor.h"
#include "Dolphin/mtx.h"

// Functions defined in model/actor_draw_table.c (0x800BD478-0x800BD8C4).
void storeActorDrawArgs(void* actor, int mode, ...);

void attachShadowDisplayObjects(ActorObjectEntry* entry, ActorLayoutFile* layout);
void drawActorObjectTable(ActorObjectTable* table, Mtx cam);

#endif // !__MAIN_MODEL_ACTOR_DRAW_TABLE_H_
