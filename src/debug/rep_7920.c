#include "debug/rep_7920.h"
#include "header_rep_data.h"

RepRef gHandTrackRefs[5];
RepSlot gHandTrackSlots[0x55];
u8 gHandTrackFirstUse[2] = {TRUE, TRUE};
/* MWCC lays .bss out in reverse declaration order: 47050 must be declared last. */
static u16 gLastHandTrackDuration;
static u16 gLastHandTrackKeyCount;

// .text:0x00026C2C size:0xFC
RepSlot *handTrack_init(RepSrc *src, s32 idx) {
    if (src == NULL) {
        return NULL;
    }
    if (gHandTrackFirstUse[0] != FALSE) {
        gHandTrackFirstUse[0] = FALSE;
    }
    handTrack_reset(&gHandTrackSlots[idx]);
    gHandTrackSlots[idx].a = src->a;
    gHandTrackSlots[idx].b = src->b;
    gHandTrackSlots[idx].c = src->c;
    gLastHandTrackDuration = src->a;
    gLastHandTrackKeyCount = src->b;
    return &gHandTrackSlots[idx];
}

// .text:0x00026BFC size:0x30
RepRef *handTrack_setRef(RepSrc *src, s32 idx) {
    RepRef *ref = &gHandTrackRefs[idx];
    ref->a = src->a;
    ref->b = src->b;
    ref->next = &src->c;
    return ref;
}

// .text:0x00026B7C size:0x80
void handTrack_reset(RepSlot *slot) {
    slot->x = 0.0f;
    slot->y = 1.0f;
    slot->unk8 = 1;
    slot->unkA = 0;
    slot->unkC = 0;
    slot->unkE = -1;
    slot->unk10 = 1;
    slot->unk14 = 0;
    slot->flags.flagA = 1;
    if (slot != NULL) {
        slot->flags.flagB = 3;
    }
    if (slot != NULL) {
        slot->flags.flagC = 3;
    }
}
