#define SQRT2_LINKAGE static
#include "game/hud/hud_gauges.h"
#include "game/hud/match_hud_state.h"
#include "game/match_setup/match_scene.h"
#define REP_HEADER_DATA_FN getRepHeaderData_hud_gauges
#include "header_rep_data.h"
#include "game/hud/hud_scoreboard.h"
#include "game/UnknownHomes_Game.h"
#include "game/sound/m_sound.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x80034e20.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x8003649c.h"
#include "main/ui/File_0x800363d8.h"
#include "static/UnknownHomes_Static.h"
#include "game/match_setup/pause_menu.h"

extern UIRecordDescriptor chargeGaugeHudRecords[];
extern UIRecordDescriptor pitchChargeGaugeHudRecords[];
extern UIRecordDescriptor onBaseChemLinksRecords[];
extern UIRecordDescriptor ballStrikeOutHudRecords[];
extern UIRecordDescriptor scoreInningHudRecords[];
extern UIRecordDescriptor starGaugeHudRecords[2][0x33];
extern u8 teamLogoElements[][2];
u8 lbl_3_data_F4A8[0x28] = {
    0x02, 0x05, 0x04, 0x03,
    0x08, 0x03, 0x04, 0x05, 0x02, 0x06, 0x00, 0x01,
    0x08, 0x06, 0x07, 0x01, 0x02, 0x00, 0x07, 0x04,
    0x04, 0x03, 0x01, 0x02, 0x05, 0x01, 0x02, 0x04,
    0x06, 0x08, 0x07, 0x06, 0x08, 0x05, 0x03, 0x03,
    0x05, 0x07, 0x04, 0x06,
};

#if VERSION >= VERSION_US
u8 inningOrdinalSuffixFrames[0x10] = {
    0x00, 0x01, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03,
    0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00,
};
#endif

extern s16 chargePitchFrames[];
extern u16 characterClassIconFrames[];
extern u16 starGaugeIconFrames[];
extern u8 moonShotStarDrainFrames[];



// The scene node's view of its record span in graphicsRelatedArray, and the
// gauge-animation state the node's own func keeps between frames.
typedef struct HudGaugeScene {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
    /*0x16*/ u16 handleCount;
    /*0x18*/ u8 _18[0x4];
    /*0x1C*/ u16 burstShown;
} HudGaugeScene;

#define HUD_RECORD(scene, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i)].object)
// Frame at which the charge gauge is full.
#define CHARGE_GAUGE_FULL_FRAME 106
#define CHARGE_GAUGE_FULL_FRAME_F 106.0f
// Frame of a team's port icon when the team is CPU-controlled. The port icon frames come before it.
#define TEAM_PORT_ICON_CPU_FRAME_OFFSET 4

// Texture state of one ball, strike or out light, passed to setUIPartTextureFromElement.
typedef enum _BALL_STRIKE_OUT_LIGHT {
    BALL_STRIKE_OUT_LIGHT_STRIKE_ON,
    BALL_STRIKE_OUT_LIGHT_BALL_ON,
    BALL_STRIKE_OUT_LIGHT_OUT_ON,
    BALL_STRIKE_OUT_LIGHT_OFF
} BALL_STRIKE_OUT_LIGHT;

// The ball/strike/out indicator node's scratch layout: unlike HudGaugeScene,
// it tracks the last-drawn count/frame state so it only pokes the indicator
// records when something actually changed.
typedef struct BallStrikeOutScene {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
    /*0x16*/ u16 handleCount;
    /*0x18*/ u16 frameCount;
    /*0x1A*/ u8 _1A[0x2];
    /*0x1C*/ u16 shownStrikes;
    /*0x1E*/ u16 shownBalls;
    /*0x20*/ u16 shownOuts;
    /*0x22*/ u16 hideOuts;
} BallStrikeOutScene;

// The score/inning node's scratch layout: the last-drawn team scores, so the
// digit records are only redrawn when a score changes.
typedef struct ScoreHudScene {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
    /*0x16*/ u16 handleCount;
    /*0x18*/ u16 frameCount;
    /*0x1A*/ u8 _1A[0x2];
    /*0x1C*/ u16 shownScores[2];
} ScoreHudScene;

// The star gauge node's scratch layout: the last-drawn team star counts.
typedef struct StarGaugeScene {
    /*0x00*/ u8 _00[0x14];
    /*0x14*/ u16 firstHandle;
    /*0x16*/ u16 handleCount;
    /*0x18*/ u16 frameCount;
    /*0x1A*/ u8 _1A[0x2];
    /*0x1C*/ u16 shownTeamStars[2];
    /*0x20*/ u16 unused_20; // cleared, never read
} StarGaugeScene;

// .text:0x0009C578 size:0x21C mapped:0x806DB60C
void matchHudDrawingControl(void) {
    if (g_GameLogic.hudElementLoadingInd != 0 && g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] == 0) {
        g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] = 1;
        g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN] = 0;
        g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0xFF;
        insertSceneTask(init_BallStrikeOutHud, 2);
        insertSceneTask(draw_ScoreInningHud, 2);
        if (g_MatchHudState[MATCH_HUD_STAR_GAUGE_SHOWN] == 0) {
            insertSceneTask(draw_initStarGaugeHud, 2);
        }
        if (g_Batter.chemLinksOnBase != 0) {
            insertSceneTask(draw_OnBaseChemLinks, 2);
        }
    }
    if (g_MatchHudState[MATCH_HUD_STAR_CHANCE] == 1 && g_GameLogic.framesInGameStatus == 10) {
        insertSceneTask(HUD_initStarChance, 2);
        g_MatchHudState[MATCH_HUD_STAR_CHANCE] = 2;
    }
    if (g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] != 0 && g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN] < 0xFF) {
        if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN] < 0xF0) {
            g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN] += 0x10;
        } else {
            g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN] = 0xFF;
        }
    }
    if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] != 0 && g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] < 0xFF) {
        if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] <= 0x10) {
            g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0;
            g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] = 0;
        } else {
            g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] -= 0x10;
        }
    } else if (g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] != 0) {
        if (g_GameLogic.gameStatus != GAME_STATUS_AT_BAT && g_GameLogic.gameStatus != GAME_STATUS_DEFAULT) {
            if (g_Batter.moonShotInd == 0 || g_Ball.framesSinceHit > 1) {
                g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0xF0;
            }
        }
        if (pauseControl.isPaused != 0) {
            g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0xF0;
        }
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION) {
        g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] = 0;
        g_MatchHudState[MATCH_HUD_AT_BAT_SHOWN] = 0;
    }
}

// .text:0x0009C28C size:0x2EC mapped:0x806DB320
void init_BallStrikeOutHud(void) {
    BallStrikeOutScene* scene = (BallStrikeOutScene*)currentDrawingItem;
    int i;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, ballStrikeOutHudRecords);
    scene->hideOuts = 0;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        scene->hideOuts = 1;
        for (i = 0; i < 8; i++) {
            HUD_RECORD(scene, i)->pos.y = -30.0f;
        }
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        if (g_Practice.practiceLevel != PRACTICE_LEVEL_FREE_FIELDING && g_Practice.practiceLevel != PRACTICE_LEVEL_FREE_BAT_AND_RUNNING) {
            scene->hideOuts = 1;
        }
    }

    if (scene->hideOuts != 0) {
        for (i = 1; i < 6; i++) {
            HUD_RECORD(scene, i)->elementIndex = US_JP(0x104, 0x0FE);
        }
        HUD_RECORD(scene, 0)->elementIndex = US_JP(0x103, 0x0FD);
        HUD_RECORD(scene, 6)->flags &= ~UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 7)->flags &= ~UI_FLAG_VISIBLE;
    }

    scene->shownOuts = 9;
    scene->shownBalls = 9;
    scene->shownStrikes = 9;

    for (i = 1; i < 8; i++) {
        HUD_RECORD(scene, i)->frame = (i - 1) << 16;
    }

    updateBallStrikeOutHud((DrawingSceneStruct*)scene);
    scene->frameCount = 0;
    currentDrawingItem->func = update_BallStrikeOutHud;
}

// .text:0x0009C014 size:0x278 mapped:0x806DB0A8
void update_BallStrikeOutHud(void) {
    BallStrikeOutScene* scene = (BallStrikeOutScene*)currentDrawingItem;
    int i;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] == 0) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }

    scene->frameCount++;
    updateBallStrikeOutHud((DrawingSceneStruct*)scene);

    if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] < 0xFF) {
        for (i = 0; i < 8; i++) {
            HUD_RECORD(scene, i)->rgba = (HUD_RECORD(scene, i)->rgba & ~0xFF) | g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT];
        }
    } else {
        for (i = 1; i < 8; i++) {
            HUD_RECORD(scene, i)->rgba = (HUD_RECORD(scene, i)->rgba & ~0xFF) | g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN];
        }
    }
}

// .text:0x0009BEE0 size:0x134 mapped:0x806DAF74
void updateBallStrikeOutHud(DrawingSceneStruct* node) {
    int outs;
    int i;
    int state;

    outs = g_BallsStrikesOuts.outs;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        outs = g_Minigame.toyField_maxOuts - g_Minigame.toyField_outsRemaining;
    }

    for (i = 0; i < 7; i++) {
        state = BALL_STRIKE_OUT_LIGHT_OFF;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && i >= 5) {
            break;
        }
        if (i < 2) {
            if (((BallStrikeOutScene*)node)->shownStrikes == g_BallsStrikesOuts.strikes) {
                continue;
            }
            if (g_BallsStrikesOuts.strikes >= i + 1) {
                state = BALL_STRIKE_OUT_LIGHT_STRIKE_ON;
            }
        } else if (i < 5) {
            if (((BallStrikeOutScene*)node)->shownBalls == g_BallsStrikesOuts.balls) {
                continue;
            }
            if (g_BallsStrikesOuts.balls >= i - 1) {
                state = BALL_STRIKE_OUT_LIGHT_BALL_ON;
            }
        } else {
            if (((BallStrikeOutScene*)node)->shownOuts == outs) {
                continue;
            }
            if (outs >= i - 4) {
                state = BALL_STRIKE_OUT_LIGHT_OUT_ON;
            }
        }
        setUIPartTextureFromElement(node, i + 1, i + 1, US_JP(0x107, 0x101), state);
    }

    ((BallStrikeOutScene*)node)->shownStrikes = g_BallsStrikesOuts.strikes;
    ((BallStrikeOutScene*)node)->shownBalls = g_BallsStrikesOuts.balls;
    ((BallStrikeOutScene*)node)->shownOuts = outs;
}

// .text:0x0009B7F4 size:0x6EC mapped:0x806DA888
void draw_ScoreInningHud(void) {
    ScoreHudScene* scene = (ScoreHudScene*)currentDrawingItem;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, scoreInningHudRecords);
    HUD_RECORD(scene, 5)->elementIndex = teamLogoElements[g_GameLogic.logo[0].captain][1];
    HUD_RECORD(scene, 6)->elementIndex = teamLogoElements[g_GameLogic.logo[1].captain][1];
    HUD_RECORD(scene, 5)->frame = g_GameLogic.logo[0].variationID << 16;
    HUD_RECORD(scene, 6)->frame = g_GameLogic.logo[1].variationID << 16;

    if (g_Scores.halfInning != 0) {
        HUD_RECORD(scene, 1)->elementIndex = US_JP(0x11B, 0x115);
        HUD_RECORD(scene, 2)->elementIndex = US_JP(0x119, 0x113);
        HUD_RECORD(scene, 3)->elementIndex = US_JP(0x116, 0x110);
    }

#if VERSION >= VERSION_US
    setUIPartTextureFromElement((DrawingSceneStruct*)scene, 3, 1, 0x110, inningOrdinalSuffixFrames[g_Scores.Inning - 1]);
    setUIPartTextureFromElement((DrawingSceneStruct*)scene, 3, 3, 0x110, inningOrdinalSuffixFrames[g_Scores.Inning - 1]);
#endif

    if (g_Scores.Inning >= 10) {
        HUD_RECORD(scene, 7)->flags &= ~UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 8)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 9)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 9)->frame = 0;
        HUD_RECORD(scene, 8)->frame = 1 << 16;
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 9, 1, US_JP(0x112, 0x10C), g_Scores.Inning / 10);
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 8, 2, US_JP(0x112, 0x10C), g_Scores.Inning % 10);
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 9, 4, US_JP(0x112, 0x10C), g_Scores.Inning / 10);
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 8, 5, US_JP(0x112, 0x10C), g_Scores.Inning % 10);
    } else {
        HUD_RECORD(scene, 7)->frame = 2 << 16;
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 7, 3, US_JP(0x112, 0x10C), g_Scores.Inning);
        setUIPartTextureFromElement((DrawingSceneStruct*)scene, 7, 6, US_JP(0x112, 0x10C), g_Scores.Inning);
    }

    if (g_Scores.scores[0].total >= 10) {
        HUD_RECORD(scene, 10)->flags &= ~UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 11)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 12)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 12)->frame = 2 << 16;
        HUD_RECORD(scene, 11)->frame = 3 << 16;
    } else {
        HUD_RECORD(scene, 10)->frame = 0;
    }

    if (g_Scores.scores[1].total >= 10) {
        HUD_RECORD(scene, 13)->flags &= ~UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 14)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 15)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 15)->frame = 4 << 16;
        HUD_RECORD(scene, 14)->frame = 5 << 16;
    } else {
        HUD_RECORD(scene, 13)->frame = 1 << 16;
    }

    scoreInningHud_setScoreDigits((DrawingSceneStruct*)scene);

    scene->shownScores[0] = g_Scores.scores[0].total;
    scene->shownScores[1] = g_Scores.scores[1].total;
    scene->frameCount = 0;
    currentDrawingItem->func = scoreInningHud_update;
}

// .text:0x0009B320 size:0x4D4 mapped:0x806DA3B4
void scoreInningHud_update(void) {
    ScoreHudScene* scene = (ScoreHudScene*)currentDrawingItem;
    s32 i;

    scene->frameCount++;
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] == 0) {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
        return;
    }

    if (scene->shownScores[0] != g_Scores.scores[0].total || scene->shownScores[1] != g_Scores.scores[1].total) {
        scoreInningHud_setScoreDigits((DrawingSceneStruct*)scene);
    }

    if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] < 0xFF) {
        for (i = 0; i < 16; i++) {
            HUD_RECORD(scene, i)->rgba = (HUD_RECORD(scene, i)->rgba & ~0xFF) | g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT];
        }
    } else {
        for (i = 4; i <= 15; i++) {
            HUD_RECORD(scene, i)->rgba = (HUD_RECORD(scene, i)->rgba & ~0xFF) | g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN];
        }
    }
}

// .text:0x0009B108 size:0x218 mapped:0x806DA19C
void scoreInningHud_setScoreDigits(DrawingSceneStruct* node) {
    if (g_Scores.scores[0].total >= 10) {
        setHudRecordSlotState(node, 11, 4, g_Scores.scores[0].total % 10);
        setHudRecordSlotState(node, 12, 3, g_Scores.scores[0].total / 10);
        setHudRecordSlotState(node, 11, 10, g_Scores.scores[0].total % 10);
        setHudRecordSlotState(node, 12, 9, g_Scores.scores[0].total / 10);
    } else {
        setHudRecordSlotState(node, 10, 1, g_Scores.scores[0].total);
        setHudRecordSlotState(node, 10, 7, g_Scores.scores[0].total);
    }

    if (g_Scores.scores[1].total >= 10) {
        setHudRecordSlotState(node, 14, 6, g_Scores.scores[1].total % 10);
        setHudRecordSlotState(node, 15, 5, g_Scores.scores[1].total / 10);
        setHudRecordSlotState(node, 14, 12, g_Scores.scores[1].total % 10);
        setHudRecordSlotState(node, 15, 11, g_Scores.scores[1].total / 10);
    } else {
        setHudRecordSlotState(node, 13, 2, g_Scores.scores[1].total);
        setHudRecordSlotState(node, 13, 8, g_Scores.scores[1].total);
    }
}

// .text:0x0009A8A4 size:0x864 mapped:0x806D9938
void draw_initStarGaugeHud(void) {
    StarGaugeScene* scene = (StarGaugeScene*)currentDrawingItem;
    int next;
    s32 i;

    addGraphicsElementToScene((DrawingSceneStruct*)scene, starGaugeHudRecords[g_Batter.batterHand]);
    HUD_RECORD(scene, 9)->frame = inMemRoster[g_GameLogic.teamFielding][g_Pitcher.rosterID].stats.CharID << 16;
    HUD_RECORD(scene, 10)->frame = inMemRoster[g_GameLogic.teamBatting][g_Batter.rosterID].stats.CharID << 16;

    next = g_GameLogic.currentBatterPerTeam[g_GameLogic.battingTeamIsHome] + 1;
    if (next > PLAYERS_PER_TEAM) {
        next = 1;
    }
    next = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.battingTeamIsHome][next][0];
    HUD_RECORD(scene, 6)->frame = inMemRoster[g_GameLogic.teamBatting][next].stats.CharID << 16;

    overrideUIPartTexture(scene, 13, 1, 0x2A, characterClassIconFrames[inMemRoster[g_GameLogic.teamFielding][g_Pitcher.rosterID].stats.CharacterClass]);
    overrideUIPartTexture(scene, 14, 1, 0x2A, characterClassIconFrames[inMemRoster[g_GameLogic.teamBatting][g_Batter.rosterID].stats.CharacterClass]);

    if (g_GameLogic.teamIsCPU[g_GameLogic.teamFielding] != 0) {
        HUD_RECORD(scene, 15)->frame = (g_GameLogic.teamPort[g_GameLogic.teamFielding] + TEAM_PORT_ICON_CPU_FRAME_OFFSET) << 16;
    } else {
        HUD_RECORD(scene, 15)->frame = g_GameLogic.teamPort[g_GameLogic.teamFielding] << 16;
    }
    if (g_GameLogic.teamIsCPU[g_GameLogic.teamBatting] != 0) {
        HUD_RECORD(scene, 16)->frame = (g_GameLogic.teamPort[g_GameLogic.teamBatting] + TEAM_PORT_ICON_CPU_FRAME_OFFSET) << 16;
    } else {
        HUD_RECORD(scene, 16)->frame = g_GameLogic.teamPort[g_GameLogic.teamBatting] << 16;
    }

    for (i = 0; i < MAX_TEAM_STARS; i++) {
        if (g_GameLogic.TeamStars[g_GameLogic.teamFielding] > i) {
            ((UIRecord*)graphicsRelatedArray[scene->firstHandle + 0x22 + i].object)->frame = 3 << 16;
        }
        if (g_GameLogic.TeamStars[g_GameLogic.teamBatting] > i) {
            ((UIRecord*)graphicsRelatedArray[scene->firstHandle + 0x27 + i].object)->frame = 3 << 16;
        }
    }

    if (inningSetting.starSkillsSetting == 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
        overrideUIPartTexture(scene, 3, 1, 0x22, starGaugeIconFrames[0]);
        overrideUIPartTexture(scene, 4, 1, 0x22, starGaugeIconFrames[0]);
        HUD_RECORD(scene, 3)->rgba = (HUD_RECORD(scene, 3)->rgba & 0xFF) | 0xBEBEBE00;
        HUD_RECORD(scene, 4)->rgba = (HUD_RECORD(scene, 4)->rgba & 0xFF) | 0xBEBEBE00;
        for (i = 0x18; i <= 0x2B; i++) {
            HUD_RECORD(scene, i)->flags &= ~UI_FLAG_VISIBLE;
        }
    } else {
        overrideUIPartTexture(scene, 3, 1, 0x22, starGaugeIconFrames[inMemRoster[g_GameLogic.teamFielding][g_Pitcher.rosterID].stats.CaptainStarHitPitch]);
        overrideUIPartTexture(scene, 4, 1, 0x22, starGaugeIconFrames[inMemRoster[g_GameLogic.teamBatting][g_Batter.rosterID].stats.CaptainStarHitPitch]);
    }

    if (g_GameLogic.starChanceState != STAR_CHANCE_STATE_NONE) {
        HUD_RECORD(scene, 21)->flags &= ~UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 17)->flags &= ~UI_FLAG_VISIBLE;
    } else {
        HUD_RECORD(scene, 22)->flags &= ~UI_FLAG_VISIBLE;
        if (g_Batter.chemLinksOnBase == 0) {
            HUD_RECORD(scene, 17)->flags &= ~UI_FLAG_VISIBLE;
        }
        if (g_MatchHudState[MATCH_HUD_VS_MATCHUP] == 0 || g_MatchHudState[MATCH_HUD_VS_MATCHUP_PITCHER] != g_Pitcher.rosterID) {
            HUD_RECORD(scene, 21)->flags &= ~UI_FLAG_VISIBLE;
        }
    }

    HUD_RECORD(scene, 46)->frame = 30 << 16;
    HUD_RECORD(scene, 47)->frame = 30 << 16;
    if (g_d_GameSettings.exhibitionMatchInd == 0) {
        if (g_Challenge.charIsSuperstar[g_Pitcher.charID] != 0 && g_GameLogic.teamIsCPU[g_GameLogic.teamFielding] == 0) {
            HUD_RECORD(scene, 48)->flags |= UI_FLAG_VISIBLE;
        }
        if (g_Challenge.charIsSuperstar[g_Batter.charID] != 0 && g_GameLogic.teamIsCPU[g_GameLogic.teamBatting] == 0) {
            HUD_RECORD(scene, 49)->flags |= UI_FLAG_VISIBLE;
        }
    } else {
        if (Static_Stats_Tables.charIsStarred[g_GameLogic.teamFielding][g_Pitcher.rosterID] != 0) {
            HUD_RECORD(scene, 48)->flags |= UI_FLAG_VISIBLE;
        }
        if (Static_Stats_Tables.charIsStarred[g_GameLogic.teamBatting][g_Batter.rosterID] != 0) {
            HUD_RECORD(scene, 49)->flags |= UI_FLAG_VISIBLE;
        }
    }

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice.practiceLevel != 7) {
        HUD_RECORD(scene, 20)->flags &= ~UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 5)->flags &= ~UI_FLAG_VISIBLE;
    }

    scene->frameCount = 0;
    scene->shownTeamStars[0] = g_GameLogic.TeamStars[0];
    scene->shownTeamStars[1] = g_GameLogic.TeamStars[1];
    scene->unused_20 = 0;
    g_MatchHudState[MATCH_HUD_STAR_GAUGE_SHOWN] = 1;
    currentDrawingItem->func = draw_ongoingStarGaugeHud;
}

static inline BOOL hudRecordFinished(UIRecord* rec) {
    return rec->animResult == UI_ANIM_ENDED ? TRUE : FALSE;
}

// .text:0x00099E10 size:0xA94 mapped:0x806D8EA4
void draw_ongoingStarGaugeHud(void) {
    StarGaugeScene* scene = (StarGaugeScene*)currentDrawingItem;
    s32 gainTeam = -1;
    s32 loseTeam = -1;
    s32 newStars = -1;
    s32 i;
    s32 slot;
    s32 bannerFrame;
    s32 frame;
    s32 stars;
    s32 team;

    scene->frameCount++;
    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0 || g_GameLogic.hudHiddenBetweenPlays != 0 ||
        g_GameLogic.gameStatus == GAME_STATUS_INNING_TRANSITION || g_GameLogic.gameStatus == GAME_STATUS_MVP_END_GAME ||
        g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU) {
        goto remove;
    }

    if (g_GameLogic.starChanceState == STAR_CHANCE_STATE_NONE || pauseControl.isPaused != 0) {
        if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] == 0) {
            goto remove;
        }
        if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] < 0xFF) {
            for (i = 0; i < 50; i++) {
                HUD_RECORD(scene, i)->rgba = (HUD_RECORD(scene, i)->rgba & ~0xFF) | g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT];
            }
        } else {
            for (i = 0; i < 50; i++) {
                HUD_RECORD(scene, i)->rgba = (HUD_RECORD(scene, i)->rgba & ~0xFF) | g_MatchHudState[MATCH_HUD_AT_BAT_FADE_IN];
            }
        }
    }

    if (pauseControl.isPaused != 0) {
        if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] == 0) {
            goto remove;
        }
        if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] < 0xFF) {
            for (i = 0; i < 50; i++) {
                HUD_RECORD(scene, i)->rgba = (HUD_RECORD(scene, i)->rgba & ~0xFF) | g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT];
            }
        }
    }

    for (team = 0; team < 2; team++) {
        for (i = 0; i < MAX_TEAM_STARS; i++) {
            if (team == g_GameLogic.teamFielding) {
                slot = i + 0x22;
            } else {
                slot = i + 0x27;
            }
            stars = g_GameLogic.TeamStars[team];
            frame = HUD_RECORD(scene, slot)->frame >> 16;
            if (g_Batter.moonShotInd != 0 && g_Ball.framesSinceHit == 0 && team == g_GameLogic.teamBatting) {
                for (stars = 0; stars < MAX_TEAM_STARS; stars++) {
                    if (moonShotStarDrainFrames[stars] > g_GameLogic.PauseSimulationFrameCount) {
                        break;
                    }
                }
                newStars = stars;
            }
            if (stars > i) {
                if (scene->shownTeamStars[team] <= i) {
                    if (frame == 0) {
                        bannerFrame = HUD_RECORD(scene, 44)->frame >> 16;
                        if (bannerFrame == 0) {
                            gainTeam = team;
                        } else if (bannerFrame == 25) {
                            HUD_RECORD(scene, slot)->frame = 4 << 16;
                            HUD_RECORD(scene, slot)->playMode = UI_PLAY_FORWARD;
                        }
                    } else if (frame >= 20) {
                        HUD_RECORD(scene, slot)->frame = 3 << 16;
                        HUD_RECORD(scene, slot)->playMode = UI_PLAY_STOP;
                        scene->shownTeamStars[team]++;
                    }
                } else if (frame >= 3) {
                    HUD_RECORD(scene, slot)->playMode = UI_PLAY_STOP;
                }
            } else if (stars < scene->shownTeamStars[team] && frame >= 3) {
                HUD_RECORD(scene, slot)->playMode = UI_PLAY_BACKWARD;
                loseTeam = team;
                scene->shownTeamStars[team]--;
                if (newStars >= 0 && newStars != 4) {
                    loseTeam = -1;
                }
            }
        }
    }

    if (gainTeam >= 0) {
        HUD_RECORD(scene, 44)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 44)->playMode = UI_PLAY_FORWARD;
        HUD_RECORD(scene, 45)->playMode = UI_PLAY_FORWARD;
        if (g_Batter.batterHand == BATTING_HAND_RIGHT) {
            if (gainTeam == g_GameLogic.teamFielding) {
                HUD_RECORD(scene, 45)->anchorSub = 1;
            } else {
                HUD_RECORD(scene, 45)->anchorSub = 0;
            }
        } else if (gainTeam == g_GameLogic.teamFielding) {
            HUD_RECORD(scene, 45)->anchorSub = 3;
        } else {
            HUD_RECORD(scene, 45)->anchorSub = 2;
        }
    } else if (hudRecordFinished(HUD_RECORD(scene, 44))) {
        HUD_RECORD(scene, 44)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 44)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 44)->frame = 0;
        HUD_RECORD(scene, 45)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 45)->frame = 0;
        HUD_RECORD(scene, 44)->flags &= ~UI_FLAG_VISIBLE;
    }

    if (loseTeam >= 0) {
        HUD_RECORD(scene, 46)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 46)->playMode = UI_PLAY_BACKWARD;
        HUD_RECORD(scene, 47)->playMode = UI_PLAY_BACKWARD;
        if (g_Batter.batterHand == BATTING_HAND_RIGHT) {
            if (loseTeam == g_GameLogic.teamFielding) {
                HUD_RECORD(scene, 47)->anchorSub = 1;
            } else {
                HUD_RECORD(scene, 47)->anchorSub = 0;
            }
        } else if (loseTeam == g_GameLogic.teamFielding) {
            HUD_RECORD(scene, 47)->anchorSub = 3;
        } else {
            HUD_RECORD(scene, 47)->anchorSub = 2;
        }
    } else if ((HUD_RECORD(scene, 46)->frame >> 16) == 0) {
        HUD_RECORD(scene, 46)->flags |= UI_FLAG_VISIBLE;
        HUD_RECORD(scene, 46)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 46)->frame = 30 << 16;
        HUD_RECORD(scene, 47)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 47)->frame = 30 << 16;
        HUD_RECORD(scene, 46)->flags &= ~UI_FLAG_VISIBLE;
    }
    return;

// The exits above share this block. Moving the checks into an inline helper changes the code.
remove:
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
    g_MatchHudState[MATCH_HUD_STAR_GAUGE_SHOWN] = 0;
}

// .text:0x00099CFC size:0x114 mapped:0x806D8D90
void draw_OnBaseChemLinks(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    addGraphicsElementToScene(node, onBaseChemLinksRecords);
    if (!(g_Batter.runnersOnBase & 1)) {
        HUD_RECORD((HudGaugeScene*)node, 3)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (!(g_Batter.runnersOnBase & 2)) {
        HUD_RECORD((HudGaugeScene*)node, 2)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (!(g_Batter.runnersOnBase & 4)) {
        HUD_RECORD((HudGaugeScene*)node, 1)->flags &= ~UI_FLAG_VISIBLE;
    }
    if (g_Pitcher.nPitchesThisAB == 0 && g_Pitcher.nPickoffAttempts == 0) {
        playSoundEffect(0x1ab);
    }
    currentDrawingItem->func = onBaseChemLinkHud_update;
}

// .text:0x00099C88 size:0x74 mapped:0x806D8D1C
void onBaseChemLinkHud_update(void) {
    HudGaugeScene* scene = (HudGaugeScene*)currentDrawingItem;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0 && g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] != 0) {
        HUD_RECORD(scene, 0)->rgba = (HUD_RECORD(scene, 0)->rgba & ~0xFF) | g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT];
    } else {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x00099BDC size:0xAC mapped:0x806D8C70
void pitchChargeGaugeHud_init(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    addGraphicsElementToScene(node, pitchChargeGaugeHudRecords);
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_WALLBALL) {
        HUD_RECORD((HudGaugeScene*)node, 0)->frame = 3 << 16;
    } else {
        HUD_RECORD((HudGaugeScene*)node, 0)->frame = 2 << 16;
    }
    ((HudGaugeScene*)node)->burstShown = 0;
    currentDrawingItem->func = pitchChargeGaugeHud_update;
}

// .text:0x00099818 size:0x3C4 mapped:0x806D88AC
void pitchChargeGaugeHud_update(void) {
    HudGaugeScene* scene = (HudGaugeScene*)currentDrawingItem;
    UIRecord* rec;
    int frame = 0;
    f32 ratio;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] != 0) {
        goto remove;
    }
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_WALLBALL) {
        if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_MINIGAME_POSTGAME ||
            (g_Minigame.pauseInd != 0 && (pauseControl.state == MINIGAME_PAUSE_STATE_EXIT || pauseControl.state == MINIGAME_PAUSE_STATE_RETRY))) {
            goto remove;
        }
    } else if (g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] == 0) {
        goto remove;
    }

    if (g_Pitcher.ChargePitchType != CHARGE_PITCH_TYPE_NONE) {
        ratio = (f32)g_Pitcher.pitchChargeFrames / (f32)(g_Pitcher.chargePitchWindupFrames - chargePitchFrames[2]);
        if (ratio >= 1.0f) {
            ratio = 1.0f;
        }
        HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
        frame = CHARGE_GAUGE_FULL_FRAME_F * ratio;
        if (g_Pitcher.ChargePitchType == CHARGE_PITCH_TYPE_PERFECT) {
            HUD_RECORD(scene, 3)->frame = CHARGE_GAUGE_FULL_FRAME << 16;
            rec = HUD_RECORD(scene, 2);
            if ((int)(rec->frame >> 16) < CHARGE_GAUGE_FULL_FRAME) {
                rec->frame = CHARGE_GAUGE_FULL_FRAME << 16;
            } else {
                rec->playMode = UI_PLAY_FORWARD;
            }
            frame = CHARGE_GAUGE_FULL_FRAME;
        } else if (g_Pitcher.overChargeInd != 0) {
            frame = CHARGE_GAUGE_FULL_FRAME_F * g_Pitcher.pitchChargeUp;
            HUD_RECORD(scene, 3)->frame = frame << 16;
        } else {
            HUD_RECORD(scene, 3)->frame = frame << 16;
        }
    } else {
        HUD_RECORD(scene, 3)->frame = 0;
        HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
        HUD_RECORD(scene, 2)->frame = 0;
    }

    if (g_Pitcher.ChargePitchType != CHARGE_PITCH_TYPE_NONE) {
        HUD_RECORD(scene, 5)->playMode = UI_PLAY_STOP;
        if (g_Pitcher.ChargePitchType == CHARGE_PITCH_TYPE_PERFECT) {
            HUD_RECORD(scene, 5)->playMode = UI_PLAY_FORWARD;
        } else {
            HUD_RECORD(scene, 5)->frame = (frame + 10) << 16;
        }
    } else {
        if ((HUD_RECORD(scene, 5)->frame >> 16) < 10) {
            HUD_RECORD(scene, 5)->playMode = UI_PLAY_FORWARD;
        } else {
            HUD_RECORD(scene, 5)->frame = 10 << 16;
            HUD_RECORD(scene, 5)->playMode = UI_PLAY_STOP;
        }
    }

    if (g_Pitcher.ChargePitchType >= 2) {
        if (scene->burstShown == 0) {
            HUD_RECORD(scene, 6)->flags |= UI_FLAG_VISIBLE;
            HUD_RECORD(scene, 6)->frame = frame << 16;
            HUD_RECORD(scene, 7)->frame = 0;
            HUD_RECORD(scene, 7)->playMode = UI_PLAY_FORWARD;
            scene->burstShown = 1;
        }
    } else {
        HUD_RECORD(scene, 6)->flags &= ~UI_FLAG_VISIBLE;
        scene->burstShown = 0;
    }
    return;

// The exits above share this block. Moving the checks into an inline helper changes the code.
remove:
    removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
    removeCurrentDrawingItem();
}

// .text:0x0009976C size:0xAC mapped:0x806D8800
void chargeGaugeHud_init(void) {
    DrawingSceneStruct* node = currentDrawingItem;

    addGraphicsElementToScene(node, chargeGaugeHudRecords);
    if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
        HUD_RECORD((HudGaugeScene*)node, 0)->frame = 0;
    } else {
        HUD_RECORD((HudGaugeScene*)node, 0)->frame = 1 << 16;
    }
    ((HudGaugeScene*)node)->burstShown = 0;
    currentDrawingItem->func = chargeGaugeHud_update;
}

// .text:0x000993A8 size:0x3C4 mapped:0x806D843C
void chargeGaugeHud_update(void) {
    HudGaugeScene* scene = (HudGaugeScene*)currentDrawingItem;
    UIRecord* rec;
    int frame = 0;

    if (g_MatchHudState[MATCH_HUD_REMOVE_ALL] == 0 && g_MatchHudState[MATCH_HUD_AT_BAT_FADE_OUT] != 0) {
        if (g_Batter.chargeStatus != CHARGE_SWING_STAGE_NONE) {
            if (g_Batter.chargeUp < 1.0f) {
                HUD_RECORD(scene, 2)->elementIndex = US_JP(0x49, 0x48);
                frame = 75.0f * g_Batter.chargeUp;
            } else {
                HUD_RECORD(scene, 2)->elementIndex = US_JP(0x48, 0x47);
                frame = (int)(31.0f * g_Batter.chargeDown) + 75;
            }
            if (g_Batter.chargeDown >= 1.0f) {
                HUD_RECORD(scene, 3)->frame = CHARGE_GAUGE_FULL_FRAME << 16;
                rec = HUD_RECORD(scene, 2);
                if ((rec->frame >> 16) < CHARGE_GAUGE_FULL_FRAME) {
                    rec->frame = CHARGE_GAUGE_FULL_FRAME << 16;
                } else {
                    rec->playMode = UI_PLAY_FORWARD;
                }
                frame = CHARGE_GAUGE_FULL_FRAME;
            } else {
                HUD_RECORD(scene, 3)->frame = frame << 16;
                HUD_RECORD(scene, 2)->frame = 0;
                HUD_RECORD(scene, 2)->playMode = UI_PLAY_STOP;
            }
        } else {
            HUD_RECORD(scene, 3)->frame = 0;
            HUD_RECORD(scene, 3)->playMode = UI_PLAY_STOP;
            HUD_RECORD(scene, 2)->frame = 0;
        }

        if (g_Batter.chargeStatus != CHARGE_SWING_STAGE_NONE) {
            HUD_RECORD(scene, 5)->playMode = UI_PLAY_STOP;
            if (g_Batter.swingInd != 0 && g_Batter.chargeDown >= 1.0f) {
                rec = HUD_RECORD(scene, 5);
                if ((rec->frame >> 16) < CHARGE_GAUGE_FULL_FRAME) {
                    rec->frame = CHARGE_GAUGE_FULL_FRAME << 16;
                } else {
                    rec->playMode = UI_PLAY_FORWARD;
                }
            } else {
                HUD_RECORD(scene, 5)->frame = (frame + 10) << 16;
            }
        } else {
            if ((HUD_RECORD(scene, 5)->frame >> 16) < 10) {
                HUD_RECORD(scene, 5)->playMode = UI_PLAY_FORWARD;
            } else {
                HUD_RECORD(scene, 5)->frame = 10 << 16;
                HUD_RECORD(scene, 5)->playMode = UI_PLAY_STOP;
            }
        }

        if (g_Batter.chargeStatus != CHARGE_SWING_STAGE_NONE && g_Batter.swingInd != 0) {
            if (scene->burstShown == 0) {
                HUD_RECORD(scene, 6)->flags |= UI_FLAG_VISIBLE;
                HUD_RECORD(scene, 6)->frame = frame << 16;
                HUD_RECORD(scene, 7)->frame = 0;
                HUD_RECORD(scene, 7)->playMode = UI_PLAY_FORWARD;
                scene->burstShown = 1;
            }
        } else {
            HUD_RECORD(scene, 6)->flags &= ~UI_FLAG_VISIBLE;
            scene->burstShown = 0;
        }
    } else {
        removeGraphicsElementFromScene((DrawingSceneStruct*)scene);
        removeCurrentDrawingItem();
    }
}

