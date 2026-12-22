#ifndef __MENUS_CHARACTER_SELECT_TEXT_744C8_H_
#define __MENUS_CHARACTER_SELECT_TEXT_744C8_H_

#include "mssbTypes.h"
#include "main/ui/File_0x80034e20.h"

void fn_2_73994(MenuScene *scene, s32 channel);
s32 fn_2_73B54(s32 cursor);
s32 fn_2_73B94(s32 cursor);
s32 fn_2_73BF0(s32 cursor);
void mainMenu_endCursorMoveAnim(MenuScene *scene);
void mainMenu_startCursorMoveAnim(MenuScene *scene);
void fn_2_744C8(void);
void fn_2_74518(void);
void fn_2_74564(MenuScene *scene);
void fn_2_7463C(MenuScene *scene);
void mainMenu_updateButtonScene(void);
void mainMenu_initButtonScene(void);
void mainMenu_startButtonScene(void);
s32 fn_2_74DB8(E(s32, CHAR_ID) character);
void fn_2_74E14(MenuScene *scene, s32 channel, s32 rating, u8 bar);
void gfx_cssCharStatBars_and_sthgElse(MenuScene *scene, s32 port);
E(u8, BOOL) fn_2_75B58(MenuScene *scene, s32 team);
void teamSelectionSetChemStars(MenuScene *scene, s32 team);
void fn_2_76098(void);
void fn_2_7609C(s32 unused, u8 value, u8 state);
void fn_2_760CC(MenuScene *scene);
void fn_2_7630C(MenuScene *scene, u8 arg);
void fn_2_7664C(void);
void fn_2_76650(MenuScene *scene, u8 team, u32 mask);

#endif // !__MENUS_CHARACTER_SELECT_TEXT_744C8_H_
