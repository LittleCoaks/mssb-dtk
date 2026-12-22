#ifndef __MENUS_RECORDS_TEXT_579B4_H_
#define __MENUS_RECORDS_TEXT_579B4_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"
#include "menus/system/menu_work_buffer.h"

void dictionary_updateMultiPageMark(TextScene *scene, MenuEntry *entry);
void dictionary_updateListRowPanel(TextScene *scene, MenuEntry *entry);
void fn_2_57F50(TextScene *scene, MenuEntry *entry);
void fn_2_58098(TextScene *scene, MenuEntry *entry);
void fn_2_581E0(TextScene *scene, MenuEntry *entry);
void fn_2_58328(TextScene *scene, MenuEntry *entry);
void dictionary_updateStaticRecord(TextScene *scene, MenuEntry *entry);
void dictionary_hideLayoutRecord(TextScene *scene, MenuEntry *entry);
void records_loadSelectedGrandPrixRecord(void);
void records_debugMenuTask(void);

#endif // !__MENUS_RECORDS_TEXT_579B4_H_
