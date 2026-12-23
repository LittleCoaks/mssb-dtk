#ifndef __EFFECTS_DUST_H_
#define __EFFECTS_DUST_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "main/model/character_model.h"

#define FIXED_POINT_SCALE 100000.0f // the particle tables hold their values times this

/* One particle burst, as spawnParticleRing, spawnParticleBurst and
 * spawnAlignedParticleBurst read it. Sizes, speeds, factors and angles (in
 * degrees) are multiplied by 100000. */
typedef struct ParticleBurstParams {
    /* 0x00 */ void* texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 scale;
    /* 0x10 */ s32 speed;
    /* 0x14 */ s32 velocityFactor;     // the velocity is multiplied by this every frame
    /* 0x18 */ s32 life;
    /* 0x1C */ s32 fadeInFrames;
    /* 0x20 */ s32 initialScaleFactor; // per frame while fading in
    /* 0x24 */ s32 finalScaleFactor;   // per frame after that
    /* 0x28 */ s32 additive;
    /* 0x2C */ s32 peakAlpha;
    /* 0x30 */ s32 tiltSpread;
    /* 0x34 */ s32 yawSpread;          // from the direction, to either side; the ring ignores this and pitch
    /* 0x38 */ s32 pitchMin;
    /* 0x3C */ s32 pitchMax;
    /* 0x40 */ u32 color;              // RGBA
    /* 0x44 */ s32 tilt;
    /* 0x48 */ s32 offset;
    /* 0x4C */ s32 offsetMode;
} ParticleBurstParams; // size 0x50

extern ParticleBurstParams* defaultDustParams;
extern void* effectTexture;

void spawnParticleRing(Vec* pos, ParticleBurstParams* params);
void spawnDust(Vec* pos);
void spawnColoredDust(Vec* pos, u8 colorIndex);

void spawnMontyMoleDust(CharacterModel* obj, int arg1, int arg2, f32 frame);
void hitByPitchEffect(CharacterModel* obj, int arg1, int colorIndex, f32 frame);

#endif // !__EFFECTS_DUST_H_
