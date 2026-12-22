#ifndef __SOUND_JUKEBOX_H_
#define __SOUND_JUKEBOX_H_

#include "mssbTypes.h"
#include "main/sound/File_0x800a8cbc.h"

s32 jukeboxQueueTrackUnchecked(char** path, JukeboxTrack* node, u32 flags, JukeboxCallback callback);
s32 jukeboxRemoveTrack(JukeboxTrack* node);
void jukeboxClearQueue(u32 callback);
void jukeboxSetMode(u32 mode);
u32 jukeboxGetMode(void);
u32 jukeboxGetState(void);
JukeboxTrack* jukeboxGetCurrent(void);
void jukeboxSetVolume(u8 left, u8 right);
u16 jukeboxGetVolume(void);
BOOL jukeboxTryCmd(s32 cmd);
extern JukeboxTrack jukeboxWork[16]; // one per stream

#endif // !__SOUND_JUKEBOX_H_
