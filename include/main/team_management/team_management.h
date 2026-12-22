#ifndef __TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_
#define __TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"

void teamManagement_takeInputs(s32 playerIndex);
extern LineUpInfo lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

#endif // !__TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_
