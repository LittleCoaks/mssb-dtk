#ifndef __MENUS_CHARACTER_SELECT_TEAM_SELECT_UI_H_
#define __MENUS_CHARACTER_SELECT_TEAM_SELECT_UI_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

void startTeamPanelTasks(void);
void menuBackground_initTask(void);
void menuBackground_updateTask(void);
void css_initTeamPanelsTask(void);
void css_updateTeamPanels(void);
void captainSelect_startLoadAnim(MenuScene *scene, s32 channel);
void captainSelect_endLoadAnim(MenuScene *scene, s32 channel);
void captainSelect_startExitAnim(MenuScene *scene, s32 channel);
void captainSelect_endExitAnim(MenuScene *scene, s32 channel);
void captainSelect_startCursorMoveAnim(MenuScene *scene, s32 channel);
void captainSelect_endCursorMoveAnim(MenuScene *scene, s32 channel);
void captainSelect_updateCancelAnim(MenuScene *scene, s32 channel);
void captainSelect_updateCancelP1LockedAnim(MenuScene *scene, s32 channel);
void captainSelect_updateChooseCpuAnim(MenuScene *scene);
void captainSelect_updateLeaveAnim(MenuScene *scene, s32 channel);
void captainSelect_updateReturnAnim(MenuScene *scene, s32 channel);
void css_startSelectCharacterAnim(MenuScene *scene, s32 channel);
void css_endSelectCharacterAnim(MenuScene *scene, s32 channel);
void css_startRemoveCharacterAnim(MenuScene *scene, s32 channel);
void css_endRemoveCharacterAnim(MenuScene *scene, s32 channel);
void css_showLineupCursor(MenuScene *scene, s32 channel);
void css_toggleGridCursor(MenuScene *scene, s32 channel);
void css_startReadyAnim(MenuScene *scene, s32 channel);
void css_endReadyAnim(MenuScene *scene, s32 channel);
void css_startUnreadyAnim(MenuScene *scene, s32 channel);
void css_endUnreadyAnim(MenuScene *scene, s32 channel);
void css_startCursorMoveAnim(MenuScene *scene, s32 channel);
void css_endCursorMoveAnim(MenuScene *scene, s32 channel);
void css_updateLoadAnim(MenuScene *scene, s32 channel);
void css_startLoadFromCaptainSelectAnim(MenuScene *scene, s32 channel);
void css_endLoadFromCaptainSelectAnim(MenuScene *scene, s32 channel);
void css_startExitAnim(MenuScene *scene, s32 channel);
void css_endExitAnim(MenuScene *scene, s32 channel);
void css_startLeaveAnim(MenuScene *scene, s32 channel);
void css_endLeaveAnim(MenuScene *scene, s32 channel);
void css_startRosterCompleteAnim(MenuScene *scene, s32 channel);
void css_endRosterCompleteAnim(MenuScene *scene, s32 channel);
void css_startCursorBackFromDoneAnim(MenuScene *scene, s32 channel);
void css_endCursorBackFromDoneAnim(MenuScene *scene, s32 channel);
void css_startRandomFillAnim(MenuScene *scene, s32 channel);
void css_endRandomFillAnim(MenuScene *scene, s32 channel);
void css_startCursorToDoneAnim(MenuScene *scene, s32 channel);
void css_endCursorToDoneAnim(MenuScene *scene, s32 channel);
void css_updateDoneRandomSwitchAnim(MenuScene *scene, s32 channel);
void css_updateClearRosterAnim(MenuScene *scene, s32 channel);
void css_updateLineupEditEnterAnim(MenuScene *scene, s32 channel);
void css_updateLineupEditExitAnim(MenuScene *scene, s32 channel);
void css_updateLineupEditPickAnim(MenuScene *scene, s32 channel);
void css_updateLineupEditCancelAnim(MenuScene *scene, s32 channel);
void css_startStepWithoutAnim(int unused, int channel);
void css_updateRosterClearAndZMenu(MenuScene *scene, s32 port);
void css_updateZMenuMainPage(MenuScene *scene, u8 channel);
void css_updateZMenuStarMovesPage(MenuScene *scene, u8 channel);
void css_setFieldingAbilityIcons(MenuScene *scene, u8 channel, u32 abilities);
void fn_2_7664C(void);
void captainSelect_animateCaptainIcons(MenuScene *scene, u8 channel);
void captainSelect_animateChallengeCaptainIcons(MenuScene *scene);
void fn_2_7609C(s32 unused, u8 team, u8 state);
void fn_2_76098(void);
void teamSelectionSetChemStars(MenuScene *scene, s32 channel);
E(u8, BOOL) css_chemistryStarsDone(MenuScene *scene, s32 channel);
void css_showCharacterStats(MenuScene *scene, s32 channel);
void css_setStatBar(MenuScene *scene, s32 channel, s32 rating, u8 bar);
s32 css_getVariantColor(E(s32, CHAR_ID) character);
void mainMenu_startButtonScene(void);
void mainMenu_initButtonScene(void);
void mainMenu_updateButtonScene(void);
void mainMenu_startOpenAnim(MenuScene *scene);
void mainMenu_endOpenAnim(MenuScene *scene);
void mainMenu_startStepWithoutAnim(void);
void mainMenu_endStepWithoutAnim(void);
void mainMenu_startCursorMoveAnim(MenuScene *scene);
void mainMenu_endCursorMoveAnim(MenuScene *scene);
s32 mainMenu_getCursorStartFrame(s32 cursor);
s32 mainMenu_getCursorEndFrame(s32 cursor);
s32 mainMenu_getCursorPlayMode(s32 cursor);
void captainSelect_setCaptainIcons(MenuScene *scene, s32 channel);

#endif // !__MENUS_CHARACTER_SELECT_TEAM_SELECT_UI_H_
