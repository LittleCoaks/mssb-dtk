#ifndef __MAIN_SYSTEM_CONTROLLER_H_
#define __MAIN_SYSTEM_CONTROLLER_H_

#include "mssbTypes.h"
#include "Dolphin/pad.h"
#include "main/system/input_types.h"

/* g_PadInput: the pad state readControllers fills each frame, one 0x20-byte
 * PadInput per port (0x80 bytes) from PADRead. bat_sim.c passes hold/trg/rep
 * to menuInput; UpdateControllerInputs reads the stick and trigger bytes. */
typedef struct PadInput {
    /* 0x00 */ E(u16, INPUT_BUTTON) hold;
    /* 0x02 */ E(u16, INPUT_BUTTON) trg;  // newly pressed
    /* 0x04 */ E(u16, INPUT_BUTTON) rep;  // auto-repeat
    /* 0x06 */ E(u16, INPUT_BUTTON) prev;
    /* 0x08 */ s8 err;          // PADStatus.err from the last PADRead
    /* 0x09 */ u8 rumbleState;  // 0: idle, 1: start requested, 2: running
    /* 0x0A */ u8 rumbleTimer;  // frames left while running
    /* 0x0B */ u8 rumbleStop;   // 0: stop hard at once; else the rumble ends with PADControlMotor(rumbleStop & ~PAD_MOTOR_RUMBLE)
    /* 0x0C */ s8 repeatDelay;  // frames until auto-repeat starts; <0 once repeating
    /* 0x0D */ s8 repeatTimer;  // frames until the next auto-repeat
    /* 0x0E */ u8 _0E[0x10 - 0x0E];
    /* 0x10 */ s8 stickX;
    /* 0x11 */ s8 stickY;
    /* 0x12 */ s8 substickX;
    /* 0x13 */ s8 substickY;
    /* 0x14 */ u8 triggerL;
    /* 0x15 */ u8 triggerR;
    /* 0x16 */ u8 analogA;
    /* 0x17 */ u8 analogB;
    /* 0x18 */ u32 stickButtons; // stick directions as button bits, before the shift
    /* 0x1C */ u8 _1C[0x20 - 0x1C];
} PadInput; // size: 0x20

extern PadInput g_PadInput[PAD_MAX_CONTROLLERS];

/* Whole-buffer view of g_PadInput that some units cast a port's address to;
 * only the fields read directly are declared. */
typedef struct {
    /* 0x00 */ E(u16, INPUT_BUTTON) hold;
    /* 0x02 */ E(u16, INPUT_BUTTON) trg;
    /* 0x04 */ E(u16, INPUT_BUTTON) rep;
    /* 0x06 */ E(u16, INPUT_BUTTON) prev;
    /* 0x08 */ u8 _08[0x20 - 0x08];
} PadInputPort; // size: 0x20

typedef union {
    struct {
        /* 0x00 */ u16 _00; // controller 1 held
        /* 0x02 */ u16 _02; // controller 1 newly pressed
        artificial_padding(2, 0x22, u16);
        /* 0x22 */ u16 _22; // controller 2 newly pressed
        artificial_padding(0x22, 0x42, u16);
        /* 0x42 */ u16 _42; // controller 3 newly pressed
        artificial_padding(0x42, 0x62, u16);
        /* 0x62 */ u16 _62; // controller 4 newly pressed
        artificial_padding(0x62, 0x70, u16);
        /* 0x70 */ s8 _70; // controller 4 stickX
        /* 0x71 */ s8 _71; // controller 4 stickY
        /* 0x72 */ s8 _72; // controller 4 substickX
        /* 0x73 */ s8 _73; // controller 4 substickY
        /* 0x74 */ u8 _74; // controller 4 triggerL
        /* 0x75 */ u8 _75; // controller 4 triggerR
    };
    PadInputPort pads[PAD_MAX_CONTROLLERS];
} PadInputBuffer;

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
