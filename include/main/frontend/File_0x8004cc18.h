#ifndef __FRONTEND_FILE_0X8004CC18_H_
#define __FRONTEND_FILE_0X8004CC18_H_

#include "mssbTypes.h"

// messageBox.state
typedef enum _MESSAGE_BOX_STATE {
    MESSAGE_BOX_STATE_SETUP = 0,        // messageBox_open: the text is not created yet
    MESSAGE_BOX_STATE_OPENING = 1,      // text is created; waits for the box to come in
    MESSAGE_BOX_STATE_WAIT_INPUT = 2,   // the box accepts input
    MESSAGE_BOX_STATE_CLOSING = 3,      // messageBox_close: the box goes out
    MESSAGE_BOX_STATE_CLOSED = 4,       // messageBox_forceClosed, or the box finished closing
} MESSAGE_BOX_STATE;

// messageBox (0xB4 bytes of .bss); only the fields these setters touch.
typedef struct MessageBoxState {
    /* 0x00 */ u8 isOpen;        // messageBox_open does nothing while nonzero
    /* 0x01 */ u8 layout;
    /* 0x02 */ u8 cursor;
    /* 0x03 */ E(u8, MESSAGE_BOX_STATE) state;        // 0 on setup, 3 via messageBox_close (unless already 4), 4 via messageBox_forceClosed
    /* 0x04 */ u8 hasBackground;
    /* 0x05 */ u8 _05;
    /* 0x06 */ s16 values[4];
    /* 0x0E */ s16 substrings[4];
    /* 0x16 */ u16 textChannel;
    /* 0x18 */ u16 textIndex;
    /* 0x1A */ s8 textBank;
    /* 0x1B */ u8 hasValues;
    /* 0x1C */ u8 hasSubstrings;
    /* 0x1D */ u8 waitingStyle;
    /* 0x1E */ u8 altChoiceElement;
    /* 0x1F */ u8 _1F;
} MessageBoxState; // size 0x20; the linker's common inflation gives it 0xB4

void messageBox_forceClosed(void);
void messageBox_close(void);
void messageBox_open(u8 layout, u8 hasBackground, u8 cursor, int textBank, u16 textIndex);
void messageBox_init(void);
void messageBox_setText(s32 bankIndex, s32 stringIndex);
void messageBox_setAutoConfirm(s32 frames);
void messageBox_resetAutoConfirm(void);

#endif // !__FRONTEND_FILE_0X8004CC18_H_
