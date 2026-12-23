#include "main/sound/jukebox.h"
#include "main/file/convert_path.h"
#include "main/file/dvd_cancel.h"
#include "Dolphin/OS/OSInterrupt.h"
#include "Dolphin/ai.h"
#include "Dolphin/dvd.h"

// 0x800A8518-0x800A94C4: the jukebox / DVD-stream TU, one unit by its .sbss
// (docs/splits.md, 2026-11-21): the former File_0x800a8cbc.c (jukeboxQueueTrack) plus
// jukeboxTryCmd ... jukeboxErrorStatusCallback, which have no C yet.

/* Transport commands of jukeboxSetTransport. */
enum {
    JUKEBOX_TRANSPORT_STOP = 0,
    JUKEBOX_TRANSPORT_PLAY = 1,
    JUKEBOX_TRANSPORT_PAUSE = 2,
    JUKEBOX_TRANSPORT_PREPARE_PAUSED = 4,
};

enum {
    JUKEBOX_STATE_STOPPED,
    JUKEBOX_STATE_PLAYING,
    JUKEBOX_STATE_PAUSED,
    JUKEBOX_STATE_BUSY,
};

JukeboxTrack* jukeboxCurrentNode;
JukeboxTrack* jukeboxQueueHead;
JukeboxTrack* jukeboxQueueTail;
volatile u32 jukeboxState;
volatile u32 jukeboxStateBeforeSkip;
volatile u32 jukeboxMode;
volatile s32 jukeboxPlayAddr;
u32 jukeboxTriggerSamples;
u8 jukeboxVolumeLeft;
volatile u8 jukeboxVolumeRight;
u32 lbl_803CC130;
volatile u32 jukeboxTrackEnded;
u32 jukeboxClearCallback;
extern DVDCommandBlock jukeboxPrevBlock;
extern DVDCommandBlock jukeboxNextBlock;
extern DVDCommandBlock jukeboxStopBlock;
extern DVDCommandBlock jukeboxClearBlock;
extern DVDCommandBlock jukeboxPlayAddrBlock;
extern DVDCommandBlock jukeboxErrorStatusBlock;
extern DVDCommandBlock jukeboxStopAtEndPausedBlock;
extern DVDCommandBlock jukeboxStopAtEndBlock;


void jukeboxSetTransport(u32 cmd);
void jukeboxPrevCallback(s32 result, DVDCommandBlock* block);
void jukeboxNextCallback(s32 result, DVDCommandBlock* block);
void jukeboxStopCallback(s32 result, DVDCommandBlock* block);
void jukeboxClearQueueCallback(s32 result, DVDCommandBlock* block);
void jukeboxStreamCallback(u32 count);
void jukeboxPlayAddrCallback(s32 result, DVDCommandBlock* block);
void jukeboxPreparedPausedCallback(s32 result, DVDFileInfo* fileInfo);
void jukeboxPreparedCallback(s32 result, DVDFileInfo* fileInfo);
void jukeboxErrorStatusCallback(s32 result, DVDCommandBlock* block);


static inline BOOL jukeboxStep(s32 cmd) {
    JukeboxTrack* node = jukeboxCurrentNode;
    BOOL enabled;

    if (node != NULL) {
        if (jukeboxState == JUKEBOX_STATE_BUSY) {
            return FALSE;
        }
        switch (cmd) {
        case JUKEBOX_CMD_PLAY:
            jukeboxSetTransport(JUKEBOX_TRANSPORT_PLAY);
            break;
        case JUKEBOX_CMD_PAUSE:
            jukeboxSetTransport(JUKEBOX_TRANSPORT_PAUSE);
            break;
        case JUKEBOX_CMD_STOP:
            jukeboxSetTransport(JUKEBOX_TRANSPORT_STOP);
            break;
        case JUKEBOX_CMD_NEXT:
            if (jukeboxState != JUKEBOX_STATE_BUSY && node != NULL) {
                jukeboxStateBeforeSkip = jukeboxState;
                jukeboxState = JUKEBOX_STATE_BUSY;
                if (jukeboxStateBeforeSkip == JUKEBOX_STATE_PLAYING) {
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    DVDCancelStreamAsync(&jukeboxNextBlock, jukeboxNextCallback);
                } else {
                    enabled = OSDisableInterrupts();
                    node = jukeboxCurrentNode;
                    if (node != NULL && node->next != NULL) {
                        jukeboxCurrentNode = node->next;
                    }
                    OSRestoreInterrupts(enabled);
                    jukeboxState = jukeboxStateBeforeSkip;
                }
            }
            break;
        case JUKEBOX_CMD_PREVIOUS:
            if (jukeboxState != JUKEBOX_STATE_BUSY && node != NULL) {
                jukeboxStateBeforeSkip = jukeboxState;
                jukeboxState = JUKEBOX_STATE_BUSY;
                if (jukeboxStateBeforeSkip == JUKEBOX_STATE_PLAYING) {
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    DVDCancelStreamAsync(&jukeboxPrevBlock, jukeboxPrevCallback);
                } else {
                    enabled = OSDisableInterrupts();
                    node = jukeboxCurrentNode;
                    if (node != NULL && node->prev != NULL) {
                        jukeboxCurrentNode = node->prev;
                    }
                    OSRestoreInterrupts(enabled);
                    jukeboxState = jukeboxStateBeforeSkip;
                }
            }
            break;
        }
    }
    return TRUE;
}

BOOL jukeboxTryCmd(s32 cmd) {
    return jukeboxStep(cmd);
}

void jukeboxCmd(u32 cmd) {
    while (!jukeboxStep(cmd)) {
    }
}

u16 jukeboxGetVolume(void) {
    return (jukeboxVolumeLeft << 8) | jukeboxVolumeRight;
}

void jukeboxSetVolume(u8 left, u8 right) {
    *(volatile u8*)&jukeboxVolumeLeft = left;
    jukeboxVolumeRight = right;
    if (jukeboxState == JUKEBOX_STATE_PLAYING) {
        AISetStreamVolLeft(left);
        AISetStreamVolRight(right);
    }
}

JukeboxTrack* jukeboxGetCurrent(void) {
    return jukeboxCurrentNode;
}

u32 jukeboxGetState(void) {
    return jukeboxState;
}

u32 jukeboxGetMode(void) {
    return jukeboxMode;
}

#if VERSION < VERSION_JP // the demos have this as a function of its own too; nothing calls it
void jukeboxNext(void) {
    JukeboxTrack* node;
    BOOL enabled;

    if (jukeboxState != JUKEBOX_STATE_BUSY && jukeboxCurrentNode != NULL) {
        jukeboxStateBeforeSkip = jukeboxState;
        jukeboxState = JUKEBOX_STATE_BUSY;
        if (jukeboxStateBeforeSkip == JUKEBOX_STATE_PLAYING) {
            AISetStreamVolLeft(0);
            AISetStreamVolRight(0);
            DVDCancelStreamAsync(&jukeboxNextBlock, jukeboxNextCallback);
        } else {
            enabled = OSDisableInterrupts();
            node = jukeboxCurrentNode;
            if (node != NULL && node->next != NULL) {
                jukeboxCurrentNode = node->next;
            }
            OSRestoreInterrupts(enabled);
            jukeboxState = jukeboxStateBeforeSkip;
        }
    }
}
#endif

void jukeboxSetTransport(u32 cmd) {
    JukeboxTrack* node;

    if (jukeboxState == cmd || jukeboxState == JUKEBOX_STATE_BUSY) {
        return;
    }
    switch (cmd) {
    case JUKEBOX_TRANSPORT_STOP:
        if (jukeboxCurrentNode != NULL) {
            jukeboxState = JUKEBOX_STATE_BUSY;
            AISetStreamVolLeft(0);
            AISetStreamVolRight(0);
#if VERSION < VERSION_JP // the demos stop playing at once, not when the disc is done
            AISetStreamPlayState(0);
#endif
            DVDCancelStreamAsync(&jukeboxStopBlock, jukeboxStopCallback);
        }
        break;
    case JUKEBOX_TRANSPORT_PLAY:
        if (jukeboxState == JUKEBOX_STATE_PAUSED) {
            AISetStreamVolLeft(jukeboxVolumeLeft);
            AISetStreamVolRight(jukeboxVolumeRight);
            AIResetStreamSampleCount();
            AISetStreamTrigger(jukeboxTriggerSamples);
            AISetStreamPlayState(1);
            node = jukeboxCurrentNode;
            jukeboxState = JUKEBOX_STATE_PLAYING;
            if (node != NULL && node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_PLAYING)) {
                node->callback(node->flags & JUKEBOX_EVENT_PLAYING);
            }
        } else {
            node = jukeboxCurrentNode;
            if (node != NULL) {
                jukeboxState = JUKEBOX_STATE_BUSY;
                DVDPrepareStreamAsync(&node->fileInfo, 0, 0, jukeboxPreparedCallback);
            } else {
                jukeboxState = JUKEBOX_STATE_PLAYING;
            }
        }
        jukeboxTrackEnded = 0;
        break;
    case JUKEBOX_TRANSPORT_PREPARE_PAUSED:
        if (jukeboxState == JUKEBOX_STATE_STOPPED) {
            node = jukeboxCurrentNode;
            if (node != NULL) {
                jukeboxState = JUKEBOX_STATE_BUSY;
                DVDPrepareStreamAsync(&node->fileInfo, 0, 0, jukeboxPreparedPausedCallback);
            }
            jukeboxTrackEnded = 0;
        }
        break;
    case JUKEBOX_TRANSPORT_PAUSE:
        AISetStreamPlayState(0);
        if (jukeboxState == JUKEBOX_STATE_PLAYING) {
            jukeboxState = JUKEBOX_STATE_PAUSED;
        }
        node = jukeboxCurrentNode;
        if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_PAUSED)) {
            node->callback(node->flags & JUKEBOX_EVENT_PAUSED);
        }
        break;
    }
}

void jukeboxSetMode(u32 mode) {
    jukeboxMode = mode;
}

void jukeboxClearQueue(u32 callback) {
    JukeboxTrack* node;

    if (jukeboxState != JUKEBOX_STATE_BUSY) {
        u32 prev = jukeboxState;

        jukeboxClearCallback = callback;
        jukeboxState = JUKEBOX_STATE_BUSY;
        if (prev == JUKEBOX_STATE_PLAYING) {
            DVDCancelStreamAsync(&jukeboxClearBlock, jukeboxClearQueueCallback);
        } else {
            AISetStreamPlayState(0);
            for (node = jukeboxQueueHead; node != NULL; node = node->next) {
                DVDClose(&node->fileInfo);
            }
            jukeboxQueueHead = NULL;
            jukeboxQueueTail = NULL;
            jukeboxCurrentNode = NULL;
            jukeboxState = JUKEBOX_STATE_STOPPED;
            if (jukeboxClearCallback != 0) {
                // Cast: jukeboxClearCallback is a u32 that holds the callback address.
                ((void (*)(void))jukeboxClearCallback)();
                jukeboxClearCallback = 0;
            }
            jukeboxState = JUKEBOX_STATE_STOPPED;
            lbl_803CC130 = 0;
        }
    }
}

s32 jukeboxRemoveTrack(JukeboxTrack* node) {
    JukeboxTrack* next;
    JukeboxTrack* prev;
    BOOL enabled;

    if (node == jukeboxCurrentNode) {
        return JUKEBOX_RESULT_IS_CURRENT;
    }
    enabled = OSDisableInterrupts();
    DVDClose(&node->fileInfo);
    if (node == jukeboxQueueHead && node == jukeboxQueueTail) {
        jukeboxQueueHead = NULL;
        jukeboxQueueTail = NULL;
        OSRestoreInterrupts(enabled);
        return JUKEBOX_RESULT_OK;
    }
    if (node == jukeboxQueueHead) {
        next = node->next;
        jukeboxQueueHead = next;
        next->prev = NULL;
        if (jukeboxMode == JUKEBOX_MODE_LOOP_LIST) {
            jukeboxQueueTail->next = jukeboxQueueHead;
        }
        OSRestoreInterrupts(enabled);
        return JUKEBOX_RESULT_OK;
    }
    if (node == jukeboxQueueTail) {
        prev = node->prev;
        jukeboxQueueTail = prev;
        prev->next = NULL;
        if (jukeboxMode == JUKEBOX_MODE_LOOP_LIST) {
            jukeboxQueueTail->next = jukeboxQueueHead;
        }
        OSRestoreInterrupts(enabled);
        return JUKEBOX_RESULT_OK;
    }
    if (node->prev != NULL && node->next != NULL) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    OSRestoreInterrupts(enabled);
    return JUKEBOX_RESULT_OK;
}

s32 jukeboxQueueTrack(char** path, JukeboxTrack* node, u32 flags, JukeboxCallback callback, u32 checkQueued) {
    s32 savedEntryNum;
    BOOL startStream;
    BOOL enabled;
    JukeboxTrack* it;

    if ((checkQueued & 1) && jukeboxQueueHead != NULL) {
        for (it = jukeboxQueueHead; it != NULL; it = it->next) {
            if (it == node) {
                return JUKEBOX_RESULT_ALREADY_QUEUED;
            }
        }
    }

    startStream = FALSE;
    savedEntryNum = g_DiskLoader.entryNum;
    g_DiskLoader.entryNum = ConvertPathToEntryNum(path);
    if (!openFileByEntryNum(path, &node->fileInfo)) {
        return JUKEBOX_RESULT_OPEN_FAILED;
    }
    g_DiskLoader.entryNum = savedEntryNum;

    enabled = OSDisableInterrupts();
    node->path = path;
    node->flags = flags;
    node->callback = callback;
    if (jukeboxQueueHead == NULL) {
        jukeboxQueueHead = node;
        jukeboxQueueTail = node;
        node->prev = NULL;
        node->next = NULL;
        if (jukeboxState == JUKEBOX_STATE_PLAYING) {
            startStream = TRUE;
        }
    } else {
        // BUG: jukeboxQueueTail is never moved to the new track, so a third track replaces the second.
        jukeboxQueueTail->next = node;
        node->prev = jukeboxQueueTail;
        jukeboxCurrentNode = node;
        node->next = NULL;
    }
    if (jukeboxCurrentNode == NULL) {
        jukeboxCurrentNode = node;
    }
    OSRestoreInterrupts(enabled);

    if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_QUEUED)) {
        node->callback(node->flags & JUKEBOX_EVENT_QUEUED);
    }

    if (startStream) {
        jukeboxState = JUKEBOX_STATE_BUSY;
        DVDPrepareStreamAsync(&jukeboxCurrentNode->fileInfo, 0, 0, jukeboxPreparedCallback);
    }
    return JUKEBOX_RESULT_OK;
}

s32 jukeboxQueueTrackUnchecked(char** path, JukeboxTrack* node, u32 flags, JukeboxCallback callback) {
    BOOL startStream = FALSE;
    s32 savedEntryNum;
    BOOL enabled;

    savedEntryNum = g_DiskLoader.entryNum;
    g_DiskLoader.entryNum = ConvertPathToEntryNum(path);
    if (!openFileByEntryNum(path, &node->fileInfo)) {
        return JUKEBOX_RESULT_OPEN_FAILED;
    }
    g_DiskLoader.entryNum = savedEntryNum;

    enabled = OSDisableInterrupts();
    node->path = path;
    node->flags = flags;
    node->callback = callback;
    if (jukeboxQueueHead == NULL) {
        jukeboxQueueHead = node;
        jukeboxQueueTail = node;
        node->prev = NULL;
        node->next = NULL;
        if (jukeboxState == JUKEBOX_STATE_PLAYING) {
            startStream = TRUE;
        }
    } else {
        // BUG: jukeboxQueueTail is never moved to the new track, so a third track replaces the second.
        jukeboxQueueTail->next = node;
        node->prev = jukeboxQueueTail;
        jukeboxCurrentNode = node;
        node->next = NULL;
    }
    if (jukeboxCurrentNode == NULL) {
        jukeboxCurrentNode = node;
    }
    OSRestoreInterrupts(enabled);

    if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_QUEUED)) {
        node->callback(node->flags & JUKEBOX_EVENT_QUEUED);
    }

    if (startStream) {
        jukeboxState = JUKEBOX_STATE_BUSY;
        DVDPrepareStreamAsync(&jukeboxCurrentNode->fileInfo, 0, 0, jukeboxPreparedCallback);
    }
    return JUKEBOX_RESULT_OK;
}

void jukeboxInit(void) {
    jukeboxState = JUKEBOX_STATE_STOPPED;
    jukeboxMode = JUKEBOX_MODE_STOP_AT_END;
    jukeboxPlayAddr = 0;
    jukeboxTriggerSamples = DEMO_VALUE(48000, 12000);
    jukeboxVolumeLeft = 0xFF;
    jukeboxCurrentNode = NULL;
    jukeboxQueueHead = NULL;
    jukeboxQueueTail = NULL;
    jukeboxVolumeRight = 0xFF;
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AIRegisterStreamCallback(jukeboxStreamCallback);
    AIResetStreamSampleCount();
    AISetStreamPlayState(0);
}

void jukeboxPrevCallback(s32 result, DVDCommandBlock* block) {
    JukeboxTrack* node;
    BOOL enabled;

    AISetStreamPlayState(0);
    enabled = OSDisableInterrupts();
    node = jukeboxCurrentNode;
    if (node != NULL && node->prev != NULL) {
        jukeboxCurrentNode = node->prev;
    }
    OSRestoreInterrupts(enabled);
    jukeboxState = JUKEBOX_STATE_STOPPED;
    jukeboxSetTransport(jukeboxStateBeforeSkip);
}

void jukeboxNextCallback(s32 result, DVDCommandBlock* block) {
    JukeboxTrack* node;
    BOOL enabled;

    AISetStreamPlayState(0);
    enabled = OSDisableInterrupts();
    node = jukeboxCurrentNode;
    if (node != NULL && node->next != NULL) {
        jukeboxCurrentNode = node->next;
    }
    OSRestoreInterrupts(enabled);
    jukeboxState = JUKEBOX_STATE_STOPPED;
    jukeboxSetTransport(jukeboxStateBeforeSkip);
}

void jukeboxStopCallback(s32 result, DVDCommandBlock* block) {
    JukeboxTrack* node;

#if VERSION >= VERSION_JP // the demos stop it when they ask for the stop
    AISetStreamPlayState(0);
#endif
    node = jukeboxCurrentNode;
    if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_STOPPED)) {
        node->callback(node->flags & JUKEBOX_EVENT_STOPPED);
    }
    jukeboxState = JUKEBOX_STATE_STOPPED;
}

void jukeboxClearQueueCallback(s32 result, DVDCommandBlock* block) {
    JukeboxTrack* node;

    AISetStreamPlayState(0);
    for (node = jukeboxQueueHead; node != NULL; node = node->next) {
        DVDClose(&node->fileInfo);
    }
    jukeboxQueueHead = NULL;
    jukeboxQueueTail = NULL;
    jukeboxCurrentNode = NULL;
    jukeboxState = JUKEBOX_STATE_STOPPED;
    if (jukeboxClearCallback != 0) {
        // Cast: jukeboxClearCallback is a u32 that holds the callback address.
        ((void (*)(void))jukeboxClearCallback)();
        jukeboxClearCallback = 0;
    }
    jukeboxState = JUKEBOX_STATE_STOPPED;
    lbl_803CC130 = 0;
}

void jukeboxStreamCallback(u32 count) {
    AISetStreamTrigger(count + jukeboxTriggerSamples);
    if (jukeboxCurrentNode != NULL) {
        DVDGetStreamPlayAddrAsync(&jukeboxPlayAddrBlock, jukeboxPlayAddrCallback);
    }
}

void jukeboxPlayAddrCallback(s32 result, DVDCommandBlock* block) {
    JukeboxTrack* node;

    jukeboxPlayAddr = result;
    if (jukeboxTrackEnded != 0) {
        node = jukeboxCurrentNode;
        jukeboxTrackEnded = 0;
        if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_ENDED)) {
            node->callback(node->flags & JUKEBOX_EVENT_ENDED);
        }
        jukeboxState = JUKEBOX_STATE_BUSY;
        switch (jukeboxMode) {
        case JUKEBOX_MODE_STOP_AT_END:
            node = jukeboxCurrentNode;
            if (node != NULL) {
                if (node->next != NULL) {
                    jukeboxCurrentNode = node->next;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    DVDPrepareStreamAsync(&jukeboxCurrentNode->fileInfo, 0, 0, jukeboxPreparedCallback);
                } else {
                    jukeboxCurrentNode = jukeboxQueueHead;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    jukeboxState = JUKEBOX_STATE_STOPPED;
                }
            }
            break;
        case JUKEBOX_MODE_LOOP_LIST:
            node = jukeboxCurrentNode;
            if (node != NULL) {
                if (node->next != NULL) {
                    jukeboxCurrentNode = node->next;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    DVDPrepareStreamAsync(&jukeboxCurrentNode->fileInfo, 0, 0, jukeboxPreparedCallback);
                } else {
                    jukeboxCurrentNode = jukeboxQueueHead;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    DVDPrepareStreamAsync(&jukeboxCurrentNode->fileInfo, 0, 0, jukeboxPreparedCallback);
                }
            }
            break;
        case JUKEBOX_MODE_REPEAT_TRACK:
            if (jukeboxCurrentNode != NULL) {
                AISetStreamVolLeft(0);
                AISetStreamVolRight(0);
                AISetStreamPlayState(0);
                DVDPrepareStreamAsync(&jukeboxCurrentNode->fileInfo, 0, 0, jukeboxPreparedCallback);
            }
            break;
        }
    } else {
        DVDGetStreamErrorStatusAsync(&jukeboxErrorStatusBlock, jukeboxErrorStatusCallback);
    }
}

void jukeboxPreparedPausedCallback(s32 result, DVDFileInfo* fileInfo) {
    JukeboxTrack* node;

    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    DVDStopStreamAtEndAsync(&jukeboxStopAtEndPausedBlock, NULL);
    node = jukeboxCurrentNode;
    jukeboxState = JUKEBOX_STATE_PAUSED;
    if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_PREPARED)) {
        node->callback(node->flags & JUKEBOX_EVENT_PREPARED);
    }
}

void jukeboxPreparedCallback(s32 result, DVDFileInfo* fileInfo) {
    JukeboxTrack* node;

    AISetStreamVolLeft(jukeboxVolumeLeft);
    AISetStreamVolRight(jukeboxVolumeRight);
    AIResetStreamSampleCount();
    AISetStreamTrigger(jukeboxTriggerSamples);
    AISetStreamPlayState(1);
    DVDStopStreamAtEndAsync(&jukeboxStopAtEndBlock, NULL);
    node = jukeboxCurrentNode;
    jukeboxState = JUKEBOX_STATE_PLAYING;
    if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_PLAYING)) {
        node->callback(node->flags & JUKEBOX_EVENT_PLAYING);
    }
}

void jukeboxErrorStatusCallback(s32 result, DVDCommandBlock* block) {
    if ((u8)result != 0) {
        return;
    }
    jukeboxTrackEnded = 1;
    jukeboxPlayAddr = 0;
}

DVDCommandBlock jukeboxStopAtEndBlock;
DVDCommandBlock jukeboxStopAtEndPausedBlock;
DVDCommandBlock jukeboxErrorStatusBlock;
DVDCommandBlock jukeboxPlayAddrBlock;
DVDCommandBlock jukeboxClearBlock;
DVDCommandBlock jukeboxStopBlock;
DVDCommandBlock jukeboxNextBlock;
DVDCommandBlock jukeboxPrevBlock;
