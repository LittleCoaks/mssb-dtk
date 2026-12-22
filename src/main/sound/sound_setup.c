#include "main/sound/File_0x80021308.h"
#include "main/sound/File_0x80021410.h"
#include "musyx/musyx.h"
#include "main/sound/File_0x800219b4.h"
#include "main/sound/sound.h"
#include "main/file/File_0x800a6304.h"
#include "main/sound/File_0x80062a94.h"
#include "Dolphin/os.h"
#include "main/system/memory_stack.h"
#include "main/system/scene_task_list.h"
#include "main/file/disk_read.h"
#include "main/file/dvd_cancel.h"
#include "main/file/dvdsys.h"
#include "static/UnknownHomes_Static.h"
#include "game/match_setup/match_loading.h"
#include "main/file/assets.h"

// 0x800211F0-0x80021AA0: the sound-setup translation unit, one unit by its .data
// order (docs/splits.md, 2026-11-21): the former File_0x80021308.c,
// File_0x80021410.c and File_0x800219b4.c plus unowned functions that have no
// C yet.

void* sndHookMalloc(u32 size);
void sndHookFree(void* addr);

MatchFileDescriptor audioFileTable[48] = {
    {ASSET_AUDIO_GROUP_30},
    {ASSET_AUDIO_GROUP_28},
    {ASSET_AUDIO_GROUP_31},
    {ASSET_AUDIO_GROUP_28_PRACTICE},
    {ASSET_AUDIO_GROUP_00},
    {ASSET_AUDIO_GROUP_27},
    {ASSET_AUDIO_GROUP_26},
    {ASSET_AUDIO_GROUP_25},
    {ASSET_AUDIO_GROUP_24},
    {ASSET_AUDIO_GROUP_23},
    {ASSET_AUDIO_GROUP_22},
    {ASSET_AUDIO_GROUP_21},
    {ASSET_AUDIO_GROUP_20},
    {ASSET_AUDIO_GROUP_19},
    {ASSET_AUDIO_GROUP_18},
    {ASSET_AUDIO_GROUP_17},
    {ASSET_AUDIO_GROUP_16},
    {ASSET_AUDIO_GROUP_15},
    {ASSET_AUDIO_GROUP_14},
    {ASSET_AUDIO_GROUP_13},
    {ASSET_AUDIO_GROUP_12},
    {ASSET_AUDIO_GROUP_11},
    {ASSET_AUDIO_GROUP_10},
    {ASSET_AUDIO_GROUP_35},
    {ASSET_AUDIO_GROUP_07},
    {ASSET_AUDIO_GROUP_09},
    {ASSET_AUDIO_GROUP_33},
    {ASSET_AUDIO_GROUP_34},
    {ASSET_AUDIO_GROUP_08},
    {ASSET_AUDIO_GROUP_48},
    {ASSET_AUDIO_GROUP_46},
    {ASSET_AUDIO_GROUP_39},
    {ASSET_AUDIO_GROUP_47},
    {ASSET_AUDIO_GROUP_50},
    {ASSET_AUDIO_GROUP_37},
    {ASSET_AUDIO_GROUP_36},
    {ASSET_AUDIO_GROUP_38},
    {ASSET_AUDIO_GROUP_32},
    {ASSET_AUDIO_GROUP_49},
    {ASSET_AUDIO_GROUP_42},
    {ASSET_AUDIO_GROUP_43},
    {ASSET_AUDIO_GROUP_44},
    {ASSET_AUDIO_GROUP_52},
    {ASSET_AUDIO_GROUP_02},
    {ASSET_AUDIO_GROUP_01},
    {ASSET_AUDIO_GROUP_06},
    {ASSET_AUDIO_GROUP_51},
    {ASSET_AUDIO_GROUP_53},
};

AudioFileDescriptors audioFileDescriptors = {
    {0},
    {0},
    {0},
    {0},
    {0},
    0,
    0x7F,
    0x7F,
    {0x7F, 0x7F, 0x7F},
    OS_SOUND_MODE_STEREO,
    1,
    TRUE,
};

u8 menuFxVolumes[0x10] = {0x46, 0x6E, 0x6E, 0x6E, 0x7F, 0x7F, 0x64, 0x64, 0x5A, 0x50, 0x64, 0x6E, 0x50};

SndConfig gameSndConfig = {64, 48, 16, 1, 1, 0x800000};

u32 lbl_800EFBC0[10] = {200000, 10000, 50000, 100000, 0, 80000, 127, 0, 120, 0};

SND_HOOKS sndHooks = {sndHookMalloc, sndHookFree};

u8 musyxHeapBuffer[0x21BE0];
u8 unused_sndMarkerBuffer[0x4000];
u8 sndHeapBuffer[0x40000];
void* sndHeapCursor;

/* Header of a loaded audio group file: four offsets (relocated to pointers once loaded)
 * that sndPushGroup takes. */
typedef struct AudioGroupHeader {
    /* 0x00 */ void* projectData;
    /* 0x04 */ u32 _04;
    /* 0x08 */ void* sampleDir;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ void* pool;
    /* 0x14 */ u32 _14;
    /* 0x18 */ void* samples;
} AudioGroupHeader;

/* Request handed to queueFileLoad (the ARAM load queue) for one audio group file. */
typedef struct AudioGroupRequest {
    /* 0x00 */ u32 fileIndex;
    /* 0x04 */ void (*onLoaded)(struct AudioGroupRequest*);
    /* 0x08 */ u8* status; // u16 at +0x10 is set to 1 when the file is ready
} AudioGroupRequest;

extern u32 sndPushGroup(void* prjData, s32 groupId, void* samples, void* sdir, void* pool);
extern BOOL queueFileLoad(void* src, void* dest, s32 kind, u32 param, void (*callback)(void*, void*, void*), void* key);

static inline void relocateAudioGroup(AudioGroupHeader* h) {
    h->projectData = (u8*)h->projectData + (u32)h;
    h->sampleDir = (u8*)h->sampleDir + (u32)h;
    h->pool = (u8*)h->pool + (u32)h;
    h->samples = (u8*)h->samples + (u32)h;
}

u8 getFxReverbLevel(void) {
    return lbl_800EFBC0[6];
}

void saveSoundSettings(void) {
    inningSetting._pad_23[0] = audioFileDescriptors.enableMusic;
    inningSetting._pad_23[1] = audioFileDescriptors.soundMode;
}

void setSoundOutputMode(u8 mode) {
    audioFileDescriptors.soundModeSetting = mode ? mode : 1;
    audioFileDescriptors.soundMode = mode;
    sndOutputMode(mode);
    OSSetSoundMode(audioFileDescriptors.soundMode != OS_SOUND_MODE_MONO);
}

void restoreSoundOutputMode(u8 mode) {
    audioFileDescriptors.soundModeSetting = mode ? mode : 1;
    if (OSGetSoundMode() == OS_SOUND_MODE_MONO) {
        mode = SND_OUTPUTMODE_MONO;
    } else if (mode != SND_OUTPUTMODE_SURROUND) {
        mode = SND_OUTPUTMODE_STEREO;
    }
    audioFileDescriptors.soundMode = mode;
    sndOutputMode(mode);
}

void initSoundHooksAndEffects(void) {
    sndHeapCursor = sndHeapBuffer;
    sndSetHooks(&sndHooks);
    audioFileDescriptors.reverb.tempDisableFX = FALSE;
    audioFileDescriptors.reverb.time = 2.0f;
    audioFileDescriptors.reverb.preDelay = 0.1f;
    audioFileDescriptors.reverb.damping = 0.5f;
    audioFileDescriptors.reverb.coloration = 1.0f;
    audioFileDescriptors.reverb.crosstalk = 0.0f;
    audioFileDescriptors.reverb.mix = 0.8f;
    sndAuxCallbackPrepareReverbHI(&audioFileDescriptors.reverb);
    audioFileDescriptors.chorus.baseDelay = 5;
    audioFileDescriptors.chorus.variation = 0;
    audioFileDescriptors.chorus.period = 500;
    sndAuxCallbackPrepareChorus(&audioFileDescriptors.chorus);
    sndSetAuxProcessingCallbacks(SND_STUDIO_DEFAULT, sndAuxCallbackReverbHI, &audioFileDescriptors.reverb, 0xFF, 0,
                                 sndAuxCallbackChorus, &audioFileDescriptors.chorus, 0xFF, 0);
}

void sndHookFree(void* addr) {
}

void* sndHookMalloc(u32 size) {
    void* block = sndHeapCursor;

    sndHeapCursor = (u8*)block + ((size + 0x1F) & ~0x1F);
    return block;
}

static inline BOOL popSoundGroup(void) {
    if (sndPopGroup() == FALSE) {
        return FALSE;
    }
    audioFileDescriptors.pushedGroupCount--;
    return TRUE;
}

BOOL popAllButCommonSoundGroup(void) {
    s8 i;

    for (i = (s8)audioFileDescriptors.pushedGroupCount - 1; i > 0; i--) {
        if (!popSoundGroup()) {
            return FALSE;
        }
    }
    return TRUE;
}

void freeAudioFile(s32 index) {
    freeMemoryBlock(audioFileDescriptors.files[index]);
}

BOOL popSoundGroupChecked(void) {
    return popSoundGroup();
}

BOOL pushSoundGroup(s32 groupId, AudioGroupHeader* header) {
    if (!sndPushGroup(header->projectData, groupId, header->samples, header->sampleDir, header->pool)) {
        return FALSE;
    }
    audioFileDescriptors.pushedGroupIds[audioFileDescriptors.pushedGroupCount++] = groupId;
    return TRUE;
}

BOOL pushCommonSoundGroup(void) {
    AudioGroupHeader* header = audioFileDescriptors.files[0];

    if (sndPushGroup(header->projectData, 0x1E, header->samples, header->sampleDir, header->pool)) {
        audioFileDescriptors.pushedGroupIds[audioFileDescriptors.pushedGroupCount++] = 0x1E;
    }
    return FALSE;
}

void onAudioGroupLoaded(void* src, void* dest, AudioGroupRequest* request);

void requestAudioGroupLoad(AudioGroupRequest* request) {
    *(u16*)(request->status + 0x10) = 0;
    queueFileLoad(&audioFileTable[request->fileIndex], NULL, 1, 0, (void (*)(void*, void*, void*))onAudioGroupLoaded, request);
}

void onAudioGroupLoaded(void* src, void* dest, AudioGroupRequest* request) {
    AudioGroupHeader** slot = (AudioGroupHeader**)audioFileDescriptors.files + request->fileIndex;

    *slot = dest;
    relocateAudioGroup(*slot);
    request->onLoaded(request);
    resizeMemoryBlock(*slot, (u8*)(*slot)->samples - (u8*)*slot);
    *(u16*)(request->status + 0x10) = 1;
}

/* The scene task that loads one audio group file and pushes its sound groups. */
typedef struct AudioLoaderTask {
    /* 0x00 */ u8 _00[0x0C];
    /* 0x0C */ DrawingSceneStruct* parent;
    /* 0x10 */ u8 _10[4];
    /* 0x14 */ s32 (*pushGroups)(u8* step); // returns 0 once every group is pushed
    /* 0x18 */ u8 state;                    // AUDIO_LOAD
    /* 0x19 */ u8 fileIndex;                // into audioFileTable
    /* 0x1A */ u8 pushStep;
} AudioLoaderTask;

typedef enum _AUDIO_LOAD {
    AUDIO_LOAD_START = 0,
    AUDIO_LOAD_WAIT = 1,
    AUDIO_LOAD_PUSH = 2,
} AUDIO_LOAD;

void audioFileLoaderTask(void);

void startAudioFileLoaderTask(u8 fileIndex, void* callback) {
    AudioLoaderTask* task = (AudioLoaderTask*)insertSceneTask(audioFileLoaderTask, 1);

    task->state = AUDIO_LOAD_START;
    task->fileIndex = fileIndex;
    task->pushGroups = callback;
    currentDrawingItem->state = 0;
}

void audioFileLoaderTask(void) {
    AudioLoaderTask* task = (AudioLoaderTask*)currentDrawingItem;
    AudioGroupHeader* header;
    AudioGroupHeader** slot;

    switch (task->state) {
    case AUDIO_LOAD_START:
        if (task->fileIndex == 1) {
            if (audioFileDescriptors._399[0] != 0) {
                audioFileDescriptors.files[task->fileIndex] = ARAMTransfer(&audioFileTable[task->fileIndex], 0, 3, 0xB44000);
            } else {
                audioFileDescriptors.files[task->fileIndex] = ARAMTransfer(&audioFileTable[task->fileIndex], 0, 1, 0);
            }
        } else {
            audioFileDescriptors.files[task->fileIndex] = ARAMTransfer(&audioFileTable[task->fileIndex], 0, 1, 0);
        }
        task->state = AUDIO_LOAD_WAIT;
        break;
    case AUDIO_LOAD_WAIT:
        if (g_DiskLoader.loadStatus.bytes[1] != 1) {
            break;
        }
        if (gDataDecompressorValues.ShouldWriteDataFlag != 0) {
            break;
        }
        header = audioFileDescriptors.files[task->fileIndex];
        relocateAudioGroup(header);
        task->state = AUDIO_LOAD_PUSH;
        task->pushStep = 0;
        /* fall through */
    case AUDIO_LOAD_PUSH:
        if (task->pushGroups(&task->pushStep) == 0) {
            slot = (AudioGroupHeader**)&audioFileDescriptors.files[task->fileIndex];
            resizeMemoryBlock(*slot, (u8*)(*slot)->samples - (u8*)*slot);
            task->parent->state = 1;
            removeCurrentDrawingItem();
        }
        break;
    }
}

void trimAudioGroupToSamples(AudioGroupHeader** slot) {
    resizeMemoryBlock(*slot, (u8*)(*slot)->samples - (u8*)*slot);
}

void relocateAudioGroupHeader(AudioGroupHeader* header) {
    relocateAudioGroup(header);
}


void f_initSound(void) {
    u8 mode;

    *(u32*)unused_sndMarkerBuffer = 0xABF16D9C;
    unused_sndMarkerBuffer[0] = 'S';
    unused_sndMarkerBuffer[1] = 'N';
    unused_sndMarkerBuffer[2] = 'D';
    unused_sndMarkerBuffer[3] = '@';
    initSound(&gameSndConfig, NULL, musyxHeapBuffer, sizeof(musyxHeapBuffer));
    jukeboxInit();
    initAramStack();
    mode = OSGetSoundMode();
    audioFileDescriptors.soundModeSetting = mode == OS_SOUND_MODE_MONO ? 1 : mode;
    audioFileDescriptors.soundMode = mode;
    sndOutputMode(mode);
    OSSetSoundMode(audioFileDescriptors.soundMode != OS_SOUND_MODE_MONO);
    sndVolume(audioFileDescriptors.musicVolume, 0, SND_MUSIC_VOLGROUPS);
    sndVolume(audioFileDescriptors.fxVolume, 0, SND_FX_VOLGROUPS);
}
