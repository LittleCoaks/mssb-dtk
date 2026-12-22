#ifndef __MENUS_CHARACTER_SELECT_LINEUP_AND_Z_MENU_H_
#define __MENUS_CHARACTER_SELECT_LINEUP_AND_Z_MENU_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

void css_updateLineupEditExitAnim(MenuScene *scene, s32 channel);
void css_updateLineupEditPickAnim(MenuScene *scene, s32 channel);
void css_updateLineupEditCancelAnim(MenuScene *scene, s32 channel);
void css_startStepWithoutAnim(int unused, int channel);
void css_updateRosterClearAndZMenu(MenuScene *scene, s32 port);
void css_updateZMenuMainPage(MenuScene *scene, u8 channel);
void css_updateZMenuStarMovesPage(MenuScene *scene, u8 channel);

#endif // !__MENUS_CHARACTER_SELECT_LINEUP_AND_Z_MENU_H_
