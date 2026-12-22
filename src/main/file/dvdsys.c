#include "main/file/dvdsys.h"
#include "Dolphin/ar.h"
#include "Dolphin/dvd.h"
#include "Dolphin/OS/OSThread.h"
#include "Dolphin/OS/OSCache.h"
#include "main/file/disk_read.h"
#include "main/file/dvd_cancel.h"
#include "main/file/dvd_cancel_callback1.h"
#include "main/file/dvd_cancel_callback2.h"
#include "main/system/memory_stack.h"
#include "main/graphics/graphic_state.h"
#include "main/file/convert_path.h"
#include "main/file/dvd_init.h"

enum {
    DVD_ARQ_OWNER = 2000,
    DVD_STREAM_CHUNK = 0x4000,
    DVD_READ_CHUNK = 0x8000,
    DVD_BUFFER_SIZE = 0x20000
};

/* Raw LoadState field at a byte offset, for fields the header does not name yet. */
#define LS(type, off) (*(type*)((u8*)&lbl_803C6CF8 + (off)))

static DVDFileInfo loaderFileInfo;
static u8 readThreadStack[0x1000];
static u8 thread2Stack[0x1000];

// Common .bss owned by this TU (0x803C6CF8). It is the only common between
// disk_read.c's and graphic.c's, and debug_font.c (the other unit there)
// does not use it. The 4 bytes after it align g_Graphic to 8.
LoadState lbl_803C6CF8;

void resumeDiskReadThread(u32 ptrToRequest);
void fn_800A6890(u32 request);
s32 OSWaitSemaphore(OSSemaphore* sem);
void fn_800A7AD4(void);
void fn_800A7A80(s32 result, DVDFileInfo* fileInfo);
void* fn_800A77A0(void* param);
void fn_800A6F94(s32 result, DVDFileInfo* fileInfo);

enum {
    DVD_READ_IDLE = 0,
    DVD_READ_RETRY = 1,
    DVD_READ_ACTIVE = 2,
    DVD_READ_STREAM = 4
};

static inline void cancelPendingRead(void) {
    DVDCBCallback callback;

    lbl_803C6CF8.cancel.flags[0] = DVD_READ_IDLE;
    lbl_803C6CF8.driveStatus = 0;
    if ((s32)lbl_803C6CF8.cancel.flags[1] != 1) {
        if (lbl_803C6CF8.loadType == 0 || lbl_803C6CF8.loadType == 3) {
            callback = cancelReadCallback1;
        } else {
            callback = cancelReadCallback2;
        }
        DVDCancelAsync(&lbl_803C6CF8.fileInfo->cBlock, callback);
        ARQRemoveOwnerRequest(DVD_ARQ_OWNER);
    }
}

void manageFileReadingProcess(void) {
    s8 status;
    s32 chunk;

    while (TRUE) {
        OSSleepThread(&g_Graphic.retraceQueue);
        lbl_803C6CF8.driveStatus = DVDGetDriveStatus();
        lbl_803C6CF8.driveStatusHandlers[(s8)lbl_803C6CF8.driveStatus + 1]();
        if (lbl_803C6CF8.timeoutOn && lbl_803C6CF8.cancel.flags[0] == DVD_READ_ACTIVE && lbl_803C6CF8.timeout != 0) {
            switch (US_JP(lbl_803C6CF8.driveStatus, (s8)lbl_803C6CF8.driveStatus)) {
#if VERSION >= VERSION_US
            case DVD_STATE_END:
                lbl_803C6CF8.timeout--;
                break;
            default:
                lbl_803C6CF8.timeout = lbl_803C6CF8.timeoutReset;
                break;
#else
            case DVD_STATE_END:
            case DVD_STATE_BUSY:
                lbl_803C6CF8.timeout--;
                break;
#endif
            }
        }
        switch (lbl_803C6CF8.cancel.flags[0]) {
        case DVD_READ_IDLE:
            break;
        case DVD_READ_RETRY:
            status = DVDGetCommandBlockStatus(&lbl_803C6CF8.fileInfo->cBlock);
            if ((status == DVD_STATE_END) | (status == DVD_STATE_CANCELED)) {
                lbl_803C6CF8.readOffset = 0;
                lbl_803C6CF8.readPtr = lbl_803C6CF8.bufStart;
                lbl_803C6CF8.remaining = lbl_803C6CF8.readSize;
                if (lbl_803C6CF8.timeoutOn) {
                    lbl_803C6CF8.timeout = lbl_803C6CF8.timeoutReset;
                }
                DVDFastOpen(lbl_803C6CF8.entryNum, lbl_803C6CF8.fileInfo);
                if (lbl_803C6CF8.loadType == 0) {
                    SetReadParameters(lbl_803C6CF8.instr, lbl_803C6CF8.pendingBlock, lbl_803C6CF8.bufEnd, 1);
                } else if (lbl_803C6CF8.loadType == 3) {
                    SetReadParameters(lbl_803C6CF8.instr, lbl_803C6CF8.pendingBlock, lbl_803C6CF8.bufEnd, 2);
                    lbl_803C6CF8.aramAddr = lbl_803C6CF8.aramBase;
                }
                chunk = lbl_803C6CF8.remaining >= DVD_READ_CHUNK ? DVD_READ_CHUNK : lbl_803C6CF8.remaining;
                lbl_803C6CF8.chunk = chunk;
                if (lbl_803C6CF8.loadType == 3) {
                    DCInvalidateRange(lbl_803C6CF8.readPtr, chunk);
                    ARQPostRequest(&lbl_803C6CF8.aramReq[lbl_803C6CF8.aramReqIndex], DVD_ARQ_OWNER, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW,
                                   lbl_803C6CF8.aramAddr, (u32)lbl_803C6CF8.readPtr, ALIGN_NEXT(lbl_803C6CF8.chunk, ARQ_DMA_ALIGNMENT),
                                   (ARQCallback)resumeDiskReadThread);
                    lbl_803C6CF8.aramReqIndex = (lbl_803C6CF8.aramReqIndex + 1) % (s32)ARRAY_COUNT(lbl_803C6CF8.aramReq);
                    lbl_803C6CF8.aramAddr += ALIGN_NEXT(lbl_803C6CF8.chunk, ARQ_DMA_ALIGNMENT);
                } else {
                    DVDReadAsyncPrio(lbl_803C6CF8.fileInfo, lbl_803C6CF8.bufStart, lbl_803C6CF8.chunk, lbl_803C6CF8.diskOffset,
                                     fn_800A7A80, 2);
                }
                lbl_803C6CF8.cancel.flags[0] = DVD_READ_ACTIVE;
            }
            break;
        case DVD_READ_ACTIVE:
            if (lbl_803C6CF8.loadType == 0 || lbl_803C6CF8.loadType == 3) {
                if (!gDataDecompressorValues.ShouldWriteDataFlag) {
                    DCFlushRangeNoSync(lbl_803C6CF8.bufEnd, gDataDecompressorValues.CachedBytesToRead);
                    if (lbl_803C6CF8.pendingBlock != NULL) {
                        freeAlignedMemoryBlock(lbl_803C6CF8.pendingBlock);
                        lbl_803C6CF8.pendingBlock = NULL;
                    }
                    lbl_803C6CF8.cancel.cancelRequested = 1;
                } else if (gDataDecompressorValues.error != 0 || (lbl_803C6CF8.timeoutOn && lbl_803C6CF8.timeout == 0)) {
                    DVDCancel(&lbl_803C6CF8.fileInfo->cBlock);
                    OSCancelThread(&gDataDecompressorValues.t);
                    StartThreadForReadingFromDisk();
                    OSCancelThread(&lbl_803C6CF8.thread2);
                    OSCreateThread(&lbl_803C6CF8.thread2, fn_800A77A0, NULL, thread2Stack + 0x1000,
                                   0x1000, 8, OS_THREAD_ATTR_DETACH);
                    OSResumeThread(&lbl_803C6CF8.thread2);
                    lbl_803C6CF8.cancel.flags[0] = DVD_READ_RETRY;
                    OSReport("\nDecode Error Retry : EntryNo%d %x Err:%d\n", lbl_803C6CF8.entryNum, lbl_803C6CF8.instr->diskLocation,
                             gDataDecompressorValues.error);
                }
            }
            break;
        case 3:
            lbl_803C6CF8.cancel.cancelRequested = 1;
            if (lbl_803C6CF8.pendingBlock != NULL) {
                freeAlignedMemoryBlock(lbl_803C6CF8.pendingBlock);
                lbl_803C6CF8.pendingBlock = NULL;
            }
            break;
        case DVD_READ_STREAM:
            break;
        }
    }
}

void fn_800A6C80(void) {
    cancelPendingRead();
    lbl_803C6CF8.remaining = 0;
    lbl_803C6CF8.streamDone = 0;
}

static inline void readNextChunk(void) {
    s32 avail;
    s32 len;

    if (lbl_803C6CF8.writePtr >= lbl_803C6CF8.readPtr) {
        avail = lbl_803C6CF8.bufEnd - lbl_803C6CF8.writePtr;
    } else {
        avail = lbl_803C6CF8.readPtr - lbl_803C6CF8.writePtr;
    }
    if (avail > lbl_803C6CF8.remaining) {
        avail = lbl_803C6CF8.remaining;
    }
    len = DVD_STREAM_CHUNK;
    if (avail < DVD_STREAM_CHUNK) {
        len = avail;
    }
    if (len != 0) {
        DVDReadAsyncPrio(lbl_803C6CF8.fileInfo, lbl_803C6CF8.writePtr, len, lbl_803C6CF8.diskOffset + lbl_803C6CF8.readOffset,
                         fn_800A6F94, 2);
    }
}

void fn_800A6D10(s32 consumed) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    lbl_803C6CF8.readPtr += consumed;
    if (lbl_803C6CF8.readPtr >= lbl_803C6CF8.bufEnd) {
        lbl_803C6CF8.readPtr -= lbl_803C6CF8.streamSize;
    }
    lbl_803C6CF8.streamDone -= consumed;
    if (lbl_803C6CF8.streamEnd) {
        lbl_803C6CF8.cancel.flags[0] = DVD_READ_STREAM;
        lbl_803C6CF8.streamEnd = 0;
        readNextChunk();
    }
    OSRestoreInterrupts(enabled);
}

void fn_800A6E24(AssetLoadInstructions* instr, u8* buf, s32 size) {
    cancelPendingRead();
    lbl_803C6CF8.instr = instr;
    lbl_803C6CF8.readOffset = 0;
    lbl_803C6CF8.diskOffset = instr->diskLocation;
    lbl_803C6CF8.remaining = lbl_803C6CF8.readSize = ALIGN_NEXT(instr->compressedSize, ARQ_DMA_ALIGNMENT);
    lbl_803C6CF8.writePtr = buf;
    lbl_803C6CF8.readPtr = buf;
    lbl_803C6CF8.bufStart = buf;
    lbl_803C6CF8.streamDone = 0;
    lbl_803C6CF8.streamEnd = 0;
    lbl_803C6CF8.streamSize = size;
    lbl_803C6CF8.bufEnd = buf + size;
    while ((s32)lbl_803C6CF8.cancel.flags[1] != 1) {
    }
    DVDFastOpen(lbl_803C6CF8.entryNum, lbl_803C6CF8.fileInfo);
    lbl_803C6CF8.cancel.cancelRequested = DVD_READ_STREAM << 8;
    readNextChunk();
}

void fn_800A6F94(s32 result, DVDFileInfo* fileInfo) {
    if (result > 0) {
        lbl_803C6CF8.streamDone += result;
        lbl_803C6CF8.readOffset += result;
        lbl_803C6CF8.writePtr += result;
        lbl_803C6CF8.remaining -= result;
        if (lbl_803C6CF8.writePtr == lbl_803C6CF8.bufEnd) {
            lbl_803C6CF8.writePtr = lbl_803C6CF8.bufStart;
        }
        if (lbl_803C6CF8.streamDone == lbl_803C6CF8.streamSize) {
            lbl_803C6CF8.streamEnd = 1;
            lbl_803C6CF8.cancel.flags[0] = DVD_READ_IDLE;
        } else if (lbl_803C6CF8.readOffset == lbl_803C6CF8.readSize) {
            lbl_803C6CF8.cancel.cancelRequested = 1;
        } else {
            readNextChunk();
        }
    } else if (result == DVD_RESULT_CANCELED) {
        lbl_803C6CF8.cancel.flags[0] = DVD_READ_IDLE;
        DVDClose(fileInfo);
    }
}

void* ARAMTransfer(void* file, s32 destination, s32 mode, s32 aram) {
    void* result;
    s32 size;
    s32 chunk;

    cancelPendingRead();
    lbl_803C6CF8.compressionConstants = ((AssetLoadInstructions*)file)->compressionConstants;
    lbl_803C6CF8.readOffset = 0;
    lbl_803C6CF8.chunk = 0;
    lbl_803C6CF8.diskOffset = ((AssetLoadInstructions*)file)->diskLocation;
    lbl_803C6CF8.diskSize = ((AssetLoadInstructions*)file)->flagsAndSize;
    gDataDecompressorValues.compressedFlag = ((AssetLoadInstructions*)file)->compressionFlag;
    lbl_803C6CF8.instr = file;
    lbl_803C6CF8.loadType = mode;
    while ((s32)lbl_803C6CF8.cancel.flags[1] != 1) {
    }
    DVDFastOpen(lbl_803C6CF8.entryNum, lbl_803C6CF8.fileInfo);
    size = ALIGN_NEXT(((AssetLoadInstructions*)file)->compressedSize, ARQ_DMA_ALIGNMENT);
    if ((void*)destination == NULL) {
        if (lbl_803C6CF8.loadType == 0 || lbl_803C6CF8.loadType == 3) {
            destination = (s32)_OSAllocFromHeap(0x20, ALIGN_NEXT(lbl_803C6CF8.diskSize & 0x0FFFFFFF, ARQ_DMA_ALIGNMENT));
        } else if (lbl_803C6CF8.loadType == 2) {
            OSPanic("dvdsys.c", US_JP(554, 543), "ARAM直接転送の場合は読込先アドレスが必須です。\n");
        } else {
            destination = (s32)_OSAllocFromHeap(0x20, size);
        }
    }
    if ((u32)aram == 0) {
        if (lbl_803C6CF8.loadType == 3) {
            OSPanic("dvdsys.c", US_JP(564, 553), "ARAM->RAM転送の場合はARAMアドレスが必須です。\n");
        }
        if (lbl_803C6CF8.loadType == 4) {
            OSPanic("dvdsys.c", US_JP(568, 557), "ARAM->RAM転送の場合はARAMアドレスが必須です。\n");
        }
    }
    lbl_803C6CF8.readSize = size;
    lbl_803C6CF8.remaining = size;
    chunk = lbl_803C6CF8.remaining >= DVD_READ_CHUNK ? DVD_READ_CHUNK : lbl_803C6CF8.remaining;
    result = (void*)destination;
    lbl_803C6CF8.chunk = chunk;
    if (lbl_803C6CF8.loadType == 0) {
        lbl_803C6CF8.bufEnd = (void*)destination;
        destination = (s32)(lbl_803C6CF8.pendingBlock = allocateAlignedMemoryBlock(0x20, DVD_BUFFER_SIZE));
        SetReadParameters(file, lbl_803C6CF8.pendingBlock, lbl_803C6CF8.bufEnd, 1);
    } else if (lbl_803C6CF8.loadType == 2) {
        OSInitSemaphore(&lbl_803C6CF8.aramSem, 3);
        lbl_803C6CF8.aramBase = (u32)destination;
        lbl_803C6CF8.aramAddr = (u32)destination;
        destination = (s32)(lbl_803C6CF8.pendingBlock = allocateAlignedMemoryBlock(0x20, DVD_BUFFER_SIZE));
        lbl_803C6CF8.aramBufEnd = (u8*)lbl_803C6CF8.pendingBlock + DVD_BUFFER_SIZE;
        lbl_803C6CF8.aramReqIndex = 0;
    } else if (lbl_803C6CF8.loadType == 3) {
        lbl_803C6CF8.aramBase = aram;
        lbl_803C6CF8.aramAddr = aram;
        lbl_803C6CF8.bufEnd = (void*)destination;
        destination = (s32)(lbl_803C6CF8.pendingBlock = allocateAlignedMemoryBlock(0x20, DVD_BUFFER_SIZE));
        lbl_803C6CF8.aramReqIndex = 0;
        SetReadParameters(file, lbl_803C6CF8.pendingBlock, lbl_803C6CF8.bufEnd, 2);
    } else if (lbl_803C6CF8.loadType == 4) {
        lbl_803C6CF8.aramBase = aram;
        lbl_803C6CF8.aramAddr = aram;
        lbl_803C6CF8.bufEnd = (void*)destination;
        lbl_803C6CF8.chunk = lbl_803C6CF8.remaining;
    }
    lbl_803C6CF8.bufStart = (void*)destination;
    lbl_803C6CF8.readPtr = (void*)destination;
    lbl_803C6CF8.cancel.cancelRequested = DVD_READ_ACTIVE << 8;
    if (lbl_803C6CF8.loadType == 3 || lbl_803C6CF8.loadType == 4) {
        DCInvalidateRange(lbl_803C6CF8.readPtr, lbl_803C6CF8.chunk);
        ARQPostRequest(&lbl_803C6CF8.aramReq[lbl_803C6CF8.aramReqIndex], DVD_ARQ_OWNER, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW,
                       lbl_803C6CF8.aramAddr, (u32)lbl_803C6CF8.readPtr, ALIGN_NEXT(lbl_803C6CF8.chunk, ARQ_DMA_ALIGNMENT),
                       (ARQCallback)resumeDiskReadThread);
        lbl_803C6CF8.aramReqIndex = (lbl_803C6CF8.aramReqIndex + 1) % (s32)ARRAY_COUNT(lbl_803C6CF8.aramReq);
        lbl_803C6CF8.aramAddr += ALIGN_NEXT(lbl_803C6CF8.chunk, ARQ_DMA_ALIGNMENT);
    } else {
        DVDReadAsyncPrio(lbl_803C6CF8.fileInfo, (void*)destination, lbl_803C6CF8.chunk, lbl_803C6CF8.diskOffset, fn_800A7A80, 2);
    }
    if (lbl_803C6CF8.timeoutOn) {
#if VERSION >= VERSION_US
        u32 t = size * 180;
        lbl_803C6CF8.timeout = lbl_803C6CF8.timeoutReset = (t >> 21) < 180 ? 180 : t >> 22;
#else
        lbl_803C6CF8.timeout = lbl_803C6CF8.timeoutReset;
#endif
    }
    return result;
}

/* Opens the file whose entry number the caller has just stored in the loader
 * state; `path` is not read. */
BOOL openFileByEntryNum(char** path, DVDFileInfo* fileInfo) {
    return DVDFastOpen(lbl_803C6CF8.entryNum, fileInfo) != FALSE;
}

s32 ConvertPathToEntryNum(char** path) {
    return DVDConvertPathToEntrynum(*path);
}

void handleDVDCancelAndARQRemoval(void) {
    DVDCBCallback callback;

    lbl_803C6CF8.cancel.bytes[0] = 0;
    lbl_803C6CF8.driveStatus = 0;
    if (lbl_803C6CF8.cancel.bytes[1] == 1) {
        return;
    }
    if (lbl_803C6CF8.loadType == 0 || lbl_803C6CF8.loadType == 3) {
        callback = cancelReadCallback1;
    } else {
        callback = cancelReadCallback2;
    }
    DVDCancelAsync(&lbl_803C6CF8.fileInfo->cBlock, callback);
    ARQRemoveOwnerRequest(2000);
}

void cancelReadCallback1(s32 result, DVDCommandBlock* block) {
    OSCancelThread(&gDataDecompressorValues.t);
    StartThreadForReadingFromDisk();
    lbl_803C6CF8.cancel.cancelRequested = 1;
    if (gDataDecompressorValues.pendingBlock != NULL) {
        freeAlignedMemoryBlock(gDataDecompressorValues.pendingBlock);
        gDataDecompressorValues.pendingBlock = NULL;
    }
    if (lbl_803C6CF8.pendingBlock != NULL) {
        freeAlignedMemoryBlock(lbl_803C6CF8.pendingBlock);
        lbl_803C6CF8.pendingBlock = NULL;
    }
}

void cancelReadCallback2(s32 result, DVDCommandBlock* block) {
    lbl_803C6CF8.cancel.cancelRequested = 1;
    if (lbl_803C6CF8.pendingBlock != NULL) {
        freeAlignedMemoryBlock(lbl_803C6CF8.pendingBlock);
        lbl_803C6CF8.pendingBlock = NULL;
    }
}

/* One handler per DVDGetDriveStatus() result, -1 through 11. */
DriveStatusHandler driveStatusHandlers[13] = {
    fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4,
    fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4,
};

/* Not in the DOL: the linker stripped it. The target's .bss puts readThreadStack
 * before loaderFileInfo, and MWCC pools the statics in first-use order, so some
 * function between manageFileReadingProcess and initializeDVDSystem used
 * readThreadStack. Its real name and body are unknown; this leaf stand-in
 * references the stack and, calling nothing, adds no extab entry. */
static u8* readThreadStackTop(void) {
    return readThreadStack + sizeof(readThreadStack);
}

void initializeDVDSystem(void) {
    DVDInit();
    lbl_803C6CF8.cancel.cancelRequested = 1;
    gDataDecompressorValues.pendingBlock = NULL;
    lbl_803C6CF8.pendingBlock = NULL;
    lbl_803C6CF8.fileInfo = &loaderFileInfo;
    lbl_803C6CF8.driveStatusHandlers = driveStatusHandlers;
    OSCreateThread(&lbl_803C6CF8.readThread, (OSThreadStartFunction)manageFileReadingProcess, NULL,
                   readThreadStack + sizeof(readThreadStack), sizeof(readThreadStack), 14, OS_THREAD_ATTR_DETACH);
    OSResumeThread(&lbl_803C6CF8.readThread);
    OSCreateThread(&lbl_803C6CF8.thread2, fn_800A77A0, NULL,
                   thread2Stack + sizeof(thread2Stack), sizeof(thread2Stack), 8, OS_THREAD_ATTR_DETACH);
    OSResumeThread(&lbl_803C6CF8.thread2);
    lbl_803C6CF8.timeoutOn = 0;
}

void* fn_800A77A0(void* param) {
    while (TRUE) {
        s32 len;
        s32 offset;
        u8* dst;
        s32 chunk;
        u32 idx;

        OSSuspendThread(&lbl_803C6CF8.thread2);
        len = LS(s32, 0x6F4);
        LS(s32, 0x6F0) = LS(s32, 0x6F0) - len;
        dst = LS(u8*, 0x708);
        LS(u8*, 0x708) = dst + len;
        offset = LS(s32, 0x6EC) - LS(s32, 0x6F0);

        switch (lbl_803C6CF8.loadType) {
        case 0:
        case 3:
            gDataDecompressorValues.segmentCount++;
            if (LS(void*, 0x708) == gDataDecompressorValues.DataReadTop) {
                LS(void*, 0x708) = LS(void*, 0x6F8);
            }
            if (OSIsThreadSuspended(&gDataDecompressorValues.t) == TRUE) {
                OSResumeThread(&gDataDecompressorValues.t);
            }
            break;
        case 2:
            DCFlushRange(dst, (len + 0x1F) & ~0x1F);
            idx = LS(u8, 0x6C8);
            ARQPostRequest((ARQRequest*)((u8*)&lbl_803C6CF8 + 0x63C + (idx << 5)), 0x7D0,
                           ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_LOW, (u32)dst, LS(u32, 0x6C0), (LS(u32, 0x6F4) + 0x1F) & ~0x1F, fn_800A6890);
            if (LS(void*, 0x708) == LS(void*, 0x6BC)) {
                LS(void*, 0x708) = LS(void*, 0x6F8);
            }
            LS(u8, 0x6C8) = (LS(u8, 0x6C8) + 1) % 4;
            LS(u32, 0x6C0) = LS(u32, 0x6C0) + ((LS(u32, 0x6F4) + 0x1F) & ~0x1F);
            break;
        }

        if (LS(s32, 0x6F0) == 0) {
            if (lbl_803C6CF8.loadType == 1 || lbl_803C6CF8.loadType == 4) {
                lbl_803C6CF8.cancel.cancelRequested = 1;
            }
            DVDClose(lbl_803C6CF8.fileInfo);
            continue;
        }

        chunk = LS(s32, 0x6F0) >= 0x8000 ? 0x8000 : LS(s32, 0x6F0);

        switch (lbl_803C6CF8.loadType) {
        case 0:
            OSWaitSemaphore(&gDataDecompressorValues.s[0]);
            /* fallthrough */
        case 1:
            LS(s32, 0x6F4) = chunk;
            DVDReadAsyncPrio(lbl_803C6CF8.fileInfo, LS(void*, 0x708), chunk, LS(s32, 0x6E4) + offset, fn_800A7A80, 2);
            break;
        case 2:
            OSWaitSemaphore((OSSemaphore*)((u8*)&lbl_803C6CF8 + 0x630));
            LS(s32, 0x6F4) = chunk;
            DVDReadAsyncPrio(lbl_803C6CF8.fileInfo, LS(void*, 0x708), chunk, LS(s32, 0x6E4) + offset, fn_800A7A80, 2);
            break;
        case 3:
            OSWaitSemaphore(&gDataDecompressorValues.s[0]);
            LS(s32, 0x6F4) = chunk;
            DCInvalidateRange(LS(void*, 0x708), chunk);
            idx = LS(u8, 0x6C8);
            ARQPostRequest((ARQRequest*)((u8*)&lbl_803C6CF8 + 0x63C + (idx << 5)), 0x7D0,
                           ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW, LS(u32, 0x6C0), LS(u32, 0x708), (LS(u32, 0x6F4) + 0x1F) & ~0x1F, resumeDiskReadThread);
            LS(u8, 0x6C8) = (LS(u8, 0x6C8) + 1) % 4;
            LS(u32, 0x6C0) = LS(u32, 0x6C0) + ((LS(u32, 0x6F4) + 0x1F) & ~0x1F);
            break;
        }
    }
}

void fn_800A7A80(s32 result, DVDFileInfo* fileInfo) {
    if (result == DVD_RESULT_CANCELED) {
        LS(s32, 0x6F0) = 0;
        LS(s32, 0x6F4) = 0;
    } else if (result != DVD_RESULT_FATAL_ERROR) {
        OSResumeThread(&lbl_803C6CF8.thread2);
    }
}

void fn_800A7AD4(void) {
}
