#ifndef __DEBUG_VIEWER_STATE_H_
#define __DEBUG_VIEWER_STATE_H_

#include "mssbTypes.h"
#include "musyx/musyx.h"

typedef union ViewerResetState {
    struct {
        u16 unk0;
        u8 unk2[10];
        u8 unkC;
    } fields;
    u8 storage[0x18];
} ViewerResetState; // mwld's common inflation gives it a 0x22D8 slot

extern ViewerResetState lbl_1_common_bss_47698;

typedef struct SndTestState {
    /*0x00*/ u8 listener[0xC];
    /*0x0C*/ SND_FVECTOR pos;
    /*0x18*/ u8 pad18[4];
    /*0x1C*/ SND_FVECTOR dir;
    /*0x28*/ SND_FVECTOR heading;
    /*0x34*/ u8 pad34[0xC];
    /*0x40*/ SND_FVECTOR up;
    /*0x4C*/ u8 pad4C[0x3C];
    /*0x88*/ f32 volume;
    /*0x8C*/ u8 pad8C[4];
    /*0x90*/ u8 emitter[0x10];
    /*0xA0*/ SND_FVECTOR emitPos;
    /*0xAC*/ SND_FVECTOR emitDir;
    /*0xB8*/ u8 padB8[4];
    /*0xBC*/ f32 emitVolume;
    /*0xC0*/ u8 padC0[0x20];
    /*0xE0*/ u8 active;
    /*0xE1*/ u8 padE1[3];
} SndTestState; // size 0xE4

typedef struct SndTestListenerParams {
    /*0x00*/ f32 frontSurround;
    /*0x04*/ f32 backSurround;
    /*0x08*/ f32 soundSpeed;
    /*0x0C*/ u8 volume;
} SndTestListenerParams; // size 0x10

typedef struct SndTestEmitterParams {
    /*0x00*/ f32 maxDis;
    /*0x04*/ f32 comp;
    /*0x08*/ f32 maxVol;
    /*0x0C*/ f32 minVol;
    /*0x10*/ u16 fxid;
} SndTestEmitterParams; // size 0x14

extern SndTestListenerParams gSndTestListenerParams;
extern SndTestEmitterParams gSndTestEmitterParams;
extern SndTestState gSndTest;
typedef union SoundTestSelection {
    struct {
        s8 loader;
        s8 unk1;
        u8 _2[0xC - 2];
        s32 unkC;
        u8 _10[0x24 - 0x10];
        s32 slots[11];
    } fields;
    s8 storage[0x21B8];
} SoundTestSelection;

extern SoundTestSelection gSndTestSelection;

#endif // !__DEBUG_VIEWER_STATE_H_
