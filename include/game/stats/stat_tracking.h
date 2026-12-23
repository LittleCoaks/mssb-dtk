#ifndef __GAME_STATS_STAT_TRACKING_H_
#define __GAME_STATS_STAT_TRACKING_H_

#include "mssbTypes.h"
#include "main/team_management/roster_data.h"

void setInitialTotalBasesOnHit(void);
void trackForceOutsThisPlay(void);
void midPlay_trackStats(void);
void checkSaveSituation(void);
void updatePitcherStatsOnScoreChange(void);
void postPitchStatUpdating(int arg);
void incrementPitchCount(void);
void stats_logCurrentPitcherAndCatcher(int arg);
void updatePitcherFieldingPositions(void);
int getBattingTeamAtBatIndex(void);
void fn_3_7AEE8(void);
void setRunnerOnBaseIndicators2(void);
void setRunnerOnBaseIndicators(void);
void intializeRunnersDuringTransition(void);
void resetGameControlVars_duringNewInning(void);
void initializeStats(void);
StatisticsBatter* getCurrentBatterStats(void);
StatisticsPitcher* getCurrentPitcherStats(void);
void stats_requestReplay2(void);
void stats_requestReplay(void);

#endif // !__GAME_STATS_STAT_TRACKING_H_
