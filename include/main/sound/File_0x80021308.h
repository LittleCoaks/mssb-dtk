#ifndef __SOUND_FILE_0X80021308_H_
#define __SOUND_FILE_0X80021308_H_

#include "mssbTypes.h"
#include "main/system/scene_task_list.h"

void initSoundHooksAndEffects(void);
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
    /* 0x08 */ DrawingSceneStruct* task; // its state is set to 1 when the file is ready
} AudioGroupRequest;

BOOL pushSoundGroup(s32 groupId, AudioGroupHeader* header);
BOOL pushCommonSoundGroup(void);
BOOL popSoundGroupChecked(void);
void requestAudioGroupLoad(AudioGroupRequest* request);
void startAudioFileLoaderTask(u8 fileIndex, void* callback);
void freeAudioFile(s32 index);
void trimAudioGroupToSamples(AudioGroupHeader** slot);
void relocateAudioGroupHeader(AudioGroupHeader* header);
void setSoundOutputMode(u8 mode);
void restoreSoundOutputMode(u8 mode);
void saveSoundSettings(void);
u8 getFxReverbLevel(void);

#endif // !__SOUND_FILE_0X80021308_H_
