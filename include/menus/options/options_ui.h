#ifndef __MENUS_OPTIONS_OPTIONS_UI_H_
#define __MENUS_OPTIONS_OPTIONS_UI_H_

#include "mssbTypes.h"
#include "main/ui/File_0x80034e20.h"

void menuCamera_setPreset(u8 value);
void options_updateOverlayTask(void);
void options_initOverlayTask(void);
void options_updateEditToggleAnim(MenuScene *scene);
void options_startEditToggleAnim(MenuScene *scene);
void options_finishValueChangeAnim(void);
void options_startValueChangeAnim(MenuScene *scene);
void options_finishCursorMoveAnim(void);
void options_startCursorMoveAnim(MenuScene *scene);
void options_updateCloseAnim(MenuScene *scene);
void options_startCloseAnim(MenuScene *scene);
void options_updateOpenAnim(MenuScene *scene);
void options_startOpenAnim(MenuScene *scene);
void options_updateUITask(void);
void options_initUITask(void);
void options_openUI(void);

#endif // !__MENUS_OPTIONS_OPTIONS_UI_H_
