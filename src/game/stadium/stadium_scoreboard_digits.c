#define SQRT2_LINKAGE static
#include "game/stadium/stadium_scoreboard_digits.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "main/graphics/camera_projection.h"
#include "main/graphics/File_0x80052734.h"
#include "main/system/scene_task_list.h"
#include "Dolphin/gx.h"
#include "Dolphin/stl.h"
#define REP_HEADER_DATA_FN getRepHeaderData_stadiumScoreboardDigits
#include "header_rep_data.h"
#include "HugeAnimStruct.h"

#if VERSION >= VERSION_US
void animateScoreBoardCheck(void* texture, int subTexture);
#else
void animateScoreBoardCheck(void);
#endif
void fn_3_16E328(void);
void fn_3_16E2FC(void* texture, int subTexture);
void scoreboardDigits_draw(void);
void scoreboardDigits_updateValues(void);
void animateScoreBoard(void);
void fn_3_16DB6C(u8 digit);
void scoreboardDigits_setupGX(void);

f32 lbl_3_data_2A448[4][3] = {
    {0.0f, 0.0f, 101.785f},
    {1.8f, 0.0f, 101.785f},
    {1.8f, 2.28f, 101.785f},
    {0.0f, 2.28f, 101.785f},
};
f32 lbl_3_data_2A478[4][2] = {
    {0.0f, 0.0f},
    {0.09765625f, 0.0f},
    {0.09765625f, 1.0f},
    {0.0f, 1.0f},
};
extern void fn_80033B58(void*, int, int, int);
extern void addDrawCallback(int, void*);
extern u8 drawBufferIndex;
void* lbl_3_data_2A498[2][2] = {
    {0, (void*)scoreboardDigits_draw},
    {0, (void*)scoreboardDigits_draw},
};

static s32 scoreboardDigitValues[9];
static u8 lbl_3_bss_D6EC;
static s32 objOrTextureCount;
static void* lbl_3_bss_D6E4;
static u8 lbl_3_bss_D6E0;

// .text:0x0016E338 size:0x6C mapped:0x807AD3CC
#if VERSION >= VERSION_US
void animateScoreBoardCheck(void* texture, int subTexture) {
    if (texture != NULL && (int)*(u16*)texture - 1 >= subTexture) {
        lbl_3_bss_D6E4 = texture;
        objOrTextureCount = subTexture;
        lbl_3_bss_D6EC = FALSE;
        memset(scoreboardDigitValues, 0, 0x18);
        insertSceneTask(animateScoreBoard, 5);
    }
}
#else
void animateScoreBoardCheck(void) {
    lbl_3_bss_D6EC = FALSE;
    memset(scoreboardDigitValues, 0, 0x18);
    insertSceneTask(animateScoreBoard, 5);
}
#endif

// .text:0x0016E328 size:0x10 mapped:0x807AD3BC
void fn_3_16E328(void) {
    lbl_3_bss_D6EC = TRUE;
}

// .text:0x0016E2FC size:0x2C mapped:0x807AD390
void fn_3_16E2FC(void* texture, int subTexture) {
    if (texture == NULL) {
        return;
    }
    if ((int)*(u16*)texture - 1 < subTexture) {
        return;
    }
    lbl_3_bss_D6E4 = texture;
    objOrTextureCount = subTexture;
}

// .text:0x0016E1EC size:0x110 mapped:0x807AD280
void animateScoreBoard(void) {
    if (lbl_3_bss_D6EC | (hugeAnimStruct._3088 == FALSE) | (*(u32*)&lbl_3_bss_D6E4 == 0)) {
        lbl_3_bss_D6E4 = NULL;
        objOrTextureCount = -1;
        lbl_3_bss_D6EC = FALSE;
        removeCurrentDrawingItem();
    }
    if ((g_GameLogic.gameStatus != GAME_STATUS_HOMERUN_END) &
        (g_GameLogic.gameStatus != GAME_STATUS_HOMERUN_LAP)) {
        scoreboardDigits_updateValues();
    }
    addDrawCallback(1, lbl_3_data_2A498[drawBufferIndex]);
}

// .text:0x0016E1A0 size:0x4C mapped:0x807AD234
void scoreboardDigits_updateValues(void) {
    scoreboardDigitValues[0] = g_Scores.scores[1].total;
    scoreboardDigitValues[1] = g_Scores.scores[0].total;
    scoreboardDigitValues[2] = g_Scores.Inning;
    scoreboardDigitValues[3] = g_BallsStrikesOuts.strikes;
    scoreboardDigitValues[4] = g_BallsStrikesOuts.balls;
    scoreboardDigitValues[5] = g_BallsStrikesOuts.outs;
}

// .text:0x0016DFC4 size:0x1DC mapped:0x807AD058
void scoreboardDigits_draw(void) {
    u32 i;
    scoreboardDigits_setupGX();
    for (i = 0; i < 6; i++) {
        fn_3_16DB6C(i);
    }
}

// .text:0x0016DB6C size:0x458 mapped:0x807ACC00
void fn_3_16DB6C(u8 digit) {
    f32 x;
    f32 y;
    int value;
    int tens;

    switch (digit) {
    case 0:
        x = -15.438f;
        y = -12.96f;
        value = scoreboardDigitValues[0];
        break;
    case 1:
        x = -10.878f;
        y = -12.96f;
        value = scoreboardDigitValues[2];
        break;
    case 2:
        x = -6.318f;
        y = -12.96f;
        value = scoreboardDigitValues[1];
        break;
    case 3:
        x = -15.438f;
        y = -9.0f;
        value = scoreboardDigitValues[4];
        break;
    case 4:
        x = -10.878f;
        y = -9.0f;
        value = scoreboardDigitValues[3];
        break;
    case 5:
        x = -6.318f;
        y = -9.0f;
        value = scoreboardDigitValues[5];
        break;
    default:
        return;
    }
    tens = (value % 100) / 10;
    if (tens != 0) {
        scoreboardDigits_drawDigit(tens, x, y);
    }
    x += 1.8f;
    scoreboardDigits_drawDigit(value % 10, x, y);
}

// .text:0x0016D9B0 size:0x1BC mapped:0x807ACA44
void scoreboardDigits_setupGX(void) {
    GXSetZMode(GX_ENABLE, GX_LEQUAL, GX_DISABLE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_DISABLE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_DISABLE, GX_TEVPREV);
    GXLoadPosMtxImm(getCameraByMode(returnsCurrentMode())->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetProjection(getCameraByMode(returnsCurrentMode())->proj, GX_PERSPECTIVE);
    fn_80033B58(lbl_3_bss_D6E4, objOrTextureCount, 0, 0);
}

// .text:0x0016D810 size:0x1A0 mapped:0x807AC8A4
void scoreboardDigits_drawDigit(int digit, f32 x, f32 y) {
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    f32 u = 50.0f * digit / 512.0f;
    int i;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        GXPosition3f32(x + lbl_3_data_2A448[i][0], y + lbl_3_data_2A448[i][1], lbl_3_data_2A448[i][2]);
        GXColor1u32(*(u32*)&color);
        GXTexCoord2f32(u + lbl_3_data_2A478[i][0], lbl_3_data_2A478[i][1]);
    }
    GXEnd();
}
