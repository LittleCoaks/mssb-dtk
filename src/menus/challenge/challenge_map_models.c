#include "menus/challenge/challenge_map_models.h"
#include "menus/challenge/rep_08E8.h"
#include "menus/system/menu_actor.h"
#include "stl/math.h"
#define REP_HEADER_DATA_FN getRepHeaderData_challengeMapModels
#include "header_rep_data.h"
#include "main/model/actor_array.h"
#include "C3/anim.h"
#include "C3/actor/act.h"
#include "main/model/File_0x800bdd74.h"
#include "Dolphin/OS/OSCache.h"
#include "C3/skinning.h"
#include "game/match_setup/match_loading.h"
#include "main/file/assets.h"
#include "menus/challenge/challenge_tables.h"

typedef struct Rep0F60AnimPart {
    u32 *archive;
    u8 _04[0x14 - 4];
    f32 speed;
    u8 _18[0x64 - 0x18];
} Rep0F60AnimPart;

typedef struct Rep0F60AnimState {
    Rep0F60AnimPart parts[2];
    u8 _C8[4];
    E(u8, BOOL) active;
    u8 _CD[0xD4 - 0xCD];
} Rep0F60AnimState;

typedef struct Rep0F60Obj {
    Actor *actor;
    u8 _04[4];
    u32 *archive;
    u8 _0C[0x10 - 0xC];
    ANIMBank *bank;
    u8 _14[0x2C - 0x14];
    void *_2C;
    Rep0F60AnimState *animState;
    u8 _34[0x40 - 0x34];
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
    u8 _25D;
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
    u8 _270[0x27C - 0x270];
} Rep0F60Obj;

typedef struct Rep0F60Slot {
    void *layout;
    void *geometry;
    void *texture;
} Rep0F60Slot;

typedef struct Rep0F60Huge {
    u8 _0000[0x60];
    ActorObjectTable *models;
    u8 _64[4];
    ActorObjectTable *actorTable;
    u8 _006C[0xAC - 0x6C];
    int lights[4];
    u8 _00BC[0x13C - 0xBC];
    void *_13C;
    Rep0F60AnimState animStates[13];
    Rep0F60Obj records[13];
    Rep0F60Obj *objects[13];
    u8 _2C84[0x2C88 - 0x2C84];
    u8 *unk2C88;
    u8 *archivePool;
    u32 unk2C90;
    u8 _2C94[0x2D6A - 0x2C94];
    s8 unk2D6A[0x2D94 - 0x2D6A];
    MenuActorEntry *actorEntries;
    u8 _2D98[0x2D9C - 0x2D98];
    s32 *archive;
    union {
        Rep0F60Slot slots[19];
        void *sourceWords[19 * 3];
    };
    u8 _2E84[0x3078 - 0x2E84];
    u16 actorCount;
    u8 _307A;
} Rep0F60Huge;

extern Rep0F60Huge hugeAnimStruct;

typedef struct Rep0F60ChallengeFile {
    u32 _00;
    u32 _04;
    u32 _08;
    u32 _0C;
} Rep0F60ChallengeFile;

void fn_2_8ACDC(void);

extern MatchFileDescriptor CharacterHandFiles[];
extern MatchFileDescriptor HandPoseEventSetFiles[];

Rep0F60ChallengeFile ChallengeMapCharacterFiles[13] = {
    { ASSET_PROP_CHALLENGE_MAP_MARIO },
    { ASSET_PROP_CHALLENGE_MAP_PEACH },
    { ASSET_PROP_CHALLENGE_MAP_WARIO },
    { ASSET_PROP_CHALLENGE_MAP_DONKEY_KONG },
    { ASSET_PROP_CHALLENGE_MAP_YOSHI },
    { ASSET_PROP_CHALLENGE_MAP_BOWSER },
    { ASSET_PROP_CHALLENGE_MAP_BOWSER_JR },
    { ASSET_PROP_CHALLENGE_MAP_PIANTA_BLUE },
    { ASSET_PROP_CHALLENGE_MAP_TOAD_RED },
    { ASSET_PROP_CHALLENGE_MAP_MAGIKOOPA_BLUE },
    { ASSET_PROP_CHALLENGE_MAP_KOOPA_TROOPA_GREEN },
    { ASSET_PROP_CHALLENGE_MAP_SHY_GUY_RED },
    { ASSET_PROP_CHALLENGE_MAP_TOADSWORTH },
};

/* One challenge-map model per character, indexed by CHAR_ID. The records screen uses it too. */
MatchFileDescriptor CharacterChallengeMapModelFiles[NUM_CHOOSABLE_CHARACTERS] = {
    { ASSET_PROP_CHALLENGE_MAP_MARIO },
    { ASSET_PROP_CHALLENGE_MAP_LUIGI },
    { ASSET_PROP_CHALLENGE_MAP_DONKEY_KONG },
    { ASSET_PROP_CHALLENGE_MAP_DIDDY_KONG },
    { ASSET_PROP_CHALLENGE_MAP_PEACH },
    { ASSET_PROP_CHALLENGE_MAP_DAISY },
    { ASSET_PROP_CHALLENGE_MAP_YOSHI },
    { ASSET_PROP_CHALLENGE_MAP_BABY_MARIO },
    { ASSET_PROP_CHALLENGE_MAP_BABY_LUIGI },
    { ASSET_PROP_CHALLENGE_MAP_BOWSER },
    { ASSET_PROP_CHALLENGE_MAP_WARIO },
    { ASSET_PROP_CHALLENGE_MAP_WALUIGI },
    { ASSET_PROP_CHALLENGE_MAP_KOOPA_TROOPA_GREEN },
    { ASSET_PROP_CHALLENGE_MAP_TOAD_RED },
    { ASSET_PROP_CHALLENGE_MAP_BOO },
    { ASSET_PROP_CHALLENGE_MAP_TOADETTE },
    { ASSET_PROP_CHALLENGE_MAP_SHY_GUY_RED },
    { ASSET_PROP_CHALLENGE_MAP_BIRDO },
    { ASSET_PROP_CHALLENGE_MAP_MONTY_MOLE },
    { ASSET_PROP_CHALLENGE_MAP_BOWSER_JR },
    { ASSET_PROP_CHALLENGE_MAP_PARATROOPA_RED },
    { ASSET_PROP_CHALLENGE_MAP_PIANTA_BLUE },
    { ASSET_PROP_CHALLENGE_MAP_PARATROOPA_RED },
    { ASSET_PROP_CHALLENGE_MAP_PIANTA_YELLOW },
    { ASSET_PROP_CHALLENGE_MAP_NOKI_BLUE },
    { ASSET_PROP_CHALLENGE_MAP_NOKI_RED },
    { ASSET_PROP_CHALLENGE_MAP_NOKI_GREEN },
    { ASSET_PROP_CHALLENGE_MAP_HAMMER_BRO },
    { ASSET_PROP_CHALLENGE_MAP_TOADSWORTH },
    { ASSET_PROP_CHALLENGE_MAP_TOAD_BLUE },
    { ASSET_PROP_CHALLENGE_MAP_TOAD_YELLOW },
    { ASSET_PROP_CHALLENGE_MAP_TOAD_GREEN },
    { ASSET_PROP_CHALLENGE_MAP_TOAD_PURPLE },
    { ASSET_PROP_CHALLENGE_MAP_MAGIKOOPA_BLUE },
    { ASSET_PROP_CHALLENGE_MAP_MAGIKOOPA_RED },
    { ASSET_PROP_CHALLENGE_MAP_MAGIKOOPA_GREEN },
    { ASSET_PROP_CHALLENGE_MAP_MAGIKOOPA_YELLOW },
    { ASSET_PROP_CHALLENGE_MAP_KING_BOO },
    { ASSET_PROP_CHALLENGE_MAP_PETEY_PIRANHA },
    { ASSET_PROP_CHALLENGE_MAP_DIXIE_KONG },
    { ASSET_PROP_CHALLENGE_MAP_GOOMBA },
    { ASSET_PROP_CHALLENGE_MAP_PARAGOOMBA },
    { ASSET_PROP_CHALLENGE_MAP_KOOPA_TROOPA_RED },
    { ASSET_PROP_CHALLENGE_MAP_PARATROOPA_GREEN },
    { ASSET_PROP_CHALLENGE_MAP_SHY_GUY_BLUE },
    { ASSET_PROP_CHALLENGE_MAP_SHY_GUY_YELLOW },
    { ASSET_PROP_CHALLENGE_MAP_SHY_GUY_GREEN },
    { ASSET_PROP_CHALLENGE_MAP_SHY_GUY_BLACK },
    { ASSET_PROP_CHALLENGE_MAP_DRY_BONES_GRAY },
    { ASSET_PROP_CHALLENGE_MAP_DRY_BONES_GREEN },
    { ASSET_PROP_CHALLENGE_MAP_DRY_BONES_RED },
    { ASSET_PROP_CHALLENGE_MAP_DRY_BONES_BLUE },
    { ASSET_PROP_CHALLENGE_MAP_FIRE_BRO },
    { ASSET_PROP_CHALLENGE_MAP_BOOMERANG_BRO },
};

/*
 * Records screen character (menuWork->selectedCharacter, 0..31: one per
 * character, colour variants left out) -> CHAR_ID. Same values as the DOL's
 * recordsCharacterToCharID. mapModels_loadRecordsCharacterTask indexes CharacterChallengeMapModelFiles through it.
 */
E(u32, CHAR_ID) recordsCharacterToCharID_menus[32] = {
    CHAR_ID_MARIO, CHAR_ID_LUIGI, CHAR_ID_DK, CHAR_ID_DIDDY,
    CHAR_ID_PEACH, CHAR_ID_DAISY, CHAR_ID_YOSHI, CHAR_ID_BABYMARIO,
    CHAR_ID_BABYLUIGI, CHAR_ID_BOWSER, CHAR_ID_WARIO, CHAR_ID_WALUIGI,
    CHAR_ID_KOOPA_GREEN, CHAR_ID_TOAD_RED, CHAR_ID_BOO, CHAR_ID_TOADETTE,
    CHAR_ID_SHYGUY_RED, CHAR_ID_BIRDO, CHAR_ID_MONTY, CHAR_ID_BOWSERJR,
    CHAR_ID_PARATROOPA_RED, CHAR_ID_PIANTA_BLUE, CHAR_ID_NOKI_BLUE, CHAR_ID_BRO_HAMMER,
    CHAR_ID_TOADSWORTH, CHAR_ID_MAGIKOOPA_BLUE, CHAR_ID_KINGBOO, CHAR_ID_PETEY,
    CHAR_ID_DIXIE, CHAR_ID_GOOMBA, CHAR_ID_PARAGOOMBA, CHAR_ID_DRYBONES_GRAY,
};

/* Unreferenced; captain_model_load.c has the same pair of pointers. */
MatchFileDescriptor *lbl_2_data_2FE40 = CharacterHandFiles;
MatchFileDescriptor *lbl_2_data_2FE44 = HandPoseEventSetFiles;

MatchFileDescriptor challengeMapModelsFileDescriptor[1] = {
    { ASSET_PROP_CHALLENGE_MAP_GROUND },
};

MatchFileDescriptor cupModelsFileDescriptorChallengeMap[1] = {
    { ASSET_PROP_MUSHROOM_CUP },
};

void *lbl_2_data_2FE68[5] = { NULL, NULL, NULL, (void *)2, (void *)fn_2_8ACDC };

u8 mapModelHandParts[8] = {
    0x05, 0x06, 0x09, 0x0B, 0x07, 0x08, 0x0A, 0x0C,
};

u32 mapModelHandPoseCategories[10] = {
    1, 1, 5, 5, 5, 5, 5, 5, 2, 5,
};

u32 mapModelHandPoseAnims[10] = {
    2, 0xB, 4, 7, 0xA, 2, 8, 0xB, 0x26, 0,
};

Vec mapObjectRotation = { 0.0f, 0.0f, 0.0f };

Vec mapObjectPrevPos = { 0.0f, 0.0f, 0.0f };


typedef struct {
    u8 _000000[0x197706];
    s16 selectedRow;
    u8 _197708[0x197746 - 0x197708];
    s16 modelCount;
} MapModelState;

extern MapModelState *menuWork;
extern E(u8, CHAR_ID) recordsCharacterToCharID[32];

void setLITLightPtr(void *light);
void *_OSAllocFromHeap(s32 alignment, s32 size);
void LoadActorLayout(void *a);
void convertGeometryAndSknHeader(void *geo, void *skn);
void haveActLayoutPointToGeoHeader(void *a, void *b);
void convertTextureHeader(void *a);
void UpdateTexturePalettePointers(void *a, void *b);
void animateBallRelated(void *table, u16 index, u16 slot, void *data, int anim, int arg5);
void *ARAMTransfer(void *file, s32 arg1, s32 arg2, s32 arg3);
void removeCurrentDrawingItem(void);
void saveMenuHeapMarks(void);
void fn_80052D70(void);
void menuCamera_snapToPreset(void);
extern void *currentDrawingItem;
extern s8 lbl_803C6CF8[];
extern u8 lbl_80366158[];
extern u8 highLevelSimulationFlag;
void *memset(void *dst, s32 value, u32 size);
void characterAndBallDisplayRelated(ActorObjectEntry *entry, u16 buffer, u16 slot, ActorLayout *layout, void *anim,
                                    int skin);
void ACTShareBoneDisplayObject(void *actor, u16 bone, s32 a, s32 b);
void setHandModelAttached(s32 idx, s32 hand, BOOL attach);
void adjustInternalPointers(void *p);
void fn_80014990(s32 idx, void *a, void *b);
void ACTActorRelated(void *a, void *b);
void fn_800B2C08(void *a, u16 b);
void initShortsHandleCompressedDiskReads(void *rec);
void fn_800126EC(void *dst, void *src, void *tbl);
void fn_800638B4(void *rec, void *actor);
void fn_80063010(void *rec, void *actor);
void fn_8004B7B4(void *rec, void *actor);
void fn_800637BC(void *rec, void *actor);
void fn_800637D4(void *rec, void *actor);
void startActorFadeTask(void *rec, void *actor);
void fn_80062ED4(void *rec, void *actor);
void initSpecialHandBones(void *rec, void *actor);
void fn_80014204(s32 count);
void *initObjectBuffers(void);
extern void *challengeState;
void menuCamera_setPreset(s32 a);
void menuCamera_setFollowSlot(s32 a);
void menuCamera_setEyeFollowsSlot(s32 a);
void menuCamera_setSpringPreset(s32 a);
void actorRelated(void *a, u32 b, u32 c);
void fn_8001B5EC(int slot, BOOL alternate);
void fn_8001B308(int slot, int attach);
extern u8 lbl_2_bss_1A81D4[];
u8 *getCameraByMode(s32 idx);
void fn_2_190DC(void *a, void *b);
ActorObjectEntry *getAnimObjectActor(void *obj);
f32 getActorBoneAnimTime(void *actor, u16 bone);
typedef struct Rep0F60AnimSet {
    u8 _00[0x10];
    ANIMBank *anims10[7];
    ANIMBank *anims2C[2];
    ANIMBank *anims34[7];
    u8 unk50[0x1D];
    u8 unk6D[0x7];
} Rep0F60AnimSet;

Rep0F60AnimSet mapObjectAnims;
Rep0F60AnimSet *mapObjectAnimsPtr;
Rep0F60Huge *hugeAnimStructPtr;
static f32 mapObjectMoveHeading;
void *memcpy(void *dst, const void *src, u32 size);
void storeActorDrawArgs(void *actor, int mode, ...);


// .text:0x0008EA80 size:0x2CC mapped:0x806CDB14
void mapModels_loadActorsTask(void) {
    u8 *item = (u8 *)currentDrawingItem;

    switch ((s8)item[0x28]) {
    case 0:
        hugeAnimStructPtr = &hugeAnimStruct;
        mapObjectAnimsPtr = &mapObjectAnims;
        *(s16 *)(item + 0x14) = 0;
        saveMenuHeapMarks();
        fn_80052D70();
        mapModels_allocActors();
        fn_2_48DB4();
        menuCamera_snapToPreset();
        item[0x28] = 1;
        break;
    case 1:
        hugeAnimStructPtr->records[*(s16 *)(item + 0x14)].archive = ARAMTransfer(&ChallengeMapCharacterFiles[*((u8 *)challengeState + 0x441C)], 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 2;
        break;
    case 2:
        if (lbl_803C6CF8[0x715] == 1) {
            item[0x28] = 3;
        }
        break;
    case 3:
        hugeAnimStructPtr->records[*(s16 *)(item + 0x14)].archive = ARAMTransfer(&ChallengeMapCharacterFiles[*(s16 *)(item + 0x14) + 5], 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 4;
        break;
    case 4:
        if (lbl_803C6CF8[0x715] == 1) {
            if (*(s16 *)(item + 0x14) == menuWork->modelCount) {
                item[0x28] = 5;
            } else {
                item[0x28] = 3;
            }
        }
        break;
    case 5:
        mapModels_setupActors(0);
        item[0x28] = 6;
        break;
    case 6:
        item[0x28] = 7;
        break;
    case 7:
        menuCamera_setPreset(0xB);
        menuCamera_setFollowSlot(0);
        menuCamera_setEyeFollowsSlot(0);
        menuCamera_setSpringPreset(1);
        menuCamera_snapToPreset();
        hugeAnimStructPtr->_307A = 2;
        *(s16 *)(*(u8 **)((u8 *)currentDrawingItem + 0x0C) + 0x10) = 1;
        removeCurrentDrawingItem();
        item[0x28] = 0;
        break;
    }
}

static inline void bindMapModel(s32 i, s32 slot) {
    hugeAnimStructPtr->objects[i] = &hugeAnimStruct.records[i];
    hugeAnimStructPtr->objects[i]->slotIndex = slot;
    hugeAnimStructPtr->objects[i]->slot = slot;
}

static inline void loadMapModels(BOOL useToadsworth) {
    s32 i;
    s16 modelSlot;
    CHAR_ID character;
    CHAR_ID toadsworth = CHAR_ID_TOADSWORTH;

    for (i = 0; i < menuWork->modelCount; i++) {
        bindMapModel(i, (s16)i);
        character = useToadsworth ? toadsworth : recordsCharacterToCharID[menuWork->selectedRow];
        hugeAnimStructPtr->objects[i]->character = (u8)character;
        modelSlot = i;
        mapModels_setupActor(modelSlot);
    }
}

// .text:0x0008E8A4 size:0x1DC mapped:0x806CD938
void mapModels_loadToadsworthTask(void) {
    u8 *item = (u8 *)currentDrawingItem;

    switch ((s8)item[0x28]) {
    case 0:
        hugeAnimStructPtr = &hugeAnimStruct;
        *(s16 *)(item + 0x14) = 0;
        saveMenuHeapMarks();
        fn_80052D70();
        mapModels_allocActors();
        fn_2_48DB4();
        menuCamera_snapToPreset();
        item[0x28] = 1;
        break;
    case 1:
        hugeAnimStructPtr->records[*(s16 *)(item + 0x14)].archive = ARAMTransfer(&ChallengeMapCharacterFiles[*(s16 *)(item + 0x16)], 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 2;
        break;
    case 2:
        if (lbl_803C6CF8[0x715] == 1) {
            item[0x28] = 5;
        }
        break;
    case 5:
        loadMapModels(TRUE);
        item[0x28] = 6;
        break;
    case 6:
        hugeAnimStructPtr->_307A = 2;
        *(s16 *)(*(u8 **)((u8 *)currentDrawingItem + 0x0C) + 0x10) = 1;
        removeCurrentDrawingItem();
        item[0x28] = 0;
        break;
    }
}

// .text:0x0008E6A4 size:0x200 mapped:0x806CD738
void mapModels_loadRecordsCharacterTask(void) {
    u8 *item = (u8 *)currentDrawingItem;

    switch ((s8)item[0x28]) {
    case 0:
        hugeAnimStructPtr = &hugeAnimStruct;
        *(s16 *)(item + 0x14) = 0;
        saveMenuHeapMarks();
        fn_80052D70();
        mapModels_allocActors();
        fn_2_48DB4();
        menuCamera_snapToPreset();
        item[0x28] = 1;
        break;
    case 1:
        /* item + 0x16: the records screen character (records_screen.c sets it). */
        hugeAnimStructPtr->records[*(s16 *)(item + 0x14)].archive = ARAMTransfer(&CharacterChallengeMapModelFiles[recordsCharacterToCharID_menus[*(s16 *)(item + 0x16)]], 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 2;
        break;
    case 2:
        if (lbl_803C6CF8[0x715] == 1) {
            item[0x28] = 5;
        }
        break;
    case 5:
        loadMapModels(FALSE);
        item[0x28] = 6;
        break;
    case 6:
        hugeAnimStructPtr->_307A = 2;
        *(s16 *)(*(u8 **)((u8 *)currentDrawingItem + 0x0C) + 0x10) = 1;
        removeCurrentDrawingItem();
        item[0x28] = 0;
        break;
    }
}

// .text:0x0008E478 size:0x22C mapped:0x806CD50C
void mapModels_loadMapTask(void) {
    u8 *item = (u8 *)currentDrawingItem;

    switch ((s8)item[0x28]) {
    case 0:
        hugeAnimStructPtr = &hugeAnimStruct;
        *(s16 *)(item + 0x14) = 0;
        item[0x28] = 1;
        break;
    case 1:
        hugeAnimStructPtr->archive = ARAMTransfer(challengeMapModelsFileDescriptor, 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 2;
        break;
    case 2:
        if (lbl_803C6CF8[0x715] == 1) {
            item[0x28] = 5;
        }
        break;
    case 5:
        mapModels_unpackMap();
        item[0x28] = 6;
        break;
    case 6:
        mapModels_createMapObjects();
        mapModels_clearObjects();
        fn_80052D70();
        *((u8 *)menuWork + 0x1978F3) = 1;
        hugeAnimStructPtr->_307A = 4;
        *(s16 *)(*(u8 **)((u8 *)currentDrawingItem + 0x0C) + 0x10) = 1;
        removeCurrentDrawingItem();
        item[0x28] = 0;
        break;
    }
}

// .text:0x0008DFB0 size:0x4C8 mapped:0x806CD044
void mapModels_loadCupsTask(void) {
    u8 *item = (u8 *)currentDrawingItem;

    switch ((s8)item[0x28]) {
    case 0:
        hugeAnimStructPtr = &hugeAnimStruct;
        *(s16 *)(item + 0x14) = 0;
        saveMenuHeapMarks();
        fn_80052D70();
        fn_2_48DB4();
        menuCamera_snapToPreset();
        item[0x28] = 1;
        break;
    case 1:
        menuWork->modelCount = 0;
        hugeAnimStructPtr->archive = ARAMTransfer(cupModelsFileDescriptorChallengeMap, 0, 0, 0);
        *(s16 *)(item + 0x14) += 1;
        item[0x28] = 2;
        break;
    case 2:
        if (lbl_803C6CF8[0x715] == 1) {
            item[0x28] = 5;
        }
        break;
    case 5:
        mapModels_unpackCups();
        item[0x28] = 6;
        break;
    case 6:
        mapModels_createCupObjects();
        mapModels_clearObjects();
        fn_80052D70();
        item[0x28] = 7;
        break;
    case 7:
        item[0x28] = 8;
        break;
    case 8:
        hugeAnimStructPtr->_307A = 3;
        item[0x28] = 9;
        break;
    case 9:
        item[0x28] = 10;
        break;
    case 10:
        hugeAnimStructPtr->_307A = 3;
        *(s16 *)(*(u8 **)((u8 *)currentDrawingItem + 0x0C) + 0x10) = 1;
        removeCurrentDrawingItem();
        item[0x28] = 0;
        break;
    }
}

// .text:0x0008DCD8 size:0x2D8 mapped:0x806CCD6C
#pragma dont_inline on
void mapModels_allocActors(void) {
    s32 i;

    mapModels_allocArchives();
    mapModels_allocAnimBanks();

    initActorArray(menuWork->modelCount);
    fn_80014204(menuWork->modelCount);
    hugeAnimStructPtr->_13C = initObjectBuffers();

    for (i = 0; i < menuWork->modelCount; i++) {
        hugeAnimStructPtr->records[i].slotIndex = i;
        hugeAnimStructPtr->objects[i] = NULL;
        hugeAnimStructPtr->unk2D6A[i] = -1;
        hugeAnimStructPtr->records[i]._257 = -1;
    }

    for (i = 0; i < 9; i++) {
        *((s8 *)hugeAnimStructPtr + 0x2D7F + i) = -1;
    }
    for (i = 0; i < 4; i++) {
        *((s8 *)hugeAnimStructPtr + 0x2D89 + i) = -1;
    }
    *((u8 *)hugeAnimStructPtr + 0x2D77) = 0;
    *((u8 *)hugeAnimStructPtr + 0x2D7B) = 0;
}
#pragma dont_inline reset

// .text:0x0008DC00 size:0xD8 mapped:0x806CCC94
void mapModels_allocArchives(void) {
    s32 i;
    u32 max = 0;
    s32 stride;

    for (i = 0; i < 13; i++) {
        u32 v = ChallengeMapCharacterFiles[i]._04 & 0x0FFFFFFF;

        if (max < v) {
            max = v;
        }
    }
    stride = (max + 0x1F) & ~0x1F;
    hugeAnimStructPtr->archivePool = _OSAllocFromHeap(32, stride * menuWork->modelCount);
    for (i = 0; i < menuWork->modelCount; i++) {
        hugeAnimStructPtr->records[i].archive = (u32 *)(hugeAnimStructPtr->archivePool + i * stride);
    }
}

// .text:0x0008DB14 size:0xEC mapped:0x806CCBA8
void mapModels_allocAnimBanks(void) {
    s32 i;
    u32 max = 0;
    u32 stride;

    for (i = 0; i < menuWork->modelCount; i++) {
        u32 v = ChallengeMapCharacterFiles[i]._04 & 0x0FFFFFFF;

        if (max < v) {
            max = v;
        }
    }
    stride = (max + 0x1F) & ~0x1F;
    hugeAnimStructPtr->unk2C90 = stride;
    hugeAnimStructPtr->unk2C88 = _OSAllocFromHeap(32, stride * menuWork->modelCount);
    for (i = 0; i < menuWork->modelCount; i++) {
        hugeAnimStructPtr->records[i].bank = NULL;
    }
}

// .text:0x0008D9DC size:0x138 mapped:0x806CCA70
void mapModels_setupActors(s32 mode) {
    s32 i;
    s16 modelSlot;

    for (i = 0; i < menuWork->modelCount; i++) {
        bindMapModel(i, (s16)i);
        switch (mode) {
        case 0:
            hugeAnimStructPtr->objects[i]->character = lbl_2_data_3CD0[i];
            break;
        case 1:
            hugeAnimStructPtr->objects[i]->character = CHAR_ID_TOADSWORTH;
            break;
        case 2:
            hugeAnimStructPtr->objects[i]->character = recordsCharacterToCharID[menuWork->selectedRow];
            break;
        }
        modelSlot = i;
        mapModels_setupActor(modelSlot);
    }
}

static inline BOOL usesSpecialHands(E(s8, CHAR_ID) character) {
    BOOL special = FALSE;

    if (character == CHAR_ID_MONTY || character == CHAR_ID_PETEY || character == CHAR_ID_GOOMBA ||
        character == CHAR_ID_PARAGOOMBA) {
        special = TRUE;
    }
    return special != FALSE;
}

// .text:0x0008D270 size:0x76C mapped:0x806CC304
void mapModels_setupActor(u8 idx) {
    s32 slot;
    Rep0F60Obj *obj = &hugeAnimStructPtr->records[idx];
    void *texture;
    ActorObjectEntry *entry = getAnimObjectActor(obj);
    ActorLayout *layout;
    void *geometry;
    void *skin;
    ActorObjectEntry *model;
    Rep0F60AnimState *anim;
    u16 count;
    int i;
    s32 id;
    s32 handA;
    s32 handB;
    u32 bone;
    void *sub;
    u32 *base = obj->archive;
    void *sub2;

    for (i = 0; i < 15; i++) {
        if (obj->archive[i] == 0) {
            break;
        }
        obj->archive[i] = (u32)base + base[i];
    }
    texture = (void *)obj->archive[0];
    convertTextureHeader(texture);
    if (obj->archive[1] != 0) {
        layout = (ActorLayout *)obj->archive[1];
        geometry = (void *)obj->archive[2];
        skin = (void *)obj->archive[3];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geometry, skin);
        haveActLayoutPointToGeoHeader(layout, geometry);
        UpdateTexturePalettePointers(geometry, texture);
    } else {
        return;
    }
    obj->bank = (ANIMBank *)obj->archive[4];
    ANIMGet(obj->bank);
    characterAndBallDisplayRelated(entry, obj->slotIndex, idx, layout, obj->bank, (int)skin);
    model = &hugeAnimStructPtr->models->entries[idx];
    if (obj == NULL && hugeAnimStructPtr->models == NULL && model == NULL) {
        return;
    }
    count = model->actor->totalBones;
    memset(obj->boneMap, 0xFF, sizeof(obj->boneMap));
    for (i = 0; i < count; i++) {
        bone = model->actor->boneArray[i]->boneID;
        if (bone != 0xFFFF) {
            obj->boneMap[(u16)bone] = i;
        }
    }
    bone = obj->boneMap[19];
    callDSInsertListObject((UnkB2B4C *)entry->actor, bone);
    bone = obj->boneMap[25];
    callDSInsertListObject((UnkB2B4C *)entry->actor, bone);
    bone = obj->boneMap[36];
    callDSInsertListObject((UnkB2B4C *)entry->actor, bone);
    obj->actor = entry->actor;
    id = obj->boneMap[3];
    if (id != 0xFFFF) {
        fn_800B2B54((UnkB2B4C *)obj->actor, id, 0xD);
    }
    storeActorDrawArgs(entry, 4, hugeAnimStructPtr->lights[0], hugeAnimStructPtr->lights[1], hugeAnimStructPtr->lights[2],
                hugeAnimStructPtr->lights[3]);
    obj->rotation.x = obj->rotation.y = obj->rotation.z = 0.0f;
    CTRLSetTranslation(&entry->control, 0.0f, 0.0f, 0.0f);
    CTRLSetRotation(&entry->control, 0.0f, 0.0f, 0.0f);
    entry->speed = 0.5f;
    entry->speedPending = TRUE;
    id = obj->boneMap[3];
    if (id != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
        entry->actor->boneArray[(u16)id]->unk136 = 1;
    }
    id = obj->boneMap[2];
    if (id != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
        entry->actor->boneArray[(u16)id]->unk136 = 1;
    }
    id = obj->boneMap[1];
    if (id != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
        entry->actor->boneArray[(u16)id]->unk136 = 1;
    }
    id = obj->boneMap[36];
    if (id != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
    }
    id = obj->boneMap[46];
    if (id != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
        entry->actor->boneArray[(u16)id]->unk136 = 1;
    }
    anim = &hugeAnimStructPtr->animStates[obj->slotIndex];
    if (obj->archive[5] != 0) {
        obj->animState = &hugeAnimStructPtr->animStates[idx];
        anim->parts[0].archive = obj->archive;
        fn_800126EC(&anim->parts[0], texture, &mapModelHandParts[0]);
        anim->parts[1].archive = obj->archive;
        fn_800126EC(&anim->parts[1], texture, &mapModelHandParts[4]);
    }
    if ((u8)usesSpecialHands(obj->character) & 1) {
        switch (obj->character) {
        case CHAR_ID_MONTY:
            handA = 4;
            handB = 5;
            break;
        case CHAR_ID_PETEY:
            handA = 2;
            handB = 3;
            break;
        case CHAR_ID_GOOMBA:
        case CHAR_ID_PARAGOOMBA:
            handA = 6;
            handB = 7;
            break;
        }
    } else {
        handA = 1;
        handB = 0;
    }
    slot = idx;
    setHandModelAttached(slot, handA, TRUE);
    setHandModelAttached(slot, handB, TRUE);
    obj->_2C = NULL;
    sub = (void *)obj->archive[13];
    if (sub != NULL) {
        sub2 = (void *)obj->archive[14];
        if (sub2 != NULL) {
            adjustInternalPointers(sub);
            fn_80014990(slot, sub, sub2);
            ACTActorRelated(sub, entry);
        }
    }
    obj->animState->active = TRUE;
    obj->animState->parts[1].speed = 0.5f;
    obj->animState->parts[0].speed = 0.5f;
    fn_800B2C08(entry->actor, obj->boneMap[4]);
    initShortsHandleCompressedDiskReads(obj);
    entry->callback = mapModels_setActorLight;
    obj->previousSequence = -1;
    obj->sequence = -1;
    obj->nextSequence = -1;
    obj->queuedSequence = -1;
    obj->frame = -1;
    obj->_6A = -1;
    obj->nextFrame = -1;
    obj->queuedFrame = -1;
    obj->_25D = 0;
    obj->transitionMode = 0;
    obj->_25F = 0;
    obj->nextBoneParam = 0;
    obj->_261 = 0;
    obj->_262 = 1;
    obj->nextAlternateRange = 1;
    obj->_264 = 1;
    obj->_265 = 0;
    obj->nextAttach = 0;
    obj->_267 = 0;
    obj->_268 = 0;
    obj->_269 = 0;
    obj->nextBlendFrames = 0;
    obj->_26B = 0;
    obj->_26C = 0;
    obj->_26D = 0;
    obj->_26E = 0;
    obj->_270[0] = 0;
    obj->_270[1] = 0;
    obj->_270[2] = 0;
    obj->_270[3] = 0;
    obj->_270[7] = 0xFF;
    obj->_5C = 0;
    obj->frameScale = 0.5f;
    switch (obj->character) {
    case CHAR_ID_DK:
        fn_800638B4(obj, entry);
        break;
    case CHAR_ID_YOSHI:
    case CHAR_ID_WARIO:
        entry->actor->unk99 = 1;
        break;
    case CHAR_ID_MAGIKOOPA_BLUE:
    case CHAR_ID_MAGIKOOPA_RED:
    case CHAR_ID_MAGIKOOPA_GREEN:
    case CHAR_ID_MAGIKOOPA_YELLOW:
        fn_80063010(obj, entry);
        break;
    case CHAR_ID_BOWSERJR:
        fn_8004B7B4(obj, entry);
        break;
    case CHAR_ID_KOOPA_GREEN:
    case CHAR_ID_KOOPA_RED:
        entry->actor->unk99 = 1;
        break;
    case CHAR_ID_NOKI_BLUE:
    case CHAR_ID_NOKI_RED:
    case CHAR_ID_NOKI_GREEN:
        entry->actor->unk99 = 1;
        break;
    case CHAR_ID_PARATROOPA_RED:
    case CHAR_ID_PARATROOPA_GREEN:
        fn_800637BC(obj, entry);
        break;
    case CHAR_ID_PETEY:
        entry->actor->unk99 = 1;
        initSpecialHandBones(obj, entry);
        break;
    case CHAR_ID_PARAGOOMBA:
        fn_800637D4(obj, entry);
        /* fall through */
    case CHAR_ID_MONTY:
    case CHAR_ID_GOOMBA:
        initSpecialHandBones(obj, entry);
        break;
    case CHAR_ID_BOO:
    case CHAR_ID_KINGBOO:
        startActorFadeTask(obj, entry);
        break;
    case CHAR_ID_SHYGUY_RED:
    case CHAR_ID_SHYGUY_BLUE:
    case CHAR_ID_SHYGUY_YELLOW:
    case CHAR_ID_SHYGUY_GREEN:
    case CHAR_ID_SHYGUY_BLACK:
        fn_80062ED4(obj, entry);
        break;
    }
    mapModels_startActorAnim(slot, 0, 1, 1, 0, 0, 0);
}

// .text:0x0008D24C size:0x24 mapped:0x806CC2E0
void mapModels_setActorLight(ActorObjectEntry *obj) {
    setLITLightPtr((void *)obj->drawArgs[0]);
}

// .text:0x0008D024 size:0x228 mapped:0x806CC0B8
void mapModels_updateActorAnims(void) {
    Rep0F60Obj *obj;
    s32 i;
    s32 boneIdx;
    f32 time;

    for (i = 0; i < menuWork->modelCount; i++) {
        obj = hugeAnimStructPtr->objects[i];
        if (obj == NULL || obj->_25D == 0) {
            continue;
        }
        if (obj->_6A < 0x258 && lbl_80366158[0x28] == 0 && highLevelSimulationFlag == 0 && obj->_26F == 0) {
            obj->_6A++;
        }
        time = 1.0f;
        if (hugeAnimStruct.objects[i] != NULL) {
            boneIdx = hugeAnimStruct.objects[i]->boneMap[4];
        } else {
            boneIdx = 0xFFFF;
        }
        if (boneIdx != 0xFFFF) {
            time = getActorBoneAnimTime(*(void **)getAnimObjectActor(obj), boneIdx);
        }
        obj->frame = time / obj->frameScale;

        if (obj->transitionMode == 1 || (obj->transitionMode == 2 && obj->frame == 0 && obj->_6A > 1) || obj->sequence == -1) {
            if (obj->nextSequence >= 0) {
                mapModels_startActorAnim(i, obj->nextSequence, obj->nextBoneParam, obj->nextAlternateRange, obj->nextFrame, obj->nextAttach, obj->nextBlendFrames);
                obj->previousSequence = obj->sequence;
                obj->sequence = obj->nextSequence;
                obj->nextSequence = -1;
                obj->_25F = obj->nextBoneParam;
                obj->_262 = obj->nextAlternateRange;
                obj->_265 = obj->nextAttach;
                obj->_269 = obj->nextBlendFrames;
                obj->_26C = obj->_26D;
                obj->_6A = 0;
                if (obj->queuedSequence >= 0) {
                    obj->nextSequence = obj->queuedSequence;
                    obj->nextFrame = obj->queuedFrame;
                    obj->nextBoneParam = obj->_261;
                    obj->nextAlternateRange = obj->_264;
                    obj->transitionMode = 2;
                    obj->nextAttach = obj->_267;
                    obj->nextBlendFrames = obj->_26B;
                    obj->_26D = obj->_26E;
                    obj->queuedSequence = -1;
                    continue;
                }
            }
            obj->transitionMode = 0;
        }
    }
}

// .text:0x0008CD58 size:0x2CC mapped:0x806CBDEC
void mapModels_startActorAnim(int slot, int sequence, u8 boneParam, u8 alternateRange, s16 frame, u8 attach, u8 blendFrames) {
    f32 scale = 0.0f;
    Rep0F60Obj *obj = hugeAnimStructPtr->objects[slot];
    u32 tableA;
    u32 tableB;
    ActorObjectEntry *entry;
    u16 bone;
    ANIMBank *anim;

    if (slot == 4) {
        tableA = 1;
        tableB = 0;
    } else {
        tableA = mapModelHandPoseCategories[sequence];
        tableB = mapModelHandPoseAnims[sequence];
    }
    if (obj == NULL) {
        return;
    }
    entry = getAnimObjectActor(obj);
    if (blendFrames != 0) {
        scale = 1.0f / (f32)blendFrames;
    }
    if (obj->_26C == 0) {
        bone = (hugeAnimStruct.objects[slot] != NULL) ? hugeAnimStruct.objects[slot]->boneMap[4] : 0xFFFF;
        fn_800B2B54((UnkB2B4C *)obj->actor, bone, 13);
    } else {
        bone = (hugeAnimStruct.objects[slot] != NULL) ? hugeAnimStruct.objects[slot]->boneMap[4] : 0xFFFF;
        fn_800B2B54((UnkB2B4C *)obj->actor, bone, 1);
        bone = (hugeAnimStruct.objects[slot] != NULL) ? hugeAnimStruct.objects[slot]->boneMap[4] : 0xFFFF;
        fn_800B2B54((UnkB2B4C *)entry->actor, bone, 1);
        fn_800B2B4C((UnkB2B4C *)entry->actor, 0.125f);
        entry->actor->unk8C = 0.0f;
    }
    if (obj->_2C != NULL) {
        actorRelated((u8 *)obj->_2C + 4, tableA, tableB);
    }
    if (obj->animState != NULL && obj->animState->active) {
        actorRelated((u8 *)obj->animState + 0x68, tableA, tableB);
        actorRelated((u8 *)obj->animState + 4, tableA, tableB);
    }
    anim = obj->bank;
    if (anim != NULL) {
        if (sequence >= anim->numSequences) {
            return;
        }
        if (sequence < 0) {
            return;
        }
        entry->anim = anim;
        entry->seqNum = sequence;
        entry->frame = 0.0f;
        entry->animPending = TRUE;
        entry->speedPending = entry->framePending = anim != NULL;
        entry->blendTime = scale;
    }
    if (boneParam != 0) {
        entry->boneParam = 3;
    } else {
        entry->boneParam = 2;
    }
    entry->frame = frame * obj->frameScale;
    entry->framePending = TRUE;
    fn_8001B5EC(slot, alternateRange);
    fn_8001B308(slot, attach);
    obj->_268 = alternateRange;
}

// .text:0x0008CCCC size:0x8C mapped:0x806CBD60
void mapModels_queueActorAnim(int slot, int sequence, u8 boneParam, u8 mode, u8 alternateRange, s16 frame, u8 attach, int blendFrames) {
    Rep0F60Obj *obj = hugeAnimStructPtr->objects[slot];

    if (obj == NULL) {
        return;
    }
    if (mode == 1 && obj->sequence == sequence) {
        return;
    }
    if (mode == 3) {
        mode = 1;
    }
    obj->nextSequence = sequence;
    obj->nextFrame = frame;
    obj->nextBoneParam = boneParam;
    obj->transitionMode = mode;
    obj->nextAlternateRange = alternateRange;
    obj->nextAttach = attach;
    obj->_26D = 0;
    if (blendFrames == -1) {
        obj->nextBlendFrames = 5;
    } else {
        obj->nextBlendFrames = blendFrames;
    }
    obj->queuedSequence = -1;
}

// .text:0x0008CCAC size:0x20 mapped:0x806CBD40
void mapModels_setActorVisible(int idx, u8 val) {
    u8 *rec = (u8 *)hugeAnimStructPtr + idx * 0x27C + 0xC04;

    if (rec != NULL) {
        rec[0x25D] = val;
    }
}

// .text:0x0008CC88 size:0x24 mapped:0x806CBD1C
BOOL mapModels_isActorAnimAtStart(int slot) {
    return hugeAnimStruct.objects[slot]->frame == 0;
}

// .text:0x0008C910 size:0x378 mapped:0x806CB9A4
void mapModels_unpackMap(void) {
    int k;
    s32 *offsets;
    int i;
    void *layout;
    void *geometry;
    void *texture;

    hugeAnimStructPtr->actorCount = 0;
    offsets = hugeAnimStructPtr->archive;
    for (i = 0; i < 57; i++) {
        hugeAnimStructPtr->sourceWords[i] = (u8 *)offsets + offsets[i];
    }
    for (k = 0; k < 7; i++, k++) {
        mapObjectAnimsPtr->anims10[k] = (ANIMBank *)((u8 *)offsets + offsets[i]);
        ANIMGet(mapObjectAnimsPtr->anims10[k]);
    }
    for (k = 0; k < 2; i++, k++) {
        mapObjectAnimsPtr->anims2C[k] = (ANIMBank *)((u8 *)offsets + offsets[i]);
        ANIMGet(mapObjectAnimsPtr->anims2C[k]);
    }
    mapObjectAnimsPtr->anims34[0] = (ANIMBank *)((u8 *)offsets + offsets[i]);
    ANIMGet(mapObjectAnimsPtr->anims34[0]);
    mapObjectAnimsPtr->anims34[1] = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 1)]);
    ANIMGet(mapObjectAnimsPtr->anims34[1]);
    mapObjectAnimsPtr->anims34[2] = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 2)]);
    ANIMGet(mapObjectAnimsPtr->anims34[2]);
    mapObjectAnimsPtr->anims34[3] = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 3)]);
    ANIMGet(mapObjectAnimsPtr->anims34[3]);
    mapObjectAnimsPtr->anims34[4] = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 4)]);
    ANIMGet(mapObjectAnimsPtr->anims34[4]);
    mapObjectAnimsPtr->anims34[5] = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 5)]);
    ANIMGet(mapObjectAnimsPtr->anims34[5]);
    mapObjectAnimsPtr->anims34[6] = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 6)]);
    ANIMGet(mapObjectAnimsPtr->anims34[6]);
    for (i = 0; i < 19; i++) {
        layout = hugeAnimStructPtr->slots[i].layout;
        geometry = hugeAnimStructPtr->slots[i].geometry;
        texture = hugeAnimStructPtr->slots[i].texture;
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geometry, NULL);
        haveActLayoutPointToGeoHeader(layout, geometry);
        convertTextureHeader(texture);
        UpdateTexturePalettePointers(geometry, texture);
    }
}

// .text:0x0008C80C size:0x104 mapped:0x806CB8A0
void mapModels_initObjects(s32 slot, s32 start, s32 count, int animA, int animB) {
    s32 i;

    for (i = start; i < start + count; i++) {
        animateBallRelated(hugeAnimStructPtr->actorTable, (u16)i, (u16)i,
                           hugeAnimStructPtr->slots[slot].layout, animA, animB);
        hugeAnimStructPtr->actorTable->entries[i].actor->unk99 = 1;
        storeActorDrawArgs(&hugeAnimStructPtr->actorTable->entries[i], 4,
                    hugeAnimStructPtr->lights[0], hugeAnimStructPtr->lights[1],
                    hugeAnimStructPtr->lights[2], hugeAnimStructPtr->lights[3]);
        CTRLSetTranslation(&hugeAnimStructPtr->actorTable->entries[i].control, 0.0f, 0.0f, 0.0f);
        CTRLSetRotation(&hugeAnimStructPtr->actorTable->entries[i].control, 0.0f, 0.0f, 0.0f);
    }
}

// .text:0x0008C724 size:0xE8 mapped:0x806CB7B8
void mapModels_clearObjects(void) {
    int i;

    for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
        hugeAnimStructPtr->actorEntries[i].pos.x = 0.0f;
        hugeAnimStructPtr->actorEntries[i].pos.y = 0.0f;
        hugeAnimStructPtr->actorEntries[i].pos.z = 0.0f;
        hugeAnimStructPtr->actorEntries[i].rotation.x = 0.0f;
        hugeAnimStructPtr->actorEntries[i].rotation.y = 0.0f;
        hugeAnimStructPtr->actorEntries[i].rotation.z = 0.0f;
        hugeAnimStructPtr->actorEntries[i].unk26 = 0;
        hugeAnimStructPtr->actorEntries[i].unk0 = NULL;
        hugeAnimStructPtr->actorTable->entries[i].applyControl = 0;
    }
}

// .text:0x0008B418 size:0x130C mapped:0x806CA4AC
void mapModels_createMapObjects(void) {
    hugeAnimStructPtr->actorCount = 0x1D;
    hugeAnimStructPtr->actorEntries = _OSAllocFromHeap(32, hugeAnimStructPtr->actorCount * sizeof(MenuActorEntry));
    hugeAnimStructPtr->actorTable = ActorObjectInitTable(hugeAnimStructPtr->actorCount);
    mapModels_initObjects(0, 0, 1, 0, 0);
    mapModels_initObjects(1, 1, 1, 0, 0);
    mapModels_initObjects(2, 2, 1, 0, 0);
    mapModels_initObjects(3, 3, 1, 0, 0);
    mapModels_initObjects(4, 4, 1, 0, 0);
    mapModels_initObjects(5, 5, 1, 0, 0);
    mapModels_initObjects(6, 6, 1, 0, 0);
    mapModels_initObjects(7, 7, 1, 0, 0);
    mapModels_initObjects(8, 8, 1, 0, 0);
    mapModels_initObjects(9, 9, 1, 0, 0);
    mapModels_initObjects(10, 10, 1, 0, 0);
    mapModels_initObjects(10, 11, 1, 0, 0);
    mapModels_initObjects(10, 12, 1, 0, 0);
    mapModels_initObjects(10, 13, 1, 0, 0);
    mapModels_initObjects(10, 14, 1, 0, 0);
    mapModels_initObjects(10, 15, 1, 0, 0);
    mapModels_initObjects(11, 16, 1, 0, 0);
    mapModels_initObjects(11, 17, 1, 0, 0);
    mapModels_initObjects(11, 18, 1, 0, 0);
    mapModels_initObjects(11, 19, 1, 0, 0);
    mapModels_initObjects(11, 20, 1, 0, 0);
    mapModels_initObjects(11, 21, 1, 0, 0);
    mapModels_initObjects(12, 22, 1, 0, 0);
    mapModels_initObjects(13, 23, 1, 0, 0);
    mapModels_initObjects(14, 24, 1, 0, 0);
    mapModels_initObjects(15, 25, 1, 0, 0);
    mapModels_initObjects(16, 26, 1, 0, 0);
    mapModels_initObjects(17, 27, 1, 0, 0);
    mapModels_initObjects(18, 28, 1, 0, 0);
}

// .text:0x0008B2C0 size:0x158 mapped:0x806CA354
void mapModels_unpackCups(void) {
    int i;
    s32 *offsets;
    void *layout;
    void *geometry;
    void *texture;

    hugeAnimStructPtr->actorCount = 0;
    offsets = hugeAnimStructPtr->archive;
    for (i = 0; i < 12; i++) {
        hugeAnimStructPtr->sourceWords[i] = (u8 *)offsets + offsets[i];
    }
    for (i = 0; i < 4; i++) {
        layout = hugeAnimStructPtr->slots[i].layout;
        geometry = hugeAnimStructPtr->slots[i].geometry;
        texture = hugeAnimStructPtr->slots[i].texture;
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geometry, NULL);
        haveActLayoutPointToGeoHeader(layout, geometry);
        convertTextureHeader(texture);
        UpdateTexturePalettePointers(geometry, texture);
    }
}

// .text:0x0008B158 size:0x168 mapped:0x806CA1EC
void mapModels_createCupObjects(void) {
    s32 i;

    hugeAnimStructPtr->actorCount = 4;
    hugeAnimStructPtr->actorEntries = _OSAllocFromHeap(32, hugeAnimStructPtr->actorCount * sizeof(MenuActorEntry));
    hugeAnimStructPtr->actorTable = ActorObjectInitTable(hugeAnimStructPtr->actorCount);
    for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
        mapModels_initObjects(i, i, 1, 0, 0);
    }
}

// .text:0x0008B118 size:0x40 mapped:0x806CA1AC
void mapModels_setObjectsDrawn(f32 x) {
    if (x) {
        hugeAnimStructPtr->_307A = 3;
    } else {
        hugeAnimStructPtr->_307A = 0;
    }
}

// .text:0x0008AEE0 size:0x238 mapped:0x806C9F74
void mapModels_drawObjects(void) {
    mapModels_updateObjects();
    PSMTXCopy((MtxPtr)lbl_2_bss_1A81D4, (MtxPtr)(getCameraByMode(0) + 0x40));
    fn_2_190DC(hugeAnimStructPtr->actorTable, getCameraByMode(0) + 0x40);
}

// .text:0x0008ACE0 size:0x200 mapped:0x806C9D74
void mapModels_updateObjects(void) {
    MenuActorEntry *rec;
    s32 i;
    Vec position;
    Vec delta;

    for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
        rec = &hugeAnimStructPtr->actorEntries[i];
        memcpy(&position, &rec->pos, sizeof(Vec));
        PSVECSubtract(&position, &mapObjectPrevPos, &delta);
        delta.x *= -1.0f;
        delta.z *= -1.0f;
        if (delta.x != 0.0f || delta.z != 0.0f) {
            mapObjectMoveHeading = atan2Safe(delta.z, delta.x);
        }
        memcpy(&mapObjectPrevPos, &rec->pos, sizeof(Vec));
        if (position.x != 0.0f) {
            rec->pos.x = position.x / 2;
        }
        if (position.y != 0.0f) {
            rec->pos.y = position.y / 2;
        }
        if (position.z != 0.0f) {
            rec->pos.z = position.z / 2;
        }
        mapObjectRotation.y = rec->rotation.y;
        CTRLSetTranslation(&hugeAnimStructPtr->actorTable->entries[i].control, position.x, position.y, position.z);
        CTRLSetRotation(&hugeAnimStructPtr->actorTable->entries[i].control,
                        mapObjectRotation.x * RAD2DEG,
                        mapObjectRotation.y * RAD2DEG,
                        mapObjectRotation.z * RAD2DEG);
        hugeAnimStructPtr->actorTable->entries[i].applyControl = mapObjectAnimsPtr->unk50[i];
    }
}
