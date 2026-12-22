#define SQRT2_LINKAGE static
#include "game/stadium/sta_c6.h"
#define REP_HEADER_DATA_FN getRepHeaderData_sta_c6
#include "header_rep_data.h"
#include "game/stadium/stadium_framework.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "Dolphin/stl.h"
#include "Dolphin/rand.h"
#include "C3/control.h"
#include "static/UnknownHomes_Static.h"
#include "C3/actor/actorAnim.h"
#include "main/graphics/camera_projection.h"
#include "main/graphics/File_0x80052734.h"
#include "main/model/File_0x800bda94.h"
#include "musyx/musyx.h"
#include "Dolphin/pad.h"
#include "main/model/File_0x800bdc88.h"
#include "main/model/File_0x800bdd74.h"
#include "main/system/memory_stack.h"
#include "game/sound/m_sound.h"
#include "C3/light/light.h"
#include "main/model/File_0x800bd478.h"
#include "HugeAnimStruct.h"

// A display-list colour attribute: `formatBits >> 4` is the GXCompType colour format.
typedef struct _ToyColorAttr {
    /*0x00*/ void* data;
    /*0x04*/ u8 _04[2];
    /*0x06*/ u8 formatBits;
} ToyColorAttr;

typedef struct _ToyColorRef {
    /*0x00*/ u8 _00[4];
    /*0x04*/ ToyColorAttr* attr;
} ToyColorRef;

typedef struct _ToyTevSetting {
    /*0x00*/ u8 _00[0xA0];
    /*0xA0*/ s16 mode;
} ToyTevSetting;

typedef struct _ToyDisplayState {
    /*0x00*/ u8 _00[0xC];
    /*0x0C*/ ToyTevSetting* tev;
} ToyDisplayState;

typedef struct _ToyDisplayKind {
    /*0x00*/ u8 _00[0x20];
    /*0x20*/ u8 type;
} ToyDisplayKind;

typedef struct _ToyDisplayRef {
    /*0x00*/ u8 _00[4];
    /*0x04*/ ToyDisplayKind* kind;
} ToyDisplayRef;

#define TOY_DISPLAY_TEV 3

typedef struct _ToyDisplayObj {
    /*0x00*/ u8 _00[4];
    /*0x04*/ ToyColorAttr* color;
    /*0x08*/ ToyDisplayState* state;
    /*0x0C*/ u8 _0C[4];
    /*0x10*/ ToyDisplayRef* ref;
    /*0x14*/ u8 _14[4];
    /*0x18*/ Mtx mtx;
} ToyDisplayObj;

typedef struct _ToyActorNode {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ ToyDisplayObj* dispObj;
    /*0x18*/ ToyDisplayObj* altDispObj;
    /*0x1C*/ Control ctrl;
    /*0x..*/ u8 _pad[0xEC - 0x1C - sizeof(Control)];
    /*0xEC*/ MtxPtr worldMtx;
} ToyActorNode;

typedef struct _ToyActorRoot {
    /*0x00*/ u8 _00[6];
    /*0x06*/ u16 nodeCount;
    /*0x08*/ u8 _08[0x10];
    /*0x18*/ ToyActorNode** nodes;
    /*0x1C*/ u8 _1C[0x98 - 0x1C];
    /*0x98*/ u8 drawFlags;
} ToyActorRoot;

// An ACT actor as the stadium objects hold it (compare ACTActor).
typedef struct _ToyModel {
    /*0x00*/ ToyActorRoot* root;
    /*0x04*/ u8 _04[0xC];
    /*0x10*/ u8 ctrl[0x44];
    /*0x54*/ f32 animSpeed;
} ToyModel;

typedef struct _ToyPlacement {
    /*0x00*/ Vec pos;
    /*0x0C*/ f32 rotY;
    /*0x10*/ u8 type;
    /*0x11*/ u8 _11;
    /*0x12*/ u8 group;
    /*0x13*/ u8 _13;
} ToyPlacement; // size: 0x14

typedef struct _ToyHomeType {
    /*0x00*/ u8 type;
    /*0x01*/ u8 _01;
    /*0x02*/ u8 group;
    /*0x03*/ u8 _03;
} ToyWallPanelType;

#define TOY_LAYOUT_SLOTS 16
#define TOY_WALL_SLOTS 8
#define TOY_OBJ_END 0x1B

// Toy Field view of a stadiumObjectCollision.objects[] entry.
typedef struct _ToyFieldObj {
    /*0x00*/ u8 _00[0x74];
    /*0x74*/ ToyModel* model;
    /*0x78*/ u8 _78[0x9C - 0x78];
    /*0x9C*/ ToyModel* extraModel;
    /*0xA0*/ s32 _A0;
    /*0xA4*/ u8 color[4];
    /*0xA8*/ u8* colorTo;
    /*0xAC*/ u8* colorFrom;
    /*0xB0*/ u8* hitColor;
    /*0xB4*/ u8* baseColor;
    /*0xB8*/ u8* missColor;
    /*0xBC*/ u8* bodyColor;
    /*0xC0*/ u8 slot;
    /*0xC1*/ u8 state;
    /*0xC2*/ u8 showMarker;
    /*0xC3*/ u8 wallIndex;
    /*0xC4*/ u8 prop;
} ToyFieldObj;

#define TOY_KIND_WALL 8
#define TOY_ANIM_TABLE (hugeAnimStruct.actorTables[3])
#define TOY_PROP_SLOT 16
#define TOY_PROP_COUNT 7

#define TOY_MODELS (TOY_ANIM_TABLE->entries)

/* C3 defines this returning int (act.c); the game REL was built against a
 * prototype returning u8, which sta_c6 toyField_updatePanelMatrices needs to match. */
u8 fn_800B3C04(s32 slot, StadiumModelNode* node, Mtx camera);
extern void fn_800BDA24(void* arg);
extern void attachShadowDisplayObjects(void* actor, void* file);
extern u8 lbl_80366158[0x30];
#define PauseSimulation lbl_80366158[0x28]
extern u16 stadiumHazardSoundIDs[16];
extern u8 stadiumHazardSoundFxRelated[0xB4];
extern u8 lbl_3_data_84B8[0x3C];

static u8 colorChoices[3][4] = {{0xBE, 0x00, 0x00, 0xFF}, {0xC8, 0x76, 0x00, 0xFF}, {0x00, 0xA0, 0x00, 0xFF}};
static u8 toyFieldColors[9][3][4] = {
    {{0x05, 0x48, 0x00, 0xFF}, {0x0D, 0xB4, 0x00, 0xFF}, {0x12, 0xFA, 0x00, 0xFF}},
    {{0x05, 0x48, 0x00, 0xFF}, {0x0D, 0xB4, 0x00, 0xFF}, {0x12, 0xFA, 0x00, 0xFF}},
    {{0x58, 0x58, 0x58, 0xFF}, {0xC8, 0xC8, 0xC8, 0xC8}, {0xFF, 0xFF, 0xFF, 0xFF}},
    {{0x08, 0x20, 0x6C, 0xFF}, {0x0C, 0x38, 0xC8, 0xFF}, {0x0F, 0x47, 0xFF, 0xFF}},
    {{0x5E, 0x00, 0x00, 0xFF}, {0xDC, 0x00, 0x00, 0xFF}, {0xFF, 0x19, 0x19, 0xFF}},
    {{0x5E, 0x1B, 0x00, 0xFF}, {0xDC, 0x3E, 0x00, 0xFF}, {0xFF, 0x4C, 0x05, 0xFF}},
    {{0x5A, 0x3B, 0x00, 0xFF}, {0xDC, 0x91, 0x00, 0xFF}, {0xFF, 0xB1, 0x19, 0xFF}},
    {{0x46, 0x45, 0x00, 0xFF}, {0xD2, 0xD0, 0x00, 0xFF}, {0xFF, 0xFC, 0x19, 0xFF}},
    {{0x58, 0x58, 0x58, 0xFF}, {0xC8, 0xC8, 0xC8, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}},
};
static ToyPlacement toyFieldLayout2P[TOY_LAYOUT_SLOTS] = {
    {{17.6f, 0.11f, 36.0f}, 40.0f, 4, 1, 1, 4},
    {{0.0f, 0.11f, 52.4f}, 0.0f, 4, 1, 1, 4},
    {{-17.6f, 0.11f, 36.0f}, -40.0f, 4, 1, 1, 4},
    {{34.6f, 0.11f, 53.0f}, 40.0f, 2, 1, 1, 2},
    {{19.4f, 0.11f, 70.0f}, 25.0f, 0, 1, 1, 0},
    {{0.0f, 0.11f, 76.2f}, 0.0f, 5, 1, 1, 5},
    {{-19.4f, 0.11f, 70.0f}, -25.0f, 0, 1, 1, 0},
    {{-34.6f, 0.11f, 53.0f}, -40.0f, 2, 1, 1, 2},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 27, 0, 255, 27},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
};
static ToyPlacement toyFieldLayout3P[TOY_LAYOUT_SLOTS] = {
    {{17.6f, 0.11f, 36.0f}, 40.0f, 2, 1, 1, 2},
    {{0.0f, 0.11f, 52.4f}, 0.0f, 2, 1, 1, 2},
    {{-17.6f, 0.11f, 36.0f}, -40.0f, 2, 1, 1, 2},
    {{34.6f, 0.11f, 53.0f}, 40.0f, 5, 1, 1, 5},
    {{19.4f, 0.11f, 70.0f}, 25.0f, 0, 1, 1, 0},
    {{0.0f, 0.11f, 76.2f}, 0.0f, 5, 1, 1, 5},
    {{-19.4f, 0.11f, 70.0f}, -25.0f, 0, 1, 1, 0},
    {{-34.6f, 0.11f, 53.0f}, -40.0f, 5, 1, 1, 5},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 27, 0, 255, 27},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
};
static ToyPlacement toyFieldLayout4P[TOY_LAYOUT_SLOTS] = {
    {{17.6f, 0.11f, 36.0f}, 40.0f, 4, 1, 1, 4},
    {{0.0f, 0.11f, 52.4f}, 0.0f, 4, 1, 1, 4},
    {{-17.6f, 0.11f, 36.0f}, -40.0f, 4, 1, 1, 4},
    {{34.6f, 0.11f, 53.0f}, 40.0f, 2, 1, 1, 2},
    {{19.4f, 0.11f, 70.0f}, 25.0f, 0, 1, 1, 0},
    {{0.0f, 0.11f, 76.2f}, 0.0f, 5, 1, 1, 5},
    {{-19.4f, 0.11f, 70.0f}, -25.0f, 0, 1, 1, 0},
    {{-34.6f, 0.11f, 53.0f}, -40.0f, 2, 1, 1, 2},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 27, 0, 255, 27},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
};
static ToyPlacement toyFieldLayoutAllHits[TOY_LAYOUT_SLOTS] = {
    {{34.6f, 0.11f, 53.0f}, 40.0f, 7, 1, 1, 7},
    {{17.6f, 0.11f, 36.0f}, 40.0f, 7, 1, 1, 7},
    {{19.4f, 0.11f, 70.0f}, 25.0f, 7, 1, 1, 7},
    {{0.0f, 0.11f, 52.4f}, 0.0f, 7, 1, 1, 7},
    {{0.0f, 0.11f, 76.2f}, 0.0f, 7, 1, 1, 7},
    {{-19.4f, 0.11f, 70.0f}, -25.0f, 7, 1, 1, 7},
    {{-17.6f, 0.11f, 36.0f}, -40.0f, 7, 1, 1, 7},
    {{-34.6f, 0.11f, 53.0f}, -40.0f, 7, 1, 1, 7},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 27, 0, 255, 27},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
    {{0.0f, 0.0f, 0.0f}, 0.0f, 0, 0, 0, 0},
};
static ToyWallPanelType toyFieldWallTypes2P[TOY_WALL_SLOTS] = {
    {14, 1, 1, 14},
    {13, 1, 1, 13},
    {10, 1, 1, 10},
    {15, 1, 1, 15},
    {10, 1, 1, 10},
    {13, 1, 1, 13},
    {14, 1, 1, 14},
    {27, 0, 255, 27},
};
static ToyWallPanelType toyFieldWallTypes3P[TOY_WALL_SLOTS] = {
    {10, 1, 1, 10},
    {14, 1, 1, 14},
    {10, 1, 1, 10},
    {15, 1, 1, 15},
    {10, 1, 1, 10},
    {14, 1, 1, 14},
    {10, 1, 1, 10},
    {27, 0, 255, 27},
};
static ToyWallPanelType toyFieldWallTypes4P[TOY_WALL_SLOTS] = {
    {14, 1, 1, 14},
    {13, 1, 1, 13},
    {10, 1, 1, 10},
    {15, 1, 1, 15},
    {10, 1, 1, 10},
    {13, 1, 1, 13},
    {14, 1, 1, 14},
    {27, 0, 255, 27},
};
static ToyWallPanelType toyFieldWallTypesAllHits[TOY_WALL_SLOTS] = {
    {15, 1, 1, 15},
    {15, 1, 1, 15},
    {15, 1, 1, 15},
    {15, 1, 1, 15},
    {15, 1, 1, 15},
    {15, 1, 1, 15},
    {15, 1, 1, 15},
    {27, 0, 255, 27},
};
static u8 toyFieldFileTypes[0x2F] = {
    0x01, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x02, 0x02, 0x04, 0x02, 0x02, 0x04, 0x04, 0x06,
    0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06,
};
static s8 confirmedPanel = -1;
static s8 touchedPanel = -1;
static u8 lbl_3_data_19641 = 0xFF;
static Vec wallPanelPositions[7] = {
    {48.443f, 0.1f, 66.104f},
    {35.956f, 0.1f, 80.987f},
    {19.132f, 0.1f, 90.701f},
    {0.0f, 0.1f, 94.074f},
    {-19.132f, 0.1f, 90.701f},
    {-35.956f, 0.1f, 80.987f},
    {-48.443f, 0.1f, 66.104f},
};
static f32 wallPanelAngles[7] = {60.0f, 40.0f, 20.0f, 0.0f, -20.0f, -40.0f, -60.0f};
static u8 wallPanelHit[7] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static Vec propPositions[7] = {
    {-54.758f, 0.0f, 69.75f},
    {-40.643f, 0.0f, 86.573f},
    {-21.625f, 0.0f, 97.552f},
    {0.0f, 0.0f, 101.366f},
    {21.625f, 0.0f, 97.552f},
    {40.643f, 0.0f, 86.573f},
    {54.758f, 0.0f, 69.75f},
};
static f32 propAngles[7] = {-60.0f, -40.0f, -20.0f, 0.0f, 20.0f, 40.0f, 60.0f};
static u32 panelResults[16] = {10, 9, 11, 2, 3, 4, 5, 6, 10, 9, 11, 2, 3, 4, 5, 6};
static u8 panelMarkersEnabled = 1;

// .bss, declared in reverse address order (MWCC lays statics out backwards). Unnamed
// bytes are not referenced by the functions written so far.
static u8 lbl_3_bss_AEB8[0x28];
static ToyPlacement* toyPlacements;
static ToyWallPanelType* wallPanelTypes;
static u8 layoutIndex;
static u8 firstWallPanelObj;
static u8 placedPropCount;
static u8 lbl_3_bss_AE8C[0x20];
static s32 unused_atBatFrames;
static s32 resultFrames;
static u8 baseOccupied[4];
static u8 prevResult;
static u8 lastResult;
static u8 lbl_3_bss_AE54[0x27];
static u8 lbl_3_bss_AE53;
static u8 hitAll;
static u8 lbl_3_bss_AE51;
static u8 lbl_3_bss_AE50;

static inline void toyActSetFrame(ActorObjectEntry* act, f32 frame) {
    act->frame = frame;
    act->framePending = 1;
}

static inline void toyPlaySound(int sfx, int slot) {
    int stadiumID = g_d_GameSettings.StadiumID;
    SND_VOICEID voice = sndFXStartEx(stadiumHazardSoundIDs[stadiumID] + sfx,
                                     g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD
                                         ? lbl_3_data_84B8[slot]
                                         : stadiumHazardSoundFxRelated[stadiumID * 0x1E + slot],
                                     0x3F, 0);
    sndFXCtrl(voice, 0x5B,
              g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD
                  ? lbl_3_data_84B8[slot + 1]
                  : stadiumHazardSoundFxRelated[stadiumID * 0x1E + slot + 1]);
}

// .text:0x000E8B24 size:0x5F8 mapped:0x80727BB8
void loadToyField(void** files) {
    u32* ids;
    u32 i;

    stadiumObjectCollision.preUpdateFunc = toyField_preUpdate;
    stadiumObjectCollision.gameStatusIsLiveBall = FALSE;
    ids = stadiumObjectCollision.fileEntryIndices = _OSAllocFromHeap(4, 0xBC);
    processStadiumFileObjects(toyFieldFileTypes, 0x2F, (u8*)files, ids);
    TOY_ANIM_TABLE = ActorObjectInitTable(30);
    animateBallRelated(TOY_ANIM_TABLE, 0, 0, files[ids[1]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 1, 1, files[ids[2]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 2, 2, files[ids[3]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 3, 3, files[ids[4]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 4, 4, files[ids[5]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 5, 5, files[ids[6]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 6, 6, files[ids[7]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 7, 7, files[ids[8]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 8, 8, files[ids[9]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 9, 9, files[ids[10]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 10, 10, files[ids[11]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 11, 11, files[ids[12]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 12, 12, files[ids[13]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 13, 13, files[ids[14]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 14, 14, files[ids[15]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 15, 15, files[ids[16]], 0, 0);
    for (i = 0; i < TOY_PROP_COUNT; i++) {
        animateBallRelated(TOY_ANIM_TABLE, TOY_PROP_SLOT + i, TOY_PROP_SLOT + i, files[ids[i + 17]], 0, 0);
        actorSetAnimBank((ACTActor*)&TOY_MODELS[TOY_PROP_SLOT + i], (u32)files[ids[i + 17] + 2]);
    }
    animateBallRelated(TOY_ANIM_TABLE, 23, 23, files[ids[24]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 24, 24, files[ids[25]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 25, 25, files[ids[26]], 0, 0);
    actorSetAnimBank((ACTActor*)&TOY_MODELS[25], (u32)files[ids[26] + 2]);
    animateBallRelated(TOY_ANIM_TABLE, 26, 26, files[ids[27]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 27, 27, files[ids[28]], 0, 0);
    animateBallRelated(TOY_ANIM_TABLE, 28, 28, files[ids[29]], 0, 0);
    actorSetAnimBank((ACTActor*)&TOY_MODELS[28], (u32)files[ids[29] + 2]);
    toyActSetFrame(&TOY_MODELS[28], 20.0f);
    setActorAnimFrame(TOY_MODELS[28].actor, TOY_MODELS[28].frame);
    animateBallRelated(TOY_ANIM_TABLE, 29, 29, files[ids[30]], 0, 0);
    actorSetAnimBank((ACTActor*)&TOY_MODELS[29], (u32)files[ids[30] + 2]);
    toyActSetFrame(&TOY_MODELS[29], 60.0f);
    setActorAnimFrame(TOY_MODELS[29].actor, TOY_MODELS[29].frame);
    stadiumObjectCollision.propCount = 30;
    for (i = 0; i < stadiumObjectCollision.propCount; i++) {
        attachShadowDisplayObjects(&TOY_MODELS[i], files[ids[i + 1]]);
    }
    for (i = 0; i < 30; i++) {
        storeActorDrawArgs(&TOY_MODELS[i], 4, stadiumObjectCollision.lights[0],
                    stadiumObjectCollision.lights[1], stadiumObjectCollision.lights[2],
                    stadiumObjectCollision.lights[3]);
    }
    stadiumObjectCollision.objectCount = 32;
    stadiumObjectCollision.objects = _OSAllocFromHeap(0x20, stadiumObjectCollision.objectCount * sizeof(StadiumObject));
    memset(stadiumObjectCollision.objects, 0, stadiumObjectCollision.objectCount * sizeof(StadiumObject));
    stadiumObjectCollision.savedObjects = _OSAllocFromHeap(0x20, stadiumObjectCollision.objectCount * sizeof(StadiumObject));
    memset(stadiumObjectCollision.savedObjects, 0, stadiumObjectCollision.objectCount * sizeof(StadiumObject));
    stadiumObjectCollision.hazardBoxes = NULL;
    toyField_placeObjects(files, ids);
    unused_atBatFrames = 0;
}

// .text:0x000E8AC8 size:0x5C mapped:0x80727B5C
BOOL toyField_reloadLayout(void) {
    if (g_d_GameSettings.StadiumID != STADIUM_ID_TOY_FIELD) {
        return FALSE;
    }
    return toyField_placeObjects(stadiumObjectCollision.stadiumData, stadiumObjectCollision.fileEntryIndices) != FALSE;
}

// .text:0x000E7B20 size:0xFA8 mapped:0x80726BB4
E(u8, BOOL) toyField_placeObjects(void** files, u32* ids) {
    u32 i;
    StadiumObject* obj;
    ToyFieldObj* entry;
    ActorObjectEntry* actor;
    u32 count = 0;
    E(u8, BOOL) done = FALSE;

    if (files == NULL || ids == NULL) {
        return FALSE;
    }
    placedPropCount = 0;
    memset(lbl_3_bss_AE8C, 0xFF, sizeof(lbl_3_bss_AE8C));
    memset(stadiumObjectCollision.objects, 0, stadiumObjectCollision.objectCount * sizeof(StadiumObject));
    obj = stadiumObjectCollision.objects;
    entry = (ToyFieldObj*)obj;
    switch (g_Minigame.miniGameNumberOfParticipants) {
    case 2:
        toyPlacements = toyFieldLayout2P;
        wallPanelTypes = toyFieldWallTypes2P;
        break;
    case 3:
        toyPlacements = toyFieldLayout3P;
        wallPanelTypes = toyFieldWallTypes3P;
        break;
    case 4:
    default:
        toyPlacements = toyFieldLayout4P;
        wallPanelTypes = toyFieldWallTypes4P;
        break;
    }
    layoutIndex = g_Minigame.miniGameNumberOfParticipants - 2;
    if (g_Minigame._19A6 > 1) {
        hitAll = TRUE;
        toyPlacements = toyFieldLayoutAllHits;
        wallPanelTypes = toyFieldWallTypesAllHits;
        layoutIndex = 3;
    }

    for (i = 0; i < TOY_LAYOUT_SLOTS - 1; i++) {
        if (toyPlacements[i].type == TOY_OBJ_END) {
            done = TRUE;
        }
        if (done) {
            for (; i < TOY_LAYOUT_SLOTS; i++) {
                memset(&toyPlacements[i], 0, sizeof(ToyPlacement));
                toyPlacements[i].type = TOY_OBJ_END;
                toyPlacements[i].group = 10;
            }
            break;
        }
        entry->slot = i;
        entry->state = toyPlacements[i].type;
        entry->extraModel = (ToyModel*)&TOY_MODELS[23];
        obj->model = (StadiumModel*)&TOY_MODELS[entry->state];
        obj->triangles = files[ids[entry->state + 31]];
        obj->isVisible = 1;
        obj->hasCollision = 1;
        ((Control*)obj)->type = 0;
        CTRLSetTranslation((Control*)obj, 0.0f, 0.0f, 0.0f);
        entry->missColor = toyFieldColors[entry->state][0];
        entry->baseColor = toyFieldColors[entry->state][1];
        entry->hitColor = toyFieldColors[entry->state][2];
        entry->bodyColor = toyFieldColors[8][1];
        toyField_resetPanelColor(entry);
        obj->fadeByDepth = 0;
        obj->alpha = 0xFF;
        obj->effect = NULL;
        obj->animActive = 0;
        obj->animIndex = -1;
        obj->drawPass = 1;
        toyField_setObjectCallbacks((StadiumObject*)entry);
        entry = (ToyFieldObj*)++obj;
        count++;
    }

    done = FALSE;
    firstWallPanelObj = count;
    for (i = 0; i < TOY_PROP_COUNT; i++) {
        if (wallPanelTypes[i].type == TOY_OBJ_END) {
            done = TRUE;
        }
        if (done) {
            for (; i < TOY_WALL_SLOTS; i++) {
                memset(&wallPanelTypes[i], 0, sizeof(ToyWallPanelType));
                wallPanelTypes[i].type = TOY_OBJ_END;
                wallPanelTypes[i].group = 10;
            }
            break;
        }
        entry->slot = count;
        entry->state = wallPanelTypes[i].type;
        entry->wallIndex = i;
        entry->prop = TOY_PROP_COUNT - 1 - i;
        entry->extraModel = (ToyModel*)&TOY_MODELS[24];
        obj->model = (StadiumModel*)&TOY_MODELS[entry->state];
        obj->triangles = files[ids[entry->state + 31]];
        obj->isVisible = 1;
        obj->hasCollision = 1;
        ((Control*)obj)->type = 0;
        CTRLSetTranslation((Control*)obj, 0.0f, 0.0f, 0.0f);
        entry->missColor = toyFieldColors[entry->state - TOY_KIND_WALL][0];
        entry->baseColor = toyFieldColors[entry->state - TOY_KIND_WALL][1];
        entry->hitColor = toyFieldColors[entry->state - TOY_KIND_WALL][2];
        entry->bodyColor = toyFieldColors[8][1];
        toyField_resetPanelColor(entry);
        obj->fadeByDepth = 0;
        obj->alpha = 0xFF;
        obj->effect = NULL;
        obj->animActive = 0;
        obj->animIndex = -1;
        obj->drawPass = 1;
        toyField_setObjectCallbacks((StadiumObject*)entry);
        entry = (ToyFieldObj*)++obj;
        count++;
    }

    {
        u32 model;
        u32 slot;
        u32 state;

        for (slot = count, state = TOY_PROP_SLOT, model = 0; state < TOY_PROP_SLOT + TOY_PROP_COUNT;
             state++, slot++, model++) {
            entry->slot = slot;
            entry->state = state;
            entry->extraModel = (ToyModel*)&TOY_MODELS[25];
            obj->model = (StadiumModel*)&TOY_MODELS[TOY_PROP_SLOT + model];
            obj->triangles = NULL;
            obj->isVisible = 1;
            obj->hasCollision = 1;
            ((Control*)obj)->type = 0;
            CTRLSetTranslation((Control*)obj, propPositions[entry->state - TOY_PROP_SLOT].x,
                               propPositions[entry->state - TOY_PROP_SLOT].y,
                               propPositions[entry->state - TOY_PROP_SLOT].z);
            CTRLSetRotation((Control*)obj, 0.0f, propAngles[entry->state - TOY_PROP_SLOT], 0.0f);
            obj->fadeByDepth = 1;
            obj->alpha = 0xFF;
            obj->effect = NULL;
            obj->animActive = 0;
            obj->animIndex = -1;
            obj->drawPass = 1;
            toyField_setObjectCallbacks((StadiumObject*)entry);
            entry = (ToyFieldObj*)++obj;
            count++;
        }
    }

    ((ToyFieldObj*)&obj[0])->slot = count;
    ((ToyFieldObj*)&obj[0])->state = 0x17;
    obj[0].model = (StadiumModel*)&TOY_MODELS[26];
    obj[0].triangles = NULL;
    obj[0].isVisible = 1;
    obj[0].hasCollision = 0;
    ((Control*)&obj[0])->type = 0;
    CTRLSetTranslation((Control*)&obj[0], 0.0f, 0.0f, 0.0f);
    obj[0].fadeByDepth = 0;
    obj[0].alpha = 0xFF;
    obj[0].effect = NULL;
    obj[0].animActive = 0;
    obj[0].animIndex = -1;
    obj[0].drawPass = 1;
    toyField_setObjectCallbacks(&obj[0]);

    ((ToyFieldObj*)&obj[1])->slot = count + 1;
    ((ToyFieldObj*)&obj[1])->state = 0x18;
    obj[1].model = (StadiumModel*)&TOY_MODELS[27];
    obj[1].triangles = NULL;
    obj[1].isVisible = 1;
    obj[1].hasCollision = 0;
    ((Control*)&obj[1])->type = 0;
    entry = (ToyFieldObj*)&obj[1];
    CTRLSetTranslation((Control*)entry, 0.0f, 0.0f, 0.0f);
    obj[1].fadeByDepth = 0;
    obj[1].alpha = 0xFF;
    obj[1].effect = NULL;
    obj[1].animActive = 0;
    obj[1].animIndex = -1;
    obj[1].drawPass = 1;
    toyField_setObjectCallbacks((StadiumObject*)entry);

    ((ToyFieldObj*)&obj[2])->slot = count + 2;
    ((ToyFieldObj*)&obj[2])->state = 0x1A;
    obj[2].model = (StadiumModel*)&TOY_MODELS[28];
    obj[2].triangles = NULL;
    obj[2].isVisible = 1;
    obj[2].hasCollision = 0;
    ((Control*)&obj[2])->type = 0;
    entry = (ToyFieldObj*)&obj[2];
    CTRLSetTranslation((Control*)entry, 0.0f, 0.0f, 0.0f);
    obj[2].fadeByDepth = 0;
    obj[2].alpha = 0xFF;
    obj[2].effect = NULL;
    obj[2].animActive = 0;
    obj[2].animIndex = -1;
    obj[2].drawPass = 0;
    toyField_setObjectCallbacks((StadiumObject*)entry);

    ((ToyFieldObj*)&obj[3])->slot = count + 3;
    ((ToyFieldObj*)&obj[3])->state = 0x19;
    obj[3].model = (StadiumModel*)&TOY_MODELS[29];
    obj[3].triangles = NULL;
    obj[3].isVisible = 1;
    obj[3].hasCollision = 0;
    ((Control*)&obj[3])->type = 0;
    entry = (ToyFieldObj*)&obj[3];
    CTRLSetTranslation((Control*)entry, 0.0f, 0.0f, 0.0f);
    obj[3].fadeByDepth = 0;
    obj[3].alpha = 0xFF;
    obj[3].effect = NULL;
    obj[3].animActive = 0;
    obj[3].animIndex = -1;
    obj[3].drawPass = 1;
    toyField_setObjectCallbacks((StadiumObject*)entry);

    i = count + 4;
    obj += 4;
    entry = (ToyFieldObj*)obj;
    if ((u32)stadiumObjectCollision.objectCount > i) {
        for (; i < (u32)stadiumObjectCollision.objectCount; i++) {
            entry->state = TOY_OBJ_END;
            obj->model = NULL;
            obj->triangles = NULL;
            obj->callback = NULL;
            obj->func = NULL;
            obj->isVisible = 0;
            obj->hasCollision = 0;
            obj->fadeByDepth = 0;
            ((Control*)obj)->type = 0;
            CTRLSetTranslation((Control*)obj, 0.0f, 0.0f, 0.0f);
            CTRLSetRotation((Control*)obj, 0.0f, 0.0f, 0.0f);
            obj->alpha = 0;
            obj->effect = NULL;
            obj->animActive = 0;
            obj->animIndex = -1;
            entry = (ToyFieldObj*)++obj;
        }
    }
    toyField_buildBoundingBoxes();
    if (g_GameLogic.gameStatus == GAME_STATUS_GAME_START_MOVIE) {
        for (i = 0; i < TOY_PROP_COUNT; i++) {
            wallPanelHit[i] = 0;
            actor = &TOY_MODELS[i + TOY_PROP_SLOT];
            toyActSetFrame(actor, 20.0f);
            setActorAnimFrame(TOY_MODELS[i + TOY_PROP_SLOT].actor, TOY_MODELS[i + TOY_PROP_SLOT].frame);
            AnimateActorBones(TOY_MODELS[i + TOY_PROP_SLOT].actor);
        }
    }
    return TRUE;
}

// .text:0x000E7A2C size:0xF4 mapped:0x80726AC0
void toyField_setObjectCallbacks(StadiumObject* obj) {
    obj->callback = NULL;
    obj->func = NULL;
    obj->preDraw = NULL;
    obj->postDraw = NULL;
    switch (((ToyFieldObj*)obj)->state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        obj->func = (int (*)(int, int, void*))toyField_onPanelTouched;
        obj->preDraw = toyField_drawPanel;
        placedPropCount++;
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        obj->callback = (void (*)(StadiumObject*))toyField_updateProp;
        obj->preDraw = toyField_drawPropOverlay;
        break;
    case 23:
        obj->preDraw = (void (*)(StadiumObject*))toyField_hideUnhitPanelLightNodes;
        obj->postDraw = (void (*)(StadiumObject*))toyField_restorePanelLightNodes;
        break;
    case 24:
        obj->preDraw = (void (*)(StadiumObject*))toyField_hideEmptyBaseNodes;
        obj->postDraw = (void (*)(StadiumObject*))toyField_restoreBaseNodes;
        break;
    case 26:
        obj->callback = (void (*)(StadiumObject*))toyField_loopAnim20To340;
        break;
    case 25:
        obj->callback = (void (*)(StadiumObject*))toyField_loopAnim60To420;
        break;
    }
}

// .text:0x000E763C size:0x3F0 mapped:0x807266D0
void toyField_buildBoundingBoxes(void) {
    Control ctrl;
    Mtx m;
    StadiumObject* obj;
    int off;
    int j;
    int group;
    s32 count;
    u32 objectCount = stadiumObjectCollision.objectCount;

    group = objectCount * sizeof(s32) + objectCount * sizeof(u16) +
            objectCount * sizeof(f32) + objectCount * 2 * sizeof(Vec);
    if (stadiumObjectCollision.hazardBoxes == NULL) {
        stadiumObjectCollision.hazardBoxes = (VecSrcDst*)_OSAllocFromHeap(4, group);
        stadiumObjectCollision.boxObjectCounts = (s32*)(stadiumObjectCollision.hazardBoxes + stadiumObjectCollision.objectCount);
        stadiumObjectCollision.boxObjectIndices = (f32*)(stadiumObjectCollision.boxObjectCounts + stadiumObjectCollision.objectCount);
        stadiumObjectCollision.boxObjectStarts = (u16*)(stadiumObjectCollision.boxObjectIndices + stadiumObjectCollision.objectCount);
    }
    memset(stadiumObjectCollision.hazardBoxes, 0, group);
    count = 0;
    for (group = 0; group < 10; group++) {
        off = stadiumObjectCollision.boxObjectStarts[count] =
            stadiumObjectCollision.boxObjectStarts[count - 1] + stadiumObjectCollision.boxObjectCounts[count - 1];
        initBoundingBoxLimits();
        if ((g_PadInput[0].hold & PAD_BUTTON_Y) && group != 0) {
            continue;
        }
        if ((g_PadInput[0].hold & PAD_BUTTON_X) && j != 0) {
            continue;
        }
        for (j = 0; j < TOY_LAYOUT_SLOTS - 1; j++) {
            if (toyPlacements[j].group != group) {
                continue;
            }
            obj = &stadiumObjectCollision.objects[j];
            if (obj->hasCollision && obj->triangles != NULL) {
                ((s32*)stadiumObjectCollision.boxObjectIndices)[off] = j;
                off++;
                stadiumObjectCollision.boxObjectCounts[count]++;
                ctrl.type = 0;
                obj = &stadiumObjectCollision.objects[j];
                CTRLSetTranslation(&ctrl, toyPlacements[j].pos.x, toyPlacements[j].pos.y, toyPlacements[j].pos.z);
                CTRLSetRotation(&ctrl, 0.0f, toyPlacements[j].rotY, 0.0f);
                CTRLBuildMatrix(&ctrl, m);
                transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
            }
        }
        if ((u32)stadiumObjectCollision.boxObjectCounts[count] != 0) {
            storeBoundingBoxCoordinates(&((Vec*)stadiumObjectCollision.hazardBoxes)[count * 2],
                                        &((Vec*)stadiumObjectCollision.hazardBoxes)[count * 2 + 1]);
            count++;
        }
    }
    for (group = 0; group < 10; group++) {
        off = stadiumObjectCollision.boxObjectStarts[count] =
            stadiumObjectCollision.boxObjectStarts[count - 1] + stadiumObjectCollision.boxObjectCounts[count - 1];
        initBoundingBoxLimits();
        for (j = 0; j < TOY_PROP_COUNT; j++) {
            if (toyPlacements[j].group != group) {
                continue;
            }
            obj = &stadiumObjectCollision.objects[j];
            if (obj->hasCollision && obj->triangles != NULL) {
                ((s32*)stadiumObjectCollision.boxObjectIndices)[off] = j + firstWallPanelObj;
                off++;
                stadiumObjectCollision.boxObjectCounts[count]++;
                obj = &stadiumObjectCollision.objects[j + firstWallPanelObj];
                ctrl.type = 0;
                CTRLSetTranslation(&ctrl, wallPanelPositions[j].x, wallPanelPositions[j].y, wallPanelPositions[j].z);
                CTRLSetRotation(&ctrl, 0.0f, wallPanelAngles[j], 0.0f);
                CTRLBuildMatrix(&ctrl, m);
                transformVectorsUpdateBoundingBox(m, (StadiumMeshData*)obj->triangles);
            }
        }
        if ((u32)stadiumObjectCollision.boxObjectCounts[count] != 0) {
            storeBoundingBoxCoordinates(&((Vec*)stadiumObjectCollision.hazardBoxes)[count * 2],
                                        &((Vec*)stadiumObjectCollision.hazardBoxes)[count * 2 + 1]);
            count++;
        }
        stadiumObjectCollision.boundingBoxCount = count;
    }
}

// .text:0x000E751C size:0x120 mapped:0x807265B0
TriangleGroup* toyField_getHazardTriangles(int idx, Mtx m) {
    Control ctrl;
    ToyFieldObj* obj;

    ctrl.type = 0;
    obj = (ToyFieldObj*)&stadiumObjectCollision.objects[idx];
    if (obj->state <= 7) {
        CTRLSetTranslation(&ctrl, toyPlacements[idx].pos.x, -0.04f, toyPlacements[idx].pos.z);
        CTRLSetRotation(&ctrl, 0.0f, toyPlacements[idx].rotY, 0.0f);
    } else {
        CTRLSetTranslation(&ctrl, wallPanelPositions[obj->wallIndex].x, -0.04f,
                           wallPanelPositions[obj->wallIndex].z);
        CTRLSetRotation(&ctrl, 0.0f, wallPanelAngles[obj->wallIndex], 0.0f);
    }
    CTRLBuildMatrix(&ctrl, m);
    return ((StadiumObject*)obj)->triangles;
}

// .text:0x000E7424 size:0xF8 mapped:0x807264B8
void toyField_preUpdate(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT) {
        unused_atBatFrames++;
        baseOccupied[0] = g_Minigame.toyField_runnerOnHome != 0;
        baseOccupied[1] = g_Minigame.toyField_runnerOnFirst != 0;
        baseOccupied[2] = g_Minigame.toyField_runnerOnSecond != 0;
        baseOccupied[3] = g_Minigame.toyField_runnerOnThird != 0;
        confirmedPanel = -1;
        touchedPanel = -1;
    }
    prevResult = lastResult;
    lastResult = g_Minigame.toyFieldBallStateResult;
    resultFrames += !PauseSimulation;
    if (prevResult != lastResult) {
        resultFrames = 0;
    }
    lbl_3_bss_AE51 = 0;
}

// .text:0x000E7388 size:0x9C mapped:0x8072641C
void processToyFieldObjectCollisions(Mtx view, StadiumDrawOrder* order) {
    StadiumObject* obj;
    StadiumDrawOrder* entry;
    StadiumObject* shadow;
    int i;

    obj = &stadiumObjectCollision.objects[stadiumObjectCollision.objectCount - 1];
    entry = order;
    i = stadiumObjectCollision.objectCount - 1;
    do {
        if (!obj->isVisible) {
            entry->index = i;
            entry++;
        }
        obj--;
    } while (i-- != 0);
    shadow = &stadiumObjectCollision.objects[stadiumObjectCollision.objectCount - 1];
    entry = order + stadiumObjectCollision.objectCount;
    i = stadiumObjectCollision.objectCount - 1;
    do {
        if (shadow->isVisible) {
            entry--;
            entry->index = i;
            entry->depth = 1.0f;
        }
        shadow--;
    } while (i-- != 0);
}

// .text:0x000E7364 size:0x24 mapped:0x807263F8
void toyField_onPanelTouched(int idx) {
    touchedPanel = ((ToyFieldObj*)&stadiumObjectCollision.objects[idx])->slot;
}

// .text:0x000E7350 size:0x14 mapped:0x807263E4
void toyField_confirmTouchedPanel(void) {
    confirmedPanel = touchedPanel;
}

// .text:0x000E6D90 size:0x5C0 mapped:0x80725E24
void toyField_drawPanel(StadiumObject* object) {
    ToyFieldObj* obj = (ToyFieldObj*)object;

    toyField_updatePanelMatrices(obj);
    if (g_GameLogic.gameStatus == GAME_STATUS_DEFAULT || g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
        toyField_resetPanelColor(obj);
        if (hitAll) {
            hitAll = FALSE;
        }
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
        if (g_Ball.AtBat_ContactResult != 0) {
            if (confirmedPanel == obj->slot &&
                g_Minigame.maybeTFCollisionResultState == panelResults[obj->state]) {
                memcpy(obj->color, obj->hitColor, 4);
                obj->bodyColor = toyFieldColors[8][2];
                if (!obj->showMarker) {
                    toyPlaySound(0x14, 0x28);
                }
                obj->showMarker = TRUE;
                if (g_Minigame.toyFieldBallStateResult != 0 &&
                    g_Minigame.toyFieldBallStateResult == panelResults[obj->state] &&
                    obj->state >= TOY_KIND_WALL) {
                    if (!wallPanelHit[obj->prop]) {
                        toyPlaySound(0x17, 0x2E);
                    }
                    wallPanelHit[obj->prop] = 1;
                }
            } else {
                memcpy(obj->color, obj->missColor, 4);
                obj->bodyColor = toyFieldColors[8][0];
                obj->showMarker = FALSE;
            }
        }
    } else {
        obj->_A0 = 0;
    }
    if (hitAll) {
        memcpy(obj->color, obj->hitColor, 4);
        obj->bodyColor = toyFieldColors[8][2];
        obj->showMarker = TRUE;
    }
    toyField_writePanelColors(obj);
    toyField_setPanelTevMode(obj);
    if (obj->extraModel != NULL) {
        sknRelated(obj->extraModel, getCameraByMode(returnsCurrentMode())->view);
        obj->extraModel->root->nodes[2]->dispObj = obj->extraModel->root->nodes[2]->altDispObj;
    }
}

// .text:0x000E6A48 size:0x348 mapped:0x80725ADC
void toyField_drawPanel_unused(StadiumObject* object) {
    ToyFieldObj* obj = (ToyFieldObj*)object;

    toyField_updatePanelMatrices(obj);
    toyField_setPanelTevMode(obj);
    if (obj->extraModel != NULL) {
        toyField_writePanelColors(obj);
        sknRelated(obj->extraModel, getCameraByMode(returnsCurrentMode())->view);
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && g_Minigame.toyFieldBallStateResult != 0 &&
        g_Minigame.toyFieldBallStateResult == panelResults[obj->state] && confirmedPanel == obj->slot &&
        obj->state >= TOY_KIND_WALL) {
        wallPanelHit[obj->prop] = 1;
    }
}

// .text:0x000E698C size:0xBC mapped:0x80725A20
void toyField_updateProp(ToyFieldObj* obj) {
    void* actor = obj->model->root;
    f32 frame = ACTGetAnimTime(obj->model->root);
    u8 prop = obj->state - TOY_PROP_SLOT;

    if (!wallPanelHit[prop]) {
        setActorAnimFrame(actor, 0.0f);
        AnimateActorBones(actor);
    }
    if (wallPanelHit[prop] && frame <= 60.0f) {
        AnimateActorBones(actor);
    }
}

// .text:0x000E68A8 size:0xE4 mapped:0x8072593C
void toyField_drawPropOverlay(StadiumObject* object) {
    ToyFieldObj* obj = (ToyFieldObj*)object;
    ToyActorRoot* extraRoot = obj->extraModel->root;
    f32 frame = ACTGetAnimTime(obj->model->root) - obj->model->animSpeed;

    if (frame < 0.0f) {
        frame = 0.0f;
    }
    if (obj->extraModel != NULL) {
        memcpy(obj->extraModel->ctrl, obj, sizeof(obj->extraModel->ctrl));
        setActorAnimFrame(extraRoot, frame);
        fn_800BDA24(obj->extraModel);
        obj->extraModel->root->drawFlags =
            fn_800B3C04(0, (StadiumModelNode*)obj->extraModel->root, returnFloatFromModeIndex(returnsCurrentMode())->view);
        sknRelated(obj->extraModel, getCameraByMode(returnsCurrentMode())->view);
    }
}

// .text:0x000E67F4 size:0xB4 mapped:0x80725888
void toyField_resetHitPanels(void) {
    u32 i;
    void* actor;

    for (i = 0; i < TOY_PROP_COUNT; i++) {
        wallPanelHit[i] = 0;
        actor = TOY_MODELS[TOY_PROP_SLOT + i].actor;
        toyActSetFrame(&TOY_MODELS[TOY_PROP_SLOT + i], 20.0f);
        setActorAnimFrame(actor, TOY_MODELS[TOY_PROP_SLOT + i].frame);
        AnimateActorBones(actor);
    }
}

// .text:0x000E6798 size:0x5C mapped:0x8072582C
void toyField_hideUnhitPanelLightNodes(ToyFieldObj* obj) {
    ToyActorRoot* root = obj->model->root;
    int i;

    for (i = 0; i < 7; i++) {
        if (wallPanelHit[i]) {
            root->nodes[i]->dispObj = root->nodes[i]->altDispObj;
        } else {
            root->nodes[i]->dispObj = NULL;
        }
    }
}

// .text:0x000E671C size:0x7C mapped:0x807257B0
void toyField_restorePanelLightNodes(ToyFieldObj* obj) {
    ToyActorRoot* root = obj->model->root;
    int i;

    for (i = 0; i < 7; i++) {
        root->nodes[i]->dispObj = root->nodes[i]->altDispObj;
    }
}

// .text:0x000E6684 size:0x98 mapped:0x80725718
void toyField_hideEmptyBaseNodes(ToyFieldObj* obj) {
    ToyActorNode* node;
    int i;

    for (i = 0; i < 3; i++) {
        node = obj->model->root->nodes[i];
        if (baseOccupied[i + 1]) {
            node->dispObj = node->altDispObj;
        } else {
            node->dispObj = NULL;
        }
    }
}

// .text:0x000E6638 size:0x4C mapped:0x807256CC
void toyField_restoreBaseNodes(ToyFieldObj* obj) {
    obj->model->root->nodes[0]->dispObj = obj->model->root->nodes[0]->altDispObj;
    obj->model->root->nodes[1]->dispObj = obj->model->root->nodes[1]->altDispObj;
    obj->model->root->nodes[2]->dispObj = obj->model->root->nodes[2]->altDispObj;
}

// .text:0x000E6578 size:0xC0 mapped:0x8072560C
void toyField_setPanelTevMode(ToyFieldObj* obj) {
    ToyDisplayObj* disp;
    ToyDisplayState* state;

    if (obj->extraModel != NULL) {
        disp = obj->extraModel->root->nodes[1]->dispObj;
        state = disp->state;
        if (disp->ref->kind->type != TOY_DISPLAY_TEV) {
            OSPanic("sta_c6.c", 0x713, "参照するディスプレイステートがTEV設定部分じゃないです\n");
        }
        if (obj->state == 2) {
            state->tev->mode = 1;
        } else if (obj->state == 10) {
            state->tev->mode = 0;
        } else {
            state->tev->mode = 4;
        }
    }
}

// .text:0x000E6528 size:0x50 mapped:0x807255BC
void toyField_resetPanelColor(ToyFieldObj* obj) {
    memcpy(obj->color, obj->baseColor, 4);
    obj->bodyColor = toyFieldColors[8][1];
    obj->showMarker = FALSE;
}

// .text:0x000E64A8 size:0x80 mapped:0x8072553C
u8* toyField_pickRandomColor(void) {
    switch ((u8)(rand() % 3)) {
    case 0:
        return colorChoices[0];
    case 1:
        return colorChoices[1];
    default:
        return colorChoices[2];
    }
}

// .text:0x000E6410 size:0x98 mapped:0x807254A4
void toyField_pickOtherColor(ToyFieldObj* obj) {
    u8* candidates[2];
    u8** out = candidates;
    u8* color = colorChoices[0];
    int i;

    for (i = 0; i < 3; i++, color += 4) {
        if (obj->colorFrom != color) {
            *out++ = color;
        }
    }
    obj->colorTo = candidates[rand() % 2];
}

// .text:0x000E5FEC size:0x424 mapped:0x80725080
void toyField_writePanelColors(ToyFieldObj* obj) {
    ToyColorAttr* attr;
    void* dst;

    attr = obj->extraModel->root->nodes[1]->dispObj->color;
    dst = attr->data;
    switch ((u8)(attr->formatBits >> 4)) {
    case GX_RGB565:
        *(u16*)dst = ((u16)(obj->color[0] >> 3) & 0x1F) << 11;
        *(u16*)dst |= ((u16)(obj->color[1] >> 2) & 0x3F) << 5;
        *(u16*)dst |= (u16)(obj->color[2] >> 3) & 0x1F;
        DCStoreRange(dst, 2);
        break;
    case GX_RGBA4:
        *(u16*)dst = ((u16)(obj->color[0] >> 4) & 0xF) << 12;
        *(u16*)dst |= ((u16)(obj->color[1] >> 4) & 0xF) << 8;
        *(u16*)dst |= ((u16)(obj->color[2] >> 4) & 0xF) << 4;
        *(u16*)dst |= (u16)(obj->color[3] >> 4) & 0xF;
        DCStoreRange(dst, 2);
        break;
    case GX_RGBA8:
        memcpy(dst, obj->color, 4);
        DCStoreRange(dst, 4);
        break;
    case GX_RGB8:
    case GX_RGBX8:
        *(u32*)dst = obj->color[0] << 16;
        *(u32*)dst |= obj->color[1] << 8;
        *(u32*)dst |= obj->color[2];
        DCStoreRange(dst, 3);
        break;
    case GX_RGBA6:
        *(u32*)dst = (obj->color[0] & 0xFC) << 24;
        *(u32*)dst = (obj->color[1] & 0xFC) << 18;
        *(u32*)dst = (obj->color[2] & 0xFC) << 12;
        *(u32*)dst = (obj->color[3] & 0xFC) << 6;
        DCStoreRange(dst, 3);
        break;
    }
    if (panelMarkersEnabled) {
        if (obj->showMarker) {
            obj->extraModel->root->nodes[2]->dispObj = obj->extraModel->root->nodes[2]->altDispObj;
        } else {
            obj->extraModel->root->nodes[2]->dispObj = NULL;
        }
    } else {
        obj->extraModel->root->nodes[2]->dispObj = NULL;
    }
    attr = obj->model->root->nodes[0]->dispObj->color;
    dst = attr->data;
    switch ((u8)(attr->formatBits >> 4)) {
    case GX_RGB565:
        *(u16*)dst = ((u16)(obj->bodyColor[0] >> 3) & 0x1F) << 11;
        *(u16*)dst |= ((u16)(obj->bodyColor[1] >> 2) & 0x3F) << 5;
        *(u16*)dst |= (u16)(obj->bodyColor[2] >> 3) & 0x1F;
        DCStoreRange(dst, 2);
        break;
    case GX_RGBA4:
        *(u16*)dst = ((u16)(obj->bodyColor[0] >> 4) & 0xF) << 12;
        *(u16*)dst |= ((u16)(obj->bodyColor[1] >> 4) & 0xF) << 8;
        *(u16*)dst |= ((u16)(obj->bodyColor[2] >> 4) & 0xF) << 4;
        *(u16*)dst |= (u16)(obj->bodyColor[3] >> 4) & 0xF;
        DCStoreRange(dst, 2);
        break;
    case GX_RGBA8:
        memcpy(dst, obj->bodyColor, 4);
        DCStoreRange(dst, 4);
        break;
    case GX_RGB8:
    case GX_RGBX8:
        *(u32*)dst = obj->bodyColor[0] << 16;
        *(u32*)dst |= obj->bodyColor[1] << 8;
        *(u32*)dst |= obj->bodyColor[2];
        DCStoreRange(dst, 3);
        break;
    case GX_RGBA6:
        *(u32*)dst = (obj->bodyColor[0] & 0xFC) << 24;
        *(u32*)dst = (obj->bodyColor[1] & 0xFC) << 18;
        *(u32*)dst = (obj->bodyColor[2] & 0xFC) << 12;
        *(u32*)dst = (obj->bodyColor[3] & 0xFC) << 6;
        DCStoreRange(dst, 3);
        break;
    }
}

// .text:0x000E5E70 size:0x17C mapped:0x80724F04
void toyField_unpackColor(u8* out, u8 formatBits, void* src) {
    u8 format = formatBits >> 4;

    if (out == NULL || src == NULL) {
        return;
    }
    switch (format) {
    case GX_RGB565:
        out[0] = (*(u16*)src >> 8) & 0xF8;
        out[1] = (*(u16*)src >> 3) & 0xFC;
        out[2] = *(u16*)src << 3;
        out[3] = 0xFF;
        break;
    case GX_RGBA4:
        out[0] = (*(u16*)src >> 12) & 0xF;
        out[1] = (*(u16*)src >> 8) & 0xF;
        out[2] = (*(u16*)src >> 4) & 0xF;
        out[3] = *(u16*)src & 0xF;
        out[0] = out[0] | (out[0] << 4);
        out[1] = out[1] | (out[1] << 4);
        out[2] = out[2] | (out[2] << 4);
        out[3] = out[3] | (out[3] << 4);
        break;
    case GX_RGBA8:
        out[0] = *(u32*)src >> 24;
        out[1] = *(u32*)src >> 16;
        out[2] = *(u32*)src >> 8;
        out[3] = *(u32*)src;
        break;
    case GX_RGB8:
    case GX_RGBX8:
        out[0] = *(u32*)src >> 24;
        out[1] = *(u32*)src >> 16;
        out[2] = *(u32*)src >> 8;
        out[3] = 0xFF;
        break;
    case GX_RGBA6:
        out[0] = (*(u16*)src & 0xFC0000) >> 16;
        out[1] = (*(u16*)src >> 10) & 0xFC;
        out[2] = (*(u16*)src >> 4) & 0xFC;
        out[3] = *(u16*)src << 2;
        break;
    }
}

// .text:0x000E5E14 size:0x5C mapped:0x80724EA8
int toyField_getColorSize(ToyColorRef* ref) {
    switch ((u8)(ref->attr->formatBits >> 4)) {
    case GX_RGB565:
    case GX_RGBA4:
        return 2;
    case GX_RGBA8:
        return 4;
    case GX_RGB8:
    case GX_RGBX8:
    case GX_RGBA6:
        return 3;
    }
    return 0;
}

// .text:0x000E5CBC size:0x158 mapped:0x80724D50
void toyField_blendPanelColor(ToyFieldObj* obj, f32 t) {
    u8* from = obj->colorFrom;
    u8* to = obj->colorTo;

    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    obj->color[0] = (1.0f - t) * from[0] + t * to[0];
    obj->color[1] = (1.0f - t) * from[1] + t * to[1];
    obj->color[2] = (1.0f - t) * from[2] + t * to[2];
    obj->color[3] = (1.0f - t) * from[3] + t * to[3];
}

// .text:0x000E5A84 size:0x238 mapped:0x80724B18
void toyField_updatePanelMatrices(ToyFieldObj* obj) {
    Control ctrl;
    Mtx base;
    ToyActorNode* node;
    int i;

    PSMTXIdentity(base);
    ctrl.type = 0;
    if (obj->state < TOY_KIND_WALL) {
        CTRLSetTranslation(&ctrl, toyPlacements[obj->slot].pos.x, toyPlacements[obj->slot].pos.y,
                           toyPlacements[obj->slot].pos.z);
        CTRLSetRotation(&ctrl, 0.0f, toyPlacements[obj->slot].rotY, 0.0f);
    } else {
        CTRLSetTranslation(&ctrl, wallPanelPositions[obj->wallIndex].x, wallPanelPositions[obj->wallIndex].y,
                           wallPanelPositions[obj->wallIndex].z);
        CTRLSetRotation(&ctrl, 0.0f, wallPanelAngles[obj->wallIndex], 0.0f);
    }
    CTRLBuildMatrix(&ctrl, base);
    for (i = 0; i < obj->model->root->nodeCount; i++) {
        node = obj->model->root->nodes[i];
        CTRLBuildMatrix(&node->ctrl, node->worldMtx);
        PSMTXConcat(base, node->worldMtx, node->worldMtx);
        PSMTXCopy(node->worldMtx, node->dispObj->mtx);
    }
    if (obj->extraModel != NULL) {
        for (i = 0; i < obj->extraModel->root->nodeCount; i++) {
            node = obj->extraModel->root->nodes[i];
            CTRLBuildMatrix(&node->ctrl, node->worldMtx);
            PSMTXConcat(base, node->worldMtx, node->worldMtx);
            if (node->dispObj != NULL) {
                PSMTXCopy(node->worldMtx, node->dispObj->mtx);
            }
        }
        obj->extraModel->root->drawFlags =
            fn_800B3C04(0, (StadiumModelNode*)obj->extraModel->root, returnFloatFromModeIndex(returnsCurrentMode())->view);
    }
    obj->model->root->drawFlags =
        fn_800B3C04(0, (StadiumModelNode*)obj->model->root, returnFloatFromModeIndex(returnsCurrentMode())->view);
}

// .text:0x000E5A1C size:0x68 mapped:0x80724AB0
void toyField_loopAnim60To420(StadiumObject* obj) {
    ACTActor* act = ((ACTActor*)obj->model)->actor;

    if (1.0f + ACTGetAnimTime(act) > 420.0f) {
        setActorAnimFrame(act, 60.0f);
    }
    AnimateActorBones(act);
}

// .text:0x000E59B4 size:0x68 mapped:0x80724A48
void toyField_loopAnim20To340(StadiumObject* obj) {
    ACTActor* act = ((ACTActor*)obj->model)->actor;

    if (1.0f + ACTGetAnimTime(act) > 340.0f) {
        setActorAnimFrame(act, 20.0f);
    }
    AnimateActorBones(act);
}

// .text:0x000E5924 size:0x90 mapped:0x807249B8
BOOL toyField_areAllPanelsHit(void) {
    int i;

    for (i = 0; i < TOY_PROP_COUNT; i++) {
        if (!wallPanelHit[i]) {
            break;
        }
    }
    if (i >= TOY_PROP_COUNT) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000E587C size:0xA8 mapped:0x80724910
// The index of the Toy Field panel that has been hit if there is exactly one, else -1.
int toyField_getOnlyHitPanel(void) {
    int count = 0;
    int last;
    int i;

    for (i = 0; i < TOY_PROP_COUNT; i++) {
        if (wallPanelHit[i]) {
            last = i;
            count++;
        }
    }
    if (count != 1) {
        return -1;
    }
    return last;
}
