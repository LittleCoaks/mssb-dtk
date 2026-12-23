#ifndef __GAME_MATCH_SETUP_ROSTER_INIT_H_
#define __GAME_MATCH_SETUP_ROSTER_INIT_H_

#include "mssbTypes.h"

// The lineup position (battingOrderAndPositionMapping[..][1]) of a player who bats without fielding
#define LINEUP_POSITION_DH 9

// Lineup slot or position of a player who is not in the lineup. The lineup slot starts at 0. stat_tracking.c sets it
// only on the displaced pitcher's entry when a DH is in the lineup.
#define NOT_IN_LINEUP 0xA

void setRunnerSpeedConstants(int runnerIdx);
void initializeInMemRunner(int rosterID, int runnerIdx);
void setInMemBatterConstants(int rosterID);
u8 getThrowSpeedBasedOnArmStrengthStat(u8 armStrength);
void setFielderValues(int rosterID, int fielderIndex);
void setPitcherStatsToInMemPitcher(int rosterIdx);
void initRosterForMatch(void);

#endif // !__GAME_MATCH_SETUP_ROSTER_INIT_H_
