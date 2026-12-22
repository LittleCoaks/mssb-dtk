#ifndef __MENUS_SYSTEM_YD_STEP_H_
#define __MENUS_SYSTEM_YD_STEP_H_

#include "mssbTypes.h"
#include "main/system/scene_task_list.h"

typedef struct menuControlStruct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 currentScreen;
    /* 0x04 */ u16 currentState;
    /* 0x06 */ u16 previousScreen;
    /* 0x08 */ u16 previousState;
} menuControlStruct; // size 0xA

int loadMenuAudioGroup(void);
void endStepWithState(s16 state);
void endStep(void);
void emptyStep(void);
void changeScreenVariables(u16 screen);

/* stadium-select cursor -> STADIUM_ID (menus .data 0x130C) */
void currentScreenFunctionChooser(void);
void removedStep(void);

#endif // !__MENUS_SYSTEM_YD_STEP_H_
