#ifndef __MENUS_CHARACTER_SELECT_CSS_MAIN_MENU_AND_STATS_H_
#define __MENUS_CHARACTER_SELECT_CSS_MAIN_MENU_AND_STATS_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

void captainSelect_setCaptainIcons(MenuScene *scene, s32 channel);
s32 mainMenu_getCursorPlayMode(s32 cursor);
s32 mainMenu_getCursorEndFrame(s32 cursor);
s32 mainMenu_getCursorStartFrame(s32 cursor);
void mainMenu_endCursorMoveAnim(MenuScene *scene);
void mainMenu_startCursorMoveAnim(MenuScene *scene);
void mainMenu_endStepWithoutAnim(void);
void mainMenu_startStepWithoutAnim(void);
void mainMenu_endOpenAnim(MenuScene *scene);
void mainMenu_startOpenAnim(MenuScene *scene);
void mainMenu_updateButtonScene(void);
void mainMenu_initButtonScene(void);
void mainMenu_startButtonScene(void);
s32 css_getVariantColor(E(s32, CHAR_ID) character);
void css_setStatBar(MenuScene *scene, s32 channel, s32 rating, u8 bar);
void css_showCharacterStats(MenuScene *scene, s32 channel);
E(u8, BOOL) css_chemistryStarsDone(MenuScene *scene, s32 channel);
void teamSelectionSetChemStars(MenuScene *scene, s32 channel);
void fn_2_76098(void);
void fn_2_7609C(s32 unused, u8 team, u8 state);
void captainSelect_animateChallengeCaptainIcons(MenuScene *scene);
void captainSelect_animateCaptainIcons(MenuScene *scene, u8 channel);
void fn_2_7664C(void);
void css_setFieldingAbilityIcons(MenuScene *scene, u8 channel, u32 abilities);

extern UIRecordDescriptor menuBackgroundLayout[6];
extern UIRecordDescriptor cssTeamPanelLayout[237];

#endif // !__MENUS_CHARACTER_SELECT_CSS_MAIN_MENU_AND_STATS_H_
