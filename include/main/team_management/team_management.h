#ifndef __TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_
#define __TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"

/* Sound effects of the team management menus. The values are the game's sound ids. */
typedef enum _TM_SOUND {
    TM_SOUND_CURSOR = 0x1B7,     // cursor moved, or a page or row changed
    TM_SOUND_CONFIRM = 0x1B8,    // picked, or a choice taken
    TM_SOUND_BACK = 0x1B9,       // a menu closed, or a choice dropped
    TM_SOUND_DENIED = 0x1BA,     // a press that does nothing here
    TM_SOUND_MENU_OPEN = 0x1BF,  // a menu or popup opened
} TM_SOUND;

void teamManagement_takeInputs(s32 playerIndex);
extern LineUpInfo lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

#endif // !__TEAM_MANAGEMENT_TEAM_MANAGEMENT_H_
