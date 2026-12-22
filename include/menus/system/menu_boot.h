#ifndef __MENUS_SYSTEM_MENU_BOOT_H_
#define __MENUS_SYSTEM_MENU_BOOT_H_

#include "mssbTypes.h"

// Run step of the menu REL, kept in menuControlVariables->unk00 (0x800E877C,
// MenuControl.rel). menuRel_init sets INIT and menuRel_mainStep advances it.
// It stays EXIT after the menu REL hands control back, so while game.rel runs
// it reads 5. Project Rio's Gecko codes test this halfword as their scene
// gate: 0 "boot", 4 "menu", 5 "game".
typedef enum _MENU_REL_STEP {
    /* 0 */ MENU_REL_STEP_INIT,          // menuRel_init; mainStep starts the input tasks and menuRel_waitForExit
    /* 1 */ MENU_REL_STEP_STARTED,       // goes straight to START_SCREENS
    /* 2 */ MENU_REL_STEP_UNUSED_2,      // never written
    /* 3 */ MENU_REL_STEP_START_SCREENS, // menuRel_startScreenDispatch picks the first screen
    /* 4 */ MENU_REL_STEP_RUNNING,       // screens run until the node's exit code (+0x10) is set
    /* 5 */ MENU_REL_STEP_EXIT,          // passes the exit code to the loader; menuRel_waitForExit ends
} MENU_REL_STEP;

// View of the menuControlVariables block (larger than menuControlStruct in yd_step.h).
typedef struct Text00110Ctl {
    /* 0x00 */ E(u16, MENU_REL_STEP) unk00;
    /* 0x02 */ u16 currentScreen;
    /* 0x04 */ u16 currentState;
    /* 0x06 */ u16 previousScreen;
    /* 0x08 */ u16 previousState;
    /* 0x0A */ u8 _pad0A[0x0C - 0x0A];
    /* 0x0C */ u16 slots[2];
    /* 0x10 */ u8 flags10;
} Text00110Ctl;

void menuInput_clearLatchedTriggers(void);
void menuInput_latchTriggers(void);
s32 menuInput_getDirection(u8 index, u8 mode, u16 mask);
void fn_2_2D8(void);
void stadiumLoadQueue_pushUnload(void);
void stadiumLoadQueue_pushLoad(void);
void stadiumLoadQueue_update(void);
s32 stadiumLoadQueue_push(u8 *obj, u8 value);
u8 stadiumLoadQueue_pop(u8 *obj);
void menuRel_bootStep(void);
void menuInput_updatePortInputs(void);
void menuRel_init(void);
void menuRel_mainStep(void);
void menuRel_waitForExit(void);
void menuRel_startScreenDispatch(void);
void menuRel_startInputTasks(void);

#endif // !__MENUS_SYSTEM_MENU_BOOT_H_
