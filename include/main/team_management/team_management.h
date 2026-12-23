#ifndef __TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_
#define __TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_

#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"

void initTeamManagementScreen(void);
void fillChallengeOpponentRoster(void);

void updateTeamManagementProcess(void);

void teamManagement_takeInputs(s32 playerIndex);
extern LineUpInfo lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

extern u8 startupCardCheckDone;
extern u8 stadiumSelectFlags[8];

#endif // !__TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_
