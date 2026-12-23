#ifndef __MENUS_CAPTAIN_SELECT_CAPTAIN_MODEL_LOAD_H_
#define __MENUS_CAPTAIN_SELECT_CAPTAIN_MODEL_LOAD_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct ActorObjectTable;

void captainSelectLoadScreen(void);
void captainSelect_setShowModelOnLoad(int port, int value);
void captainSelectLoad_applyActorAnims(struct ActorObjectTable *table, MtxPtr view);

extern f32 captainSelectCameraStart[3];
extern f32 captainModelScreenOffsets[2][3];
void captainSelect_setModelVisible(int idx, int flag);

#endif // !__MENUS_CAPTAIN_SELECT_CAPTAIN_MODEL_LOAD_H_
