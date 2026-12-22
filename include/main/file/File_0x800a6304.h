#ifndef __FILE_0x800A6304_H_
#define __FILE_0x800A6304_H_

#include "types.h"

typedef struct
{
    u32 addr; // 00
    u32 size; // 04
} AramBlock;

// size 0x20C
typedef struct
{
    u32 freeBytes;  // 000
    u32 lowCount;     // 004
    u32 highCount;     // 008
    AramBlock low[0x20]; // 00C
    AramBlock high[0x20]; // 10C
} AramStack;

extern AramStack aramStack;

void initAramStack(void);
u32 allocAramHigh(u32 size);
void freeAramHigh(void);
u32 allocAramLow(u32 size);
void freeAramLow(void);

#endif
