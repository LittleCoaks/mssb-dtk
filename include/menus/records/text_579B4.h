#ifndef __MENUS_RECORDS_TEXT_579B4_H_
#define __MENUS_RECORDS_TEXT_579B4_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"
#include "menus/system/menu_work_buffer.h"

void dictionary_updateNextPageButton(TextScene *scene, MenuEntry *entry);
void dictionary_updateListRowPanel(TextScene *scene, MenuEntry *entry);
void dictionary_updateBook(TextScene *scene, MenuEntry *entry);
void dictionary_updateTitleBar(TextScene *scene, MenuEntry *entry);
void dictionary_updateBottomPanel(TextScene *scene, MenuEntry *entry);
void dictionary_updateWindow(TextScene *scene, MenuEntry *entry);
void dictionary_updateStaticRecord(TextScene *scene, MenuEntry *entry);
void dictionary_hideLayoutRecord(TextScene *scene, MenuEntry *entry);
void records_loadSelectedGrandPrixRecord(void);
void records_debugMenuTask(void);

#endif // !__MENUS_RECORDS_TEXT_579B4_H_
