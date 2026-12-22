#ifndef __MCARD_MCARD_H_
#define __MCARD_MCARD_H_

#include "mssbTypes.h"

/* Per-channel card information. */
typedef struct McardChannel {
    /* 0x00 */ u64 serialNo;
    /* 0x08 */ s32 probeResult;
    /* 0x0C */ s32 memSize;
    /* 0x10 */ s32 sectorSize;
    /* 0x14 */ s32 freeBlocks;
    /* 0x18 */ s32 freeBytes;
    /* 0x1C */ s32 freeFiles;
    /* 0x20 */ s32 userBlocks;
    /* 0x24 */ u8 _24[4];
} McardChannel; // size 0x28

typedef struct McardState {
    /* 0x00 */ McardChannel chan[2];
    /* 0x50 */ s32 result;
    /* 0x54 */ u8 status;
    /* 0x55 */ u8 operation;
    /* 0x56 */ u8 hasBanner;
    /* 0x57 */ u8 iconCount;
    /* 0x58 */ s32 bytesTransferred;
    /* 0x5C */ u8 progress;
    /* 0x5D */ u8 _5D[3];
} McardState; // size 0x60

extern McardState mcardState;

typedef struct McardRequest {
    /* 0x00 */ const char* fileName;
    /* 0x04 */ void* buffer;
    /* 0x08 */ s32 size;
    /* 0x0C */ u8 chan;
    /* 0x0D */ u8 async;
    /* 0x0E */ u8 attr;
    /* 0x0F */ u8 _0F;
    /* 0x10 */ u32 (*callback)(void* buffer, s32 size, u32 arg);
    /* 0x14 */ u32 callbackArg;
    /* 0x18 */ u32 flags;
} McardRequest;

void mcardInit(void);
void mcardStartProbe(void);
void mcardStopProbe(void);
void mcardCheckSpace(u8 chan, u8 async, s16 blocksNeeded, const char* fileName, u64 serialNo);
void mcardLoad(McardRequest* req, u64 serialNo);
#if VERSION >= VERSION_US
void mcardCheckFile(u8 chan, u8 async, const char* fileName, u64 serialNo, u8 useSerialNo);
#else
void mcardCheckFile(u8 chan, u8 async, const char* fileName, u64 serialNo);
#endif
void mcardFormat(u8 chan, u8 async, u64 serialNo);
void mcardDelete(u8 chan, u8 async, u64 serialNo);
void memoryCardRelatedFunction(McardRequest* req, u64 serialNo);
void processBannerImage(const char* fileName, void* banner, s32 bannerSize, void* icon, s32 iconSize,
                        u32 iconSpeed, u32 animType, const char* title, const char* comment, s32 blocks);

#endif // !__MCARD_MCARD_H_
