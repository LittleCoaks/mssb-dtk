#ifndef __MAIN_FRONTEND_GAME_SETUP_SCREEN_H_
#define __MAIN_FRONTEND_GAME_SETUP_SCREEN_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

void gameSetup_animateRowValue(u8 slot, u8 other, MenuScene *scene);
void gameSetup_finishChange(MenuScene *scene, int port);
void gameSetup_startChange(MenuScene *scene, int port);
void gameSetup_startControlsOpen(MenuScene *scene, int port);
void gameSetup_startOpen(MenuScene *scene, int port);
void gameSetup_init(void);
void gameSetup_update(void);

#endif // !__MAIN_FRONTEND_GAME_SETUP_SCREEN_H_
