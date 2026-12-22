#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "main/effects/dust.h"
#include "main/effects/particle_effects.h"
#include "main/model/File_0x8001b80c.h"

// 0x8004C5F8-0x8004C9FC: one translation unit by its literal pool and .data (docs/splits.md,
// 2026-11-21): the stadium-coloured footstep dust of one actor.

/* Dust for a walking step, a running step and the first frame of a run (obj+0x27A set). */
ParticleBurstParams walkDustParams = { NULL, 4, 4, 40000, 10000, 10000, 60, 15, 110000, 102000, 0, 40, 12800000, 1000000, 0, 0, 0xFFFFFF00, 0, 75000, 0 };
ParticleBurstParams runDustParams = { NULL, 4, 7, 64999, 10000, 10000, 60, 15, 110000, 101000, 0, 40, 12800000, 3000000, 0, 0, 0xFFFFFF00, 0, 75000, 0 };
ParticleBurstParams runStartDustParams = { NULL, 4, 3, 64999, 0, 10000, 30, 5, 129999, 104999, 0, 60, 12800000, 6000000, 0, 0, 0xFFFFFF00, 0, 75000, 0 };
/* Grass thrown up by a walking and a running step, on grass only. */
RotatingParticleParams walkGrassParams = { NULL, 29, 10, { 10, 12 }, { 15000, 20000 }, { -3000000, 3000000 }, { 35000, 40000 }, 500, 0xFFFFFFFF, 5, 10, 0, { 0, 3000000 }, { 0, 4500000 }, 1 };
RotatingParticleParams runGrassParams = { NULL, 29, 15, { 10, 20 }, { 20000, 21000 }, { -3000000, 3000000 }, { 40000, 45000 }, 500, 0xFFFFFFFF, 5, 10, 0, { 1000000, 3000000 }, { 1000000, 4500000 }, 1 };

extern u8 surfaceDustColors[][3];
extern u8 drawBufferIndex;
extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;

extern f32 particleSin(s32 angle);
extern f32 particleCos(s32 angle);
extern void spawnRotatingParticles(Vec* pos, Vec* dir, RotatingParticleParams* params);
extern void spawnParticleBurst(Vec* pos, Vec* dir, ParticleBurstParams* params, s32 groupType);

#define SLIDE_COLOR(idx) \
    (((u8)surfaceDustColors[idx][0] << 24) | ((u8)surfaceDustColors[idx][1] << 16) | ((u8)surfaceDustColors[idx][2] << 8))

#define SLIDE_ANGLE(obj) ((s32)(0.5f + (1024.0f * *(f32*)((obj) + 0x44)) / 3.1415927f))

void spawnFootstepDust(u8* obj, int unused, u32 colorIndex) {
    Vec dir;
    Vec pos;
    ParticleBurstParams* burst;
    RotatingParticleParams* grass;
    int side;

    if (lbl_80366158._28 == 1) {
        return;
    }

    dir.x = particleCos(SLIDE_ANGLE(obj));
    dir.z = particleSin(SLIDE_ANGLE(obj));
    dir.y = 0.0f;
    side = obj[0x276] & 1;

    switch (colorIndex) {
    case 1:
    case 3:
    case 7:
        if (side) {
            grass = &runGrassParams;
            burst = obj[0x27A] != 0 ? &runStartDustParams : &runDustParams;
            burst->texture = effectTexture;
            burst->color = SLIDE_COLOR(colorIndex);
        } else {
            grass = &walkGrassParams;
        }
        grass->texture = effectTexture;
        if (side && obj[0x27A] != 0) {
            obj[0x27A] = 0;
            if (drawBufferIndex != 0) {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x1E, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                spawnParticleBurst(&pos, &dir, burst, 5);
            } else {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x22, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                spawnParticleBurst(&pos, &dir, burst, 5);
            }
        }
        if ((obj[0x276] & 0xA) == 2) {
            getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x1E, (struct _VecXYZ*)&pos);
            pos.y = 0.0f;
            if (side && obj[0x27A] == 0) {
                spawnParticleBurst(&pos, &dir, burst, 5);
            }
            spawnRotatingParticles(&pos, &dir, grass);
        }
        if ((obj[0x276] & 0x14) == 4) {
            getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x22, (struct _VecXYZ*)&pos);
            pos.y = 0.0f;
            if (side && obj[0x27A] == 0) {
                spawnParticleBurst(&pos, &dir, burst, 5);
            }
            spawnRotatingParticles(&pos, &dir, grass);
        }
        break;
    case 4:
    case 9:
        break;
    case 0:
    case 2:
    case 5:
    case 6:
    case 8:
    case 10:
    case 11:
    case 12:
        if (!side) {
            burst = &walkDustParams;
        } else if (obj[0x27A] != 0) {
            burst = &runStartDustParams;
        } else {
            burst = &runDustParams;
        }
        burst->texture = effectTexture;
        burst->color = SLIDE_COLOR(colorIndex);
        if (side && obj[0x27A] != 0) {
            obj[0x27A] = 0;
            if (drawBufferIndex != 0) {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x1E, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                spawnParticleBurst(&pos, &dir, burst, 5);
            } else {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x22, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                spawnParticleBurst(&pos, &dir, burst, 5);
            }
        } else {
            if ((obj[0x276] & 0xA) == 2) {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x1E, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                spawnParticleBurst(&pos, &dir, burst, 5);
            }
            if ((obj[0x276] & 0x14) == 4) {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x22, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                spawnParticleBurst(&pos, &dir, burst, 5);
            }
        }
        break;
    }
}
