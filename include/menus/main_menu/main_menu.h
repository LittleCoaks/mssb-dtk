#ifndef __MENUS_MAIN_MENU_MAIN_MENU_H_
#define __MENUS_MAIN_MENU_MAIN_MENU_H_

#include "mssbTypes.h"

void mainMenu_handleInput(void);
void mainMenu_handleInputCopy(void);
void assignPlayerPorts(void);
void resetGameSetupState(void);
void cursorSndFx(u16 button);
void mainMenu_resetSceneFlags(void);
void moveCursorVertical(int *cursor, u8 port, int count);
void fn_2_1DC4(void);
void mainMenu_selectMode(void);
void mainMenu_update(void);
void mainMenuScreen(void);
void setDemoRosterFromCaptain(void);
void setDemoRosterWarioVsDK(void);
void randomizeMatchSetup(u8 mode, BOOL finish, BOOL rebuild);
void randomizeRestOfMatchSetup(void);

#endif // !__MENUS_MAIN_MENU_MAIN_MENU_H_
