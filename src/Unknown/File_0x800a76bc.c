#include "Unknown/File_0x800a76bc.h"
#include "Unknown/File_0x800a7568.h"
#include "Unknown/File_0x800a64e0.h"
#include "Unknown/dvdsys.h"
#include "Dolphin/ar.h"
#include "Dolphin/OS/OSCache.h"

#define LS(type, off) (*(type*)((u8*)&lbl_803C6CF8 + (off)))

s32 OSWaitSemaphore(OSSemaphore* sem);
void fn_800A6890(u32 request);
void fn_800A68D4(u32 request);
void fn_800A7A80(s32 result, DVDFileInfo* fileInfo);
void fn_800A7AD4(void);

/* One handler per DVDGetDriveStatus() result, -1 through 11. */
DriveStatusHandler lbl_8010F420[13] = {
    fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4,
    fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4, fn_800A7AD4,
};
void* fn_800A77A0(void* param);

static DVDFileInfo loaderFileInfo;
static u8 readThreadStack[0x1000];
static u8 thread2Stack[0x1000];

void initializeDVDSystem(void) {
    DVDInit();
    lbl_803C6CF8.cancel.cancelRequested = 1;
    gDataDecompressorValues.pendingBlock = NULL;
    lbl_803C6CF8.pendingBlock = NULL;
    lbl_803C6CF8.fileInfo = &loaderFileInfo;
    lbl_803C6CF8.driveStatusHandlers = lbl_8010F420;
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
                           ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW, LS(u32, 0x6C0), LS(u32, 0x708), (LS(u32, 0x6F4) + 0x1F) & ~0x1F, fn_800A68D4);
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
