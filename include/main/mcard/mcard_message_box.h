#ifndef __MCARD_MCARD_MESSAGE_BOX_H_
#define __MCARD_MCARD_MESSAGE_BOX_H_

#include "mssbTypes.h"

/* How a message box was answered. */
typedef enum _MCARD_ANSWER {
    MCARD_ANSWER_NONE,      // still open, or closed by closeRequested
    MCARD_ANSWER_A_BUTTON,  // the box without choices
    MCARD_ANSWER_YES,       // also the answer of an OK box
    MCARD_ANSWER_UNUSED_3,  // handled like NO, never stored
    MCARD_ANSWER_NO,
} MCARD_ANSWER;

/* The object a message box is opened for (cardCheck, or a menu's own copy);
 * only the fields this unit touches are named. */
typedef struct MessageBoxOwner {
    /* 0x00 */ u8 _00[3];
    /* 0x03 */ u8 port;         // controller port that answers the box
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 _05[4];
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u8 _0A[0x3E - 0x0A];
    /* 0x3E */ u8 boxState;        // 1 while a box is open; fn_8004A328 sets 2 when it is 0
    /* 0x3F */ u8 msgId;        // index into mcardMessageBoxEntries
    /* 0x40 */ u8 cardSlot;
    /* 0x41 */ u8 callerCursor;
    /* 0x42 */ u8 _42[2];
    /* 0x44 */ u8 boxDone;
    /* 0x45 */ E(u8, MCARD_ANSWER) result;
    /* 0x46 */ u8 closeRequested;
    /* 0x47 */ u8 cardDeclined;
    /* 0x48 */ u8 closeWaitingMessage;
    /* 0x49 */ u8 waitingMessageShown;        // a style-10 message is on screen
    /* 0x4A */ u16 waitingMessageTextId;       // its text id
    /* 0x4C */ u8 style;        // copy of the open entry for the box task
    /* 0x4D */ u8 textBank;
    /* 0x4E */ u8 initialCursor;
    /* 0x4F */ u8 altChoiceElement;
    /* 0x50 */ u16 textId;
    /* 0x52 */ u8 menuContext;
    /* 0x53 */ u8 _53;
    /* 0x54 */ u32 badBlocks;   // bit 0 for options, bits 1 to 3 for Challenge slots
    /* 0x58 */ u8 _58[4];
} MessageBoxOwner; // size 0x5C

extern MessageBoxOwner cardCheck;

BOOL fn_8004A328(MessageBoxOwner* owner);
BOOL mcardShowMessage(MessageBoxOwner* owner, u8 cardSlot, u8 msgId, u8 cursor, u8 textBank);

#endif // !__MCARD_MCARD_MESSAGE_BOX_H_
