#ifndef __MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_
#define __MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_

#include "mssbTypes.h"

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
    /* 0x10 */ s16 unk10;      // index into lbl_2_data_C8F8 / C904
} TextHandleRec;

void fn_2_35EC0(TextScene *scene, TextHandleRec *rec);
void fn_2_36074(TextScene *scene, TextHandleRec *rec);
void menuMessage_updateAccentKind3(TextScene *scene, TextHandleRec *rec);
void menuMessage_updateChoiceText(TextScene *scene, TextHandleRec *rec);
void menuMessage_updateChoiceCursor(TextScene *scene, TextHandleRec *rec);
void menuMessage_updatePortrait(TextScene *scene, TextHandleRec *rec);
void menuMessage_updatePortraitFrame(TextScene *scene, TextHandleRec *rec);
void menuMessage_updateNextPageArrow(TextScene *scene, TextHandleRec *rec);
void menuMessage_updateAccent(TextScene *scene, TextHandleRec *rec);
void menuMessage_updateWindow(TextScene *scene, TextHandleRec *rec);
void fn_2_370F8(TextScene *scene, TextHandleRec *rec);
void fn_2_372AC(TextScene *scene, TextHandleRec *rec);
void fn_2_3735C(TextScene *scene, TextHandleRec *rec);
void fn_2_37430(TextScene *scene, TextHandleRec *rec);
void fn_2_3745C(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_WINDOW_UI_H_
