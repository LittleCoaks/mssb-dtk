#ifndef __FILE_0x800A6304_H_
#define __FILE_0x800A6304_H_

#include "types.h"

typedef struct
{
    u32 _00; // 00
    u32 _04; // 04
} lbl_803C6780_inner_struct;

typedef struct
{
    u32 tempValue;  // 000
    u32 count1;     // 004
    u32 count2;     // 008
    lbl_803C6780_inner_struct values1[0x20]; // 00C
    lbl_803C6780_inner_struct values2[0x20]; // 10C
} lbl_803C6780_struct;

extern lbl_803C6780_struct aramStack;

void fn_800A64AC(void);
void initAramStack(void);

#endif
