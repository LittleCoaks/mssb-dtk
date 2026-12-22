#ifndef __MENUS_STADIUM_SELECT_STADIUM_SELECT_UI_H_
#define __MENUS_STADIUM_SELECT_STADIUM_SELECT_UI_H_

#include "mssbTypes.h"

/* The stadium select scene node: a MenuScene with its own counter. */
typedef struct StadiumScene {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u16 firstHandle;
    /* 0x16 */ u16 handleCount;
    /* 0x18 */ u16 previewTimer; // the stadium preview shows its next picture every 100 frames
} StadiumScene;

void menuBackground_updateTask(void);
void menuBackground_initTask(void);
void css_startScreenTasks(void);
void challengeDifficulty_updateScene(void);
void challengeDifficulty_initScene(void);
void stadiumSelect_startUiTasks(void);
void stadiumSelect_updateLeaveAnim(StadiumScene *scene);
void stadiumSelect_updateReturnAnim(StadiumScene *scene);
void stadiumSelect_updateConfirmAnim(StadiumScene *scene);
void stadiumSelect_updateCursorMoveAnim(StadiumScene *scene, s32 arg);
void stadiumSelect_updateExitAnim(StadiumScene *scene);
void stadiumSelect_updateEnterAnim(StadiumScene *scene);
void stadiumSelect_updateScene(void);
void stadiumSelect_initSceneTask(void);
void stadiumSelect_startScene(void);
void fn_2_8515C(void);
void twoChoicePrompt_closeAfterDelayTask(void);
void twoChoicePrompt_updateTask(void);
BOOL twoChoicePrompt_handleInput(u16 held, u16 buttons, u32 repeat);

#endif // !__MENUS_STADIUM_SELECT_STADIUM_SELECT_UI_H_
