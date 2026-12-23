#define SQRT2_LINKAGE static
#include "game/stats/result_stats.h"
#include "game/challenge/star_missions.h"
#include "game/challenge/scout_state.h"
#include "game/challenge/star_mission_data.h"
#include "game/baserunning/runner_types.h"
#include "game/fielding/fielder_types.h"
#include "game/replay/replay_inputs.h"
#include "game/stats/at_bat_types.h"
#include "main/frontend/game_settings_types.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/roster_data.h"
#include "game/math/game_math.h"
#include "game/baserunning/runner.h"

// Bytes of save_state.c's SaveMirror. Its real type gives different registers here.
extern u8 g_SaveMirror[];

#define NO_HITTER_TRACKER storedInningInfo.noHitterTracker[g_GameLogic.fieldingTeamIsHome]

#define SAT_INC_U8(x)     \
    if ((x) < 0xFE) {     \
        (x)++;            \
    } else {              \
        (x) = 0xFF;       \
    }
#define SAT_INC_U16(x)    \
    if ((x) < 0xFFFE) {   \
        (x)++;            \
    } else {              \
        (x) = 0xFFFF;     \
    }

static inline void mvpAddStatPoints(int* score, int team, int k) {
    *score += mvpPointWeights.homeRun * BatterStats_P1_P2[team][k].HomeRuns;
    *score += mvpPointWeights.batterStat22 * BatterStats_P1_P2[team][k]._22;
    *score += mvpPointWeights.bigPlay * BatterStats_P1_P2[team][k].BigPlays;
    *score += mvpPointWeights.strikeout * PitcherStats_P1_P2[team][k].strikeouts;
    *score += mvpPointWeights.rbi * BatterStats_P1_P2[team][k].RBI;
    *score += mvpPointWeights.hitOrWalk * (BatterStats_P1_P2[team][k].Hits +
                                           BatterStats_P1_P2[team][k].Walks_4Balls +
                                           BatterStats_P1_P2[team][k].Walks_Hit);
    *score += mvpPointWeights.stolenBase * BatterStats_P1_P2[team][k].BasesStolen;
}

// .text:0x00076D08 size:0xC0C mapped:0x806B5D9C
void updateStatsBasedOnABResult(int rosterID, int result, int fielder, int rbis) {
    int pitcherSlot;
    StatisticsBatter* batter;
    StatisticsPitcher* pitcher;
    int count;
    int idx;
    int i;

    count = 0;
    pitcherSlot = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0];
    batter = &BatterStats_P1_P2[g_GameLogic.teamBatting][rosterID];
    pitcher = &PitcherStats_P1_P2[g_GameLogic.teamFielding][pitcherSlot];
    SAT_INC_U8(batter->plateAppearances);

    idx = g_GameLogic.currentBatterPerTeam[g_GameLogic.battingTeamIsHome] +
          (storedInningInfo.timesThroughLineup[g_GameLogic.battingTeamIsHome] - 1) * PLAYERS_PER_TEAM - 1;
    if (idx >= (int)ARRAY_COUNT(abResultList.results[0])) {
        for (i = 0; i < (int)ARRAY_COUNT(abResultList.results[0]) - 1; i++) {
            plateAppearanceLog[g_GameLogic.teamBatting][i].inning = plateAppearanceLog[g_GameLogic.teamBatting][i + 1].inning;
            plateAppearanceLog[g_GameLogic.teamBatting][i].battingOrder = plateAppearanceLog[g_GameLogic.teamBatting][i + 1].battingOrder;
            plateAppearanceLog[g_GameLogic.teamBatting][i].rosterID = plateAppearanceLog[g_GameLogic.teamBatting][i + 1].rosterID;
            plateAppearanceLog[g_GameLogic.teamBatting][i].result = plateAppearanceLog[g_GameLogic.teamBatting][i + 1].result;
            plateAppearanceLog[g_GameLogic.teamBatting][i].fielder = plateAppearanceLog[g_GameLogic.teamBatting][i + 1].fielder;
            plateAppearanceLog[g_GameLogic.teamBatting][i].rbis = plateAppearanceLog[g_GameLogic.teamBatting][i + 1].rbis;
            abResultList.results[g_GameLogic.teamBatting][i] = abResultList.results[g_GameLogic.teamBatting][i + 1];
        }
        idx = (int)ARRAY_COUNT(abResultList.results[0]) - 1;
    }
    plateAppearanceLog[g_GameLogic.teamBatting][idx].inning = (u8)g_Scores.Inning;
    plateAppearanceLog[g_GameLogic.teamBatting][idx].battingOrder =
        g_GameLogic.currentBatterPerTeam[g_GameLogic.battingTeamIsHome];
    plateAppearanceLog[g_GameLogic.teamBatting][idx].rosterID = rosterID;
    plateAppearanceLog[g_GameLogic.teamBatting][idx].result = result;
    plateAppearanceLog[g_GameLogic.teamBatting][idx].fielder = (u8)fielder;
    plateAppearanceLog[g_GameLogic.teamBatting][idx].rbis = rbis;
    abResultList.results[g_GameLogic.teamBatting][idx] = storedInningInfo.abResultFinal;
    if (result == AT_BAT_RESULT_HOME_RUN) {
        int angle = calculateAngleFromCoordinates(g_Ball.landingSpotLocation.x, g_Ball.landingSpotLocation.z);
        if (angle < 0x380) {
            plateAppearanceLog[g_GameLogic.teamBatting][idx].fielder = FIELDING_POSITION_RIGHT_FIELD;
        } else if (angle < 0x480) {
            plateAppearanceLog[g_GameLogic.teamBatting][idx].fielder = FIELDING_POSITION_CENTER_FIELD;
        } else {
            plateAppearanceLog[g_GameLogic.teamBatting][idx].fielder = FIELDING_POSITION_LEFT_FIELD;
        }
    }

    switch (result) {
    case AT_BAT_RESULT_STRIKEOUT:
        SAT_INC_U8(batter->Strikeouts);
        count = 1;
        break;
    case AT_BAT_RESULT_WALK:
        SAT_INC_U8(batter->Walks_4Balls);
        break;
    case AT_BAT_RESULT_HIT_BY_PITCH:
        SAT_INC_U8(batter->Walks_Hit);
        break;
    case AT_BAT_RESULT_SINGLE:
        SAT_INC_U8(batter->Singles);
        SAT_INC_U8(batter->Hits);
        count = 1;
        break;
    case AT_BAT_RESULT_DOUBLE:
        SAT_INC_U8(batter->Doubles);
        SAT_INC_U8(batter->Hits);
        count = 1;
        break;
    case AT_BAT_RESULT_TRIPLE:
        SAT_INC_U8(batter->Triples);
        SAT_INC_U8(batter->Hits);
        count = 1;
        break;
    case AT_BAT_RESULT_HOME_RUN:
        SAT_INC_U8(batter->HomeRuns);
        SAT_INC_U8(batter->Hits);
        count = 1;
        stats_recordHomeRunHitter();
        break;
    case AT_BAT_RESULT_BUNT:
        SAT_INC_U8(batter->BuntSuccesses);
        break;
    case AT_BAT_RESULT_SAC_FLY:
        SAT_INC_U8(batter->SacFlies);
        break;
    case AT_BAT_RESULT_DOUBLE_PLAY:
        SAT_INC_U8(batter->GIDP);
        count = 1;
        break;
    default:
        count = 1;
        break;
    }

    if (batter->AtBats < 0xFF - count) {
        batter->AtBats += count;
    } else {
        batter->AtBats = 0xFF;
    }
    if (batter->RBI < 0xFF - rbis) {
        batter->RBI += rbis;
    } else {
        batter->RBI = 0xFF;
    }
    if (g_RunningLogic.runnersInScoringPosition != 0) {
        if (batter->AB_W_RISP < 0xFF - count) {
            batter->AB_W_RISP += count;
        } else {
            batter->AB_W_RISP = 0xFF;
        }
        if (result >= AT_BAT_RESULT_SINGLE && result <= AT_BAT_RESULT_HOME_RUN) {
            SAT_INC_U8(batter->hits_W_RISP);
        }
        if (result == AT_BAT_RESULT_HOME_RUN) {
            SAT_INC_U8(batter->HR_W_RISP);
        }
        if (rbis != 0) {
            if (batter->RBI_W_RISP < 0xFF - rbis) {
                batter->RBI_W_RISP += rbis;
            } else {
                batter->RBI_W_RISP = 0xFF;
            }
        }
    }

    count = g_Scores.scores[g_GameLogic.battingTeamIsHome].total - g_Scores.battingTeamScoreAtStartOfPlay;
    for (i = (int)ARRAY_COUNT(g_Runners) - 1; i >= 0; i--) {
        if (count <= 0) {
            break;
        }
        if (g_Runners[i].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
            SAT_INC_U8(BatterStats_P1_P2[g_GameLogic.teamBatting][g_Runners[i].rosterID].runs);
            count--;
#if VERSION >= VERSION_JP // the demos count the CPU team's runs for the star missions too
            if (g_d_GameSettings.exhibitionMatchInd == 0 && g_GameLogic.teamBatting == scoutState.humanTeam) {
#else
            if (g_d_GameSettings.exhibitionMatchInd == 0) {
#endif
                starMissionsQuantityBased(STAR_MISSION_EVENT_RUN_SCORED, g_Runners[i].rosterID);
            }
        }
    }

    g_Scores.lastPitcher[g_GameLogic.fieldingTeamIsHome] = pitcherSlot;
    SAT_INC_U16(pitcher->battersFaced);
    if (pitcher->outsAsPitcher < 0xFF - g_BallsStrikesOuts.outs - g_BallsStrikesOuts.storedOuts) {
        pitcher->outsAsPitcher += g_BallsStrikesOuts.outs - g_BallsStrikesOuts.storedOuts;
    } else {
        pitcher->outsAsPitcher = 0xFF;
    }
    if (g_Scores.scores[g_GameLogic.fieldingTeamIsHome].total >
        g_Scores.scores[g_GameLogic.battingTeamIsHome].total) {
        pitchingInfo_A_H[g_GameLogic.fieldingTeamIsHome][pitcherSlot].outsWhileLeading +=
            g_BallsStrikesOuts.outs - g_BallsStrikesOuts.storedOuts;
    }
    if (result >= AT_BAT_RESULT_SINGLE && result <= AT_BAT_RESULT_HOME_RUN) {
        SAT_INC_U16(pitcher->hitsAllowed);
    }
    if (result == AT_BAT_RESULT_HOME_RUN) {
        SAT_INC_U16(pitcher->homeRunsAllowed);
    }
    if (result == AT_BAT_RESULT_STRIKEOUT) {
        SAT_INC_U8(pitcher->strikeouts);
    }
    if (result == AT_BAT_RESULT_WALK) {
        if (g_BallsStrikesOuts.pitcherChargedWithWalk >= 0) {
            SAT_INC_U16(PitcherStats_P1_P2[g_GameLogic.teamFielding][g_BallsStrikesOuts.pitcherChargedWithWalk].walks);
        } else {
            SAT_INC_U16(pitcher->walks);
        }
    }
    if (result == AT_BAT_RESULT_HIT_BY_PITCH) {
        SAT_INC_U16(pitcher->battersHit);
    }

    if (NO_HITTER_TRACKER != NO_HITTER_STATE_NONE) {
        if (storedInningInfo.pitchersUsed[g_GameLogic.fieldingTeamIsHome] > 1) {
            NO_HITTER_TRACKER = NO_HITTER_STATE_NONE;
        } else {
            if (NO_HITTER_TRACKER == NO_HITTER_STATE_PERFECT) {
                if ((u32)(result - AT_BAT_RESULT_WALK) <= AT_BAT_RESULT_HIT_BY_PITCH - AT_BAT_RESULT_WALK ||
                    result == AT_BAT_RESULT_ERROR || result == AT_BAT_RESULT_FIELDERS_CHOICE) {
                    NO_HITTER_TRACKER = NO_HITTER_STATE_RUNNER_ALLOWED;
                }
            }
            if (NO_HITTER_TRACKER != NO_HITTER_STATE_NONE) {
                if ((u32)(result - AT_BAT_RESULT_SINGLE) <= AT_BAT_RESULT_HOME_RUN - AT_BAT_RESULT_SINGLE ||
                    g_Scores.scores[g_GameLogic.battingTeamIsHome].total > 0 ||
                    StatsScreenScores.pitcherLog[g_GameLogic.teamFielding][1].pitcher >= 0) {
                    NO_HITTER_TRACKER = NO_HITTER_STATE_NONE;
                }
            }
        }
    }

    if (g_FieldingLogic.processErrorCode == FIELDING_ERROR_CONFIRMED) {
        SAT_INC_U8(g_Scores.stealSuccesses[g_GameLogic.fieldingTeamIsHome]);
        SAT_INC_U8(BatterStats_P1_P2[g_GameLogic.teamFielding][g_Fielders[g_FieldingLogic.lastThrowingFielder].rosterLocation]
                       .runnersAdvancedAgainst);
    }
    if (g_Ball.fielderWithBallIndexStored >= 0 && g_Ball.fielderWithBallIndexStored <= FIELDING_POSITION_RIGHT_FIELD) {
        SAT_INC_U8(BatterStats_P1_P2[g_GameLogic.teamFielding][g_Fielders[g_Ball.fielderWithBallIndexStored].rosterLocation]
                       .fielder_playsInvolvedIn);
    }
    if (g_FieldingLogic.bigPlayPotential == 2) {
        if (g_Ball.fielderWithBallIndexStored2 >= 0) {
            SAT_INC_U8(BatterStats_P1_P2[g_GameLogic.teamFielding]
                                        [g_Fielders[g_Ball.fielderWithBallIndexStored2].rosterLocation]
                           .fielder_playsInvolvedIn);
        }
    }

    StatsScreenScores.scores[g_GameLogic.teamBatting].byInning[g_Scores.Inning - 1] =
        g_Scores.scores[g_GameLogic.battingTeamIsHome].byInning[g_Scores.Inning - 1];
    StatsScreenScores.hits[g_GameLogic.teamBatting].byInning[g_Scores.Inning - 1] =
        g_Scores.hits[g_GameLogic.battingTeamIsHome].byInning[g_Scores.Inning - 1];
    StatsScreenScores.scores[g_GameLogic.teamBatting].total =
        g_Scores.scores[g_GameLogic.battingTeamIsHome].total;
    StatsScreenScores.hits[g_GameLogic.teamBatting].total =
        g_Scores.hits[g_GameLogic.battingTeamIsHome].total;
    StatsScreenScores.stealsAgainst[g_GameLogic.teamBatting] =
        g_Scores.stealSuccesses[g_GameLogic.battingTeamIsHome];
    StatsScreenScores.stealsAgainst[g_GameLogic.teamFielding] =
        g_Scores.stealSuccesses[g_GameLogic.fieldingTeamIsHome];
}

// .text:0x00076C78 size:0x90 mapped:0x806B5D0C
void stats_recordHomeRunHitter(void) {
    int i;

    // BUG: homeRunHitters has 30 entries, so this can write past its end.
    for (i = 0; i < 50; i++) {
        if (StatsScreenScores.homeRunHitters[i] == -1) {
            if (g_GameLogic.teamBatting == 0) {
                StatsScreenScores.homeRunHitters[i] = g_Batter.rosterID;
            } else {
                StatsScreenScores.homeRunHitters[i] = (s8)g_Batter.rosterID + PLAYERS_PER_TEAM;
            }
            return;
        }
    }
}

// .text:0x00076A9C size:0x1DC mapped:0x806B5B30
void steal_pickoff_incrementSteal_runsStats(void) {
    int i;
#if VERSION >= VERSION_JP
    int runs;
#endif

    for (i = 1; i < 4; i++) {
        if ((g_Runners[i].runnerStatus == RUNNER_STATUS_ON_FIELD ||
             g_Runners[i].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) &&
            i != g_Runners[i].currentBase) {
            if (g_FieldingLogic.liveBallReason == PICKOFF_STEAL_CODE_UNUSED_3 && g_Runners[i].steal_forcedBaseToGoToOnWalk == STEAL_FORCED_BASE_NONE) {
                continue;
            }
            if (g_Runners[i].forceOutCd <= FORCE_OUT_TYPE_NOT_FORCED_TO_ADVANCE) {
                SAT_INC_U8(BatterStats_P1_P2[g_GameLogic.teamBatting][g_Runners[i].rosterID].BasesStolen);
                if (g_d_GameSettings.exhibitionMatchInd == 0 && scoutState.humanTeam == g_GameLogic.teamBatting) {
                    starMissionsQuantityBased(STAR_MISSION_EVENT_STOLEN_BASE, g_Runners[i].rosterID);
                }
            }
        }
    }

#if VERSION >= VERSION_JP // the demos don't count the runs scored on a steal or pickoff
    runs = g_Scores.scores[g_GameLogic.battingTeamIsHome].total - g_Scores.battingTeamScoreAtStartOfPlay;
    for (i = 3; i >= 0; i--) {
        if (runs <= 0) {
            break;
        }
        if (g_Runners[i].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
            SAT_INC_U8(BatterStats_P1_P2[g_GameLogic.teamBatting][g_Runners[i].rosterID].runs);
            runs--;
            if (g_d_GameSettings.exhibitionMatchInd == 0 && g_GameLogic.teamBatting == scoutState.humanTeam) {
                starMissionsQuantityBased(STAR_MISSION_EVENT_RUN_SCORED, g_Runners[i].rosterID);
            }
        }
    }
#endif
}

// .text:0x00076558 size:0x544 mapped:0x806B55EC
void endOfGameStats_MVP(void) {
    int k;
    int i;
    s32 j;
    u8 tracker;

    if (g_Scores.winnerCd == 0) {
        StatsScreenScores.winnerSlot = g_GameLogic.homeTeamInd;
    }
    if (g_Scores.winnerCd == 1) {
        StatsScreenScores.winnerSlot = g_GameLogic.homeTeamInd ^ 1;
    }
    if (g_Scores.winnerCd == WINNER_CD_TIE) {
        StatsScreenScores.winnerSlot = WINNER_SLOT_TIE;
    }

    if (g_Scores.winnerCd == 0 || g_Scores.winnerCd == 1) {
        winningPitcher();
        SAT_INC_U8(PitcherStats_P1_P2[StatsScreenScores.winnerSlot][StatsScreenScores.winningPitcher].wins);
        if (g_Scores.pitchersUsed[g_Scores.winnerCd] == 1) {
            SAT_INC_U8(PitcherStats_P1_P2[StatsScreenScores.winnerSlot][StatsScreenScores.winningPitcher].completeGames);
            if (StatsScreenScores.scores[StatsScreenScores.winnerSlot ^ 1].total == 0) {
                SAT_INC_U8(PitcherStats_P1_P2[StatsScreenScores.winnerSlot][StatsScreenScores.winningPitcher].shutouts);
                tracker = storedInningInfo.noHitterTracker[g_Scores.winnerCd];
                if (tracker == NO_HITTER_STATE_PERFECT) {
                    StatsScreenScores.noHitterKind = NO_HITTER_STATE_PERFECT;
                }
                if (tracker == NO_HITTER_STATE_RUNNER_ALLOWED) {
                    StatsScreenScores.noHitterKind = NO_HITTER_STATE_RUNNER_ALLOWED;
                }
            }
        }
        if (StatsScreenScores.winningPitcher != g_Scores.startingPitcher[g_Scores.winnerCd]) {
            SAT_INC_U8(PitcherStats_P1_P2[StatsScreenScores.winnerSlot][StatsScreenScores.winningPitcher].reliefWins);
        }
        StatsScreenScores.losingPitcher = g_Scores.lossPitcherCandidate[g_Scores.winnerCd ^ 1];
        SAT_INC_U8(PitcherStats_P1_P2[StatsScreenScores.winnerSlot ^ 1][g_Scores.lossPitcherCandidate[g_Scores.winnerCd ^ 1]].losses);
        if (g_Scores.pitchersUsed[g_Scores.winnerCd ^ 1] == 1) {
            SAT_INC_U8(PitcherStats_P1_P2[StatsScreenScores.winnerSlot ^ 1][g_Scores.lossPitcherCandidate[g_Scores.winnerCd ^ 1]].completeGames);
        }
        if (g_Scores.savePitcherCandidate[g_Scores.winnerCd] != StatsScreenScores.winningPitcher && g_Scores.savePitcherCandidate[g_Scores.winnerCd] >= 0) {
            StatsScreenScores.savePitcher = g_Scores.savePitcherCandidate[g_Scores.winnerCd];
            SAT_INC_U8(PitcherStats_P1_P2[StatsScreenScores.winnerSlot][g_Scores.savePitcherCandidate[g_Scores.winnerCd]].saves);
        }

        for (i = 0; i < TEAMS_PER_GAME; i++) {
            for (k = 0; k < PLAYERS_PER_TEAM; k++) {
                if (i == g_Scores.winnerCd) {
                    if (k == StatsScreenScores.winningPitcher) {
                        pitchingInfo_A_H[StatsScreenScores.winnerSlot][k].holdEligible = 0;
                    }
                    if (k == StatsScreenScores.savePitcher) {
                        pitchingInfo_A_H[StatsScreenScores.winnerSlot][k].holdEligible = 0;
                    }
                }
                if (i == (g_Scores.winnerCd ^ 1)) {
                    if (k == StatsScreenScores.losingPitcher) {
                        pitchingInfo_A_H[StatsScreenScores.winnerSlot ^ 1][k].holdEligible = 0;
                    }
                }
            }
        }
    }

    for (j = 0; j < PLAYERS_PER_TEAM; j++) {
        PitcherStats_P1_P2[0][j].holds += pitchingInfo_A_H[0][j].holdEligible;
        PitcherStats_P1_P2[1][j].holds += pitchingInfo_A_H[1][j].holdEligible;
    }
    StatsScreenScores.inning = g_Scores.Inning;
    MVPCalculation();
    if (g_d_GameSettings.exhibitionMatchInd == 0) {
        starMissionsWholeGame();
    }
}

static inline s8 readStarter(s8* slot) {
    return *slot;
}

// .text:0x00076174 size:0x3E4 mapped:0x806B5208
void winningPitcher(void) {
    s16 winner = g_Scores.winnerCd;
    int team = winner ^ g_GameLogic.homeTeamInd;
    StatisticsPitcher* incumbent;
    StatisticsPitcher* candidate;
    s8 starter;
    int bestSlot;
    StatisticsPitcher* pitchers;
    s8* starterSlot;
    int j;
    int pitcherAtLeadChange;
    int bestOuts;
    int k;

    if (g_Scores.pitchersUsed[winner] == 1) {
        StatsScreenScores.winningPitcher = g_Scores.startingPitcher[winner];
        return;
    }
    if (g_Scores.scores[1].byInning[g_Scores.Inning - 1] > 0 && winner == 1) {
        StatsScreenScores.winningPitcher = g_Scores.lastPitcher[winner];
        return;
    }
    if (g_Scores.Inning < 5) {
        StatsScreenScores.winningPitcher = g_Scores.lastPitcher[winner];
        return;
    }

    pitcherAtLeadChange = g_Scores.winPitcherCandidate[winner];
    candidate = &PitcherStats_P1_P2[team][pitcherAtLeadChange];
    if (g_Scores.starterLeadState[winner] == STARTER_LEAD_STATE_STARTER) {
        if (g_Scores.Inning == 5) {
            if (candidate->outsAsPitcher >= 12) {
                StatsScreenScores.winningPitcher = g_Scores.startingPitcher[winner];
                return;
            }
        } else {
            if (candidate->outsAsPitcher >= 15) {
                StatsScreenScores.winningPitcher = g_Scores.startingPitcher[winner];
                return;
            }
        }
        pitchers = PitcherStats_P1_P2[team];
        bestOuts = 0;
        bestSlot = -1;
        for (k = 0; k < PLAYERS_PER_TEAM; k++) {
            candidate = &pitchers[k];
            if (candidate->battersFaced != 0 && pitcherAtLeadChange != k) {
                if (bestSlot == -1) {
                    bestOuts = candidate->outsAsPitcher;
                    bestSlot = k;
                } else {
                    int outDifference = candidate->outsAsPitcher - bestOuts;

                    if (outDifference >= 3) {
                        bestOuts = candidate->outsAsPitcher;
                        bestSlot = k;
                    } else if (outDifference > -3) {
                        incumbent = &pitchers[bestSlot];
                        if (candidate->earnedRunsAllowed < incumbent->earnedRunsAllowed) {
                            bestSlot = k;
                        } else if (candidate->earnedRunsAllowed == incumbent->earnedRunsAllowed) {
                            if (candidate->battersFaced - candidate->outsAsPitcher <
                                incumbent->battersFaced - incumbent->outsAsPitcher) {
                                bestSlot = k;
                            } else if (candidate->battersFaced - candidate->outsAsPitcher ==
                                incumbent->battersFaced - incumbent->outsAsPitcher) {
                                if (candidate->outsAsPitcher > bestOuts) {
                                    bestSlot = k;
                                } else if (bestOuts == candidate->outsAsPitcher) {
                                    if (candidate->pitchesThrown < incumbent->pitchesThrown) {
                                        bestSlot = k;
                                    }
                                }
                            }
                        }
                        if (candidate->outsAsPitcher > bestOuts) {
                            bestOuts = candidate->outsAsPitcher;
                        }
                    }
                }
            }
        }
        StatsScreenScores.winningPitcher = BatterStats_P1_P2[team][bestSlot]._00;
    } else {
        bestOuts = 0;
        bestSlot = -1;

        if (g_Scores.pitchersUsed[winner] == 2) {
            StatsScreenScores.winningPitcher = g_Scores.winPitcherCandidate[winner];
            return;
        }
        pitchers = PitcherStats_P1_P2[team];
        if (pitcherAtLeadChange == -1 || pitcherAtLeadChange == g_Scores.startingPitcher[winner]) {
            starterSlot = &g_Scores.startingPitcher[winner];
            starter = readStarter(starterSlot);
            for (j = 0; j < PLAYERS_PER_TEAM; j++) {
                if (starter != j && pitcherAtLeadChange != j) {
                    if (bestSlot == -1) {
                        if (pitchingInfo_A_H[winner][j].outsWhileLeading != 0 && bestOuts == 0) {
                            bestSlot = j;
                            bestOuts = pitchingInfo_A_H[winner][j].outsWhileLeading;
                        }
                    } else if (pitchingInfo_A_H[winner][j].outsWhileLeading > bestOuts) {
                        bestSlot = j;
                        bestOuts = pitchingInfo_A_H[winner][j].outsWhileLeading;
                    } else if (bestOuts == pitchingInfo_A_H[winner][j].outsWhileLeading) {
                        incumbent = &pitchers[bestSlot];
                        candidate = &pitchers[j];
                        if (candidate->earnedRunsAllowed < incumbent->earnedRunsAllowed) {
                            bestSlot = j;
                        } else if (candidate->earnedRunsAllowed == incumbent->earnedRunsAllowed) {
                            if (candidate->battersFaced < incumbent->battersFaced) {
                                bestSlot = j;
                            } else if (candidate->battersFaced == incumbent->battersFaced) {
                                if (candidate->pitchesThrown < incumbent->pitchesThrown) {
                                    bestSlot = j;
                                }
                            }
                        }
                    }
                }
            }
            *starterSlot = starter;
        }
        if (bestSlot == -1) {
            StatsScreenScores.winningPitcher = g_Scores.winPitcherCandidate[winner];
        } else {
            StatsScreenScores.winningPitcher = BatterStats_P1_P2[team][bestSlot]._00;
        }
        if (StatsScreenScores.winningPitcher == -1) {
            StatsScreenScores.winningPitcher = g_Scores.lastPitcher[winner];
        }
    }
}

// .text:0x000759BC size:0x7B8 mapped:0x806B4A50
void MVPCalculation(void) {
    // Kept gotos: as an inline with returns this is too large for the compiler to inline.
    int winner = -1;
    int slot = -1;
    int mvpTeam;
    int k;
    int i;
    int best;
    int bestIdx;
    int score[PLAYERS_PER_TEAM];
    s16 result;

    StatsScreenScores.mvpCharID = -1;
    result = g_Scores.winnerCd;
    if (result == 0 || result == 1) {
        winner = result;
        slot = result ^ g_GameLogic.homeTeamInd;
    }
    StatsScreenScores.mvpKind = MVP_KIND_NONE;
    if (result == 0) {
        StatsScreenScores.mvpCharID = inMemRoster[slot][g_GameLogic.Team_CaptainRosterLoc[slot]].stats.CharID;
    } else if (result == 1) {
        StatsScreenScores.mvpCharID = inMemRoster[slot][g_GameLogic.Team_CaptainRosterLoc[slot]].stats.CharID;
    } else {
        // A tie leaves slot at -1. Only the captain index uses the randomly chosen side.
        StatsScreenScores.mvpCharID =
            inMemRoster[slot][g_GameLogic.Team_CaptainRosterLoc[RandomInt_Sim(TEAMS_PER_GAME)]].stats.CharID;
    }

    if (winner != WINNER_CD_TIE &&
        !((g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME ||
           g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_CPU_VS_1_PLAYER) &&
          ((g_GameLogic.teamIsCPU[0] == 0 && slot != 0) || (g_GameLogic.teamIsCPU[1] == 0 && slot == 0)))) {
        if (StatsScreenScores.walkOffHomeRunBatter >= 0) {
            mvpTeam = slot;
            storedInningInfo.mvp[winner].leader = StatsScreenScores.walkOffHomeRunBatter;
            StatsScreenScores.mvpRosterLoc[mvpTeam] = storedInningInfo.mvp[winner].leader;
            goto found;
        }
        if (StatsScreenScores.noHitterKind == NO_HITTER_STATE_PERFECT && g_Scores.inningLimit >= 5) {
            mvpTeam = slot;
            storedInningInfo.mvp[winner].leader = StatsScreenScores.pitcherLog[slot][0].pitcher;
            StatsScreenScores.mvpRosterLoc[mvpTeam] = storedInningInfo.mvp[winner].leader;
            goto found;
        }
        if (StatsScreenScores.noHitterKind == NO_HITTER_STATE_RUNNER_ALLOWED && g_Scores.inningLimit >= 5) {
            mvpTeam = slot;
            storedInningInfo.mvp[winner].leader = StatsScreenScores.pitcherLog[slot][0].pitcher;
            StatsScreenScores.mvpRosterLoc[mvpTeam] = storedInningInfo.mvp[winner].leader;
            goto found;
        }
        if (StatsScreenScores.walkOffBatter >= 0) {
            mvpTeam = slot;
            storedInningInfo.mvp[winner].leader = StatsScreenScores.walkOffBatter;
            StatsScreenScores.mvpRosterLoc[mvpTeam] = storedInningInfo.mvp[winner].leader;
            goto found;
        }
        if (winner >= 0 && StatsScreenScores.goAheadRbiTeam == slot && StatsScreenScores.lateGoAheadHitBatter == StatsScreenScores.goAheadRbiBatter) {
            mvpTeam = slot;
            storedInningInfo.mvp[winner].leader = StatsScreenScores.goAheadRbiBatter;
            StatsScreenScores.mvpRosterLoc[mvpTeam] = storedInningInfo.mvp[winner].leader;
            goto found;
        }

        for (i = 0; i < TEAMS_PER_GAME; i++) {
            for (k = 0, best = 0, bestIdx = -1; k < PLAYERS_PER_TEAM; k++) {
                int team = i ^ g_GameLogic.homeTeamInd;

                score[k] = 0;
                if (winner == i) {
                    if (k == StatsScreenScores.winningPitcher) {
                        score[k] = mvpPointWeights.winningPitcher;
                    }
                    if (k == StatsScreenScores.goAheadRbiBatter) {
                        if (StatsScreenScores.goAheadRbiWasHit != 0) {
                            score[k] = mvpPointWeights.goAheadRbiHit;
                        } else {
                            score[k] = mvpPointWeights.goAheadRbiOther;
                        }
                    }
                }
                mvpAddStatPoints(&score[k], team, k);
                if (score[k] > best) {
                    best = score[k];
                    bestIdx = k;
                }
            }
            storedInningInfo.mvp[i].leader = bestIdx;
            storedInningInfo.mvp[i].points = best;
        }
    }

    if (g_GameLogic.teamIsCPU[0] != g_GameLogic.teamIsCPU[1]) {
        mvpTeam = g_GameLogic.teamIsCPU[0] != 0;
        if (slot == mvpTeam) {
            StatsScreenScores.mvpRosterLoc[mvpTeam] = storedInningInfo.mvp[winner].leader;
            StatsScreenScores.mvpKind = MVP_KIND_WON;
        } else if (slot >= 0) {
            StatsScreenScores.mvpRosterLoc[mvpTeam] = g_GameLogic.Team_CaptainRosterLoc[mvpTeam];
            StatsScreenScores.mvpKind = MVP_KIND_LOST;
        } else {
            StatsScreenScores.mvpRosterLoc[mvpTeam] = g_GameLogic.Team_CaptainRosterLoc[mvpTeam];
            StatsScreenScores.mvpKind = MVP_KIND_TIE;
        }
    } else {
        if (slot >= 0) {
            StatsScreenScores.mvpRosterLoc[slot] = storedInningInfo.mvp[winner].leader;
            mvpTeam = slot;
            goto found;
        }
        mvpTeam = 0;
        StatsScreenScores.mvpRosterLoc[0] = g_GameLogic.Team_CaptainRosterLoc[0];
        StatsScreenScores.mvpKind = MVP_KIND_TIE;
    }
    goto mvpChosen;

found: // goto: leaves the loops; a helper for the highlight picks does not match
    StatsScreenScores.mvpKind = MVP_KIND_WON;

mvpChosen: // goto: skips the found path into the shared tail
    StatsScreenScores.mvpCharID = inMemRoster[mvpTeam][StatsScreenScores.mvpRosterLoc[mvpTeam]].stats.CharID;
    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME ||
        g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_CPU_VS_1_PLAYER) {
        if ((g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && mvpTeam == 0) ||
            (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_CPU_VS_1_PLAYER && mvpTeam == 1)) {
            if (g_Scores.inningLimit >= 5 && StatsScreenScores.mvpKind == MVP_KIND_WON) {
                if (g_d_GameSettings.exhibitionMatchInd != 0) {
#if VERSION >= VERSION_JP // the demos index this by character, not by the character's place in the records
                    g_SaveMirror[0xCF18 + characterStaticIndexes[StatsScreenScores.mvpCharID].trackerIdx] = 1;
#else
                    g_SaveMirror[0xCF18 + StatsScreenScores.mvpCharID] = 1;
#endif
                }
                g_GameLogic.humanMvpInd = 1;
            }
        }
    }
}
