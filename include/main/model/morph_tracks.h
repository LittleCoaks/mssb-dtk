#ifndef __MAIN_MODEL_MORPH_TRACKS_H_
#define __MAIN_MODEL_MORPH_TRACKS_H_

#include "mssbTypes.h"

typedef struct ActorBindSubTarget {
    /* 0x00 */ u32 value;
    /* 0x04 */ u16 count;
    /* 0x06 */ u8 unk06[0xA];
} ActorBindSubTarget; // size 0x10

/* Head of a vertex array: its address and number of elements. */
typedef struct ActorBindArray {
    /* 0x00 */ u32 value;
    /* 0x04 */ u16 count;
} ActorBindArray;

typedef struct ActorBindTargets {
    /* 0x00 */ ActorBindArray* a;
    /* 0x04 */ ActorBindArray* b;
    /* 0x08 */ ActorBindSubTarget* c;
    /* 0x0C */ ActorBindArray* d;
} ActorBindTargets;

typedef struct ActorBindEntry {
    /* 0x00 */ ActorBindTargets* targets;
    /* 0x04 */ u32 unk04;
} ActorBindEntry;

typedef struct ActorBindNode {
    /* 0x00 */ u8 unk00[0x30];
    /* 0x30 */ u32 value;
    /* 0x34 */ u8 unk34[0xE];
    /* 0x42 */ u16 count;
} ActorBindNode; // size 0x44

typedef struct ActorBindExtra {
    /* 0x00 */ u8 unk00[0x8];
    /* 0x08 */ u32* ptrA;
    /* 0x0C */ u32* ptrB;
    /* 0x10 */ ActorBindNode* nodes;
} ActorBindExtra;

typedef struct ActorBindSkeleton {
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ ActorBindEntry* entries;
} ActorBindSkeleton;

typedef struct ActorBindData {
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ ActorBindSkeleton* skeleton;
    /* 0x14 */ u8 unk14[0x7C - 0x14];
    /* 0x7C */ ActorBindExtra* extra;
} ActorBindData;

typedef struct ActorBindActor {
    /* 0x00 */ ActorBindData* data;
} ActorBindActor;

/* The array a bind track or morph entry writes: ActorBindTrack.type and ActMorphEntry.kind.
 * 4 to 7 are targets->c[kind - 4]. */
typedef enum BIND_TARGET {
    BIND_TARGET_NODE = 0,
    BIND_TARGET_A = 1,  /* the extra data when the track's subType is 6 or the entry has 6 components */
    BIND_TARGET_D = 2,
    BIND_TARGET_B = 3,
    BIND_TARGET_C = 4,
} BIND_TARGET;
/* ActMorphRecord.kind: 3 is RGBA4 colour, whose 4-bit channels blend one by one. */
typedef enum MORPH_RECORD_KIND {
    MORPH_RECORD_KIND_RGBA4 = 3,
} MORPH_RECORD_KIND;

typedef struct ActorBindTrack {
    /* 0x00 */ u16 index;
    /* 0x02 */ u8 flag : 1;
    /* 0x02 */ E(u8, BIND_TARGET) type : 7;
    /* 0x03 */ u8 subType : 4;
    /* 0x03 */ u8 unk03 : 4;
    /* 0x04 */ u32* ptr;
    /* 0x08 */ u32 value;
    /* 0x0C */ u32 unk0C;
} ActorBindTrack; // size 0x10

typedef struct MorphFile {
    /* 0x00 */ u32 unk00;
    /* 0x04 */ u16 numTracks;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ u32 unk08;
    /* 0x0C */ ActorBindTrack* tracks;
    /* 0x10 */ ActorBindActor* actor;
} MorphFile;

void bindMorphTracksToActor(void* file, void* actor);

typedef struct RelocEntry {
    /*0x00*/ u8 _00[0xC];
    /*0x0C*/ u32 value0C;
} RelocEntry; // size 0x10

typedef struct RelocSub {
    /*0x00*/ u8 _00[8];
    /*0x08*/ void* ptr08;
    /*0x0C*/ u32 links[1];
} RelocSub;

typedef struct RelocSeq {
    /*0x00*/ u16 linkCount;
    /*0x02*/ u16 subCount;
    /*0x04*/ u32 subStride;
    /*0x08*/ RelocSub* subs;
} RelocSeq; // size 0x0C

typedef struct RelocFile {
    /*0x00*/ u8 _00[2];
    /*0x02*/ u16 seqCount;
    /*0x04*/ u16 entryCount;
    /*0x06*/ u8 _06[2];
    /*0x08*/ RelocSeq* seqs;
    /*0x0C*/ RelocEntry* entries;
    /*0x10*/ u32 _10;
} RelocFile;

/* One keyframe of an MorphTrack track: 12-bit time, flags, blend weight
 * in percent and the key data slot to use. */
typedef struct MorphKey {
    /* 0x00 */ u16 hasWeight : 1;
    /* 0x00 */ u16 hold : 1;
    /* 0x00 */ u16 override : 1;
    /* 0x00 */ u16 unk0 : 1;
    /* 0x00 */ u16 time : 12;
    /* 0x02 */ u8 weight;
    /* 0x03 */ u8 slot;
} MorphKey;

typedef struct EffectTrack {
    /*0x00*/ u16 duration;
    /*0x02*/ u16 keyCount;
    /*0x04*/ MorphKey keys[1];
} EffectTrack;

typedef struct MorphFileHeader {
    /*0x00*/ u32 trackCount;
    /*0x04*/ EffectTrack** tracks;
    /*0x08*/ s8** categories;
    /*0x0C*/ u32 categoryCount;
} MorphFileHeader;

typedef struct MorphTrack {
    /*0x00*/ u16 duration;
    /*0x02*/ u16 keyCount;
    /*0x04*/ MorphKey* keys;
} MorphTrack;

typedef struct MorphTrackState {
    /*0x00*/ f32 time;
    /*0x04*/ f32 speed; // added to time each step
    /*0x08*/ s16 s08;
    /*0x0A*/ u16 trackIndex;
    /*0x0C*/ u16 keyIndex;
    /*0x0E*/ s16 loopsLeft; // negative: forever
    /*0x10*/ u8 b10;
    /*0x11*/ u8 active : 1;
    /*0x11*/ u8 dirtyBuffers : 2;  // draw buffers still to be written
    /*0x11*/ u8 newKeyBuffers : 2; // the same, set only when the key changed
    /*0x11*/ u8 flagTail : 3;
    /*0x12*/ u8 _12[2];
    /*0x14*/ u32 w14;
    /*0x18*/ MorphTrack track; // getHandTrackFlags, advanceMorphTrack and applyMorphTrack read (&track)[trackIndex]
} MorphTrackState; // size 0x20

typedef struct MorphEffect {
    /*0x00*/ MorphFileHeader* header;
    /*0x04*/ EffectTrack** tracks;
    /*0x08*/ s8** categories;
    /*0x0C*/ MorphTrackState ctl;
    /*0x2C*/ void* file;
    /*0x30*/ s8* seqTables[10];
    /*0x58*/ s8 cur;
    /*0x59*/ u8 enabled;
} MorphEffect;

/* A run of elements [start, start + count) in a morph target buffer; a list
 * ends at count == 0. */
typedef struct ActMorphSpan {
    /* 0x00 */ u16 start;
    /* 0x02 */ u16 count;
} ActMorphSpan;

/* One morph record: per-key source data for the spans it covers. */
typedef struct ActMorphRecord {
    /* 0x00 */ u8 unk00[4];
    /* 0x04 */ u8 id;
    /* 0x05 */ u8 gated : 1;
    /* 0x05 */ E(u8, MORPH_RECORD_KIND) kind : 7;
    /* 0x06 */ u8 comps;        // components per element
    /* 0x07 */ u8 elemSize;     // bytes per component
    /* 0x08 */ ActMorphSpan* spans;
    /* 0x0C */ void* keyData[1]; // one source buffer per key slot
} ActMorphRecord;

typedef struct ActMorphGroup {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 recordCount;
    /* 0x04 */ u32 recordStride;
    /* 0x08 */ ActMorphRecord* records;
} ActMorphGroup; // size 0xC

/* Destination of a record: the actor's vertex/normal/colour/... buffer. */
typedef struct ActMorphEntry {
    /* 0x00 */ u16 index;
    /* 0x02 */ u8 select : 1;   // which of buf[] is written
    /* 0x02 */ E(u8, BIND_TARGET) kind : 7; // 0 node, 1 a, 2 d, 3 b, 4..7 c[kind - 4]
    /* 0x03 */ u8 comps : 4;    // components per element
    /* 0x03 */ u8 compSize : 4; // bytes per component
    /* 0x04 */ void** current;  // the model's pointer to this buffer (ActorBindTrack.ptr); only the demos use it here
    /* 0x08 */ void* buf[2];
} ActMorphEntry; // size 0x10

typedef struct ActMorphSet {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 groupCount;
    /* 0x04 */ u16 entryCount;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ ActMorphGroup* groups;
    /* 0x0C */ ActMorphEntry* entries;
} ActMorphSet;

void relocateMorphFile(void* file);
void selectMorphTrack(void* effect, int arg1, int arg2);
s32 advanceMorphTrack(void* p);
void applyMorphTrack(void* actorp, void* setp, void* ctlp, s32 slot);
void bindMorphFile(void* file, void* effect);
void fn_80026130(void);

#endif // !__MAIN_MODEL_MORPH_TRACKS_H_
