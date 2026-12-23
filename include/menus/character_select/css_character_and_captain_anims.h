#ifndef __MENUS_CHARACTER_SELECT_CSS_CHARACTER_AND_CAPTAIN_ANIMS_H_
#define __MENUS_CHARACTER_SELECT_CSS_CHARACTER_AND_CAPTAIN_ANIMS_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

void css_startUnreadyAnim(MenuScene *scene, s32 channel);
void css_endReadyAnim(MenuScene *scene, s32 channel);
void css_startReadyAnim(MenuScene *scene, s32 channel);
void css_toggleGridCursor(MenuScene *scene, s32 channel);
void css_showLineupCursor(MenuScene *scene, s32 channel);
void css_endRemoveCharacterAnim(MenuScene *scene, s32 channel);
void css_startRemoveCharacterAnim(MenuScene *scene, s32 channel);
void css_endSelectCharacterAnim(MenuScene *scene, s32 channel);
void css_startSelectCharacterAnim(MenuScene *scene, s32 channel);
void captainSelect_updateReturnAnim(MenuScene *scene, s32 channel);
void captainSelect_updateLeaveAnim(MenuScene *scene, s32 channel);
void captainSelect_updateChooseCpuAnim(MenuScene *scene);
void captainSelect_updateCancelP1LockedAnim(MenuScene *scene, s32 channel);
void captainSelect_updateCancelAnim(MenuScene *scene, s32 channel);

#endif // !__MENUS_CHARACTER_SELECT_CSS_CHARACTER_AND_CAPTAIN_ANIMS_H_
