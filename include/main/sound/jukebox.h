#ifndef __SOUND_JUKEBOX_H_
#define __SOUND_JUKEBOX_H_

#include "mssbTypes.h"
#include "main/sound/File_0x800a8cbc.h"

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
u16 jukeboxGetVolume(void);
BOOL jukeboxTryCmd(s32 cmd);
extern JukeboxTrack jukeboxWork[16]; // one per stream

#endif // !__SOUND_JUKEBOX_H_
