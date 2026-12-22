#define REP_HEADER_DATA_FN getRepHeaderData_practiceModelLoad
#include "game/practice/practice_model_load.h"
#include "header_rep_data.h"
#include "main/file/dvdsys.h"
#include "main/file/dvd_cancel.h"
#include "C3/actor/act.h"
#include "C3/actor/actorAnim.h"
#include "main/model/actor_util.h"
#include "main/model/File_0x800bdd74.h"
#include "Dolphin/stl.h"
#include "game/match_setup/match_loading.h"
#include "HugeAnimStruct.h"
#include "main/file/assets.h"
#include "main/graphics/texture_header.h"
#include "main/movie/movie.h"

// Practice-mode model load. The practice loading flow in match_loading.c
// (loadPracticeFiles, installed by match_main only for GAME_TYPE_PRACTICE) polls
// practiceModel_loadStep until it returns TRUE: it ARAM-loads one packed file
// (actor layout, geometry, texture and an animation), and practiceModel_setup
// unpacks it into a one-actor hugeAnimStruct model table. Which model this is
// has not been identified; the names are inferred from the caller.

typedef struct {
    void* animation;
    void* animationData;
    u8 _08[0xC];
    f32 speed;
    u8 _18[6];
    u16 active;
    u8 _20[0xD8 - 0x20];
    u8 loadStep;
} PracticeModelEffect;

extern PracticeModelEffect g_MatchHudState;
extern void convertGeometryAndSknHeader(void*, void*);
extern void UpdateTexturePalettePointers(void*, void*);
extern void mm_LoadModelAsset(s32, s32, s32, s32, s32);
static const f32 practiceModelAnimSpeed = 0.5f;
// ARAM file descriptors; only [1] (the packed model file) is loaded.
static MatchFileDescriptor practiceModelFiles[2] = {
    { ASSET_TEXT_PRACTICE },
    { ASSET_PROP_PITCHING_MACHINE },
};

// .text:0x001665E4 size:0xCC
int practiceModel_loadStep(void) {
    switch (g_MatchHudState.loadStep) {
    case 0:
        hugeAnimStruct.archive = ARAMTransfer(&practiceModelFiles[1], 0, 0, 0);
        g_MatchHudState.loadStep++;
        break;
    case 1:
        if (g_DiskLoader.loadStatus.bytes[1] == TRUE) {
            g_MatchHudState.loadStep++;
        }
        break;
    case 2:
        practiceModel_setup();
        g_MatchHudState.loadStep++;
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

// .text:0x00166448 size:0x19C mapped:0x807A54DC
void practiceModel_setup(void) {
    PracticeModelEffect* effect = &g_MatchHudState;
    u32* offsets;
    u32* packed = hugeAnimStruct.archive;
    void* layout;
    void* geometry;
    void* texture;
    s32 i;
    s32 j;
    s32 part;

    i = 0;
    for (j = 0; j < 1; j++) {
        for (part = 0; part < 3; part++) {
            ((void**)&hugeAnimStruct.sources[j])[part] = (u8*)packed + packed[i++];
        }
    }
    offsets = &packed[i];
    effect->animation = (u8*)packed + offsets[0];
    effect->animationData = (u8*)packed + offsets[1];
    layout = hugeAnimStruct.sources[0].layout;
    geometry = hugeAnimStruct.sources[0].geometry;
    texture = hugeAnimStruct.sources[0].texture;
    LoadActorLayout(layout);
    convertGeometryAndSknHeader(geometry, NULL);
    haveActLayoutPointToGeoHeader(layout, geometry);
    convertTextureHeader(texture);
    UpdateTexturePalettePointers(geometry, texture);

    for (j = 0; j < 1; j++) {
        relocateMorphFile(effect->animation);
        bindMorphFile(effect->animation, &effect->animationData);
        selectMorphTrack(&effect->animationData, 0, 0);
        if (j == 0) {
            effect->active = TRUE;
        }
    }

    hugeAnimStruct.actorCount = 1;
    hugeAnimStruct.actorEntries = _OSAllocFromHeap(0x20, hugeAnimStruct.actorCount * 0x28);
    memset(hugeAnimStruct.actorEntries, 0, hugeAnimStruct.actorCount * 0x28);
    hugeAnimStruct.actorTables[2] = ActorObjectInitTable(hugeAnimStruct.actorCount);
    mm_LoadModelAsset(0, 0, 1, 0, 0);
    g_MatchHudState.speed = practiceModelAnimSpeed;
    bindMorphTracksToActor(g_MatchHudState.animation, (u8*)hugeAnimStruct.actorTables[2] + 0x34);
}
