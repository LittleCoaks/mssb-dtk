#ifndef __MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_
#define __MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_

#include "mssbTypes.h"
#include "menus/system/menu_work_buffer.h"

// Scene node used by the handle state machines: records are
// graphicsRelatedArray[firstHandle + rec->handle].object.
typedef struct TextScene {
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ u16 firstHandle;
} TextScene;

// Per-record state machine block passed as the second argument.
typedef struct TextHandleRec {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ s16 state;
    /* 0x06 */ u8 unk6[4];
    /* 0x0A */ s16 unkA;       // index into a per-slot s16 table in the work area
    /* 0x0C */ u8 unkC[2];
    /* 0x0E */ s16 handle;     // added to scene->firstHandle
    /* 0x10 */ s16 unk10;      // index into messageAccentOpenFrames / C904
} TextHandleRec;

// MenuEntry.state values the update callbacks share. fn_2_53BC8 returns the states that the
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

void fn_2_35EC0(TextScene *scene, TextHandleRec *rec);
void fn_2_36074(TextScene *scene, TextHandleRec *rec);
void fn_2_36204(TextScene *scene, TextHandleRec *rec);
void fn_2_363C8(TextScene *scene, TextHandleRec *rec);
void fn_2_36590(TextScene *scene, TextHandleRec *rec);
void fn_2_36750(TextScene *scene, TextHandleRec *rec);
void fn_2_3697C(TextScene *scene, TextHandleRec *rec);
void fn_2_36B30(TextScene *scene, TextHandleRec *rec);
void fn_2_36D04(TextScene *scene, TextHandleRec *rec);
void fn_2_36F44(TextScene *scene, TextHandleRec *rec);
void fn_2_370F8(TextScene *scene, TextHandleRec *rec);
void fn_2_372AC(TextScene *scene, TextHandleRec *rec);
void fn_2_3735C(TextScene *scene, TextHandleRec *rec);
void fn_2_37430(TextScene *scene, TextHandleRec *rec);
void fn_2_3745C(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_
