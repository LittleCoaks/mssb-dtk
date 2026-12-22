#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "stl/math.h"
#include "main/effects/dust.h"
#include "main/frontend/mb_subfunc.h"
#include "main/model/File_0x8001b80c.h"
#include "static/UnknownHomes_Static.h"
#include "main/model/hand_items.h"
#include "main/model/File_0x800bdd74.h"

// 0x8004B284-0x8004B6EC: one translation unit by its literal pool and .data (docs/splits.md,
// 2026-11-21): the stadium-coloured foot/impact effect spawner for one actor.

/* Second effect record of each impact kind (only its texture is patched here). */
typedef struct ImpactAuxParams {
    /* 0x00 */ void* texture;
    /* 0x04 */ s32 params[20];
} ImpactAuxParams; // size 0x54

/* Burst and second-effect records of the three impact kinds: 0x32..0x34, 0x1A/0x1B and 0x30. */
ParticleBurstParams slideDustParams = { NULL, 4, 2, 80000, 30000, { 78000, 50, 5, 109000, 101000, 0, 40, 12800000, 8000000, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } };
ParticleBurstParams diveDustParams = { NULL, 4, 2, 80000, 30000, { 78000, 60, 10, 109000, 101000, 0, 40, 12800000, 8000000, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } };
ParticleBurstParams turnaroundDustParams = { NULL, 4, 2, 80000, 30000, { 78000, 60, 10, 109000, 101000, 0, 40, 12800000, 8000000, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } };
ImpactAuxParams slideGrassParams = { NULL, { 29, 15, 20, 30, 13000, 15000, -3000000, 3000000, 50000, 60000, 0, -1, 5, 10, 0, 0, 3000000, 0, 4500000, 1 } };
ImpactAuxParams diveGrassParams = { NULL, { 29, 15, 20, 30, 13000, 15000, -3000000, 3000000, 50000, 60000, 0, -1, 5, 10, 0, 0, 3000000, 0, 4500000, 1 } };
ImpactAuxParams turnaroundGrassParams = { NULL, { 29, 15, 20, 30, 13000, 15000, -3000000, 3000000, 50000, 60000, 0, -1, 5, 10, 0, 0, 3000000, 0, 4500000, 1 } };

/* Effect colours (RGB) by stadium surface (getStadiumSurface). */
u8 surfaceDustColors[13][3] = {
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
extern s16 homeSlideDustStartFrames[];
extern s16 homeSlideDustEndFrames[];
extern s16 diveThrowDustStartFrames[];
extern s16 diveThrowDustEndFrames[];
extern s16 divingCatchDustStartFrames[];
extern s16 divingCatchDustEndFrames[];
extern s16 turnaroundDustStartFrames[];
extern s16 turnaroundDustEndFrames[];
extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;
extern void spawnRotatingParticles(Vec* pos, Vec* dir, u8* cfg);
extern void spawnParticleBurst(Vec* pos, Vec* vec, void* params, s32 count);

void spawnSlideDust(u8* obj, int kind, int colorIndex, f32 frame) {
    Vec pos;
    Vec dir;
    f32 lo;
    f32 hi;
    s32 idx;
    ParticleBurstParams* burst;
    ImpactAuxParams* aux;
    s32 ch;

    if (lbl_80366158._28 == 1) {
        return;
    }

    lo = frame;
    switch (kind) {
    case 0x32:
        idx = 0;
        hi = (f32)baseSlideDustEndFrames[(s8)obj[0x252]] - frame;
        lo = frame - (f32)baseSlideDustStartFrames[(s8)obj[0x252]];
        break;
    case 0x33:
        idx = 1;
        hi = (f32)bodyCheckSlideDustEndFrames[(s8)obj[0x252]] - frame;
        lo = frame - (f32)bodyCheckSlideDustStartFrames[(s8)obj[0x252]];
        break;
    case 0x34:
        idx = 2;
        hi = (f32)homeSlideDustEndFrames[(s8)obj[0x252]] - frame;
        lo = frame - (f32)homeSlideDustStartFrames[(s8)obj[0x252]];
        break;
    case 0x1A:
        idx = 4;
        hi = (f32)diveThrowDustEndFrames[(s8)obj[0x252]] - frame;
        lo = frame - (f32)diveThrowDustStartFrames[(s8)obj[0x252]];
        break;
    case 0x1B:
        idx = 5;
        hi = (f32)divingCatchDustEndFrames[(s8)obj[0x252]] - frame;
        lo = frame - (f32)divingCatchDustStartFrames[(s8)obj[0x252]];
        break;
    case 0x30:
        idx = 6;
        hi = (f32)turnaroundDustEndFrames[(s8)obj[0x252]] - frame;
        lo = frame - (f32)turnaroundDustStartFrames[(s8)obj[0x252]];
        break;
    }

    if (lo < 0.0f || hi < 0.0f) {
        return;
    }
    dir.x = (f32)-sin(*(f32*)(obj + 0x44));
    dir.z = (f32)-cos(*(f32*)(obj + 0x44));
    dir.y = 0.0f;
    ch = findCharacterID(((s8*)obj)[0x252]);
    if (!getAnimRelatedCoordinates(((s8*)obj)[0x254], slideDustBones[ch][idx], (struct _VecXYZ*)&pos)) {
        memcpy(&pos, obj + 0x34, sizeof(Vec));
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
        burst = &diveDustParams;
        break;
    case 0x30:
        burst = &turnaroundDustParams;
        break;
    }
    aux = NULL;
    switch (kind) {
    case 0x32:
    case 0x33:
    case 0x34:
        aux = &slideGrassParams;
        break;
    case 0x1A:
    case 0x1B:
        aux = &diveGrassParams;
        break;
    case 0x30:
        aux = &turnaroundGrassParams;
        break;
    }

    burst->texture = effectTexture;
    burst->color = ((u8)surfaceDustColors[colorIndex][0] << 24) | ((u8)surfaceDustColors[colorIndex][1] << 16) |
                   ((u8)surfaceDustColors[colorIndex][2] << 8);
    aux->texture = effectTexture;
    switch (colorIndex) {
    case 1:
    case 3:
    case 7:
        spawnRotatingParticles(&pos, &dir, (u8*)aux);
        /* fall through */
    case 0:
    case 2:
    case 5:
    case 6:
    case 8:
    case 10:
    case 11:
    case 12:
        spawnParticleBurst(&pos, &dir, burst, 5);
        break;
    }
}
