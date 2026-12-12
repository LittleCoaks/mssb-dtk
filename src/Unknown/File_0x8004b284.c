#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "stl/math.h"
#include "Unknown/File_0x8004c094.h"
#include "Unknown/mb_subfunc.h"
#include "Unknown/File_0x8001b80c.h"
#include "static/UnknownHomes_Static.h"
#include "Unknown/File_0x8004b7f4.h"
#include "Unknown/File_0x800bdd74.h"

// 0x8004B284-0x8004B6EC: one translation unit by its literal pool and .data (docs/splits.md,
// 2026-11-21): the stadium-coloured foot/impact effect spawner for one actor.

/* Second effect record of each impact kind (only its texture is patched here). */
typedef struct ImpactAuxParams {
    /* 0x00 */ void* texture;
    /* 0x04 */ s32 params[20];
} ImpactAuxParams; // size 0x54

/* Burst and second-effect records of the three impact kinds: 0x32..0x34, 0x1A/0x1B and 0x30. */
ParticleBurstParams lbl_800FBF10 = { NULL, 4, 2, 80000, 30000, { 78000, 50, 5, 109000, 101000, 0, 40, 12800000, 8000000, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } };
ParticleBurstParams lbl_800FBF60 = { NULL, 4, 2, 80000, 30000, { 78000, 60, 10, 109000, 101000, 0, 40, 12800000, 8000000, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } };
ParticleBurstParams lbl_800FBFB0 = { NULL, 4, 2, 80000, 30000, { 78000, 60, 10, 109000, 101000, 0, 40, 12800000, 8000000, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } };
ImpactAuxParams lbl_800FC000 = { NULL, { 29, 15, 20, 30, 13000, 15000, -3000000, 3000000, 50000, 60000, 0, -1, 5, 10, 0, 0, 3000000, 0, 4500000, 1 } };
ImpactAuxParams lbl_800FC054 = { NULL, { 29, 15, 20, 30, 13000, 15000, -3000000, 3000000, 50000, 60000, 0, -1, 5, 10, 0, 0, 3000000, 0, 4500000, 1 } };
ImpactAuxParams lbl_800FC0A8 = { NULL, { 29, 15, 20, 30, 13000, 15000, -3000000, 3000000, 50000, 60000, 0, -1, 5, 10, 0, 0, 3000000, 0, 4500000, 1 } };

/* Effect colours (RGB) by stadium surface (stadiumCollisionRelated). */
u8 lbl_800FC0FC[13][3] = {
    { 255, 182, 100 }, { 255, 204, 147 }, { 220, 170, 136 }, { 255, 204, 147 }, { 220, 170, 136 },
    { 128, 128, 128 }, { 255, 204, 147 }, { 255, 204, 147 }, { 152, 134, 109 }, { 152, 134, 109 },
    { 255, 226, 172 }, { 255, 232, 151 }, { 200, 210, 220 },
};

/* Animation node of the effect, by character and window slot (0..2 and 4..6). */
u16 lbl_800FC124[32][7] = {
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

extern s16 lbl_800FB798[];
extern s16 lbl_800FB804[];
extern s16 lbl_800FB870[];
extern s16 lbl_800FB8DC[];
extern s16 lbl_800FB948[];
extern s16 lbl_800FB9B4[];
extern s16 lbl_800FBA20[];
extern s16 lbl_800FBA8C[];
extern s16 lbl_800FBAF8[];
extern s16 lbl_800FBB64[];
extern s16 lbl_800FBBD0[];
extern s16 lbl_800FBC3C[];
extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;
extern void fn_8002955C(Vec* pos, Vec* dir, u8* cfg);
extern void fn_80030D88(Vec* pos, Vec* vec, void* params, s32 count);

void fn_8004B284(u8* obj, int kind, int colorIndex, f32 frame) {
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
        hi = (f32)lbl_800FB804[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FB798[(s8)obj[0x252]];
        break;
    case 0x33:
        idx = 1;
        hi = (f32)lbl_800FB8DC[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FB870[(s8)obj[0x252]];
        break;
    case 0x34:
        idx = 2;
        hi = (f32)lbl_800FB9B4[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FB948[(s8)obj[0x252]];
        break;
    case 0x1A:
        idx = 4;
        hi = (f32)lbl_800FBA8C[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FBA20[(s8)obj[0x252]];
        break;
    case 0x1B:
        idx = 5;
        hi = (f32)lbl_800FBB64[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FBAF8[(s8)obj[0x252]];
        break;
    case 0x30:
        idx = 6;
        hi = (f32)lbl_800FBC3C[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FBBD0[(s8)obj[0x252]];
        break;
    }

    if (lo < 0.0f || hi < 0.0f) {
        return;
    }
    dir.x = (f32)-sin(*(f32*)(obj + 0x44));
    dir.z = (f32)-cos(*(f32*)(obj + 0x44));
    dir.y = 0.0f;
    ch = findCharacterID(((s8*)obj)[0x252]);
    if (!getAnimRelatedCoordinates(((s8*)obj)[0x254], lbl_800FC124[ch][idx], (struct _VecXYZ*)&pos)) {
        memcpy(&pos, obj + 0x34, sizeof(Vec));
    }

    burst = NULL;
    switch (kind) {
    case 0x32:
    case 0x33:
    case 0x34:
        burst = &lbl_800FBF10;
        break;
    case 0x1A:
    case 0x1B:
        burst = &lbl_800FBF60;
        break;
    case 0x30:
        burst = &lbl_800FBFB0;
        break;
    }
    aux = NULL;
    switch (kind) {
    case 0x32:
    case 0x33:
    case 0x34:
        aux = &lbl_800FC000;
        break;
    case 0x1A:
    case 0x1B:
        aux = &lbl_800FC054;
        break;
    case 0x30:
        aux = &lbl_800FC0A8;
        break;
    }

    burst->texture = lbl_803CBD0C;
    burst->color = ((u8)lbl_800FC0FC[colorIndex][0] << 24) | ((u8)lbl_800FC0FC[colorIndex][1] << 16) |
                   ((u8)lbl_800FC0FC[colorIndex][2] << 8);
    aux->texture = lbl_803CBD0C;
    switch (colorIndex) {
    case 1:
    case 3:
    case 7:
        fn_8002955C(&pos, &dir, (u8*)aux);
        /* fall through */
    case 0:
    case 2:
    case 5:
    case 6:
    case 8:
    case 10:
    case 11:
    case 12:
        fn_80030D88(&pos, &dir, burst, 5);
        break;
    }
}
