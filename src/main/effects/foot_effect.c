#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "stl/math.h"
#include "main/effects/dust.h"
#include "main/effects/File_0x8004ad54.h"
#include "main/model/character_model.h"
#include "main/effects/particle_effects.h"
#include "main/frontend/mb_subfunc.h"
#include "main/model/File_0x8001b80c.h"
#include "static/UnknownHomes_Static.h"
#include "main/model/hand_items.h"
#include "main/model/File_0x800bdd74.h"

// 0x8004B284-0x8004B6EC: one translation unit by its literal pool and .data (docs/splits.md,
// 2026-11-21): the stadium-coloured dust of an actor that slides, dives or turns around.

/* Dust, and grass on grass surfaces, for animations 0x32..0x34 (slides), 0x1A/0x1B (dives) and 0x30
 * (turnaround). */
ParticleBurstParams slideDustParams = { NULL, 4, 2, 80000, 30000, 78000, 50, 5, 109000, 101000, 0, 40, 12800000, 8000000, 0, 0, 0xFFFFFF00, 0, 75000, 0 };
ParticleBurstParams slidingCatchDustParams = { NULL, 4, 2, 80000, 30000, 78000, 60, 10, 109000, 101000, 0, 40, 12800000, 8000000, 0, 0, 0xFFFFFF00, 0, 75000, 0 };
ParticleBurstParams skidDustParams = { NULL, 4, 2, 80000, 30000, 78000, 60, 10, 109000, 101000, 0, 40, 12800000, 8000000, 0, 0, 0xFFFFFF00, 0, 75000, 0 };
RotatingParticleParams slideGrassParams = { NULL, 29, 15, { 20, 30 }, { 13000, 15000 }, { -3000000, 3000000 }, { 50000, 60000 }, 0, 0xFFFFFFFF, 5, 10, 0, { 0, 3000000 }, { 0, 4500000 }, 1 };
RotatingParticleParams slidingCatchGrassParams = { NULL, 29, 15, { 20, 30 }, { 13000, 15000 }, { -3000000, 3000000 }, { 50000, 60000 }, 0, 0xFFFFFFFF, 5, 10, 0, { 0, 3000000 }, { 0, 4500000 }, 1 };
RotatingParticleParams skidGrassParams = { NULL, 29, 15, { 20, 30 }, { 13000, 15000 }, { -3000000, 3000000 }, { 50000, 60000 }, 0, 0xFFFFFFFF, 5, 10, 0, { 0, 3000000 }, { 0, 4500000 }, 1 };

/* Effect colours (RGB) by stadium surface (getStadiumSurface). */
u8 surfaceDustColors[SURFACE_COUNT][3] = {
    { 255, 182, 100 }, { 255, 204, 147 }, { 220, 170, 136 }, { 255, 204, 147 }, { 220, 170, 136 },
    { 128, 128, 128 }, { 255, 204, 147 }, { 255, 204, 147 }, { 152, 134, 109 }, { 152, 134, 109 },
    { 255, 226, 172 }, { 255, 232, 151 }, { 200, 210, 220 },
};

/* Animation node of the effect, by character and window slot (0..2 and 4..6). */
u16 slideDustBones[32][7] = {
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
    { 34, 4, 34, 4, 4, 4, 34 },
};

extern s16 baseSlideDustStartFrames[];
extern s16 baseSlideDustEndFrames[];
extern s16 bodyCheckSlideDustStartFrames[];
extern s16 bodyCheckSlideDustEndFrames[];
extern s16 homeOrBackSlideDustStartFrames[];
extern s16 homeOrBackSlideDustEndFrames[];
extern s16 slidingCatchThrowDustStartFrames[];
extern s16 slidingCatchThrowDustEndFrames[];
extern s16 slidingCatchDustStartFrames[];
extern s16 slidingCatchDustEndFrames[];
extern s16 skidDustStartFrames[];
extern s16 skidDustEndFrames[];
extern struct {
    u8 _00[0x28];
    u8 _28;
} g_System;
extern void spawnRotatingParticles(Vec* pos, Vec* dir, RotatingParticleParams* params);
extern void spawnParticleBurst(Vec* pos, Vec* dir, ParticleBurstParams* params, s32 groupType);

void spawnSlideDust(CharacterModel* obj, int kind, int surface, f32 frame) {
    Vec pos;
    Vec dir;
    f32 lo;
    f32 hi;
    s32 idx;
    ParticleBurstParams* burst;
    RotatingParticleParams* grass;
    s32 ch;

    if (g_System._28 == 1) {
        return;
    }

    lo = frame;
    switch (kind) {
    case 0x32:
        idx = 0;
        hi = (f32)baseSlideDustEndFrames[obj->charId] - frame;
        lo = frame - (f32)baseSlideDustStartFrames[obj->charId];
        break;
    case 0x33:
        idx = 1;
        hi = (f32)bodyCheckSlideDustEndFrames[obj->charId] - frame;
        lo = frame - (f32)bodyCheckSlideDustStartFrames[obj->charId];
        break;
    case 0x34:
        idx = 2;
        hi = (f32)homeOrBackSlideDustEndFrames[obj->charId] - frame;
        lo = frame - (f32)homeOrBackSlideDustStartFrames[obj->charId];
        break;
    case 0x1A:
        idx = 4;
        hi = (f32)slidingCatchThrowDustEndFrames[obj->charId] - frame;
        lo = frame - (f32)slidingCatchThrowDustStartFrames[obj->charId];
        break;
    case 0x1B:
        idx = 5;
        hi = (f32)slidingCatchDustEndFrames[obj->charId] - frame;
        lo = frame - (f32)slidingCatchDustStartFrames[obj->charId];
        break;
    case 0x30:
        idx = 6;
        hi = (f32)skidDustEndFrames[obj->charId] - frame;
        lo = frame - (f32)skidDustStartFrames[obj->charId];
        break;
    }

    if (lo < 0.0f || hi < 0.0f) {
        return;
    }
    dir.x = (f32)-sin(obj->rotation.y);
    dir.z = (f32)-cos(obj->rotation.y);
    dir.y = 0.0f;
    ch = findCharacterID(obj->charId);
    if (!getAnimRelatedCoordinates(obj->objIndex, slideDustBones[ch][idx], (struct _VecXYZ*)&pos)) {
        memcpy(&pos, &obj->pos, sizeof(Vec));
    }

    burst = NULL;
    switch (kind) {
    case 0x32:
    case 0x33:
    case 0x34:
        burst = &slideDustParams;
        break;
    case 0x1A:
    case 0x1B:
        burst = &slidingCatchDustParams;
        break;
    case 0x30:
        burst = &skidDustParams;
        break;
    }
    grass = NULL;
    switch (kind) {
    case 0x32:
    case 0x33:
    case 0x34:
        grass = &slideGrassParams;
        break;
    case 0x1A:
    case 0x1B:
        grass = &slidingCatchGrassParams;
        break;
    case 0x30:
        grass = &skidGrassParams;
        break;
    }

    burst->texture = effectTexture;
    burst->color = ((u8)surfaceDustColors[surface][0] << 24) | ((u8)surfaceDustColors[surface][1] << 16) |
                   ((u8)surfaceDustColors[surface][2] << 8);
    grass->texture = effectTexture;
    switch (surface) {
    case SURFACE_MARIO_GRASS:
    case SURFACE_PEACH_GRASS:
    case SURFACE_YOSHI_GRASS:
        spawnRotatingParticles(&pos, &dir, grass);
        /* fall through */
    case SURFACE_MARIO_GROUND:
    case SURFACE_PEACH_GROUND:
    case SURFACE_CASTLE:
    case SURFACE_YOSHI_GROUND:
    case SURFACE_DK_GROUND:
    case SURFACE_WARIO_GROUND:
    case SURFACE_WARIO_GRASS:
    case SURFACE_TOY_FIELD:
        spawnParticleBurst(&pos, &dir, burst, 5);
        break;
    }
}
