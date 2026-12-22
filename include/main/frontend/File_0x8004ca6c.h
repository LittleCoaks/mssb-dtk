#ifndef __FRONTEND_FILE_0X8004CA6C_H_
#define __FRONTEND_FILE_0X8004CA6C_H_

#include "mssbTypes.h"

/* What messageBox_handleInput returns. The first choice (cursor 0) is "yes" or "OK". */
typedef enum _MESSAGE_BOX_INPUT {
    MESSAGE_BOX_INPUT_NONE,
    MESSAGE_BOX_INPUT_PICK_FIRST,  // just picked: the caller calls messageBox_close
    MESSAGE_BOX_INPUT_PICK_SECOND,
    MESSAGE_BOX_INPUT_CLOSED_FIRST, // the box has closed with this choice
    MESSAGE_BOX_INPUT_CLOSED_SECOND,
} MESSAGE_BOX_INPUT;

int messageBox_handleInput(u16 input);

#endif // !__FRONTEND_FILE_0X8004CA6C_H_
