#ifndef __MENUS_CHALLENGE_CHALLENGE_MAP_MODELS_H_
#define __MENUS_CHALLENGE_CHALLENGE_MAP_MODELS_H_

#include "mssbTypes.h"
#include "C3/actor.h"
#include "C3/anim.h"
#include "Dolphin/vec.h"
#include "main/model/character_model.h"
#include "menus/challenge/challenge_map_objects.h"

// The relocated file table of a loaded character model.
#define MODEL_FILES(model) ((u32 *)(model)->modelData)

extern struct HugeAnimStruct *hugeAnimStructPtr;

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
void mapModels_setActorVisible(int idx, u8 visible);
void mapModels_queueActorAnim(int slot, int sequence, u8 loopAnim, u8 start, u8 keepRootMotion, s16 frame, u8 mirrored, int blendFrames);
void mapModels_startActorAnim(int slot, int sequence, u8 loopAnim, u8 keepRootMotion, s16 frame, u8 mirrored, u8 blendFrames);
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

extern MapObjectAnims mapObjectAnims;
extern MapObjectAnims *mapObjectAnimsPtr;

#endif // !__MENUS_CHALLENGE_CHALLENGE_MAP_MODELS_H_
