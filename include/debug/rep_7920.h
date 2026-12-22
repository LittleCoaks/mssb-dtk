#ifndef __UNUSED_REL_REP_7920_H_
#define __UNUSED_REL_REP_7920_H_

#include "mssbTypes.h"

typedef struct HandTrackSource {
    /*0x00*/ u16 duration;
    /*0x02*/ u16 keyCount;
    /*0x04*/ u32 *keys;
} HandTrackSource;

typedef struct HandTrackRef {
    /*0x00*/ u16 duration;
    /*0x02*/ u16 keyCount;
    /*0x04*/ void *keys; // points at HandTrackSource.keys, not at the keys
} HandTrackRef;

/* Playback of one hand track. Same layout as MorphTrackState (main/model/actor_util.h), whose
 * advanceMorphTrack advances it. */
typedef struct HandTrack {
    /*0x00*/ f32 frame;
    /*0x04*/ f32 speed;
    /*0x08*/ u16 _08;
    /*0x0A*/ s16 _0A;
    /*0x0C*/ u16 keyIndex;
    /*0x0E*/ s16 loopsLeft; // -1: forever
    /*0x10*/ u8 _10;
    /*0x11*/ u8 active : 1;
    /*0x11*/ u8 frameChanged : 2; // one bit per draw buffer
    /*0x11*/ u8 keyChanged : 2;
    /*0x14*/ u32 _14;
    /*0x18*/ u16 duration;
    /*0x1A*/ u16 keyCount;
    /*0x1C*/ u32 *keys;
} HandTrack; // size: 0x20

void handTrack_reset(HandTrack *track);
HandTrackRef *handTrack_setRef(HandTrackSource *src, s32 idx);
HandTrack *handTrack_init(HandTrackSource *src, s32 idx);

#endif // !__UNUSED_REL_REP_7920_H_
