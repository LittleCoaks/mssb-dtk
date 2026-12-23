#ifndef __MENUS_SYSTEM_MENU_TABLES_H_
#define __MENUS_SYSTEM_MENU_TABLES_H_

#include "mssbTypes.h"
#include "menus/system/menu_work_buffer.h"
#include "menus/challenge/challenge_save_select.h"
#include "main/mcard/mcard_message_box.h"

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

void challengeSaveSelectScreen(void);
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

// The UI record an entry controls. The file has to include ui_records.h.
#define ENTRY_RECORD(scene, entry) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (entry)->handle].object)

// Puts the entry in the state its group was asked for this frame, if any.
static inline void takeRequestedState(MenuEntry *entry) {
    s16 state = largeMenuTable_getRequestedState(entry);

    if (state != ENTRY_STATE_NONE) {
        entry->state = state;
    }
}

extern SaveSelectWork saveSelectWork;
extern MessageBoxOwner saveSelectMessageBox;

#endif // !__MENUS_SYSTEM_MENU_TABLES_H_
