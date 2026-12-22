#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "C3/control.h"
#include "main/effects/dust.h"
#include "main/model/File_0x8001b728.h"

// 0x8004BEB0-0x8004C094: one translation unit by its literal pool and .data (docs/splits.md,
// 2026-11-21): the stadium dust/impact effect fired in a per-character frame window; sibling of
// effects/foot_effect.

typedef struct EffectOffset {
    s32 x;
    s32 y;
    s32 z;
} EffectOffset; // fixed point, divided by 100000

extern s16 lbl_800FBCA8[];
extern s16 lbl_800FBD14[];
extern struct {
    u8 _00[0x28];
    u8 _28;
} g_System;
extern void fn_80030D88(Vec* pos, Vec* vec, void* params, s32 count);

ParticleBurstParams lbl_800FC398 = {
    NULL, 7, 3, 100000, 30000, { 10000, 12, 8, 110000, 50000, 0, 60, 4500000, 20000000, 0, 2000000 }, 0xFFFFFF00, { 0, 75000, 0 },
};
ParticleBurstParams lbl_800FC3E8 = {
    NULL, 7, 10, 18000, 20000, { 60000, 12, 6, 109000, 101000, 0, 60, 4500000, 9400000, -1000000, 4500000 }, 0xFFFFFF00, { 0, 75000, 0 },
};
ParticleBurstParams lbl_800FC438 = {
    NULL, 4, 1, 60000, 10000, { 50000, 30, 8, 104000, 105999, 0, 90, 12800000, 10000000, 1000000, 6000000 }, 0x3C3C3C00, { 0, 75000, 0 },
};
ParticleBurstParams* lbl_800FC488[3] = { &lbl_800FC398, &lbl_800FC3E8, &lbl_800FC438 };

__declspec(section ".data") struct {
    EffectOffset offset[54];
    s32 _pad;
} lbl_800FC494 = { 0 };

void fn_8004BEB0(u8* obj, f32 frame) {
    Control ctrl;
    Mtx m;
    Vec offset;
    Vec dir;
    s32 character;
    EffectOffset* entry;
    void* texture;

    if (g_System._28 == 1) {
        return;
    }
    character = ((s8*)obj)[0x252];
    if (frame < (f32)lbl_800FBCA8[character] || frame > (f32)lbl_800FBD14[character]) {
        return;
    }
    offset.x = (f32)lbl_800FC494.offset[character].x / 100000.0f;
    entry = &lbl_800FC494.offset[((s8*)obj)[0x252]];
    offset.y = (f32)entry->y / 100000.0f;
    offset.z = (f32)entry->z / 100000.0f;
    getAnimationCollisionOffset(((s8*)obj)[0x254], 4, &offset);
    ctrl.type = 0;
    CTRLSetRotation(&ctrl, *(f32*)(obj + 0x40), *(f32*)(obj + 0x44), *(f32*)(obj + 0x48));
    CTRLBuildMatrix(&ctrl, m);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVec(m, &dir, &dir);
    texture = lbl_803CBD0C;
    lbl_800FC488[2]->texture = texture;
    lbl_800FC488[1]->texture = texture;
    lbl_800FC488[0]->texture = texture;
    fn_80030D88(&offset, &dir, lbl_800FC488[0], 5);
    fn_80030D88(&offset, &dir, lbl_800FC488[1], 5);
    fn_80030D88(&offset, &dir, lbl_800FC488[2], 5);
}
