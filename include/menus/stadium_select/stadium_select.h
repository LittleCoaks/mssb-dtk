#ifndef __MENUS_STADIUM_SELECT_STADIUM_SELECT_H_
#define __MENUS_STADIUM_SELECT_STADIUM_SELECT_H_

#include "mssbTypes.h"
#include "main/text/text.h"

extern u8 cursorToStadIDMapping[6];

s32 setElementIndexOnLastFrame(UnkText988Arg* arg0, s32 indexOffset, s32 arg2, u16* arg3, u16 arg4);
void stadiumSelectControls(u8 idx);
void selectStadiumScreen(void);
void copyTeam0RosterToInMemRoster(void);
void stadiumSelect_resetForMainMenu(void);
void stadiumSelect_initCaptainGridCursors(void);

#endif // !__MENUS_STADIUM_SELECT_STADIUM_SELECT_H_
