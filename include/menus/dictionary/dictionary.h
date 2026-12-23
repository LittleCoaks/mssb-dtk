#ifndef __MENUS_DICTIONARY_DICTIONARY_H_
#define __MENUS_DICTIONARY_DICTIONARY_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"
#include "menus/system/menu_work_buffer.h"
#include "main/ui/ui_records.h"

extern UIRecordDescriptor dictionaryUIRecords[49];
extern MenuEntryDef dictionaryRowLayout[43];

void dictionary_loadTask(void);
void dictionary_drawModels(void);
void fn_2_54BAC(void);
void dictionaryScreen(void);
s32 dictionary_getSelectedCategory(void);
void dictionary_close(void);
void dictionary_updatePageNumber(TextScene *scene, MenuEntry *entry);
void dictionary_updatePageTotal(TextScene *scene, MenuEntry *entry);
void dictionary_updatePageDigitsRoot(TextScene *scene, MenuEntry *entry);
void dictionary_updatePageCounterWindow(TextScene *scene, MenuEntry *entry);
void dictionary_updatePageCounterRoot(TextScene *scene, MenuEntry *entry);
void dictionary_updateDescription(TextScene *scene, MenuEntry *entry);
void dictionary_updateListRow(TextScene *scene, MenuEntry *entry);
void dictionary_updateEntryTitle(TextScene *scene, MenuEntry *entry);
void dictionary_updateIntroTitle(TextScene *scene, MenuEntry *entry);
void dictionary_updateIntroText(TextScene *scene, MenuEntry *entry);
void dictionary_updateCategoryCursor(TextScene *scene, MenuEntry *entry);
void dictionary_updateCategoryTab(TextScene *scene, MenuEntry *entry);
void dictionary_updateListCursor(TextScene *scene, MenuEntry *entry);
void dictionary_updateScrollArrows2(TextScene *scene, MenuEntry *entry);
void dictionary_updateScrollArrows(TextScene *scene, MenuEntry *entry);
void dictionary_updateNextPageButton(TextScene *scene, MenuEntry *entry);
void dictionary_updateListRowPanel(TextScene *scene, MenuEntry *entry);
void dictionary_updateBook(TextScene *scene, MenuEntry *entry);
void dictionary_updateTitleBar(TextScene *scene, MenuEntry *entry);
void dictionary_updateBottomPanel(TextScene *scene, MenuEntry *entry);
void dictionary_updateWindow(TextScene *scene, MenuEntry *entry);
void dictionary_updateStaticRecord(TextScene *scene, MenuEntry *entry);
void dictionary_hideLayoutRecord(TextScene *scene, MenuEntry *entry);

#endif // !__MENUS_DICTIONARY_DICTIONARY_H_
