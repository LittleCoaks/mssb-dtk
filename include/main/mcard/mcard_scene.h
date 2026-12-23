#ifndef __MCARD_MCARD_SCENE_H_
#define __MCARD_MCARD_SCENE_H_

#include "mssbTypes.h"

/* How a memory card task ended. A task writes it to its parent's state, which is 0 until then. */
typedef enum _MCARD_RESULT {
    MCARD_RESULT_OK = 1,       // for checkCardTask: the card has no save file yet
    MCARD_RESULT_FAILED,
    MCARD_RESULT_UNUSED_3,     // handled like FAILED, never returned
    MCARD_RESULT_BAD_DATA,     // wrong checksum or block size
    MCARD_RESULT_IO_ERROR,
    MCARD_RESULT_SAVE_FOUND,
    MCARD_RESULT_RETRY,        // check the card again
    MCARD_RESULT_OTHER_CARD,
    MCARD_RESULT_CARD_REMOVED,
    MCARD_RESULT_NOT_FIXED,    // formatting declined or failed
    MCARD_RESULT_DECLINED,     // the player goes on without saving
    MCARD_RESULT_GAVE_UP,      // the player stopped retrying
    MCARD_RESULT_FORMATTED,
} MCARD_RESULT;

/* What a memory card task is for. */
typedef enum _MCARD_OPERATION {
    MCARD_OPERATION_STARTUP,
    MCARD_OPERATION_SAVE_CHALLENGE,
    MCARD_OPERATION_UNUSED_2,
    MCARD_OPERATION_SAVE_OPTIONS = 4,
    MCARD_OPERATION_DELETE_CHALLENGE,
} MCARD_OPERATION;

/* Which set of messages memoryCardTask shows. */
typedef enum _MCARD_DIALOG {
    MCARD_DIALOG_SAVE,
    MCARD_DIALOG_UNUSED_1,
    MCARD_DIALOG_COPY,     // copy one Challenge slot to another
    MCARD_DIALOG_DELETE,
    MCARD_DIALOG_OPTIONS,  // the options screen
    MCARD_DIALOG_STARTUP,
} MCARD_DIALOG;

void memoryCardTask(void);
void startMemoryCardCheck(void);

u8 getSavedOptionValue(s32 which);
void startMemoryCardTask(u8 slot, u8 port, u8 chan, u8 async, u8 unk19, u8 operation, u8 blockMask, u8 challengeSlot,
                         u8 dialogKind);

#endif // !__MCARD_MCARD_SCENE_H_
