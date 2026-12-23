#ifndef __MENUS_CAPTAIN_SELECT_TEAMSELECT_H_
#define __MENUS_CAPTAIN_SELECT_TEAMSELECT_H_

#include "mssbTypes.h"

void captainSelect_loadChallengeCaptainRoster(void);
void captainSelect_initState(void);
void saveMenuMemoryStackRange(void);
void captainSelect_saveMemoryStackRange(void);
void captainSelect_resetModelLoadState(void);
void captainSelect_checkCaptainsLocked(void);
void captainSelect_updateCursors(void);
void captainSelect_countFrames(void);
void captainSelect_initScreen(void);
void captainSelectScreen_manager(void);
void copyTeam0RosterToInMemRoster(void);
void captainSelect_resetForMainMenu(void);
void captainSelect_initGridCursors(void);

#endif // !__MENUS_CAPTAIN_SELECT_TEAMSELECT_H_
