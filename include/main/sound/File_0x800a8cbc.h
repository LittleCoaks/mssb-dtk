#ifndef __SOUND_FILE_0X800A8CBC_H_
#define __SOUND_FILE_0X800A8CBC_H_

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

#endif // !__SOUND_FILE_0X800A8CBC_H_
