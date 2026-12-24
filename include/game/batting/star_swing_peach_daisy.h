#ifndef __GAME_BATTING_STAR_SWING_PEACH_DAISY_H_
#define __GAME_BATTING_STAR_SWING_PEACH_DAISY_H_

#include "mssbTypes.h"
#include "game/math/vectors.h"

// Daisy's star swing / star pitch effect: particles that spread out from the ball, close in on the
// target and scatter from it. Every pair is a {min, max} range picked from per particle; except for
// the frame and particle counts, values are multiplied by 100000.
typedef struct _DaisyStarEffectParams {
    /*0x00*/ u32 texture;
    /*0x04*/ int texIndex;
    /*0x08*/ int count;
    /*0x0C*/ int startDelay;       // frames, at most
    /*0x10*/ int frames;           // frames until the target; read as the frame Daisy's ball reappears
    /*0x14*/ int travelTime[2];    // fraction of frames
    /*0x1C*/ int spreadTime[2];    // fraction of the travel time spent spreading out
    /*0x24*/ int scatterFrames[2];
    /*0x2C*/ int fadeFrames[2];
    /*0x34*/ int size[2];
    /*0x3C*/ int elevation[2];
    /*0x44*/ int azimuth[2];
    /*0x4C*/ int radius[2];
    /*0x54*/ int spriteAngle[2];   // degrees
    /*0x5C*/ int swirlSpeed[2];    // degrees per frame around the path
    /*0x64*/ int travelRadius[2];  // scales radius on the way to the target
    /*0x6C*/ int scatterRadius[2]; // scales radius after it
    /*0x74*/ int spreadDistance[2]; // fraction of the path covered while spreading out
    /*0x7C*/ int targetOffset[2];
} DaisyStarEffectParams; // size: 0x84

void peachDaisyStarPitch_updateEffectTarget(BOOL isDaisy);
void peachDaisyStarEffect_setup(BOOL isDaisy);
#if VERSION >= VERSION_JP // not in the demos
void daisyStarSwing_end(void);
#endif
int daisyStarSwing_getReappearFrame(void);
void peachDaisyStarPitch_stepPhysics(VecXYZ* pos, VecXYZ* vel, VecXYZ* accel, BOOL applySteer);

#endif // !__GAME_BATTING_STAR_SWING_PEACH_DAISY_H_
