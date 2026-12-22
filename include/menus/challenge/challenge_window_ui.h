#ifndef __MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_
#define __MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_

#include "mssbTypes.h"
#include "menus/system/menu_work_buffer.h"

void challengePauseMenu_updateRoot(TextScene *scene, MenuEntry *entry);
void challenge_updateNewStarsNotice(TextScene *scene, MenuEntry *entry);
void menuMessage_updateBubbleBurstMarks(TextScene *scene, MenuEntry *entry);
void menuMessage_updateTextChoiceCursor(TextScene *scene, MenuEntry *entry);
void menuMessage_updateChoiceCursor(TextScene *scene, MenuEntry *entry);
void menuMessage_updatePortrait(TextScene *scene, MenuEntry *entry);
void menuMessage_updatePortraitFrame(TextScene *scene, MenuEntry *entry);
void menuMessage_updateNextPageArrow(TextScene *scene, MenuEntry *entry);
void menuMessage_updateBubble(TextScene *scene, MenuEntry *entry);
void menuMessage_updateWindow(TextScene *scene, MenuEntry *entry);
void menuMessage_updateScreenDim(TextScene *scene, MenuEntry *entry);
void challengeBoard_updateHiddenRecord(TextScene *scene, MenuEntry *entry);
void challengeBoard_updateStaticRecord(TextScene *scene, MenuEntry *entry);
void challengeBoard_hideLayoutRecord(TextScene *scene, MenuEntry *entry);
void fn_2_3745C(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_
