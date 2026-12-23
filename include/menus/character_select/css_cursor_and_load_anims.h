#ifndef __MENUS_CHARACTER_SELECT_CSS_CURSOR_AND_LOAD_ANIMS_H_
#define __MENUS_CHARACTER_SELECT_CSS_CURSOR_AND_LOAD_ANIMS_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

void css_updateLoadAnim(MenuScene *scene, s32 channel);
void css_endCursorMoveAnim(MenuScene *scene, s32 channel);
void css_startCursorMoveAnim(MenuScene *scene, s32 channel);
void css_endUnreadyAnim(MenuScene *scene, s32 channel);

#endif // !__MENUS_CHARACTER_SELECT_CSS_CURSOR_AND_LOAD_ANIMS_H_
