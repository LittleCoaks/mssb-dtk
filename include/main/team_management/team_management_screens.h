#ifndef __TEAM_MANAGEMENT_TEAM_MANAGEMENT_SCREENS_H_
#define __TEAM_MANAGEMENT_TEAM_MANAGEMENT_SCREENS_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

void starMissionMenu_open(MenuScene* scene);
void battingOrderProcessInputs(MenuScene* scene, s32 port);
#if VERSION >= VERSION_JP // in the demos these are part of team_management_load.c
void teamManagementGraphics_fieldingAlignmentScreen(MenuScene* scene);
void teamManagementGraphics_battingOrderScreen(MenuScene* scene);
void teamManagementGraphics_challengeInfo(MenuScene* scene);
void teamManagementGraphics_fieldingAlignmentInfo(MenuScene* scene);
void teamManagementGraphics_battingOrderInfo(MenuScene* scene);
#endif
void teamManagementGraphics_steadyState(void);
void zMenu_setAbilityIcons(MenuScene* scene, u8 port, u32 abilities);
void teamManagement_startExit(MenuScene* scene, s32 port);
void teamManagement_startReturnEntry(MenuScene* scene, s32 port);
void teamManagement_finishLoad(MenuScene* scene, s32 port);
void teamManagement_startEnterRoster(MenuScene* scene, s32 port);
void teamManagement_showHighChemTeammates(MenuScene* scene, s32 port, s32 selection);
void teamManagement_startLoad(MenuScene* scene, s32 port);
#if VERSION < VERSION_JP // only the demos have it
void teamManagement_startCursorToConfirmInGame(MenuScene* scene, s32 port);
#endif
void teamManagement_startEnterRosterInGame(MenuScene* scene, s32 port);
void starMissionMenu_moveCursor(MenuScene* scene);
#if VERSION >= VERSION_JP // static in the demos
void teamManagement_updateCursorMove(MenuScene* scene, s32 port);
#endif
void teamManagement_animateCursorMove(MenuScene* scene, s32 port);
void teamManagement_animateSwap(MenuScene* scene, s32 port);
void teamManagement_startRosterViewChange(MenuScene* scene, s32 port);

#endif // !__TEAM_MANAGEMENT_TEAM_MANAGEMENT_SCREENS_H_
