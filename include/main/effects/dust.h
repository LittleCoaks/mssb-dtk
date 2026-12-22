#ifndef __EFFECTS_DUST_H_
#define __EFFECTS_DUST_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

/* One 0x50-byte particle-burst record, as spawnParticleRing consumes it. The
 * defaults live in a .data table (defaultDustParamsData) reached through defaultDustParams. */
typedef struct ParticleBurstParams {
    /* 0x00 */ void* texture;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14[11];
    /* 0x40 */ u32 color;       // RGBA
    /* 0x44 */ s32 _44[3];
} ParticleBurstParams; // size 0x50

extern ParticleBurstParams* defaultDustParams;
extern void* effectTexture;

void spawnParticleRing(Vec* pos, ParticleBurstParams* params);
void spawnDust(Vec* pos);
void spawnColoredDust(Vec* pos, u8 colorIndex);

#endif // !__EFFECTS_DUST_H_
