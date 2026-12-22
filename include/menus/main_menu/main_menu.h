#ifndef __MENUS_MAIN_MENU_MAIN_MENU_H_
#define __MENUS_MAIN_MENU_MAIN_MENU_H_

#include "mssbTypes.h"

void mainMenu_handleInput(void);
void fn_2_1800(void);
void assignPlayerPorts(void);
void resetGameSetupState(void);
void cursorSndFx(u16 button);
void fn_2_1D28(void);
void moveCursorVertical(int *cursor, u8 port, int count);
void fn_2_1DC4(void);
void mainMenu_selectMode(void);
void mainMenuRelated(void);
void mainMenuScreen(void);
void setDemoRosterFromCaptain(void);
void setDemoRosterWarioVsDK(void);
void loadDemoMatch(u8 mode, BOOL finish, BOOL rebuild);
void reloadDemoMatch(void);

#endif // !__MENUS_MAIN_MENU_MAIN_MENU_H_
