#ifndef __TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_
#define __TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_

#include "mssbTypes.h"
#include "main/team_management/roster_data.h"

/* ---- g_MatchInfo (0x803C5EA4, 0x3C bytes) --------------------------------- */
typedef struct {
    /* 0x00 */ u8 _00[5];
    /* 0x05 */ u8 player2Ind2;
    /* 0x06 */ u8 _06[0x11 - 0x06];
    /* 0x11 */ u8 challengeHeaderStarted; // the Challenge menu header is up
    /* 0x12 */ u8 _12[0x36 - 0x12];
    /* 0x36 */ u8 menuBackgroundChangeRequested; // asks the menu background to change; cleared once the change starts
    /* 0x37 */ u8 prevMenuBackground;    // element 0x123 + n, the background being replaced
    /* 0x38 */ u8 menuBackground;        // element 0x123 + n
    /* 0x39 */ u8 _39[0x3C - 0x39];
} MatchInfo_s; // size: 0x3C

extern MatchInfo_s g_MatchInfo;

void initTeamManagementScreen(void);
void fillChallengeOpponentRoster(void);

void updateTeamManagementProcess(void);

void teamManagement_takeInputs(s32 playerIndex);
extern LineUpInfo lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

extern u8 startupCardCheckDone;
extern u8 stadiumSelectFlags[8];

#endif // !__TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_
