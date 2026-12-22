#define SQRT2_LINKAGE static
#include "menus/records/rep_0DE0.h"
#include "menus/challenge/rep_08E8.h"
#include "main/graphics/graphic.h"
#include "game/match_setup/match_loading.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0DE0
#include "header_rep_data.h"
#include "C3/light/light.h"
#include "C3/control.h"
#include "Dolphin/OS/OSCache.h"
#include "C3/charPipeline.h"
#include "C3/control/frustum.h"
#include "Dolphin/GX/GXTransform.h"
#include "main/system/memory_stack.h"
#include "main/model/File_0x800bd478.h"
#include "main/model/File_0x800bda94.h"
#include "main/model/File_0x800bdd74.h"
#include "main/model/File_0x800bdc88.h"
#include "main/graphics/look_at.h"
#include "main/graphics/File_0x80052968.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "main/file/assets.h"

typedef struct {
    s16 frame;
    u8 _02[0x20 - 2];
} Rep0DETextureFrame;

typedef struct {
    s16 file;
    s16 row;
    E(s16, BOOL) animated;
} Rep0DEModelCell;

u8 lbl_2_bss_B2A8[0x10];
u8 lbl_2_bss_B2A5;
u8 lbl_2_bss_B2A4;
f32 lbl_2_bss_B2A0;
f32 lbl_2_bss_B29C;
u8 lbl_2_bss_B298[4];

static Rep0DEModelCell lbl_2_data_2E608[4][30] = {
    {
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
    },
    {
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
    },
    {
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 4, 0, FALSE },
        { 4, 0, FALSE },
        { 4, 0, FALSE },
        { 4, 0, FALSE },
        { 4, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
        { 0, 0, FALSE },
    },
    {
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 0, 0, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 1, 1, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 2, 2, TRUE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 3, 0, FALSE },
        { 4, 0, FALSE },
        { 4, 0, FALSE },
        { 4, 0, FALSE },
        { 4, 0, FALSE },
        { 4, 0, FALSE },
        { 4, 0, FALSE },
    },
};
static s16 lbl_2_data_2E8D8[5] = { 1, 1, 1, 10, 11 };
static s16 lbl_2_data_2E8E4[5] = { 8, 8, 8, 4, 7 };
static s16 lbl_2_data_2E8F0[5][8] = {
    { 8, 9, 10, 11, 4, 12, 6, 7 },
    { 0, 1, 2, 3, 4, 5, 6, 7 },
    { 13, 14, 15, 16, 4, 17, 6, 7 },
};
static s8 lbl_2_data_2E940[4] = { 20, 24, 25, 30 };

f32 lbl_2_data_2E944[4][6] = {
    { 1.1f, -10.47f, -0.56f, 1.1f, -9.47f, -0.52f },
    { 1.34f, -11.88f, -0.65f, 1.34f, -10.88f, -0.61f },
    { 1.25f, -11.83f, -0.7f, 1.25f, -10.83f, -0.66f },
    { 1.32f, -11.88f, -0.69f, 1.32f, -10.88f, -0.65f },
};

MatchFileDescriptor lbl_2_data_2E9A4 = { ASSET_PROP_MUSHROOM_CUP };

DrawCallbackNode lbl_2_data_2E9B4[2] = {
    { 2, fn_2_86F40 },
    { 2, fn_2_86F40 },
};

f32 lbl_2_data_2E9C4[3] = { 0.0f, 0.0f, 0.0f };
Vec lbl_2_data_2E9D0 = { 0.0f, 0.0f, 0.0f };
f32 lbl_2_data_2E9DC[3] = { -1.5707964f, 0.0f, 0.0f };
Vec lbl_2_data_2E9E8 = { 0.0f, 0.0f, 0.0f };

static inline void initLightColor(void *light, GXColor color) {
    LITInitColor(light, &color);
}

// .text:0x00087654 size:0x1D8 mapped:0x806C66E8
void fn_2_87654(void *unused, s32 start, s32 count, int animation, int skin) {
    s32 i;
    s32 bone;
    s32 frame;
    s32 file;
    s32 row;
    BOOL animated;
    s16 *frames;
    TextureData *tex;

    for (i = start; i < start + count; i++) {
        file = lbl_2_data_2E608[lbl_2_bss_33FBF5][i].file;
        row = lbl_2_data_2E608[lbl_2_bss_33FBF5][i].row;
        animated = lbl_2_data_2E608[lbl_2_bss_33FBF5][i].animated;
        animateBallRelated(hugeAnimStructPtr->actorTables[2], i, i, hugeAnimStructPtr->sources[file].layout, animation, skin);
        storeActorDrawArgs(&hugeAnimStructPtr->actorTables[2]->entries[i], 4, hugeAnimStructPtr->lights[0], hugeAnimStructPtr->lights[1],
                    hugeAnimStructPtr->lights[2], hugeAnimStructPtr->lights[3]);
        CTRLSetTranslation(&hugeAnimStructPtr->actorTables[2]->entries[i].control, 0.0f, 0.0f, 0.0f);
        CTRLSetRotation(&hugeAnimStructPtr->actorTables[2]->entries[i].control, -90.0f, 0.0f, 0.0f);
        if (animated) {
            for (bone = 0; bone < lbl_2_data_2E8D8[file]; bone++) {
                frames = lbl_2_data_2E8F0[row];
                tex = hugeAnimStructPtr->actorTables[2]->entries[i].actor->boneArray[bone]->dispObj->textureData;
                for (frame = 0; frame < lbl_2_data_2E8E4[file]; frame++) {
                    ((Rep0DETextureFrame *)tex->texturePalette)[frame + 1].frame = bone + frames[frame];
                }
            }
        }
    }
}

// .text:0x00087350 size:0x304 mapped:0x806C63E4
void fn_2_87350(void) {
    s32 i;

    fn_2_87118();
    for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
        ((Rep0DERec28 *)hugeAnimStructPtr->actorEntries)[i].pos.x = 0.0f;
        ((Rep0DERec28 *)hugeAnimStructPtr->actorEntries)[i].pos.y = 0.0f;
        ((Rep0DERec28 *)hugeAnimStructPtr->actorEntries)[i].pos.z = 0.0f;
        ((Rep0DERec28 *)hugeAnimStructPtr->actorEntries)[i].rotation.x = 0.0f;
        ((Rep0DERec28 *)hugeAnimStructPtr->actorEntries)[i].rotation.y = 0.0f;
        ((Rep0DERec28 *)hugeAnimStructPtr->actorEntries)[i].rotation.z = 0.0f;
        ((Rep0DERec28 *)hugeAnimStructPtr->actorEntries)[i].unk26 = 0;
        ((Rep0DERec28 *)hugeAnimStructPtr->actorEntries)[i].unk0 = NULL;
        hugeAnimStructPtr->actorTables[2]->entries[i].applyControl = 0;
    }
}

// .text:0x00087118 size:0x238 mapped:0x806C61AC
void fn_2_87118(void) {
    hugeAnimStructPtr->actorCount = lbl_2_data_2E940[lbl_2_bss_33FBF5];
    hugeAnimStructPtr->actorEntries = _OSAllocFromHeap(0x20, hugeAnimStructPtr->actorCount * sizeof(Rep0DERec28));
    hugeAnimStructPtr->actorTables[2] = ActorObjectInitTable(hugeAnimStructPtr->actorCount);
    fn_2_87654(NULL, 0, hugeAnimStructPtr->actorCount, 0, 0);
}

// .text:0x00087114 size:0x4 mapped:0x806C61A8
void fn_2_87114(void) {
    return;
}

// .text:0x000870D4 size:0x40 mapped:0x806C6168
void fn_2_870D4(f32 arg) {
    if (arg) {
        hugeAnimStructPtr->_307A = 3;
    } else {
        hugeAnimStructPtr->_307A = 0;
    }
}

// .text:0x00086FEC size:0xE8 mapped:0x806C6080
void fn_2_86FEC(void) {
    Mtx44 proj;
    camera_803c639c_s *cam;

    C_MTXFrustum(proj, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(proj, GX_PERSPECTIVE);
    transformMenuModelLights();
    fn_2_86470();
    fn_2_85D6C(&lbl_2_bss_1A81D4);
    cam = getCameraByMode(0);
    PSMTXCopy(lbl_2_bss_1A81D4.mtx, cam->view);
    addDrawCallback(0, &lbl_2_data_2E9B4[drawBufferIndex]);
    cam = getCameraByMode(0);
    fn_2_190DC(hugeAnimStructPtr->actorTables[2], cam->view);
}

// .text:0x00086F40 size:0xAC mapped:0x806C5FD4
void fn_2_86F40(void) {
    ActorObjectEntry *entry;
    ActorObjectTable *table;
    s32 i;

    for (i = 0; i < hugeAnimStruct.actorTables[2]->count; i++) {
        table = hugeAnimStruct.actorTables[2];
        entry = &table->entries[i];
        if (entry->actor != NULL && table->entries[i].applyControl != FALSE) {
            if (((Rep0DERec28 *)hugeAnimStruct.actorEntries)[i].unk0 != NULL) {
                ((Rep0DERec28 *)hugeAnimStruct.actorEntries)[i].unk0(i);
            }
            sknRelated(entry, getCameraByMode(0)->view);
        }
    }
}

// .text:0x00086DCC size:0x174 mapped:0x806C5E60
void fn_2_86DCC(void) {
    Mtx44 proj;

    lbl_2_bss_B2A5 = 0;
    lbl_2_bss_B2A4 = 0;
    lbl_2_bss_1A81D4.unk48.x = lbl_2_data_2E944[lbl_2_bss_33FBF5][0];
    lbl_2_bss_1A81D4.unk48.y = lbl_2_data_2E944[lbl_2_bss_33FBF5][1];
    lbl_2_bss_1A81D4.unk48.z = lbl_2_data_2E944[lbl_2_bss_33FBF5][2];
    lbl_2_bss_1A81D4.unk3C.x = lbl_2_data_2E944[lbl_2_bss_33FBF5][3];
    lbl_2_bss_1A81D4.unk3C.y = lbl_2_data_2E944[lbl_2_bss_33FBF5][4];
    lbl_2_bss_1A81D4.unk3C.z = lbl_2_data_2E944[lbl_2_bss_33FBF5][5];
    C_MTXFrustum(proj, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(proj, GX_PERSPECTIVE);
    fn_800B806C(0, -240.0f, 240.0f, -320.0f, 320.0f, -512.0f, -1.0f, 1280.0f);
    lbl_2_bss_1A81D4.unk54 = 0;
    lbl_2_bss_1A81D4.unk38 = 0.0f;
    lbl_2_bss_1A81D4.unk30 = 0xC19F;
    lbl_2_bss_1A81D4.unk32 = 0;
}

// .text:0x00086A80 size:0x34C mapped:0x806C5B14
void fn_2_86A80(void) {
    GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXColor blue = { 0x00, 0x00, 0xFF, 0xFF };
    GXColor red = { 0xFF, 0x00, 0x00, 0xFF };
    GXColor white2 = { 0xFF, 0xFF, 0xFF, 0xFF };

    LITAlloc(&hugeAnimStructPtr->lights[0]);
    LITAlloc(&hugeAnimStructPtr->lights[1]);
    LITAlloc(&hugeAnimStructPtr->lights[2]);
    LITAlloc(&hugeAnimStructPtr->lights[3]);

    LITInitAttn(hugeAnimStructPtr->lights[0], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(hugeAnimStructPtr->lights[0], 5.0f, 0.0f, 5.0f);
    LITInitDir(hugeAnimStructPtr->lights[0], 0.0f, 0.0f, 0.0f);
    initLightColor(hugeAnimStructPtr->lights[0], red);
    LITInitDir(hugeAnimStructPtr->lights[0], -5.0f, 0.0f, -5.0f);

    LITInitAttn(hugeAnimStructPtr->lights[1], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(hugeAnimStructPtr->lights[1], -5.0f, 5.0f, 0.0f);
    LITInitDir(hugeAnimStructPtr->lights[1], 0.0f, 0.0f, 0.0f);
    initLightColor(hugeAnimStructPtr->lights[1], blue);

    LITInitAttn(hugeAnimStructPtr->lights[2], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(hugeAnimStructPtr->lights[2], 0.0f, 0.0f, 5.0f);
    LITInitDir(hugeAnimStructPtr->lights[2], 0.0f, 0.0f, 0.0f);
    initLightColor(hugeAnimStructPtr->lights[2], white);

    LITInitAttn(hugeAnimStructPtr->lights[3], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(hugeAnimStructPtr->lights[3], 0.0f, 0.0f, -5.0f);
    LITInitDir(hugeAnimStructPtr->lights[3], 0.0f, 0.0f, 0.0f);
    initLightColor(hugeAnimStructPtr->lights[3], white);
}

// .text:0x00086A0C size:0x74 mapped:0x806C5AA0
void fn_2_86A0C(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        camera_803c639c_s *cam = getCameraByMode(0);
        LITXForm(hugeAnimStructPtr->lights[i], cam->view);
    }
}

// .text:0x000869B4 size:0x58 mapped:0x806C5A48
void fn_2_869B4(void) {
    s32 i;

    for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
        Rep0DERec28 *rec = &((Rep0DERec28 *)hugeAnimStructPtr->actorEntries)[i];
        rec->pos.x = 0.0f;
        rec->pos.y = 0.0f;
        rec->pos.z = 0.0f;
        rec->rotation.x = 0.0f;
        rec->rotation.y = 0.0f;
        rec->rotation.z = 0.0f;
    }
}


// .text:0x000868C8 size:0xEC mapped:0x806C595C
void fn_2_868C8(void) {
    Vec prev;
    Vec delta;
    Rep0DERec28 *rec = ((Rep0DERec28 *)hugeAnimStructPtr->actorEntries);

    memcpy(&prev, &rec->pos, sizeof(Vec));
    PSVECSubtract(&prev, &lbl_2_data_2E9D0, &delta);
    delta.x *= -1.0f;
    delta.z *= -1.0f;
    if (delta.x != 0.0f || delta.z != 0.0f) {
        lbl_2_bss_B29C = atan2Safe(delta.z, delta.x);
    }
    memcpy(&lbl_2_data_2E9D0, &rec->pos, sizeof(Vec));
    rec->pos.x = prev.x;
    rec->pos.y = prev.y;
    rec->pos.z = prev.z;
    rec->rotation.x = lbl_2_data_2E9C4[0];
    rec->rotation.y = lbl_2_bss_B29C;
    rec->rotation.z = lbl_2_data_2E9C4[2];
}

static inline void placeInGrid(s32 i, Vec *pos, s32 columns, f32 dx, f32 dz) {
    f32 x = i % columns;
    f32 z = i / columns;

    CTRLSetTranslation(&hugeAnimStructPtr->actorTables[2]->entries[i].control, pos->x + x * dx, pos->y, pos->z - z * dz);
}

// .text:0x00086470 size:0x458 mapped:0x806C5504
void fn_2_86470(void) {
    s32 i;

    for (i = 0; i < hugeAnimStructPtr->actorCount; i++) {
        Rep0DERec28 *rec = &((Rep0DERec28 *)hugeAnimStructPtr->actorEntries)[i];
        Vec pos;
        Vec delta;

        memcpy(&pos, &rec->pos, sizeof(Vec));
        PSVECSubtract(&pos, &lbl_2_data_2E9E8, &delta);
        delta.x *= -1.0f;
        delta.z *= -1.0f;
        if (delta.x != 0.0f || delta.z != 0.0f) {
            lbl_2_bss_B2A0 = atan2Safe(delta.z, delta.x);
        }
        memcpy(&lbl_2_data_2E9E8, &rec->pos, sizeof(Vec));
        rec->pos.x = pos.x;
        rec->pos.y = pos.y;
        rec->pos.z = pos.z;
        rec->rotation.x = lbl_2_data_2E9DC[0];
        rec->rotation.y = lbl_2_data_2E9DC[1];
        rec->rotation.z = lbl_2_data_2E9DC[2];

        if (lbl_2_bss_33FBF5 == 0) {
            placeInGrid(i, &pos, 5, 0.79f, 0.614f);
        } else if (lbl_2_bss_33FBF5 == 1) {
            placeInGrid(i, &pos, 6, 0.75f, 0.69f);
        } else if (lbl_2_bss_33FBF5 == 2) {
            placeInGrid(i, &pos, 5, 0.89f, 0.544f);
        } else {
            placeInGrid(i, &pos, 6, 0.742f, 0.542f);
        }

        CTRLSetRotation(&hugeAnimStructPtr->actorTables[2]->entries[i].control, RAD2DEG * lbl_2_data_2E9DC[0],
                        RAD2DEG * lbl_2_data_2E9DC[1], RAD2DEG * lbl_2_data_2E9DC[2]);
        hugeAnimStructPtr->actorTables[2]->entries[i].applyControl = lbl_2_bss_33FBF0[i];
    }
}

// .text:0x00085D6C size:0x704 mapped:0x806C4E00
void fn_2_85D6C(Rep0DEMtxBlock *self) {
    switch (lbl_2_bss_B2A5) {
    case 0:
        fn_2_8563C(self);
        break;
    case 1:
        fn_2_85AC0(self);
        break;
    case 2:
        fn_2_858A4(self);
        break;
    }
    applyYScale14Over15(self, self);
}

// .text:0x00085AC0 size:0x2AC mapped:0x806C4B54
void fn_2_85AC0(Rep0DEMtxBlock *self) {
    Mtx m1;
    Mtx m2;
    Mtx m3;
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec ang;
    Vec fwd = { 0.0f, 0.0f, 1.0f };
    f32 cosY;
    f32 sinY;
    u8 *raw = (u8 *)&g_PadInput;

    if ((g_PadInput[0].hold & INPUT_TRIGGER_Z) == 0) {
        self->unk30 -= (s8)raw[0x13];
        self->unk32 += (s8)raw[0x12];
        self->unk34 = (s8)raw[0x10] / -256.0f;
        self->unk38 = (s8)raw[0x11] / 256.0f;
        self->unk48.y += (u8)raw[0x15] / 1024.0f;
        self->unk48.y -= (u8)raw[0x14] / 1024.0f;
    }

    ang.x = self->unk30;
    ang.y = self->unk32;
    ang.z = 0.0f;
    PSVECScale(&ang, 9.58738e-5f, &ang);
    PSMTXRotRad(m1, 'X', ang.x);
    PSMTXRotRad(m2, 'Y', ang.y);
    sinY = m2[0][2];
    cosY = m2[0][0];
    PSMTXConcat(m2, m1, m3);

    PSMTXMultVec(m3, &fwd, &self->unk3C);

    self->unk48.x += self->unk38 * sinY - self->unk34 * cosY;
    self->unk48.z += self->unk38 * cosY + self->unk34 * sinY;
    self->unk3C.x += self->unk48.x;
    self->unk3C.y += self->unk48.y;
    self->unk3C.z += self->unk48.z;

    makeLookAtMatrix(self->mtx, &self->unk48, &up, &self->unk3C);
}

// .text:0x000858A4 size:0x21C mapped:0x806C4938
void fn_2_858A4(Rep0DEMtxBlock *self) {
    Mtx m1;
    Mtx m2;
    Mtx m3;
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec ang;
    Vec pos = { 0.0f, 0.0f, 1.0f };
    u8 *raw = (u8 *)&g_PadInput;

    if ((g_PadInput[0].hold & INPUT_TRIGGER_Z) == 0) {
        self->unk30 -= (s8)raw[0x13];
        self->unk32 += (s8)raw[0x12];
        self->unk38 += (s8)raw[0x11] / 256.0f;
        self->unk3C.y += (u8)raw[0x15] / 1024.0f;
        self->unk3C.y -= (u8)raw[0x14] / 1024.0f;
    }

    ang.x = self->unk30;
    ang.y = self->unk32;
    ang.z = 0.0f;
    PSVECScale(&ang, 9.58738e-5f, &ang);
    PSMTXRotRad(m1, 'X', ang.x);
    PSMTXRotRad(m2, 'Y', ang.y);
    PSMTXConcat(m1, m2, m3);

    pos.z = -self->unk38;
    PSMTXMultVec(m3, &pos, &pos);
    PSVECAdd(&pos, &self->unk3C, &self->unk48);

    PSMTXMultVec(m3, &up, &pos);
    makeLookAtMatrix(self->mtx, &self->unk48, &pos, &self->unk3C);
}

// .text:0x0008563C size:0x268 mapped:0x806C46D0
void fn_2_8563C(Rep0DEMtxBlock *self) {
    Mtx m1;
    Mtx m2;
    Mtx m3;
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec ang;
    Vec fwd = { 0.0f, 0.0f, 1.0f };
    f32 cosY;
    f32 sinY;

    self->unk30 = 0xC19F;
    self->unk32 = 0;
    self->unk34 = 0.0f;
    self->unk38 = 0.0f;

    ang.x = self->unk30;
    ang.y = self->unk32;
    ang.z = 0.0f;
    PSVECScale(&ang, 9.58738e-5f, &ang);
    PSMTXRotRad(m1, 'X', ang.x);
    PSMTXRotRad(m2, 'Y', ang.y);
    sinY = m2[0][2];
    cosY = m2[0][0];
    PSMTXConcat(m2, m1, m3);

    PSMTXMultVec(m3, &fwd, &self->unk3C);

    self->unk48.x += self->unk38 * sinY - self->unk34 * cosY;
    self->unk48.z += self->unk38 * cosY + self->unk34 * sinY;
    self->unk3C.x += self->unk48.x;
    self->unk3C.y += self->unk48.y;
    self->unk3C.z += self->unk48.z;

    self->unk48.x = lbl_2_data_2E944[lbl_2_bss_33FBF5][0];
    self->unk48.y = lbl_2_data_2E944[lbl_2_bss_33FBF5][1];
    self->unk48.z = lbl_2_data_2E944[lbl_2_bss_33FBF5][2];
    self->unk3C.x = lbl_2_data_2E944[lbl_2_bss_33FBF5][3];
    self->unk3C.y = lbl_2_data_2E944[lbl_2_bss_33FBF5][4];
    self->unk3C.z = lbl_2_data_2E944[lbl_2_bss_33FBF5][5];

    makeLookAtMatrix(self->mtx, &self->unk48, &up, &self->unk3C);
}
