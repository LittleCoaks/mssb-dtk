#ifndef __MENUS_SYSTEM_MENU_BOOT_H_
#define __MENUS_SYSTEM_MENU_BOOT_H_

#include "mssbTypes.h"
#include "static/menu_control.h"

// Run step of the menu REL, kept in menuControlVariables->rel (0x800E877C,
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

typedef MenuControl Text00110Ctl;

enum {
    STADIUM_REQUEST_NONE = 0,
    STADIUM_REQUEST_LOAD = 1,
    STADIUM_REQUEST_UNLOAD = 2,
    STADIUM_REQUEST_COUNT = 32
};

// The scene task that loads and unloads the stadium file, one request at a time.
typedef struct StadiumLoadQueueTask {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u8 current; // STADIUM_REQUEST being worked on
    /* 0x15 */ u8 writeIndex;
    /* 0x16 */ u8 readIndex;
    /* 0x17 */ u8 requests[STADIUM_REQUEST_COUNT]; // ring buffer
} StadiumLoadQueueTask;

// Which buttons menuInput_getDirection looks at, and what it returns (-1 for none).
enum {
    MENU_INPUT_HOLD = 0,
    MENU_INPUT_LATCHED = 1,
    MENU_INPUT_REPEAT = 2
};

enum {
    MENU_DIRECTION_NONE = -1,
    MENU_DIRECTION_UP = 0,
    MENU_DIRECTION_DOWN = 1,
    MENU_DIRECTION_LEFT = 2,
    MENU_DIRECTION_RIGHT = 3,
    MENU_DIRECTION_A = 4,
    MENU_DIRECTION_B = 5,
    MENU_DIRECTION_L = 6,
    MENU_DIRECTION_R = 7
};

void menuInput_clearLatchedTriggers(void);
void menuInput_latchTriggers(void);
s32 menuInput_getDirection(u8 port, u8 mode, u16 mask);
void fn_2_2D8(void);
void stadiumLoadQueue_pushUnload(void);
void stadiumLoadQueue_pushLoad(void);
void stadiumLoadQueue_update(void);
s32 stadiumLoadQueue_push(StadiumLoadQueueTask *queue, u8 request);
u8 stadiumLoadQueue_pop(StadiumLoadQueueTask *queue);
void menuRel_bootStep(void);
void menuInput_updatePortInputs(void);
void menuRel_init(void);
void menuRel_mainStep(void);
void menuRel_waitForExit(void);
void menuRel_startScreenDispatch(void);
void menuRel_startInputTasks(void);

#endif // !__MENUS_SYSTEM_MENU_BOOT_H_
