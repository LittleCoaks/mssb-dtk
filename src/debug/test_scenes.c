#define REP_HEADER_DATA_FN getRepHeaderData_rep7730
#define SQRT2_LINKAGE static
#include "game/UnknownHomes_Game.h"
#include "debug/test_scenes.h"
#include "main/file/dvd_cancel.h"
#include "header_rep_data.h"
#include "main/system/scene_task_list.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXLight.h"
#include "Dolphin/GX/GXTev.h"
#include "Dolphin/GX/GXTransform.h"
#include "Dolphin/GX/GXTexture.h"
#include "Dolphin/GX/GXFifo.h"
#include "Dolphin/GX/GXFrameBuffer.h"
#include "Dolphin/mtx.h"
#include "Dolphin/mtxext.h"
#include "Dolphin/os.h"
#include "C3/control.h"
#include "stl/math.h"
#include "main/system/sub.h"
#include "Dolphin/GX/GXPixel.h"
#include "stl/mem.h"
#include "Dolphin/rand.h"
#include "main/text/text.h"
#include "main/ui/File_0x800363d8.h"
#include "main/ui/File_0x80034e20.h"
#include "main/file/assets.h"

#define GFX_OBJ(item) \
    ((u8 *)graphicsRelatedArray[*(u16 *)(*(u8 **)((u8 *)(item) + 0x14) + 0x14)].object)

extern void *ARAMTransfer(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void rodApplyForce(void *arg0, void *arg1, f32 arg2);
extern void dbgCam_load(void *arg0, s32 arg1);
extern void debugDrawGrid(s32 arg0, s32 arg1, f32 arg2);
extern void setGXPerfOverlayEnabled(s32 arg0);
extern void fn_80048E00(s32 arg0, s32 arg1);
extern void setMemoryStackLo(void *arg0);
extern s32 selectSpriteRenderState(s32 arg0);
extern void fn_800B1188(void);
extern void addDrawCallback(s32 arg0, void *arg1);
extern s32 diskReadRelated(void *arg0, s32 arg1);
extern s32 fn_80035DD4(s32 arg0);
extern void rodInitY(void *buf, f32 a, f32 b, f32 c, f32 d);
extern void dbgCam_init(void *arg0);

extern u8 lbl_80366158[0x30];
extern u8 drawBufferIndex;
extern void removeGraphicsElementFromScene(void *arg0);
extern void fn_80035A00(void);
extern void ropeSetDefaults(void *arg0);
extern void fn_80048C1C(void);
extern void selectGXPerfCounters(void);
extern void readGXPerfMetrics(void);

extern void LITAlloc(void *slot);
extern void LITInitAttn(void *light, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern void LITInitPos(void *light, f32 arg1, f32 arg2, f32 arg3);
extern void LITInitDir(void *light, f32 arg1, f32 arg2, f32 arg3);
extern void LITInitColor(void *light, GXColor *color);
extern void *ActorObjectInitTable(s32 arg0, u32 arg1, void *arg2);
extern void LoadActorLayout(void *arg0);
extern void convertGeometryAndSknHeader(void *arg0, s32 arg1);
extern void animateBallRelated(void *arg0, u16 arg1, u16 arg2, void *arg3, s32 arg4, s32 arg5);
extern void fn_800B2C08(void *arg0, s32 arg1);
extern void storeActorDrawArgs(void *arg0, s32 arg1, ...);
extern void haveActLayoutPointToGeoHeader(void *arg0, void *arg1);

extern void dbgCam_control(void *arg0, u16 arg1, u16 arg2, u16 arg3, void *arg4);
extern void dbgCam_updateMatrices(void *arg0);
extern void rodStepBounce(void *arg0);
extern s32 getGXPerfCounter(s32 arg0);
extern void ropeStep(void *arg0, void *arg1, s32 arg2, void *arg3);
extern void ropeInit(u8 arg0, void *arg1, void *arg2, f32 arg3, f32 arg4);
extern void convertTextureHeader(void *arg0);
extern void fn_800BDA24(void *arg0);
extern void drawActorObjectTable(void *arg0, void *arg1);
extern void charView_freeCamera(void *arg0);
extern void *_OSAllocFromHeap(s32 arg0, s32 arg1);
extern void copyTextureRect(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
extern void debugSetupVtxFormat(GXTevMode mode, s32 texFrac, BOOL hasNormals);

typedef struct {
    u32 files[0x40][4];
    char names[0x3AC];
} DebugFileTable;

static DebugFileTable gSpriteViewFiles = {
    {
        {ASSET_TEX_MENU_FONT_NINTENDO_LOGO_AND_FRAMES},
        {ASSET_TEX_IN_GAME_HUD_TEXT_COUNTS_TEAM_NAMES_RESULTS},
        {ASSET_TEX_HUD_FRAMES},
        {ASSET_TEX_CONTROLS_SCREEN},
        {ASSET_TEX_RESULTS_AND_RANKING_SCREENS},
        {ASSET_TEX_PLAY_CALL_TEXT_DOUBLE_LIGHTNING},
        {ASSET_TEX_MENU_BARS_AND_CURSORS},
        {ASSET_TEX_HELP_SCREENS_BATTING_MARIO},
        {ASSET_TEX_HELP_SCREENS_PITCHING_BOWSER},
        {ASSET_TEX_HELP_SCREENS_3},
        {ASSET_TEX_HELP_SCREENS_4},
        {ASSET_TEX_HELP_SCREENS_5},
        {ASSET_TEX_HELP_SCREENS_6},
        {ASSET_TEX_HELP_SCREENS_7},
        {ASSET_TEX_HELP_SCREENS_8},
        {ASSET_TEX_PRACTICE_ICONS_BALL_BAT_GOOD_JOB},
        {ASSET_TEX_TEXT_GLYPH_SHEETS},
        {ASSET_TEX_TEAM_NAME_LOGOS_ALL_CAPTAINS},
        {ASSET_TEX_TEAM_NAME_LOGOS_MARIO},
        {ASSET_TEX_TEAM_NAME_LOGOS_LUIGI},
        {ASSET_TEX_TEAM_NAME_LOGOS_PEACH},
        {ASSET_TEX_TEAM_NAME_LOGOS_DAISY},
        {ASSET_TEX_TEAM_NAME_LOGOS_YOSHI},
        {ASSET_TEX_TEAM_NAME_LOGOS_BIRDO},
        {ASSET_TEX_TEAM_NAME_LOGOS_WARIO},
        {ASSET_TEX_TEAM_NAME_LOGOS_WALUIGI},
        {ASSET_TEX_TEAM_NAME_LOGOS_DONKEY_KONG},
        {ASSET_TEX_TEAM_NAME_LOGOS_DIDDY_KONG},
        {ASSET_TEX_TEAM_NAME_LOGOS_BOWSER},
        {ASSET_TEX_TEAM_NAME_LOGOS_BOWSER_JR},
        {ASSET_TEX_HELP_TEXT_PAGES},
        {ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS},
        {ASSET_TEX_RECORDS_BOOK},
        {ASSET_STADIUM_PREVIEWS},
        {ASSET_TEX_OPTIONS_SCREEN_TEXT},
        {ASSET_TEX_TITLE_SCREEN_LOGO_AND_ARTWORK},
        {ASSET_TEX_TITLE_SCREEN_MARIO_AND_DK_ARTWORK},
        {ASSET_TEX_MENU_SCREEN_BACKGROUNDS_TEAM_SETUP},
        {ASSET_TEX_CHARACTER_PORTRAITS_DOTTED},
        {ASSET_TEX_BLANK_TEXTURE_1},
        {ASSET_TEX_BLANK_TEXTURE_2},
        {ASSET_TEX_BLANK_TEXTURE_3},
        {ASSET_TEX_BLANK_TEXTURE_4},
        {ASSET_TEX_BLANK_TEXTURE_5},
        {ASSET_TEX_BLANK_TEXTURE_6},
        {ASSET_TEX_BLANK_TEXTURE_7},
        {ASSET_TEX_LOADING_TIP_WELCOME_TO_MARIO_SUPERSTAR_BASEBALL},
        {ASSET_TEX_LOADING_TIP_WHAT_S_A_STAR_CHANCE},
        {ASSET_TEX_LOADING_TIP_STAR_CHANCE},
        {ASSET_TEX_LOADING_TIP_WHAT_S_CHEMISTRY},
        {ASSET_TEX_LOADING_TIP_WATCH_YOUR_STAMINA},
        {ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_THE_BLOCKS},
        {ASSET_TEX_LOADING_TIP_WATCH_OUT_FOR_BARRELS},
        {ASSET_TEX_LOADING_TIP_CAREFUL_WHEN_YOU_CROSS_THE_RIVER},
        {ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_A_KLAPTRAP},
        {ASSET_TEX_LOADING_TIP_STAY_AWAY_FROM_CHAIN_CHOMPS},
        {ASSET_TEX_LOADING_TIP_FORECAST_SANDSTORMS},
        {ASSET_TEX_LOADING_TIP_TEAM_STARS_ARE_HIDDEN_IN_THE_SAND},
        {ASSET_TEX_LOADING_TIP_PIRANHA_PLANT_INFESTATION},
        {ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_THE_STAR_PIRANHA_PLANT},
        {ASSET_TEX_LOADING_TIP_THWOMPS_CAN_BE_A_PAIN},
        {ASSET_TEX_LOADING_TIP_DON_T_GET_BURNT},
        {ASSET_TEX_LOADING_TIP_AIM_FOR_THE_STAR_PANEL},
        {0x0, 0x0, 0x0, 0x0}
    },
    "game_td\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "result\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "operation\0\0\0\0\0\0\0\0\0\0\0"
    "game_toy\0\0\0\0\0\0\0\0\0\0\0\0"
    "game_slot\0\0\0\0\0\0\0\0\0\0\0"
    "score\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "rule_toy\0\0\0\0\0\0\0\0\0\0\0\0"
    "rule_mini_01\0\0\0\0\0\0\0\0"
    "rule_mini_02\0\0\0\0\0\0\0\0"
    "rule_mini_03\0\0\0\0\0\0\0\0"
    "rule_mini_05\0\0\0\0\0\0\0\0"
    "rule_mini_04\0\0\0\0\0\0\0\0"
    "rule_mini_06\0\0\0\0\0\0\0\0"
    "rule_mini_07\0\0\0\0\0\0\0\0"
    "training\0\0\0\0\0\0\0\0\0\0\0\0"
    "common\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_all\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_00\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_01\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_02\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_03\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_04\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_05\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_06\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_07\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_08\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_09\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_10\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_11\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "chara_sel\0\0\0\0\0\0\0\0\0\0\0"
    "select\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "dictionary\0\0\0\0\0\0\0\0\0\0"
    "score\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "end\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "option\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "logo_all\0\0\0\0\0\0\0\0\0\0\0\0"
    "title\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "comingsoon\0\0\0\0\0\0\0\0\0\0"
    "bg_test\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "load\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "fade00\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "fade01\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "fade02\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "fade03\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "fade04\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "fade05\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "fade06\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
};

static u8 gSpriteViewDesc[0x40] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF,
    0x01, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

static u32 gRopeNodeColors[8][7] = {
    {0xFF0000FF, 0x00FF00FF, 0xFFFF00FF, 0x0000FFFF, 0xFF00FFFF, 0x00FFFFFF, 0xFFFFFFFF},
    {0xFF0000FF, 0x00FF00FF, 0xFFFF00FF, 0x0000FFFF, 0xFF00FFFF, 0x00FFFFFF, 0xFFFFFFFF},
    {0xFF0000FF, 0x00FF00FF, 0xFFFF00FF, 0x0000FFFF, 0xFF00FFFF, 0x00FFFFFF, 0xFFFFFFFF},
    {0xFF0000FF, 0x00FF00FF, 0xFFFF00FF, 0x0000FFFF, 0xFF00FFFF, 0x00FFFFFF, 0xFFFFFFFF},
    {0xFF0000FF, 0x00FF00FF, 0xFFFF00FF, 0x0000FFFF, 0xFF00FFFF, 0x00FFFFFF, 0xFFFFFFFF},
    {0xFF0000FF, 0x00FF00FF, 0xFFFF00FF, 0x0000FFFF, 0xFF00FFFF, 0x00FFFFFF, 0xFFFFFFFF},
    {0xFF0000FF, 0x00FF00FF, 0xFFFF00FF, 0x0000FFFF, 0xFF00FFFF, 0x00FFFFFF, 0xFFFFFFFF},
    {0xFF0000FF, 0x00FF00FF, 0xFFFF00FF, 0x0000FFFF, 0xFF00FFFF, 0x00FFFFFF, 0xFFFFFFFF}
};

static u32 lbl_1_data_10464 = 100;
static f32 gRopeDefaultStiffness = 200.0f;
static f32 gRopeDefaultDamping = 100.0f;
static f32 gRopeDefaultRestLength = 20.0f;
static u32 gRopeDefaultSubsteps = 10;
static f32 gRopeDefaultMass = 1.0f;
static f32 gRopeDefaultDrag = 1.0f;
static Vec gRopeCamUp = {0.0f, -1.0f, 0.0f};
static Vec gRopeCamEye = {0.0f, 0.0f, -5.0f};
static Vec gRopeCamTarget = {0.0f, 0.0f, 0.0f};
static f32 gRopeVectorScale = 50.0f;
static void (*gTestMenuEntries[4])(void) = {testMenu_initBodySim, waveTest_init, chainTest_init, texTest_init};
static f32 lbl_1_data_104B8 = 0.3f;
static f32 gWaveCellSize = 0.031496063f;
static f32 gWaveSpeed = 1.0f;
static f32 gWaveDamping = 0.98f;
static f32 lbl_1_data_104C8 = 0.05f;
static u32 lbl_1_data_104CC = 0x400;
static f32 gChainLinkScale[3] = {0.125f, 0.125f, 0.125f};
static u32 gChainLineColors[6] = {0xFF8080FF, 0x80FF80FF, 0x8080FFFF, 0xFFFF80FF, 0xFF80FFFF, 0x80FFFFFF};
static u32 chainModelFileDescriptorDebug[4] = {ASSET_PROP_CHAIN};
static char lbl_1_data_10504[2] = ">";
static void (*gTexTestInputFuncs[2])(DrawingSceneStruct *) = {(void (*)(DrawingSceneStruct *))texTest_editTiles, (void (*)(DrawingSceneStruct *))texTest_editFullScreen};
static void (*gTexTestDrawFuncs[2])(DrawingSceneStruct *) = {(void (*)(DrawingSceneStruct *))texTest_drawTiles, (void (*)(DrawingSceneStruct *))texTest_drawFullScreen};
static u32 TexTestStadiumFiles_debug[NUM_STADIUMS * 3][4] = {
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
    {ASSET_STADIUM_TOY_FIELD}
};
static s16 (*gBodySimEditFuncs[1])(s16) = {(s16 (*)(s16))bodySim_editForce};
static void (*gBodySimDrawFuncs[1])(s16) = {(void (*)(s16))bodySim_drawForceParams};
static s32 gBodySimParamCounts[1] = {4};
static u32 TileAnimStadiumFiles_debug[NUM_STADIUMS * 3][4] = {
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
    {ASSET_STADIUM_TOY_FIELD}
};
static u8 gTileAnimMap[0x20] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
    0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A
};
typedef struct {
    u32 _00;
    void (*func)(void *);
    u32 _08;
    void *_0C;
    void *_10;
    u16 _14;
    u16 _16;
    u8 _18;
} DrawListNode; // size: 0x1C

static DrawListNode gTileAnimDraw[2] = {
    {0, tileAnim_draw},
    {0, tileAnim_draw}
};

typedef struct ChainNode {
    /* 0x00 */ f32 _00;
    /* 0x04 */ u8 _04[0x8];
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec prevPos;
    /* 0x24 */ u8 _24[0x18];
    /* 0x3C */ u32 _3C;
} ChainNode; // size: 0x40
static Mtx44 gTestProjMtx;
static u8 gRopeParams[0x17A8];
static ChainNode gRopeNodes[100];
static Mtx gRopeViewMtx;
static u8 gTestCamera[0x58];
typedef struct {
    f32 x;
    f32 z;
    f32 y;
} GridPoint; // size: 0xC

#define GRID_COLS 112
#define GRID_ROWS 160

static GridPoint gWaveGrid[GRID_ROWS][GRID_COLS];
static f32 gWaveHeights[0x2000];
static f32 gWaveCosTable[0x80];

static ChainNode gChainNodes[20];
static u8 gChainRope[0x28];
static f32 lbl_1_bss_6FB4;
static Vec gChainEndPos;
static void *gChainLight;
static GXTexObj gTexTestTexObjs[8];
static GXTlutObj gTexTestTlutObjs[8];
static u32 gTexTestTextures[8];
static u8 gBodySimCamera[0xDC];
static u8 gBodySimRod[0x154];
static f32 gBodySimForce[4];
static void *gChainActors;
static s32 gSpriteViewTextureIndex;
static s32 gSpriteViewShowTexture;

// .text:0x00026AF8 size:0x84
void spriteView_init(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    *((u8 *)item + 0x1e) = 0;
    *((u8 *)item + 0x20) = 0;
    *((u8 *)item + 0x21) = 0;
    *((u8 *)item + 0x1f) = 0;
    *((u8 *)item + 0x22) = 0;
    while (gSpriteViewFiles.files[*((u8 *)item + 0x1f)][0] != 0) {
        *((u8 *)item + 0x1f) += 1;
    }
    fn_80035A00();
    currentDrawingItem->func = spriteView_selectFile;
}

// .text:0x00026A34 size:0xC4
void ropeTest_setupDraw(void) {
    GXSetProjection(gTestProjMtx, GX_PERSPECTIVE);
    GXClearVtxDesc();
    GXSetCullMode(GX_CULL_NONE);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
}

// .text:0x00026928 size:0x10C
void spriteView_selectFile(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    u16 val = *(u16 *)((u8 *)&g_PadInput + 4);

    if (val & 0x2) {
        *((u8 *)item + 0x20) += 1;
        if (*((u8 *)item + 0x20) == *((u8 *)item + 0x1f)) {
            *((u8 *)item + 0x20) = 0;
        }
    } else if (val & 0x1) {
        if (*((u8 *)item + 0x20) == 0) {
            *((u8 *)item + 0x20) = *((u8 *)item + 0x1f);
        }
        *((u8 *)item + 0x20) -= 1;
    } else if (g_PadInput[0].trg & INPUT_BUTTON_A) {
        *((u8 *)item + 0x1e) = 0;
        currentDrawingItem->func = spriteView_loadFile;
    } else if (g_PadInput[0].trg & INPUT_BUTTON_B) {
        setMemoryStackLo(*(void **)(lbl_80366158 + 0x8));
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
    } else if (g_PadInput[0].trg & INPUT_BUTTON_START) {
        item->func = ropeTest_init;
    }

    selectSpriteRenderState(4);
    fn_800B1188();
}

// .text:0x000267F4 size:0x134
void spriteView_loadFile(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    switch (*((u8 *)item + 0x1e)) {
    case 0: {
        u8 idx = *((u8 *)item + 0x20);
        u8 *entry = (u8 *)gSpriteViewFiles.files + idx * 0x10;

        if (diskReadRelated(entry, 0) != 0) {
            *((u8 *)item + 0x1e) += 1;
        }
        break;
    }
    case 1: {
        s32 idx2;

        *(void **)((u8 *)item + 0x14) = insertSceneTask(spriteView_spriteTask, 1);
        (*(DrawingSceneStruct **)((u8 *)item + 0x14))->state = 0;

        idx2 = fn_80035DD4(0);
        if (idx2 == -1) {
            OSPanic("spr.c", 0xf5, "It is a number not registered. \n");
        }

        *(u16 *)((u8 *)item + 0x18) =
            *(u32 *)(*(u8 **)((u8 *)textureContainerSlots[idx2].layout + 0x8));
        addGraphicsElementToScene(*(DrawingSceneStruct **)((u8 *)item + 0x14), (UIRecordDescriptor *)gSpriteViewDesc);

        *((u8 *)item + 0x21) = 0;
        *((u8 *)item + 0x22) = 0;
        *((u8 *)item + 0x24) = 0;
        *(u16 *)((u8 *)item + 0x1a) = 0;
        *(u16 *)((u8 *)item + 0x1c) = 0;
        currentDrawingItem->func = spriteView_update;
        break;
    }
    }
}

// .text:0x000267BC size:0x38
void spriteView_spriteTask(void) {
    if (currentDrawingItem->state != 0) {
        removeCurrentDrawingItem();
    }
}

// .text:0x00025F98 size:0x824
void spriteView_update(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s32 row;
    LayoutFrameInfo info;

    for (row = 0; row < 6; row++) {
        switch (row) {
        case 0:
            if (row == *((u8 *)item + 0x22)) {
                u16 f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_RIGHT) {
                    removeGraphicsElementFromScene(*(void **)((u8 *)item + 0x14));
                    *((u8 *)item + 0x21) += 1;
                    if (*((u8 *)item + 0x21) == *(u16 *)((u8 *)item + 0x18)) {
                        *((u8 *)item + 0x21) = 0;
                    }
                    *((u8 *)item + 0x24) = 0;
                    *(u16 *)((u8 *)gSpriteViewDesc + 2) = *((u8 *)item + 0x21);
                    addGraphicsElementToScene(*(DrawingSceneStruct **)((u8 *)item + 0x14), (UIRecordDescriptor *)gSpriteViewDesc);
                } else if (f & INPUT_BUTTON_LEFT) {
                    removeGraphicsElementFromScene(*(void **)((u8 *)item + 0x14));
                    if (*((u8 *)item + 0x21) == 0) {
                        *((u8 *)item + 0x21) = (u8)*(u16 *)((u8 *)item + 0x18);
                    }
                    *((u8 *)item + 0x21) -= 1;
                    *((u8 *)item + 0x24) = 0;
                    *(u16 *)((u8 *)gSpriteViewDesc + 2) = *((u8 *)item + 0x21);
                    addGraphicsElementToScene(*(DrawingSceneStruct **)((u8 *)item + 0x14), (UIRecordDescriptor *)gSpriteViewDesc);
                } else {
                    if (g_PadInput[0].trg & INPUT_BUTTON_A) {
                        GFX_OBJ(item)[0x68] = 1;
                    } else if (g_PadInput[0].trg & INPUT_BUTTON_B) {
                        GFX_OBJ(item)[0x68] = 0;
                    } else if (g_PadInput[0].trg & INPUT_BUTTON_X) {
                        *(u32 *)(GFX_OBJ(item) + 0x5c) = 0;
                    }
                }
            }
            break;
        case 1:
            if (row == *((u8 *)item + 0x22)) {
                if (g_PadInput[0].trg & INPUT_BUTTON_A) {
                    *((u8 *)item + 0x23) = !*((u8 *)item + 0x23);
                }
                if (*((u8 *)item + 0x23)) {
                    GFX_OBJ(item)[0x68] = 0;
                } else {
                    GFX_OBJ(item)[0x68] = 1;
                }
                {
                    u16 f = *(u16 *)((u8 *)&g_PadInput + 4);
                    if (f & INPUT_BUTTON_RIGHT) {
                        if (*((u8 *)item + 0x23)) {
                            GFX_OBJ(item)[0x68] = 1;
                        }
                    } else if (f & INPUT_BUTTON_LEFT) {
                        if (*((u8 *)item + 0x23)) {
                            GFX_OBJ(item)[0x68] = 4;
                        }
                    }
                }
            }
            break;
        case 2: {
            if (row == *((u8 *)item + 0x22)) {
                u16 f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_RIGHT) {
                    *((u8 *)item + 0x24) += 1;
                } else if (f & INPUT_BUTTON_LEFT) {
                    *((u8 *)item + 0x24) -= 1;
                }
            }
            fn_8000CEF0(textureContainerSlots[GFX_OBJ(item)[0x66]].layout, *((u8 *)item + 0x21), 0,
                *((u8 *)item + 0x24), &info);
            break;
        }
        case 3: {
            if (row == *((u8 *)item + 0x22)) {
                u16 f = *(u16 *)((u8 *)&g_PadInput + 4);
                u8 *p;

                if (f & INPUT_BUTTON_RIGHT) {
                    info.textureIndex += 1;
                } else if (f & INPUT_BUTTON_LEFT) {
                    info.textureIndex -= 1;
                }

                p = textureContainerSlots[GFX_OBJ(item)[0x66]].layout;
                p = *(u8 **)(p + 8);
                p = *(u8 **)(p + *((u8 *)item + 0x21) * 4 + 8);
                *(u16 *)(*(u8 **)(p + 0xc) + 0xa) = info.textureIndex;
            }
            break;
        }
        case 4:
            if (row == *((u8 *)item + 0x22)) {
                u16 f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_Y) {
                    *(s16 *)((u8 *)item + 0x1a) = 0;
                } else if (f & INPUT_BUTTON_X) {
                    *(s16 *)((u8 *)item + 0x1a) = 0x140;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(s16 *)((u8 *)item + 0x1a) += 8;
                } else if (f & INPUT_BUTTON_LEFT) {
                    *(s16 *)((u8 *)item + 0x1a) -= 8;
                }
                *(f32 *)((u8 *)gSpriteViewDesc + 4) = (f32)*(s16 *)((u8 *)item + 0x1a);
                *(f32 *)(GFX_OBJ(item) + 0x48) = (f32)*(s16 *)((u8 *)item + 0x1a);
            }
            break;
        case 5:
            if (row == *((u8 *)item + 0x22)) {
                u16 f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_Y) {
                    *(s16 *)((u8 *)item + 0x1c) = 0;
                } else if (f & INPUT_BUTTON_X) {
                    *(s16 *)((u8 *)item + 0x1c) = 0xe0;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(s16 *)((u8 *)item + 0x1c) += 8;
                } else if (f & INPUT_BUTTON_LEFT) {
                    *(s16 *)((u8 *)item + 0x1c) -= 8;
                }
                *(f32 *)((u8 *)gSpriteViewDesc + 8) = (f32)*(s16 *)((u8 *)item + 0x1c);
                *(f32 *)(GFX_OBJ(item) + 0x4c) = (f32)*(s16 *)((u8 *)item + 0x1c);
            }
            break;
        }
    }

    if (g_PadInput[0].trg & INPUT_BUTTON_DOWN) {
        *((u8 *)item + 0x22) += 1;
        if (*((u8 *)item + 0x22) == 6) {
            *((u8 *)item + 0x22) = 0;
        }
    } else if (g_PadInput[0].trg & INPUT_BUTTON_UP) {
        if (*((u8 *)item + 0x22) == 0) {
            *((u8 *)item + 0x22) = 6;
        }
        *((u8 *)item + 0x22) -= 1;
    }

    if (g_PadInput[0].trg & INPUT_BUTTON_START) {
        removeGraphicsElementFromScene(*(void **)((u8 *)item + 0x14));
        *(u16 *)(*(u8 **)((u8 *)item + 0x14) + 0x10) = 1;
        currentDrawingItem->func = spriteView_selectFile;
        fn_80035A00();
    }

    {
        Mtx localMtx = {
            {1.0f, 0.0f, 0.0f, 0.0f},
            {0.0f, 1.0f, 0.0f, 0.0f},
            {0.0f, 0.0f, 1.0f, 0.0f},
        };

        if (gSpriteViewShowTexture != 0) {
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 0);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumChans(0);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
        GXLoadPosMtxImm(localMtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        SetDisplayStateTexture((TextureBody *)&textureContainerSlots[GFX_OBJ(item)[0x66]].textures->records[gSpriteViewTextureIndex], 0, 0);

        GXBegin(GX_QUADS, GX_VTXFMT0, 4);

        GX_WRITE_F32((-0.5f));
        GX_WRITE_F32((-0.35f));
        GX_WRITE_F32((-2.0f));
        GX_WRITE_U16(0);
        GX_WRITE_U16(0);

        GX_WRITE_F32((-0.5f));
        GX_WRITE_F32(0.35f);
        GX_WRITE_F32((-2.0f));
        GX_WRITE_U16(0);
        GX_WRITE_U16(1);

        GX_WRITE_F32(0.5f);
        GX_WRITE_F32(0.35f);
        GX_WRITE_F32((-2.0f));
        GX_WRITE_U16(1);
        GX_WRITE_U16(1);

        GX_WRITE_F32(0.5f);
        GX_WRITE_F32((-0.35f));
        GX_WRITE_F32((-2.0f));
        GX_WRITE_U16(1);
        GX_WRITE_U16(0);
        }
    }
}

// .text:0x00025C68 size:0x330
void ropeTest_init(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    u32 colorWord = 0;
    u8 rawByte;
    f32 signedVal;
    f32 invSigned;
    f32 value24;
    DrawingSceneStruct *cur;

    GXSetCopyClear(*(GXColor *)&colorWord, 0xffffff);

    C_MTXFrustum(gTestProjMtx, (-224.0f), 224.0f, (-320.0f),
        320.0f, 1.0f, 512.0f);

    C_MTXLookAt(gRopeViewMtx, &gRopeCamEye, &gRopeCamUp,
        &gRopeCamTarget);

    *(s16 *)((u8 *)item + 0x18) = (s16)(s32)(gRopeDefaultStiffness * 64.0f);
    *(s16 *)((u8 *)item + 0x1c) = (s16)(s32)(gRopeDefaultDamping * 64.0f);
    *(s16 *)((u8 *)item + 0x1a) = (s16)(s32)gRopeDefaultRestLength;
    *(s16 *)((u8 *)item + 0x1e) = 0x20;
    *((u8 *)item + 0x2a) = (u8)(s32)gRopeDefaultSubsteps;
    *(s16 *)((u8 *)item + 0x22) = 0xa;
    *((u8 *)item + 0x2b) = 0x14;
    *(s16 *)((u8 *)item + 0x20) = (s16)(s32)(gRopeDefaultDrag * 64.0f);
    *(s16 *)((u8 *)item + 0x24) = (s16)(s32)(gRopeDefaultMass * 64.0f);
    item->unk_14 = 0.5f;
    *(s16 *)((u8 *)item + 0x26) = 0x64;
    *(s16 *)((u8 *)item + 0x28) = 0xa;

    cur = currentDrawingItem;
    ropeSetDefaults(gRopeParams);

    *(f32 *)(gRopeParams + 0x0) = (f32)*(u16 *)((u8 *)cur + 0x1a);
    *(f32 *)(gRopeParams + 0x4) = *(f32 *)((u8 *)cur + 0x14);
    *(f32 *)(gRopeParams + 0x8) = (f32)*(u16 *)((u8 *)cur + 0x18) / 64.0f;
    *(f32 *)(gRopeParams + 0xc) = (f32)*(u16 *)((u8 *)cur + 0x1c) / 64.0f;
    *(f32 *)(gRopeParams + 0x10) = (f32)*(u16 *)((u8 *)cur + 0x1e) / 64.0f;
    *(f32 *)(gRopeParams + 0x14) = (f32)*(u16 *)((u8 *)cur + 0x20) / 10000.0f;

    rawByte = *((u8 *)cur + 0x2a);
    *(u32 *)(gRopeParams + 0x20) = rawByte;
    signedVal = (f32)(s32)rawByte;
    invSigned = 1.0f / signedVal;
    *(f32 *)(gRopeParams + 0x18) = invSigned;
    *(f32 *)(gRopeParams + 0x1c) = invSigned * invSigned;
    *(f32 *)(gRopeParams + 0x24) = 1.0f / (2.0f * invSigned);

    if (g_PadInput[0].hold & INPUT_TRIGGER_L) {
        *(u32 *)(gRopeParams + 0x20) = 1;
    }

    value24 = (f32)*(u16 *)((u8 *)cur + 0x24) / 64.0f;
    ropeInit(*((u8 *)cur + 0x2b), gRopeParams, gRopeNodes, 10.0f,
        value24);

    currentDrawingItem->func = ropeTest_update;
    *((u8 *)item + 0x2c) = 0;
}


static inline void updateChainParams(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    u8 rawByte;
    f32 signedVal;
    f32 invSigned;
    f32 value24;

    ropeSetDefaults(gRopeParams);

    *(f32 *)(gRopeParams + 0x0) = (f32)*(u16 *)((u8 *)item + 0x1a);
    *(f32 *)(gRopeParams + 0x4) = *(f32 *)((u8 *)item + 0x14);
    *(f32 *)(gRopeParams + 0x8) = (f32)*(u16 *)((u8 *)item + 0x18) / 64.0f;
    *(f32 *)(gRopeParams + 0xc) = (f32)*(u16 *)((u8 *)item + 0x1c) / 64.0f;
    *(f32 *)(gRopeParams + 0x10) = (f32)*(u16 *)((u8 *)item + 0x1e) / 64.0f;
    *(f32 *)(gRopeParams + 0x14) = (f32)*(u16 *)((u8 *)item + 0x20) / 10000.0f;

    rawByte = *((u8 *)item + 0x2a);
    *(u32 *)(gRopeParams + 0x20) = rawByte;
    signedVal = (f32)(s32)rawByte;
    invSigned = 1.0f / signedVal;
    *(f32 *)(gRopeParams + 0x18) = invSigned;
    *(f32 *)(gRopeParams + 0x1c) = invSigned * invSigned;
    *(f32 *)(gRopeParams + 0x24) = 1.0f / (2.0f * invSigned);

    if (g_PadInput[0].hold & INPUT_TRIGGER_L) {
        *(u32 *)(gRopeParams + 0x20) = 1;
    }

    value24 = (f32)*(u16 *)((u8 *)item + 0x24) / 64.0f;
    ropeInit(*((u8 *)item + 0x2b), gRopeParams, gRopeNodes, 10.0f, value24);
}

static inline void drawMarkers(s32 count) {
    u8 width;
    GXTexOffset offset;
    s32 i;

    GXGetLineWidth(&width, &offset);
    GXSetLineWidth(0x18, offset);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, (u16)count);

    i = count;
    while (i-- != 0) {
        u8 *p = (u8 *)gRopeNodes + i * 0x40;

        GX_WRITE_F32(*(f32 *)(p + 0xc));
        GX_WRITE_F32(*(f32 *)(p + 0x10));
        GX_WRITE_F32(*(f32 *)(p + 0x14));
        GX_WRITE_U32(((u32 *)gRopeNodeColors)[i]);
    }

    GXSetLineWidth(width, offset);
    GXBegin(GX_LINES, GX_VTXFMT0, (u16)(count * 4));

    i = count;
    while (i-- != 0) {
        u8 *p = (u8 *)gRopeNodes + i * 0x40;
        u32 *color = &((u32 *)gRopeNodeColors)[i];

        GX_WRITE_F32(*(f32 *)(p + 0xc));
        GX_WRITE_F32(*(f32 *)(p + 0x10));
        GX_WRITE_F32(*(f32 *)(p + 0x14));
        GX_WRITE_U32(*color);

        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x30) + *(f32 *)(p + 0xc));
        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x34) + *(f32 *)(p + 0x10));
        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x38) + *(f32 *)(p + 0x14));
        GX_WRITE_U32(*color);

        GX_WRITE_F32(*(f32 *)(p + 0xc));
        GX_WRITE_F32(*(f32 *)(p + 0x10));
        GX_WRITE_F32(*(f32 *)(p + 0x14));
        GX_WRITE_U32(*color ^ 0xffffff00);

        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x24) + *(f32 *)(p + 0xc));
        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x28) + *(f32 *)(p + 0x10));
        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x2c) + *(f32 *)(p + 0x14));
        GX_WRITE_U32(*color ^ 0xffffff00);
    }
}

// .text:0x00025064 size:0xC04
void ropeTest_update(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s32 row;
    s32 step1;
    s32 step2;

    if (g_PadInput[0].hold & INPUT_TRIGGER_R) {
        step1 = 4;
        step2 = 1;
    } else {
        step1 = 0x40;
        step2 = 0xa;
    }

    for (row = 0; row < 11; row++) {
        u16 f;

        switch (row) {
        case 0:
            if (row == *((u8 *)item + 0x2c)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *((u8 *)item + 0x2b) -= 1;
                    updateChainParams();
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *((u8 *)item + 0x2b) += 1;
                    updateChainParams();
                }
            }
            break;
        case 1:
            if (row == *((u8 *)item + 0x2c)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *((u8 *)item + 0x2a) -= 1;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *((u8 *)item + 0x2a) += 1;
                }
                if (*((u8 *)item + 0x2a) == 0) {
                    *((u8 *)item + 0x2a) = 1;
                }
            }
            break;
        case 2:
            if (row == *((u8 *)item + 0x2c)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(u16 *)((u8 *)item + 0x18) -= step1;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(u16 *)((u8 *)item + 0x18) += step1;
                }
            }
            break;
        case 3:
            if (row == *((u8 *)item + 0x2c)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(u16 *)((u8 *)item + 0x1c) -= step1;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(u16 *)((u8 *)item + 0x1c) += step1;
                }
            }
            break;
        case 4:
            if (row == *((u8 *)item + 0x2c)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(u16 *)((u8 *)item + 0x1a) -= step2;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(u16 *)((u8 *)item + 0x1a) += step2;
                }
            }
            break;
        case 5:
            if (row == *((u8 *)item + 0x2c)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(u16 *)((u8 *)item + 0x24) -= step1;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(u16 *)((u8 *)item + 0x24) += step1;
                }
            }
            break;
        case 6:
            if (row == *((u8 *)item + 0x2c)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(u16 *)((u8 *)item + 0x22) -= 1;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(u16 *)((u8 *)item + 0x22) += 1;
                }
            }
            break;
        case 7:
            if (row == *((u8 *)item + 0x2c)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(u16 *)((u8 *)item + 0x20) -= step2;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(u16 *)((u8 *)item + 0x20) += step2;
                }
            }
            break;
        case 8:
            if (row == *((u8 *)item + 0x2c)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(u16 *)((u8 *)item + 0x26) -= step2;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(u16 *)((u8 *)item + 0x26) += step2;
                }
            }
            break;
        case 9:
            if (row == *((u8 *)item + 0x2c)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(u16 *)((u8 *)item + 0x1e) -= step1;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(u16 *)((u8 *)item + 0x1e) += step1;
                }
            }
            break;
        case 10:
            if (row == *((u8 *)item + 0x2c)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(u16 *)((u8 *)item + 0x28) -= step2;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(u16 *)((u8 *)item + 0x28) += step2;
                }
            }
            break;
        }
    }

    {
        u16 f2 = *(u16 *)((u8 *)&g_PadInput + 4);

        if (f2 & 8) {
            if (*((u8 *)item + 0x2c) == 0) {
                *((u8 *)item + 0x2c) = 0xb;
            }
            *((u8 *)item + 0x2c) -= 1;
        } else if (f2 & 4) {
            *((u8 *)item + 0x2c) += 1;
            if (*((u8 *)item + 0x2c) == 0xb) {
                *((u8 *)item + 0x2c) = 0;
            }
        } else if (g_PadInput[0].trg & INPUT_BUTTON_A) {
            updateChainParams();
        } else if (g_PadInput[0].trg & INPUT_BUTTON_B) {
            u32 clearColor = 0x11775500;

            GXSetCopyClear(*(GXColor *)&clearColor, 0xFFFFFF);

            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
        }
    }

    ropeTest_step();

    GXSetProjection(gTestProjMtx, GX_PERSPECTIVE);
    GXClearVtxDesc();
    GXSetCullMode(GX_CULL_NONE);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXLoadPosMtxImm(gRopeViewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    debugDrawGrid(0xb, 0xb, 50.0f);

    drawMarkers(*((u8 *)item + 0x2b));
}

// .text:0x00024C4C size:0x418
void ropeTest_calcForces(u8 *arg0, s32 count, Vec *force, f32 stiffness, f32 damping, f32 restLength, f32 drag) {
    DrawingSceneStruct *item = currentDrawingItem;
    f32 windDrag = (-1.0f) * drag;
    f32 once = 1.0f;
    f32 zero = 0.0f;
    u8 *p;
    u8 *pNext;
    s32 i;
    s32 j;
    Vec local20;
    Vec local14;
    Vec local8;

    i = count;
    while (i-- != 0) {
        p = arg0 + i * 0x3c;

        if (*(u32 *)(p + 0x38) != 0) {
            *(f32 *)(p + 0x34) = 0.0f;
            *(f32 *)(p + 0x30) = 0.0f;
            *(f32 *)(p + 0x2c) = 0.0f;
        } else {
            *(f32 *)(p + 0x34) = 0.0f;
            *(f32 *)(p + 0x2c) = 0.0f;
            *(f32 *)(p + 0x30) = (-9.80665f) * *(f32 *)(p + 0x0);
        }

        {
            f32 mag = PSVECMag((Vec *)(p + 0x20));

            if (mag != zero) {
                PSVECScale((Vec *)(p + 0x20), windDrag, &local20);
                PSVECNormalize(&local20, &local20);
                PSVECScale(&local20, ((f32)*(u16 *)((u8 *)item + 0x20) / 10000.0f) * (mag * mag), &local20);
                PSVECAdd((Vec *)(p + 0x2c), &local20, (Vec *)(p + 0x2c));
            }
        }

        if (once != zero) {
            PSVECAdd((Vec *)(p + 0x2c), force, (Vec *)(p + 0x2c));
            once = 0.0f;
        }
    }

    j = count;
    while (--j != 0) {
        f32 mag20;
        f32 dampForce;
        f32 springForce;

        p = arg0 + j * 0x3c;
        pNext = arg0 + (j - 1) * 0x3c;

        PSVECSubtract((Vec *)(p + 0x8), (Vec *)(pNext + 0x8), &local20);
        PSVECSubtract((Vec *)(p + 0x20), (Vec *)(pNext + 0x20), &local14);
        PSVECScale(&local14, drag, &local14);
        mag20 = PSVECMag(&local20);
        dampForce = damping * (PSVECDotProduct(&local14, &local20) / mag20);
        PSVECNormalize(&local20, &local8);
        springForce = stiffness * (mag20 - restLength);
        PSVECScale(&local8, -(springForce + dampForce), &local8);

        if (*(u32 *)(p + 0x38) == 0) {
            PSVECAdd((Vec *)(p + 0x2c), &local8, (Vec *)(p + 0x2c));
        }

        PSVECScale(&local8, (-1.0f), &local8);

        if (*(u32 *)(pNext + 0x38) == 0) {
            PSVECAdd((Vec *)(pNext + 0x2c), &local8, (Vec *)(pNext + 0x2c));
        }
    }

    i = count;
    while (i-- != 0) {
        p = arg0 + i * 0x3c;

        if (*(u32 *)(p + 0x38) == 0 && *(f32 *)(p + 0xc) <= (f32)*(u16 *)((u8 *)item + 0x28) / 1000.0f) {
            f32 mag = PSVECMag((Vec *)(p + 0x20));

            if (mag != 0.0f) {
                f32 friction = (f32)*(u16 *)((u8 *)item + 0x1e) / 64.0f * *(f32 *)(p + 0x30);
                f32 mag2;

                if (friction < 0.0f) {
                    friction = -friction;
                }

                memcpy(&local20, p + 0x2c, sizeof(Vec));
                local20.y = 0.0f;

                mag2 = PSVECMag(&local20);
                if (mag2) {
                    PSVECNormalize(&local20, &local20);
                    if (friction > mag2) {
                        PSVECScale(&local20, -mag2, &local20);
                    } else {
                        PSVECScale(&local20, -friction, &local20);
                    }
                    PSVECAdd(&local20, (Vec *)(p + 0x2c), (Vec *)(p + 0x2c));
                }
            }
        }
    }
}


// .text:0x00024A8C size:0x1C0
void ropeTest_applyParams(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    u8 rawByte;
    f32 signedVal;
    f32 invSigned;
    f32 value24;

    ropeSetDefaults(gRopeParams);

    *(f32 *)(gRopeParams + 0x0) = (f32)*(u16 *)((u8 *)item + 0x1a);
    *(f32 *)(gRopeParams + 0x4) = *(f32 *)((u8 *)item + 0x14);
    *(f32 *)(gRopeParams + 0x8) = (f32)*(u16 *)((u8 *)item + 0x18) / 64.0f;
    *(f32 *)(gRopeParams + 0xc) = (f32)*(u16 *)((u8 *)item + 0x1c) / 64.0f;
    *(f32 *)(gRopeParams + 0x10) = (f32)*(u16 *)((u8 *)item + 0x1e) / 64.0f;
    *(f32 *)(gRopeParams + 0x14) = (f32)*(u16 *)((u8 *)item + 0x20) / 10000.0f;

    rawByte = *((u8 *)item + 0x2a);
    *(u32 *)(gRopeParams + 0x20) = rawByte;
    signedVal = (f32)(s32)rawByte;
    invSigned = 1.0f / signedVal;
    *(f32 *)(gRopeParams + 0x18) = invSigned;
    *(f32 *)(gRopeParams + 0x1c) = invSigned * invSigned;
    *(f32 *)(gRopeParams + 0x24) = 1.0f / (2.0f * invSigned);

    if (g_PadInput[0].hold & INPUT_TRIGGER_L) {
        *(u32 *)(gRopeParams + 0x20) = 1;
    }

    value24 = (f32)*(u16 *)((u8 *)item + 0x24);
    value24 /= 64.0f;
    ropeInit(*((u8 *)item + 0x2b), gRopeParams, gRopeNodes, 10.0f, value24);
}


// .text:0x000248BC size:0x1D0
void ropeTest_draw(s32 count) {
    u8 width;
    GXTexOffset offset;
    s32 i;

    GXGetLineWidth(&width, &offset);
    GXSetLineWidth(0x18, offset);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, (u16)count);

    i = count;
    while (i-- != 0) {
        u8 *p = (u8 *)gRopeNodes + i * 0x40;

        GX_WRITE_F32(*(f32 *)(p + 0xc));
        GX_WRITE_F32(*(f32 *)(p + 0x10));
        GX_WRITE_F32(*(f32 *)(p + 0x14));
        GX_WRITE_U32(((u32 *)gRopeNodeColors)[i]);
    }

    GXSetLineWidth(width, offset);
    GXBegin(GX_LINES, GX_VTXFMT0, (u16)(count * 4));

    i = count;
    while (i-- != 0) {
        u8 *p = (u8 *)gRopeNodes + i * 0x40;
        u32 *color = &((u32 *)gRopeNodeColors)[i];

        GX_WRITE_F32(*(f32 *)(p + 0xc));
        GX_WRITE_F32(*(f32 *)(p + 0x10));
        GX_WRITE_F32(*(f32 *)(p + 0x14));
        GX_WRITE_U32(*color);

        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x30) + *(f32 *)(p + 0xc));
        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x34) + *(f32 *)(p + 0x10));
        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x38) + *(f32 *)(p + 0x14));
        GX_WRITE_U32(*color);

        GX_WRITE_F32(*(f32 *)(p + 0xc));
        GX_WRITE_F32(*(f32 *)(p + 0x10));
        GX_WRITE_F32(*(f32 *)(p + 0x14));
        GX_WRITE_U32(*color ^ 0xffffff00);

        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x24) + *(f32 *)(p + 0xc));
        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x28) + *(f32 *)(p + 0x10));
        GX_WRITE_F32(gRopeVectorScale * *(f32 *)(p + 0x2c) + *(f32 *)(p + 0x14));
        GX_WRITE_U32(*color ^ 0xffffff00);
    }
}

// .text:0x000247A0 size:0x11C
void ropeTest_step(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    f32 buf[3];

    buf[0] = (f32)*(u16 *)((u8 *)item + 0x22) *
             ((f32)*((s8 *)&g_PadInput + 0x10) * gRopeNodes[*((u8 *)item + 0x2b) - 1]._00);
    buf[1] = (f32)*(u16 *)((u8 *)item + 0x22) *
             ((f32)*((s8 *)&g_PadInput + 0x13) * gRopeNodes[*((u8 *)item + 0x2b) - 1]._00);
    buf[2] = (f32)*(u16 *)((u8 *)item + 0x22) *
             ((f32)*((s8 *)&g_PadInput + 0x11) * gRopeNodes[*((u8 *)item + 0x2b) - 1]._00);

    ropeStep(gRopeParams, gRopeNodes, *((u8 *)item + 0x2b), buf);
}

// .text:0x00024778 size:0x28
void testMenu_init(void) {
    *((u8 *)currentDrawingItem + 0x14) = 0;
    currentDrawingItem->func = testMenu_select;
}

// .text:0x000246AC size:0xCC
void testMenu_select(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    u16 val = *(u16 *)((u8 *)&g_PadInput + 4);

    if (val & 0x8) {
        if (*((u8 *)item + 0x14) == 0) {
            *((u8 *)item + 0x14) = 4;
        }
        *((u8 *)item + 0x14) -= 1;
    } else if (val & 0x4) {
        *((u8 *)item + 0x14) += 1;
        if (*((u8 *)item + 0x14) == 4) {
            *((u8 *)item + 0x14) = 0;
        }
    } else if (g_PadInput[0].trg & INPUT_BUTTON_A) {
        item->func = gTestMenuEntries[*((u8 *)item + 0x14)];
    } else if (g_PadInput[0].trg & INPUT_BUTTON_B) {
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
    }
}

// .text:0x00024410 size:0x29C
void waveTest_init(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s32 j;

    testScenes_initCamera(gTestProjMtx, (f32 *)(gTestCamera + 0x48), (f32 *)(gTestCamera + 0x3c));

    *(u16 *)(gTestCamera + 0x30) = 0;
    *(f32 *)(gTestCamera + 0x38) = 0.0f;
    *(u16 *)(gTestCamera + 0x32) = 0;

    *((u8 *)item + 0x27) = 0x40;
    *((u8 *)item + 0x29) = 0x40;
    *((u8 *)item + 0x28) = 0x40;
    *((u8 *)item + 0x2a) = 0;
    item->unk_14 = 500.0f;
    *(f32 *)((u8 *)item + 0x18) = 32.0f;
    *(u16 *)((u8 *)item + 0x24) = 0;
    *(f32 *)((u8 *)item + 0x1c) = 0.15f;
    *(f32 *)((u8 *)item + 0x20) = 0.08f;
    *((u8 *)item + 0x2b) = 1;

    {
        f32 c1 = 3.1415925f;
        f32 c2 = 2.0f;
        f32 c3 = 0.0078125f;

        for (j = 0; j < 0x80; j++) {
            f32 angle = c1 * (c2 * ((f32)j * c3));

            gWaveCosTable[j] = (f32)cos((f64)angle);
        }
    }

    *((u8 *)item + 0x2c) = 0;
    memset(gWaveHeights, 0, 0x8000);

    {
        s32 i;
        s32 idx;

        for (i = 0; i < 0x20; i++) {
            idx = (rand() % 0x20) * 0x80;
            idx += rand() % 0x80;
            gWaveHeights[idx] = 1.0f;
        }
    }

    currentDrawingItem->func = waveTest_update;
}

// .text:0x00023B54 size:0x8BC
typedef struct DbgWaveScene {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ f32 farZ;
    /* 0x18 */ f32 nearZ;
    /* 0x1C */ f32 splashHeight;
    /* 0x20 */ f32 _20;
    /* 0x24 */ u16 frame;
    /* 0x26 */ u8 cursor;
    /* 0x27 */ u8 cols;
    /* 0x28 */ u8 rows;
    /* 0x29 */ u8 visibleCols;
    /* 0x2A */ E(u8, BOOL) paused;
    /* 0x2B */ E(u8, BOOL) waveOn;
    /* 0x2C */ u8 pingPong;
} DbgWaveScene;

static inline f32 gridFrac(f32 x) {
    s32 n;

    if (x < 0.0f) {
        n = (s32)-x;
    } else {
        n = (s32)x;
    }
    n = n / 2 * 2;
    if (x < 0.0f) {
        x = x + (f32)(n + 2);
    } else {
        x = x - (f32)n;
    }
    return x;
}

void waveTest_update(void) {
    u16 flags;
    s32 row;
    s32 gr;
    s32 gc;
    f32 maxZ;
    f32 minZ;
    DbgWaveScene *item = (DbgWaveScene *)currentDrawingItem;

    for (row = 0; row < 8; row++) {
        switch (row) {
        case 0:
            if (row == item->cursor) {
                flags = *(u16 *)((u8 *)&g_PadInput + 4);
                if (flags & INPUT_BUTTON_LEFT) {
                    if (item->cols == 2) {
                        item->cols = 0x70;
                    }
                    item->cols -= 1;
                } else if (flags & INPUT_BUTTON_RIGHT) {
                    if (item->cols == 0x70) {
                        item->cols = 2;
                    }
                    item->cols += 1;
                }
            }
            break;
        case 1:
            if (row == item->cursor) {
                flags = *(u16 *)((u8 *)&g_PadInput + 4);
                if (flags & INPUT_BUTTON_LEFT) {
                    if (item->rows == 2) {
                        item->rows = 0xa0;
                    }
                    item->rows -= 1;
                } else if (flags & INPUT_BUTTON_RIGHT) {
                    if (item->rows == 0xa0) {
                        item->rows = 2;
                    }
                    item->rows += 1;
                }
            }
            break;
        case 2:
            if (row == item->cursor) {
                flags = *(u16 *)((u8 *)&g_PadInput + 4);
                if (flags & (INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) {
                    item->paused = !item->paused;
                }
            }
            break;
        case 3:
            if (row == item->cursor) {
                flags = *(u16 *)((u8 *)&g_PadInput + 4);
                if (flags & INPUT_BUTTON_LEFT) {
                    if (item->farZ > 1.0f) {
                        item->farZ -= 1.0f;
                    }
                } else if (flags & INPUT_BUTTON_RIGHT) {
                    if (item->farZ < 512.0f) {
                        item->farZ += 1.0f;
                    }
                }
            }
            break;
        case 4:
            if (row == item->cursor) {
                flags = *(u16 *)((u8 *)&g_PadInput + 4);
                if (flags & INPUT_BUTTON_LEFT) {
                    if (item->nearZ > 1.0f) {
                        item->nearZ -= 1.0f;
                    }
                } else if (flags & INPUT_BUTTON_RIGHT) {
                    if (item->nearZ < 512.0f) {
                        item->nearZ += 1.0f;
                    }
                }
            }
            break;
        case 5:
            if (row == item->cursor) {
                flags = *(u16 *)((u8 *)&g_PadInput + 4);
                if (flags & (INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) {
                    item->waveOn = !item->waveOn;
                }
            }
            break;
        case 6:
            if (row == item->cursor) {
                flags = *(u16 *)((u8 *)&g_PadInput + 4);
                if (flags & INPUT_BUTTON_LEFT) {
                    if (item->splashHeight > 0.0f) {
                        item->splashHeight -= 0.001f;
                    }
                } else if (flags & INPUT_BUTTON_RIGHT) {
                    if (item->splashHeight < 1.0f) {
                        item->splashHeight += 0.001f;
                    }
                }
            }
            break;
        case 7:
            if (row == item->cursor) {
                flags = *(u16 *)((u8 *)&g_PadInput + 4);
                if (flags & INPUT_BUTTON_LEFT) {
                    if (item->_20 > 0.0f) {
                        item->_20 -= 0.001f;
                    }
                } else if (flags & INPUT_BUTTON_RIGHT) {
                    if (item->_20 < 1.0f) {
                        item->_20 += 0.001f;
                    }
                }
            }
            break;
        }
    }

    flags = *(u16 *)((u8 *)&g_PadInput + 4);

    if (flags & INPUT_BUTTON_UP) {
        if (item->cursor == 0) {
            item->cursor = 8;
        }
        item->cursor -= 1;
    } else if (flags & INPUT_BUTTON_DOWN) {
        item->cursor += 1;
        if (item->cursor == 8) {
            item->cursor = 0;
        }
    } else if (g_PadInput[0].trg & INPUT_BUTTON_B) {
        currentDrawingItem->func = testMenu_init;
    } else if (flags & INPUT_BUTTON_A) {
        s32 idx;
        s32 i;

        for (i = 0; i < 0x10; i++) {
            idx = (rand() % 0x20) * 0x80;
            idx += rand() % 0x80;
            gWaveHeights[idx] += item->splashHeight;
        }
    }

    charView_freeCamera(gTestCamera);

    if (item->paused == FALSE) {
        item->visibleCols = waveTest_buildVisibleGrid(gTestProjMtx, *(Mtx *)gTestCamera,
            item->cols, item->rows, item->nearZ, item->farZ);

        if (item->waveOn != FALSE) {
            u8 pingFlag = item->pingPong;

            item->pingPong += 1;
            waveTest_stepHeights(0x20, 0x80, gWaveHeights + (1 - (pingFlag & 1)) * 0x1000,
                       gWaveHeights + (pingFlag & 1) * 0x1000, gWaveHeights + (1 - (pingFlag & 1)) * 0x1000);

            maxZ = (-100.0f);
            minZ = 100.0f;

            for (gr = 0; gr < item->rows; gr++) {
                for (gc = 0; gc < item->visibleCols; gc++) {
                    GridPoint *p = &gWaveGrid[gr][gc];
                    f32 x = p->x;
                    f32 z = p->z;
                    u8 ping = item->pingPong;
                    f32 u = 64.0f * gridFrac(x);
                    f32 v = gridFrac(z);
                    s32 idx = (s32)u;

                    idx += (s32)(16.0f * v) * 0x80;
                    p->y = ((f32 (*)[0x1000])gWaveHeights)[ping & 1][idx];

                    if (p->y < minZ) {
                        minZ = p->y;
                    } else if (p->y > maxZ) {
                        maxZ = p->y;
                    }
                }
            }
        } else {
            minZ = 0.0f;
            maxZ = minZ;

            for (gr = 0; gr < item->rows; gr++) {
                for (gc = 0; gc < item->visibleCols; gc++) {
                    gWaveGrid[gr][gc].y = minZ;
                }
            }
        }
    }

    waveTest_draw(maxZ, minZ, 10, 10, item->visibleCols, item->rows);
    item->frame += 1;
}

// .text:0x00023AD8 size:0x7C
void testScenes_initCamera(Mtx44 m, f32 *arg1, f32 *arg2) {
    f32 up = 0.0f;
    f32 z = (-10.0f);

    arg1[0] = up;
    arg1[1] = up;
    arg1[2] = z;
    arg2[0] = up;
    arg2[1] = up;
    arg2[2] = up;

    C_MTXFrustum(m, (-0.175f), 0.175f, 0.25f, (-0.25f),
        1.0f, 512.0f);
}

// .text:0x00023804 size:0x2D4
void waveTest_draw(f32 argF0, f32 argF1, s32 arg0, s32 arg1, s32 cols, s32 rows) {
    s32 rowCount;

    GXSetProjection(gTestProjMtx, GX_PERSPECTIVE);
    GXClearVtxDesc();
    GXSetCullMode(GX_CULL_NONE);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXLoadPosMtxImm((f32 (*)[4])gTestCamera, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    rowCount = rows;
    while (--cols != 0) {
        rows = rowCount;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, rowCount * 2);

        while (rows-- != 0) {
            GridPoint *p = &gWaveGrid[0][cols] + rows * GRID_COLS;

            GX_WRITE_F32(p[0].x);
            GX_WRITE_F32(p[0].y);
            GX_WRITE_F32(p[0].z);
            if (cols & 1) {
                GX_WRITE_U32(0xffffffff);
            } else {
                GX_WRITE_U32(0xffff);
            }

            GX_WRITE_F32(p[-1].x);
            GX_WRITE_F32(p[-1].y);
            GX_WRITE_F32(p[-1].z);
            if (cols & 1) {
                GX_WRITE_U32(0xffff);
            } else {
                GX_WRITE_U32(0xffffffff);
            }
        }
    }

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 8);

    GX_WRITE_F32((-25.0f));
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32((-25.0f));
    GX_WRITE_U32(0xff0000ff);

    GX_WRITE_F32((-25.0f));
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(25.0f);
    GX_WRITE_U32(0xff0000ff);

    GX_WRITE_F32((-25.0f));
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(25.0f);
    GX_WRITE_U32(0xffff);

    GX_WRITE_F32(25.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(25.0f);
    GX_WRITE_U32(0xffff);

    GX_WRITE_F32(25.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(25.0f);
    GX_WRITE_U32(0xff0000ff);

    GX_WRITE_F32(25.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32((-25.0f));
    GX_WRITE_U32(0xff0000ff);

    GX_WRITE_F32(25.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32((-25.0f));
    GX_WRITE_U32(0xffff);

    GX_WRITE_F32((-25.0f));
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32((-25.0f));
    GX_WRITE_U32(0xffff);
}

// .text:0x00023098 size:0x76C
s32 waveTest_buildVisibleGrid(Mtx44 proj, Mtx view, s32 cols, s32 rows, f32 nearZ, f32 farZ) {
    Mtx44 m;
    Mtx inv;
    Vec ray[4];
    Vec base[4];
    Vec dir;
    Vec origin;
    f32 t[4];
    f32 d;
    f32 halfW0;
    f32 halfW1;
    f32 halfH0;
    f32 halfH1;
    f32 dy;
    s32 i;
    s32 k;
    s32 last;

    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    dir.x = 0.0f;
    dir.y = -1.0f;
    dir.z = 0.0f;

    PSMTXMultVec(view, &origin, &origin);
    PSMTXMultVec(view, &dir, &dir);
    PSVECSubtract(&dir, &origin, &dir);
    PSVECNormalize(&dir, &dir);
    d = -PSVECDotProduct(&dir, &origin);

    base[0].y = 0.0f;
    ray[0].x = 0.0f;
    halfW0 = 640.0f * nearZ / 1280.0f / 2.0f;
    halfH0 = 448.0f * nearZ / 1280.0f / 2.0f;
    nearZ = -nearZ;
    base[0].x = halfW0;
    ray[0].z = 0.0f;
    halfW1 = 640.0f * farZ / 1280.0f / 2.0f;
    base[1].x = halfW1;
    base[1].y = 0.0f;
    base[1].z = -farZ;
    ray[0].y = halfH0;
    base[0].z = nearZ;
    ray[1].x = 0.0f;
    base[2].x = halfW1;
    halfH1 = 448.0f * farZ / 1280.0f / 2.0f;
    base[2].z = -farZ;
    ray[2].x = halfW0 - halfW1;
    ray[2].z = nearZ - base[2].z;
    ray[1].y = halfH1;
    base[3].x = halfW1;
    base[3].y = -halfH1;
    ray[2].y = halfH0 - halfH1;
    ray[1].z = 0.0f;
    base[2].y = halfH1;
    base[3].z = base[1].z;
    ray[3].x = halfW0 - halfW1;
    ray[3].y = -ray[2].y;
    ray[3].z = nearZ - base[3].z;

    for (i = 0; i < 4; i++) {
        t[i] = PSVECDotProduct(&dir, &ray[i]);
        if (t[i] == 0.0f) {
            ray[i].z = 0.0f;
        } else {
            t[i] = -(d + PSVECDotProduct(&dir, &base[i])) / t[i];
            PSVECScale(&ray[i], t[i], &ray[i]);
            PSVECAdd(&base[i], &ray[i], &ray[i]);
        }
        if (t[i] < 0.0f) {
            t[i] = -t[i];
        }
    }

    if (ray[2].z <= nearZ && ray[2].z >= -farZ && ray[3].z <= nearZ && ray[3].z >= -farZ) {
        memcpy(&ray[0], &ray[2], sizeof(Vec));
        memcpy(&ray[1], &ray[3], sizeof(Vec));
    } else if (!(t[0] <= 1.0f && t[1] <= 1.0f)) {
        if (t[0] <= 1.0f || t[1] <= 1.0f) {
            if (ray[2].z <= nearZ && ray[2].z >= -farZ) {
                memcpy(&ray[3], &ray[2], sizeof(Vec));
            }
            if (t[0] < 1.0f) {
                memcpy(&ray[1], &ray[3], sizeof(Vec));
            } else {
                memcpy(&ray[0], &ray[3], sizeof(Vec));
            }
        } else {
            return 0;
        }
    }

    PSMTXInverse(view, inv);

    PSMTXMultVec(inv, &ray[1], &ray[2]);
    last = rows - 1;
    gWaveGrid[last][0].x = ray[2].x;
    gWaveGrid[last][0].z = ray[2].z;
    ray[2].x = -ray[1].x;
    ray[2].y = ray[1].y;
    ray[2].z = ray[1].z;
    PSMTXMultVec(inv, &ray[2], &ray[2]);
    gWaveGrid[0][0].x = ray[2].x;
    gWaveGrid[0][0].z = ray[2].z;

    PSMTXMultVec(inv, &ray[0], &ray[2]);
    gWaveGrid[last][1].x = ray[2].x;
    gWaveGrid[last][1].z = ray[2].z;
    ray[2].x = -ray[0].x;
    ray[2].y = ray[0].y;
    ray[2].z = ray[0].z;
    PSMTXMultVec(inv, &ray[2], &ray[2]);
    gWaveGrid[0][1].x = ray[2].x;
    gWaveGrid[0][1].z = ray[2].z;

    PSMTX44Identity(m);
    memcpy(m, view, sizeof(Mtx));
    PSMTX44Concat(proj, m, m);
    C_MTX44Inverse(m, m);
    PSMTX44MultVec(proj, &ray[0], &ray[0]);
    PSMTX44MultVec(proj, &ray[1], &ray[1]);

    dy = ray[0].y - ray[1].y;
    if (dy < 0.0f) {
        dy = -dy;
    }

    cols = (f32)cols * (dy + 2.0f / (f32)cols) / 2.0f;
    if (cols < 2) {
        cols = 2;
    }

    k = cols - 1;
    gWaveGrid[0][k].x = gWaveGrid[0][1].x;
    gWaveGrid[0][k].z = gWaveGrid[0][1].z;
    gWaveGrid[last][k].x = gWaveGrid[last][1].x;
    gWaveGrid[last][k].z = gWaveGrid[last][1].z;

    PSVECSubtract(&ray[0], &ray[1], &ray[2]);

    while (--k != 0) {
        PSVECScale(&ray[2], (f32)k / (f32)(cols - 1), &ray[3]);
        PSVECAdd(&ray[1], &ray[3], &ray[3]);
        PSMTX44MultVec(m, &ray[3], &origin);
        gWaveGrid[last][k].x = origin.x;
        gWaveGrid[last][k].z = origin.z;
        ray[3].x = -ray[3].x;
        PSMTX44MultVec(m, &ray[3], &origin);
        gWaveGrid[0][k].x = origin.x;
        gWaveGrid[0][k].z = origin.z;
    }

    ray[0].y = 0.0f;
    ray[1].y = 0.0f;

    for (i = 0; i < cols; i++) {
        ray[0].x = gWaveGrid[0][i].x;
        ray[0].z = gWaveGrid[0][i].z;
        k = rows - 1;
        ray[1].x = gWaveGrid[k][i].x - gWaveGrid[0][i].x;
        ray[1].z = gWaveGrid[k][i].z - gWaveGrid[0][i].z;
        while (--k != 0) {
            PSVECScale(&ray[1], (f32)k / (f32)(rows - 1), &ray[2]);
            PSVECAdd(&ray[0], &ray[2], &ray[2]);
            gWaveGrid[k][i].x = ray[2].x;
            gWaveGrid[k][i].z = ray[2].z;
        }
    }

    return cols;
}

// .text:0x00022F4C size:0x14C
void waveTest_stepHeights(s32 n, s32 m, f32 *dst, f32 *src, f32 *other) {
    f64 wSq;
    f32 coeffNeighbor;
    f32 coeffCenter;
    s32 i;
    s32 j;

    wSq = (0.016666666666666666 * gWaveSpeed) / gWaveCellSize;
    wSq = wSq * wSq;
    coeffNeighbor = (f32)wSq;
    coeffCenter = (f32)(2.0 - 4.0 * wSq);

    for (i = 0; i < n; i++) {
        j = 0;
        while (j < m) {
            s32 t = i * m + j;
            f32 val = src[t];
            f32 prev = other[t];
            s32 right = (j + 1) % m;
            s32 left = (j + m - 1) % m;

            dst[t] = coeffCenter * val
                + coeffNeighbor * (src[right + i * m] + (src[left + i * m]
                    + (src[j + m * ((i + n - 1) % n)] + src[j + m * ((i + 1) % n)])))
                - prev;
            j++;
            dst[t] *= gWaveDamping;
        }
    }
}

// .text:0x00022DF4 size:0x158
void chainTest_setDefaults(DrawingSceneStruct *arg0) {
    *(f32 *)((u8 *)arg0 + 0x18) = 0.01f;
    *(f32 *)((u8 *)arg0 + 0x1c) = 20.0f;
    *((u8 *)arg0 + 0x25) = 0;
    *((u8 *)arg0 + 0x20) = 10;
    *((u8 *)arg0 + 0x21) = 10;
    *((u8 *)arg0 + 0x22) = 1;
    *((u8 *)arg0 + 0x23) = 0;
    *((u8 *)arg0 + 0x24) = 0;

    ropeSetDefaults((gChainRope));

    chainTest_resetRope(arg0);
}

// .text:0x00022874 size:0x580
BOOL chainTest_editParams(DrawingSceneStruct *arg0) {
    DrawingSceneStruct *item = currentDrawingItem;
    s32 step;
    s32 row;
    u8 old21;
    u16 f;

    if (g_PadInput[0].hold & INPUT_TRIGGER_R) {
        step = 100;
    } else if (*((u8 *)&g_PadInput + 0x15) >= 0x50) {
        step = 1;
    } else {
        step = 10;
    }

    for (row = 0; row < 14; row++) {
        switch (row) {
        case 0:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *((u8 *)item + 0x20) -= 1;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *((u8 *)item + 0x20) += 1;
                }
                if (*((u8 *)item + 0x20) == 0) {
                    *((u8 *)item + 0x20) += 1;
                }
            }
            break;
        case 1:
            old21 = *((u8 *)item + 0x21);
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *((u8 *)item + 0x21) = old21 - 1;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *((u8 *)item + 0x21) = old21 + 1;
                }
                if (*((u8 *)item + 0x21) < 2) {
                    *((u8 *)item + 0x21) += 1;
                }
            }
            break;
        case 2:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(f32 *)(gChainRope + 0x0) -= 0.001f * (f32)step;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(f32 *)(gChainRope + 0x0) += 0.001f * (f32)step;
                }
            }
            break;
        case 3:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(f32 *)((u8 *)item + 0x18) -= 0.01f * (f32)step;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(f32 *)((u8 *)item + 0x18) += 0.01f * (f32)step;
                }
            }
            break;
        case 4:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(f32 *)(gChainRope + 0x8) -= 0.01f * (f32)step;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(f32 *)(gChainRope + 0x8) += 0.01f * (f32)step;
                }
            }
            break;
        case 5:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(f32 *)(gChainRope + 0xc) -= 0.01f * (f32)step;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(f32 *)(gChainRope + 0xc) += 0.01f * (f32)step;
                }
            }
            break;
        case 6:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(f32 *)(gChainRope + 0x10) -= 0.01f * (f32)step;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(f32 *)(gChainRope + 0x10) += 0.01f * (f32)step;
                }
            }
            break;
        case 7:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(f32 *)(gChainRope + 0x14) -= 0.0001f * (f32)step;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(f32 *)(gChainRope + 0x14) += 0.0001f * (f32)step;
                }
            }
            break;
        case 8:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    *(f32 *)((u8 *)item + 0x1c) -= (f32)step;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    *(f32 *)((u8 *)item + 0x1c) += (f32)step;
                }
            }
            break;
        case 9:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & (INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) {
                    *((u8 *)item + 0x22) = !*((u8 *)item + 0x22);
                }
            }
            break;
        case 10:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & (INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) {
                    *((u8 *)item + 0x23) = !*((u8 *)item + 0x23);
                }
            }
            break;
        case 11:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    gChainLinkScale[0] -= 0.125;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    gChainLinkScale[0] += 0.125;
                }
            }
            break;
        case 12:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    gChainLinkScale[1] -= 0.125;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    gChainLinkScale[1] += 0.125;
                }
            }
            break;
        case 13:
            if (row == *((u8 *)item + 0x25)) {
                f = *(u16 *)((u8 *)&g_PadInput + 4);
                if (f & INPUT_BUTTON_LEFT) {
                    gChainLinkScale[2] -= 0.125;
                } else if (f & INPUT_BUTTON_RIGHT) {
                    gChainLinkScale[2] += 0.125;
                }
            }
            break;
        }
    }

    f = *(u16 *)((u8 *)&g_PadInput + 4);

    if (f & INPUT_BUTTON_UP) {
        if (*((u8 *)item + 0x25) == 0) {
            *((u8 *)item + 0x25) = 14;
        }
        *((u8 *)item + 0x25) -= 1;
    } else if (f & INPUT_BUTTON_DOWN) {
        *((u8 *)item + 0x25) += 1;
        if (*((u8 *)item + 0x25) == 14) {
            *((u8 *)item + 0x25) = 0;
        }
    }

    return old21 != *((u8 *)item + 0x21);
}

// .text:0x00022644 size:0x230
void chainTest_init(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    setMemoryStackLo(*(void **)(lbl_80366158 + 0x8));
    *((u8 *)item + 0x25) = 0;

    chainTest_setDefaults(currentDrawingItem);

    testScenes_initCamera(gTestProjMtx, (f32 *)(gTestCamera + 0x48), (f32 *)(gTestCamera + 0x3c));

    currentDrawingItem->func = chainTest_waitLoad;
}

// .text:0x000225B8 size:0x8C
void chainTest_waitLoad(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    DrawingSceneStruct *newItem;

    switch (*((u8 *)item + 0x25)) {
    case 0:
        newItem = insertSceneTask(chainTest_loadTask, 1);
        *((u8 *)newItem + 0x25) = 0;
        newItem->state = 0;
        *((u8 *)item + 0x25) += 1;
        break;
    case 1:
        if (item->state != 0) {
            item->func = chainTest_update;
        }
        break;
    }
}

static inline void updateChainLinks(void *arg0, s32 arg1, Mtx arg2) {
    u8 *rec;
    s32 j;

    j = 20;
    while (j-- != 0) {
        u8 *table1;
        Mtx m;
        Vec diff;
        Vec v;
        Quaternion q1;
        Quaternion q2;

        rec = (u8 *)gChainActors + j * 0x90 + 0x34;
        table1 = (u8 *)arg0 + j * 0x40;

        *(u8 *)(rec + 0x6c) = arg1 > j;

        if (j < arg1) {
            PSVECSubtract((Vec *)((u8 *)arg0 + (j + 1) * 0x40 + 0xc), (Vec *)(table1 + 0xc), &diff);
            PSVECScale(&diff, 0.5f, &v);
            PSVECAdd((Vec *)(table1 + 0xc), &v, &v);
            CTRLSetTranslation((Control *)(rec + 0x10), v.x, -v.y, v.z);

            if (PSVECMag(&diff)) {
                f32 angle1;

                PSVECNormalize(&diff, &diff);
                diff.y = -diff.y;

                angle1 = (f32)((3.141592502593994 * (2.5 + (f64)(j & 1))) / 6.0);

                v.x = 1.0f;
                v.y = 0.0f;
                v.z = 0.0f;

                C_QUATRotAxisRad(&q1, &v, angle1);

                {
                    f32 dot = PSVECDotProduct(&diff, &v);
                    f32 angle2 = (f32)acos(dot);
                    f32 mag2;

                    PSVECCrossProduct(&v, &diff, &v);
                    mag2 = PSVECMag(&v);

                    if (mag2) {
                        C_QUATRotAxisRad(&q2, &v, angle2);
                        PSQUATMultiply(&q2, &q1, &q1);
                    }
                }

                CTRLSetQuat((Control *)(rec + 0x10), q1.x, q1.y, q1.z, q1.w);
            }

            CTRLSetScale((Control *)(rec + 0x10), gChainLinkScale[0], gChainLinkScale[1], gChainLinkScale[2]);
            fn_800BDA24(rec);
        }

        PSMTXTrans(m, 0.0f, 0.0f, 0.0f);
        PSMTXConcat(arg2, m, m);

        *((u8 *)(*(void **)rec) + 0x98) |= 3;
    }

    drawActorObjectTable(gChainActors, arg2);
}

// .text:0x00021CE8 size:0x8D0
void chainTest_editUpdate(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    f32 windVec[3];
    ChainNode *chain;
    s32 i;

    if (chainTest_editParams(item) != 0 || (g_PadInput[0].trg & INPUT_BUTTON_A)) {
        chainTest_resetRope(item);
    } else if (g_PadInput[0].trg & INPUT_BUTTON_B) {
        currentDrawingItem->func = chainTest_update;
    }

    if (*((u8 *)item + 0x23) != 0) {
        f32 windMul;
        s8 stickX;
        s8 substickY;
        s8 stickY;

        if (g_PadInput[3].triggerR >= 0x50) {
            windMul = 0.0001f * *(f32 *)((u8 *)item + 0x1c);
        } else {
            windMul = 0.00001f * *(f32 *)((u8 *)item + 0x1c);
        }

        chain = gChainNodes;
        stickX = g_PadInput[3].stickX;
        substickY = g_PadInput[3].substickY;
        stickY = g_PadInput[3].stickY;
        chain[*((u8 *)item + 0x21) - 1].pos.x += (f32)stickX * windMul;
        chain[*((u8 *)item + 0x21) - 1].pos.y += (f32)substickY * windMul;
        chain[*((u8 *)item + 0x21) - 1].pos.z += (f32)stickY * windMul;

        memcpy(&chain[*((u8 *)item + 0x21) - 1].prevPos, &chain[*((u8 *)item + 0x21) - 1].pos, sizeof(Vec));

        windVec[0] = 0.0f;
        windVec[1] = 0.0f;
        windVec[2] = 0.0f;
    } else {
        u8 stickX = g_PadInput[3].stickX;
        u8 substickY = g_PadInput[3].substickY;
        u8 stickY = g_PadInput[3].stickY;
        f32 windDrag = *(f32 *)((u8 *)item + 0x1c);

        windVec[0] = windDrag * ((f32)(s8)stickX * gChainNodes[*((u8 *)item + 0x21) - 1]._00);
        windVec[1] = windDrag * ((f32)(s8)substickY * gChainNodes[*((u8 *)item + 0x21) - 1]._00);
        windVec[2] = windDrag * ((f32)(s8)stickY * gChainNodes[*((u8 *)item + 0x21) - 1]._00);
    }

    ropeStep((gChainRope), (gChainNodes), *((u8 *)item + 0x21), windVec);

    GXSetProjection(gTestProjMtx, GX_PERSPECTIVE);
    GXClearVtxDesc();
    GXSetCullMode(GX_CULL_NONE);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXLoadPosMtxImm((f32 (*)[4])gTestCamera, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    chainTest_drawGrid();

    chainTest_drawLines(item);

    updateChainLinks(gChainNodes, *((u8 *)item + 0x21) - 1, (f32 (*)[4])gTestCamera);
}

// .text:0x00021408 size:0x8E0
void chainTest_update(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    f32 windVec[3];
    ChainNode *chain;
    s32 i;

    if (g_PadInput[0].trg & INPUT_BUTTON_START) {
        item->func = chainTest_editUpdate;
    } else if (g_PadInput[0].trg & INPUT_BUTTON_A) {
        chainTest_resetRope(item);
    } else if (g_PadInput[0].trg & INPUT_BUTTON_B) {
        gChainActors = NULL;
        item->func = testMenu_init;
    }

    charView_freeCamera(gTestCamera);

    if (*((u8 *)item + 0x23) != 0) {
        f32 windMul;
        s8 stickX;
        s8 substickY;
        s8 stickY;

        if (g_PadInput[3].triggerR >= 0x50) {
            windMul = 0.0001f * *(f32 *)((u8 *)item + 0x1c);
        } else {
            windMul = 0.00001f * *(f32 *)((u8 *)item + 0x1c);
        }

        chain = gChainNodes;
        stickX = g_PadInput[3].stickX;
        substickY = g_PadInput[3].substickY;
        stickY = g_PadInput[3].stickY;
        chain[*((u8 *)item + 0x21) - 1].pos.x += (f32)stickX * windMul;
        chain[*((u8 *)item + 0x21) - 1].pos.y += (f32)substickY * windMul;
        chain[*((u8 *)item + 0x21) - 1].pos.z += (f32)stickY * windMul;

        memcpy(&chain[*((u8 *)item + 0x21) - 1].prevPos, &chain[*((u8 *)item + 0x21) - 1].pos, sizeof(Vec));

        windVec[0] = 0.0f;
        windVec[1] = 0.0f;
        windVec[2] = 0.0f;
    } else {
        u8 stickX = g_PadInput[3].stickX;
        u8 substickY = g_PadInput[3].substickY;
        u8 stickY = g_PadInput[3].stickY;
        f32 windDrag = *(f32 *)((u8 *)item + 0x1c);

        windVec[0] = windDrag * ((f32)(s8)stickX * gChainNodes[*((u8 *)item + 0x21) - 1]._00);
        windVec[1] = windDrag * ((f32)(s8)substickY * gChainNodes[*((u8 *)item + 0x21) - 1]._00);
        windVec[2] = windDrag * ((f32)(s8)stickY * gChainNodes[*((u8 *)item + 0x21) - 1]._00);
    }

    ropeStep((gChainRope), (gChainNodes), *((u8 *)item + 0x21), windVec);

    GXSetProjection(gTestProjMtx, GX_PERSPECTIVE);
    GXClearVtxDesc();
    GXSetCullMode(GX_CULL_NONE);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXLoadPosMtxImm((f32 (*)[4])gTestCamera, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    chainTest_drawGrid();

    chainTest_drawLines(item);

    if (gChainActors != NULL) {
        updateChainLinks(gChainNodes, *((u8 *)item + 0x21) - 1, (f32 (*)[4])gTestCamera);
    }
}

// .text:0x00021298 size:0x170
void chainTest_drawLines(DrawingSceneStruct *arg0) {
    s32 i;
    u8 *entry;

    if (*((u8 *)arg0 + 0x22) != 0) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, (*((u8 *)arg0 + 0x21) - 1) * 2);

        i = *((u8 *)arg0 + 0x21);
        while (--i != 0) {
            entry = (u8 *)gChainNodes + i * 0x40;

            GX_WRITE_F32(*(f32 *)(entry + 0xc));
            GX_WRITE_F32(0.0f);
            GX_WRITE_F32(*(f32 *)(entry + 0x14));
            GX_WRITE_U32(0x80);

            GX_WRITE_F32(*(f32 *)(entry - 0x34));
            GX_WRITE_F32(0.0f);
            GX_WRITE_F32(*(f32 *)(entry - 0x2c));
            GX_WRITE_U32(0x80);
        }
    }

    if (*((u8 *)arg0 + 0x24) != 0) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, (*((u8 *)arg0 + 0x21) - 1) * 2);

        i = *((u8 *)arg0 + 0x21);
        while (--i != 0) {
            u32 color;

            entry = (u8 *)gChainNodes + i * 0x40;

            GX_WRITE_F32(*(f32 *)(entry + 0xc));
            GX_WRITE_F32(-*(f32 *)(entry + 0x10));
            GX_WRITE_F32(*(f32 *)(entry + 0x14));
            color = gChainLineColors[i % 6];
            GX_WRITE_U32(color);

            GX_WRITE_F32(*(f32 *)(entry - 0x34));
            GX_WRITE_F32(-*(f32 *)(entry - 0x30));
            GX_WRITE_F32(*(f32 *)(entry - 0x2c));
            GX_WRITE_U32(color);
        }
    }
}

// .text:0x00021180 size:0x118
void chainTest_resetRope(DrawingSceneStruct *arg0) {
    f32 c1 = 1.0f;
    f32 ratio;
    f32 c3 = 2.0f;
    f32 speed;
    f32 t;
    f32 speed2;
    f32 result;
    u8 idx;

    *(u32 *)(gChainRope + 0x20) = *((u8 *)arg0 + 0x20);
    ratio = c1 / (f32)*(s32 *)(gChainRope + 0x20);
    speed = ratio / 60.0f;
    t = c3 * speed;
    *(f32 *)(gChainRope + 0x18) = speed;
    speed2 = speed * speed;
    result = c1 / t;
    *(f32 *)(gChainRope + 0x1c) = speed2;
    *(f32 *)(gChainRope + 0x24) = result;

    if (g_PadInput[0].hold & INPUT_BUTTON_X) {
        *(u32 *)(gChainRope + 0x20) = 1;
    }

    idx = *((u8 *)arg0 + 0x21);
    ropeInit(idx, gChainRope, (gChainNodes), 0.2f, *(f32 *)((u8 *)arg0 + 0x18));

    {
        s32 last = *((u8 *)arg0 + 0x21) - 1;

        gChainEndPos.x = gChainNodes[last].pos.x;
        gChainEndPos.y = gChainNodes[last].pos.y;
        gChainEndPos.z = gChainNodes[last].pos.z;
        gChainNodes[last]._3C = *((u8 *)arg0 + 0x23);
    }
}

// .text:0x00021040 size:0x140
void chainTest_drawGrid(void) {
    s32 i;

    GXBegin(GX_LINES, GX_VTXFMT0, 0x2c);

    for (i = 0; i < 11; i++) {
        u32 color = 0xFFFFFFFF;

        if (i == 5) {
            color = 0xFF0000FF;
        }

        GX_WRITE_F32((f32)((i - 5) * 10));
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32(-50.0f);
        GX_WRITE_U32(color);

        GX_WRITE_F32((f32)((i - 5) * 10));
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32(50.0f);
        GX_WRITE_U32(color);

        if (i == 5) {
            color = 0x00FF00FF;
        }

        GX_WRITE_F32(-50.0f);
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32((f32)((i - 5) * 10));
        GX_WRITE_U32(color);

        GX_WRITE_F32(50.0f);
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32((f32)((i - 5) * 10));
        GX_WRITE_U32(color);
    }
}

// .text:0x00020F8C size:0xB4
void chainTest_loadModel(void) {
    DrawingSceneStruct *item = currentDrawingItem->currentDrawingItem;

    switch (currentDrawingItem->state) {
    case 0:
        if (lbl_803C6CF8.cancel.bytes[1] != 1) {
            break;
        }
        *(void **)((u8 *)item + 0x14) = ARAMTransfer(chainModelFileDescriptorDebug, 0, 0, 0);
        currentDrawingItem->state += 1;
        break;
    case 1:
        if (lbl_803C6CF8.cancel.bytes[1] != 1) {
            break;
        }
        item->state = 1;
        break;
    }
}

// .text:0x00020E00 size:0x18C
void chainTest_setupModel(void *arg0) {
    u16 j;
    GXColor lightColor = {0x80, 0x80, 0xFF, 0xFF};
    GXColor color;
    u8 *field;
    u32 field0;
    u32 field1;
    u8 *layout;
    u8 *geo;

    LITAlloc(&gChainLight);
    LITInitAttn(gChainLight, 1.0f, 0.0f, 0.0f,
                1.0f, 0.0f, 0.0f);
    LITInitPos(gChainLight, 5.0f, 5.0f, 5.0f);
    LITInitDir(gChainLight, 0.0f, 0.0f, 0.0f);

    color = lightColor;
    LITInitColor(gChainLight, &color);

    field = *(u8 **)((u8 *)arg0 + 0x14);
    field0 = *(u32 *)field;
    field1 = *(u32 *)(field + 4);
    layout = field + field0;
    geo = field + field1;

    gChainActors = ActorObjectInitTable(0x14, field0, field);

    LoadActorLayout(layout);
    convertGeometryAndSknHeader(geo, 0);
    haveActLayoutPointToGeoHeader(layout, geo);

    for (j = 0; j < 20; j++) {
        animateBallRelated(gChainActors, j, j, layout, 0, 0);
        fn_800B2C08(*(void **)((u8 *)gChainActors + j * 0x90 + 0x34), 0);
        storeActorDrawArgs((u8 *)gChainActors + j * 0x90 + 0x34, 1, gChainLight);
    }
}

// .text:0x00020DC8 size:0x38
void chainTest_startLoad(void) {
    DrawingSceneStruct *item = insertSceneTask(chainTest_loadTask, 1);

    *((u8 *)item + 0x25) = 0;
    item->state = 0;
}

// .text:0x00020BD8 size:0x1F0
void chainTest_loadTask(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    u8 state = *((u8 *)item + 0x25);

    switch (state) {
    case 0: {
        DrawingSceneStruct *newItem = insertSceneTask(chainTest_loadModel, 1);

        newItem->state = 0;
        *((u8 *)item + 0x25) += 1;
        break;
    }
    case 1: {
        if (item->state != 0) {
            chainTest_setupModel(item);

            item->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
        }
        break;
    }
    }
}

// .text:0x00020950 size:0x288
void chainTest_drawLinks(void *arg0, s32 arg1, Mtx arg2) {
    u8 *rec;
    s32 j;

    j = 20;
    while (j-- != 0) {
        u8 *table1;
        Mtx m;
        Vec diff;
        Vec v;
        Quaternion q1;
        Quaternion q2;

        rec = (u8 *)gChainActors + j * 0x90 + 0x34;
        table1 = (u8 *)arg0 + j * 0x40;

        *(u8 *)(rec + 0x6c) = arg1 > j;

        if (j < arg1) {
            PSVECSubtract((Vec *)((u8 *)arg0 + (j + 1) * 0x40 + 0xc), (Vec *)(table1 + 0xc), &diff);
            PSVECScale(&diff, 0.5f, &v);
            PSVECAdd((Vec *)(table1 + 0xc), &v, &v);
            CTRLSetTranslation((Control *)(rec + 0x10), v.x, -v.y, v.z);

            if (PSVECMag(&diff)) {
                f32 angle1;

                PSVECNormalize(&diff, &diff);
                diff.y = -diff.y;

                angle1 = (f32)((3.141592502593994 * (2.5 + (f64)(j & 1))) / 6.0);

                v.x = 1.0f;
                v.y = 0.0f;
                v.z = 0.0f;

                C_QUATRotAxisRad(&q1, &v, angle1);

                {
                    f32 dot = PSVECDotProduct(&diff, &v);
                    f32 angle2 = (f32)acos(dot);
                    f32 mag2;

                    PSVECCrossProduct(&v, &diff, &v);
                    mag2 = PSVECMag(&v);

                    if (mag2) {
                        C_QUATRotAxisRad(&q2, &v, angle2);
                        PSQUATMultiply(&q2, &q1, &q1);
                    }
                }

                CTRLSetQuat((Control *)(rec + 0x10), q1.x, q1.y, q1.z, q1.w);
            }

            CTRLSetScale((Control *)(rec + 0x10), gChainLinkScale[0], gChainLinkScale[1], gChainLinkScale[2]);
            fn_800BDA24(rec);
        }

        PSMTXTrans(m, 0.0f, 0.0f, 0.0f);
        PSMTXConcat(arg2, m, m);

        *((u8 *)(*(void **)rec) + 0x98) |= 3;
    }

    drawActorObjectTable(gChainActors, arg2);
}

// .text:0x00020890 size:0xC0
void texTest_setupProjection(void) {
    f32 c = 0.0f;

    C_MTXOrtho(gTestProjMtx, c, 448.0f, c,
        640.0f, 0.5f, (-1.0f));
    GXSetProjection(gTestProjMtx, GX_ORTHOGRAPHIC);

    {
        Mtx m;

        PSMTXIdentity(m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    }

    setGXPerfOverlayEnabled(3);
    fn_80048E00(0, 0x20);
    fn_80048E00(1, 0);
}

// .text:0x000207D4 size:0xBC
void texTest_setupVtxFormat(void) {
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 8);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
}

// .text:0x00020640 size:0x194
void texTest_setupTevStages(void *arg0, u32 *entries) {
    s32 i;

    GXSetNumTevStages(*((u8 *)arg0 + 0x22));
    GXSetNumTexGens(*((u8 *)arg0 + 0x22));

    for (i = 0; i < *((u8 *)arg0 + 0x22); i++) {
        u32 entry;

        GXSetTexCoordGen2(i, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);

        if (i != 0) {
            GXSetTevColorIn(i, GX_CC_CPREV, GX_CC_TEXC, GX_CC_RASA, GX_CC_ZERO);
            GXSetTevColorOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(i, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
            GXSetTevAlphaOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        } else {
            GXSetTevColorIn(i, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
            GXSetTevColorOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(i, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
            GXSetTevAlphaOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        }

        entry = entries[i];
        {
            u32 tlutIdx = entry & 0x7fffffff;

            GXLoadTexObj(&gTexTestTexObjs[entry], i);

            if (entry & 0x80000000) {
                GXLoadTlut(&gTexTestTlutObjs[tlutIdx], i);
            }
        }
    }
}

// .text:0x0002051C size:0x124
s32 texTest_initTexObj(void *arg0, GXTexObj *arg1, GXTlutObj *arg2, u32 arg3) {
    u8 *info = (u8 *)arg0;
    u8 f15 = info[0x15];
    u8 f16 = info[0x16];
    s32 useMip = (f15 != f16);

    if (*(u32 *)(info + 0x4) != 0) {
        GXInitTexObjCI(arg1, *(void **)(info + 0x0), *(u16 *)(info + 0xa), *(u16 *)(info + 0x8),
            info[0x17], info[0xc], info[0xd], useMip, arg3);
        GXInitTlutObj(arg2, *(void **)(info + 0x4), info[0x1a], *(u16 *)(info + 0x18));
    } else {
        GXInitTexObj(arg1, *(void **)(info + 0x0), *(u16 *)(info + 0xa), *(u16 *)(info + 0x8),
            info[0x17], info[0xc], info[0xd], useMip);
    }

    GXInitTexObjLOD(arg1, info[0xe], info[0xf], (f32)info[0x15], (f32)info[0x16],
        *(f32 *)(info + 0x10), 0, 0, 0);

    return !!*(u32 *)(info + 0x4);
}

// .text:0x0002040C size:0x110
void texTest_init(void) {
    f32 c = 0.0f;
    DrawingSceneStruct *item = currentDrawingItem;

    *(u32 *)((u8 *)item + 0x1c) = 0;
    *((u8 *)item + 0x23) = 0;
    *((u8 *)item + 0x24) = 0;
    *((u8 *)item + 0x20) = 0;
    *((u8 *)item + 0x21) = 0;
    *((u8 *)item + 0x22) = 1;

    C_MTXOrtho(gTestProjMtx, c, 448.0f, c,
        640.0f, 0.5f, (-1.0f));
    GXSetProjection(gTestProjMtx, GX_ORTHOGRAPHIC);

    {
        Mtx m;

        PSMTXIdentity(m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    }

    setGXPerfOverlayEnabled(3);
    fn_80048E00(0, 0x20);
    fn_80048E00(1, 0);
    setMemoryStackLo(*(void **)(lbl_80366158 + 0x8));
    currentDrawingItem->func = texTest_load;
}

// .text:0x000202A4 size:0x168
void texTest_update(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    fn_80048C1C();
    gTexTestInputFuncs[*((u8 *)item + 0x20)](item);

    if (g_PadInput[0].trg & INPUT_BUTTON_B) {
        u32 colorWord = 0x11775500;

        GXSetCopyClear(*(GXColor *)&colorWord, 0xffffff);
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
    }

    selectGXPerfCounters();
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 8);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);

    gTexTestDrawFuncs[*((u8 *)item + 0x20)](item);

    readGXPerfMetrics();
}

// .text:0x0002004C size:0x258
typedef struct DbgTexLoadScene {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u8 *texData;
    /* 0x18 */ u8 *file;
    /* 0x1C */ u8 _1C[5];
    /* 0x21 */ u8 state;
} DbgTexLoadScene;

void texTest_load(void) {
    u32 i;
    DbgTexLoadScene *item = (DbgTexLoadScene *)currentDrawingItem;
    u32 indices[9] = {5, 6, 7, 8, 9, 0xd, 0x60, 0x61, 0x55};

    switch (item->state) {
    case 0: {
        item->file = ARAMTransfer(TexTestStadiumFiles_debug, 0, 0, 0);
        item->state += 1;
        break;
    }
    case 1: {
        u8 *hdr;

        if (lbl_803C6CF8.cancel.bytes[1] != 1) {
            break;
        }

        hdr = item->file;
        item->texData = hdr + *(u32 *)(hdr + 0x14);
        convertTextureHeader(item->texData);

        for (i = 0; i < 8; i++) {
            gTexTestTextures[i] = i;

            if (texTest_initTexObj(item->texData + indices[i] * 0x20 + 4, (GXTexObj *)gTexTestTexObjs + i,
                           (GXTlutObj *)gTexTestTlutObjs + i, i)) {
                gTexTestTextures[i] |= 0x80000000;
            }
        }

        item->state = 0;
        currentDrawingItem->func = texTest_update;
        break;
    }
    }
}

// .text:0x0001FD78 size:0x2D4
void texTest_editTiles(void *arg0) {
    u8 *item = arg0;
    u32 step = (g_PadInput[0].hold & INPUT_TRIGGER_R) ? 0x64 : 1;
    s32 i;

    for (i = 0; i < 6; i++) {
        u8 sel = *(item + 0x21);

        switch (i) {
        case 0:
            if (i == sel) {
                u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

                if (btn & INPUT_BUTTON_LEFT) {
                    if (*(item + 0x20) == 0) {
                        *(item + 0x20) = 2;
                    }
                    *(item + 0x20) -= 1;
                } else if (btn & INPUT_BUTTON_RIGHT) {
                    *(item + 0x20) += 1;
                    if (*(item + 0x20) == 2) {
                        *(item + 0x20) = 0;
                    }
                }
            }
            break;
        case 1: {
            s32 delta = getGXPerfCounter(0);

            if (i == *(item + 0x21)) {
                u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

                if (btn & INPUT_BUTTON_LEFT) {
                    delta -= 1;
                } else if (btn & INPUT_BUTTON_RIGHT) {
                    delta += 1;
                }
                fn_80048E00(0, delta);
            }
            break;
        }
        case 2: {
            s32 delta = getGXPerfCounter(1);

            if (i == *(item + 0x21)) {
                u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

                if (btn & INPUT_BUTTON_LEFT) {
                    delta -= 1;
                } else if (btn & INPUT_BUTTON_RIGHT) {
                    delta += 1;
                }
                fn_80048E00(1, delta);
            }
            break;
        }
        case 3:
            if (i == sel) {
                u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

                if (btn & INPUT_BUTTON_LEFT) {
                    if (*(u32 *)(item + 0x1c) <= step) {
                        *(u32 *)(item + 0x1c) = 0;
                    } else {
                        *(u32 *)(item + 0x1c) -= step;
                    }
                } else if (btn & INPUT_BUTTON_RIGHT) {
                    *(u32 *)(item + 0x1c) += step;
                    if (*(u32 *)(item + 0x1c) > 0x1000) {
                        *(u32 *)(item + 0x1c) = 0x1000;
                    }
                }
            }
            break;
        case 4:
            if (i == sel) {
                u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

                if (btn & INPUT_BUTTON_LEFT) {
                    *(item + 0x23) -= 1;
                } else if (btn & INPUT_BUTTON_RIGHT) {
                    *(item + 0x23) += 1;
                }
            }
            break;
        case 5:
            if (i == sel) {
                u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

                if (btn & INPUT_BUTTON_LEFT) {
                    if (*(item + 0x22) > 1) {
                        *(item + 0x22) -= 1;
                    }
                } else if (btn & INPUT_BUTTON_RIGHT) {
                    if (*(item + 0x22) < 4) {
                        *(item + 0x22) += 1;
                    }
                }
            }
            break;
        }
    }

    {
        u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

        if (btn & INPUT_BUTTON_UP) {
            if (*(item + 0x21) == 0) {
                *(item + 0x21) = 6;
            }
            *(item + 0x21) -= 1;
        } else if (btn & INPUT_BUTTON_DOWN) {
            *(item + 0x21) += 1;
            if (*(item + 0x21) == 6) {
                *(item + 0x21) = 0;
            }
        }
    }
}

// .text:0x0001F900 size:0x478
void texTest_drawTiles(void *arg0) {
    u8 *item = arg0;
    s32 n;

    for (n = 0; n < *(u32 *)(item + 0x1c); n++) {
        s32 cell = (n % 480) % 48;
        s32 xIdx = cell % 8;
        s32 yIdx = cell / 8;
        u32 entries[4];
        s32 i;

        for (i = 0; i < *(item + 0x22); i++) {
            entries[i] = gTexTestTextures[(xIdx + yIdx) % 8];
        }

        GXSetNumTevStages(*(item + 0x22));
        GXSetNumTexGens(*(item + 0x22));

        for (i = 0; i < *(item + 0x22); i++) {
            u32 idx;

            GXSetTexCoordGen2(i, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);

            if (i != 0) {
                GXSetTevColorIn(i, GX_CC_CPREV, GX_CC_TEXC, GX_CC_RASA, GX_CC_ZERO);
                GXSetTevColorOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn(i, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                GXSetTevAlphaOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            } else {
                GXSetTevColorIn(i, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
                GXSetTevColorOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn(i, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
                GXSetTevAlphaOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            }

            idx = entries[i] & 0x7fffffff;
            GXLoadTexObj((GXTexObj *)((gTexTestTexObjs)) + idx, i);
            if ((entries[i] & 0x80000000) != 0) {
                GXLoadTlut((GXTlutObj *)((gTexTestTlutObjs)) + idx, i);
            }
        }

        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        {
            GXPosition3f32((f32)(xIdx * *(item + 0x23)), (f32)(yIdx * *(item + 0x23)), 0.0f);
            GX_WRITE_U32(-128);
            GX_WRITE_U16(0);
            GX_WRITE_U16(0);

            GXPosition3f32((f32)(xIdx * *(item + 0x23)), (f32)(yIdx * *(item + 0x23) + *(item + 0x23)), 0.0f);
            GX_WRITE_U32(-128);
            GX_WRITE_U16(0);
            GX_WRITE_U16(0x100);

            GXPosition3f32((f32)(xIdx * *(item + 0x23) + *(item + 0x23)), (f32)(yIdx * *(item + 0x23) + *(item + 0x23)), 0.0f);
            GX_WRITE_U32(-128);
            GX_WRITE_U16(0x100);
            GX_WRITE_U16(0x100);

            GXPosition3f32((f32)(xIdx * *(item + 0x23) + *(item + 0x23)), (f32)(yIdx * *(item + 0x23)), 0.0f);
            GX_WRITE_U32(-128);
            GX_WRITE_U16(0x100);
            GX_WRITE_U16(0);
        }
    }
}

// texTest_setupTevStages's body, except entries[i] is re-read for the 0x80000000 test: the copy
// inlined into texTest_drawFullScreen differs from the standalone function in that one load.
static inline void setupTevStages(void *arg0, u32 *entries) {
    s32 i;

    GXSetNumTevStages(*((u8 *)arg0 + 0x22));
    GXSetNumTexGens(*((u8 *)arg0 + 0x22));

    for (i = 0; i < *((u8 *)arg0 + 0x22); i++) {
        u32 entry;

        GXSetTexCoordGen2(i, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);

        if (i != 0) {
            GXSetTevColorIn(i, GX_CC_CPREV, GX_CC_TEXC, GX_CC_RASA, GX_CC_ZERO);
            GXSetTevColorOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(i, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
            GXSetTevAlphaOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        } else {
            GXSetTevColorIn(i, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
            GXSetTevColorOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(i, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
            GXSetTevAlphaOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        }

        entry = entries[i];
        {
            u32 tlutIdx = entry & 0x7fffffff;

            GXLoadTexObj(&gTexTestTexObjs[entry], i);

            if (entries[i] & 0x80000000) {
                GXLoadTlut(&gTexTestTlutObjs[tlutIdx], i);
            }
        }
    }
}

// .text:0x0001F618 size:0x2E8
void texTest_drawFullScreen(void *arg0) {
    u8 *item = arg0;
    s32 outerCount = *(s32 *)(item + 0x1c);

    while (outerCount-- != 0) {
        u32 entries[1];

        entries[0] = outerCount % 4;

        setupTevStages(item, entries);

        GXBegin(GX_QUADS, GX_VTXFMT0, 4);

        GXPosition3f32(0.0f, 0.0f, 0.5f - 0.0001f * (f32)outerCount);
        GXColor1u32(0xFFFFFF80);
        GXTexCoord2u16(0, 0);

        GXPosition3f32(0.0f, 448.0f, 0.5f - 0.0001f * (f32)outerCount);
        GXColor1u32(0xFFFFFF80);
        GXTexCoord2u16(0, 0x100);

        GXPosition3f32(640.0f, 448.0f, 0.5f - 0.0001f * (f32)outerCount);
        GXColor1u32(0xFFFFFF80);
        GXTexCoord2u16(0x100, 0x100);

        GXPosition3f32(640.0f, 0.0f, 0.5f - 0.0001f * (f32)outerCount);
        GXColor1u32(0xFFFFFF80);
        GXTexCoord2u16(0x100, 0);
    }
}

// .text:0x0001F418 size:0x200
void texTest_editFullScreen(void *arg0) {
    u8 *item = arg0;
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 sel = *(item + 0x21);

        switch (i) {
        case 0:
            if (i == sel) {
                u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

                if (btn & INPUT_BUTTON_LEFT) {
                    if (*(item + 0x20) == 0) {
                        *(item + 0x20) = 2;
                    }
                    *(item + 0x20) -= 1;
                } else if (btn & INPUT_BUTTON_RIGHT) {
                    *(item + 0x20) += 1;
                    if (*(item + 0x20) == 2) {
                        *(item + 0x20) = 0;
                    }
                }
            }
            break;
        case 1: {
            s32 delta = getGXPerfCounter(0);

            if (i == *(item + 0x21)) {
                u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

                if (btn & INPUT_BUTTON_LEFT) {
                    delta -= 1;
                } else if (btn & INPUT_BUTTON_RIGHT) {
                    delta += 1;
                }
                fn_80048E00(0, delta);
            }
            break;
        }
        case 2: {
            s32 delta = getGXPerfCounter(1);

            if (i == *(item + 0x21)) {
                u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

                if (btn & INPUT_BUTTON_LEFT) {
                    delta -= 1;
                } else if (btn & INPUT_BUTTON_RIGHT) {
                    delta += 1;
                }
                fn_80048E00(1, delta);
            }
            break;
        }
        case 3:
            if (i == sel) {
                u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

                if (btn & INPUT_BUTTON_LEFT) {
                    if (*(u32 *)(item + 0x1c) != 0) {
                        *(u32 *)(item + 0x1c) -= 1;
                    }
                } else if (btn & INPUT_BUTTON_RIGHT) {
                    *(u32 *)(item + 0x1c) += 1;
                }
            }
            break;
        }
    }

    {
        u16 btn = *(u16 *)((u8 *)&g_PadInput + 4);

        if (btn & INPUT_BUTTON_UP) {
            if (*(item + 0x21) == 0) {
                *(item + 0x21) = 4;
            }
            *(item + 0x21) -= 1;
        } else if (btn & INPUT_BUTTON_DOWN) {
            *(item + 0x21) += 1;
            if (*(item + 0x21) == 4) {
                *(item + 0x21) = 0;
            }
        }
    }
}

// .text:0x0001F2D8 size:0x140
void testMenu_initBodySim(void) {

    dbgCam_init((gBodySimCamera));

    currentDrawingItem->func = testMenu_updateBodySim;
    *(u32 *)((u8 *)currentDrawingItem + 0x2c) = 0;
    *(u32 *)((u8 *)currentDrawingItem + 0x28) = 0;
    currentDrawingItem->unk_14 = 2.0f;
    *(f32 *)((u8 *)currentDrawingItem + 0x18) = 0.2f;
    *(f32 *)((u8 *)currentDrawingItem + 0x1c) = 0.2f;
    *(f32 *)((u8 *)currentDrawingItem + 0x20) = 1.0f;
    *(f32 *)((u8 *)currentDrawingItem + 0x24) = 1.0f;

    {
        DrawingSceneStruct *cur;

        rodInitY(gBodySimRod, currentDrawingItem->unk_14, *(f32 *)((u8 *)currentDrawingItem + 0x18),
            *(f32 *)((u8 *)currentDrawingItem + 0x1c), *(f32 *)((u8 *)currentDrawingItem + 0x20));
        cur = currentDrawingItem;
        *(f32 *)(gBodySimRod + 0x50) = -*(f32 *)((u8 *)cur + 0x24);
        *(f32 *)(gBodySimRod + 0xec) += 2.0f;
        *(u32 *)((u8 *)cur + 0x2c) &= ~0x2;
        *(u32 *)((u8 *)currentDrawingItem + 0x2c) |= 0x2;
    }
    currentDrawingItem->state = 0;

    gBodySimForce[0] = 0.0f;
    gBodySimForce[1] = 0.0f;
    gBodySimForce[2] = 0.0f;
    gBodySimForce[3] = 0.0f;
}

// .text:0x0001F23C size:0x9C
void bodySim_reset(u8 *arg0) {
    DrawingSceneStruct *item = currentDrawingItem;

    rodInitY(gBodySimRod, item->unk_14, *(f32 *)((u8 *)item + 0x18), *(f32 *)((u8 *)item + 0x1c),
        *(f32 *)((u8 *)item + 0x20));

    *(f32 *)(arg0 + 0x50) = -*(f32 *)((u8 *)currentDrawingItem + 0x24);
    *(f32 *)(arg0 + 0xec) += 2.0f;
    *(u32 *)((u8 *)currentDrawingItem + 0x2c) &= ~0x2;
    *(u32 *)((u8 *)currentDrawingItem + 0x2c) |= 0x2;
}

// .text:0x0001F05C size:0x1E0
void testMenu_updateBodySim(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    if (*(u32 *)((u8 *)item + 0x2c) & 1) {
        s16 newState = bodySim_handleMenu(item->state, g_PadInput[0].hold, g_PadInput[0].trg,
                                   *(u16 *)((u8 *)&g_PadInput + 4));

        currentDrawingItem->state = newState;
    } else {
        dbgCam_control((gBodySimCamera), g_PadInput[0].hold, g_PadInput[0].trg,
                    *(u16 *)((u8 *)&g_PadInput + 4), (u8 *)&g_PadInput + 0x10);
    }

    if (g_PadInput[0].trg & INPUT_BUTTON_B) {
        item = currentDrawingItem;

        if (*(u32 *)((u8 *)item + 0x2c) & 1) {
            item->func = testMenu_init;
        } else {
            *(u32 *)((u8 *)item + 0x2c) ^= 1;
        }
    } else if (g_PadInput[0].trg & INPUT_BUTTON_START) {
        item = currentDrawingItem;
        *(u32 *)((u8 *)item + 0x2c) ^= 1;
    }

    dbgCam_updateMatrices((gBodySimCamera));
    item = currentDrawingItem;

    switch (*(s32 *)((u8 *)item + 0x28)) {
    case 0:
        if (*(u32 *)((u8 *)item + 0x2c) & 4) {
            *(u32 *)((u8 *)item + 0x2c) ^= 4;

            {
                f32 vec[3];

                vec[0] = gBodySimForce[1];
                vec[1] = gBodySimForce[2];
                vec[2] = gBodySimForce[3];
                rodApplyForce(gBodySimRod, vec, gBodySimForce[0]);
            }
        }

        rodStepBounce(gBodySimRod);
        break;
    }

    item = currentDrawingItem;

    if (*(u32 *)((u8 *)item + 0x2c) & 1) {
        void (*fn)(s16) = gBodySimDrawFuncs[*(u32 *)((u8 *)item + 0x28)];

        fn((s16)(item->state - 8));
    }

    dbgCam_load((gBodySimCamera), 0);
    debugDrawGrid(0x14, 0x14, 1.0f);
    item = currentDrawingItem;

    if (*(u32 *)((u8 *)item + 0x2c) & 2) {
        bodySim_drawRod((gBodySimRod));
    }
}

// .text:0x0001EFF4 size:0x68
void bodySim_draw(void) {
    dbgCam_load(gBodySimCamera, 0);
    debugDrawGrid(0x14, 0x14, 1.0f);

    if (*(u32 *)((u8 *)currentDrawingItem + 0x2c) & 0x2) {
        bodySim_drawRod(gBodySimRod);
    }
}

// .text:0x0001E90C size:0x6E8
#pragma dont_inline on
s16 bodySim_handleMenu(s16 arg0, u16 arg1, u16 arg2, u16 arg3) {
    DrawingSceneStruct *item = currentDrawingItem;
    f32 v14 = item->unk_14;
    f32 v18 = *(f32 *)((u8 *)item + 0x18);
    f32 v1c = *(f32 *)((u8 *)item + 0x1c);
    f32 v20 = *(f32 *)((u8 *)item + 0x20);
    f32 v24 = *(f32 *)((u8 *)item + 0x24);
    s16 ret = gBodySimEditFuncs[*(s32 *)((u8 *)item + 0x28)]((s16)(arg0 - 8)) + 8;

    if (arg0 != ret) {
        s32 m = gBodySimParamCounts[*(s32 *)((u8 *)currentDrawingItem + 0x28)] + 8;
        arg0 = (ret + m) % m;
    } else if (arg2 & INPUT_BUTTON_A) {
        switch (arg0) {
        case 0:
            break;
        case 1: {
            DrawingSceneStruct *cur;

            rodInitY(gBodySimRod, currentDrawingItem->unk_14, *(f32 *)((u8 *)currentDrawingItem + 0x18),
                *(f32 *)((u8 *)currentDrawingItem + 0x1c), *(f32 *)((u8 *)currentDrawingItem + 0x20));
            cur = currentDrawingItem;
            {
                f32 z = -*(f32 *)((u8 *)cur + 0x24);

                *(f32 *)(gBodySimRod + 0xec) += 2.0f;
                *(f32 *)(gBodySimRod + 0x50) = z;
            }
            *(u32 *)((u8 *)cur + 0x2c) &= ~0x2;
            *(u32 *)((u8 *)currentDrawingItem + 0x2c) |= 0x2;
            break;
        }
        case 2:
            *(u32 *)((u8 *)currentDrawingItem + 0x2c) ^= 4;
            break;
        case 3:
            break;
        }
    } else if (arg3 & INPUT_BUTTON_LEFT) {
        switch (arg0) {
        case 0:
            *(s32 *)((u8 *)currentDrawingItem + 0x28) = (*(s32 *)((u8 *)currentDrawingItem + 0x28) + 7) % 8;
            break;
        case 3:
            v14 = stepClampedValue(arg1, TRUE, v14, 0.0001f, 0.01f, 0.1f, 1.0f, 10.0f);
            break;
        case 4:
            v18 = stepClampedValue(arg1, TRUE, v18, 0.0001f, 0.01f, 0.1f, 0.0f, 1.0f);
            break;
        case 5:
            v1c = stepClampedValue(arg1, TRUE, v1c, 0.0001f, 0.01f, 0.1f, 1.0f, 10.0f);
            break;
        case 7:
            v24 = stepClampedValue(arg1, TRUE, v24, 0.0001f, 0.01f, 0.1f, 0.0f, 10.0f);
            break;
        }
    } else if (arg3 & INPUT_BUTTON_RIGHT) {
        switch (arg0) {
        case 0:
            *(s32 *)((u8 *)currentDrawingItem + 0x28) = (*(s32 *)((u8 *)currentDrawingItem + 0x28) + 1) % 8;
            break;
        case 3:
            v14 = stepClampedValue(arg1, FALSE, v14, 0.0001f, 0.01f, 0.1f, 1.0f, 10.0f);
            break;
        case 4:
            v18 = stepClampedValue(arg1, FALSE, v18, 0.0001f, 0.01f, 0.1f, 0.0f, 1.0f);
            break;
        case 5:
            v1c = stepClampedValue(arg1, FALSE, v1c, 0.0001f, 0.01f, 0.1f, 1.0f, 10.0f);
            break;
        case 6:
            v20 = stepClampedValue(arg1, FALSE, v20, 0.0001f, 0.01f, 0.1f, 0.0f, 10.0f);
            break;
        case 7:
            v24 = stepClampedValue(arg1, FALSE, v24, 0.0001f, 0.01f, 0.1f, 0.0f, 10.0f);
            break;
        }
    } else if (arg3 & INPUT_BUTTON_UP) {
        if (arg0 < 8) {
            s32 n = gBodySimParamCounts[*(s32 *)((u8 *)currentDrawingItem + 0x28)];

            arg0 = (n + 7 + arg0) % (n + 8);
        }
    } else if (arg3 & INPUT_BUTTON_DOWN) {
        if (arg0 < 8) {
            s32 m = gBodySimParamCounts[*(s32 *)((u8 *)currentDrawingItem + 0x28)] + 8;

            arg0 = (arg0 + 1) % m;
        }
    }

    currentDrawingItem->unk_14 = v14;
    *(f32 *)((u8 *)currentDrawingItem + 0x18) = v18;
    *(f32 *)((u8 *)currentDrawingItem + 0x1c) = v1c;
    *(f32 *)((u8 *)currentDrawingItem + 0x20) = v20;
    *(f32 *)((u8 *)currentDrawingItem + 0x24) = v24;

    return arg0;
}
#pragma dont_inline reset

// .text:0x0001E8C0 size:0x4C
void bodySim_drawModeParams(s32 arg0) {
    gBodySimDrawFuncs[*(s32 *)((u8 *)currentDrawingItem + 0x28)]((s16)(arg0 - 8));
}

// .text:0x0001E5D0 size:0x2F0
void bodySim_drawRod(u8 *base) {
    Vec v2;
    Vec v1;
    Vec *pv2;

    debugSetupVtxFormat(GX_PASSCLR, 0, FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);

    PSMTXMultVec((f32(*)[4])(base + 0x58), (Vec *)(base + 0xc), &v1);
    PSMTXMultVec((f32(*)[4])(base + 0x58), (Vec *)base, pv2 = &v2);

    GXBegin(GX_LINES, GX_VTXFMT0, 2);
    GX_WRITE_F32(v1.x);
    GX_WRITE_F32(v1.y);
    GX_WRITE_F32(v1.z);
    GX_WRITE_U8(0xff);
    GX_WRITE_U8(0x40);
    GX_WRITE_U8(0x40);
    GX_WRITE_U8(0xff);
    GX_WRITE_F32(v2.x);
    GX_WRITE_F32(v2.y);
    GX_WRITE_F32(v2.z);
    GX_WRITE_U8(0x40);
    GX_WRITE_U8(0xff);
    GX_WRITE_U8(0x40);
    GX_WRITE_U8(0xff);

    GXBegin(GX_LINES, GX_VTXFMT0, 4);
    PSVECScale((Vec *)(base + 0xe8), 1.0f, &v1);
    PSVECAdd(&v1, (Vec *)(base + 0xf4), pv2);
    GX_WRITE_F32(v1.x);
    GX_WRITE_F32(v1.y);
    GX_WRITE_F32(v1.z);
    GX_WRITE_U8(0xff);
    GX_WRITE_U8(0);
    GX_WRITE_U8(0);
    GX_WRITE_U8(0xff);
    GX_WRITE_F32(v2.x);
    GX_WRITE_F32(v2.y);
    GX_WRITE_F32(v2.z);
    GX_WRITE_U8(0xff);
    GX_WRITE_U8(0);
    GX_WRITE_U8(0);
    GX_WRITE_U8(0xff);

    PSVECScale((Vec *)(base + 0x140), 1.0f, pv2);
    PSVECAdd(&v1, pv2, pv2);

    GX_WRITE_F32(v1.x);
    GX_WRITE_F32(v1.y);
    GX_WRITE_F32(v1.z);
    GX_WRITE_U8(0);
    GX_WRITE_U8(0);
    GX_WRITE_U8(0xff);
    GX_WRITE_U8(0xff);
    GX_WRITE_F32(v2.x);
    GX_WRITE_F32(v2.y);
    GX_WRITE_F32(v2.z);
    GX_WRITE_U8(0);
    GX_WRITE_U8(0);
    GX_WRITE_U8(0xff);
    GX_WRITE_U8(0xff);

    if (*(s32 *)((u8 *)currentDrawingItem + 0x28) == 0) {
        PSVECSubtract((Vec *)base, (Vec *)(base + 0xc), &v1);
        PSVECScale(&v1, gBodySimForce[0], &v1);
        PSVECAdd((Vec *)(base + 0xc), &v1, &v1);
        PSMTXMultVec((f32(*)[4])(base + 0x58), &v1, &v1);
        v2.x = gBodySimForce[1];
        v2.y = gBodySimForce[2];
        v2.z = gBodySimForce[3];
        PSVECAdd(&v1, pv2, pv2);

        GXBegin(GX_LINES, GX_VTXFMT0, 2);
        GX_WRITE_F32(v1.x);
        GX_WRITE_F32(v1.y);
        GX_WRITE_F32(v1.z);
        GX_WRITE_U8(0xff);
        GX_WRITE_U8(0);
        GX_WRITE_U8(0xff);
        GX_WRITE_U8(0xff);
        GX_WRITE_F32(v2.x);
        GX_WRITE_F32(v2.y);
        GX_WRITE_F32(v2.z);
        GX_WRITE_U8(0xff);
        GX_WRITE_U8(0);
        GX_WRITE_U8(0xff);
        GX_WRITE_U8(0xff);
    }
}

static inline void stepValue(f32 *p, u16 flags, BOOL neg, f32 lo, f32 hi) {
    f32 offset = 0.01f;
    f32 value = *p;

    if (flags & INPUT_TRIGGER_L) {
        offset = 0.0001f;
    } else if (flags & INPUT_TRIGGER_R) {
        offset = 0.1f;
    }

    if (neg) {
        offset = -offset;
    }

    value += offset;
    if (value < lo) {
        value = lo;
    }

    if (value > hi) {
        value = hi;
    }

    *p = value;
}

// .text:0x0001E290 size:0x340
s32 bodySim_editSpin(s32 arg0, u16 arg1, u32 arg2, u16 flags) {
    if ((s16)arg0 < 0 || (s16)arg0 >= 3) {
        return arg0;
    }

    if (flags & INPUT_BUTTON_LEFT) {
        switch ((s16)arg0) {
        case 0:
            stepValue((f32 *)(gBodySimRod + 0x140), arg1, TRUE, -10.0f, 10.0f);
            break;
        case 1:
            stepValue((f32 *)(gBodySimRod + 0x144), arg1, TRUE, -10.0f, 10.0f);
            break;
        case 2:
            stepValue((f32 *)(gBodySimRod + 0x148), arg1, TRUE, -10.0f, 10.0f);
            break;
        }
    } else if (flags & INPUT_BUTTON_RIGHT) {
        switch ((s16)arg0) {
        case 0:
            stepValue((f32 *)(gBodySimRod + 0x140), arg1, FALSE, -10.0f, 10.0f);
            break;
        case 1:
            stepValue((f32 *)(gBodySimRod + 0x144), arg1, FALSE, -10.0f, 10.0f);
            break;
        case 2:
            stepValue((f32 *)(gBodySimRod + 0x148), arg1, FALSE, -10.0f, 10.0f);
            break;
        }
    } else {
        if (flags & INPUT_BUTTON_UP) {
            arg0 -= 1;
        } else if (flags & INPUT_BUTTON_DOWN) {
            arg0 += 1;
        }
    }

    return arg0;
}

// .text:0x0001E28C size:0x4
void bodySim_drawSpinParams(void) {
    return;
}

// .text:0x0001DE60 size:0x42C
s32 bodySim_editForce(s32 arg0, u16 arg1, u32 arg2, u16 flags) {
    if ((s16)arg0 < 0 || (s16)arg0 >= 4) {
        return arg0;
    }

    if (flags & INPUT_BUTTON_LEFT) {
        switch ((s16)arg0) {
        case 0:
            stepValue(&gBodySimForce[0], arg1, TRUE, 0.0f, 1.0f);
            break;
        case 1:
            stepValue(&gBodySimForce[1], arg1, TRUE, -10.0f, 10.0f);
            break;
        case 2:
            stepValue(&gBodySimForce[2], arg1, TRUE, -10.0f, 10.0f);
            break;
        case 3:
            stepValue(&gBodySimForce[3], arg1, TRUE, -10.0f, 10.0f);
            break;
        }
    } else if (flags & INPUT_BUTTON_RIGHT) {
        switch ((s16)arg0) {
        case 0:
            stepValue(&gBodySimForce[0], arg1, FALSE, 0.0f, 1.0f);
            break;
        case 1:
            stepValue(&gBodySimForce[1], arg1, FALSE, -10.0f, 10.0f);
            break;
        case 2:
            stepValue(&gBodySimForce[2], arg1, FALSE, -10.0f, 10.0f);
            break;
        case 3:
            stepValue(&gBodySimForce[3], arg1, FALSE, -10.0f, 10.0f);
            break;
        }
    } else {
        if (flags & INPUT_BUTTON_UP) {
            arg0 -= 1;
        } else if (flags & INPUT_BUTTON_DOWN) {
            arg0 += 1;
        }
    }

    return arg0;
}

// .text:0x0001DE5C size:0x4
void bodySim_drawForceParams(void) {
    return;
}

// .text:0x0001DE50 size:0xC
f32 bodySim_getForcePoint(void) {
    return gBodySimForce[0];
}

// .text:0x0001DE40 size:0x10
f32 bodySim_getForceX(void) {
    return gBodySimForce[1];
}

// .text:0x0001DE30 size:0x10
f32 bodySim_getForceY(void) {
    return gBodySimForce[2];
}

// .text:0x0001DE20 size:0x10
f32 bodySim_getForceZ(void) {
    return gBodySimForce[3];
}

// .text:0x0001DE14 size:0xC
void bodySim_setForcePoint(f32 arg0) {
    gBodySimForce[0] = arg0;
}

// .text:0x0001DE04 size:0x10
void bodySim_setForceX(f32 arg0) {
    gBodySimForce[1] = arg0;
}

// .text:0x0001DDF4 size:0x10
void bodySim_setForceY(f32 arg0) {
    gBodySimForce[2] = arg0;
}

// .text:0x0001DDE4 size:0x10
void bodySim_setForceZ(f32 arg0) {
    gBodySimForce[3] = arg0;
}

// .text:0x0001DD94 size:0x50
void bodySim_applyForce(void) {
    f32 v[3];

    v[0] = gBodySimForce[1];
    v[1] = gBodySimForce[2];
    v[2] = gBodySimForce[3];
    rodApplyForce(gBodySimRod, v, gBodySimForce[0]);
}

// .text:0x0001DD48 size:0x4C
f32 stepClampedValue(u16 flags, BOOL neg, f32 value, f32 opt1, f32 def, f32 opt2, f32 lo, f32 hi) {
    f32 offset = def;

    if (flags & INPUT_TRIGGER_L) {
        offset = opt1;
    } else if (flags & INPUT_TRIGGER_R) {
        offset = opt2;
    }

    if (neg) {
        offset = -offset;
    }

    value += offset;
    if (value < lo) {
        value = lo;
    }

    if (value > hi) {
        value = hi;
    }

    return value;
}

// .text:0x0001DCE4 size:0x64
void tileAnim_load(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    *(void **)((u8 *)item + 0x14) = ARAMTransfer(TileAnimStadiumFiles_debug, 0, 0, 0);
    currentDrawingItem->func = tileAnim_setup;
}

// .text:0x0001DA54 size:0x290
void tileAnim_setup(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    if (lbl_803C6CF8.cancel.bytes[1] != 1) {
        return;
    }

    {
        u8 *hdr = *(u8 **)((u8 *)item + 0x14);
        u32 size;

        *(void **)((u8 *)item + 0x18) = hdr + *(u32 *)(hdr + 0x14);
        convertTextureHeader(*(void **)((u8 *)item + 0x18));

        *(u16 *)((u8 *)item + 0x28) = 2;
        *(u16 *)((u8 *)item + 0x1c) = 3;
        *(u16 *)((u8 *)item + 0x1e) = 0;
        *(u16 *)((u8 *)item + 0x22) = 3;
        *(u16 *)((u8 *)item + 0x20) = 3;
        *(u16 *)((u8 *)item + 0x24) = 0;
        *(u16 *)((u8 *)item + 0x26) = 0;

        *(void **)((u8 *)item + 0x2c) = _OSAllocFromHeap(0x20, 0x20);
        memcpy(*(void **)((u8 *)item + 0x2c), *(u8 **)((u8 *)item + 0x18) + 0x44, 0x20);

#define INFO (*(u8 **)((u8 *)item + 0x2c))
        if (*(u32 *)(INFO + 0x4) != 0) {
            switch (INFO[0x1a]) {
            case 0:
            case 1:
            case 2:
                size = *(u16 *)(INFO + 0x18) * 2;
                *(void **)(INFO + 0x4) = _OSAllocFromHeap(0x20, size);
                memcpy(*(void **)(INFO + 0x4), *(void **)(*(u8 **)((u8 *)item + 0x18) + 0x48), size);
                break;
            }

            DCStoreRangeNoSync(*(void **)(INFO + 0x4), size);

            switch (INFO[0x17]) {
            case 8:
                size = (((*(u16 *)(INFO + 0xa) + 7) / 8) * 8) * (((*(u16 *)(INFO + 0x8) + 7) / 8) * 8);
                break;
            case 9:
                size = (((*(u16 *)(INFO + 0xa) + 7) / 8) * 8) * (((*(u16 *)(INFO + 0x8) + 3) / 4) * 4);
                break;
            default:
                setMemoryStackLo(*(void **)(lbl_80366158 + 0x8));
                currentDrawingItem->currentDrawingItem->state = 1;
                removeCurrentDrawingItem();
                return;
            }
        } else {
            switch (INFO[0x17]) {
            case 0xe:
                size = (((*(u16 *)(INFO + 0xa) + 7) / 8) * 8) * (((*(u16 *)(INFO + 0x8) + 7) / 8) * 8);
                break;
            default:
                setMemoryStackLo(*(void **)(lbl_80366158 + 0x8));
                currentDrawingItem->currentDrawingItem->state = 1;
                removeCurrentDrawingItem();
                return;
            }
        }

        *(void **)(INFO + 0x0) = _OSAllocFromHeap(0x20, size);
        memcpy(*(void **)(INFO + 0x0), *(void **)(*(u8 **)((u8 *)item + 0x18) + 0x44), size);
        DCStoreRangeNoSync(*(void **)(INFO + 0x0), size);
#undef INFO
        PPCSync();

        currentDrawingItem->func = tileAnim_update;
    }
}

// .text:0x0001D944 size:0x110
void tileAnim_update(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    u16 mod;

    if (g_PadInput[0].trg & INPUT_BUTTON_B) {
        setMemoryStackLo(*(void **)(lbl_80366158 + 0x8));
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        return;
    }

    if (--(*(u16 *)((u8 *)item + 0x20)) == 0) {
        *(u16 *)((u8 *)item + 0x20) = *(u16 *)((u8 *)item + 0x22);
        mod = (*(u16 *)((u8 *)item + 0x1e) + 1) % *(u16 *)((u8 *)item + 0x1c);
        *(u16 *)((u8 *)item + 0x1e) = mod;
    }

    gTileAnimDraw[drawBufferIndex]._0C = (u8 *)(*(void **)((u8 *)item + 0x18)) +
        ((*(u16 *)((u8 *)item + 0x28) + *(u16 *)((u8 *)item + 0x1e)) << 5) + 4;
    gTileAnimDraw[drawBufferIndex]._14 = *(u16 *)((u8 *)item + 0x24);
    gTileAnimDraw[drawBufferIndex]._16 = *(u16 *)((u8 *)item + 0x26);
    gTileAnimDraw[drawBufferIndex]._18 = 1;
    gTileAnimDraw[drawBufferIndex]._10 = gTileAnimMap;
    gTileAnimDraw[drawBufferIndex]._08 = *(u32 *)((u8 *)item + 0x2c);
    addDrawCallback(0, &gTileAnimDraw[drawBufferIndex]);
}

// .text:0x0001D694 size:0x2B0
void tileAnim_draw(void *arg0) {
    u8 *base = arg0;

    if (*(base + 0x18) != 0) {
        tileAnim_copyTiles(*(void **)(base + 0xc), *(u8 **)(base + 0x8), *(u8 **)(base + 0x10), 32, 64);
    }

    {
        /* The original declares the projection as a 3x4 Mtx, so C_MTXOrtho's
           4x4 result overruns it by one row; the frame layout depends on it. */
        Mtx mtx;
        Mtx mtx2;

        C_MTXOrtho(mtx, 0.0f, 448.0f, 0.0f, 640.0f, 0.0f, 1.0f);
        PSMTXIdentity(mtx2);
        GXSetProjection(mtx, GX_ORTHOGRAPHIC);
        GXLoadPosMtxImm(mtx2, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        gOz_GXSetTexture(GX_MODULATE, 0, FALSE);
        SetDisplayStateTexture(*(void **)(base + 0x8), 0, 0);

        GXBegin(GX_QUADS, GX_VTXFMT0, 4);

        GXPosition3f32(0.0f, 0.0f, -0.5f);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2u16(0, 0);

        GXPosition3f32(0.0f, (f32)(*(u16 *)(*(u8 **)(base + 0x8) + 0x8)), -0.5f);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2u16(0, 1);

        GXPosition3f32((f32)(*(u16 *)(*(u8 **)(base + 0x8) + 0xa)), (f32)(*(u16 *)(*(u8 **)(base + 0x8) + 0x8)), -0.5f);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2u16(1, 1);

        GXPosition3f32((f32)(*(u16 *)(*(u8 **)(base + 0x8) + 0xa)), 0.0f, -0.5f);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2u16(1, 0);
    }
}


// .text:0x0001D590 size:0x104
void tileAnim_copyTiles(void *src, u8 *tex, u8 *map, s32 w, s32 h) {
    s32 i;
    s32 j;
    s32 cols;
    s32 rows;

    memset(*(void **)tex, 0, *(u16 *)(tex + 0xa) * *(u16 *)(tex + 0x8));

    cols = *(u16 *)(tex + 0x8) / h;
    rows = *(u16 *)(tex + 0xa) / w;

    for (i = 0; i < cols; i++) {
        for (j = 0; j < rows; j++) {
            if (j & drawBufferIndex) {
                copyTextureRect(src, tex, w * (map[i * rows + j] % rows), h * (map[i * rows + j] / rows), w, h, j * w, i * h);
            }
        }
    }

    DCStoreRange(*(void **)tex, *(u16 *)(tex + 0xa) * *(u16 *)(tex + 0x8));
}
