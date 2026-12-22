#ifndef __MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_
#define __MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_

#include "mssbTypes.h"
#include "menus/system/menu_work_buffer.h"

// Scene node used by the handle state machines: records are
// graphicsRelatedArray[firstHandle + entry->handle].object.
typedef struct TextScene {
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ u16 firstHandle;
} TextScene;

// MenuEntry as text_33E70.c sees it.
typedef struct TextHandleRec {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ s16 state;
    /* 0x06 */ u8 unk6[4];
    /* 0x0A */ s16 unkA;       // index into a per-slot s16 table in the work area
    /* 0x0C */ u8 unkC[2];
    /* 0x0E */ s16 handle;     // added to scene->firstHandle
    /* 0x10 */ s16 unk10;      // index into messageAccentOpenFrames / C904
} TextHandleRec;

// MenuEntry.state values the update callbacks share. largeMenuTable_getRequestedState returns the states that the
// menu table's flag rows ask for.
typedef enum MenuEntryState {
    MENU_ENTRY_INIT = 0,
    MENU_ENTRY_SHOW = 2,
    MENU_ENTRY_SHOWING = 3,
    MENU_ENTRY_HIDE = 5,
    MENU_ENTRY_HIDING = 6,
    MENU_ENTRY_HIDDEN = 7,
    MENU_ENTRY_SHOWN = 0x25,
    MENU_ENTRY_IDLE = 0x26
} MenuEntryState;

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
