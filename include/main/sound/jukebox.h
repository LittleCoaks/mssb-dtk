#ifndef __SOUND_JUKEBOX_H_
#define __SOUND_JUKEBOX_H_

#include "mssbTypes.h"
#include "Dolphin/dvd.h"

/* Event bits of JukeboxTrack.flags: the callback is invoked with the bit when the
 * matching event happens and its bit is set. */
#define JUKEBOX_EVENT_PLAYING  0x01
#define JUKEBOX_EVENT_STOPPED  0x02
#define JUKEBOX_EVENT_PAUSED   0x04
#define JUKEBOX_EVENT_QUEUED   0x08
#define JUKEBOX_EVENT_ENDED    0x10
#define JUKEBOX_EVENT_PREPARED 0x20

typedef void (*JukeboxCallback)(u32 event);

/* Node in the queue of files waiting to be streamed from disc. */
typedef struct JukeboxTrack {
    /* 0x00 */ struct JukeboxTrack* prev;
    /* 0x04 */ struct JukeboxTrack* next;
    /* 0x08 */ u32 flags;
    /* 0x0C */ JukeboxCallback callback; // called with the event bit when that bit is set in flags
    /* 0x10 */ DVDFileInfo fileInfo;
    /* 0x4C */ char** path;
} JukeboxTrack;

s32 jukeboxQueueTrack(char** path, JukeboxTrack* node, u32 flags, JukeboxCallback callback, u32 checkQueued);

/* Commands taken by jukeboxCmd (the public entry). */
enum {
    JUKEBOX_CMD_PLAY = 1,
    JUKEBOX_CMD_PAUSE = 2,
    JUKEBOX_CMD_STOP = 3,
    JUKEBOX_CMD_NEXT = 4,
    JUKEBOX_CMD_PREVIOUS = 5,
};

/* Results of jukeboxQueueTrack and jukeboxRemoveTrack. OK is 0. */
enum {
    JUKEBOX_RESULT_OK = 0,
    JUKEBOX_RESULT_OPEN_FAILED = 1,
    JUKEBOX_RESULT_IS_CURRENT = 2,
    JUKEBOX_RESULT_ALREADY_QUEUED = 0x100,
};

/* What happens when a track ends (jukeboxMode). */
enum JUKEBOX_MODE {
    JUKEBOX_MODE_STOP_AT_END,
    JUKEBOX_MODE_LOOP_LIST,
    JUKEBOX_MODE_REPEAT_TRACK,
};

s32 jukeboxQueueTrackUnchecked(char** path, JukeboxTrack* node, u32 flags, JukeboxCallback callback);
s32 jukeboxRemoveTrack(JukeboxTrack* node);
void jukeboxClearQueue(u32 callback);
void jukeboxSetMode(E(u32, JUKEBOX_MODE) mode);
E(u32, JUKEBOX_MODE) jukeboxGetMode(void);
u32 jukeboxGetState(void);
JukeboxTrack* jukeboxGetCurrent(void);
void jukeboxSetVolume(u8 left, u8 right);
#if VERSION < VERSION_JP // only the demos have this one
void jukeboxNext(void);
#endif
u16 jukeboxGetVolume(void);
BOOL jukeboxTryCmd(s32 cmd);
extern JukeboxTrack jukeboxWork[16]; // one per stream

/* ---- audio file / stream tables ------------------------------------------
 * audioFileTable (0x800EF508): 16 bytes per audio file index, handed to
 * ARAMTransfer by audioFileLoaderTask (0x80021758); index 4 is the
 * Dictionary's set. audioFileDescriptors (0x800EF808): descriptor pointer per
 * file at +4 + index*4 (so file 4 is at 0x800EF81C, the group id
 * pushDictionaryAudioGroup pushes), then u8 enableMusic at +0x398.
 * streamDescriptors (0x800E87B4): 16 bytes per DTK stream id
 * {char* path; u32 size; u32; u32 size}, resolved through the disc FST at
 * runtime by playStream (0x8006877C), which works in jukeboxWork
 * (0x8034E478, 0x50 bytes per stream id). jukeboxCmd(4) cancels the DVD
 * stream; jukeboxInit halts AI streaming. */
typedef struct StreamDescriptor {
    /* 0x00 */ const char* path;
    /* 0x04 */ u32 size;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 sizeC;
} StreamDescriptor; // size 0x10

extern StreamDescriptor streamDescriptors[15];   // 0x800E87B4, 0xF0 bytes

void jukeboxCmd(u32 cmd);
void jukeboxInit(void);

#endif // !__SOUND_JUKEBOX_H_
