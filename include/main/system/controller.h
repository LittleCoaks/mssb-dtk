#ifndef __MAIN_SYSTEM_CONTROLLER_H_
#define __MAIN_SYSTEM_CONTROLLER_H_

#include "mssbTypes.h"

/* Pad settings shared by readControllers and the rumble/stick setters. */
typedef struct {
    /* 0x0 */ u32 padBits;      // PADRead return value
    /* 0x4 */ u8 repeatDelay;   // frames a button is held before auto-repeat
    /* 0x5 */ u8 repeatRate;    // frames between auto-repeats
    /* 0x6 */ u8 rumbleDisable; // bit n set: no rumble on port n
    /* 0x7 */ s8 stickShift;    // right shift applied to stickButtons; 32 turns them off
    /* 0x8 */ s8 stickMin;      // stick value below which left/down is pressed
    /* 0x9 */ s8 stickMax;      // stick value above which right/up is pressed
} PadSettings;

extern PadSettings g_PadSettings;

#endif // !__MAIN_SYSTEM_CONTROLLER_H_
