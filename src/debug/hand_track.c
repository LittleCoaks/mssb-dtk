#include "debug/hand_track.h"
#include "header_rep_data.h"

MorphTrack gHandTrackRefs[5];
MorphTrackState gHandTrackSlots[0x55];
u8 gHandTrackFirstUse[2] = {TRUE, TRUE};
/* MWCC lays .bss out in reverse declaration order: 47050 must be declared last. */
static u16 gLastHandTrackDuration;
static u16 gLastHandTrackKeyCount;

// .text:0x00026C2C size:0xFC
MorphTrackState *handTrack_init(MorphTrack *src, s32 idx) {
    if (src == NULL) {
        return NULL;
    }
    if (gHandTrackFirstUse[0] != FALSE) {
        gHandTrackFirstUse[0] = FALSE;
    }
    handTrack_reset(&gHandTrackSlots[idx]);
    gHandTrackSlots[idx].track.duration = src->duration;
    gHandTrackSlots[idx].track.keyCount = src->keyCount;
    gHandTrackSlots[idx].track.keys = src->keys;
    gLastHandTrackDuration = src->duration;
    gLastHandTrackKeyCount = src->keyCount;
    return &gHandTrackSlots[idx];
}

// .text:0x00026BFC size:0x30
MorphTrack *handTrack_setRef(MorphTrack *src, s32 idx) {
    MorphTrack *ref = &gHandTrackRefs[idx];
    ref->duration = src->duration;
    ref->keyCount = src->keyCount;
    ref->keys = (MorphKey *)&src->keys; // the address of the pointer, not the keys
    return ref;
}

// .text:0x00026B7C size:0x80
void handTrack_reset(MorphTrackState *track) {
    track->time = 0.0f;
    track->speed = 1.0f;
    track->s08 = 1;
    track->trackIndex = 0;
    track->keyIndex = 0;
    track->loopsLeft = -1;
    track->b10 = 1;
    track->w14 = 0;
    track->active = 1;
    if (track != NULL) {
        track->dirtyBuffers = 3;
    }
    if (track != NULL) {
        track->newKeyBuffers = 3;
    }
}
