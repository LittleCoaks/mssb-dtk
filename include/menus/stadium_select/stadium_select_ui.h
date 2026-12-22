#ifndef __MENUS_STADIUM_SELECT_STADIUM_SELECT_UI_H_
#define __MENUS_STADIUM_SELECT_STADIUM_SELECT_UI_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"

void menuBackground_updateTask(void);
void menuBackground_initTask(void);
void css_startScreenTasks(void);
void challengeDifficulty_updateScene(void);
void challengeDifficulty_initScene(void);
void stadiumSelect_startUiTasks(void);
void stadiumSelect_updateLeaveAnim(TextScene *scene);
void stadiumSelect_updateReturnAnim(TextScene *scene);
void stadiumSelect_updateConfirmAnim(TextScene *scene);
void stadiumSelect_updateCursorMoveAnim(TextScene *scene, s32 arg);
void stadiumSelect_updateExitAnim(TextScene *scene);
void stadiumSelect_updateEnterAnim(TextScene *scene);
void stadiumSelect_updateScene(void);
void stadiumSelect_initSceneTask(void);
void stadiumSelect_startScene(void);
void fn_2_8515C(void);
void twoChoicePrompt_closeAfterDelayTask(void);
void twoChoicePrompt_updateTask(void);
BOOL twoChoicePrompt_handleInput(u16 unkR3, u16 buttons, u32 unkR5);

#endif // !__MENUS_STADIUM_SELECT_STADIUM_SELECT_UI_H_
