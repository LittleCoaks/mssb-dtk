#ifndef __GAME_PITCHING_PERFECT_PITCH_GFX_H_
#define __GAME_PITCHING_PERFECT_PITCH_GFX_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

// Effect state passed to perfectPitchTrail_draw.
typedef struct _PerfectPitchTrail {
    /*0x00*/ u8 _00[0x8];
    /*0x08*/ Vec pos;
    /*0x14*/ Quaternion rot;
    /*0x24*/ u32 frame;
} PerfectPitchTrail;

void perfectPitchTrail_stopAll(void);
void perfectPitchTrail_draw(PerfectPitchTrail* trail);
void perfectPitchTrail_update(void);
void perfectPitchGraphicsRelated(void);
void pitcherCharge_start(int actorIndex, int starType);
void queueStarPitchEffect(int actorIndex, u8 pitch, int frame);
void pitcherCharge_end(int actorIndex, BOOL immediate);
void pitcherCharge_update(int actorIndex, int frame, f32 charge);

#endif // !__GAME_PITCHING_PERFECT_PITCH_GFX_H_
