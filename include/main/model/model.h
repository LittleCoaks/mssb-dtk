#ifndef __MAIN_MODEL_MODEL_H_
#define __MAIN_MODEL_MODEL_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"
#include "main/text/text.h"
#include "main/model/character_model.h"
#include "main/model/actor_object.h"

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
struct _StadiumModel;

void lineupModelLoadTask(void);

BOOL loadLineupCharacters(int team);
void loadBallModelsTask(void);
void shadowMapBeginCallback(struct ActorObjectTable** table, struct _ShadowState* state);
void drawActorShadow(struct _StadiumModel* model, Mtx m);
void initBallModels(void);

void copyAnimationStructures(void);

BOOL getAnimationCollisionOffset(int animIdx, int node, Vec* out);

struct _VecXYZ;

#if VERSION < VERSION_JP // only the demos have it, and nothing calls it
s32 getCharacterPartMtx(int objIndex, int part, Mtx* out);
#endif
BOOL getCharacterPartPosition(int objIndex, int part, struct _VecXYZ* out);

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
    /*0x000*/ u8 _000[US_JP_DEMO(0x72, 0x72, 0x70)]; // the demos' CharacterModel has no forcedAnimFrame before these
    /*0x072*/ u16 order[SHORT_TABLE_COUNT];
    /*0x162*/ u16 slot[SHORT_TABLE_COUNT];
    /*0x252*/ E(s8, CHAR_ID) charId;
} MirrorBoneOwner;

void initMirrorBoneMap(MirrorBoneOwner* owner);

extern u8 highLevelSimulationFlag[4];
void initFontTextureBanks(void);
void resetScreenTextBlocks(void);
void relocateTextBank(TextBank* bank);
ActorObjectEntry* getAnimObjectActor(CharacterModel* obj);
CharacterModel* selectToyFieldActor(CharacterModel* obj, BOOL second);
void attachPropToBone36(s32 index, int hand);
u32 getDrawingActorObject(void* unused);
void clearAllActorTevCallbacks(void);
void clearActorTevCallback(s8 index);
void setActorTevCallback(s8 index, u32 value);
f32 (*makeBillboardRotation(Mtx a, Mtx out))[4];
void releaseFielderObjects(void);
void releaseRunnerObjects(void);
void releaseObjectParts(int index);
void releaseAnimObject(int index);
void setupHandItemModel(HandPart* block, void* texPalette, u8* partIndex);
void allocHandItemSets(s32 count);
void bindObjectHandPose(s32 index, void* file, void* data);
int loadRunnerActor(int team, int idx, int slot);
#if VERSION >= VERSION_JP
int loadSingleCharacter(int charId, int slot, int handedness, int lineupIndex);
#else // the demos always use the lineup's first entry
int loadSingleCharacter(int charId, int slot, int handedness);
#endif
int loadPoolCharacter(int charId, int slot);
BOOL loadAllMinigameAnimBanks(void);
void setupToyFieldSecondaryModel(CharacterModel* obj);
void freeAnimBankMemory(void);
void allocToyFieldAnimBanks(void);
void freeMinigameAnimBanks(void);
void allocMinigameAnimBanks(void);
void startMatchModelInit(void);
void startMinigameModelInit(void);
void startLineupModelLoad(void);
void drawShadowMap(void);
void restoreAnimationStructures(void);
void setCharacterMirrored(int index, int mirrored);
s32 countHalfUnitStepsToGround(int index, int mode);
void setCharacterRootMotion(int index, BOOL alt);
void resetCharacterAnimStates(int unused);
void setLightsForStadium(int stadium);
void setCustomLights(u8 (*lights)[10], int count);
void initLightsFromStadiumParams(void);
void setCharacterCastsShadow(int index, int enable);
void updateModelAnimations(void);
void drawScene3D(void);
void applyCharacterActorControls(void);

#endif // !__MAIN_MODEL_MODEL_H_
