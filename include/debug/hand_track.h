#ifndef __UNUSED_REL_HAND_TRACK_H_
#define __UNUSED_REL_HAND_TRACK_H_

#include "mssbTypes.h"
#include "main/model/morph_tracks.h"

void handTrack_reset(MorphTrackState *track);
MorphTrack *handTrack_setRef(MorphTrack *src, s32 idx);
MorphTrackState *handTrack_init(MorphTrack *src, s32 idx);

#endif // !__UNUSED_REL_HAND_TRACK_H_
