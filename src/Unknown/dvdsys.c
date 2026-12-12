#include "Unknown/dvdsys.h"
#include "Dolphin/ar.h"
#include "Dolphin/dvd.h"
#include "Dolphin/OS/OSThread.h"
#include "Dolphin/OS/OSCache.h"
#include "Unknown/File_0x800a64e0.h"
#include "Unknown/File_0x800a7568.h"
#include "Unknown/File_0x800a75ec.h"
#include "Unknown/File_0x800a7670.h"
#include "Unknown/File_0x800acf14.h"
#include "Unknown/graphic_state.h"

enum {
    DVD_ARQ_OWNER = 2000,
    DVD_STREAM_CHUNK = 0x4000,
    DVD_READ_CHUNK = 0x8000,
    DVD_BUFFER_SIZE = 0x20000
};

extern u8 lbl_802EAF80[0x2040];

void fn_800A68D4(u32 ptrToRequest);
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
            switch (lbl_803C6CF8.driveStatus) {
            case DVD_STATE_END:
                lbl_803C6CF8.timeout--;
                break;
            default:
                lbl_803C6CF8.timeout = lbl_803C6CF8.timeoutReset;
                break;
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
                                   (ARQCallback)fn_800A68D4);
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
                        unkLoadingCleanupRelated(lbl_803C6CF8.pendingBlock);
                        lbl_803C6CF8.pendingBlock = NULL;
                    }
                    lbl_803C6CF8.cancel.cancelRequested = 1;
                } else if (gDataDecompressorValues.error != 0 || (lbl_803C6CF8.timeoutOn && lbl_803C6CF8.timeout == 0)) {
                    DVDCancel(&lbl_803C6CF8.fileInfo->cBlock);
                    OSCancelThread(&gDataDecompressorValues.t);
                    StartThreadForReadingFromDisk();
                    OSCancelThread(&lbl_803C6CF8.thread2);
                    OSCreateThread(&lbl_803C6CF8.thread2, fn_800A77A0, NULL, lbl_802EAF80 + 0x1000,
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
                unkLoadingCleanupRelated(lbl_803C6CF8.pendingBlock);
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
            OSPanic("dvdsys.c", 554, "ARAM直接転送の場合は読込先アドレスが必須です。\n");
        } else {
            destination = (s32)_OSAllocFromHeap(0x20, size);
        }
    }
    if ((u32)aram == 0) {
        if (lbl_803C6CF8.loadType == 3) {
            OSPanic("dvdsys.c", 564, "ARAM->RAM転送の場合はARAMアドレスが必須です。\n");
        }
        if (lbl_803C6CF8.loadType == 4) {
            OSPanic("dvdsys.c", 568, "ARAM->RAM転送の場合はARAMアドレスが必須です。\n");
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
                       (ARQCallback)fn_800A68D4);
        lbl_803C6CF8.aramReqIndex = (lbl_803C6CF8.aramReqIndex + 1) % (s32)ARRAY_COUNT(lbl_803C6CF8.aramReq);
        lbl_803C6CF8.aramAddr += ALIGN_NEXT(lbl_803C6CF8.chunk, ARQ_DMA_ALIGNMENT);
    } else {
        DVDReadAsyncPrio(lbl_803C6CF8.fileInfo, (void*)destination, lbl_803C6CF8.chunk, lbl_803C6CF8.diskOffset, fn_800A7A80, 2);
    }
    if (lbl_803C6CF8.timeoutOn) {
        u32 t = size * 180;
        lbl_803C6CF8.timeout = lbl_803C6CF8.timeoutReset = (t >> 21) < 180 ? 180 : t >> 22;
    }
    return result;
}

/* Opens the file whose entry number the caller has just stored in the loader
 * state; `path` is not read. */
BOOL fn_800A750C(char** path, DVDFileInfo* fileInfo) {
    return DVDFastOpen(lbl_803C6CF8.entryNum, fileInfo) != FALSE;
}
