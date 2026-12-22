#ifndef __MAIN_MODEL_MODEL_H_
#define __MAIN_MODEL_MODEL_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "game/stadium/stadium_framework.h"
#include "Dolphin/vec.h"

BOOL LoadModel(void* obj);

BOOL loadHandItems(void* actor);

BOOL preloadBatterAnimBank(int index);

BOOL preloadBatterModel(int index);

BOOL preloadBatterSecondaryModel(int index);

BOOL loadLineupCharacters(int team);

void setupAnimationModelMemory(void);

void allocMatchModelMemory(int mode);

struct ActorObjectTable;
struct _ShadowState;

void lineupModelLoadTask(void);

BOOL loadLineupCharacters(int team);
void loadBallModelsTask(void);
void shadowMapBeginCallback(struct ActorObjectTable** table, struct _ShadowState* state);
void drawActorShadow(StadiumModel *model, Mtx m);
void initBallModels(void);

void copyAnimationStructures(void);

BOOL getAnimationCollisionOffset(int animIdx, int node, Vec* out);

struct _VecXYZ;

BOOL getAnimRelatedCoordinates(int objIndex, int part, struct _VecXYZ* out);

void QueueCharacterAnimation(int objIndex, int animId, int loop, int keepRootMotion, int startFrame, u8 mirrored, int blendFrames);
void AnimateCharacter(int objIndex, int animId, int loop, int start, int keepRootMotion, s16 startFrame, u8 mirrored, int blendFrames);

BOOL loadFielderActors(int charID);

int loadAndAnimateCharacter(int charSlot, int objSlot);

BOOL loadCharacterAnimation(int charID);

void initStadiumLighting(void);

void setupStadiumAndPropLights(void);

void applyUniformScaleToObject(f32 scale, int model);

void applyNonUniformScaleToObject(f32 x, f32 y, f32 z, int model);

void baseballCTRLSetScale(f32 x, f32 y, f32 z, int model);

// Shows the hand/bat model `slot` of player `playerIdx` by giving its body bone a
// display object (sBone.dispObj); attach == 0 clears it. Slot -> bone id:
// handAttachBoneIDs.
void setHandModelAttached(s32 playerIdx, s32 slot, BOOL attach);

void setStadiumDrawHook(void (*func)(Mtx view, int flag, u32 pass));
void clearStadiumDrawHooks(void);

void resetGameStadiumStateOnExit(void);

void resetAnimObjects(void);

void initToyFieldCoins(void);

#define SHORT_TABLE_COUNT 120
#define SHORT_TABLE_END 0xFFFF

typedef struct {
    /*0x000*/ u8 _000[0x72];
    /*0x072*/ u16 order[SHORT_TABLE_COUNT];
    /*0x162*/ u16 slot[SHORT_TABLE_COUNT];
    /*0x252*/ E(s8, CHAR_ID) charId;
} MirrorBoneOwner;

void initMirrorBoneMap(MirrorBoneOwner* owner);

#endif // !__MAIN_MODEL_MODEL_H_
