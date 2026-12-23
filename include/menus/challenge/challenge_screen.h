#ifndef __MENUS_CHALLENGE_CHALLENGE_SCREEN_H_
#define __MENUS_CHALLENGE_CHALLENGE_SCREEN_H_

#include "mssbTypes.h"

void challenge_loadTeamStarModelTask(void);
void challenge_loadMapModelsTask(void);
void challenge_loadFontTask(void);
void challenge_loadScreenFilesTask(void);
void challenge_loadMapFilesTask(void);
void challengeModeScreen(void);
void challenge_unloadEndingFiles(void);
void challenge_unloadScreenFiles(void);
void challenge_initWork(void);
void fn_2_1C21C(void);
void challenge_scanUpperMenuGroups(void);
void challenge_assertStateValid(void);
void challenge_updateCallLakituPromptGroup(void);
void challenge_showMapHud(void);
void challenge_hideMapHud(void);
void challenge_markMinigameAreaBeaten(s32 idx);
void challenge_setCaptainBeaten(s32 idx);
void challenge_markCaptainAreaBeaten(s32 idx);
void challengeDebug_editStarMissionsTask(void);
void challengeDebug_editScoutFlagsTask(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_SCREEN_H_
