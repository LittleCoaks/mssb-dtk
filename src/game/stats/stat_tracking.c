#define SQRT2_LINKAGE static
#include "game/stats/stat_tracking.h"
#include "game/stats/result_stats.h"
#include "game/match_setup/match_flow.h"
#include "game/match_setup/roster_init.h"
#include "game/baserunning/runner.h"
#include "game/baserunning/runner_types.h"
#include "game/data_only/gameplay_tables.h"
#include "game/fielding/fielder_types.h"
#include "game/pitching/pitcher_types.h"
#include "game/replay/replay_inputs.h"
#include "game/stats/at_bat_types.h"
#include "game/stats/stat_lookups.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/roster_data.h"
#include "game/baserunning/play_result_tracking.h"
#include "game/stats/run_scoring.h"
#include "game/challenge/star_missions.h"
#include "game/math/saturating_increment.h"
#include "main/team_management/team_management.h"


// Lineup slot or position for a player who is not in the lineup. The lineup slot starts at 0. 0xA is set only on the
// displaced pitcher's entry when a DH is in the lineup. game_rel_entry.c writes the same value.
#define NOT_IN_LINEUP 0xA

// .text:0x0007BC0C size:0x14 mapped:0x806BACA0
void stats_requestReplay(void) {
    g_Stats.replayPending = REPLAY_PENDING_REQUESTED;
}

// .text:0x0007BBF8 size:0x14 mapped:0x806BAC8C
void stats_requestReplay2(void) {
    g_Stats.replayPending = REPLAY_PENDING_REQUESTED;
}

// .text:0x0007BBC0 size:0x38 mapped:0x806BAC54
StatisticsPitcher* getCurrentPitcherStats(void) {
    return &PitcherStats_P1_P2[g_GameLogic.teamFielding]
                              [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0]
                                                                         [0]];
}

// .text:0x0007BB74 size:0x4C mapped:0x806BAC08
StatisticsBatter* getCurrentBatterStats(void) {
    return &BatterStats_P1_P2[g_GameLogic.teamBatting]
                             [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.battingTeamIsHome]
                                                                        [g_GameLogic.currentBatterPerTeam[g_GameLogic.battingTeamIsHome]]
                                                                        [0]];
}

// .text:0x0007B308 size:0x86C mapped:0x806BA39C
void initializeStats(void) {
    s32 team;
    s32 i;
    PlayerAppearance* entry;
    int found;

    for (team = 0; team < TEAMS_PER_GAME; team++) {
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            BatterStats_P1_P2[team][i].onFieldForAPitch = 0;
            BatterStats_P1_P2[team][i].plateAppearances = 0;
            BatterStats_P1_P2[team][i].AtBats = 0;
            BatterStats_P1_P2[team][i].Hits = 0;
            BatterStats_P1_P2[team][i].Singles = 0;
            BatterStats_P1_P2[team][i].Doubles = 0;
            BatterStats_P1_P2[team][i].Triples = 0;
            BatterStats_P1_P2[team][i].HomeRuns = 0;
            BatterStats_P1_P2[team][i].BuntSuccesses = 0;
            BatterStats_P1_P2[team][i].SacFlies = 0;
            BatterStats_P1_P2[team][i].GIDP = 0;
            BatterStats_P1_P2[team][i].Strikeouts = 0;
            BatterStats_P1_P2[team][i].Walks_4Balls = 0;
            BatterStats_P1_P2[team][i].Walks_Hit = 0;
            BatterStats_P1_P2[team][i].RBI = 0;
            BatterStats_P1_P2[team][i].runs = 0;
            BatterStats_P1_P2[team][i].BasesStolen = 0;
            BatterStats_P1_P2[team][i].AB_W_RISP = 0;
            BatterStats_P1_P2[team][i].hits_W_RISP = 0;
            BatterStats_P1_P2[team][i].runnersAdvancedAgainst = 0;
            BatterStats_P1_P2[team][i].fielder_playsInvolvedIn = 0;
            BatterStats_P1_P2[team][i].RBI_W_RISP = 0;
            BatterStats_P1_P2[team][i].HR_W_RISP = 0;
            BatterStats_P1_P2[team][i]._19 = 0;
            BatterStats_P1_P2[team][i].currentPosition[0] = 0;
            BatterStats_P1_P2[team][i].currentPosition[1] = 0;
            BatterStats_P1_P2[team][i].currentPosition[2] = 0;
            BatterStats_P1_P2[team][i].currentPosition[3] = 0;
            BatterStats_P1_P2[team][i].currentPosition[4] = 0;
            BatterStats_P1_P2[team][i].currentPosition[5] = 0;
            BatterStats_P1_P2[team][i].currentPosition[6] = 0;
            BatterStats_P1_P2[team][i].currentPosition[7] = 0;
            BatterStats_P1_P2[team][i]._22 = 0;
            BatterStats_P1_P2[team][i].BigPlays = 0;
            BatterStats_P1_P2[team][i].StarHitsActivated = 0;

            PitcherStats_P1_P2[team][i].battersFaced = 0;
            PitcherStats_P1_P2[team][i].runsAllowed = 0;
            PitcherStats_P1_P2[team][i].earnedRunsAllowed = 0;
            PitcherStats_P1_P2[team][i].walks = 0;
            PitcherStats_P1_P2[team][i].battersHit = 0;
            PitcherStats_P1_P2[team][i].hitsAllowed = 0;
            PitcherStats_P1_P2[team][i].homeRunsAllowed = 0;
            PitcherStats_P1_P2[team][i].pitchesThrown = 0;
            PitcherStats_P1_P2[team][i].stamina = pitcherStaminaChangesAndPenalties[0];
            PitcherStats_P1_P2[team][i].wasPitcher = 0;
            PitcherStats_P1_P2[team][i].wins = 0;
            PitcherStats_P1_P2[team][i].losses = 0;
            PitcherStats_P1_P2[team][i].saves = 0;
            PitcherStats_P1_P2[team][i].reliefWins = 0;
            PitcherStats_P1_P2[team][i].completeGames = 0;
            PitcherStats_P1_P2[team][i].shutouts = 0;
            PitcherStats_P1_P2[team][i].holds = 0;
            PitcherStats_P1_P2[team][i].outsAsPitcher = 0;
            PitcherStats_P1_P2[team][i].maxPitchSpeed = 0;
            PitcherStats_P1_P2[team][i].strikeouts = 0;
            PitcherStats_P1_P2[team][i].starPitchesThrown = 0;

            pitchingInfo_A_H[team][i].outsWhileLeading = 0;
            pitchingInfo_A_H[team][i].holdEligible = 0;
        }
    }

    for (team = 0; team < TEAMS_PER_GAME; team++) {
        storedInningInfo.timesThroughLineup[team] = 1;
        storedInningInfo._48[team] = 1;
        storedInningInfo.pitchersUsed[team] = 1;
        storedInningInfo.noHitterTracker[team] = NO_HITTER_STATE_PERFECT;
        storedInningInfo.consecutiveStrikeouts[team] = 0;
        storedInningInfo.pitching[team].nABs = 0;
        storedInningInfo.consecutiveABsWithOuts[team] = 0;
        storedInningInfo.mvp[team].leader = -1;
        for (i = 1; i <= PLAYERS_PER_TEAM; i++) {
            storedInningInfo.lastAtBatHadRunnerInScoringPosition[team][i] = 0;
        }
    }

    for (team = 0; team < TEAMS_PER_GAME; team++) {
        for (i = 0; i < (int)ARRAY_COUNT(StatsScreenScores.scores[team].all); i++) {
            StatsScreenScores.scores[team].all[i] = 0xFFFF;
            StatsScreenScores.hits[team].all[i] = 0;
        }
        StatsScreenScores.stealsAgainst[team] = 0;
        StatsScreenScores.mvpRosterLoc[team] = -1;
    }
    for (team = 0; team < TEAMS_PER_GAME; team++) {
        for (i = 0; i < (int)ARRAY_COUNT(StatsScreenScores.pitcherLog[team]); i++) {
            StatsScreenScores.pitcherLog[team][i].pitcher = -1;
            StatsScreenScores.pitcherLog[team][i].inning = 0;
        }
        for (i = 0; i < (int)ARRAY_COUNT(StatsScreenScores.catcherLog[team]); i++) {
            StatsScreenScores.catcherLog[team][i] = -1;
        }
    }
    for (i = 0; i < (int)ARRAY_COUNT(StatsScreenScores.homeRunHitters); i++) {
        StatsScreenScores.homeRunHitters[i] = -1;
    }
    StatsScreenScores.winningPitcher = -1;
    StatsScreenScores.losingPitcher = -1;
    StatsScreenScores.savePitcher = -1;
    StatsScreenScores.inning = 0;
    StatsScreenScores.noHitterKind = NO_HITTER_STATE_NONE;
    StatsScreenScores.goAheadRunPitcher = -1;
    StatsScreenScores.walkOffRunner = -1;
    StatsScreenScores.walkOffBatter = -1;
    StatsScreenScores.walkOffHomeRunBatter = -1;
    StatsScreenScores.lateGoAheadHitTeam = -1;
    StatsScreenScores.lateGoAheadHitBatter = -1;
    StatsScreenScores.goAheadRbiTeam = -1;
    StatsScreenScores.goAheadRbiBatter = -1;

    for (team = 0; team < TEAMS_PER_GAME; team++) {
        for (i = 0; i < (int)ARRAY_COUNT(plateAppearanceLog[team]); i++) {
            plateAppearanceLog[team][i].inning = 0;
            plateAppearanceLog[team][i].battingOrder = 0;
            plateAppearanceLog[team][i].rosterID = -1;
            plateAppearanceLog[team][i].result = 0;
            plateAppearanceLog[team][i].fielder = 0;
            plateAppearanceLog[team][i].rbis = 0;
        }
    }

    for (team = 0; team < TEAMS_PER_GAME; team++) {
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            playerAppearances[team][i].firstInning = 0;
            playerAppearances[team][i].lastInning = 0;
            playerAppearances[team][i].position = NOT_IN_LINEUP;
            playerAppearances[team][i].f = 0;
            playerAppearances[team][i].a = 9;
            playerAppearances[team][i].lineupSlot = 0;
        }
    }

    // Both passes read and write team 0; team 1's onFieldForAPitch flags are never seeded here.
    for (team = 0; team < TEAMS_PER_GAME; team++) {
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (lineUpInfoStruct[0][i].inLineup == 1) {
                BatterStats_P1_P2[0][i].onFieldForAPitch = 1;
            }
        }
    }

    PitcherStats_P1_P2[g_GameLogic.teamFielding]
                      [g_GameLogic.battingOrderAndPositionMapping[g_Scores.halfInning ^ 1][0][0]]
                          .wasPitcher = 1;
    PitcherStats_P1_P2[g_GameLogic.teamBatting]
                      [g_GameLogic.battingOrderAndPositionMapping[g_Scores.halfInning][0][0]]
                          .wasPitcher = 1;
    storedInningInfo.pitching[0].lastPitcher = g_GameLogic.battingOrderAndPositionMapping[0][0][0];
    storedInningInfo.pitching[1].lastPitcher = g_GameLogic.battingOrderAndPositionMapping[1][0][0];

    for (team = 0; team < TEAMS_PER_GAME; team++) {
        found = 0;
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            entry = &playerAppearances[team ^ g_GameLogic.homeTeamInd]
                                 [g_GameLogic.battingOrderAndPositionMapping[team][i + 1][0]];
            entry->firstInning = 1;
            entry->lastInning = 1;
            entry->position = g_GameLogic.battingOrderAndPositionMapping[team][i + 1][1];
            entry->f = 1;
            entry->a = team;
            entry->lineupSlot = i + 1;
            if (g_GameLogic.battingOrderAndPositionMapping[team][i + 1][1] == LINEUP_POSITION_DH) {
                found = 1;
            }
        }
        if (found) {
            entry = &playerAppearances[team ^ g_GameLogic.homeTeamInd]
                                 [g_GameLogic.battingOrderAndPositionMapping[team][0][0]];
            entry->firstInning = 1;
            entry->lastInning = 1;
            entry->position = 0;
            entry->f = 1;
            entry->a = 9;
            entry->lineupSlot = NOT_IN_LINEUP;
        }
    }
    storedInningInfo.nBattersThisInning2Stored = 0;
    storedInningInfo.nBattersThisInning2 = 0;
}

// .text:0x0007B130 size:0x1D8 mapped:0x806BA1C4
void resetGameControlVars_duringNewInning(void) {
    s32 slot;
    s32 team;

    for (team = 0; team < TEAMS_PER_GAME; team++) {
        for (slot = 0; slot < PLAYERS_PER_TEAM; slot++) {
            if (lineUpInfoStruct[team][slot].inLineup == 1) {
                playerAppearances[team][slot].lastInning = g_Scores.Inning;
            }
        }
    }

    storedInningInfo.atBatResultHistory[0] = 0;
    storedInningInfo.atBatResultHistory[1] = 0;
    storedInningInfo.atBatResultHistory[2] = 0;
    storedInningInfo.atBatResultHistory[3] = 0;
    storedInningInfo.atBatResultHistory[4] = 0;
    storedInningInfo.batterIDStored = -1;
    storedInningInfo.inningPitchesCompleted = 0;
    storedInningInfo.rbisWaitingToBeAddedToScoreStored = 0;
    storedInningInfo.nBattersThisInning = 1;
    storedInningInfo.nBattersThisInning2Stored = storedInningInfo.nBattersThisInning2;
    storedInningInfo.nBattersThisInning2 = 0;
    storedInningInfo.consecutiveHits = 0;
    storedInningInfo.consecutiveHits2 = 0;
    storedInningInfo.consecutiveWalks = 0;
    storedInningInfo.consecutiveHBP = 0;
    storedInningInfo.consecutiveWalksOrHBP = 0;
    for (slot = 0; slot < PLAYERS_PER_TEAM; slot++) {
        pitchingInfo_A_H[g_GameLogic.teamFielding][slot].pitcherMark = -1;
        pitchingInfo_A_H[g_GameLogic.teamFielding][slot].lastFieldingPosition = -1;
        pitchingInfo_A_H[g_GameLogic.teamFielding][slot]._04 = -1;
    }
    pitchingInfo_A_H[g_GameLogic.teamFielding]
                    [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0]]
                        .pitcherMark = 0;
}

// .text:0x0007AFE4 size:0x14C mapped:0x806BA078
void intializeRunnersDuringTransition(void) {
    int half = g_Scores.halfInning;
    int batter = g_GameLogic.currentBatterPerTeam[half];

    storedInningInfo.batterResultBase = -1;
    storedInningInfo.tentativeBatterBase = 0;
    storedInningInfo.playResultCode = PLAY_RESULT_CODE_NONE;
    storedInningInfo.runnersTargetedWhileBatterForceable = -1;
    storedInningInfo.nRunnersForcedOut = 0;
    storedInningInfo.rbisWaitingToBeAddedToScore = 0;
    if (storedInningInfo.nBattersThisInning2 < 0xFE) {
        storedInningInfo.nBattersThisInning2++;
    } else {
        storedInningInfo.nBattersThisInning2 = 0xFF;
    }
    if (batter == 1) {
        if (storedInningInfo.nBattersThisInning2 > 1 || g_Scores.Inning != 1) {
            storedInningInfo.timesThroughLineup[half]++;
        }
        setRunnerOnBaseIndicators();
    }
    storedInningInfo.strikeBallDigits[0] = 0;
    storedInningInfo.strikeBallDigits[1] = 0;
    storedInningInfo.strikeBallDigits[2] = 0;
    storedInningInfo.strikeBallDigits[3] = 0;
    storedInningInfo.strikeBallDigits[4] = 0;
    storedInningInfo.strikeBallDigits[5] = 0;
    storedInningInfo.strikeBallDigits[6] = 0;
}

// .text:0x0007AF68 size:0x7C mapped:0x806B9FFC
void setRunnerOnBaseIndicators(void) {
    s32 i;

    storedInningInfo.batterResultBase = -1;
    storedInningInfo.baserunnerTrackingState = BASERUNNER_TRACKING_NOT_STARTED;
    for (i = 1; i < NUM_BASES; i++) {
        if (g_Runners[i].runnerStatus != RUNNER_STATUS_NONE) {
            storedInningInfo.runnerForcedCd[i - 1] = RUNNER_FORCE_CODE_FORCED_TO_ADVANCE;
        } else {
            storedInningInfo.runnerForcedCd[i - 1] = RUNNER_FORCE_CODE_NONE;
        }
    }
}

// .text:0x0007AEEC size:0x7C mapped:0x806B9F80
void setRunnerOnBaseIndicators2(void) {
    s32 i;

    storedInningInfo.batterResultBase = -1;
    storedInningInfo.baserunnerTrackingState = BASERUNNER_TRACKING_NOT_STARTED;
    for (i = 1; i < NUM_BASES; i++) {
        if (g_Runners[i].runnerStatus != RUNNER_STATUS_NONE) {
            storedInningInfo.runnerForcedCd[i - 1] = RUNNER_FORCE_CODE_FORCED_TO_ADVANCE;
        } else {
            storedInningInfo.runnerForcedCd[i - 1] = RUNNER_FORCE_CODE_NONE;
        }
    }
}

// .text:0x0007AEE8 size:0x4 mapped:0x806B9F7C
void fn_3_7AEE8(void) {
    return;
}

// .text:0x0007AEA8 size:0x40 mapped:0x806B9F3C
int getBattingTeamAtBatIndex(void) {
    return g_GameLogic.currentBatterPerTeam[g_GameLogic.battingTeamIsHome] +
           (storedInningInfo.timesThroughLineup[g_GameLogic.battingTeamIsHome] - 1) * PLAYERS_PER_TEAM - 1;
}

static inline int getLineupPlayer(int slot) {
    return g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][slot][0];
}

static inline int getLineupPosition(int slot) {
    return g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][slot][1];
}

// .text:0x0007AD68 size:0x140 mapped:0x806B9DFC
void updatePitcherFieldingPositions(void) {
    int k;
    int pitcher = getLineupPlayer(0);

    if (pitchingInfo_A_H[g_GameLogic.teamFielding][pitcher].pitcherMark < 0) {
        pitchingInfo_A_H[g_GameLogic.teamFielding][pitcher].pitcherMark = 0;
    } else {
        pitchingInfo_A_H[g_GameLogic.teamFielding][pitcher]._04 = 0;
    }
    for (k = 1; k <= PLAYERS_PER_TEAM; k++) {
        int pos = getLineupPosition(k);
        int idx = getLineupPlayer(k);
        if (pos > 0 && pitchingInfo_A_H[g_GameLogic.teamFielding][idx].pitcherMark == 0 &&
            pos != pitchingInfo_A_H[g_GameLogic.teamFielding][idx].lastFieldingPosition) {
            pitchingInfo_A_H[g_GameLogic.teamFielding][idx].lastFieldingPosition = pos;
        }
    }
}

// .text:0x0007AB78 size:0x1F0 mapped:0x806B9C0C
void stats_logCurrentPitcherAndCatcher(int newPitcherInd) {
    s32 i;
    int pitcher;
    int catcher;

    if (newPitcherInd != 0) {
        if (g_Scores.pitchersUsed[g_GameLogic.fieldingTeamIsHome] < 0xFE) {
            g_Scores.pitchersUsed[g_GameLogic.fieldingTeamIsHome]++;
        } else {
            g_Scores.pitchersUsed[g_GameLogic.fieldingTeamIsHome] = 0xFF;
        }
    }

    pitcher = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0];
    for (i = 1; i <= PLAYERS_PER_TEAM; i++) {
        if (g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][i][1] == FIELDING_POSITION_CATCHER) {
            catcher = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][i][0];
            break;
        }
    }

    if (StatsScreenScores.pitcherLog[g_GameLogic.teamFielding][0].pitcher == -1) {
        StatsScreenScores.pitcherLog[g_GameLogic.teamFielding][0].pitcher = pitcher;
        StatsScreenScores.pitcherLog[g_GameLogic.teamFielding][0].inning = 1;
        StatsScreenScores.catcherLog[g_GameLogic.teamFielding][0] = catcher;
        return;
    }
    for (i = 1; i < (int)ARRAY_COUNT(StatsScreenScores.pitcherLog[0]); i++) {
        if (StatsScreenScores.pitcherLog[g_GameLogic.teamFielding][i].pitcher == -1) {
            if (StatsScreenScores.pitcherLog[g_GameLogic.teamFielding][i - 1].pitcher != pitcher) {
                StatsScreenScores.pitcherLog[g_GameLogic.teamFielding][i].pitcher = pitcher;
                StatsScreenScores.pitcherLog[g_GameLogic.teamFielding][i].inning = g_Scores.Inning;
                SATURATING_INCREMENT(storedInningInfo.pitchersUsed[g_GameLogic.fieldingTeamIsHome]);
            }
            break;
        }
    }
    if (newPitcherInd == 0) {
        for (i = 1; i < 5; i++) {
            if (StatsScreenScores.catcherLog[g_GameLogic.teamFielding][i] == -1) {
                if (StatsScreenScores.catcherLog[g_GameLogic.teamFielding][i - 1] != catcher) {
                    StatsScreenScores.catcherLog[g_GameLogic.teamFielding][i] = catcher;
                }
                return;
            }
        }
    }
}

// .text:0x0007AB34 size:0x44 mapped:0x806B9BC8
void incrementPitchCount(void) {
    StatisticsPitcher* pitcher =
        &PitcherStats_P1_P2[g_GameLogic.teamFielding]
                           [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0]];
    pitcher->pitchesThrown++;
}

// .text:0x0007A154 size:0x9E0 mapped:0x806B91E8
void postPitchStatUpdating(int liveBallInd) {
    StatisticsPitcher* pitcherStats;
    BOOL leadChange = FALSE;
    s32 runs;
    int lead;
    s32 i;
    s32 k;
    int fieldingTeam;

    pitcherStats = getCurrentPitcherStats();
    if (g_Stats.replayInd != 0) {
        return;
    }

    for (i = 0; i < (int)ARRAY_COUNT(g_Fielders); i++) {
        BatterStats_P1_P2[g_GameLogic.teamFielding][g_Fielders[i].rosterLocation].onFieldForAPitch = 1;
    }
    for (i = 0; i < NUM_BASES; i++) {
        if (g_Runners[i].runnerStatus != RUNNER_STATUS_NONE && g_Runners[i].rosterID >= 0) {
            BatterStats_P1_P2[g_GameLogic.teamBatting][g_Runners[i].rosterID].onFieldForAPitch = 1;
        }
    }
    PitcherStats_P1_P2[g_GameLogic.teamFielding]
                      [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0]]
                          .wasPitcher = 1;
    stats_logCurrentPitcherAndCatcher(0);

    if (pitcherStats->maxPitchSpeed < g_Pitcher.pitchSpeed) {
        pitcherStats->maxPitchSpeed = g_Pitcher.pitchSpeed;
    }

#if VERSION >= VERSION_JP // the demos tire the pitcher after a pickoff or steal too
    if (g_FieldingLogic.liveBallReason == PICKOFF_STEAL_CODE_NONE)
#endif
    {
        if (g_Pitcher.starPitchType != CAPTAIN_STAR_TYPE_NONE || g_Pitcher.nonCaptainStarPitchTriggeredType != 0) {
            getAdjustedPitcherStamina(g_GameLogic.teamFielding, g_Pitcher.rosterID, pitcherStaminaChangesAndPenalties[1]);
            if (PitcherStats_P1_P2[g_GameLogic.teamFielding]
                                  [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0]]
                                      .starPitchesThrown < 0xFE) {
                PitcherStats_P1_P2[g_GameLogic.teamFielding]
                                  [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0]]
                                      .starPitchesThrown++;
            } else {
                PitcherStats_P1_P2[g_GameLogic.teamFielding]
                                  [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0]]
                                      .starPitchesThrown = 0xFF;
            }
        }
        if ((g_Pitcher.strikeOutOrWalk == AT_BAT_END_WALK || g_Pitcher.strikeOutOrWalk == AT_BAT_END_HIT_BY_PITCH) &&
            g_RunningLogic.nOffensivePlayersAtStartOfPlay >= 4) {
            getAdjustedPitcherStamina(g_GameLogic.teamFielding, g_Pitcher.rosterID, pitcherStaminaChangesAndPenalties[2]);
        } else if (g_Scores.runsScoredThisPlay != 0) {
            getAdjustedPitcherStamina(g_GameLogic.teamFielding, g_Pitcher.rosterID, pitcherStaminaChangesAndPenalties[2] * g_Scores.runsScoredThisPlay);
        }
    }

    for (k = 1; k <= PLAYERS_PER_TEAM; k++) {
        if (playerAppearances[g_GameLogic.teamFielding]
                        [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][k][0]]
                            .position == NOT_IN_LINEUP) {
            playerAppearances[g_GameLogic.teamFielding]
                        [g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][k][0]]
                            .position = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][k][1];
        }
    }

    lead = g_Scores.scores[g_GameLogic.battingTeamIsHome].total -
           g_Scores.scores[g_GameLogic.fieldingTeamIsHome].total;
    runs = lead - (g_Scores.scores[g_GameLogic.battingTeamIsHome].byInning[g_Scores.Inning - 1] -
                   g_Scores.inningRunsAtStartOfPlay);
    if (lead >= 0 && runs <= 0) {
        leadChange = TRUE;
    }

    if (liveBallInd == 0) {
        if ((g_Pitcher.strikeOutOrWalk == AT_BAT_END_WALK || g_Pitcher.strikeOutOrWalk == AT_BAT_END_HIT_BY_PITCH) &&
            g_RunningLogic.nOffensivePlayersAtStartOfPlay >= 4 && g_Runners[3].pitcherWhoLetRunnerOnBase >= 0) {
            int pitcher = g_Runners[3].pitcherWhoLetRunnerOnBase;

            fieldingTeam = g_GameLogic.teamFielding;
            SATURATING_INCREMENT_U16(PitcherStats_P1_P2[fieldingTeam][pitcher].runsAllowed);
            if (g_Runners[3].runnerDidntReachOnError != 0) {
                SATURATING_INCREMENT_U16(PitcherStats_P1_P2[fieldingTeam][pitcher].earnedRunsAllowed);
            }
            if (leadChange) {
                runs++;
                if (runs >= 0) {
                    pitchingInfo_A_H[fieldingTeam][pitcher].holdEligible = 0;
                }
            }
        }
    } else {
        int scored[NUM_BASES];
        int remaining = g_Scores.rbisWaitingToBeAddedToScore;
        int outs;

        for (i = 0; i < NUM_BASES; i++) {
            scored[i] = 0;
            if (g_Runners[i].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY ||
                g_Runners[i].scoredOnGRD != 0) {
                if (remaining <= 0) {
                    scored[i] = 1;
                } else {
                    remaining--;
                }
            }
        }
        outs = g_BallsStrikesOuts.storedOuts;
        if (outs == 2) {
            BOOL forced = FALSE;
            if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT) {
                forced = TRUE;
            } else {
                for (i = 0; i < NUM_BASES; i++) {
                    if (g_Runners[i].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
                        forced = TRUE;
                    }
                }
            }
            if (forced) {
                for (i = 0; i < NUM_BASES; i++) {
                    scored[i] = 0;
                }
            }
        }
        if (outs == 1) {
            int outsLeft = 2;
            for (i = 0; i < NUM_BASES; i++) {
                if (g_Runners[i].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
                    outsLeft--;
                }
            }
            if (outsLeft <= 0) {
                for (i = 0; i < NUM_BASES; i++) {
                    scored[i] = 0;
                }
            }
        }
        fieldingTeam = g_GameLogic.teamFielding;
        for (i = 3; i >= 0; i--) {
            if (scored[i] != 0 && g_Runners[i].pitcherWhoLetRunnerOnBase >= 0) {
                SATURATING_INCREMENT_U16(PitcherStats_P1_P2[fieldingTeam][g_Runners[i].pitcherWhoLetRunnerOnBase].runsAllowed);
                if (g_Runners[i].runnerDidntReachOnError != 0) {
                    if (g_FieldingLogic.processErrorCode == FIELDING_ERROR_CONFIRMED) {
                        if (i == 3 && g_FieldingLogic.errorTypeCd == FIELDING_ERROR_TYPE_DROPPED_FLY && g_Ball.landingSpotZoneAwayFromHome == BALL_ZONE_OF_DEEP) {
                            SATURATING_INCREMENT_U16(PitcherStats_P1_P2[fieldingTeam][g_Runners[i].pitcherWhoLetRunnerOnBase].earnedRunsAllowed);
                        }
                    } else {
                        SATURATING_INCREMENT_U16(PitcherStats_P1_P2[fieldingTeam][g_Runners[i].pitcherWhoLetRunnerOnBase].earnedRunsAllowed);
                    }
                }
                if (leadChange) {
                    runs++;
                    if (runs >= 0) {
                        pitchingInfo_A_H[fieldingTeam][g_Runners[i].pitcherWhoLetRunnerOnBase].holdEligible = 0;
                    }
                }
            }
        }
    }

    {
        int team = g_GameLogic.fieldingTeamIsHome;
        if (storedInningInfo.pitching[team].lastPitcher != g_GameLogic.battingOrderAndPositionMapping[team][0][0]) {
            storedInningInfo.pitching[team].lastPitcher = g_GameLogic.battingOrderAndPositionMapping[team][0][0];
            storedInningInfo.pitching[team].nABs = 0;
            storedInningInfo.inningPitchesCompleted = 0;
        }
    }

    {
        int digit = g_BallsStrikesOuts.balls + g_BallsStrikesOuts.strikes * 16;
        for (i = 0; i < (int)ARRAY_COUNT(storedInningInfo.strikeBallDigits); i++) {
            if (storedInningInfo.strikeBallDigits[i] == 0) {
                if (i <= 0 || storedInningInfo.strikeBallDigits[i - 1] != digit) {
                    storedInningInfo.strikeBallDigits[i] = digit;
                }
                break;
            }
        }
    }
    SATURATING_INCREMENT(storedInningInfo.inningPitchesCompleted);
    runScored();
    if (g_d_GameSettings.exhibitionMatchInd == 0) {
        challenge_postPitchStarMissionTracking();
    }
}

// .text:0x00079EF4 size:0x260 mapped:0x806B8F88
void updatePitcherStatsOnScoreChange(void) {
    int lead = g_Scores.scores[g_GameLogic.battingTeamIsHome].total - g_Scores.scores[g_GameLogic.fieldingTeamIsHome].total;
    int battingTeam = g_GameLogic.battingTeamIsHome;
    int fieldingTeam = g_GameLogic.fieldingTeamIsHome;
    s32 i;
    int leadAfterRun;
    u8* leadState;

    if (lead > 0 && lead <= g_Scores.rbisWaitingToBeAddedToScore) {
        g_Scores.lastLeadChangeInning = g_Scores.Inning;
    }
    if (lead >= 0) {
        g_Scores.lossPitcherCandidate[battingTeam] = -1;
    }
    if (lead <= g_Scores.rbisWaitingToBeAddedToScore && lead > 0) {
        if (g_Scores.rbisWaitingToBeAddedToScore == 1) {
            for (i = 0; i < NUM_BASES; i++) {
                if (g_Runners[i].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
                    g_Scores.lossPitcherCandidate[fieldingTeam] = g_Runners[i].pitcherWhoLetRunnerOnBase;
                    break;
                }
            }
        } else {
            leadAfterRun = g_Scores.rbisWaitingToBeAddedToScore;
            for (i = 3; i >= 0; i--) {
                if (g_Runners[i].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
                    if (lead == leadAfterRun) {
                        g_Scores.lossPitcherCandidate[fieldingTeam] = g_Runners[i].pitcherWhoLetRunnerOnBase;
                        break;
                    }
                    leadAfterRun--;
                }
            }
        }
    }
    if (lead >= 0) {
        g_Scores.winPitcherCandidate[fieldingTeam] = -1;
        leadState = &g_Scores.starterLeadState[fieldingTeam];
        if (*leadState == STARTER_LEAD_STATE_STARTER) {
            // BUG: the team that lost the lead is fieldingTeam, but this counts the batting team's pitchers.
            if (g_Scores.pitchersUsed[battingTeam] == 1) {
                *leadState = STARTER_LEAD_STATE_NONE;
            } else {
                *leadState = STARTER_LEAD_STATE_RELIEVER;
            }
        }
    }
    if (lead <= g_Scores.rbisWaitingToBeAddedToScore && lead > 0) {
        g_Scores.winPitcherCandidate[battingTeam] = g_Scores.lastPitcher[battingTeam];
        g_Scores.pitchersUsedWhenLeadTaken[battingTeam] = g_Scores.pitchersUsed[battingTeam];
        if (g_Scores.starterLeadState[battingTeam] == STARTER_LEAD_STATE_NONE) {
            if (g_Scores.pitchersUsed[battingTeam] == 1) {
                g_Scores.starterLeadState[battingTeam] = STARTER_LEAD_STATE_STARTER;
            } else {
                g_Scores.starterLeadState[battingTeam] = STARTER_LEAD_STATE_RELIEVER;
            }
        } else if (g_Scores.starterLeadState[battingTeam] == STARTER_LEAD_STATE_STARTER) {
            if (g_Scores.pitchersUsed[battingTeam] > 1) {
                g_Scores.starterLeadState[battingTeam] = STARTER_LEAD_STATE_RELIEVER;
            }
        }
    }
    if (lead >= 0) {
        pitchingInfo_A_H[g_GameLogic.teamFielding][g_GameLogic.battingOrderAndPositionMapping[fieldingTeam][0][0]]
            .holdEligible = 0;
    }
}

// .text:0x00079DD4 size:0x120 mapped:0x806B8E68
void checkSaveSituation(void) {
    int pitcher;
    int battingTeam = g_GameLogic.battingTeamIsHome;
    int lead = g_Scores.scores[g_GameLogic.fieldingTeamIsHome].total - g_Scores.scores[battingTeam].total;
    int fieldingTeam = g_GameLogic.fieldingTeamIsHome;

    g_Scores.savePitcherCandidate[fieldingTeam] = -1;
    if (lead <= 0) {
        return;
    }
    if (!(g_Scores.Inning + 2 < g_Scores.inningLimit ||
          (g_Scores.Inning + 2 == g_Scores.inningLimit && g_BallsStrikesOuts.outs == 0))) {
        if (lead > 3 || !(g_Scores.Inning < g_Scores.inningLimit || (g_Scores.Inning >= g_Scores.inningLimit && g_BallsStrikesOuts.outs == 0))) {
            int onBase = 0;
            s32 i;
            for (i = 1; i < NUM_BASES; i++) {
                if (g_Runners[i].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                    onBase++;
                }
            }
            if (lead > onBase + 2) {
                return;
            }
        }
    }
    pitcher = g_GameLogic.battingOrderAndPositionMapping[fieldingTeam][0][0];
    g_Scores.savePitcherCandidate[fieldingTeam] = pitcher;
    pitchingInfo_A_H[g_GameLogic.teamFielding][pitcher].holdEligible = 1;
}

// .text:0x00079ACC size:0x308 mapped:0x806B8B60
void midPlay_trackStats(void) {
    s32 i;
    u8* stat;

    if (storedInningInfo.batterResultBase == -1) {
        setInitialTotalBasesOnHit();
    } else if (storedInningInfo.batterResultBase >= 1) {
        adjustTotalBasesOnHit();
    }

    if (storedInningInfo.batterResultBase == 1 && storedInningInfo.runnersTargetedWhileBatterForceable == 0 &&
        g_BallsStrikesOuts.howRunnerReachedBase == REACHED_BASE_TBD) {
        if (g_FieldingLogic.processErrorCode == FIELDING_ERROR_NONE || g_Ball.lineDriveThroughPitcherInd != 0 ||
            g_FieldingLogic.const_neg1 >= 0) {
            g_BallsStrikesOuts.howRunnerReachedBase = REACHED_BASE_ON_HIT;
        }
    }

    if (g_Ball.buntInd != 0) {
        runnerResultCd_bunt();
    } else if (g_BallsStrikesOuts.storedOuts != 2 && g_BallsStrikesOuts.outs < OUTS_PER_HALF_INNING) {
        if (storedInningInfo.playResultCode == PLAY_RESULT_CODE_NONE) {
            if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT || g_FieldingLogic.processErrorCode == FIELDING_ERROR_PENDING_DROPPED_FLY) {
                if (g_Ball.landingSpotZoneAwayFromHome >= BALL_ZONE_OF_SHALLOW) {
                    storedInningInfo.playResultCode = PLAY_RESULT_CODE_OUTFIELD_CATCH_FOR_OUT;
                }
            }
        } else if (storedInningInfo.playResultCode == PLAY_RESULT_CODE_OUTFIELD_CATCH_FOR_OUT) {
            if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT) {
                for (i = 1; i < NUM_BASES; i++) {
                    if (g_Runners[i].runnerStatus == RUNNER_STATUS_SCORED_DURING_PLAY) {
                        storedInningInfo.playResultCode = PLAY_RESULT_CODE_SAC_FLY_SCORED;
                    }
                }
            }
        }
    }

    trackForceOutsThisPlay();
    update_runnersBeingTargetedWhileBatterCanBeForcedOut();
    monitorForErrors();

    if ((g_Batter.captainStarSwingActivated != CAPTAIN_STAR_TYPE_NONE || g_Batter.nonCaptainStarSwingActivated != REGULAR_STAR_SWING_NONE ||
         g_Batter.moonShotInd != 0) &&
        g_Ball.framesSinceHit == 1) {
        if (BatterStats_P1_P2[g_GameLogic.teamBatting][g_Batter.rosterID].StarHitsActivated < 0xFE) {
            BatterStats_P1_P2[g_GameLogic.teamBatting][g_Batter.rosterID].StarHitsActivated++;
        } else {
            BatterStats_P1_P2[g_GameLogic.teamBatting][g_Batter.rosterID].StarHitsActivated = 0xFF;
        }
    }
}

// .text:0x00079A00 size:0xCC mapped:0x806B8A94
void trackForceOutsThisPlay(void) {
    if (storedInningInfo.nRunnersForcedOut == -1) {
        return;
    }
    if (storedInningInfo.nRunnersForcedOut == 0) {
        if (g_BallsStrikesOuts.runnerIndexForEachOutThisPitch[0] >= 0) {
            if (g_Runners[g_BallsStrikesOuts.runnerIndexForEachOutThisPitch[0]].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
                storedInningInfo.nRunnersForcedOut = 1;
            } else {
                storedInningInfo.nRunnersForcedOut = -1;
            }
        }
    }
    if (storedInningInfo.nRunnersForcedOut == 1) {
        if (g_BallsStrikesOuts.runnerIndexForEachOutThisPitch[1] >= 0) {
            s16 cd = g_Runners[g_BallsStrikesOuts.runnerIndexForEachOutThisPitch[1]].forceOutCd;
            if (cd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
                storedInningInfo.nRunnersForcedOut = 2;
            } else if (cd == -1) {
                storedInningInfo.nRunnersForcedOut = 3;
            } else {
                storedInningInfo.nRunnersForcedOut = -1;
            }
        }
    }
}

// .text:0x0007976C size:0x294 mapped:0x806B8800
void setInitialTotalBasesOnHit(void) {
    // Kept goto: skipping the second loop by testing base adds a compare.
    int runnerForced = 0;
    int base = -1;
    s32 i;

    if (g_FieldingLogic.liveBallReason != PICKOFF_STEAL_CODE_NONE) {
        storedInningInfo.batterResultBase = 0;
        return;
    }
    if (g_Ball.ballInitialHitDoneInd != 0 && g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR &&
        g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_FOUL) {
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_CAUGHT || g_FieldingLogic.infieldFlyIndicator == 2) {
            base = 0;
        } else if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN ||
                   g_Ball.deadBallReason == DEAD_BALL_REASON_GROUND_RULE_DOUBLE) {
            base = 1;
        } else {
            for (i = 0; i < NUM_BASES; i++) {
                if (g_Runners[i].forceOutCd == FORCE_OUT_TYPE_FORCED_TO_ADVANCE) {
                    runnerForced = 1;
                }
                if (g_Runners[i].forceOutCd == FORCE_OUT_TYPE_OUT_ON_FORCE) {
                    runnerForced = 2;
                }
            }
            if (runnerForced == 2) {
                base = 0;
            } else if (runnerForced == 0) {
                if (storedInningInfo.baserunnerTrackingState == BASERUNNER_TRACKING_COMPLETE &&
                    g_Runners[0].runnerStatus == RUNNER_STATUS_ON_FIELD) {
                    base = 1;
                }
                if (g_Ball.fielderWithBallIndexStored2 >= 0 && g_Ball.fielderWithBallIndexStored2 <= FIELDING_POSITION_SHORTSTOP &&
                    g_Ball.ballZoneWhenCaught <= BALL_ZONE_IF_DIRT && base == 1) {
                    for (i = 1; i < NUM_BASES; i++) {
                        if (g_Runners[i].runnerStatus == RUNNER_STATUS_OUT_DURING_PLAY) {
                            base = 0;
                            goto end;
                        }
                    }
                    for (i = 1; i < NUM_BASES; i++) {
                        if (g_Runners[i].runnerStatus != RUNNER_STATUS_NONE &&
                            g_Runners[i].baseStandingOn < 0 &&
                            g_Runners[i].runnerStatus != RUNNER_STATUS_SCORED_DURING_PLAY &&
                            g_Runners[i].currentBase <= g_Runners[i].startingBase_baseAchieved) {
                            break;
                        }
                    }
                    if (i < NUM_BASES) {
                        base = -1;
                    }
                }
            }
        }
    }
end: // goto: leaves the second loop; an inline helper for the first loop does not match
    storedInningInfo.batterResultBase = base;
}
