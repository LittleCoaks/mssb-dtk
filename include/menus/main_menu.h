#ifndef __MENUS_MAIN_MENU_H_
#define __MENUS_MAIN_MENU_H_

#include "mssbTypes.h"

void fn_2_1578(void);
void fn_2_1800(void);
void fn_2_1A88(void);
void fn_2_1BAC(void);
void cursorSndFx(u16 button);
void fn_2_1D28(void);
void fn_2_1D54(int *cursor, u8 port, int count);
void fn_2_1DC4(void);
void fn_2_1DC8(void);
void mainMenuRelated(void);
void mainMenuScreen(void);
void fn_2_2BB8(void);
void fn_2_2D1C(void);
void loadDemoMatch(u8 mode, BOOL finish, BOOL rebuild);
void fn_2_3204(void);

#endif // !__MENUS_MAIN_MENU_H_
