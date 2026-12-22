#ifndef __MENU_CONTROL_H_
#define __MENU_CONTROL_H_

#include "types.h"

// The separate object right after inningSetting (.data:0x800E877C). The menus
// REL addresses it as its own symbol (base +0, fields +0x30/+0x32) and keeps
// a pointer to it in menuControlPtr.
typedef struct _MenuControl {
    /*0x00*/ u16 rel;           // MENU_REL_STEP (menus/menu_boot.h); Rio reads 0 boot, 4 menu, 5 match
    /*0x02*/ u16 currentScreen; // MENU_SCREEN
    /*0x04*/ u16 currentState;  // step of the current screen
    /*0x06*/ u16 previousScreen;
    /*0x08*/ u16 previousState;
    /*0x0A*/ u8 _0A[0x0C - 0x0A];
    /*0x0C*/ u16 latchedTriggers[2]; // buttons pressed since the port was last read
    /*0x10*/ u8 latchedPortsRead;    // bit per port; its latch is cleared at the end of the frame
    /*0x11*/ u8 _11[0x30 - 0x11];
    /*0x30*/ s16 sceneMode;
    /*0x32*/ s16 sceneState;
    /*0x34*/ u8 _34; // set while Challenge runs; no reader found
    /*0x35*/ u8 _35[0x38 - 0x35];
} MenuControl; // size: 0x38

extern MenuControl g_MenuControl;
extern MenuControl* menuControlVariables; // points to g_MenuControl

#endif // __MENU_CONTROL_H_
