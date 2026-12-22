#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "main/effects/dust.h"
#include "main/model/File_0x8001b80c.h"

// 0x8004C5F8-0x8004C9FC: one translation unit by its literal pool and .data (docs/splits.md,
// 2026-11-21): the stadium-coloured landing/slide effect spawner for one actor.

/* Second effect record of a slide (only its texture is patched here). */
typedef struct SlideAuxParams {
    /* 0x00 */ void* texture;
    /* 0x04 */ s32 params[20];
} SlideAuxParams; // size 0x54

/* Burst records: [0] the plain landing, [1] the slide, [2] the first frame of a slide (obj+0x27A set). */
ParticleBurstParams lbl_800FC890 = { NULL, 4, 4, 40000, 10000, { 10000, 60, 15, 110000, 102000, 0, 40, 12800000, 1000000, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } };
ParticleBurstParams lbl_800FC8E0 = { NULL, 4, 7, 64999, 10000, { 10000, 60, 15, 110000, 101000, 0, 40, 12800000, 3000000, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } };
ParticleBurstParams lbl_800FC930 = { NULL, 4, 3, 64999, 0, { 10000, 30, 5, 129999, 104999, 0, 60, 12800000, 6000000, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } };
/* Second-effect records for the plain landing and the slide. */
SlideAuxParams lbl_800FC980 = { NULL, { 29, 10, 10, 12, 15000, 20000, -3000000, 3000000, 35000, 40000, 500, -1, 5, 10, 0, 0, 3000000, 0, 4500000, 1 } };
SlideAuxParams lbl_800FC9D4 = { NULL, { 29, 15, 10, 20, 20000, 21000, -3000000, 3000000, 40000, 45000, 500, -1, 5, 10, 0, 1000000, 3000000, 1000000, 4500000, 1 } };

extern u8 lbl_800FC0FC[][3];
extern u8 drawBufferIndex;
extern struct {
    u8 _00[0x28];
    u8 _28;
} g_System;

extern f32 particleSin(s32 angle);
extern f32 particleCos(s32 angle);
extern void fn_8002955C(Vec* pos, Vec* dir, void* params);
extern void fn_80030D88(Vec* pos, Vec* vec, void* params, s32 count);

#define SLIDE_COLOR(idx) \
    (((u8)lbl_800FC0FC[idx][0] << 24) | ((u8)lbl_800FC0FC[idx][1] << 16) | ((u8)lbl_800FC0FC[idx][2] << 8))

#define SLIDE_ANGLE(obj) ((s32)(0.5f + (1024.0f * *(f32*)((obj) + 0x44)) / 3.1415927f))

void fn_8004C5F8(u8* obj, int unused, u32 colorIndex) {
    Vec dir;
    Vec pos;
    ParticleBurstParams* burst;
    u32* aux;
    int side;

    if (g_System._28 == 1) {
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
            aux = (u32*)&lbl_800FC9D4.texture;
            burst = obj[0x27A] != 0 ? &lbl_800FC930 : &lbl_800FC8E0;
            burst->texture = lbl_803CBD0C;
            burst->color = SLIDE_COLOR(colorIndex);
        } else {
            aux = (u32*)&lbl_800FC980.texture;
        }
        *aux = (u32)lbl_803CBD0C;
        if (side && obj[0x27A] != 0) {
            obj[0x27A] = 0;
            if (drawBufferIndex != 0) {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x1E, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                fn_80030D88(&pos, &dir, burst, 5);
            } else {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x22, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                fn_80030D88(&pos, &dir, burst, 5);
            }
        }
        if ((obj[0x276] & 0xA) == 2) {
            getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x1E, (struct _VecXYZ*)&pos);
            pos.y = 0.0f;
            if (side && obj[0x27A] == 0) {
                fn_80030D88(&pos, &dir, burst, 5);
            }
            fn_8002955C(&pos, &dir, aux);
        }
        if ((obj[0x276] & 0x14) == 4) {
            getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x22, (struct _VecXYZ*)&pos);
            pos.y = 0.0f;
            if (side && obj[0x27A] == 0) {
                fn_80030D88(&pos, &dir, burst, 5);
            }
            fn_8002955C(&pos, &dir, aux);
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
            burst = &lbl_800FC890;
        } else if (obj[0x27A] != 0) {
            burst = &lbl_800FC930;
        } else {
            burst = &lbl_800FC8E0;
        }
        burst->texture = lbl_803CBD0C;
        burst->color = SLIDE_COLOR(colorIndex);
        if (side && obj[0x27A] != 0) {
            obj[0x27A] = 0;
            if (drawBufferIndex != 0) {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x1E, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                fn_80030D88(&pos, &dir, burst, 5);
            } else {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x22, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                fn_80030D88(&pos, &dir, burst, 5);
            }
        } else {
            if ((obj[0x276] & 0xA) == 2) {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x1E, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                fn_80030D88(&pos, &dir, burst, 5);
            }
            if ((obj[0x276] & 0x14) == 4) {
                getAnimRelatedCoordinates(((s8*)obj)[0x254], 0x22, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                fn_80030D88(&pos, &dir, burst, 5);
            }
        }
        break;
    }
}
