#ifndef __MENUS_DICTIONARY_DICTIONARY_H_
#define __MENUS_DICTIONARY_DICTIONARY_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"
#include "menus/system/menu_work_buffer.h"
#include "main/ui/ui_records.h"

typedef struct MenuTableTask {
    /* 0x00 */ u8 _00[0x0C];
    /* 0x0C */ struct DrawingSceneStruct *parent;
    /* 0x10 */ s16 childState;
    /* 0x12 */ u8 _12[2];
    /* 0x14 */ u16 firstHandle;
    /* 0x16 */ s16 _16; // UI tasks: the number of handles
    /* 0x18 */ s16 _18;
    /* 0x1A */ u8 _1A[2];
    /* 0x1C */ u16 state;
    /* 0x1E */ u16 _1E;
    /* 0x20 */ u8 _20[8];
    /* 0x28 */ s8 phase;
} MenuTableTask;

void dictionary_debugMenuTask(void);
void dictionary_updateUITask(void);
s16 smallMenuTable_getRequestedState(MenuEntry *entry);
s16 largeMenuTable_getRequestedState(MenuEntry *entry);
void smallMenuTable_hideEntries(void *arg);
void largeMenuTable_hideEntries(void *arg);
void smallMenuTable_updateEntries(void *arg);
void largeMenuTable_updateEntries(void *arg);
void smallMenuTable_clearFlags(void);
void largeMenuTable_clearFlags(void);
void smallMenuTable_addEntries(void *src, s32 count);
void largeMenuTable_addEntries(void *src, s32 count);
void menuTables_reset(void);
void fn_2_54844(void);
void fn_2_54848(void);
void fn_2_54874(void);
void dictionary_openUI(void);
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

// The UI record an entry controls. The file has to include ui_records.h.
#define ENTRY_RECORD(scene, entry) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (entry)->handle].object)

// Puts the entry in the state its group was asked for this frame, if any.
static inline void takeRequestedState(MenuEntry *entry) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
}

#endif // !__MENUS_DICTIONARY_DICTIONARY_H_
