#ifndef __TEAM_MANAGEMENT_ORDERCHANGE_H_
#define __TEAM_MANAGEMENT_ORDERCHANGE_H_

#include "mssbTypes.h"
#include "main/ui/File_0x80034e20.h"
#include "menus/system/menu_sounds.h"

/* Sound effects of the team management menus. The menu sounds are MENU_SFX_*. */
typedef enum _TM_SOUND {
    TM_SOUND_SCOUT_FLAG = 0x1B1,       // a scout flag lit, in game (_06 == 2)
    TM_SOUND_SCOUT_FLAG_MENU = 0x1E6,  // a scout flag lit, outside game (_06 != 2)
} TM_SOUND;

s8 teamManagement_getCursorPosForPosition(u8 team, int position);
void transferStatsToInMemRoster(u8 team);
int randRangeInclusive(int a, int b);
void playMenuInputSound(u16 input);
void changeMenuScreen(u16 screen);
BOOL checkUIRecordReachedFrame(MenuScene* scene, int handle, int frame);
BOOL stopUIRecordAtFrame(MenuScene* scene, int handle, int frame);
void challengeStarMenu(void);
void starMenuCursor(void);
void swapPosMenu_left_rightPress(u8 right, u8 team);
void swapPosMenu_up_downPress(u8 down, u8 team);

#endif // !__TEAM_MANAGEMENT_ORDERCHANGE_H_
