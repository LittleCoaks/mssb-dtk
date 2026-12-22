#define SQRT2_LINKAGE static
#include "game/replay/replay_inputs.h"
#define REP_HEADER_DATA_FN getRepHeaderData_replayInputs
#include "header_rep_data.h"
#include "game/replay/replay_state.h"
#include "game/stats/stat_tracking.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/camera/camera.h"
#include "game/camera/camera_script.h"
#include "game/match_setup/scene_skip.h"
#include "game/animation/scene_effects.h"
#include "game/sound/m_sound.h"
#include "game/ball/ball_visuals.h"
#include "game/stadium/stadium_framework.h"
#include "main/ui/File_0x800204cc.h"
#include "Dolphin/stl.h"
#include "musyx/musyx.h"

extern void setScissorMode(int mode);
extern void fn_8001B224(void);
extern void fn_3_21C7C(int a, int b);

extern u8 us80893314[];
extern u8 us80893310[];
extern u8 lbl_3_common_bss_32220[];
extern u8 g_UnkThrowing_31ACC[];
extern u8 g_UnkAnimation_31EAC[];
extern u8 g_RunnerAnimSlots[];
extern u8 animRelated[];

// Common .bss owned by this TU (0x13748-0x31ACC). MWCC emits common symbols in
// reverse definition order, so they are defined last-to-first here. mwld
// inflates the first one (g_ReplayCopies) to the size of the whole group
// (0x114BC); its real size is 0x45F4.
UnkSimulationRelatedStruct g_UnkSimulation_31AC0;
AIStruct g_AiLogic;
GameControlsStruct g_GameLogic;
inMemBallsStrikesOuts g_BallsStrikesOuts;
GameScoresControlsStruct g_Scores;
g_FieldingLogic_s g_FieldingLogic;
g_RunningLogic_s g_RunningLogic;
InMemBallType g_Ball;
InMemPitcherType g_Pitcher;
InMemBatterType g_Batter;
InMemFielder g_Fielders[9];
InMemRunnerType g_Runners[4];
g_Stats_s g_Stats;
ReplayFrame g_ReplayLogic[REPLAY_MAX_FRAMES];
PlaySnapshot g_ReplayCopies;

static u32 lbl_3_bss_1748[6];


// Puts the state from the start of the play back and replays the recorded inputs on it.
// .text:0x0007C9D8 size:0x4B8 mapped:0x806BBA6C
void replay_start(int alreadyReplayingInd) {
    int i;

    if (alreadyReplayingInd == 0) {
        replay_saveLiveState();
    }
    memcpy(&g_GameLogic, PLAY_START(gameLogic), sizeof(g_GameLogic));
    memcpy(&g_BallsStrikesOuts, PLAY_START(ballsStrikesOuts), sizeof(g_BallsStrikesOuts));
    memcpy(&g_Scores, PLAY_START(scores), sizeof(g_Scores));
    memcpy(&g_Ball, PLAY_START(ball), sizeof(g_Ball));
    memcpy(&g_Pitcher, PLAY_START(pitcher), sizeof(g_Pitcher));
    memcpy(&g_Batter, PLAY_START(batter), sizeof(g_Batter));
    memcpy(&g_AiLogic, PLAY_START(aiLogic), sizeof(g_AiLogic));
    memcpy(&g_FieldingLogic, PLAY_START(fieldingLogic), sizeof(g_FieldingLogic));
    memcpy(&g_RunningLogic, PLAY_START(runningLogic), sizeof(g_RunningLogic));
    memcpy(g_Fielders, PLAY_START(fielders), sizeof(g_Fielders));
    memcpy(g_Runners, PLAY_START(runners), sizeof(g_Runners));
    memcpy(BatterStats_P1_P2, PLAY_START(batterStats), sizeof(BatterStats_P1_P2));
    memcpy(PitcherStats_P1_P2, PLAY_START(pitcherStats), sizeof(PitcherStats_P1_P2));
    memcpy(us80893314, PLAY_START(us80893314), 6);
    memcpy(us80893310, PLAY_START(us80893310), 4);
    memcpy(lbl_3_common_bss_32220, PLAY_START(batterAnim), 0xE);
    memcpy(g_UnkThrowing_31ACC, PLAY_START(unkThrowing), 0x14);
    memcpy(g_UnkAnimation_31EAC, PLAY_START(unkAnimation), 0x2F4);
    memcpy(g_RunnerAnimSlots, PLAY_START(runnerAnimSlots), 0x80);
    g_Stats.replayInd = 1;
    g_Stats.playFrameCounter = 0;
    useReplayInputs();
    camera_resetForAtBat();
    newAtBatPlaySound();
    animRelated[0xC8] = 0;
    fn_8001B224();
    initStadiumObjectData();
    for (i = 0; i < 13; i++) {
        fn_3_21C7C(i, 1);
    }
    sound_crowd_EffectsStruct._34 = 0;
}

// .text:0x0007C7AC size:0x22C mapped:0x806BB840
void replay_saveLiveState(void) {
    memcpy(&g_ReplayCopies.gameLogic, &g_GameLogic, sizeof(g_GameLogic));
    memcpy(&g_ReplayCopies.ballsStrikesOuts, &g_BallsStrikesOuts, sizeof(g_BallsStrikesOuts));
    memcpy(&g_ReplayCopies.scores, &g_Scores, sizeof(g_Scores));
    memcpy(&g_ReplayCopies.ball, &g_Ball, sizeof(g_Ball));
    memcpy(&g_ReplayCopies.pitcher, &g_Pitcher, sizeof(g_Pitcher));
    memcpy(&g_ReplayCopies.batter, &g_Batter, sizeof(g_Batter));
    memcpy(&g_ReplayCopies.aiLogic, &g_AiLogic, sizeof(g_AiLogic));
    memcpy(&g_ReplayCopies.fieldingLogic, &g_FieldingLogic, sizeof(g_FieldingLogic));
    memcpy(&g_ReplayCopies.runningLogic, &g_RunningLogic, sizeof(g_RunningLogic));
    memcpy(g_ReplayCopies.fielders, g_Fielders, sizeof(g_Fielders));
    memcpy(g_ReplayCopies.runners, g_Runners, sizeof(g_Runners));
    memcpy(g_ReplayCopies.batterStats, BatterStats_P1_P2, sizeof(BatterStats_P1_P2));
    memcpy(g_ReplayCopies.pitcherStats, PitcherStats_P1_P2, sizeof(PitcherStats_P1_P2));
    memcpy(g_ReplayCopies.us80893314, us80893314, 6);
    memcpy(g_ReplayCopies.us80893310, us80893310, 4);
    memcpy(g_ReplayCopies.batterAnim, lbl_3_common_bss_32220, 0xE);
    memcpy(g_ReplayCopies.unkThrowing, g_UnkThrowing_31ACC, 0x14);
    memcpy(g_ReplayCopies.unkAnimation, g_UnkAnimation_31EAC, 0x2F4);
    memcpy(g_ReplayCopies.runnerAnimSlots, g_RunnerAnimSlots, 0x80);
}

// Must stay a real call: replay_start would otherwise inline it.
#pragma dont_inline on
// .text:0x0007C4E4 size:0x2C8 mapped:0x806BB578
void useReplayInputs(void) {
    int i;

    if (g_Stats.playFrameCounter >= g_Stats._0028) {
        replaceGameStructs_postReplay(1);
        return;
    }
    if (g_Stats.playFrameCounter + 7 == g_Stats._0028 && g_Stats.replayReason != REPLAY_REASON_HOME_RUN && g_Stats.replayReason != REPLAY_REASON_LONG_HOME_RUN) {
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
    }
    for (i = 0; i < 2; i++) {
        g_Controls[g_Stats.replayPort[i]].buttonInput = g_ReplayLogic[g_Stats.playFrameCounter].pad[i].buttonInput;
        g_Controls[g_Stats.replayPort[i]].newButtonInput = g_ReplayLogic[g_Stats.playFrameCounter].pad[i].newButtonInput;
        g_Controls[g_Stats.replayPort[i]].right_left = g_ReplayLogic[g_Stats.playFrameCounter].pad[i].right_left;
        g_Controls[g_Stats.replayPort[i]].up_down = g_ReplayLogic[g_Stats.playFrameCounter].pad[i].up_down;
        g_Controls[g_Stats.replayPort[i]].controlStickAngle = g_ReplayLogic[g_Stats.playFrameCounter].pad[i].controlStickAngle;
        {
            f32 mag = dolsqrtf2((f32)g_Controls[g_Stats.replayPort[i]].right_left * (f32)g_Controls[g_Stats.replayPort[i]].right_left +
                                (f32)g_Controls[g_Stats.replayPort[i]].up_down * (f32)g_Controls[g_Stats.replayPort[i]].up_down);
            mag -= 16.0f;
            if (mag > 56.0f) {
                mag = 56.0f;
            }
            g_Controls[g_Stats.replayPort[i]].controlStickMagnitude = 64.0f * mag / 56.0f;
        }
    }
    g_Stats.playFrameCounter++;
}

#pragma dont_inline reset
// .text:0x0007C1FC size:0x2E8 mapped:0x806BB290
void replaceGameStructs_postReplay(int resetCameraInd) {
    g_Stats_s* stats = &g_Stats;

    stats->replayInd = 0;
    stats->replayPending = 0;
    memcpy(&g_GameLogic, &g_ReplayCopies.gameLogic, sizeof(g_GameLogic));
    memcpy(&g_BallsStrikesOuts, &g_ReplayCopies.ballsStrikesOuts, sizeof(g_BallsStrikesOuts));
    memcpy(&g_Scores, &g_ReplayCopies.scores, sizeof(g_Scores));
    memcpy(&g_Ball, &g_ReplayCopies.ball, sizeof(g_Ball));
    memcpy(&g_Pitcher, &g_ReplayCopies.pitcher, sizeof(g_Pitcher));
    memcpy(&g_Batter, &g_ReplayCopies.batter, sizeof(g_Batter));
    memcpy(&g_AiLogic, &g_ReplayCopies.aiLogic, sizeof(g_AiLogic));
    memcpy(&g_FieldingLogic, &g_ReplayCopies.fieldingLogic, sizeof(g_FieldingLogic));
    memcpy(&g_RunningLogic, &g_ReplayCopies.runningLogic, sizeof(g_RunningLogic));
    memcpy(g_Fielders, g_ReplayCopies.fielders, sizeof(g_Fielders));
    memcpy(g_Runners, g_ReplayCopies.runners, sizeof(g_Runners));
    memcpy(BatterStats_P1_P2, g_ReplayCopies.batterStats, sizeof(BatterStats_P1_P2));
    memcpy(PitcherStats_P1_P2, g_ReplayCopies.pitcherStats, sizeof(PitcherStats_P1_P2));
    memcpy(us80893314, g_ReplayCopies.us80893314, 6);
    memcpy(us80893310, g_ReplayCopies.us80893310, 4);
    memcpy(lbl_3_common_bss_32220, g_ReplayCopies.batterAnim, 0xE);
    memcpy(g_UnkThrowing_31ACC, g_ReplayCopies.unkThrowing, 0x14);
    memcpy(g_UnkAnimation_31EAC, g_ReplayCopies.unkAnimation, 0x2F4);
    memcpy(g_RunnerAnimSlots, g_ReplayCopies.runnerAnimSlots, 0x80);
    if (g_Stats.replayReason != REPLAY_REASON_HOME_RUN && stats->replayReason != REPLAY_REASON_LONG_HOME_RUN) {
        camScript_stop();
        if (resetCameraInd != 0) {
            camScript_releaseFov();
            camera_resetForAtBat();
        }
    }
    setScissorMode(1);
    sound_crowd_EffectsStruct._2A = 1;
    sound_crowd_EffectsStruct._24 = 1;
    transitionToReplay();
    sound_crowd_EffectsStruct._33 = 2;
    ballTrail_startFade(0);
    pauseAnimations();
    pauseStateOnStadiums();
    fn_3_B902C();
    if (lbl_3_bss_1748[0] != 0) {
        sndFXKeyOff(lbl_3_bss_1748[0]);
    }
}

// .text:0x0007C194 size:0x68 mapped:0x806BB228
BOOL checkReplaySkipButton(void) {
    if (g_Stats.playFrameCounter < 0x5A) {
        return FALSE;
    }
    if (g_Stats.playFrameCounter > g_Stats._0028 - 0x3C) {
        return FALSE;
    }
    return checkForButtonPressToSkip(1, 0x1100) != 0;
}

// .text:0x0007C190 size:0x4 mapped:0x806BB224
void fn_3_7C190(void) {
    return;
}

// .text:0x0007BC20 size:0x570 mapped:0x806BACB4
void determineIfReplayShouldPlay(void) {
    s32 reason = REPLAY_REASON_NONE;
    int arg = 0;
    InMemBallType* ball = &g_Ball;
    inMemBallsStrikesOuts* strikes = &g_BallsStrikesOuts;
    int result;
    int count;
    int count2;

    if (g_GameLogic.freeFieldingPracticeInd != 0) {
        return;
    }
    if (ball->deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
        reason = REPLAY_REASON_HOME_RUN;
        if (storedInningInfo.goAheadRunOccurrences != 0) {
            reason = REPLAY_REASON_GO_AHEAD_HOME_RUN;
        }
        if (g_Ball.homeRunClassification == 1) {
            reason = REPLAY_REASON_LONG_HOME_RUN;
        }
    } else if (g_Scores._C2 != 0) {
        result = storedInningInfo.abResultTemporary;
        if (result >= DETAILED_RESULT_RBI_TRIPLE && result <= DETAILED_RESULT_RBI_HIT_BASE_PENDING) {
            reason = REPLAY_REASON_RBI_HIT;
            if (reason == REPLAY_REASON_RBI_HIT) {
                InMemRunnerType* runner = &g_Runners[0];
                if (strikes->outs != 3 && runner->runnerStatus != RUNNER_STATUS_OUT_DURING_PLAY &&
                    runner->runnerStatus != RUNNER_STATUS_SCORED_DURING_PLAY) {
                    reason = REPLAY_REASON_RBI_HIT_BATTER_SAFE;
                }
            }
            if (ball->fielderWithBallIndexStored2 != 6 && ball->fielderWithBallIndexStored2 != 7 &&
                ball->fielderWithBallIndexStored2 != 8) {
                arg = reason;
                reason = REPLAY_REASON_OTHER;
            }
            if (g_pCamera->scripts[0].deadBallReason == DEAD_BALL_REASON_GROUND_RULE_DOUBLE) {
                arg = reason;
                reason = REPLAY_REASON_OTHER;
            }
        }
        if (result == DETAILED_RESULT_SAC_FLY) {
            if (g_Scores._A6 <= 1) {
                reason = REPLAY_REASON_SAC_FLY;
            } else if (g_Scores._A6 <= 1 && g_Scores._pad_AC >= 3) { // BUG: never true, the test above has the same bound
                reason = REPLAY_REASON_SAC_FLY;
            }
            if (storedInningInfo.goAheadRunOccurrences != 0) {
                reason = REPLAY_REASON_GO_AHEAD_SAC_FLY;
            }
        }
        result = g_Scores.scores[g_GameLogic.homeTeamBattingInd_fieldingTeam].total -
                 g_Scores.scores[g_GameLogic.awayTeamBattingInd_battingTeam].total;
        if (result > 4 || result < -4) {
            reason = REPLAY_REASON_NONE;
        }
    } else {
        inMemCamera* cam = g_pCamera;
        BOOL gameEnding = g_GameLogic.EventTriggers_EndOfGame;

        if (cam->scripts[0].outsBeforePlay >= 2) {
            if (gameEnding) {
                if (cam->scripts[0].bigPlayFielderFrame > 0 &&
                    (storedInningInfo.abResultTemporary == DETAILED_RESULT_FLY_OUT || storedInningInfo.abResultTemporary == DETAILED_RESULT_LINE_OUT ||
                     storedInningInfo.abResultTemporary == DETAILED_RESULT_FLY_OUT_DOUBLE_PLAY)) {
                    reason = REPLAY_REASON_BIG_CATCH;
                } else if (cam->scripts[0].bigPlayFielderFrame > 0 && storedInningInfo.abResultTemporary >= DETAILED_RESULT_FORCE_OUT_AT_OTHER_BASE &&
                           storedInningInfo.abResultTemporary <= DETAILED_RESULT_UNUSED_1B) {
                    reason = REPLAY_REASON_BIG_FORCE_OUT;
                }
            } else {
                count = 0;
                if (g_Runners[1].rosterID != -1) {
                    count = 1;
                }
                if (g_Runners[2].rosterID != -1) {
                    count++;
                }
                if (g_Runners[3].rosterID != -1) {
                    count++;
                }
                if (g_Scores._A6 <= 4 && count == 3) {
                    if (cam->scripts[0].bigPlayFielderFrame > 0 &&
                    (storedInningInfo.abResultTemporary == DETAILED_RESULT_FLY_OUT || storedInningInfo.abResultTemporary == DETAILED_RESULT_LINE_OUT ||
                     storedInningInfo.abResultTemporary == DETAILED_RESULT_FLY_OUT_DOUBLE_PLAY)) {
                    reason = REPLAY_REASON_BIG_CATCH;
                } else if (cam->scripts[0].bigPlayFielderFrame > 0 && storedInningInfo.abResultTemporary >= DETAILED_RESULT_FORCE_OUT_AT_OTHER_BASE &&
                           storedInningInfo.abResultTemporary <= DETAILED_RESULT_UNUSED_1B) {
                    reason = REPLAY_REASON_BIG_FORCE_OUT;
                }
                }
                count2 = 0;
                if (g_Runners[2].rosterID != -1) {
                    count2 = 1;
                }
                if (g_Runners[3].rosterID != -1) {
                    count2++;
                }
                if (g_Scores._A6 <= count2 && count2 > 0) {
                    if (cam->scripts[0].bigPlayFielderFrame > 0 &&
                    (storedInningInfo.abResultTemporary == DETAILED_RESULT_FLY_OUT || storedInningInfo.abResultTemporary == DETAILED_RESULT_LINE_OUT ||
                     storedInningInfo.abResultTemporary == DETAILED_RESULT_FLY_OUT_DOUBLE_PLAY)) {
                    reason = REPLAY_REASON_BIG_CATCH;
                } else if (cam->scripts[0].bigPlayFielderFrame > 0 && storedInningInfo.abResultTemporary >= DETAILED_RESULT_FORCE_OUT_AT_OTHER_BASE &&
                           storedInningInfo.abResultTemporary <= DETAILED_RESULT_UNUSED_1B) {
                    reason = REPLAY_REASON_BIG_FORCE_OUT;
                }
                }
            }
        }
        result = storedInningInfo.abResultTemporary;
        if (result >= DETAILED_RESULT_STRIKEOUT_SWINGING && result <= DETAILED_RESULT_STRIKEOUT_MISSED_BUNT && cam->scripts[0].outsBeforePlay == 2) {
            if (g_GameLogic.EventTriggers_EndOfGame) {
                reason = REPLAY_REASON_STRIKEOUT;
            } else {
                count = 0;
                if (g_Runners[1].rosterID != -1) {
                    count = 1;
                }
                if (g_Runners[2].rosterID != -1) {
                    count++;
                }
                if (g_Runners[3].rosterID != -1) {
                    count++;
                }
                if (g_Scores._A6 <= 4 && count == 3) {
                    reason = REPLAY_REASON_STRIKEOUT;
                }
                count2 = 0;
                if (g_Runners[2].rosterID != -1) {
                    count2 = 1;
                }
                if (g_Runners[3].rosterID != -1) {
                    count2++;
                }
                if (g_Scores._A6 <= count2 && count2 > 0) {
                    reason = REPLAY_REASON_STRIKEOUT;
                }
            }
        }
    }

    if (reason == REPLAY_REASON_NONE) {
        return;
    }
    switch (reason) {
    case REPLAY_REASON_HOME_RUN:
    case REPLAY_REASON_GO_AHEAD_HOME_RUN:
        g_Stats.replayReason = REPLAY_REASON_HOME_RUN;
        break;
    case REPLAY_REASON_LONG_HOME_RUN:
        g_Stats.replayReason = REPLAY_REASON_LONG_HOME_RUN;
        break;
    case REPLAY_REASON_RBI_HIT:
    case REPLAY_REASON_10:
        g_Stats.replayReason = REPLAY_REASON_RBI_HIT;
        break;
    case REPLAY_REASON_RBI_HIT_BATTER_SAFE:
        g_Stats.replayReason = REPLAY_REASON_RBI_HIT_BATTER_SAFE;
        break;
    case REPLAY_REASON_SAC_FLY:
        g_Stats.replayReason = REPLAY_REASON_SAC_FLY;
        break;
    case REPLAY_REASON_STRIKEOUT:
        g_Stats.replayReason = REPLAY_REASON_STRIKEOUT;
        break;
    case REPLAY_REASON_BIG_CATCH:
        g_Stats.replayReason = REPLAY_REASON_BIG_CATCH;
        break;
    case REPLAY_REASON_BIG_FORCE_OUT:
        g_Stats.replayReason = REPLAY_REASON_OTHER;
        g_Stats.replayArg = 0;
        break;
    case REPLAY_REASON_GO_AHEAD_SAC_FLY:
        g_Stats.replayReason = REPLAY_REASON_GO_AHEAD_SAC_FLY;
        break;
    default:
        g_Stats.replayReason = REPLAY_REASON_OTHER;
        g_Stats.replayArg = arg;
        break;
    }
    g_Stats.replayPending = 1;
}
