#ifndef __TEAM_MANAGEMENT_ORDERCHANGE_H_
#define __TEAM_MANAGEMENT_ORDERCHANGE_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"
#include "menus/system/menu_sounds.h"

/* Sound effects of the team management menus. The menu sounds are MENU_SFX_*. */
typedef enum _TM_SOUND {
    TM_SOUND_SCOUT_FLAG = SOUND_ID(0x1B1),       // a scout flag lit (activeRel == ACTIVE_REL_GAME)
    TM_SOUND_SCOUT_FLAG_MENU = SOUND_ID(0x1E6),  // a scout flag lit (activeRel != ACTIVE_REL_GAME)
} TM_SOUND;

// The top of a stat bar in the team management stat views and the Challenge stat caps.
#define STAT_BAR_MAX 10
#define SCOUT_FLAGS_PER_CHARACTER 5 // the scout flag UI records are flag + player * SCOUT_FLAGS_PER_CHARACTER

s8 teamManagement_getCursorPosForPosition(u8 team, int position);
void transferStatsToInMemRoster(u8 team);
int randRangeInclusive(int a, int b);
#if VERSION < VERSION_JP // only in the demos
u32 nextRandSeed(void);
#endif
void playMenuInputSound(u16 input);
void changeMenuScreen(u16 screen);
BOOL checkUIRecordReachedFrame(MenuScene* scene, int handle, int frame);
BOOL stopUIRecordAtFrame(MenuScene* scene, int handle, int frame);
void challengeStarMenu(void);
void starMenuCursor(void);
void swapPosMenu_left_rightPress(u8 right, u8 team);
void swapPosMenu_up_downPress(u8 down, u8 team);

extern u8 swapHighChemTeammates[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
extern u8 swapCharIsStarred[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

#endif // !__TEAM_MANAGEMENT_ORDERCHANGE_H_
