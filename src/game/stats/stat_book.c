#define SQRT2_LINKAGE static
#include "game/stats/stat_book.h"
#include "game/match_setup/match_end.h"
#include "game/stats/result_stats.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x80034e20.h"
#include "main/system/scene_task_list.h"
#include "main/system/video_rate.h"
#include "main/ui/File_0x800363d8.h"
#define REP_HEADER_DATA_FN getRepHeaderData_statBook
#include "header_rep_data.h"
#include "game/match_setup/pause_menu.h"
#include "game/math/saturating_increment.h"
#include "game/hud/match_hud_state.h"

extern u8 lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM][4];

// Number formats for drawBookNumbers (its `type` argument)
typedef enum _STAT_BOOK_NUMBER_FORMAT {
    STAT_BOOK_FORMAT_TWO_DIGIT = 2,      // whole number capped at 99 (only the type == 2 check; no caller passes it)
    STAT_BOOK_FORMAT_INTEGER = 3,        // whole number, capped at 999 (the default for most counts)
    STAT_BOOK_FORMAT_BLANK_SHORT = 0x15, // value is not used: the callers pass 0 for an empty row
    STAT_BOOK_FORMAT_BLANK_LONG = 0x16,  // value is not used: the callers pass 0 for an empty row
    STAT_BOOK_FORMAT_AVERAGE = 10,       // value is the batting average times 1000, drawn as .xxx
    STAT_BOOK_FORMAT_ERA = 11,           // value is the ERA times 100, capped at 9999
    STAT_BOOK_FORMAT_INNINGS = 12,       // value is outs: whole innings and thirds. Nothing in the game passes it
} STAT_BOOK_NUMBER_FORMAT;

#define STAT_BOOK_VISIBLE_ROWS 5 // batting order slots shown at once; scrollIndex moves the window

// scene->state in statBook_update (the stat book only; the MVP scoreboard uses the field as a frame counter)
typedef enum _STAT_BOOK_STATE {
    STAT_BOOK_STATE_START = 0,           // runs once, then moves to OPENING
    STAT_BOOK_STATE_OPENING = 1,         // sprites settle, after 30 frames moves to IDLE
    STAT_BOOK_STATE_IDLE = 2,            // page is up: waits for a team, page, or scroll change, or a close
    STAT_BOOK_STATE_LOGO_FADE_OUT = 3,   // team change: logo fades out
    STAT_BOOK_STATE_LOGO_FADE_IN = 4,    // team change: new team's logo and stats, then fades in
    STAT_BOOK_STATE_STATS_FADE_OUT = 5,  // batting/pitching change: columns fade out
    STAT_BOOK_STATE_STATS_FADE_IN = 6,   // batting/pitching change: new columns fade in
    STAT_BOOK_STATE_SCROLL_OUT = 7,      // scroll: rows fade out
    STAT_BOOK_STATE_SCROLL_IN = 8,       // scroll: rows fade in with the new lineup slots
    STAT_BOOK_STATE_CLOSING = 9,         // rows and columns close, then the scene is removed
} STAT_BOOK_STATE;

UIRecordDescriptor gameEndSceneRecords[2] = {
    {0x0000, US_JP(0x00BE, 0x00B8), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x00, 0x08, UI_NO_PARENT, 0x02, 0.0f, 0, 1, 0x0000},
    {UI_DESC_END}
};

UIRecordDescriptor mvpScoreboardRecords[6] = {
    {0x0000, 0x0000, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x07, UI_NO_PARENT, 0x01, 0.0f, 0, 1, 0x0000},
    {0x0000, 0x000F, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x00, 0x07, 0x0000, 0x01, 0.0f, 0, 1, 0x0001},
    {0x0000, 0x000D, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x00, 0x07, 0x0000, 0x01, 0.0f, 0, 1, 0x0000},
    {0x0000, US_JP(0x00CB, 0x00C5), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x07, UI_NO_PARENT, 0x02, 0.0f, 0, 1, 0x0000},
    {0x0000, US_JP(0x00CF, 0x00C9), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, UI_NO_PARENT, 0x02, 0.0f, 0, 1, 0x0000},
    {UI_DESC_END}
};

UIRecordDescriptor statBookRecords[59] = {
    {0x0000, 0x000A, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x07, UI_NO_PARENT, 0x0C, 0.0f, 0, 1, 0x0000},
    {0x0000, 0x000B, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x07, 0x0000, 0x0C, 0.0f, 0, 1, 0x0000},
    {0x0000, 0x000C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0031},
    {0x0000, 0x000C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0030},
    {0x0000, 0x000C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x002F},
    {0x0000, 0x000C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x002E},
    {0x0000, 0x000C, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x002D},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0024},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0023},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0022},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0021},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0020},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x001F},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x001E},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x001D},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x001C},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x001B},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x001A},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0019},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0018},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0017},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0016},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0015},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0014},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0013},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0012},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0011},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0010},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x000F},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x000E},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x000D},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x000C},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x000B},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x000A},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0009},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0008},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0007},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0006},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0005},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0004},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0003},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0002},
    {0x0000, 0x0018, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0001},
    {0x0000, 0x000E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x002A},
    {0x0000, 0x000E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0029},
    {0x0000, 0x000E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0028},
    {0x0000, 0x000E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0027},
    {0x0000, 0x000E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0026},
    {0x0000, 0x000E, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x0025},
    {0x0000, 0x0004, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x002C},
    {0x0000, 0x0005, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, 0x0000, 0x0C, 0.0f, 0, 1, 0x002B},
    {0x0000, 0x0001, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, UI_NO_PARENT, 0x0C, 0.0f, 0, 1, 0x0000},
    {0x0000, 0x001B, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, UI_NO_PARENT, 0x0C, 0.0f, 0, 1, 0x0000},
    {0x0000, 0x0007, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, UI_NO_PARENT, 0x0C, 0.0f, 0, 1, 0x0000},
    {0x0000, 0x0006, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, UI_NO_PARENT, 0x0C, 0.0f, 0, 1, 0x0000},
    {0x0000, 0x0000, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x00, 0x06, 0x0036, 0x0F, 0.0f, 0, 1, 0x0000},
    {0x0000, 0x0000, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x00, 0x06, 0x0036, 0x10, 0.0f, 0, 1, 0x0000},
    {0x0000, 0x0002, { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x06, UI_NO_PARENT, 0x0C, 0.0f, 0, 1, 0x0000},
    {UI_DESC_END}
};

u8 statBookColumnIconFrames[2][6] = {
    {0x00, 0x01, 0x02, 0x03, 0x04, 0x05},
    {0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B},
};

u8 statBookRowCloseFrames[8] = {0x05, 0x07, 0x09, 0x0B, 0x0D, 0x0F, 0x00, 0x00};

struct {
    UIRecordDescriptor rec[2];
    u32 tail;
} mvpBannerRecords = {
    {
        {0x0000, US_JP(0x00BF, 0x00B9), { 0.0f, 0.0f }, 0xFFFFFFFF, 0x01, 0x08, UI_NO_PARENT, 0x02, 0.0f, 0, 1, 0x0000},
        {UI_DESC_END}
    },
    0,
};
extern u8 teamLogoElements[][2];

void clearUITextureOverrides(void* scene);
void messageBox_init(void);
void manageScoreboardGraphic(void);

#define REC(scene, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i)].object)
#define REC_AT(scene, i, off) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i) + (off)].object)

// .text:0x0015F410 size:0x164 mapped:0x8079E4A4
void animateMVP_GameEnd(void) {
    if (g_GameLogic.gameStatusStep >= MVP_END_GAME_STEP_START) {
        if (g_GameLogic.gameStatusStep == MVP_END_GAME_STEP_START) {
            g_MatchHudState[MATCH_HUD_SCOREBOARD_INNING] = g_Scores.Inning;
            g_MatchHudState[MATCH_HUD_SCOREBOARD_HALF_INNING] = g_Scores.halfInning;
            insertSceneTask(gameEndScene_init, 2);
        }
        if (g_GameLogic.gameStatusStep == MVP_END_GAME_STEP_MVP_BANNER && g_GameLogic.framesInGameStatus_copy == 1) {
            insertSceneTask(mvpBanner_init, 2);
        }
        if (g_GameLogic.gameStatusStep == MVP_END_GAME_STEP_SCOREBOARD) {
            if (g_GameLogic.framesInGameStatus_copy == 1) {
                if (pauseControl.side == 0 && g_GameLogic.endGameScreenShown != 0) {
                    insertSceneTask(manageScoreboardGraphic, 2);
                    insertSceneTask(mvpScoreboard_init, 2);
                    g_GameLogic.endGameScreenShown = 0;
                } else if (g_GameLogic.endGameScreenShown != 1) {
                    insertSceneTask(statBook_init, 2);
                    g_GameLogic.endGameScreenShown = 1;
                }
            }
        } else if (g_GameLogic.gameStatusStep == MVP_END_GAME_STEP_MESSAGE_BOX) {
            if (g_GameLogic.framesInGameStatus_copy == 1) {
                insertSceneTask(messageBox_init, 2);
            }
        }
    }
}

// .text:0x0015F3C4 size:0x4C mapped:0x8079E458
void gameEndScene_init(void) {
    addGraphicsElementToScene(currentDrawingItem, gameEndSceneRecords);
    currentDrawingItem->func = gameEndScene_update;
}

// .text:0x0015F380 size:0x44 mapped:0x8079E414
void gameEndScene_update(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    if (g_GameLogic.gameStatusStep == MVP_END_GAME_STEP_DONE) {
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
    }
}

// .text:0x0015F220 size:0x160 mapped:0x8079E2B4
void mvpScoreboard_init(void) {
    StatBookScene* scene = (StatBookScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, mvpScoreboardRecords);
    if (g_d_GameSettings.exhibitionMatchInd == 0) {
        REC(scene, 1)->elementIndex = 0xE;
    }
    if (StatsScreenScores.mvpKind == MVP_KIND_TIE) {
        REC(scene, 3)->elementIndex = US_JP(0xCC, 0xC6);
        REC(scene, 4)->elementIndex = US_JP(0xD0, 0xCA);
    } else if (StatsScreenScores.mvpKind == MVP_KIND_LOST) {
        REC(scene, 3)->elementIndex = US_JP(0xCD, 0xC7);
        REC(scene, 4)->elementIndex = US_JP(0xD1, 0xCB);
    }
    if (g_d_GameSettings.exhibitionMatchInd == 0 && g_GameLogic.playOverFadeOutStarted >= 0) {
        REC(scene, 1)->elementIndex = 0x10;
    }
    scene->state = 0;
    currentDrawingItem->func = mvpScoreboard_update;
}

// .text:0x0015F088 size:0x198 mapped:0x8079E11C
void mvpScoreboard_update(void) {
    // Kept gotos: a return at each place copies the removal calls.
    StatBookScene* scene = (StatBookScene*)currentDrawingItem;

    if (g_GameLogic.gameStatusStep == MVP_END_GAME_STEP_DONE) {
        goto remove;
    }
    if (pauseControl.cursor == 0) {
        REC(scene, 1)->playMode = UI_PLAY_FORWARD;
        REC(scene, 2)->playMode = UI_PLAY_BACKWARD;
        if ((REC(scene, 2)->frame >> 16) > 10) {
            REC(scene, 2)->frame = 10 << 16;
        }
    } else {
        REC(scene, 1)->playMode = UI_PLAY_BACKWARD;
        if ((REC(scene, 1)->frame >> 16) > 10) {
            REC(scene, 1)->frame = 10 << 16;
        }
        REC(scene, 2)->playMode = UI_PLAY_FORWARD;
    }
    if (g_MatchHudState[MATCH_HUD_SCOREBOARD_CLOSE] != 0) {
        REC(scene, 0)->playMode = UI_PLAY_BACKWARD;
        REC(scene, 3)->playMode = UI_PLAY_BACKWARD;
        REC(scene, 4)->flags &= ~UI_FLAG_VISIBLE;
        scene->state++;
        if (scene->state >= FRAMES(45)) {
            goto remove;
        }
    }
    return;
remove:
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

// .text:0x0015EE2C size:0x25C mapped:0x8079DEC0
void statBook_init(void) {
    StatBookScene* scene = (StatBookScene*)currentDrawingItem;
    int team;
    int i;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, statBookRecords);
    REC(scene, 55)->elementIndex = teamLogoElements[g_GameLogic.logo[0].captain][0];
    REC(scene, 56)->elementIndex = teamLogoElements[g_GameLogic.logo[1].captain][0];
    REC(scene, 55)->frame = g_GameLogic.logo[0].variationID << 16;
    REC(scene, 56)->frame = g_GameLogic.logo[1].variationID << 16;
    if (g_GameLogic.scoreBook_teamDisplayed == 0) {
        REC(scene, 56)->flags &= ~UI_FLAG_VISIBLE;
    } else {
        REC(scene, 55)->flags &= ~UI_FLAG_VISIBLE;
    }
    team = g_GameLogic.homeTeamInd ^ g_GameLogic.scoreBook_teamDisplayed;
    if (g_GameLogic.teamIsCPU[team] != 0) {
        overrideUIPartTexture(scene, 0x39, 1, 3, g_GameLogic.teamPort[team] + 4);
    } else {
        overrideUIPartTexture(scene, 0x39, 1, 3, g_GameLogic.teamPort[team]);
    }
    for (i = 0; i < 6; i++) {
        overrideUIPartTexture(scene, i + 0x2B, 1, 0xF, statBookColumnIconFrames[g_GameLogic.scoreBook_batter_pitcherStatsDisplayed][i]);
    }
    if (g_GameLogic.scoreBook_batter_pitcherStatsDisplayed == 0) {
        REC(scene, 53)->frame = 5 << 16;
    } else {
        REC(scene, 53)->frame = 0x33 << 16;
    }
    g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 0;
    scene->timer = 0;
    scene->state = STAT_BOOK_STATE_START;
    scene->teamDisplayed = g_GameLogic.scoreBook_teamDisplayed;
    scene->statsDisplayed = g_GameLogic.scoreBook_batter_pitcherStatsDisplayed;
    scene->scrollIndex = g_GameLogic.scoreBook_scrollIndex;
    compileStatsForBook(scene);
    currentDrawingItem->func = statBook_update;
}

// .text:0x0015DB44 size:0x12E8 mapped:0x8079CBD8
void statBook_update(void) {
    // Kept gotos: a return at each place copies the removal calls.
    StatBookScene* scene = (StatBookScene*)currentDrawingItem;
    s32 i;
    BOOL transitionDone;
    int j;
    UIRecord* sprite;

    SATURATING_INCREMENT_U16(scene->timer);
    transitionDone = FALSE;
    g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 0;
    if (g_GameLogic.gameStatusStep == MVP_END_GAME_STEP_DONE) {
        goto remove;
    }

    if (scene->state == STAT_BOOK_STATE_START) {
        g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
        scene->state++;
    } else if (scene->state == STAT_BOOK_STATE_OPENING) {
        g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
        if (scene->statsDisplayed == 0) {
            sprite = REC(scene, 49);
            if ((sprite->frame >> 16) >= 10) {
                sprite->playMode = UI_PLAY_STOP;
            }
            sprite = REC(scene, 50);
            if ((sprite->frame >> 16) >= 5) {
                sprite->playMode = UI_PLAY_STOP;
            }
        } else {
            sprite = REC(scene, 49);
            if ((sprite->frame >> 16) >= 5) {
                sprite->playMode = UI_PLAY_STOP;
            }
            sprite = REC(scene, 50);
            if ((sprite->frame >> 16) >= 10) {
                sprite->playMode = UI_PLAY_STOP;
            }
        }
        sprite = REC(scene, 54);
        if ((sprite->frame >> 16) >= 10) {
            sprite->playMode = UI_PLAY_STOP;
        }
        if (scene->timer >= 30) {
            REC(scene, 0)->playMode = UI_PLAY_STOP;
            scene->state++;
        }
    } else if (scene->state == STAT_BOOK_STATE_IDLE) {
        if (scene->scrollIndex != g_GameLogic.scoreBook_scrollIndex) {
            g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
            scene->timer = 0;
            scene->state = STAT_BOOK_STATE_SCROLL_OUT;
        } else if (scene->teamDisplayed != g_GameLogic.scoreBook_teamDisplayed) {
            g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
            scene->timer = 0;
            scene->state = STAT_BOOK_STATE_LOGO_FADE_OUT;
        } else if (scene->statsDisplayed != g_GameLogic.scoreBook_batter_pitcherStatsDisplayed) {
            g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
            scene->timer = 0;
            scene->state = STAT_BOOK_STATE_STATS_FADE_OUT;
        } else if (g_GameLogic.gameStatusStep == MVP_END_GAME_STEP_STAT_BOOK_CLOSE) {
            g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
            scene->timer = 0;
            scene->state = STAT_BOOK_STATE_CLOSING;
        }
    } else if (scene->state == STAT_BOOK_STATE_LOGO_FADE_OUT) {
        g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
        transitionDone = FALSE;
        if (g_GameLogic.scoreBook_logoFadeDirectionLeft_Right == 0) {
            if (scene->timer == 1) {
                REC(scene, 54)->frame = 0x15 << 16;
                REC(scene, 54)->playMode = UI_PLAY_FORWARD;
            }
            if ((REC(scene, 54)->frame >> 16) >= 0x1F) {
                REC(scene, 54)->playMode = UI_PLAY_STOP;
                transitionDone = TRUE;
            }
        } else {
            if (scene->timer == 1) {
                REC(scene, 54)->frame = 10 << 16;
                REC(scene, 54)->playMode = UI_PLAY_FORWARD;
            }
            if ((REC(scene, 54)->frame >> 16) >= 0x14) {
                REC(scene, 54)->playMode = UI_PLAY_STOP;
                transitionDone = TRUE;
            }
        }
        for (i = 2; i <= 0x2A; i++) {
            REC(scene, i)->playMode = UI_PLAY_BACKWARD;
        }
        if (transitionDone) {
            scene->state = STAT_BOOK_STATE_LOGO_FADE_IN;
            scene->timer = 0;
        }
    } else if (scene->state == STAT_BOOK_STATE_LOGO_FADE_IN) {
        g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
        if (scene->timer == 1) {
            int team;

            scene->teamDisplayed = g_GameLogic.scoreBook_teamDisplayed;
            if (scene->teamDisplayed == 0) {
                REC(scene, 55)->flags |= UI_FLAG_VISIBLE;
                REC(scene, 56)->flags &= ~UI_FLAG_VISIBLE;
            } else {
                REC(scene, 55)->flags &= ~UI_FLAG_VISIBLE;
                REC(scene, 56)->flags |= UI_FLAG_VISIBLE;
            }
            team = g_GameLogic.homeTeamInd ^ scene->teamDisplayed;
            if (g_GameLogic.teamIsCPU[team] != 0) {
                overrideUIPartTexture(scene, 0x39, 1, 3, g_GameLogic.teamPort[team] + 4);
            } else {
                overrideUIPartTexture(scene, 0x39, 1, 3, g_GameLogic.teamPort[team]);
            }
            compileStatsForBook(scene);
        }
        if (g_GameLogic.scoreBook_logoFadeDirectionLeft_Right == 1) {
            if (scene->timer == 1) {
                REC(scene, 54)->frame = 0x1F << 16;
                REC(scene, 54)->playMode = UI_PLAY_BACKWARD;
            }
            if ((REC(scene, 54)->frame >> 16) <= 0x15) {
                REC(scene, 54)->frame = 10 << 16;
                transitionDone = TRUE;
                REC(scene, 54)->playMode = UI_PLAY_STOP;
            }
        } else {
            if (scene->timer == 1) {
                REC(scene, 54)->frame = 0x14 << 16;
                REC(scene, 54)->playMode = UI_PLAY_BACKWARD;
            }
            if ((REC(scene, 54)->frame >> 16) <= 10) {
                REC(scene, 54)->frame = 10 << 16;
                transitionDone = TRUE;
                REC(scene, 54)->playMode = UI_PLAY_STOP;
            }
        }
        for (i = 2; i <= 0x2A; i++) {
            REC(scene, i)->playMode = UI_PLAY_FORWARD;
        }
        if (transitionDone) {
            scene->state = STAT_BOOK_STATE_IDLE;
            scene->timer = 0;
        }
    } else if (scene->state == STAT_BOOK_STATE_STATS_FADE_OUT) {
        g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
        if (scene->timer == 1) {
            for (i = 7; i <= 0x30; i++) {
                REC(scene, i)->playMode = UI_PLAY_BACKWARD;
            }
        }
        if (scene->statsDisplayed == 0) {
            if ((REC(scene, 49)->frame >> 16) <= 5) {
                REC(scene, 49)->playMode = UI_PLAY_STOP;
            } else {
                REC(scene, 49)->playMode = UI_PLAY_BACKWARD;
            }
            if ((REC(scene, 50)->frame >> 16) >= 10) {
                REC(scene, 50)->playMode = UI_PLAY_STOP;
            } else {
                REC(scene, 50)->playMode = UI_PLAY_FORWARD;
            }
        } else {
            if ((REC(scene, 50)->frame >> 16) <= 5) {
                REC(scene, 50)->playMode = UI_PLAY_STOP;
            } else {
                REC(scene, 50)->playMode = UI_PLAY_BACKWARD;
            }
            if ((REC(scene, 49)->frame >> 16) >= 10) {
                REC(scene, 49)->playMode = UI_PLAY_STOP;
            } else {
                REC(scene, 49)->playMode = UI_PLAY_FORWARD;
            }
        }
        if (scene->timer >= 8) {
            scene->state = STAT_BOOK_STATE_STATS_FADE_IN;
            scene->timer = 0;
        }
    } else if (scene->state == STAT_BOOK_STATE_STATS_FADE_IN) {
        g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
        if (scene->timer == 1) {
            scene->statsDisplayed = g_GameLogic.scoreBook_batter_pitcherStatsDisplayed;
            for (i = 7; i <= 0x30; i++) {
                REC(scene, i)->playMode = UI_PLAY_FORWARD;
            }
            for (i = 0; i < 6; i++) {
                overrideUIPartTexture(scene, i + 0x2B, 1, 0xF, statBookColumnIconFrames[scene->statsDisplayed][i]);
            }
            if (scene->statsDisplayed == 0) {
                REC(scene, 53)->frame = 5 << 16;
            } else {
                REC(scene, 53)->frame = 0x33 << 16;
            }
            compileStatsForBook(scene);
        }
        if (scene->timer >= 8) {
            scene->state = STAT_BOOK_STATE_IDLE;
            scene->timer = 0;
        }
    } else if (scene->state == STAT_BOOK_STATE_SCROLL_OUT) {
        g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
        if (scene->timer == 1) {
            for (i = 2; i <= 0x2A; i++) {
                if (i != 0xC && i != 0x12 && i != 0x18 && i != 0x1E && i != 0x24 && i != 0x2A) {
                    REC(scene, i)->playMode = UI_PLAY_BACKWARD;
                }
            }
        }
        if (scene->timer >= 8) {
            scene->state = STAT_BOOK_STATE_SCROLL_IN;
            scene->timer = 0;
        }
    } else if (scene->state == STAT_BOOK_STATE_SCROLL_IN) {
        g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
        if (scene->timer == 1) {
            scene->scrollIndex = g_GameLogic.scoreBook_scrollIndex;
            for (i = 2; i <= 0x2A; i++) {
                REC(scene, i)->playMode = UI_PLAY_FORWARD;
            }
            compileStatsForBook(scene);
        }
        if (scene->timer >= 8) {
            scene->state = STAT_BOOK_STATE_IDLE;
            scene->timer = 0;
        }
    } else {
        int frame;

        g_MatchHudState[MATCH_HUD_STAT_BOOK_BUSY] = 1;
        REC(scene, 0)->playMode = UI_PLAY_BACKWARD;
        frame = REC(scene, 0)->frame >> 16;
        if (frame == 10) {
            REC(scene, 54)->playMode = UI_PLAY_BACKWARD;
            REC(scene, 51)->playMode = UI_PLAY_BACKWARD;
            if (scene->statsDisplayed == 0) {
                REC(scene, 53)->frame = 5 << 16;
                REC(scene, 53)->playMode = UI_PLAY_BACKWARD;
            } else {
                REC(scene, 53)->frame = 0x33 << 16;
                REC(scene, 53)->playMode = UI_PLAY_FORWARD;
            }
        }
        if (frame <= statBookRowCloseFrames[0] + 5) {
            if (scene->statsDisplayed == 0) {
                REC(scene, 49)->playMode = UI_PLAY_FORWARD;
                REC(scene, 50)->playMode = UI_PLAY_BACKWARD;
            } else {
                REC(scene, 49)->playMode = UI_PLAY_BACKWARD;
                REC(scene, 50)->playMode = UI_PLAY_FORWARD;
            }
        }
        for (i = 0; i < STAT_BOOK_VISIBLE_ROWS; i++) {
            if (frame <= statBookRowCloseFrames[i] + 5) {
                REC(scene, 2 + i)->playMode = UI_PLAY_BACKWARD;
            }
        }
        for (i = 0; i < 6; i++) {
            if (frame <= statBookRowCloseFrames[i] + 5) {
                REC_AT(scene, 0x2B, i)->playMode = UI_PLAY_BACKWARD;
            }
        }
        for (i = 0; i < 6; i++) {
            if (frame <= statBookRowCloseFrames[i] + 5) {
                for (j = 0; j < 6; j++) {
                    REC_AT(scene, 7 + j, i * 6)->playMode = UI_PLAY_BACKWARD;
                }
            }
        }
        if ((REC(scene, 0)->frame >> 16) == 0) {
            goto remove;
        }
    }

    if (scene->state >= STAT_BOOK_STATE_IDLE) {
        if (scene->statsDisplayed == 0) {
            if ((REC(scene, 53)->frame >> 16) >= 0x2D) {
                REC(scene, 53)->frame = 5 << 16;
            }
        } else {
            if ((REC(scene, 53)->frame >> 16) >= 0x5D) {
                REC(scene, 53)->frame = 0x33 << 16;
            }
        }
    }
    if (scene->scrollIndex == 0) {
        if ((REC(scene, 52)->frame >> 16) >= 0x12E || (REC(scene, 52)->frame >> 16) < 0xCA) {
            REC(scene, 52)->frame = 0xCA << 16;
        }
    } else if (scene->scrollIndex == 4) {
        if ((REC(scene, 52)->frame >> 16) >= 0xC9 || (REC(scene, 52)->frame >> 16) < 0x65) {
            REC(scene, 52)->frame = 0x65 << 16;
        }
    } else {
        if ((REC(scene, 52)->frame >> 16) >= 0x64) {
            REC(scene, 52)->frame = 0;
        }
    }
    return;
remove:
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

// .text:0x0015D1D8 size:0x96C mapped:0x8079C26C
void compileStatsForBook(StatBookScene* scene) {
    s32 order[STAT_BOOK_VISIBLE_ROWS];
    s32 i;
    s32 j;
    s32 sum;
    s32 denominator;
    s32 avg;
    StatisticsBatter* batter;
    StatisticsPitcher* pitcher;
    s32 team;

    team = scene->teamDisplayed ^ g_GameLogic.homeTeamInd;
    for (i = 0; i < STAT_BOOK_VISIBLE_ROWS; i++) {
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            if (i + scene->scrollIndex == (s8)lineUpInfoStruct[team][j][1]) {
                order[i] = j;
                overrideUIPartTexture(scene, i + 2, 1, 0xD, inMemRoster[team][j].stats.CharID);
                break;
            }
        }
    }

    if (scene->statsDisplayed == 0) {
        for (i = 0; i < STAT_BOOK_VISIBLE_ROWS; i++) {
            batter = &BatterStats_P1_P2[team][order[i]];

            drawBookNumbers(scene, i + 7, batter->Hits, STAT_BOOK_FORMAT_INTEGER);
            drawBookNumbers(scene, i + 0xD, batter->RBI, STAT_BOOK_FORMAT_INTEGER);
            drawBookNumbers(scene, i + 0x13, batter->HomeRuns, STAT_BOOK_FORMAT_INTEGER);
            drawBookNumbers(scene, i + 0x19, batter->BasesStolen, STAT_BOOK_FORMAT_INTEGER);
            drawBookNumbers(scene, i + 0x1F, batter->StarHitsActivated, STAT_BOOK_FORMAT_INTEGER);
            if (batter->AtBats == 0) {
                drawBookNumbers(scene, i + 0x25, 0, STAT_BOOK_FORMAT_BLANK_LONG);
            } else {
                sum = batter->Hits * 10000 / batter->AtBats;
                if (sum % 10 >= 5) {
                    sum += 10;
                }
                drawBookNumbers(scene, i + 0x25, sum / 10, STAT_BOOK_FORMAT_AVERAGE);
            }
        }
        sum = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += BatterStats_P1_P2[team][j].Hits;
        }
        drawBookNumbers(scene, 0xC, sum, STAT_BOOK_FORMAT_INTEGER);
        sum = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += BatterStats_P1_P2[team][j].RBI;
        }
        drawBookNumbers(scene, 0x12, sum, STAT_BOOK_FORMAT_INTEGER);
        sum = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += BatterStats_P1_P2[team][j].HomeRuns;
        }
        drawBookNumbers(scene, 0x18, sum, STAT_BOOK_FORMAT_INTEGER);
        sum = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += BatterStats_P1_P2[team][j].BasesStolen;
        }
        drawBookNumbers(scene, 0x1E, sum, STAT_BOOK_FORMAT_INTEGER);
        sum = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += BatterStats_P1_P2[team][j].StarHitsActivated;
        }
        drawBookNumbers(scene, 0x24, sum, STAT_BOOK_FORMAT_INTEGER);
        sum = 0;
        denominator = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += BatterStats_P1_P2[team][j].Hits;
            denominator += BatterStats_P1_P2[team][j].AtBats;
        }
        avg = sum * 10000 / denominator;
        if (avg % 10 >= 5) {
            avg += 10;
        }
        drawBookNumbers(scene, 0x2A, avg / 10, STAT_BOOK_FORMAT_AVERAGE);
    } else {
        for (i = 0; i < STAT_BOOK_VISIBLE_ROWS; i++) {
            batter = &BatterStats_P1_P2[team][order[i]];
            pitcher = &PitcherStats_P1_P2[team][order[i]];

            drawBookNumbers(scene, i + 7, batter->BigPlays, STAT_BOOK_FORMAT_INTEGER);
            if (pitcher->battersFaced == 0) {
                drawBookNumbers(scene, i + 0xD, 0, STAT_BOOK_FORMAT_BLANK_SHORT);
                drawBookNumbers(scene, i + 0x13, 0, STAT_BOOK_FORMAT_BLANK_SHORT);
                drawBookNumbers(scene, i + 0x19, 0, STAT_BOOK_FORMAT_BLANK_SHORT);
                drawBookNumbers(scene, i + 0x1F, 0, STAT_BOOK_FORMAT_BLANK_SHORT);
            } else {
                drawBookNumbers(scene, i + 0xD, pitcher->hitsAllowed, STAT_BOOK_FORMAT_INTEGER);
                drawBookNumbers(scene, i + 0x13, pitcher->strikeouts, STAT_BOOK_FORMAT_INTEGER);
                drawBookNumbers(scene, i + 0x19, pitcher->runsAllowed, STAT_BOOK_FORMAT_INTEGER);
                drawBookNumbers(scene, i + 0x1F, pitcher->starPitchesThrown, STAT_BOOK_FORMAT_INTEGER);
            }
            if (pitcher->outsAsPitcher != 0) {
                avg = pitcher->earnedRunsAllowed * 27000 / pitcher->outsAsPitcher;
                if (avg % 10 >= 5) {
                    avg += 10;
                }
                avg = avg / 10;
            } else if (pitcher->battersFaced != 0) {
                avg = 9999;
            } else {
                avg = 0;
            }
            if (pitcher->battersFaced == 0) {
                drawBookNumbers(scene, i + 0x25, 0, STAT_BOOK_FORMAT_BLANK_LONG);
            } else {
                drawBookNumbers(scene, i + 0x25, avg, STAT_BOOK_FORMAT_ERA);
            }
        }
        sum = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += BatterStats_P1_P2[team][j].BigPlays;
        }
        drawBookNumbers(scene, 0xC, sum, STAT_BOOK_FORMAT_INTEGER);
        sum = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += PitcherStats_P1_P2[team][j].hitsAllowed;
        }
        drawBookNumbers(scene, 0x12, sum, STAT_BOOK_FORMAT_INTEGER);
        sum = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += PitcherStats_P1_P2[team][j].strikeouts;
        }
        drawBookNumbers(scene, 0x18, sum, STAT_BOOK_FORMAT_INTEGER);
        sum = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += PitcherStats_P1_P2[team][j].runsAllowed;
        }
        drawBookNumbers(scene, 0x1E, sum, STAT_BOOK_FORMAT_INTEGER);
        sum = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += PitcherStats_P1_P2[team][j].starPitchesThrown;
        }
        drawBookNumbers(scene, 0x24, sum, STAT_BOOK_FORMAT_INTEGER);
        sum = 0;
        denominator = 0;
        for (j = 0; j < PLAYERS_PER_TEAM; j++) {
            sum += PitcherStats_P1_P2[team][j].earnedRunsAllowed;
            denominator += PitcherStats_P1_P2[team][j].outsAsPitcher;
        }
        if (denominator == 0) {
            avg = 9999;
        } else {
            avg = sum * 27000 / denominator;
            if (avg % 10 >= 5) {
                avg += 10;
            }
            avg = avg / 10;
        }
        drawBookNumbers(scene, 0x2A, avg, STAT_BOOK_FORMAT_ERA);
    }
}

// .text:0x0015C6E4 size:0xAF4 mapped:0x8079B778
void drawBookNumbers(StatBookScene* scene, int handle, int value, int type) {
    clearUITextureOverrides(scene);
    if (type == STAT_BOOK_FORMAT_BLANK_SHORT) {
        REC(scene, handle)->elementIndex = 0x10;
        overrideUIPartTexture(scene, handle, 1, 0x1A, 0xE);
        overrideUIPartTexture(scene, handle, 2, 0x1A, 0xE);
    } else if (type == STAT_BOOK_FORMAT_BLANK_LONG) {
        REC(scene, handle)->elementIndex = 0x15;
        overrideUIPartTexture(scene, handle, 3, 0x1A, 0xE);
        overrideUIPartTexture(scene, handle, 2, 0x1A, 0xE);
        overrideUIPartTexture(scene, handle, 1, 0x1A, 0xE);
        overrideUIPartTexture(scene, handle, 6, 0x1A, 0xE);
        overrideUIPartTexture(scene, handle, 5, 0x1A, 0xE);
        overrideUIPartTexture(scene, handle, 4, 0x1A, 0xE);
    } else if (type == STAT_BOOK_FORMAT_AVERAGE) {
        if (value >= 1000) {
            REC(scene, handle)->elementIndex = 0x18;
            overrideUIPartTexture(scene, handle, 1, 0x1A, 1);
            overrideUIPartTexture(scene, handle, 3, 0x1A, 0);
            overrideUIPartTexture(scene, handle, 4, 0x1A, 0);
            overrideUIPartTexture(scene, handle, 5, 0x1A, 0);
            overrideUIPartTexture(scene, handle, 6, 0x1A, 1);
            overrideUIPartTexture(scene, handle, 8, 0x1A, 0);
            overrideUIPartTexture(scene, handle, 9, 0x1A, 0);
            overrideUIPartTexture(scene, handle, 10, 0x1A, 0);
        } else {
            int hundreds;
            int tens;

            REC(scene, handle)->elementIndex = 0x19;
            hundreds = value / 100;
            overrideUIPartTexture(scene, handle, 2, 0x1A, hundreds);
            tens = value / 10 % 10;
            overrideUIPartTexture(scene, handle, 3, 0x1A, tens);
            value = value % 10;
            overrideUIPartTexture(scene, handle, 4, 0x1A, value);
            overrideUIPartTexture(scene, handle, 6, 0x1A, hundreds);
            overrideUIPartTexture(scene, handle, 7, 0x1A, tens);
            overrideUIPartTexture(scene, handle, 8, 0x1A, value);
        }
    } else if (type == STAT_BOOK_FORMAT_ERA) {
        if (value >= 1000) {
            int thousands;
            int hundreds;
            int tens;

            if (value >= 10000) {
                value = 9999;
            }
            REC(scene, handle)->elementIndex = 0x17;
            thousands = value / 1000;
            overrideUIPartTexture(scene, handle, 1, 0x1A, thousands);
            hundreds = value / 100 % 10;
            overrideUIPartTexture(scene, handle, 2, 0x1A, hundreds);
            tens = value / 10 % 10;
            overrideUIPartTexture(scene, handle, 4, 0x1A, tens);
            value = value % 10;
            overrideUIPartTexture(scene, handle, 5, 0x1A, value);
            overrideUIPartTexture(scene, handle, 6, 0x1A, thousands);
            overrideUIPartTexture(scene, handle, 7, 0x1A, hundreds);
            overrideUIPartTexture(scene, handle, 9, 0x1A, tens);
            overrideUIPartTexture(scene, handle, 10, 0x1A, value);
        } else {
            int hundreds;
            int tens;

            REC(scene, handle)->elementIndex = 0x16;
            hundreds = value / 100 % 10;
            overrideUIPartTexture(scene, handle, 1, 0x1A, hundreds);
            tens = value / 10 % 10;
            overrideUIPartTexture(scene, handle, 3, 0x1A, tens);
            value = value % 10;
            overrideUIPartTexture(scene, handle, 4, 0x1A, value);
            overrideUIPartTexture(scene, handle, 5, 0x1A, hundreds);
            overrideUIPartTexture(scene, handle, 7, 0x1A, tens);
            overrideUIPartTexture(scene, handle, 8, 0x1A, value);
        }
    } else {
        if (type == STAT_BOOK_FORMAT_INNINGS) {
            int rem = value % 3;
            int whole = value / 3;

            if (value == 0) {
                REC(scene, handle)->elementIndex = 0x11;
                overrideUIPartTexture(scene, handle, 1, 0x1A, 0xB);
                overrideUIPartTexture(scene, handle, 2, 0x1A, 0xB);
                return;
            }
            if (rem != 0) {
                if (whole >= 10) {
                    int tens;
                    int ones;

                    REC(scene, handle)->elementIndex = 0x14;
                    tens = whole / 10;
                    overrideUIPartTexture(scene, handle, 1, 0x1A, tens);
                    ones = whole % 10;
                    overrideUIPartTexture(scene, handle, 2, 0x1A, ones);
                    overrideUIPartTexture(scene, handle, 3, 0x1A, rem + 0xB);
                    overrideUIPartTexture(scene, handle, 4, 0x1A, tens);
                    overrideUIPartTexture(scene, handle, 5, 0x1A, ones);
                    overrideUIPartTexture(scene, handle, 6, 0x1A, rem + 0xB);
                } else if (whole != 0) {
                    REC(scene, handle)->elementIndex = 0x12;
                    overrideUIPartTexture(scene, handle, 1, 0x1A, whole);
                    overrideUIPartTexture(scene, handle, 2, 0x1A, rem + 0xB);
                    overrideUIPartTexture(scene, handle, 3, 0x1A, whole);
                    overrideUIPartTexture(scene, handle, 4, 0x1A, rem + 0xB);
                } else {
                    REC(scene, handle)->elementIndex = 0x11;
                    overrideUIPartTexture(scene, handle, 1, 0x1A, rem + 0xB);
                    overrideUIPartTexture(scene, handle, 2, 0x1A, rem + 0xB);
                }
                return;
            }
            value = whole;
        }
        if (value < 10) {
            REC(scene, handle)->elementIndex = 0x10;
            overrideUIPartTexture(scene, handle, 1, 0x1A, value);
            overrideUIPartTexture(scene, handle, 2, 0x1A, value);
        } else if (type == STAT_BOOK_FORMAT_TWO_DIGIT || value < 100) {
            int ones;
            int tens;

            if (value >= 100) {
                value = 99;
            }
            REC(scene, handle)->elementIndex = 0x13;
            ones = value % 10;
            overrideUIPartTexture(scene, handle, 2, 0x1A, ones);
            tens = value / 10;
            overrideUIPartTexture(scene, handle, 1, 0x1A, tens);
            overrideUIPartTexture(scene, handle, 4, 0x1A, ones);
            overrideUIPartTexture(scene, handle, 3, 0x1A, tens);
        } else {
            int ones;
            int tens;
            int hundreds;

            if (value >= 1000) {
                value = 999;
            }
            REC(scene, handle)->elementIndex = 0x15;
            ones = value % 10;
            overrideUIPartTexture(scene, handle, 3, 0x1A, ones);
            tens = value / 10 % 10;
            overrideUIPartTexture(scene, handle, 2, 0x1A, tens);
            hundreds = value / 100;
            overrideUIPartTexture(scene, handle, 1, 0x1A, hundreds);
            overrideUIPartTexture(scene, handle, 6, 0x1A, ones);
            overrideUIPartTexture(scene, handle, 5, 0x1A, tens);
            overrideUIPartTexture(scene, handle, 4, 0x1A, hundreds);
        }
    }
}

// .text:0x0015C638 size:0xAC mapped:0x8079B6CC
void mvpBanner_init(void) {
    StatBookScene* scene = (StatBookScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, mvpBannerRecords.rec);
    if (StatsScreenScores.mvpKind == MVP_KIND_LOST) {
        REC(scene, 0)->elementIndex = US_JP(0xD3, 0xCD);
    } else if (StatsScreenScores.mvpKind == MVP_KIND_TIE) {
        REC(scene, 0)->elementIndex = US_JP(0xC0, 0xBA);
    }
    currentDrawingItem->func = mvpBanner_update;
}

// .text:0x0015C5F4 size:0x44 mapped:0x8079B688
void mvpBanner_update(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    if (g_GameLogic.gameStatusStep == MVP_END_GAME_STEP_SCOREBOARD) {
        removeGraphicsElementFromScene(node);
        removeCurrentDrawingItem();
    }
}
