#include "menus/challenge/challenge_map_models.h"
#include "menus/challenge/rep_08E8.h"
#include "menus/system/menu_actor.h"
#include "menus/system/menu_camera.h"
#include "static/UnknownHomes_Static.h"
#include "stl/math.h"
#include "menus/system/menu_work_buffer.h"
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
#include "menus/challenge/challenge_work.h"
#include "menus/challenge/challenge_map_objects.h"
#include "main/system/system_state.h"
#include "main/file/dvd_cancel.h"

#define HUGE_ANIM_OBJECT_T CharacterModel
#define HUGE_ANIM_RECORD_T HandItemSet
#include "HugeAnimStruct.h"
#include "main/system/system_state.h"
#include "main/system/video_rate.h"

// The mode argument of mapModels_setupActors: which characters go on the actors.
typedef enum MapModelSetupMode {
    MAP_MODEL_SETUP_MAP_ACTORS = 0,
    MAP_MODEL_SETUP_TOADSWORTH = 1,
    MAP_MODEL_SETUP_RECORDS = 2,
} MapModelSetupMode;

// The map character files: six captains, Bowser Jr., five minigame hosts and Toadsworth.
#define CHALLENGE_MAP_CHARACTER_FILE_COUNT 13

// Task phases of the map model load tasks. Each task has its own steps; the two character tasks share one list.
typedef enum MapModelsLoadActorsPhase {
    LOAD_ACTORS_START,
    LOAD_ACTORS_TRANSFER_CAPTAIN,
    LOAD_ACTORS_WAIT_CAPTAIN,
    LOAD_ACTORS_TRANSFER_HOST,
    LOAD_ACTORS_WAIT_HOST,
    LOAD_ACTORS_SETUP,
    // 6 only moves on to the finish step, so it stays a number.
    LOAD_ACTORS_FINISH = 7,
} MapModelsLoadActorsPhase;

typedef enum MapModelsLoadCharacterPhase {
    LOAD_CHARACTER_START,
    LOAD_CHARACTER_TRANSFER,
    LOAD_CHARACTER_WAIT_DISK,
    LOAD_CHARACTER_SETUP_ACTORS = 5,
    LOAD_CHARACTER_FINISH,
} MapModelsLoadCharacterPhase;

typedef enum MapModelsLoadMapPhase {
    LOAD_MAP_START,
    LOAD_MAP_TRANSFER,
    LOAD_MAP_WAIT_DISK,
    LOAD_MAP_UNPACK = 5,
    LOAD_MAP_CREATE_OBJECTS_FINISH, // creates the objects, then ends the task
} MapModelsLoadMapPhase;

typedef enum MapModelsLoadCupsPhase {
    LOAD_CUPS_START,
    LOAD_CUPS_TRANSFER,
    LOAD_CUPS_WAIT_DISK,
    LOAD_CUPS_UNPACK = 5,
    LOAD_CUPS_CREATE_OBJECTS,
    // 7 to 9 only move on one step each, so they stay numbers. Step 8 also sets hugeAnimStruct.drawMode to HUGE_ANIM_DRAW_OBJECTS.
    LOAD_CUPS_FINISH = 10,
} MapModelsLoadCupsPhase;

void fn_2_8ACDC(void);

extern MatchFileDescriptor CharacterHandFiles[];
extern MatchFileDescriptor HandPoseEventSetFiles[];

MatchFileDescriptor ChallengeMapCharacterFiles[CHALLENGE_MAP_CHARACTER_FILE_COUNT] = {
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

/* Unreferenced; model.c and challenge_star_missions.c have the same pair of pointers. */
MatchFileDescriptor *characterHandFiles_mapModels = CharacterHandFiles;
MatchFileDescriptor *handPoseFiles_mapModels = HandPoseEventSetFiles;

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

// Hand pose that goes with each animation sequence, as selectMorphTrack's category and animation.
u32 mapModelHandPoseCategories[10] = {
    1, 1, 5, 5, 5, 5, 5, 5, 2, 5,
};

u32 mapModelHandPoseAnims[10] = {
    2, 0xB, 4, 7, 0xA, 2, 8, 0xB, 0x26, 0,
};

Vec mapObjectRotation = { 0.0f, 0.0f, 0.0f };

// Position of the last object mapModels_updateObjects handled: one value for all of them.
Vec lastMapObjectPos = { 0.0f, 0.0f, 0.0f };

extern E(u8, CHAR_ID) recordsCharacterToCharID[32];

void setLITLightPtr(void *light);
void *_OSAllocFromHeap(s32 alignment, s32 size);
void LoadActorLayout(void *a);
void convertGeometryAndSknHeader(void *geo, void *skn);
void haveActLayoutPointToGeoHeader(void *a, void *b);
void convertTextureHeader(void *a);
void UpdateTexturePalettePointers(void *a, void *b);
void initActorObjectEntry(void *table, u16 index, u16 slot, void *data, int anim, int arg5);
void *ARAMTransfer(void *file, s32 arg1, s32 arg2, s32 arg3);
void removeCurrentDrawingItem(void);
void saveMenuHeapMarks(void);
void initCameras(void);
void menuCamera_snapToPreset(void);
extern u8 highLevelSimulationFlag;
void *memset(void *dst, s32 value, u32 size);
void initCharacterActorEntry(ActorObjectEntry *entry, u16 buffer, u16 slot, ActorLayout *layout, void *anim,
                                    int skin);
void ACTShareBoneDisplayObject(void *actor, u16 bone, s32 a, s32 b);
void setHandModelAttached(s32 idx, s32 hand, BOOL attach);
void relocateMorphFile(void *p);
void bindObjectHandPose(s32 idx, void *a, void *b);
void bindMorphTracksToActor(void *a, void *b);
void fn_800B2C08(void *a, u16 b);
void initMirrorBoneMap(void *rec);
void setupHandItemModel(void *dst, void *src, void *tbl);
void setDonkeyKongMirrorCallback(void *rec, void *actor);
void setMagikoopaMirrorCallback(void *rec, void *actor);
void hideBowserJrSpareHandPart(void *rec, void *actor);
void setParatroopaMirrorCallback(void *rec, void *actor);
void setParagoombaMirrorCallback(void *rec, void *actor);
void startActorFadeTask(void *rec, void *actor);
void setShyGuyMirrorBones(void *rec, void *actor);
void initSpecialHandBones(void *rec, void *actor);
void allocHandItemSets(s32 count);
void *initHandItemActorBuffers(void);
void menuCamera_setPreset(s32 a);
void menuCamera_setFollowSlot(s32 a);
void menuCamera_setEyeFollowsSlot(s32 a);
void menuCamera_setSpringPreset(s32 a);
void setCharacterRootMotion(int slot, BOOL alternate);
void setCharacterMirrored(int slot, int attach);
void captainSelectLoad_applyActorAnims(void *a, void *b);
ActorObjectEntry *getAnimObjectActor(void *obj);
f32 getActorBoneAnimTime(void *actor, u16 bone);
#define ACTOR_ENTRIES ((MenuActorEntry *)hugeAnimStructPtr->actorEntries)

MapObjectAnims mapObjectAnims;
MapObjectAnims *mapObjectAnimsPtr;
HugeAnimStruct *hugeAnimStructPtr;
static f32 lastMapObjectMoveHeading;
void *memcpy(void *dst, const void *src, u32 size);
void storeActorDrawArgs(void *actor, int mode, ...);


// Tells the parent task that this one is done, then removes it.
static inline void finishTask(ChallengeTask *task) {
    currentDrawingItem->currentDrawingItem->state = SCENE_STATE_DONE;
    removeCurrentDrawingItem();
    task->phase = 0;
}

// .text:0x0008EA80 size:0x2CC mapped:0x806CDB14
void mapModels_loadActorsTask(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case LOAD_ACTORS_START:
        hugeAnimStructPtr = &hugeAnimStruct;
        mapObjectAnimsPtr = &mapObjectAnims;
        task->timer = 0;
        saveMenuHeapMarks();
        initCameras();
        mapModels_allocActors();
        initMenuModelLights();
        menuCamera_snapToPreset();
        task->phase = LOAD_ACTORS_TRANSFER_CAPTAIN;
        break;
    case LOAD_ACTORS_TRANSFER_CAPTAIN:
        hugeAnimStructPtr->poolObjects[task->timer].modelData = ARAMTransfer(&ChallengeMapCharacterFiles[challengeState->captain], 0, 0, 0);
        task->timer += 1;
        task->phase = LOAD_ACTORS_WAIT_CAPTAIN;
        break;
    case LOAD_ACTORS_WAIT_CAPTAIN:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            task->phase = LOAD_ACTORS_TRANSFER_HOST;
        }
        break;
    case LOAD_ACTORS_TRANSFER_HOST:
        hugeAnimStructPtr->poolObjects[task->timer].modelData = ARAMTransfer(&ChallengeMapCharacterFiles[task->timer + 5], 0, 0, 0);
        task->timer += 1;
        task->phase = LOAD_ACTORS_WAIT_HOST;
        break;
    case LOAD_ACTORS_WAIT_HOST:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            if (task->timer == menuWork->actorCount) {
                task->phase = LOAD_ACTORS_SETUP;
            } else {
                task->phase = LOAD_ACTORS_TRANSFER_HOST;
            }
        }
        break;
    case LOAD_ACTORS_SETUP:
        mapModels_setupActors(MAP_MODEL_SETUP_MAP_ACTORS);
        task->phase = 6;
        break;
    case 6:
        task->phase = LOAD_ACTORS_FINISH;
        break;
    case LOAD_ACTORS_FINISH:
        menuCamera_setPreset(0xB);
        menuCamera_setFollowSlot(MAP_ACTOR_PLAYER);
        menuCamera_setEyeFollowsSlot(0);
        menuCamera_setSpringPreset(1);
        menuCamera_snapToPreset();
        hugeAnimStructPtr->drawMode = HUGE_ANIM_DRAW_CHARACTERS;
        finishTask(task);
        break;
    }
}

static inline void bindMapModel(s32 i, s32 slot) {
    hugeAnimStructPtr->objectPtrs[i] = &hugeAnimStruct.poolObjects[i];
    hugeAnimStructPtr->objectPtrs[i]->actorSlot = slot;
    hugeAnimStructPtr->objectPtrs[i]->objIndex = slot;
}

static inline void loadMapModels(BOOL useToadsworth) {
    s32 i;
    s16 modelSlot;
    CHAR_ID character;
    CHAR_ID toadsworth = CHAR_ID_TOADSWORTH;

    for (i = 0; i < menuWork->actorCount; i++) {
        bindMapModel(i, (s16)i);
        character = useToadsworth ? toadsworth : recordsCharacterToCharID[menuWork->gridCharacter];
        hugeAnimStructPtr->objectPtrs[i]->charId = (u8)character;
        modelSlot = i;
        mapModels_setupActor(modelSlot);
    }
}

// .text:0x0008E8A4 size:0x1DC mapped:0x806CD938
void mapModels_loadToadsworthTask(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case LOAD_CHARACTER_START:
        hugeAnimStructPtr = &hugeAnimStruct;
        task->timer = 0;
        saveMenuHeapMarks();
        initCameras();
        mapModels_allocActors();
        initMenuModelLights();
        menuCamera_snapToPreset();
        task->phase = LOAD_CHARACTER_TRANSFER;
        break;
    case LOAD_CHARACTER_TRANSFER:
        hugeAnimStructPtr->poolObjects[task->timer].modelData = ARAMTransfer(&ChallengeMapCharacterFiles[task->arg], 0, 0, 0);
        task->timer += 1;
        task->phase = LOAD_CHARACTER_WAIT_DISK;
        break;
    case LOAD_CHARACTER_WAIT_DISK:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            task->phase = LOAD_CHARACTER_SETUP_ACTORS;
        }
        break;
    case LOAD_CHARACTER_SETUP_ACTORS:
        loadMapModels(TRUE);
        task->phase = LOAD_CHARACTER_FINISH;
        break;
    case LOAD_CHARACTER_FINISH:
        hugeAnimStructPtr->drawMode = HUGE_ANIM_DRAW_CHARACTERS;
        finishTask(task);
        break;
    }
}

// .text:0x0008E6A4 size:0x200 mapped:0x806CD738
void mapModels_loadRecordsCharacterTask(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case LOAD_CHARACTER_START:
        hugeAnimStructPtr = &hugeAnimStruct;
        task->timer = 0;
        saveMenuHeapMarks();
        initCameras();
        mapModels_allocActors();
        initMenuModelLights();
        menuCamera_snapToPreset();
        task->phase = LOAD_CHARACTER_TRANSFER;
        break;
    case LOAD_CHARACTER_TRANSFER:
        /* task->arg: the records screen character (records_screen.c sets it). */
        hugeAnimStructPtr->poolObjects[task->timer].modelData = ARAMTransfer(&CharacterChallengeMapModelFiles[recordsCharacterToCharID_menus[task->arg]], 0, 0, 0);
        task->timer += 1;
        task->phase = LOAD_CHARACTER_WAIT_DISK;
        break;
    case LOAD_CHARACTER_WAIT_DISK:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            task->phase = LOAD_CHARACTER_SETUP_ACTORS;
        }
        break;
    case LOAD_CHARACTER_SETUP_ACTORS:
        loadMapModels(FALSE);
        task->phase = LOAD_CHARACTER_FINISH;
        break;
    case LOAD_CHARACTER_FINISH:
        hugeAnimStructPtr->drawMode = HUGE_ANIM_DRAW_CHARACTERS;
        finishTask(task);
        break;
    }
}

// .text:0x0008E478 size:0x22C mapped:0x806CD50C
void mapModels_loadMapTask(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case LOAD_MAP_START:
        hugeAnimStructPtr = &hugeAnimStruct;
        task->timer = 0;
        task->phase = LOAD_MAP_TRANSFER;
        break;
    case LOAD_MAP_TRANSFER:
        hugeAnimStructPtr->archive = ARAMTransfer(challengeMapModelsFileDescriptor, 0, 0, 0);
        task->timer += 1;
        task->phase = LOAD_MAP_WAIT_DISK;
        break;
    case LOAD_MAP_WAIT_DISK:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            task->phase = LOAD_MAP_UNPACK;
        }
        break;
    case LOAD_MAP_UNPACK:
        mapModels_unpackMap();
        task->phase = LOAD_MAP_CREATE_OBJECTS_FINISH;
        break;
    case LOAD_MAP_CREATE_OBJECTS_FINISH:
        mapModels_createMapObjects();
        mapModels_clearObjects();
        initCameras();
        menuWork->mapModelsLoaded = TRUE; // the map models are loaded
        hugeAnimStructPtr->drawMode = HUGE_ANIM_DRAW_CHARACTERS_OVERLAY;
        finishTask(task);
        break;
    }
}

// .text:0x0008DFB0 size:0x4C8 mapped:0x806CD044
void mapModels_loadCupsTask(void) {
    ChallengeTask *task = (ChallengeTask *)currentDrawingItem;

    switch (task->phase) {
    case LOAD_CUPS_START:
        hugeAnimStructPtr = &hugeAnimStruct;
        task->timer = 0;
        saveMenuHeapMarks();
        initCameras();
        initMenuModelLights();
        menuCamera_snapToPreset();
        task->phase = LOAD_CUPS_TRANSFER;
        break;
    case LOAD_CUPS_TRANSFER:
        menuWork->actorCount = 0;
        hugeAnimStructPtr->archive = ARAMTransfer(cupModelsFileDescriptorChallengeMap, 0, 0, 0);
        task->timer += 1;
        task->phase = LOAD_CUPS_WAIT_DISK;
        break;
    case LOAD_CUPS_WAIT_DISK:
        if (g_DiskLoader.loadStatus.bytes[1] == DISK_LOAD_NONE_RUNNING) {
            task->phase = LOAD_CUPS_UNPACK;
        }
        break;
    case LOAD_CUPS_UNPACK:
        mapModels_unpackCups();
        task->phase = LOAD_CUPS_CREATE_OBJECTS;
        break;
    case LOAD_CUPS_CREATE_OBJECTS:
        mapModels_createCupObjects();
        mapModels_clearObjects();
        initCameras();
        task->phase = 7;
        break;
    case 7:
        task->phase = 8;
        break;
    case 8:
        hugeAnimStructPtr->drawMode = HUGE_ANIM_DRAW_OBJECTS;
        task->phase = 9;
        break;
    case 9:
        task->phase = LOAD_CUPS_FINISH;
        break;
    case LOAD_CUPS_FINISH:
        hugeAnimStructPtr->drawMode = HUGE_ANIM_DRAW_OBJECTS;
        finishTask(task);
        break;
    }
}

// .text:0x0008DCD8 size:0x2D8 mapped:0x806CCD6C
// Without this, the three load tasks inline the function.
#pragma dont_inline on
void mapModels_allocActors(void) {
    s32 i;

    mapModels_allocArchives();
    mapModels_allocAnimBanks();

    initActorArray(menuWork->actorCount);
    allocHandItemSets(menuWork->actorCount);
    hugeAnimStructPtr->_013C = initHandItemActorBuffers();

    for (i = 0; i < menuWork->actorCount; i++) {
        hugeAnimStructPtr->poolObjects[i].actorSlot = i;
        hugeAnimStructPtr->objectPtrs[i] = NULL;
        hugeAnimStructPtr->slotOwner[i] = -1;
        hugeAnimStructPtr->poolObjects[i].player = -1;
    }

    for (i = 0; i < 9; i++) {
        ((s8 *)hugeAnimStructPtr->flags)[0x2D7F - 0x2D6A + i] = -1;
    }
    for (i = 0; i < 4; i++) {
        hugeAnimStructPtr->runnerCharId[i] = -1;
    }
    hugeAnimStructPtr->loadState = CHAR_LOAD_IDLE;
    hugeAnimStructPtr->_2D7A[1] = 0;
}
#pragma dont_inline reset

// .text:0x0008DC00 size:0xD8 mapped:0x806CCC94
void mapModels_allocArchives(void) {
    s32 i;
    u32 max = 0;
    s32 stride;

    for (i = 0; i < CHALLENGE_MAP_CHARACTER_FILE_COUNT; i++) {
        u32 v = ChallengeMapCharacterFiles[i]._4 & 0x0FFFFFFF;

        if (max < v) {
            max = v;
        }
    }
    stride = (max + 0x1F) & ~0x1F;
    hugeAnimStructPtr->modelData = _OSAllocFromHeap(32, stride * menuWork->actorCount);
    for (i = 0; i < menuWork->actorCount; i++) {
        hugeAnimStructPtr->poolObjects[i].modelData = ((u8 *)hugeAnimStructPtr->modelData + i * stride);
    }
}

// .text:0x0008DB14 size:0xEC mapped:0x806CCBA8
void mapModels_allocAnimBanks(void) {
    s32 i;
    u32 max = 0;
    u32 stride;

    for (i = 0; i < menuWork->actorCount; i++) {
        u32 v = ChallengeMapCharacterFiles[i]._4 & 0x0FFFFFFF;

        if (max < v) {
            max = v;
        }
    }
    stride = (max + 0x1F) & ~0x1F;
    hugeAnimStructPtr->_2C90 = stride;
    hugeAnimStructPtr->animBank = _OSAllocFromHeap(32, stride * menuWork->actorCount);
    for (i = 0; i < menuWork->actorCount; i++) {
        hugeAnimStructPtr->poolObjects[i].banks[0] = NULL;
    }
}

// .text:0x0008D9DC size:0x138 mapped:0x806CCA70
void mapModels_setupActors(s32 mode) {
    s32 i;
    s16 modelSlot;

    for (i = 0; i < menuWork->actorCount; i++) {
        bindMapModel(i, (s16)i);
        switch (mode) {
        case MAP_MODEL_SETUP_MAP_ACTORS:
            hugeAnimStructPtr->objectPtrs[i]->charId = challengeMapActorCharacters[i];
            break;
        case MAP_MODEL_SETUP_TOADSWORTH:
            hugeAnimStructPtr->objectPtrs[i]->charId = CHAR_ID_TOADSWORTH;
            break;
        case MAP_MODEL_SETUP_RECORDS:
            hugeAnimStructPtr->objectPtrs[i]->charId = recordsCharacterToCharID[menuWork->gridCharacter];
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

static inline void shareBone(CharacterModel *obj, ActorObjectEntry *entry, int bone) {
    s32 id = obj->partBones[bone];

    if (id != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
        entry->actor->boneArray[(u16)id]->unk136 = 1;
    }
}

// .text:0x0008D270 size:0x76C mapped:0x806CC304
void mapModels_setupActor(u8 idx) {
    s32 slot;
    CharacterModel *obj = hugeAnimStructPtr->poolObjects + idx;
    void *texture;
    ActorObjectEntry *entry = getAnimObjectActor(obj);
    ActorLayout *layout;
    void *geometry;
    void *skin;
    ActorObjectEntry *model;
    HandItemSet *anim;
    u16 count;
    int i;
    s32 id;
    s32 handA;
    s32 handB;
    u32 bone;
    void *sub;
    u32 *base = obj->modelData;
    void *sub2;

    for (i = 0; i < 15; i++) {
        if (MODEL_FILES(obj)[i] == 0) {
            break;
        }
        MODEL_FILES(obj)[i] = (u32)base + base[i];
    }
    texture = (void *)MODEL_FILES(obj)[0];
    convertTextureHeader(texture);
    if (MODEL_FILES(obj)[1] != 0) {
        layout = (ActorLayout *)MODEL_FILES(obj)[1];
        geometry = (void *)MODEL_FILES(obj)[2];
        skin = (void *)MODEL_FILES(obj)[3];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geometry, skin);
        haveActLayoutPointToGeoHeader(layout, geometry);
        UpdateTexturePalettePointers(geometry, texture);
    } else {
        return;
    }
    obj->banks[0] = (ANIMBank *)MODEL_FILES(obj)[4];
    ANIMGet(obj->banks[0]);
    initCharacterActorEntry(entry, obj->actorSlot, idx, layout, obj->banks[0], (int)skin);
    model = &hugeAnimStructPtr->actorTables[0]->entries[idx];
    if (obj == NULL && hugeAnimStructPtr->actorTables[0] == NULL && model == NULL) {
        return;
    }
    count = model->actor->totalBones;
    memset(obj->partBones, 0xFF, sizeof(obj->partBones));
    for (i = 0; i < count; i++) {
        bone = model->actor->boneArray[i]->boneID;
        if (bone != 0xFFFF) {
            obj->partBones[(u16)bone] = i;
        }
    }
    bone = obj->partBones[19];
    callDSInsertListObject((UnkB2B4C *)entry->actor, bone);
    bone = obj->partBones[25];
    callDSInsertListObject((UnkB2B4C *)entry->actor, bone);
    bone = obj->partBones[36];
    callDSInsertListObject((UnkB2B4C *)entry->actor, bone);
    obj->actor = entry->actor;
    id = obj->partBones[3];
    if (id != 0xFFFF) {
        fn_800B2B54((UnkB2B4C *)obj->actor, id, 0xD);
    }
    storeActorDrawArgs(entry, 4, hugeAnimStructPtr->lights[0], hugeAnimStructPtr->lights[1], hugeAnimStructPtr->lights[2],
                hugeAnimStructPtr->lights[3]);
    obj->rotation.x = obj->rotation.y = obj->rotation.z = 0.0f;
    CTRLSetTranslation(&entry->control, 0.0f, 0.0f, 0.0f);
    CTRLSetRotation(&entry->control, 0.0f, 0.0f, 0.0f);
    entry->speed = ANIMATION_STEP;
    entry->speedPending = TRUE;
    shareBone(obj, entry, 3);
    shareBone(obj, entry, 2);
    shareBone(obj, entry, 1);
    id = obj->partBones[36];
    if (id != 0xFFFF) {
        ACTShareBoneDisplayObject(entry->actor, id, 0, 0);
    }
    shareBone(obj, entry, 46);
    anim = &hugeAnimStructPtr->recordObjects[obj->actorSlot];
    if (MODEL_FILES(obj)[5] != 0) {
        obj->handItems = &hugeAnimStructPtr->recordObjects[idx];
        anim->blocks[0].loaded = obj->modelData;
        setupHandItemModel(&anim->blocks[0], texture, &mapModelHandParts[0]);
        anim->blocks[1].loaded = obj->modelData;
        setupHandItemModel(&anim->blocks[1], texture, &mapModelHandParts[4]);
    }
    if ((u8)usesSpecialHands(obj->charId) & 1) {
        switch (obj->charId) {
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
    obj->handPose = NULL;
    sub = (void *)MODEL_FILES(obj)[13];
    if (sub != NULL) {
        sub2 = (void *)MODEL_FILES(obj)[14];
        if (sub2 != NULL) {
            relocateMorphFile(sub);
            bindObjectHandPose(slot, sub, sub2);
            bindMorphTracksToActor(sub, entry);
        }
    }
    obj->handItems->ready = TRUE;
    obj->handItems->blocks[0].effect.ctl.speed = obj->handItems->blocks[1].effect.ctl.speed = ANIMATION_STEP;
    fn_800B2C08(entry->actor, obj->partBones[4]);
    initMirrorBoneMap(obj);
    entry->callback = mapModels_setActorLight;
    obj->prevAnimId = -1;
    obj->animId = -1;
    obj->nextAnimId = -1;
    obj->queuedAnimId = -1;
    obj->animFrame = -1;
    obj->framesInAnim = -1;
    obj->nextStartFrame = -1;
    obj->queuedStartFrame = -1;
    obj->drawMode = DRAW_MODE_HIDDEN;
    obj->nextStart = ANIM_START_NONE;
    obj->loop = 0;
    obj->nextLoop = 0;
    obj->queuedLoop = 0;
    obj->keepRootMotion = 1;
    obj->nextKeepRootMotion = 1;
    obj->queuedKeepRootMotion = 1;
    obj->mirrored = 0;
    obj->nextMirrored = 0;
    obj->queuedMirrored = 0;
    obj->rootMotionKept = 0;
    obj->blendFrames = 0;
    obj->nextBlendFrames = 0;
    obj->queuedBlendFrames = 0;
    obj->isBatOrPitch = 0;
    obj->nextIsBatOrPitch = 0;
    obj->queuedIsBatOrPitch = 0;
    obj->_270[0] = 0;
    obj->_270[1] = 0;
    obj->_270[2] = 0;
    obj->_273 = 0;
    obj->alpha = 0xFF;
    obj->tevCallback = 0;
    obj->speed = ANIMATION_STEP;
    switch (obj->charId) {
    case CHAR_ID_DK:
        setDonkeyKongMirrorCallback(obj, entry);
        break;
    case CHAR_ID_YOSHI:
    case CHAR_ID_WARIO:
        entry->actor->unk99 = 1;
        break;
    case CHAR_ID_MAGIKOOPA_BLUE:
    case CHAR_ID_MAGIKOOPA_RED:
    case CHAR_ID_MAGIKOOPA_GREEN:
    case CHAR_ID_MAGIKOOPA_YELLOW:
        setMagikoopaMirrorCallback(obj, entry);
        break;
    case CHAR_ID_BOWSERJR:
        hideBowserJrSpareHandPart(obj, entry);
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
        setParatroopaMirrorCallback(obj, entry);
        break;
    case CHAR_ID_PETEY:
        entry->actor->unk99 = 1;
        initSpecialHandBones(obj, entry);
        break;
    case CHAR_ID_PARAGOOMBA:
        setParagoombaMirrorCallback(obj, entry);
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
        setShyGuyMirrorBones(obj, entry);
        break;
    }
    mapModels_startActorAnim(slot, 0, 1, 1, 0, 0, 0);
}

// .text:0x0008D24C size:0x24 mapped:0x806CC2E0
void mapModels_setActorLight(ActorObjectEntry *obj) {
    setLITLightPtr((void *)obj->drawArgs[0]);
}

static inline u16 getBoneIndex(int slot, int bone) {
    return (hugeAnimStruct.objectPtrs[slot] != NULL) ? hugeAnimStruct.objectPtrs[slot]->partBones[bone] : 0xFFFF;
}

// .text:0x0008D024 size:0x228 mapped:0x806CC0B8
void mapModels_updateActorAnims(void) {
    CharacterModel *obj;
    s32 i;
    s32 boneIdx;
    f32 time;

    for (i = 0; i < menuWork->actorCount; i++) {
        obj = hugeAnimStructPtr->objectPtrs[i];
        if (obj == NULL || obj->drawMode == DRAW_MODE_HIDDEN) {
            continue;
        }
        if (obj->framesInAnim < 0x258 && g_System.animationsFrozen == 0 && highLevelSimulationFlag == 0 && obj->freezeFrame == 0) {
            obj->framesInAnim++;
        }
        time = 1.0f;
        if (hugeAnimStruct.objectPtrs[i] != NULL) {
            boneIdx = hugeAnimStruct.objectPtrs[i]->partBones[4];
        } else {
            boneIdx = 0xFFFF;
        }
        if (boneIdx != 0xFFFF) {
            time = getActorBoneAnimTime(*(void **)getAnimObjectActor(obj), boneIdx);
        }
        obj->animFrame = time / obj->speed;

        if (obj->nextStart == ANIM_START_NOW || (obj->nextStart == ANIM_START_AFTER_CURRENT && obj->animFrame == 0 && obj->framesInAnim > 1) || obj->animId == -1) {
            if (obj->nextAnimId >= 0) {
                mapModels_startActorAnim(i, obj->nextAnimId, obj->nextLoop, obj->nextKeepRootMotion, obj->nextStartFrame, obj->nextMirrored, obj->nextBlendFrames);
                obj->prevAnimId = obj->animId;
                obj->animId = obj->nextAnimId;
                obj->nextAnimId = -1;
                obj->loop = obj->nextLoop;
                obj->keepRootMotion = obj->nextKeepRootMotion;
                obj->mirrored = obj->nextMirrored;
                obj->blendFrames = obj->nextBlendFrames;
                obj->isBatOrPitch = obj->nextIsBatOrPitch;
                obj->framesInAnim = 0;
                if (obj->queuedAnimId >= 0) {
                    obj->nextAnimId = obj->queuedAnimId;
                    obj->nextStartFrame = obj->queuedStartFrame;
                    obj->nextLoop = obj->queuedLoop;
                    obj->nextKeepRootMotion = obj->queuedKeepRootMotion;
                    obj->nextStart = ANIM_START_AFTER_CURRENT;
                    obj->nextMirrored = obj->queuedMirrored;
                    obj->nextBlendFrames = obj->queuedBlendFrames;
                    obj->nextIsBatOrPitch = obj->queuedIsBatOrPitch;
                    obj->queuedAnimId = -1;
                    continue;
                }
            }
            obj->nextStart = ANIM_START_NONE;
        }
    }
}

// .text:0x0008CD58 size:0x2CC mapped:0x806CBDEC
void mapModels_startActorAnim(int slot, int sequence, u8 loopAnim, u8 keepRootMotion, s16 frame, u8 mirrored, u8 blendFrames) {
    f32 scale = 0.0f;
    CharacterModel *obj = hugeAnimStructPtr->objectPtrs[slot];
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
    if (obj->isBatOrPitch == 0) {
        bone = getBoneIndex(slot, 4);
        fn_800B2B54((UnkB2B4C *)obj->actor, bone, 13);
    } else {
        bone = getBoneIndex(slot, 4);
        fn_800B2B54((UnkB2B4C *)obj->actor, bone, 1);
        bone = getBoneIndex(slot, 4);
        fn_800B2B54((UnkB2B4C *)entry->actor, bone, 1);
        fn_800B2B4C((UnkB2B4C *)entry->actor, 0.125f);
        entry->actor->unk8C = 0.0f;
    }
    if (obj->handPose != NULL) {
        selectMorphTrack(&obj->handPose->effect, tableA, tableB);
    }
    if (obj->handItems != NULL && obj->handItems->ready) {
        selectMorphTrack(&obj->handItems->blocks[1].effect, tableA, tableB);
        selectMorphTrack(&obj->handItems->blocks[0].effect, tableA, tableB);
    }
    anim = obj->banks[0];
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
    if (loopAnim != 0) {
        entry->loopAnim = 3;
    } else {
        entry->loopAnim = 2;
    }
    entry->frame = frame * obj->speed;
    entry->framePending = TRUE;
    setCharacterRootMotion(slot, keepRootMotion);
    setCharacterMirrored(slot, mirrored);
    obj->rootMotionKept = keepRootMotion;
}

// .text:0x0008CCCC size:0x8C mapped:0x806CBD60
void mapModels_queueActorAnim(int slot, int sequence, u8 loopAnim, u8 start, u8 keepRootMotion, s16 frame, u8 mirrored, int blendFrames) {
    CharacterModel *obj = hugeAnimStructPtr->objectPtrs[slot];

    if (obj == NULL) {
        return;
    }
    if (start == ANIM_START_NOW && obj->animId == sequence) {
        return;
    }
    if (start == ANIM_START_RESTART) {
        start = ANIM_START_NOW;
    }
    obj->nextAnimId = sequence;
    obj->nextStartFrame = frame;
    obj->nextLoop = loopAnim;
    obj->nextStart = start;
    obj->nextKeepRootMotion = keepRootMotion;
    obj->nextMirrored = mirrored;
    obj->nextIsBatOrPitch = 0;
    if (blendFrames == -1) {
        obj->nextBlendFrames = 5;
    } else {
        obj->nextBlendFrames = blendFrames;
    }
    obj->queuedAnimId = -1;
}

// .text:0x0008CCAC size:0x20 mapped:0x806CBD40
void mapModels_setActorVisible(int idx, u8 visible) {
    CharacterModel *model = hugeAnimStructPtr->poolObjects + idx;

    if (model != NULL) {
        model->drawMode = visible;
    }
}

// .text:0x0008CC88 size:0x24 mapped:0x806CBD1C
BOOL mapModels_isActorAnimAtStart(int slot) {
    return hugeAnimStruct.objectPtrs[slot]->animFrame == 0;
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
    offsets = (s32 *)hugeAnimStructPtr->archive;
    for (i = 0; i < 57; i++) {
        hugeAnimStructPtr->sourceWords[i] = (u32)((u8 *)offsets + offsets[i]);
    }
    for (k = 0; k < 7; i++, k++) {
        mapObjectAnimsPtr->byObject[MAP_OBJECT_AREA_FIRST + k] = (ANIMBank *)((u8 *)offsets + offsets[i]);
        ANIMGet(mapObjectAnimsPtr->byObject[MAP_OBJECT_AREA_FIRST + k]);
    }
    for (k = 0; k < 2; i++, k++) {
        mapObjectAnimsPtr->byObject[MAP_OBJECT_BARRIER + k] = (ANIMBank *)((u8 *)offsets + offsets[i]);
        ANIMGet(mapObjectAnimsPtr->byObject[MAP_OBJECT_BARRIER + k]);
    }
    mapObjectAnimsPtr->marker = (ANIMBank *)((u8 *)offsets + offsets[i]);
    ANIMGet(mapObjectAnimsPtr->marker);
    mapObjectAnimsPtr->object22 = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 1)]);
    ANIMGet(mapObjectAnimsPtr->object22);
    mapObjectAnimsPtr->object24 = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 2)]);
    ANIMGet(mapObjectAnimsPtr->object24);
    mapObjectAnimsPtr->object27 = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 3)]);
    ANIMGet(mapObjectAnimsPtr->object27);
    mapObjectAnimsPtr->warpA = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 4)]);
    ANIMGet(mapObjectAnimsPtr->warpA);
    mapObjectAnimsPtr->warpB = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 5)]);
    ANIMGet(mapObjectAnimsPtr->warpB);
    mapObjectAnimsPtr->coins = (ANIMBank *)((u8 *)offsets + offsets[(s32)(i + 6)]);
    ANIMGet(mapObjectAnimsPtr->coins);
    for (i = 0; i < 19; i++) {
        layout = hugeAnimStructPtr->sources[i].layout;
        geometry = hugeAnimStructPtr->sources[i].geometry;
        texture = hugeAnimStructPtr->sources[i].texture;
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
        initActorObjectEntry(hugeAnimStructPtr->actorTables[2], (u16)i, (u16)i,
                           hugeAnimStructPtr->sources[slot].layout, animA, animB);
        hugeAnimStructPtr->actorTables[2]->entries[i].actor->unk99 = 1;
        storeActorDrawArgs(&hugeAnimStructPtr->actorTables[2]->entries[i], 4,
                    hugeAnimStructPtr->lights[0], hugeAnimStructPtr->lights[1],
                    hugeAnimStructPtr->lights[2], hugeAnimStructPtr->lights[3]);
        CTRLSetTranslation(&hugeAnimStructPtr->actorTables[2]->entries[i].control, 0.0f, 0.0f, 0.0f);
        CTRLSetRotation(&hugeAnimStructPtr->actorTables[2]->entries[i].control, 0.0f, 0.0f, 0.0f);
    }
}

// .text:0x0008C724 size:0xE8 mapped:0x806CB7B8
void mapModels_clearObjects(void) {
    int i;

    for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
        ACTOR_ENTRIES[i].pos.x = 0.0f;
        ACTOR_ENTRIES[i].pos.y = 0.0f;
        ACTOR_ENTRIES[i].pos.z = 0.0f;
        ACTOR_ENTRIES[i].rotation.x = 0.0f;
        ACTOR_ENTRIES[i].rotation.y = 0.0f;
        ACTOR_ENTRIES[i].rotation.z = 0.0f;
        ACTOR_ENTRIES[i].unk26 = 0;
        ACTOR_ENTRIES[i].beforeDraw = NULL;
        hugeAnimStructPtr->actorTables[2]->entries[i].applyControl = FALSE;
    }
}

// .text:0x0008B418 size:0x130C mapped:0x806CA4AC
void mapModels_createMapObjects(void) {
    hugeAnimStructPtr->actorCount = CHALLENGE_MAP_OBJECT_COUNT;
    hugeAnimStructPtr->actorEntries = _OSAllocFromHeap(32, hugeAnimStructPtr->actorCount * sizeof(MenuActorEntry));
    hugeAnimStructPtr->actorTables[2] = ActorObjectInitTable(hugeAnimStructPtr->actorCount);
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
    offsets = (s32 *)hugeAnimStructPtr->archive;
    for (i = 0; i < 12; i++) {
        hugeAnimStructPtr->sourceWords[i] = (u32)((u8 *)offsets + offsets[i]);
    }
    for (i = 0; i < 4; i++) {
        layout = hugeAnimStructPtr->sources[i].layout;
        geometry = hugeAnimStructPtr->sources[i].geometry;
        texture = hugeAnimStructPtr->sources[i].texture;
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
    hugeAnimStructPtr->actorTables[2] = ActorObjectInitTable(hugeAnimStructPtr->actorCount);
    for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
        mapModels_initObjects(i, i, 1, 0, 0);
    }
}

// .text:0x0008B118 size:0x40 mapped:0x806CA1AC
void mapModels_setObjectsDrawn(f32 x) {
    if (x) {
        hugeAnimStructPtr->drawMode = HUGE_ANIM_DRAW_OBJECTS;
    } else {
        hugeAnimStructPtr->drawMode = HUGE_ANIM_DRAW_OFF;
    }
}

// .text:0x0008AEE0 size:0x238 mapped:0x806C9F74
void mapModels_drawObjects(void) {
    mapModels_updateObjects();
    PSMTXCopy(menuCamera.view, getCameraByMode(0)->view);
    captainSelectLoad_applyActorAnims(hugeAnimStructPtr->actorTables[2], getCameraByMode(0)->view);
}

// .text:0x0008ACE0 size:0x200 mapped:0x806C9D74
void mapModels_updateObjects(void) {
    MenuActorEntry *rec;
    s32 i;
    Vec position;
    Vec delta;

    for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
        rec = &ACTOR_ENTRIES[i];
        memcpy(&position, &rec->pos, sizeof(Vec));
        PSVECSubtract(&position, &lastMapObjectPos, &delta);
        delta.x *= -1.0f;
        delta.z *= -1.0f;
        if (delta.x != 0.0f || delta.z != 0.0f) {
            lastMapObjectMoveHeading = atan2Safe(delta.z, delta.x);
        }
        memcpy(&lastMapObjectPos, &rec->pos, sizeof(Vec));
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
        CTRLSetTranslation(&hugeAnimStructPtr->actorTables[2]->entries[i].control, position.x, position.y, position.z);
        CTRLSetRotation(&hugeAnimStructPtr->actorTables[2]->entries[i].control,
                        mapObjectRotation.x * RAD2DEG,
                        mapObjectRotation.y * RAD2DEG,
                        mapObjectRotation.z * RAD2DEG);
        hugeAnimStructPtr->actorTables[2]->entries[i].applyControl = mapObjectAnimsPtr->visible[i];
    }
}
