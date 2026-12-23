#ifndef __MENUS_RECORDS_TEXT_579B4_H_
#define __MENUS_RECORDS_TEXT_579B4_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"
#include "menus/system/menu_work_buffer.h"
#include "main/ui/ui_records.h"
#include "game/match_setup/match_loading.h"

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

extern MatchFileDescriptor menuBarsFileDescriptorRecordsScreen;
extern MatchFileDescriptor recordsScreenTextFileDescriptor;
extern s16 recordsMinigameTabToRowFrame[8];
extern s16 recordsMinigameTabToIconFrame[8];
extern UIRecordDescriptor recordsUIRecords[738];
extern MenuEntryDef recordsLayout[736];
extern s16 recordsGridToRecordsCharacter[36];
extern s16 growthGridToRecordsCharacter[36];

#endif // !__MENUS_RECORDS_TEXT_579B4_H_
