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
    /*0x00*/ SND_LISTENER listener;
    /*0x90*/ SND_EMITTER emitter;
    /*0xE0*/ E(u8, BOOL) active; // the listener and the emitter have been added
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
