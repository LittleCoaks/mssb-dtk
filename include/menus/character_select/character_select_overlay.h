#ifndef __MENUS_CHARACTER_SELECT_CHARACTER_SELECT_OVERLAY_H_
#define __MENUS_CHARACTER_SELECT_CHARACTER_SELECT_OVERLAY_H_

#include "mssbTypes.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034e20.h"

// One of the eight character-select slots, stored back to back at
// challengeState + 0x1610 (stride 0xD8).
typedef struct CssSlot {
    /* 0x00 */ u8 _00[0x80];
    /* 0x80 */ s32 index;
    /* 0x84 */ u8 _84[0x94 - 0x84];
    /* 0x94 */ s16 mode;        // dispatch index into mapActorWalkSlowSteps
    /* 0x96 */ u8 _96[0xB4 - 0x96];
    /* 0xB4 */ s16 _B4;
    /* 0xB6 */ u8 _B6[0xC0 - 0xB6];
    /* 0xC0 */ u8 enabled;
    /* 0xC1 */ u8 _C1[0xC3 - 0xC1];
    /* 0xC3 */ u8 state;        // dispatch index into mapActorStateFns
    /* 0xC4 */ u8 _C4[0xD4 - 0xC4];
    /* 0xD4 */ void (*handler)(struct CssSlot *slot);
} CssSlot; // size 0xD8

void challengeMapActor_runModeHandler(CssSlot *slot);
void challengeMapActor_disable(CssSlot *slot);
void challengeMapActor_update(CssSlot *slot);
void challengeMapActor_updateAllTask(void);
void fn_2_72038(int index, s16 value);
void challengeMapActor_setState(int index, u8 state);
void css_updateOverlay(void);
void css_initOverlay(void);
void css_startOverlayTask(void);
void css_startMenuHeader(void);

#endif // !__MENUS_CHARACTER_SELECT_CHARACTER_SELECT_OVERLAY_H_
