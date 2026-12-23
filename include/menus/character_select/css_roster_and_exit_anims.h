#ifndef __MENUS_CHARACTER_SELECT_CSS_ROSTER_AND_EXIT_ANIMS_H_
#define __MENUS_CHARACTER_SELECT_CSS_ROSTER_AND_EXIT_ANIMS_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

void css_updateLineupEditEnterAnim(MenuScene *scene, s32 channel);
void css_updateClearRosterAnim(MenuScene *scene, s32 channel);
void css_updateDoneRandomSwitchAnim(MenuScene *scene, s32 channel);
void css_endCursorToDoneAnim(MenuScene *scene, s32 channel);
void css_startCursorToDoneAnim(MenuScene *scene, s32 channel);
void css_endRandomFillAnim(MenuScene *scene, s32 channel);
void css_startRandomFillAnim(MenuScene *scene, s32 channel);
void css_endCursorBackFromDoneAnim(MenuScene *scene, s32 channel);
void css_startCursorBackFromDoneAnim(MenuScene *scene, s32 channel);
void css_endRosterCompleteAnim(MenuScene *scene, s32 channel);
void css_startRosterCompleteAnim(MenuScene *scene, s32 channel);
void css_endLeaveAnim(MenuScene *scene, int channel);
void css_startLeaveAnim(MenuScene *scene, s32 channel);
void css_endExitAnim(MenuScene *scene, int channel);
void css_startExitAnim(MenuScene *scene, s32 channel);
void css_endLoadFromCaptainSelectAnim(MenuScene *scene, int channel);
void css_startLoadFromCaptainSelectAnim(MenuScene *scene, s32 channel);

#endif // !__MENUS_CHARACTER_SELECT_CSS_ROSTER_AND_EXIT_ANIMS_H_
