#ifndef __MENUS_DICTIONARY_DICTIONARY_H_
#define __MENUS_DICTIONARY_DICTIONARY_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"
#include "menus/system/menu_work_buffer.h"
#include "main/ui/File_0x80034e20.h"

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
void dictionary_updatePageCounter(TextScene *scene, MenuEntry *entry);
void dictionary_updatePagePromptIcon(TextScene *scene, MenuEntry *entry);
void dictionary_updatePagePrompt(TextScene *scene, MenuEntry *entry);
void dictionary_updateDescription(TextScene *scene, MenuEntry *entry);
void dictionary_updateListRow(TextScene *scene, MenuEntry *entry);
void dictionary_updateEntryTitle(TextScene *scene, MenuEntry *entry);
void fn_2_56C34(TextScene *scene, MenuEntry *entry);
void fn_2_56E8C(TextScene *scene, MenuEntry *entry);
void dictionary_updateCategoryCursor(TextScene *scene, MenuEntry *entry);
void dictionary_updateCategoryTab(TextScene *scene, MenuEntry *entry);
void dictionary_updateListCursor(TextScene *scene, MenuEntry *entry);
void fn_2_57724(TextScene *scene, MenuEntry *entry);
void fn_2_5786C(TextScene *scene, MenuEntry *entry);

#endif // !__MENUS_DICTIONARY_DICTIONARY_H_
