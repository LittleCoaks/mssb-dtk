#ifndef __MENUS_CAPTAIN_SELECT_CAPTAIN_SELECT_OVERLAY_H_
#define __MENUS_CAPTAIN_SELECT_CAPTAIN_SELECT_OVERLAY_H_

#include "mssbTypes.h"
#include "main/ui/File_0x80034e20.h"

void captainSelect_endOverlayExitAnim(MenuScene *scene);
void captainSelect_startOverlayExitAnim(MenuScene *scene);
void fn_2_7293C(MenuScene *scene);
void fn_2_729E0(MenuScene *scene);
void captainSelect_endOverlayCaptainChangeAnim(void);
void captainSelect_startOverlayCaptainChangeAnim(MenuScene *scene);
void captainSelect_endOverlayHideAnim(MenuScene *scene);
void captainSelect_startOverlayHideAnim(MenuScene *scene);
void captainSelect_endOverlayShowAnim(MenuScene *scene);
void captainSelect_startOverlayShowAnim(MenuScene *scene);
void fn_2_73028(void);
s32 captainSelect_getChallengeCaptainIndex(void);
void captainSelect_updateOverlay(void);
void captainSelect_initOverlay(void);
void captainSelect_startScreenTasks(void);

#endif // !__MENUS_CAPTAIN_SELECT_CAPTAIN_SELECT_OVERLAY_H_
