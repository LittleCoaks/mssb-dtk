#ifndef __MENUS_DICTIONARY_DICTIONARY_H_
#define __MENUS_DICTIONARY_DICTIONARY_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"
#include "main/ui/File_0x80034e20.h"

typedef void (*DictionaryUpdate)(TextScene *scene, TextHandleRec *rec);

typedef struct {
    /* 0x0 */ DictionaryUpdate func;
    /* 0x4 */ s16 slot;
    /* 0x6 */ s16 row;
    /* 0x8 */ s16 group;
    /* 0xA */ s16 handle;
    /* 0xC */ s16 index;
    /* 0xE */ s16 _0E;
} MenuRowDef;

extern UIRecordDescriptor dictionaryUIRecords[49];
extern MenuRowDef dictionaryRowLayout[43];

void dictionary_loadTask(void);
void dictionary_drawModels(void);
void fn_2_54BAC(void);
void dictionaryScreen(void);
s32 dictionary_getSelectedCategory(void);
void dictionary_close(void);
void dictionary_updatePageNumber(TextScene *scene, TextHandleRec *rec);
void dictionary_updatePageTotal(TextScene *scene, TextHandleRec *rec);
void dictionary_updatePageCounter(TextScene *scene, TextHandleRec *rec);
void dictionary_updatePagePromptIcon(TextScene *scene, TextHandleRec *rec);
void dictionary_updatePagePrompt(TextScene *scene, TextHandleRec *rec);
void dictionary_updateDescription(TextScene *scene, TextHandleRec *rec);
void dictionary_updateListRow(TextScene *scene, TextHandleRec *rec);
void dictionary_updateEntryTitle(TextScene *scene, TextHandleRec *rec);
void fn_2_56C34(TextScene *scene, TextHandleRec *rec);
void fn_2_56E8C(TextScene *scene, TextHandleRec *rec);
void dictionary_updateCategoryCursor(TextScene *scene, TextHandleRec *rec);
void dictionary_updateCategoryTab(TextScene *scene, TextHandleRec *rec);
void dictionary_updateListCursor(TextScene *scene, TextHandleRec *rec);
void fn_2_57724(TextScene *scene, TextHandleRec *rec);
void fn_2_5786C(TextScene *scene, TextHandleRec *rec);

#endif // !__MENUS_DICTIONARY_DICTIONARY_H_
