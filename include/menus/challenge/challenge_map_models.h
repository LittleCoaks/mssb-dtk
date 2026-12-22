#ifndef __MENUS_CHALLENGE_CHALLENGE_MAP_MODELS_H_
#define __MENUS_CHALLENGE_CHALLENGE_MAP_MODELS_H_

#include "mssbTypes.h"

void mapModels_updateObjects(void);
void mapModels_drawObjects(void);
void mapModels_setObjectsDrawn(f32 x);
void mapModels_createCupObjects(void);
void mapModels_unpackCups(void);
void mapModels_createMapObjects(void);
void mapModels_clearObjects(void);
void mapModels_initObjects(s32 slot, s32 start, s32 count, int animA, int animB);
void mapModels_unpackMap(void);
BOOL mapModels_isActorAnimAtStart(int slot);
void mapModels_setActorVisible(int idx, u8 val);
void mapModels_queueActorAnim(int slot, int sequence, u8 boneParam, u8 mode, u8 alternateRange, s16 frame, u8 attach, int blendFrames);
void mapModels_startActorAnim(int slot, int sequence, u8 boneParam, u8 alternateRange, s16 frame, u8 attach, u8 blendFrames);
void mapModels_updateActorAnims(void);
struct ActorObjectEntry;
void mapModels_setActorLight(struct ActorObjectEntry *obj);
void mapModels_setupActor(u8 idx);
void mapModels_setupActors(s32 mode);
void mapModels_allocAnimBanks(void);
void mapModels_allocArchives(void);
void mapModels_allocActors(void);
void mapModels_loadCupsTask(void);
void mapModels_loadMapTask(void);
void mapModels_loadRecordsCharacterTask(void);
void mapModels_loadToadsworthTask(void);
void mapModels_loadActorsTask(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_MAP_MODELS_H_
