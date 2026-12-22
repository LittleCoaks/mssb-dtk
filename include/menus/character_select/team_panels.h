#ifndef __MENUS_CHARACTER_SELECT_TEAM_PANELS_H_
#define __MENUS_CHARACTER_SELECT_TEAM_PANELS_H_

#include "mssbTypes.h"
#include "main/ui/File_0x80034e20.h"

void captainSelect_endCursorMoveAnim(MenuScene *scene, s32 channel);
void captainSelect_startCursorMoveAnim(MenuScene *scene, s32 channel);
void captainSelect_endExitAnim(MenuScene *scene, s32 channel);
void captainSelect_startExitAnim(MenuScene *scene, s32 channel);
void captainSelect_endLoadAnim(MenuScene *scene, s32 channel);
void captainSelect_startLoadAnim(MenuScene *scene, s32 channel);
void css_updateTeamPanels(void);
void css_initTeamPanelsTask(void);

#endif // !__MENUS_CHARACTER_SELECT_TEAM_PANELS_H_
