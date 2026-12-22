#ifndef __TEAM_MANAGEMENT_ORDERCHANGE_H_
#define __TEAM_MANAGEMENT_ORDERCHANGE_H_

#include "mssbTypes.h"
#include "main/ui/File_0x80034e20.h"

/* Sound effects of the team management menus. The values are the game's sound ids. */
typedef enum _TM_SOUND {
    TM_SOUND_CURSOR = 0x1B7,     // cursor moved, a page or row changed, or a batting stance changed in place
    TM_SOUND_CONFIRM = 0x1B8,    // picked, or a choice taken
    TM_SOUND_BACK = 0x1B9,       // a menu closed, or a choice dropped
    TM_SOUND_DENIED = 0x1BA,     // a press that does nothing here
    TM_SOUND_MENU_OPEN = 0x1BF,  // a menu or popup opened, or a superstar pick started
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
