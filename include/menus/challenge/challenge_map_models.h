#ifndef __MENUS_CHALLENGE_CHALLENGE_MAP_MODELS_H_
#define __MENUS_CHALLENGE_CHALLENGE_MAP_MODELS_H_

#include "mssbTypes.h"
#include "C3/actor.h"
#include "C3/anim.h"
#include "Dolphin/vec.h"
#include "main/model/actor_util.h"

// One hand of a character model.
typedef struct MapModelHand {
    /* 0x00 */ u32 *archive;
    /* 0x04 */ ActRelatedEffect effect;
    /* 0x60 */ u8 slot; // hugeAnimStruct.modelEntries index of the hand's model
    /* 0x61 */ u8 _61[3];
} MapModelHand; // size: 0x64

typedef struct MapModelHands {
    MapModelHand parts[2];
    u8 _C8[4];
    E(u8, BOOL) active;
    u8 _CD[0xD4 - 0xCD];
} MapModelHands; // size: 0xD4

// A character on the map: the 0x27C-byte object behind hugeAnimStruct.pool.
typedef struct MapModel {
    Actor *actor;
    u8 _04[4];
    u32 *archive;
    u8 _0C[0x10 - 0xC];
    ANIMBank *banks[5]; // [0] is the one the map uses
    u8 _24[0x2C - 0x24];
    MapModelHand *_2C; // always NULL here; its use matches one hand
    MapModelHands *animState;
    Vec pos;
    Vec rotation;
    f32 frameScale;
    u8 _50[0x5C - 0x50];
    u32 _5C;
    s16 previousSequence;
    s16 sequence;
    s16 nextSequence;
    s16 queuedSequence;
    s16 frame;
    s16 _6A;
    s16 nextFrame;
    s16 queuedFrame;
    u8 _70[0x162 - 0x70];
    u16 boneMap[120];
    E(s8, CHAR_ID) character;
    u8 _253;
    u8 slot;
    s8 slotIndex;
    u8 _256;
    s8 _257;
    u8 _258[0x25D - 0x258];
    E(u8, BOOL) isVisible;
    u8 transitionMode;
    u8 _25F;
    u8 nextBoneParam;
    u8 _261;
    u8 _262;
    u8 nextAlternateRange;
    u8 _264;
    u8 _265;
    u8 nextAttach;
    u8 _267;
    u8 _268;
    u8 _269;
    u8 nextBlendFrames;
    u8 _26B;
    u8 _26C;
    u8 _26D;
    u8 _26E;
    u8 _26F;
    u8 _270[0x277 - 0x270];
    u8 alpha;
    u8 _278[0x27C - 0x278];
} MapModel; // size: 0x27C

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
