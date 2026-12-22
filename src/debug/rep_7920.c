#include "debug/rep_7920.h"
#include "header_rep_data.h"

HandTrackRef gHandTrackRefs[5];
HandTrack gHandTrackSlots[0x55];
u8 gHandTrackFirstUse[2] = {TRUE, TRUE};
/* MWCC lays .bss out in reverse declaration order: 47050 must be declared last. */
static u16 gLastHandTrackDuration;
static u16 gLastHandTrackKeyCount;

// .text:0x00026C2C size:0xFC
HandTrack *handTrack_init(HandTrackSource *src, s32 idx) {
    if (src == NULL) {
        return NULL;
    }
    if (gHandTrackFirstUse[0] != FALSE) {
        gHandTrackFirstUse[0] = FALSE;
    }
    handTrack_reset(&gHandTrackSlots[idx]);
    gHandTrackSlots[idx].duration = src->duration;
    gHandTrackSlots[idx].keyCount = src->keyCount;
    gHandTrackSlots[idx].keys = src->keys;
    gLastHandTrackDuration = src->duration;
    gLastHandTrackKeyCount = src->keyCount;
    return &gHandTrackSlots[idx];
}

// .text:0x00026BFC size:0x30
HandTrackRef *handTrack_setRef(HandTrackSource *src, s32 idx) {
    HandTrackRef *ref = &gHandTrackRefs[idx];
    ref->duration = src->duration;
    ref->keyCount = src->keyCount;
    ref->keys = &src->keys;
    return ref;
}

// .text:0x00026B7C size:0x80
void handTrack_reset(HandTrack *track) {
    track->frame = 0.0f;
    track->speed = 1.0f;
    track->_08 = 1;
    track->_0A = 0;
    track->keyIndex = 0;
    track->loopsLeft = -1;
    track->_10 = 1;
    track->_14 = 0;
    track->active = 1;
    if (track != NULL) {
        track->frameChanged = 3;
    }
    if (track != NULL) {
        track->keyChanged = 3;
    }
}
