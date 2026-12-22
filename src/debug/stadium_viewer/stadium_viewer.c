#define REP_HEADER_DATA_FN getRepHeaderData_rep0138
#include "debug/stadium_viewer/stadium_viewer.h"
#define SQRT2_LINKAGE static
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"
#include "Dolphin/gx.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/scene_task_list.h"
#include "Dolphin/stl.h"
#include "C3/control.h"
#include "stl/math.h"
#include "Dolphin/OS/OSCache.h"
#include "game/match_setup/match_loading.h"
#include "main/file/assets.h"

typedef struct FogParams1_4E0 {
    GXColor color;
    f32 nearZ;
    f32 farZ;
} FogParams1_4E0;

typedef struct StadiumViewScene {
    /*0x00*/ void (*func)(void);
    /*0x04*/ u8 pad04[8];
    /*0x0C*/ DrawingSceneStruct *parent;
    /*0x10*/ s16 state;
    /*0x12*/ u8 pad12[2];
    /*0x14*/ void *model;
    /*0x18*/ s16 index;
} StadiumViewScene;

#define INPUT1_FIELD(type, off) (*(type *)((u8 *)&g_PadInput + (off)))

typedef struct DbgVtxArray {
    /*0x00*/ s16 *data;
    /*0x04*/ u8 pad04[2];
    /*0x06*/ u8 format;
    /*0x07*/ u8 stride;
} DbgVtxArray;

typedef struct DbgDLEntry {
    /*0x00*/ u8 cmd;
    /*0x01*/ u8 pad01[3];
    /*0x04*/ u32 attrFlags;
    /*0x08*/ u8 *stream;
    /*0x0C*/ u32 size;
} DbgDLEntry;

typedef struct DbgDLHeader {
    /*0x00*/ u8 pad00[4];
    /*0x04*/ DbgDLEntry *entries;
    /*0x08*/ u16 count;
} DbgDLHeader;

typedef struct DbgGeo {
    /*0x00*/ DbgVtxArray *pos;
    /*0x04*/ u8 pad04[8];
    /*0x0C*/ DbgVtxArray *nrm;
    /*0x10*/ DbgDLHeader *dl;
    /*0x14*/ u8 pad14[4];
    /*0x18*/ Mtx mtx;
    /*0x48*/ u8 pad48[0x54 - 0x48];
    /*0x54*/ f32 minX;
    /*0x58*/ f32 maxX;
    /*0x5C*/ f32 minY;
    /*0x60*/ f32 maxY;
    /*0x64*/ f32 minZ;
    /*0x68*/ f32 maxZ;
} DbgGeo;

typedef struct DbgGeoSlot {
    DbgGeo *geo;
    s32 unk4;
} DbgGeoSlot;

typedef struct DbgGeoTable {
    /*0x00*/ u8 pad00[0x10];
    /*0x10*/ DbgGeoSlot *slots;
} DbgGeoTable;

typedef struct DbgActorEntry {
    /*0x00*/ Control *ctrl;
    /*0x04*/ u8 pad04[0x10];
    /*0x14*/ u16 geoKey;
    /*0x16*/ u8 pad16[4];
    /*0x1A*/ u16 flags;
} DbgActorEntry;

typedef struct DbgActorSet {
    /*0x00*/ u8 pad00[6];
    /*0x06*/ u16 count;
    /*0x08*/ u8 pad08[8];
    /*0x10*/ DbgGeoTable *geoTable;
    /*0x14*/ u8 pad14[0xC];
    /*0x20*/ DbgActorEntry entries[1];
} DbgActorSet;

typedef struct DbgDrawNode {
    /*0x00*/ u32 unk00;
    /*0x04*/ void (*draw)(void *);
    /*0x08*/ Mtx local;
    /*0x38*/ Mtx world;
    /*0x68*/ DbgActorSet *model;
} DbgDrawNode;

typedef struct DbgOffsetTable {
    /*0x00*/ u16 count;
    /*0x04*/ u32 offsets[1];
} DbgOffsetTable;

typedef struct DbgViewState {
    /*0x000*/ Mtx view;
    /*0x030*/ u16 yaw;
    /*0x032*/ u16 pitch;
    /*0x034*/ f32 strafe;
    /*0x038*/ f32 forward;
    /*0x03C*/ Vec target;
    /*0x048*/ Vec eye;
    /*0x054*/ f32 zoom;
    /*0x058*/ void *texHeader;
    /*0x05C*/ DbgDrawNode nodes[2];
    /*0x134*/ DbgDrawNode nodes2[2];
    /*0x20C*/ u8 pad20C[0x21C - 0x20C];
    /*0x21C*/ void *dlBuf;
    /*0x220*/ u8 pad220[4];
    /*0x224*/ void *list;
    /*0x228*/ s16 count;
    /*0x22A*/ s16 actorCount;
    /*0x22C*/ s16 visibleCount;
    /*0x22E*/ s16 selected;
    /*0x230*/ s8 stadium;
    /*0x231*/ s8 variant;
    /*0x232*/ u8 menuOpen;
    /*0x233*/ s8 menuSel;
    /*0x234*/ u8 flag234;
    /*0x235*/ s8 runHandler;
    /*0x236*/ u8 pad236[2];
    /*0x238*/ s8 flag238;
    /*0x239*/ s8 showBoxes;
    /*0x23A*/ u16 angle;
    /*0x23C*/ s8 fogSel;
    /*0x23D*/ u8 pad23D[0x3C0 - 0x23D];
} DbgViewState;

typedef struct CallbackRec {
    s32 reserved;
    void (*fn)(void);
} CallbackRec;


extern void readGXPerfMetrics(void);
extern void fn_80048C1C(void);
extern void selectGXPerfCounters(void);
extern void SetFog(s32 type, GXColor color, f32 nearZ, f32 farZ, f32 arg4, f32 arg5);
extern void SetFogNoneAgain(void);
extern void fn_800B806C(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
extern s32 getGXPerfCounter(u8 arg0);
extern void fn_80048E00(u8 arg0, s32 arg1);
extern void setGXPerfOverlayEnabled(s32 arg0);
// Common .bss owned by this TU (0x472B4-0x47674); the main reader.
DbgViewState gStadiumView;
extern u8 drawBufferIndex;
extern void addDrawCallback(s32 arg0, void *arg1);
extern void AdjustActorPointers(void *arg0);
extern void AdjustGEOPalettePointers(void *arg0);
extern void convertTextureHeader(void *arg0);
extern void UpdateTexturePalettePointers(void *arg0, void *arg1);
extern void haveActLayoutPointToGeoHeader(void *arg0, void *arg1);
extern u8 lbl_80366158[0x30];
extern void setMemoryStackLo(void *arg0);
extern void *_OSAllocFromHeap(s32 arg0, s32 arg1);
extern void renderingRelated(void);
extern s32 checkObjectVisibility(s32 arg0, void *box, MtxPtr mtx);
extern void DOVARender(void *dispObj, MtxPtr camera, u8 numLights, va_list list);
extern void makeLookAtMatrix(MtxPtr dst, Vec *eye, Vec *target, Vec *up);
extern void applyYScale14Over15(void *arg0, void *arg1);
extern void fn_800B9950(s32 arg0, f32 arg1, f32 arg2);
extern void collisionView_queueDraw(void);
extern void DOSetTevStageCallback(void *arg0);
extern void setLITLightPtr(s32 arg0);
extern void LITAlloc(void **light);
extern void LITInitAttn(void *light, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern void LITInitPos(void *light, f32 arg1, f32 arg2, f32 arg3);
extern void LITInitDir(void *light, f32 arg1, f32 arg2, f32 arg3);
/* Not C3/light/light.h: this unit passes LITInitColor its colour by value (the target
 * makes the copy), which light.h's GXColor* prototype would not allow. */
extern void LITXForm(void *arg0, void *arg1);
extern void LITInitColor(void *light, GXColor color);
extern void *ARAMTransfer(void *file, s32 arg1, s32 arg2, s32 arg3);
extern void DCFlushRangeNoSync(void *addr, u32 numBytes);
extern u8 lbl_803C6CF8[0x708];
extern f32 gCollisionRay[6];

static u8 gEnvMapTexture[0x2A88] ATTRIBUTE_ALIGN(32);
static GXTexObj gEnvMapTexObj;
static FogParams1_4E0 *gStadiumFog;
static u8 gHiddenActors[0x200];
static u8 lbl_1_bss_E0[0x200];
static u8 gEnvMapShowTexture;
static u32 gEnvMapIndScaleS;
static u32 gEnvMapIndScaleT;
static u8 gEnvMapIndReplace;
static u8 lbl_1_bss_D0;
static u32 lbl_1_bss_C8[2];
static s32 gStadiumCullNone;
static u8 gPerfCounterSel;
static u8 gShowStadiumNormals;
static u8 gEnvMapEnabled;

static u32 gStadiumFogParams[15][24] = {
    {
        0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000, 0x43E10000,
        0xAABED200, 0x42A00000, 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
        0x0070010A, 0x42A00000, 0x3F800000, 0x3F800000, 0x004001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x004001C0, 0x37F403C5, 0x00000000, 0x08800000,
    },
    {
        0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000, 0x43E10000,
        0xAABED200, 0x42A00000, 0x43E10000, 0x42280000, 0x3FC00000, 0x3FC00000,
        0x0FA001C0, 0x42A00000, 0x3F800000, 0x3F800000, 0x0F8001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x0F5001C0, 0x37F403C5, 0x00000000, 0x08400000,
    },
    {
        0xFFDC9600, 0x00000000, 0x44000000, 0xFFDC9600, 0x00000000, 0x44000000,
        0xFFDC9600, 0x00000000, 0x44000000, 0x42280000, 0x3FC00000, 0x3FC00000,
        0x0FA001C0, 0x42A00000, 0x3F800000, 0x3F800000, 0x0F8001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x0F5001C0, 0x37F403C5, 0x00000000, 0x08750000,
    },
    {
        0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000, 0x43E10000,
        0xAABED200, 0x42A00000, 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
        0x0B7001C0, 0x42A00000, 0x3F800000, 0x3F800000, 0x0B4001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x0B4001C0, 0x37F403C5, 0x00000000, 0x08600000,
    },
    {
        0x96AADC02, 0x42A00000, 0x43960000, 0x96AADC02, 0x42A00000, 0x43960000,
        0x96AADC02, 0x42A00000, 0x43960000, 0x42200000, 0x3F800000, 0x3F800000,
        0x0B7001C0, 0x42A00000, 0x3F800000, 0x3F800000, 0x0B4001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x0B4001C0, 0x00000000, 0x00FFFF00, 0x08600000,
    },
    {
        0xAABED207, 0x00000000, 0x43BE0000, 0xAABED207, 0x00000000, 0x43BE0000,
        0xAABED207, 0x00000000, 0x43BE0000, 0x42480000, 0x3F800000, 0x3F800000,
        0x0B8001C0, 0x42480000, 0x3F800000, 0x3F800000, 0x008001C0, 0x42480000,
        0x3F800000, 0x3F800000, 0x0B8001C0, 0x392B92A6, 0x00000000, 0x08480000,
    },
    {
        0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000, 0x43E10000,
        0xAABED200, 0x42A00000, 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
        0x0070010A, 0x42A00000, 0x3F800000, 0x3F800000, 0x004001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x004001C0, 0x37F403C5, 0x00000000, 0x08800000,
    },
    {
        0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000, 0x43E10000,
        0xAABED200, 0x42A00000, 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
        0x0070010A, 0x42A00000, 0x3F800000, 0x3F800000, 0x004001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x004001C0, 0x37F403C5, 0x00000000, 0x08800000,
    },
    {
        0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000, 0x43E10000,
        0xAABED200, 0x42A00000, 0x43E10000, 0x42280000, 0x3FC00000, 0x3FC00000,
        0x0FA001C0, 0x42A00000, 0x3F800000, 0x3F800000, 0x0F8001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x0F5001C0, 0x37F403C5, 0x00000000, 0x08400000,
    },
    {
        0xFFDC9600, 0x00000000, 0x44000000, 0xFFDC9600, 0x00000000, 0x44000000,
        0xFFDC9600, 0x00000000, 0x44000000, 0x42280000, 0x3FC00000, 0x3FC00000,
        0x0FA001C0, 0x42A00000, 0x3F800000, 0x3F800000, 0x0F8001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x0F5001C0, 0x37F403C5, 0x00000000, 0x08750000,
    },
    {
        0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000, 0x43E10000,
        0xAABED200, 0x42A00000, 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
        0x0B7001C0, 0x42A00000, 0x3F800000, 0x3F800000, 0x0B4001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x0B4001C0, 0x37F403C5, 0x00000000, 0x08600000,
    },
    {
        0x96AADC02, 0x42A00000, 0x43960000, 0x96AADC02, 0x42A00000, 0x43960000,
        0x96AADC02, 0x42A00000, 0x43960000, 0x42200000, 0x3F800000, 0x3F800000,
        0x0B7001C0, 0x42A00000, 0x3F800000, 0x3F800000, 0x0B4001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x0B4001C0, 0x00000000, 0x00FFFF00, 0x08600000,
    },
    {
        0xAABED207, 0x00000000, 0x43BE0000, 0xAABED207, 0x00000000, 0x43BE0000,
        0xAABED207, 0x00000000, 0x43BE0000, 0x42480000, 0x3F800000, 0x3F800000,
        0x0B8001C0, 0x42480000, 0x3F800000, 0x3F800000, 0x008001C0, 0x42480000,
        0x3F800000, 0x3F800000, 0x0B8001C0, 0x392B92A6, 0x00000000, 0x08480000,
    },
    {
        0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000, 0x43E10000,
        0xAABED200, 0x42A00000, 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
        0x0070010A, 0x42A00000, 0x3F800000, 0x3F800000, 0x004001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x004001C0, 0x37F403C5, 0x00000000, 0x08800000,
    },
    {
        0xAABED200, 0x42A00000, 0x43E10000, 0xAABED200, 0x42A00000, 0x43E10000,
        0xAABED200, 0x42A00000, 0x43E10000, 0x42200000, 0x3F800000, 0x3F800000,
        0x0070010A, 0x42A00000, 0x3F800000, 0x3F800000, 0x004001C0, 0x42A00000,
        0x3F800000, 0x3F800000, 0x004001C0, 0x37F403C5, 0x00000000, 0x08800000,
    },
};
static void *gStadiumViewLights[3] = {NULL, NULL, NULL};
static s32 gEnvMapSize = 0x40;
static GXColor gStadiumViewClearColor = {0xFF, 0x80, 0x80, 0x00};
static u8 gPerfOverlayEnabled = 1;
static void (*gStadiumViewTools[7])(void) = {stadiumView_selectActor, stadiumView_editCollisionRay, stadiumView_editFog, stadiumView_selectActor, NULL, stadiumView_editPerfCounters, NULL};
static f32 gStadiumCamUp[4] = {0.0f, 1.0f, 0.0f, 0.0f};
static CallbackRec gStadiumFogResetDraw[3] = {{0, stadiumView_resetFog}, {0, stadiumView_resetFog}, {0, (void (*)(void))0xFFFFFF0A}};
static CallbackRec gStadiumFogDraw[2] = {{0, stadiumView_applyFog}, {0, stadiumView_applyFog}};
static CallbackRec gPerfMetricsDraw[2] = {{0, stadiumView_readPerfMetrics}, {0, stadiumView_readPerfMetrics}};
static GXCullMode gStadiumCullMode = GX_CULL_BACK;
static u8 gHiddenActorsReset = 1;
static s32 gStadiumCount = 7;
static MatchFileDescriptor StadiumFiles_stadiumViewer[NUM_STADIUMS * 3] = {
    {ASSET_STADIUM_MARIO_STADIUM},
    {ASSET_STADIUM_MARIO_STADIUM_MINIGAME},
    {ASSET_STADIUM_MARIO_STADIUM_PRACTICE},
    {ASSET_STADIUM_BOWSERS_CASTLE},
    {ASSET_STADIUM_BOWSERS_CASTLE_MINIGAME},
    {ASSET_STADIUM_BOWSERS_CASTLE_PRACTICE},
    {ASSET_STADIUM_WARIO_PALACE},
    {ASSET_STADIUM_WARIO_PALACE},
    {ASSET_STADIUM_WARIO_PALACE},
    {ASSET_STADIUM_YOSHI_PARK},
    {ASSET_STADIUM_YOSHI_PARK_MINIGAME},
    {ASSET_STADIUM_YOSHI_PARK},
    {ASSET_STADIUM_PEACH_GARDEN},
    {ASSET_STADIUM_PEACH_GARDEN_MINIGAME},
    {ASSET_STADIUM_PEACH_GARDEN},
    {ASSET_STADIUM_DK_JUNGLE},
    {ASSET_STADIUM_DK_JUNGLE},
    {ASSET_STADIUM_DK_JUNGLE},
    {ASSET_STADIUM_TOY_FIELD},
    {ASSET_STADIUM_TOY_FIELD},
    {ASSET_STADIUM_TOY_FIELD},
};
static u8 gEnvMapMaxLevel = 3;
static f32 gEnvMapLevelScale[4] = {0.0625f, 0.25f, 0.5f, 1.0f};
static f32 gEnvMapLodBias = 2.0f;
static s32 gEnvMapMinFilter = GX_LIN_MIP_LIN;
static Vec gEnvMapViewDir = {0.0f, 0.0f, -1.0f};
static Vec gEnvMapWindowViewDir = {0.0f, 0.0f, -1.0f};
static f32 lbl_1_data_A54[6] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
static u8 lbl_1_data_A6C = 1;
static u8 gEnvMapIndSigned = 1;
static f32 gEnvMapIndMtxScale = 1.0f;
static f32 gEnvMapIndMtx[2][3] = {{0.5f, 0.0f, 0.0f}, {0.0f, 0.5f, 0.0f}};


// .text:0x000085A8 size:0x7C
void stadiumView_selectActor(void) {
    u16 buttons = INPUT1_FIELD(u16, 4);

    if (buttons & INPUT_BUTTON_LEFT) {
        gStadiumView.selected--;
        if (gStadiumView.selected < -1) {
            gStadiumView.selected = gStadiumView.actorCount - 1;
        }
    } else if (buttons & INPUT_BUTTON_RIGHT) {
        gStadiumView.selected++;
        if (gStadiumView.selected >= gStadiumView.actorCount) {
            gStadiumView.selected = -1;
        }
    }
}

// .text:0x00008368 size:0x240
void stadiumView_editCollisionRay(void) {
    u16 buttons = INPUT1_FIELD(u16, 4);
    u16 pressed;

    if (buttons & INPUT_BUTTON_LEFT) {
        gStadiumView.selected--;
        if (gStadiumView.selected < -1) {
            gStadiumView.selected = gStadiumView.count - 1;
        }
    } else if (buttons & INPUT_BUTTON_RIGHT) {
        gStadiumView.selected++;
        if (gStadiumView.selected >= gStadiumView.count) {
            gStadiumView.selected = -1;
        }
    } else {
        pressed = g_PadInput[0].trg;
        if (pressed & INPUT_BUTTON_X) {
            gStadiumView.showBoxes ^= 1;
        } else if (pressed & INPUT_BUTTON_A) {
            gStadiumView.flag238 ^= 1;
        }
    }

    gCollisionRay[0] += (f32)INPUT1_FIELD(s8, 0x10) / 128.0f;
    gCollisionRay[2] += (f32)INPUT1_FIELD(s8, 0x11) / 128.0f;
    gCollisionRay[3] += (f32)INPUT1_FIELD(s8, 0x12) / 128.0f;
    gCollisionRay[5] += (f32)INPUT1_FIELD(s8, 0x13) / 128.0f;

    if (!(g_PadInput[0].hold & INPUT_BUTTON_A)) {
        gCollisionRay[1] -= (f32)INPUT1_FIELD(u8, 0x15) / 1024.0f;
        gCollisionRay[1] += (f32)INPUT1_FIELD(u8, 0x14) / 1024.0f;
    } else {
        gCollisionRay[4] -= (f32)INPUT1_FIELD(u8, 0x15) / 1024.0f;
        gCollisionRay[4] += (f32)INPUT1_FIELD(u8, 0x14) / 1024.0f;
    }
}

// .text:0x00007FF8 size:0x370
void stadiumView_editFog(void) {
    switch (*(u16 *)((u8 *)&g_PadInput + 4)) {
        case INPUT_BUTTON_UP:
            if (--gStadiumView.fogSel < 0) {
                gStadiumView.fogSel = 5;
            }
            break;
        case INPUT_BUTTON_DOWN:
            if (++gStadiumView.fogSel >= 6) {
                gStadiumView.fogSel = 0;
            }
            break;
        case INPUT_BUTTON_LEFT:
            switch (gStadiumView.fogSel) {
                case 0: {
                    u8 v = --gStadiumFog->color.a;
                    switch (v) {
                        case 0xff:
                            gStadiumFog->color.a = 7;
                            break;
                        case 3:
                            gStadiumFog->color.a = 2;
                            break;
                        case 1:
                            gStadiumFog->color.a = 0;
                            break;
                    }
                    break;
                }
                case 1:
                    gStadiumFog->color.r--;
                    break;
                case 2:
                    gStadiumFog->color.g--;
                    break;
                case 3:
                    gStadiumFog->color.b--;
                    break;
                case 4:
                    if (--gStadiumFog->nearZ < 0.0f) {
                        gStadiumFog->nearZ = 0.0f;
                    }
                    break;
                case 5:
                    if (--gStadiumFog->farZ < 0.0f) {
                        gStadiumFog->farZ = 0.0f;
                    }
                    break;
            }
            break;
        case INPUT_BUTTON_RIGHT:
            switch (gStadiumView.fogSel) {
                case 0: {
                    u8 v = ++gStadiumFog->color.a;
                    switch (v) {
                        case 1:
                            gStadiumFog->color.a = 2;
                            break;
                        case 3:
                            gStadiumFog->color.a = 4;
                            break;
                        case 8:
                            gStadiumFog->color.a = 0;
                            break;
                    }
                    break;
                }
                case 1:
                    gStadiumFog->color.r++;
                    break;
                case 2:
                    gStadiumFog->color.g++;
                    break;
                case 3:
                    gStadiumFog->color.b++;
                    break;
                case 4:
                    if (++gStadiumFog->nearZ > 512.0f) {
                        gStadiumFog->nearZ = 512.0f;
                    }
                    break;
                case 5:
                    if (++gStadiumFog->farZ > 512.0f) {
                        gStadiumFog->farZ = 512.0f;
                    }
                    break;
            }
            break;
    }
}

// .text:0x00007EF8 size:0x100
void stadiumView_editPerfCounters(void) {
    u16 val = *(u16 *)((u8 *)&g_PadInput + 4);

    switch (val) {
        case 4:
        case 8:
            gPerfCounterSel = !gPerfCounterSel;
            break;
        case 1:
            fn_80048E00(gPerfCounterSel, getGXPerfCounter(gPerfCounterSel) - 1);
            break;
        case 2:
            fn_80048E00(gPerfCounterSel, getGXPerfCounter(gPerfCounterSel) + 1);
            break;
        case 0x100:
            gPerfOverlayEnabled = !gPerfOverlayEnabled;
            if (gPerfOverlayEnabled) {
                setGXPerfOverlayEnabled(0x3f);
            } else {
                setGXPerfOverlayEnabled(0);
            }
            break;
    }
}

// .text:0x00007E04 size:0xF4
void stadiumView_setProjection(f32 arg0) {
    Mtx44 frustum;
    f32 inv = 1.0f / arg0;

    C_MTXFrustum(frustum, -0.175f * inv, 0.175f * inv, 0.25f * inv, -0.25f * inv, 1.0f, 512.0f);
    GXSetProjection(frustum, GX_PERSPECTIVE);
    fn_800B806C(0, -240.0f * inv, 240.0f * inv, -320.0f * inv, 320.0f * inv, -512.0f, -1.0f, 1280.0f);
}

// .text:0x00007960 size:0x4A4
void stadiumView_updateCamera(void) {
    Mtx rotX;
    Mtx rotY;
    Mtx combined;
    Mtx44 frustum;
    Vec vec;
    Vec templatePt = {0.0f, 0.0f, 100.0f};
    f32 cosY;
    f32 inv;
    f32 sinY;

    gStadiumView.yaw -= INPUT1_FIELD(s8, 0x13) * 2;
    gStadiumView.pitch += INPUT1_FIELD(s8, 0x12) * 2;
    gStadiumView.strafe = (f32)INPUT1_FIELD(s8, 0x10) / -128.0f;
    gStadiumView.forward = (f32)INPUT1_FIELD(s8, 0x11) / 128.0f;

    if (g_PadInput[0].hold & INPUT_TRIGGER_Z) {
        gStadiumView.zoom -= (f32)INPUT1_FIELD(u8, 0x14) / 4096.0f;
        gStadiumView.zoom += (f32)INPUT1_FIELD(u8, 0x15) / 4096.0f;
    } else {
        gStadiumView.eye.y -= (f32)INPUT1_FIELD(u8, 0x15) / 1024.0f;
        gStadiumView.eye.y += (f32)INPUT1_FIELD(u8, 0x14) / 1024.0f;
    }

    vec.x = (f32)gStadiumView.yaw;
    vec.y = (f32)gStadiumView.pitch;
    vec.z = 0.0f;
    PSVECScale(&vec, 0.0000958738f, &vec);
    PSMTXRotRad(rotX, 'X', vec.x);
    PSMTXRotRad(rotY, 'Y', vec.y);
    sinY = rotY[0][2];
    cosY = rotY[0][0];
    PSMTXConcat(rotY, rotX, combined);
    PSMTXMultVec(combined, &templatePt, &gStadiumView.target);

    gStadiumView.eye.x += gStadiumView.forward * sinY - gStadiumView.strafe * cosY;
    gStadiumView.eye.z += gStadiumView.forward * cosY + gStadiumView.strafe * sinY;
    gStadiumView.target.x += gStadiumView.eye.x;
    gStadiumView.target.y += gStadiumView.eye.y;
    gStadiumView.target.z += gStadiumView.eye.z;
    makeLookAtMatrix(gStadiumView.view, &gStadiumView.eye, (Vec *)gStadiumCamUp,
                     &gStadiumView.target);

    inv = gStadiumView.zoom;
    inv = 1.0f / inv;
    C_MTXFrustum(frustum, -0.175f * inv, 0.175f * inv, 0.25f * inv, -0.25f * inv, 1.0f, 512.0f);
    GXSetProjection(frustum, GX_PERSPECTIVE);
    fn_800B806C(0, -240.0f * inv, 240.0f * inv, -320.0f * inv, 320.0f * inv, -512.0f, -1.0f, 1280.0f);

    stadiumView_transformLights(&gStadiumView);
    applyYScale14Over15(&gStadiumView, &gStadiumView);

    if (gEnvMapEnabled) {
        fn_800B9950(3, (f32)(0xFFFF - gStadiumView.pitch) / 32768.0f,
                    (f32)(s16)gStadiumView.yaw / 32768.0f);
    } else {
        fn_800B9950(3, 0.0f, 0.0f);
    }
}

// .text:0x000078E4 size:0x7C
void stadiumView_resetFog(void) {
    GXSetCopyClear(gStadiumViewClearColor, 0xffffff);
    if (gStadiumCullNone) {
        GXSetCullMode(0);
    } else {
        GXSetCullMode(2);
    }
    SetFogNoneAgain();
    GXSetAlphaCompare(4, 0, 0, 7, 0);
}

// .text:0x0000786C size:0x78
void stadiumView_applyFog(void) {
    selectGXPerfCounters();
    GXSetCopyClear(gStadiumViewClearColor, 0xffffff);
    SetFog(gStadiumFog->color.a, gStadiumFog->color, gStadiumFog->nearZ, gStadiumFog->farZ, 1.0f, 512.0f);
}

// .text:0x00007848 size:0x24
void stadiumView_readPerfMetrics(void) {
    readGXPerfMetrics();
    fn_80048C1C();
}

// .text:0x000077EC size:0x5C
void stadiumView_drawStadium(void *arg0) {
    GXSetCullMode(gStadiumCullMode);
    stadiumView_drawActors(arg0, 3, gStadiumViewLights[0], gStadiumViewLights[1], gStadiumViewLights[2]);
}

// .text:0x000073B8 size:0x434
void stadiumView_drawActors(void *arg0, u8 count, ...) {
    Mtx concat;
    f32 box[24];
    s32 i;
    s32 end;
    s16 sel;
    DbgGeo *geo;
    u16 key;
    DbgActorSet *set;
    DbgGeoTable *table;

    set = ((DbgDrawNode *)arg0)->model;
    table = set->geoTable;
    if (gHiddenActorsReset == 1) {
        memset(gHiddenActors, 0, sizeof(gHiddenActors));
        gHiddenActorsReset = 0;
    } else if (gHiddenActorsReset == 2) {
        memset(gHiddenActors, 1, sizeof(gHiddenActors));
        gHiddenActorsReset = 0;
    }

    end = set->count;
    sel = gStadiumView.selected;
    gStadiumView.visibleCount = 0;
    if (sel < 0) {
        i = 0;
    } else {
        i = sel;
        end = sel + 1;
    }

    for (; i < end; i++) {
        if (gHiddenActors[i] != 0) {
            continue;
        }
        key = set->entries[i].geoKey;
        if (key == 0xFFFF) {
            continue;
        }

        if (set->entries[i].flags & 1) {
            GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
        } else {
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
        }
        switch (set->entries[i].flags & 6) {
            case 2:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
                break;
            case 4:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCOL, GX_BL_ZERO, GX_LO_CLEAR);
                break;
            default:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                break;
        }

        geo = table->slots[key].geo;
        CTRLBuildMatrix(set->entries[i].ctrl, geo->mtx);
        PSMTXConcat(((DbgDrawNode *)arg0)->local, geo->mtx, geo->mtx);
        PSMTXConcat(((DbgDrawNode *)arg0)->world, geo->mtx, concat);

        box[0] = geo->maxX;
        box[1] = geo->maxY;
        box[2] = geo->minZ;
        box[3] = geo->minX;
        box[4] = geo->maxY;
        box[5] = geo->minZ;
        box[6] = geo->minX;
        box[7] = geo->maxY;
        box[8] = geo->maxZ;
        box[9] = geo->maxX;
        box[10] = geo->maxY;
        box[11] = geo->maxZ;
        box[12] = geo->maxX;
        box[13] = geo->minY;
        box[14] = geo->minZ;
        box[15] = geo->minX;
        box[16] = geo->minY;
        box[17] = geo->minZ;
        box[18] = geo->minX;
        box[19] = geo->minY;
        box[20] = geo->maxZ;
        box[21] = geo->maxX;
        box[22] = geo->minY;
        box[23] = geo->maxZ;

        if (checkObjectVisibility(0, box, concat)) {
            va_list args;
            gStadiumView.visibleCount++;
            va_start(args, count);
            DOVARender(geo, ((DbgDrawNode *)arg0)->world, count, args);
        }
    }

    if (gShowStadiumNormals != 0) {
        sel = gStadiumView.selected;
        end = set->count;
        if (sel < 0) {
            i = 0;
        } else {
            i = sel;
            end = sel + 1;
        }

        for (; i < end; i++) {
            if (gHiddenActors[i] != 0) {
                continue;
            }
            key = set->entries[i].geoKey;
            if (key == 0xFFFF) {
                continue;
            }

            geo = table->slots[key].geo;
            CTRLBuildMatrix(set->entries[i].ctrl, geo->mtx);
            PSMTXConcat(((DbgDrawNode *)arg0)->local, geo->mtx, geo->mtx);
            PSMTXConcat(((DbgDrawNode *)arg0)->world, geo->mtx, concat);

            box[0] = geo->maxX;
            box[1] = geo->maxY;
            box[2] = geo->minZ;
            box[3] = geo->minX;
            box[4] = geo->maxY;
            box[5] = geo->minZ;
            box[6] = geo->minX;
            box[7] = geo->maxY;
            box[8] = geo->maxZ;
            box[9] = geo->maxX;
            box[10] = geo->maxY;
            box[11] = geo->maxZ;
            box[12] = geo->maxX;
            box[13] = geo->minY;
            box[14] = geo->minZ;
            box[15] = geo->minX;
            box[16] = geo->minY;
            box[17] = geo->minZ;
            box[18] = geo->minX;
            box[19] = geo->minY;
            box[20] = geo->maxZ;
            box[21] = geo->maxX;
            box[22] = geo->minY;
            box[23] = geo->maxZ;

            if (checkObjectVisibility(0, box, concat)) {
                stadiumView_drawNormals(geo, ((DbgDrawNode *)arg0)->world);
            }
        }
    }
}

// .text:0x00007280 size:0x138
void stadiumView_queueDraw(void) {
    DbgDrawNode *node = &gStadiumView.nodes[drawBufferIndex];
    DbgDrawNode *node2;

    PSMTXCopy(gStadiumView.view, node->world);
    addDrawCallback(0, &gPerfMetricsDraw[drawBufferIndex]);
    addDrawCallback(0, node);
    addDrawCallback(0, &gStadiumFogDraw[drawBufferIndex]);

    node2 = &gStadiumView.nodes2[drawBufferIndex];
    PSMTXRotRad(node2->local, 'Y', 0.0000958738f * (f32)gStadiumView.angle);
    PSMTXCopy(gStadiumView.view, node2->world);
    addDrawCallback(0, node2);
    addDrawCallback(0, &gStadiumFogResetDraw[drawBufferIndex]);
}

// .text:0x0000717C size:0x104
void stadiumView_relocateStadium(u8 *arg0) {
    void *geo;
    u8 *tex;
    DbgActorSet *set;

    set = (DbgActorSet *)(arg0 + *(s32 *)(arg0 + 0x0));
    geo = arg0 + *(s32 *)(arg0 + 0xc);
    tex = arg0 + *(s32 *)(arg0 + 0x14);

    stadiumView_relocateCollision(arg0 + *(s32 *)(arg0 + 0x8));
    AdjustActorPointers(set);
    AdjustGEOPalettePointers(geo);
    convertTextureHeader(tex);
    gStadiumView.texHeader = tex + 4;
    UpdateTexturePalettePointers(geo, tex);
    haveActLayoutPointToGeoHeader(set, geo);
    gStadiumView.actorCount = set->count;
    gStadiumView.nodes[1].model = set;
    gStadiumView.nodes[0].model = set;

    set = (DbgActorSet *)(arg0 + *(s32 *)(arg0 + 0x4));
    geo = arg0 + *(s32 *)(arg0 + 0x10);
    AdjustActorPointers(set);
    AdjustGEOPalettePointers(geo);
    UpdateTexturePalettePointers(geo, tex);
    haveActLayoutPointToGeoHeader(set, geo);
    gStadiumView.nodes2[1].model = set;
    gStadiumView.nodes2[0].model = set;
}

// .text:0x00006E14 size:0x368
void stadiumView_update(void) {
    u16 buttons;

    stadiumView_updateCamera();

    if (gStadiumView.flag238 == 0) {
        stadiumView_queueDraw();
    } else {
        collisionView_queueDraw();
    }

    buttons = g_PadInput[0].trg;
    if (buttons & INPUT_BUTTON_MENU) {
        SetFogNoneAgain();
        currentDrawingItem->func = stadiumView_init;
    } else if (buttons & INPUT_BUTTON_B) {
        gStadiumView.runHandler = 0;
        gStadiumView.flag238 = 0;
        gStadiumView.menuOpen ^= 1;
        gStadiumView.selected = -1;
    }

    if (gStadiumView.menuOpen != 0) {
        switch (*(u16 *)((u8 *)&g_PadInput + 4)) {
            case INPUT_BUTTON_UP:
                if (--gStadiumView.menuSel < 0) {
                    gStadiumView.menuSel = 7;
                }
                break;
            case INPUT_BUTTON_DOWN:
                if (++gStadiumView.menuSel >= 8) {
                    gStadiumView.menuSel = 0;
                }
                break;
            case INPUT_BUTTON_A:
                switch (gStadiumView.menuSel) {
                    case 0:
                        gStadiumView.runHandler = 1;
                        gStadiumView.menuOpen = 0;
                        break;
                    case 1:
                        gStadiumView.selected = -1;
                        gStadiumView.runHandler = 1;
                        gStadiumView.menuOpen = 0;
                        break;
                    case 2:
                        gStadiumView.runHandler = 1;
                        gStadiumView.menuOpen = 0;
                        break;
                    case 3:
                        gStadiumView.runHandler = 1;
                        gStadiumView.menuOpen = 0;
                        break;
                    case 4:
                        gStadiumView.flag234 ^= 1;
                        break;
                    case 5:
                        gStadiumView.runHandler = 1;
                        gStadiumView.menuOpen = 0;
                        break;
                    case 6:
                        gEnvMapEnabled ^= 1;
                        break;
                    case 7:
                        gShowStadiumNormals ^= 1;
                        break;
                }
                break;
        }
    }

    if (gStadiumView.runHandler != 0) {
        gStadiumViewTools[gStadiumView.menuSel]();
    }

    if (gEnvMapEnabled) {
        DOSetTevStageCallback(stadiumView_setupEnvMapTev);
    } else {
        DOSetTevStageCallback(0);
    }
}

// .text:0x00006848 size:0x5CC
void stadiumView_selectStadium(void) {
    StadiumViewScene *item = (StadiumViewScene *)currentDrawingItem;

    switch (item->state) {
        case 0:
            setLITLightPtr(0);
            stadiumView_initEnvMapTexture(&gEnvMapTexObj, gEnvMapTexture, gEnvMapSize, gEnvMapSize);
            DOSetTevStageCallback(stadiumView_setupEnvMapTev);

            LITAlloc(&gStadiumViewLights[0]);
            LITAlloc(&gStadiumViewLights[1]);
            LITAlloc(&gStadiumViewLights[2]);

            {
                GXColor colors[3] = {{0xFF, 0x00, 0x00, 0xFF}, {0x00, 0x00, 0xFF, 0xFF}, {0x00, 0xFF, 0x00, 0xFF}};

                LITInitAttn(gStadiumViewLights[0], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                LITInitPos(gStadiumViewLights[0], 10000.0f, -200.0f, 0.0f);
                LITInitDir(gStadiumViewLights[0], 0.0f, 0.0f, 0.0f);
                LITInitColor(gStadiumViewLights[0], colors[0]);

                LITInitAttn(gStadiumViewLights[1], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                LITInitPos(gStadiumViewLights[1], 0.0f, -200.0f, 10000.0f);
                LITInitDir(gStadiumViewLights[1], 0.0f, 0.0f, 0.0f);
                LITInitColor(gStadiumViewLights[1], colors[1]);

                LITInitAttn(gStadiumViewLights[2], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                LITInitPos(gStadiumViewLights[2], 10000.0f, -200.0f, 10000.0f);
                LITInitDir(gStadiumViewLights[2], 0.0f, 0.0f, 0.0f);
                LITInitColor(gStadiumViewLights[2], colors[2]);
            }

            item->state = 1;
        /* fallthrough */
        case 1:
            switch (*(u16 *)((u8 *)&g_PadInput + 4)) {
                case INPUT_BUTTON_UP:
                    if (--gStadiumView.stadium < 0) {
                        gStadiumView.stadium = gStadiumCount - 1;
                    }
                    break;
                case INPUT_BUTTON_DOWN:
                    if (++gStadiumView.stadium >= gStadiumCount) {
                        gStadiumView.stadium = 0;
                    }
                    break;
                case INPUT_BUTTON_B:
                    if (++gStadiumView.variant > 2) {
                        gStadiumView.variant = 0;
                    }
                    break;
                case INPUT_BUTTON_A:
                    item->state = 2;
                    break;
                case INPUT_BUTTON_START:
                    DOSetTevStageCallback(NULL);
                    item->parent->state = 1;
                    break;
            }
            break;

        case 2:
            item->index = gStadiumView.stadium * 3 + gStadiumView.variant;
            item->model = ARAMTransfer(&StadiumFiles_stadiumViewer[item->index], 0, 0, 0);
            item->state = 3;
            gStadiumFog = (FogParams1_4E0 *)((u8 *)gStadiumFogParams + gStadiumView.stadium * 0x60 +
                                               gStadiumView.variant * 0xc);
            break;

        case 3:
            if ((s8)lbl_803C6CF8[0x715] != 1) {
                break;
            }
            stadiumView_relocateStadium(item->model);
            DCFlushRangeNoSync(item->model, ((u32 *)&StadiumFiles_stadiumViewer[item->index])[1] & 0x0FFFFFFF);
            currentDrawingItem->func = stadiumView_update;
            break;
    }
}

// .text:0x000066C4 size:0x184
void stadiumView_init(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    DbgViewState *state;
    s32 stadium;
    s32 variant;

    setMemoryStackLo(*(void **)(lbl_80366158 + 0x8));
    item->state = 0;

    state = &gStadiumView;
    stadium = state->stadium;
    variant = state->variant;
    memset(state, 0, 0x240);
    state->stadium = stadium;
    state->variant = variant;

    gStadiumView.dlBuf = _OSAllocFromHeap(0x20, 0x80000);
    gStadiumView.eye.y = -6.0f;
    gStadiumView.eye.z = -10.666667f;
    gStadiumView.yaw = -0xc94;
    gStadiumView.zoom = 0.63f;
    gStadiumView.selected = -1;
    gStadiumView.flag234 = 0;
    PSMTXIdentity(gStadiumView.nodes[0].local);

    gStadiumView.nodes[0].draw = stadiumView_drawStadium;
    gStadiumView.nodes[1] = gStadiumView.nodes[0];
    gStadiumView.nodes2[0].draw = (void (*)(void *))renderingRelated;
    gStadiumView.nodes2[1] = gStadiumView.nodes2[0];

    currentDrawingItem->func = stadiumView_selectStadium;
}

// .text:0x00006578 size:0x14C
void stadiumView_initEnvMapTexture(GXTexObj *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 minFilter;
    s32 levelW = arg2;
    s32 levelH = arg3;
    s32 offset = 0;
    s32 i;

    if (gEnvMapMaxLevel == 0) {
        arg2 /= 4;
        arg3 /= 4;
        stadiumView_fillEnvMap(arg1, arg2, arg3, 1.0f);
        minFilter = GX_LINEAR;
    } else {
        for (i = 0; i <= gEnvMapMaxLevel; i++) {
            stadiumView_fillEnvMap((u8 *)arg1 + offset * 2, levelW, levelH, gEnvMapLevelScale[i]);
            offset += levelW * levelH;
            levelW /= 2;
            levelH /= 2;
        }
        minFilter = gEnvMapMinFilter;
    }

    GXInitTexObj(arg0, arg1, (u16)arg2, (u16)arg3, 3, 1, 1, gEnvMapMaxLevel);
    GXInitTexObjLOD(arg0, minFilter, 1, 0.0f, (f32)gEnvMapMaxLevel, gEnvMapLodBias, 0, 0, 0);
}

// .text:0x00006050 size:0x528
#pragma dont_inline on
void stadiumView_fillEnvMap(void *arg0, s32 arg1, s32 arg2, f32 arg3) {
    u16 *buf = (u16 *)arg0;
    s32 w = arg1;
    s32 h = arg2;
    s32 y;
    s32 x;
    f32 ny2;
    f32 uAngle;
    f32 nx;
    f32 ny;
    f32 nxUv;
    f32 nyUv;
    f32 vAngle;
    f32 d;

    memset(arg0, 0, w * 2 * h);

    for (y = 0; y < h; y++) {
        ny = 2.0f * ((f32)y / (f32)h - 0.5f);
        nyUv = ny / 2 + 0.5f;
        ny2 = ny * ny;

        for (x = 0; x < w; x++) {
            Vec vec;
            Vec xz;
            Vec cross;

            nx = 2.0f * ((f32)x / (f32)w - 0.5f);
            nxUv = nx / 2 + 0.5f;

            if (y == h / 2) {
                d = 1.0f - nx * nx;
            } else {
                d = (1.0f - nx * nx) - ny2;
            }

            if (d < 0.0f) {
                vec.x = nx;
                vec.y = ny;
                vec.z = 0.0f;
                PSVECNormalize(&vec, &vec);
            } else {
                vec.z = -sqrt(d);
                vec.x = nx;
                vec.y = ny;
            }

            if (arg3 != 1.0f) {
                PSVECCrossProduct(&gEnvMapViewDir, &vec, &cross);
                if (PSVECMag(&cross)) {
                    f32 half;
                    f32 s;
                    f32 c;
                    Quaternion quat;
                    Mtx mtx;

                    PSVECNormalize(&cross, &cross);
                    half = (f32)acos(PSVECDotProduct(&gEnvMapViewDir, &vec));
                    half = half * arg3 / 2;
                    s = sin(half);
                    c = cos(half);
                    quat.x = cross.x * s;
                    quat.y = cross.y * s;
                    quat.z = cross.z * s;
                    quat.w = c;
                    PSMTXQuat(mtx, &quat);
                    PSMTXMultVec(mtx, &gEnvMapViewDir, &vec);
                }
            }

            xz.x = vec.x;
            xz.y = 0.0f;
            xz.z = vec.z;

            if (!PSVECMag(&xz)) {
                vAngle = 0.0f;
                uAngle = vAngle;
            } else {
                PSVECNormalize(&xz, &xz);
                if (ny == 0.0f) {
                    uAngle = 0.5f;
                } else {
                    uAngle = acos(PSVECDotProduct(&xz, &vec));
                    PSVECCrossProduct(&xz, &vec, &cross);
                    if (!PSVECMag(&cross)) {
                        uAngle = 0.0f;
                    } else if (cross.x < 0.0f) {
                        uAngle = -uAngle;
                    }
                    uAngle /= 3.1415927f;
                    uAngle += 0.5f;
                }
                if (nx == 0.0f) {
                    vAngle = 0.5f;
                } else {
                    vAngle = acos(PSVECDotProduct(&gEnvMapViewDir, &xz));
                    PSVECCrossProduct(&gEnvMapViewDir, &xz, &cross);
                    if (!PSVECMag(&cross)) {
                        vAngle = 0.0f;
                    } else if (cross.y > 0.0f) {
                        vAngle = -vAngle;
                    }
                    vAngle /= 3.1415927f;
                    vAngle += 0.5f;
                }
                vAngle -= nxUv;
                uAngle -= nyUv;
            }

            buf[((x / 4) << 4) + (y / 4) * w * 4 + (y % 4) * 4 + x % 4] =
                ((u8)(s32)(128.0f * vAngle + 128.0f) << 8) | (u8)(s32)(128.0f * uAngle + 128.0f);
        }
    }

    DCFlushRange(arg0, w * 2 * h);
}
#pragma dont_inline reset

// .text:0x00005AC0 size:0x590
void stadiumView_fillEnvMapWindow(void *arg0, s32 arg1, s32 arg2, f32 arg3) {
    u16 *buf = (u16 *)arg0;
    s32 w = arg1;
    s32 h = arg2;
    s32 yBand;
    s32 halfH;
    u8 band;
    s32 y;
    s32 x;
    f32 uAngle;
    f32 vAngle;
    f32 nx;
    f32 ny;
    f32 nxUv;
    f32 nyUv;
    f32 d;

    memset(arg0, 0, w * 2 * h);
    halfH = h / 2;

    for (y = 0; y < h; y++) {
        x = 0;
        ny = 2.0f * ((f32)y / (f32)h - 0.5f);
        nyUv = ny / 2 + 0.5f;
        yBand = (ny > 0.2f) & (ny < 0.8f);

        for (; x < w; x++) {
            Vec vec;
            Vec xz;
            Vec cross;

            nx = 2.0f * ((f32)x / (f32)w - 0.5f);
            nxUv = nx / 2 + 0.5f;
            band = (nx < 0.8f) & ((nx > 0.2f) & yBand);

            if (y == halfH) {
                d = 1.0f - nx * nx;
            } else {
                d = (1.0f - nx * nx) - ny * ny;
            }

            if (d < 0.0f) {
                vec.x = nx;
                vec.y = ny;
                vec.z = 0.0f;
                PSVECNormalize(&vec, &vec);
            } else {
                vec.z = -sqrt(d);
                vec.x = nx;
                vec.y = ny;
            }

            if (band && arg3 != 1.0f) {
                PSVECCrossProduct(&gEnvMapWindowViewDir, &vec, &cross);
                if (PSVECMag(&cross)) {
                    f32 c;
                    Quaternion quat;
                    Mtx mtx;

                    PSVECNormalize(&cross, &cross);
                    uAngle = (f32)acos(PSVECDotProduct(&gEnvMapWindowViewDir, &vec));
                    uAngle = uAngle * arg3 / 2;
                    vAngle = sin(uAngle);
                    c = cos(uAngle);
                    quat.x = cross.x * vAngle;
                    quat.y = cross.y * vAngle;
                    quat.z = cross.z * vAngle;
                    quat.w = c;
                    PSMTXQuat(mtx, &quat);
                    PSMTXMultVec(mtx, &gEnvMapWindowViewDir, &vec);
                }
            }

            xz.x = vec.x;
            xz.y = 0.0f;
            xz.z = vec.z;

            if (!PSVECMag(&xz)) {
                vAngle = 0.0f;
                uAngle = vAngle;
            } else {
                PSVECNormalize(&xz, &xz);
                if (ny == 0.0f) {
                    uAngle = 0.5f;
                } else {
                    uAngle = acos(PSVECDotProduct(&xz, &vec));
                    PSVECCrossProduct(&xz, &vec, &cross);
                    if (!PSVECMag(&cross)) {
                        uAngle = 0.0f;
                    } else if (cross.x < 0.0f) {
                        uAngle = -uAngle;
                    }
                    uAngle /= 3.1415927f;
                    uAngle += 0.5f;
                }
                if (nx == 0.0f) {
                    vAngle = 0.5f;
                } else {
                    vAngle = acos(PSVECDotProduct(&gEnvMapWindowViewDir, &xz));
                    PSVECCrossProduct(&gEnvMapWindowViewDir, &xz, &cross);
                    if (!PSVECMag(&cross)) {
                        vAngle = 0.0f;
                    } else if (cross.y > 0.0f) {
                        vAngle = -vAngle;
                    }
                    vAngle /= 3.1415927f;
                    vAngle += 0.5f;
                }
                vAngle -= nxUv;
                uAngle -= nyUv;
            }

            buf[((x / 4) << 4) + (y / 4) * w * 4 + (y % 4) * 4 + x % 4] =
                ((u8)(s32)(128.0f * vAngle + 128.0f) << 8) | (u8)(s32)(128.0f * uAngle + 128.0f);
        }
    }

    DCFlushRange(arg0, w * 2 * h);
}

// .text:0x00005924 size:0x19C
// Live-range splitting off: each case's reassigned w must stay in w's own register.
#pragma push
#pragma opt_lifetimes off
s32 debugGetTiledTexelOffset(s32 w, s32 x, s32 y, s32 bpp, s32 flag) {
    switch (bpp) {
        case 4: {
            s32 row;
            s32 col;

            w = (y / 8) * w;
            row = y % 8;
            col = x / 8;
            x %= 8;
            w = (col << 5) + w * 8 + row * 8 + x;
            break;
        }
        case 8: {
            s32 row;
            s32 col;

            w = (y / 4) * w;
            row = y % 4;
            col = x / 8;
            x %= 8;
            w = (col << 5) + w * 4 + row * 8 + x;
            break;
        }
        case 0x10: {
            s32 row;
            s32 col;

            w = (y / 4) * w;
            row = y % 4;
            col = x / 4;
            x %= 4;
            w = (col << 4) + w * 4 + row * 4 + x;
            break;
        }
        case 0x20: {
            s32 row;
            s32 col;

            w = (y / 4) * w;
            row = y % 4;
            col = x / 8;
            x %= 4;
            w = (col << 4) + w * 4 + row * 8 + x;
            if (flag != 0) {
                w += 0x10;
            }
            break;
        }
    }
    return w;
}
#pragma pop

// .text:0x00005698 size:0x28C
void stadiumView_drawEnvMapPreview(void) {
    Mtx44 ortho;
    Mtx posMtx;

    C_MTXOrtho(ortho, 0.0f, 448.0f, 0.0f, 640.0f, -0.0f, -0.5f);
    GXSetProjection(ortho, GX_ORTHOGRAPHIC);
    PSMTXIdentity(posMtx);
    GXLoadPosMtxImm(posMtx, 0);
    GXSetCurrentMtx(0);
    GXSetZMode(1, 7, 0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xd, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 2, 2);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXLoadTexObj(&gEnvMapTexObj, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 100.0f, 0.0f);
    GXTexCoord2u16(0, 0);
    GXPosition3f32(0.0f, 356.0f, 0.0f);
    GXTexCoord2u16(0, 4);
    GXPosition3f32(256.0f, 356.0f, 0.0f);
    GXTexCoord2u16(4, 4);
    GXPosition3f32(256.0f, 100.0f, 0.0f);
    GXTexCoord2u16(4, 0);
    GXSetNumIndStages(0);
    GXSetTevDirect(0);
}

// .text:0x00005544 size:0x154
void stadiumView_setupEnvMapTev(int stage, int indStage, int indMtx, int coord, int map) {
    u8 mode;

    GXLoadTexObj(&gEnvMapTexObj, map);
    mode = gEnvMapShowTexture;
    if (mode != 0) {
        if (mode & 2) {
            map--;
        }
        if (mode & 4) {
            coord--;
        }
        GXSetTevOrder(stage, coord, map, GX_COLOR_NULL);
        GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
        GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    } else {
        GXSetNumIndStages(1);
        GXSetIndTexMtx(indMtx, gEnvMapIndMtx, (s8)gEnvMapIndMtxScale);
        GXSetIndTexOrder(indStage, coord, map);
        GXSetIndTexCoordScale(indStage, gEnvMapIndScaleS, gEnvMapIndScaleT);
        GXSetTevIndWarp(stage, indStage, gEnvMapIndSigned, gEnvMapIndReplace, indMtx);
    }
}

// .text:0x00005540 size:0x4
void fn_1_5540(void) {
    return;
}

// .text:0x000054E0 size:0x60
void stadiumView_transformLights(void *arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        LITXForm(gStadiumViewLights[i], arg0);
    }
}

// .text:0x00004E98 size:0x648
#pragma dont_inline on
void stadiumView_drawNormals(void *arg0, void *arg1) {
    DbgGeo *geo = (DbgGeo *)arg0;
    Mtx concat;
    s32 attrType[21];
    f32 vx, vy, vz;
    s32 nrmIdx;
    s32 posIdx;
    s32 vcount;
    s32 i;
    u32 consumed;
    u8 *stream;

    if (geo->nrm == NULL || geo->pos == NULL || geo->dl == NULL) {
        return;
    }

    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    PSMTXConcat((MtxPtr)arg1, geo->mtx, concat);
    GXLoadPosMtxImm(concat, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    for (i = 0; i < geo->dl->count; i++) {
        switch (geo->dl->entries[i].cmd) {
            case 0:
            case 1:
                break;
            case 2: {
                u32 flags;
                s32 j;
                s32 shift;

                memset(attrType, 0, sizeof(attrType));
                flags = geo->dl->entries[i].attrFlags;
                for (j = GX_VA_POS, shift = 2; j < 21; j++, shift += 2) {
                    s32 v = (flags >> shift) & 3;
                    if (v != 0) {
                        attrType[j] = v;
                    }
                }
                break;
            }
            case 3:
                break;
        }

        stream = geo->dl->entries[i].stream;
        if (stream != NULL) {

            consumed = 0;
            while (consumed < geo->dl->entries[i].size) {
                s32 handled = 0;

                switch (*stream) {
                    case GX_CMD_NOP:
                        handled = 1;
                        stream += 1;
                        consumed += 1;
                        break;
                    case GX_CMD_LOAD_BP_REG:
                        handled = 1;
                        stream += 5;
                        consumed += 5;
                        break;
                    case GX_CMD_LOAD_CP_REG:
                        handled = 1;
                        stream += 6;
                        consumed += 6;
                        break;
                    case GX_CMD_LOAD_XF_REG: {
                        s32 adv = *(u16 *)stream * 4 + 5;
                        handled = 1;
                        stream += adv;
                        consumed += adv;
                        break;
                    }
                    case GX_CMD_LOAD_INDX_A:
                    case GX_CMD_LOAD_INDX_B:
                    case GX_CMD_LOAD_INDX_C:
                    case GX_CMD_LOAD_INDX_D:
                        handled = 1;
                        stream += 5;
                        break;
                    case GX_CMD_CALL_DL:
                    case GX_CMD_INVL_VC:
                        handled = 1;
                        stream += 1;
                        consumed += 1;
                        break;
                    case GX_CMD_DRAW_QUADS:
                    case GX_CMD_DRAW_TRIANGLES:
                    case GX_CMD_DRAW_TRIANGLE_STRIP:
                    case GX_CMD_DRAW_TRIANGLE_FAN:
                    case GX_CMD_DRAW_LINES:
                    case GX_CMD_DRAW_LINE_STRIP:
                    case GX_CMD_DRAW_POINTS:
                        break;
                }

                if (handled == 0) {
                    vcount = *(u16 *)(stream + 1);

                    stream += 3;
                    consumed += 3;
                    GXBegin(GX_LINES, GX_VTXFMT0, vcount * 2);

                    while (vcount-- != 0) {
                        s32 k;
                        s32 attr;
                        DbgVtxArray *arr;
                        u8 format;
                        u8 stride;
                        f32 scale;

                        for (k = 0, attr = GX_VA_POS; k < 12; k++, attr++) {
                            s32 t = attrType[attr];
                            if (t != 0) {
                                switch (attr) {
                                    case GX_VA_POS:
                                        switch (t) {
                                            case GX_DIRECT:
                                                break;
                                            case GX_INDEX8:
                                                posIdx = stream[0];
                                                break;
                                            case GX_INDEX16:
                                                posIdx = *(u16 *)stream;
                                                break;
                                        }
                                        break;
                                    case GX_VA_NRM:
                                        switch (t) {
                                            case GX_DIRECT:
                                                break;
                                            case GX_INDEX8:
                                                nrmIdx = stream[0];
                                                break;
                                            case GX_INDEX16:
                                                nrmIdx = *(u16 *)stream;
                                                break;
                                        }
                                        break;
                                }
                                switch (t) {
                                    case GX_INDEX8:
                                        stream += 1;
                                        consumed += 1;
                                        break;
                                    case GX_INDEX16:
                                        stream += 2;
                                        consumed += 2;
                                        break;
                                }
                            }
                        }

                        arr = geo->pos;
                        format = arr->format;
                        stride = arr->stride;
                        scale = 1 << (format & 0xf);
                        switch ((format >> 4) & 0xf) {
                            case GX_S16: {
                                s16 *p = arr->data;
                                p += stride * posIdx;
                                vx = p[0] / scale;
                                vy = p[1] / scale;
                                vz = p[2] / scale;
                                break;
                            }
                        }
                        GXWGFifo.f32 = vx;
                        GXWGFifo.f32 = vy;
                        GXWGFifo.f32 = vz;
                        GXWGFifo.u32 = 0xff0000ff;

                        arr = geo->nrm;
                        format = arr->format;
                        stride = arr->stride;
                        scale = 1 << (format & 0xf);
                        switch ((format >> 4) & 0xf) {
                            case GX_S16: {
                                s16 *p = arr->data;
                                p += stride * nrmIdx;
                                vx += p[0] / scale;
                                vy += p[1] / scale;
                                vz += p[2] / scale;
                                break;
                            }
                        }
                        GXWGFifo.f32 = vx;
                        GXWGFifo.f32 = vy;
                        GXWGFifo.f32 = vz;
                        GXWGFifo.u32 = 0xffff;
                    }
                }
            }
        }
    }
}
#pragma dont_inline reset

// .text:0x00004DD8 size:0xC0
#pragma dont_inline on
void stadiumView_relocateCollision(void *arg0) {
    DbgOffsetTable *table = arg0;
    u32 *p;
    s32 i;

    gStadiumView.count = table->count;
    gStadiumView.list = table->offsets;
    p = table->offsets;
    for (i = (s16)table->count; i >= 0; i--) {
        *p++ += (u32)table;
    }
}
#pragma dont_inline reset
