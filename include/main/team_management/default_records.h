#ifndef __DEFAULT_RECORDS_H_
#define __DEFAULT_RECORDS_H_

#include "types.h"

/* Default record entry as stored in .data: every field a full word. */
typedef struct {
    s32 score;
    s32 count;
    s32 charID;
} DefaultResultEntry;

extern DefaultResultEntry defaultMinigameScores[6][5];
extern DefaultResultEntry defaultToyFieldScores[5];
extern DefaultResultEntry defaultGrandPrixScores[5];

#endif // !__DEFAULT_RECORDS_H_
