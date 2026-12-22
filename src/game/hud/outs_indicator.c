#include "game/hud/outs_indicator.h"
#include "game/hud/hud_gauges.h"
#define SQRT2_LINKAGE static
#include "game/UnknownHomes_Game.h"
#include "game/hud/match_hud_state.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x8003649c.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034cec.h"
#define REP_HEADER_DATA_FN getRepHeaderData_outsIndicator
#include "header_rep_data.h"

extern UIRecordDescriptor outsIndicatorRecords[];

static const f32 lbl_3_rodata_1660 = 56.0f;

typedef struct OutIndicatorScene {
    u8 _00[0x14];
    u16 firstHandle;
    u16 handleCount;
    u16 frameCount;
    u8 _1A[2];
    u16 shownOuts;
} OutIndicatorScene;

#define OUT_RECORD(scene, i) (*(UIRecord**)((u8*)graphicsRelatedArray + (((scene)->firstHandle + (i)) << 3)))

// .text:0x000912B4 size:0x188 mapped:0x806D0348
void outsIndicator_init(void) {
    OutIndicatorScene* scene = (OutIndicatorScene*)currentDrawingItem;
    int outs;
    int i;
    int state;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, outsIndicatorRecords);
    scene->shownOuts = 9;
    OUT_RECORD(scene, 1)->frame = 0;
    OUT_RECORD(scene, 2)->frame = 1 << 16;

    outs = g_BallsStrikesOuts.outs;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        outs = g_Minigame.toyField_maxOuts - g_Minigame.toyField_outsRemaining;
    }
    for (i = 0; i < 2; i++) {
        state = BALL_STRIKE_OUT_LIGHT_OFF;
        if (scene->shownOuts == outs) {
            continue;
        }
        if (outs >= i + 1) {
            state = BALL_STRIKE_OUT_LIGHT_OUT_ON;
        }
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, i + 1, i + 1, US_JP(0x107, 0x101), state);
    }
    scene->shownOuts = outs;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        OUT_RECORD(scene, 0)->pos.y = lbl_3_rodata_1660;
        OUT_RECORD(scene, 1)->pos.y = lbl_3_rodata_1660;
        OUT_RECORD(scene, 2)->pos.y = lbl_3_rodata_1660;
    }
    scene->frameCount = 0;
    currentDrawingItem->func = outsIndicator_update;
}

// .text:0x000911A8 size:0x10C
void outsIndicator_update(void) {
    DrawingSceneStruct *cur = currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
        g_MatchHudState[MATCH_HUD_LIVE_BALL_SHOWN] = 0;
        removeGraphicsElementFromScene(cur);
        removeCurrentDrawingItem();
    } else {
        s32 total;
        s32 i;

        ((OutIndicatorScene*)cur)->frameCount += 1;
        total = g_BallsStrikesOuts.outs;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            total = g_Minigame.toyField_maxOuts - g_Minigame.toyField_outsRemaining;
        }
        for (i = 0; i < 2; i++) {
            s32 state = BALL_STRIKE_OUT_LIGHT_OFF;

            if (((OutIndicatorScene*)cur)->shownOuts != total) {
                if (total >= i + 1) {
                    state = BALL_STRIKE_OUT_LIGHT_OUT_ON;
                }
                setUIPartTextureFromElement(cur, i + 1, i + 1, US_JP(0x107, 0x101), state);
            }
        }
        ((OutIndicatorScene*)cur)->shownOuts = total;
    }
}

// .text:0x000910F4 size:0xB4
void outsIndicator_setLamps(DrawingSceneStruct *node) {
    s32 i;
    s32 total = g_BallsStrikesOuts.outs;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        total = g_Minigame.toyField_maxOuts - g_Minigame.toyField_outsRemaining;
    }
    for (i = 0; i < 2; i++) {
        s32 state = BALL_STRIKE_OUT_LIGHT_OFF;

        if (((OutIndicatorScene*)node)->shownOuts != total) {
            if (total >= i + 1) {
                state = BALL_STRIKE_OUT_LIGHT_OUT_ON;
            }
            setUIPartTextureFromElement(node, i + 1, i + 1, US_JP(0x107, 0x101), state);
        }
    }
    ((OutIndicatorScene*)node)->shownOuts = total;
}
