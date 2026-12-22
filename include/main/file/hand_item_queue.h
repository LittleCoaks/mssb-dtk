#ifndef __HAND_ITEM_QUEUE_H_
#define __HAND_ITEM_QUEUE_H_

#include "mssbTypes.h"

typedef void (*HandItemCallback)(void* src, void* dest, u32 key);

typedef struct HandItemLoad {
    /* 0x00 */ void* src;
    /* 0x04 */ void* dest;
    /* 0x08 */ s32 kind;
    /* 0x0C */ u32 param;
    /* 0x10 */ HandItemCallback callback;
    /* 0x14 */ u32 key;
} HandItemLoad;

typedef struct HandItemQueue {
    /* 0x000 */ HandItemLoad current;
    /* 0x018 */ HandItemLoad ring[18];
    /* 0x1C8 */ s8 head;
    /* 0x1C9 */ s8 tail;
    /* 0x1CA */ s8 busy;
    /* 0x1CB */ u8 _1CB;
    /* 0x1CC */ void* spare;
    /* 0x1D0 */ void* active;
    /* 0x1D4 */ u8* base;
    /* 0x1D8 */ u32* tables[4];
    /* 0x1E8 */ u8 loadPending;
    /* 0x1E9 */ u8 aramCachePending;
    /* 0x1EA */ u8 aramCachedTables;
    /* 0x1EB */ u8 _1EB[0x55C - 0x1EB];
    /* 0x55C */ u32 unk55C;
    /* 0x560 */ u8 _560[0x578 - 0x560];
} HandItemQueue;

extern HandItemQueue g_FileLoader;
BOOL queueFileLoad(void* src, void* dest, s32 kind, u32 param, HandItemCallback callback, u32 key);
BOOL updateFileLoadQueue(void);
void resetFileLoadQueue(void);

#endif // !__HAND_ITEM_QUEUE_H_
