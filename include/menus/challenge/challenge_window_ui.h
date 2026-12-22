#ifndef __MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_
#define __MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_

#include "mssbTypes.h"
#include "menus/system/menu_work_buffer.h"

void challenge_updatePausePanel(TextScene *scene, MenuEntry *entry);
void challenge_updateNewStarsNotice(TextScene *scene, MenuEntry *entry);
void menuMessage_updateAccentKind3(TextScene *scene, MenuEntry *entry);
void menuMessage_updateChoiceText(TextScene *scene, MenuEntry *entry);
void menuMessage_updateChoiceCursor(TextScene *scene, MenuEntry *entry);
void menuMessage_updatePortrait(TextScene *scene, MenuEntry *entry);
void menuMessage_updatePortraitFrame(TextScene *scene, MenuEntry *entry);
void menuMessage_updateNextPageArrow(TextScene *scene, MenuEntry *entry);
void menuMessage_updateAccent(TextScene *scene, MenuEntry *entry);
void menuMessage_updateWindow(TextScene *scene, MenuEntry *entry);
void fn_2_370F8(TextScene *scene, MenuEntry *entry);
void fn_2_372AC(TextScene *scene, MenuEntry *entry);
void fn_2_3735C(TextScene *scene, MenuEntry *entry);
void fn_2_37430(TextScene *scene, MenuEntry *entry);
void fn_2_3745C(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_
