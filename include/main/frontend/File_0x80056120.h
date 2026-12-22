#ifndef __FRONTEND_FILE_0X80056120_H_
#define __FRONTEND_FILE_0X80056120_H_

#include "mssbTypes.h"
#include "main/ui/File_0x80034e20.h"

void gameSetup_animateRowValue(u8 slot, u8 other, MenuScene *scene);
void gameSetup_finishChange(MenuScene *scene, int port);
void gameSetup_startChange(MenuScene *scene, int port);
void gameSetup_startControlsOpen(MenuScene *scene, int port);
void gameSetup_startOpen(MenuScene *scene, int port);
void gameSetup_init(void);
void gameSetup_update(void);

#endif // !__FRONTEND_FILE_0X80056120_H_
