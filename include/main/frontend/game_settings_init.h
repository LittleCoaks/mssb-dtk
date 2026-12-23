#ifndef __MAIN_FRONTEND_GAME_SETTINGS_INIT_H_
#define __MAIN_FRONTEND_GAME_SETTINGS_INIT_H_

#include "mssbTypes.h"

#if VERSION >= VERSION_JP // in the demos this is in game_settings_update.c
void initGameSettingsScreenState(void);
#endif

extern u8 lbl_803C5EF8[0xC];

#endif // !__MAIN_FRONTEND_GAME_SETTINGS_INIT_H_
