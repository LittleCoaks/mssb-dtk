#ifndef __SYSTEM_MEMORY_STACK_H_
#define __SYSTEM_MEMORY_STACK_H_

#include "mssbTypes.h"

// Two-ended bump allocator: blocks are carved upward from `lo` and downward
// from `hi`. Each block is preceded by an 8-byte header holding the previous
// end pointer and the block's total size (header included).
typedef struct MemoryStack {
    /* 0x0 */ s32 freeSize;
    /* 0x4 */ u8* lo;
    /* 0x8 */ u8* hi;
} MemoryStack;

typedef struct MemoryStackHeader {
    /* 0x0 */ u8* prevEnd;
    /* 0x4 */ s32 size;
} MemoryStackHeader;

extern MemoryStack g_MemoryStack;

void freeAlignedMemoryBlock(void* block);
void* allocateAlignedMemoryBlock(int alignment, int size);
void resizeMemoryBlock(void* block, int size);
void freeMemoryBlock(void* block);
void* _OSAllocFromHeap(s32 alignment, s32 size);
void setMemoryStackHi(void* hi);
void setMemoryStackLo(void* lo);
void setMemoryStackRange(int lo, int hi);

#endif // !__SYSTEM_MEMORY_STACK_H_
