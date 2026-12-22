#define SQRT2_LINKAGE static
#include "game/hud/toyfield_score_update.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/hud/outs_indicator.h"
#include "game/hud/hud_scoreboard.h"
#include "game/hud/match_hud_state.h"
#include "main/system/scene_task_list.h"
#define REP_HEADER_DATA_FN getRepHeaderData_toyfieldScoreUpdate
#include "header_rep_data.h"

extern void toyfield_offScreenCharacterImage_loadFn(void);

// .text:0x0009143C size:0xE4 mapped:0x806D04D0
void hud_ScoreUpdate_ToyFieldOffScreenPlayers(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && animRelated[MATCH_HUD_LIVE_BALL_SHOWN] == 0) {
        animRelated[MATCH_HUD_LIVE_BALL_SHOWN] = 1;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
            insertSceneTask(outsIndicator_init, 2);
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            insertSceneTask(toyfield_offScreenCharacterImage_loadFn, 2);
        }
    }
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE && animRelated[MATCH_HUD_RUN_SCORED] != 0) {
        if (animRelated[MATCH_HUD_SCORE_POPUP] == 0) {
            insertSceneTask(graphics_ShowScoreUpdateOnRBI_initial, 2);
        } else {
            animRelated[MATCH_HUD_SCORE_POPUP] = 2;
        }
    }
}
