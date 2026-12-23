#ifndef __MCARD_MCARD_H_
#define __MCARD_MCARD_H_

#include "mssbTypes.h"

/* mcardState.status. mcardSetResult maps the CARD library's results to most of these. */
typedef enum _MCARD_STATUS {
    MCARD_STATUS_NO_CARD,
    MCARD_STATUS_BROKEN,
    MCARD_STATUS_WRONG_ENCODING,
    MCARD_STATUS_IO_ERROR,
    MCARD_STATUS_WRONG_DEVICE,
    MCARD_STATUS_NO_FREE_FILES,
    MCARD_STATUS_NO_SPACE,
    MCARD_STATUS_WRONG_SECTOR_SIZE, // not 0x2000
    MCARD_STATUS_FILE_EXISTS,
    MCARD_STATUS_SAVE_REFUSED,      // no permission, limit, canceled or no file while saving
    MCARD_STATUS_UNUSED_10,         // same as 9, for MCARD_JOB_LOAD
    MCARD_STATUS_BAD_DATA,          // checksum, or a file without icon or comment
    MCARD_STATUS_FORMAT_FAILED,
    MCARD_STATUS_FORMAT_IO_ERROR,
    MCARD_STATUS_UNUSED_14,         // no file, for MCARD_JOB_LOAD
    MCARD_STATUS_BUSY,
    MCARD_STATUS_OTHER_CARD,        // the serial number differs from the one the caller gave
    MCARD_STATUS_READY,
} MCARD_STATUS;

/* mcardState.operation. mcardLoad does not set it. */
typedef enum _MCARD_JOB {
    MCARD_JOB_SAVE = 1,
    MCARD_JOB_LOAD, // only the demos and the European release set it
    MCARD_JOB_CHECK_SPACE,
    MCARD_JOB_FORMAT,
    MCARD_JOB_CHECK_FILE,
    MCARD_JOB_DELETE,
    MCARD_JOB_STOP_PROBE,
} MCARD_JOB;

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
    /* 0x54 */ E(u8, MCARD_STATUS) status;
    /* 0x55 */ E(u8, MCARD_JOB) operation;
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
#if VERSION >= VERSION_JP // the demos take the values of the request one by one
void mcardLoad(McardRequest* req, u64 serialNo);
#else
void mcardLoad(u8 chan, u8 async, void* buffer, s32 size, const char* fileName, u64 serialNo);
#endif
#if VERSION >= VERSION_US
void mcardCheckFile(u8 chan, u8 async, const char* fileName, u64 serialNo, u8 useSerialNo);
#else
void mcardCheckFile(u8 chan, u8 async, const char* fileName, u64 serialNo);
#endif
void mcardFormat(u8 chan, u8 async, u64 serialNo);
void mcardDelete(u8 chan, u8 async, u64 serialNo);
#if VERSION >= VERSION_JP // the demos take the values of the request one by one
void mcardSave(McardRequest* req, u64 serialNo);
#else
void mcardSave(u8 chan, u8 async, void* buffer, s32 size, u8 attr, u64 serialNo);
#endif
void mcardBuildHeader(const char* fileName, void* banner, s32 bannerSize, void* icon, s32 iconSize,
                        u32 iconSpeed, u32 animType, const char* title, const char* comment, s32 blocks);
#if VERSION >= VERSION_JP // the demos have no such function
u16 mcardCrc16(u8* data, s32 length);
#endif
/* The banner formats mcardCalcBlocks sizes. The values are the game's own, not the SDK's CARD_STAT_BANNER_*:
 * the SDK has CARD_STAT_BANNER_C8 = 1 (8-bit colour-indexed) and CARD_STAT_BANNER_RGB5A3 = 2. Here 1 is RGB and 2 is CI. */
typedef enum _MCARD_BANNER {
    MCARD_BANNER_NONE, // no banner
    MCARD_BANNER_RGB,  // CARD_BANNER_WIDTH * CARD_BANNER_HEIGHT pixels at 2 bytes each
    MCARD_BANNER_CI,   // one byte a pixel, then a 256-entry palette of 2-byte colours
} MCARD_BANNER;

int mcardCalcBlocks(int bannerFormat, int iconSize, int dataSize);

#endif // !__MCARD_MCARD_H_
