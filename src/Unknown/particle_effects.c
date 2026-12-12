#include "Unknown/particle_effects.h"
#include "Unknown/sub.h"
#include "Dolphin/mtx.h"
#include <string.h>
#include "Dolphin/GX/GXTexture.h"
#include "Dolphin/GX/GXTev.h"
#include "Dolphin/GX/GXPixel.h"
#include <math.h>
#include "Unknown/File_0x800b0a14.h"

extern struct {
    /*0x00*/ Mtx mtx;
    /*0x30*/ u8 _30[0x38];
} graphicRelatedStructMaybe;

extern Vec lbl_80180010[4];

extern f32 maybeCosineArray[];
extern Mtx lbl_8017FFE0;
extern Vec lbl_80180010[4];
extern u8 lbl_803CBC84[8];
extern void* lbl_803CBC74;
extern u8 lbl_8017EC00[];
extern u8 lbl_80366158[];
extern char lbl_800E688C[];
extern f32 lbl_803CC5F0;
extern f32 lbl_803CC5F4;
extern f32 lbl_803CC650;
extern s32 lbl_803CB800;
extern s32 lbl_803CB808;
extern f32 lbl_803CB7FC;
extern s32 lbl_803CB7F8;
extern f32 lbl_803CB804;
extern f32 lbl_803CB80C;
f32 fn_800335BC(s32 angle);
f32 fn_800335EC(s32 angle);
void* fn_80031F34(void* head, s32 count);
void fn_80030D88(s32 arg0, s32 arg1, u8* arg2, s32 id);
void fn_800332B8(Vec* in, Vec* out, f32 lo1, f32 hi1, f32 lo2, f32 hi2);
void fn_800118AC(void* a, void* b);
void fn_800C07BC(void* base, void* scratch, int count, int size, s32 (*cmp)(const f32*, const f32*));
void* _OSAllocFromHeap(s32 alignment, s32 size);
void fn_800ACFB0(void* block);
void OSReport(const char* message, ...);
s32 fn_80032038(const f32* a, const f32* b);
u8 fn_8002AC68(u8* group, u8* item);
u8 fn_8002A85C(u8* group, u8* item);
BOOL fn_8002F9FC(u8* group);
BOOL fn_8002E828(u8* group);
BOOL fn_80027968(u8* group);
BOOL maybeTexOrSpriteRelated(u8* group);
extern f32 lbl_803CC658;
extern f32 lbl_803CC628;
extern f64 lbl_803CC660;
extern f32 lbl_800F78C0[];
extern u32 lbl_800E685C[];
extern u8 lbl_800E67C0[];
extern u8 lbl_800E67F0[];
extern f32 lbl_803CC624;
extern f32 lbl_803CC608;
extern u8 inputParams[];
extern u8 lbl_80367318[];
extern u8 lbl_803C5090[0x20];
extern u8* lbl_803CBC70;
extern f32 lbl_803CC608;
void characterLightingRelated(void* input, void* output);
extern void* lbl_803CBC80;
extern u8 startOfMinigamePtrStruct[];
extern u8 lbl_801F8040[];
extern E(u8, BOOL) lbl_803CBC78;
extern u32 lbl_803CBC7C;
extern u8 lbl_800F7840[];
extern f64 lbl_803CC6E0;
void SetFogNone(void);
u32 returnsCurrentMode(void);
void* returnFloatFromModeIndex(int mode);
extern f32 lbl_803CC6D0;
extern f32 lbl_803CC6D4;
BOOL fn_800328E0(u8* group);

typedef struct ParticleTextures {
    u16 count;
    u16 _02;
    TextureBody entries[1];
} ParticleTextures;

typedef struct GlowParticle {
    /* 0x00 */ ParticleNode* next;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 growHA;
    /* 0x14 */ f32 growHB;
    /* 0x18 */ f32 growWA;
    /* 0x1C */ f32 growWB;
    /* 0x20 */ s16 fadeA;
    /* 0x22 */ s16 fadeB;
    /* 0x24 */ s16 switchAge;
    /* 0x26 */ s16 life;
    /* 0x28 */ u8 _28[0x38 - 0x28];
    /* 0x38 */ f32 w;
    /* 0x3C */ f32 h;
    /* 0x40 */ u8 color[4];
    /* 0x44 */ u8 _44[0x48 - 0x44];
    /* 0x48 */ s16 delay;
    /* 0x4A */ s16 remaining;
    /* 0x4C */ u8 _4C;
    /* 0x4D */ u8 tex;
    /* 0x4E */ u8 texCoord;
} GlowParticle;

typedef struct FlareParams {
    /*0x00*/ u32 texture;
    /*0x04*/ s32 texIndex;
    /*0x08*/ s32 size;
    /*0x0C*/ s32 endSize;
    /*0x10*/ s32 peakAlpha;
    /*0x14*/ s32 life;
    /*0x18*/ u8 _18[0x38 - 0x18];
    /*0x38*/ u32 red;
    /*0x3C*/ u32 green;
    /*0x40*/ u32 blue;
} FlareParams;

typedef struct FlareNode {
    /*0x00*/ struct FlareNode* next;
    /*0x04*/ Vec pos;
    /*0x10*/ f32 size;
    /*0x14*/ f32 endSize;
    /*0x18*/ s32 peakAlpha;
    /*0x1C*/ s32 initialLife;
    /*0x20*/ s32 halfLife;
    /*0x24*/ u8 _24[0x38 - 0x24];
    /*0x38*/ f32 sizeX;
    /*0x3C*/ f32 sizeY;
    /*0x40*/ union {
        u32 color;
        u8 rgba[4];
    };
    /*0x44*/ u8 _44[0x4A - 0x44];
    /*0x4A*/ s16 life;
    /*0x4C*/ u8 _4C;
    /*0x4D*/ u8 texIndex;
    /*0x4E*/ u8 uvIndex;
    /*0x4F*/ u8 subtract;
} FlareNode;

extern FlareParams lbl_800F787C;
extern u32 lbl_803CBD0C;
extern f32 lbl_803CC614;
void fn_8002A1CC();
BOOL fn_8002E3DC(u8* group);
void fn_800317C4(void* group, Vec* pos, u8* cfg);
BOOL fn_80031034(u8* group);
void fn_800297F0(void* group, Vec* origin, Vec* dirIn, u8* cfg);
void fn_8002BC84(void* group, Vec* pos, Vec* dir, u8* cfg);
BOOL fn_80028F48(u8* group);
extern u8 lbl_800F7860[];
#include "Dolphin/GX/GXFifo.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXLight.h"
#include "Dolphin/GX/GXTransform.h"
#include "HugeAnimStruct.h"
void fn_80027300(u8* group, Vec* pos, s32 value, u8* cfg, f32 scale);
BOOL fn_80026E58(u8* group);
extern u8 lbl_800E6778[];
extern f32 lbl_803CC654;
extern f32 lbl_803CC60C;
extern f32 lbl_803CC618;
extern f32 lbl_803CC61C;
extern f32 lbl_803CC600;
void fn_80030720(void* group, Vec* pos, Vec* dir, u8* cfg);
void fn_8002FDB8(void* group, Vec* pos, Vec* dir, Vec* vel, u8* cfg);
BOOL fn_8002ECA0(u8* group);

typedef union FireworkWord {
    u16 raw;
    struct {
        u16 half : 15;
        u16 low : 1;
    } b;
} FireworkWord;

typedef union FireworkHeader {
    u16 raw;
    struct {
        u16 hasZ : 1;
        u16 count : 15;
    } b;
} FireworkHeader;

typedef struct FireworkPoint {
    FireworkWord color;
    FireworkWord x;
    FireworkWord y;
    FireworkWord z;
} FireworkPoint;

#define NIBBLES_TO_BYTES(c) \
    (((c) & 0xF) | (((c) & 0xF) << 4) | (((c) & 0xF0) << 4) | (((c) & 0xF0) << 8) | (((c) & 0xF00) << 8) | \
     (((c) & 0xF00) << 12) | (((c) & 0xF000) << 12) | (((c) & 0xF000) << 16))

typedef struct ParticleGfx {
    /*0x0000*/ f32 widths[18];
    /*0x0048*/ u32 colors[18];
    /*0x0090*/ Vec pts[16];
    /*0x0150*/ u8 _0150[0x18];
    /*0x0168*/ f32 cosTable[0x401];
    /*0x116C*/ u8 _116C[0x1378 - 0x116C];
    /*0x1378*/ Mtx viewA;
    /*0x13A8*/ Mtx viewInv;
    /*0x13D8*/ u8 _13D8[8];
    /*0x13E0*/ Mtx viewB;
    /*0x1410*/ Vec quad[4];
} ParticleGfx;

typedef struct ParticleBox {
    Vec min;
    Vec max;
} ParticleBox;

typedef struct ParticleSortEntry {
    u8* node;
    f32 z;
} ParticleSortEntry;

static inline void* sortNodesByDepth(void* head, s32 count, Mtx m) {
    s32 n;
    u8* buf;
    u8* cursor;
    u8* node;
    s32 i;
    u8* p;
    Vec tmp;

    i = 0;
    n = count;
    if (count != 0) {
        buf = _OSAllocFromHeap(0x20, count * 16);
        node = head;
        cursor = buf;
        while (node != NULL) {
            if (i >= count) {
                OSReport(lbl_800E688C);
                break;
            }
            *(u8**)cursor = node;
            PSMTXMultVec(m, (Vec*)(node + 0x4), &tmp);
            *(f32*)(cursor + 0x4) = tmp.z;
            cursor += 0x8;
            i++;
            node = *(u8**)node;
        }
        fn_800C07BC(buf, buf + count * 8, count, 8, fn_80032038);
        head = *(void**)buf;

        p = buf;
        while (--n != 0) {
            *(u8**)(*(u8**)p) = *(u8**)(p + 0x8);
            p += 0x8;
        }
        *(void**)(*(u8**)p) = NULL;
        fn_800ACFB0(buf);
    }
    return head;
}

void fn_8003403C(f32 x, f32 y);

static inline void drawQuadVerts(u8* node, Vec* quad) {
    s32 k;

    for (k = 0; k < 4; k++) {
        u16* uv;

        GXPosition3f32(*(f32*)(node + 0x4) + quad[k].x, *(f32*)(node + 0x8) + quad[k].y, *(f32*)(node + 0xC) + quad[k].z);
        GXColor1u32(*(u32*)(node + 0x40));
        uv = (u16*)(lbl_800F7860 + (node[0x4E] + k) * 4);
        GXTexCoord2f32((f32)uv[0], (f32)uv[1]);
    }
}

static inline ParticleGroup* findGroupAfter(ParticleGroup* g, u8 id) {
    if (g == NULL) {
        g = (ParticleGroup*)lbl_803CBC84;
    }
    while ((g = g->next) != NULL) {
        if (g->type == id) {
            break;
        }
    }
    return g;
}

static inline ParticleGroup* linkNewGroup(ParticleGroup* g, BOOL (*update)(u8*), u8 type, u8 priority, u8 kind) {
    ParticleGroup* prev;
    ParticleGroup* succ;

    if (g == NULL) {
        return NULL;
    }
    lbl_803CBC80 = ((ParticleGroup*)lbl_803CBC80)->next;
    g->update = update;
    g->priority = priority;
    g->type = type;
    g->active = TRUE;
    g->kind = kind;
    g->next = NULL;
    g->prev = NULL;

    prev = (ParticleGroup*)lbl_803CBC84;
    while ((succ = prev->next) != NULL && succ->priority < g->priority) {
        prev = succ;
    }
    g->next = succ;
    if (g->next != NULL) {
        g->next->prev = g;
    }
    g->prev = prev;
    prev->next = g;
    return g;
}

static inline ParticleGroup* linkNewGroupOrNull(ParticleGroup* g, BOOL (*update)(u8*), u8 type, u8 priority, u8 kind) {
    ParticleGroup* prev;
    ParticleGroup* succ;

    if (g == NULL) {
        g = NULL;
    } else {
        lbl_803CBC80 = ((ParticleGroup*)lbl_803CBC80)->next;
        g->update = update;
        g->priority = priority;
        g->type = type;
        g->active = TRUE;
        g->kind = kind;
        g->next = NULL;
        g->prev = NULL;

        prev = (ParticleGroup*)lbl_803CBC84;
        while ((succ = prev->next) != NULL && succ->priority < g->priority) {
            prev = succ;
        }
        g->next = succ;
        if (g->next != NULL) {
            g->next->prev = g;
        }
        g->prev = prev;
        prev->next = g;
    }
    return g;
}

static inline void initSparkNodes(ParticleGroup* g, ParticleSpawnParams* src) {
    ParticleNode* node;

    g->texture = src->texture;
    node = g->nodes;
    do {
        node->texIndex = src->texIndex;
        node->life = src->life;
        node->delay = 0;
        node->vel.x = src->vel.x * src->velScale;
        node->vel.y = src->vel.y * src->velScale;
        node->vel.z = src->vel.z * src->velScale;
        node->acc.x = src->acc.x * src->accScale;
        node->acc.y = src->acc.y * src->accScale;
        node->acc.z = src->acc.z * src->accScale;
        node->sizeX = node->sizeY = src->sizeStart;
        node->colorR = src->color[0];
        node->colorG = src->color[1];
        node->colorB = src->color[2];
        node->alpha = src->alphaStart;
        memcpy(&node->pos, &src->pos, sizeof(Vec));
        node->sizeStep = (src->sizeEnd - src->sizeStart) / (f32)src->life;
        node->alphaStep = (src->alphaEnd - src->alphaStart) / src->life;
    } while ((node = node->next) != NULL);
}

typedef struct MtxBlob {
    Mtx m;
} MtxBlob;

typedef struct ParticleUV {
    f32 u;
    f32 v;
} ParticleUV;

static inline f32 easeCos(f32 t) {
    f32 fr = t - (f32)(s32)t;
    f32 whole = t - fr;
    s32 n;

    if (fr > 1.0f) {
        fr -= (f32)(s32)fr;
    }
    n = lbl_803CB808;
    while (n--) {
        fr = (1.0f - fn_800335BC((s32)(1024.0f * fr))) / 2.0f;
    }
    return whole + fr;
}

static inline void initPulseNode(ParticleGroup* g, Vec* pos, s32 id, s32* c) {
    u8* node;
    s16 life;

    g->texture = c[0];
    node = (u8*)g->nodes;
    *(f32*)(node + 0x4) = pos->x;
    *(f32*)(node + 0x8) = pos->y;
    *(f32*)(node + 0xC) = pos->z;
    *(f32*)(node + 0x10) = pos->x;
    *(f32*)(node + 0x14) = pos->y;
    *(f32*)(node + 0x18) = pos->z;
    *(f32*)(node + 0x1C) = (f32)c[2] / 100000.0f;
    *(s32*)(node + 0x24) = c[3];
    *(s32*)(node + 0x20) = id;
    node[0x40] = node[0x41] = node[0x42] = node[0x43] = 0xFF;
    *(s16*)(node + 0x48) = 1;
    life = c[4];
    *(s16*)(node + 0x4A) = life;
    *(s32*)(node + 0x28) = life;
    node[0x4C] = 1;
    node[0x4D] = c[1];
}

typedef struct NodeBlob {
    u8 b[0x60];
} NodeBlob;

static inline void multVecArray(Mtx m, Vec* v, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        PSMTXMultVec(m, v, v);
        v++;
    }
}

static inline void initNodePool(void) {
    s32 i;

    memset(startOfMinigamePtrStruct, 0, 0x78000);
    for (i = 0; i < 0x13FF; i++) {
        *(u8**)(startOfMinigamePtrStruct + i * 0x60) = startOfMinigamePtrStruct + (i + 1) * 0x60;
    }
}

static inline void initGroupPool(void) {
    s32 i;

    memset(lbl_801F8040, 0, 0x600);
    for (i = 0; i < 0xF; i++) {
        *(u8**)(lbl_801F8040 + i * 0x60 + 0x4) = lbl_801F8040 + (i + 1) * 0x60;
    }
    lbl_803CBC80 = lbl_801F8040;
}

static inline void initCosTable(void) {
    s32 i;

    for (i = 0; i < 0x401; i++) {
        maybeCosineArray[i] = (f32)cos(3.141592654 * (double)i / 1025.0);
    }
}

/* Forward declarations: definitions are in reverse address order (-inline deferred). */
void minigamesSetSomePointers2(void);
void minigamesGXStuff(void);
void minigamesSetSomePointers(void);
void fn_8003414C(Mtx src);
void fn_80034120(Mtx dest);
void fn_800340F4(Mtx dest);
void fn_8003403C(f32 x, f32 y);
void setParticleXform(f32 scaleX, f32 scaleY, f32 rot);
void fn_80033CC8(void* particle, int texture);
void fn_80033B58(void* file, int idx, int wrapS, int wrapT);
void* allocParticleEffect(void* update, int priority, int kind, int count, int requireAll, u8 type);
void* fn_800339F0(int arg0, u8 arg1);
void freeParticleEffect(void* effect);
BOOL particleGroupTypeExists(u8 id);
void pitchingMachinePitching(u8 arg0);
void* fn_800337CC(void* buf, int count, int requireAll);
void fn_80033794(void* particles);
void fn_80033620(ParticleGroup* group);
f32 fn_800335EC(s32 angle);
f32 fn_800335BC(s32 angle);
void fn_800332B8(Vec* in, Vec* out, f32 lo1, f32 hi1, f32 lo2, f32 hi2);
void fn_800330CC(s32 count, void* owner, Vec* pos, Vec* vel, s32 a7, u32 a8, f32 f1, f32 f2);
BOOL fn_800328E0(u8* group);
void fn_800324EC(u16 id, s32 player, s32 other, void* extra);
void fn_80032284(Vec* pos);
void fn_80032064(Vec* pos, u8* params);
s32 fn_80032038(const f32* a, const f32* b);
void* fn_80031F34(void* head, s32 count);
void fn_80031CA4(s32 arg0, u8* arg1);
void fn_800317C4(void* group, Vec* pos, u8* cfg);
BOOL fn_80031034(u8* group);
void fn_80030D88(s32 arg0, s32 arg1, u8* arg2, s32 id);
void fn_80030720(void* group, Vec* pos, Vec* dir, u8* cfg);
void fn_80030470(s32 arg0, s32 arg1, s32 arg2, u8* arg3, u8 id);
void fn_8002FDB8(void* group, Vec* pos, Vec* dir, Vec* vel, u8* cfg);
BOOL fn_8002F9FC(u8* group);
void fn_8002F5F4(Vec* start, Vec* dir, u8* hdr);
void fn_8002F258(Vec* pos, s32 id, u8* cfg);
BOOL fn_8002F1AC(Vec* src, s32 key);
BOOL fn_8002ECA0(u8* group);
BOOL fn_8002E828(u8* group);
BOOL fn_8002E3DC(u8* group);
void spawnPeachStarEffect(Vec* from, Vec* to, u8* desc);
void setPeachStarEffectTarget(Vec* target);
BOOL fn_8002D82C(u8* group);
void spawnDaisyStarEffect(Vec* from, Vec* to, u8* desc);
void setDaisyStarEffectTarget(Vec* target);
BOOL fn_8002C56C(u8* group);
void fn_8002C2D0(Vec* pos, Vec* dir, u8* cfg);
void fn_8002BC84(void* group, Vec* pos, Vec* dir, u8* cfg);
void fn_8002B7F8(Vec* src, u8* desc, u8 flag);
void fn_8002B400(u8* group, u8* desc, Vec* src);
BOOL fn_8002B014(u8* group);
u8 fn_8002AC68(u8* group, u8* item);
u8 fn_8002A85C(u8* group, u8* item);
void fn_8002A1CC(Vec* pos, u8* cfg);
BOOL fn_80029CC8(u8* group);
void fn_800297F0(void* group, Vec* origin, Vec* dirIn, u8* cfg);
void fn_8002955C(Vec* pos, Vec* dirIn, u8* cfg);
BOOL fn_80028F48(u8* group);
void fn_80028628(Vec* from, Vec* to, u8* desc, FireworkPoint* ids, u32* colors, u8* desc2, s32 flag);
void fn_8002852C(void);
BOOL fn_80027968(u8* group);
void fn_80027918(u8 id, f32 value);
void fn_80027674(f32 scale, s32 arg0, s32 arg1, u8* arg2, u8 id);
void fn_80027300(u8* group, Vec* pos, s32 value, u8* cfg, f32 scale);
BOOL fn_80026E58(u8* group);
void fn_80026998(ParticleSpawnParams* src);
BOOL maybeTexOrSpriteRelated(u8* group);

void minigamesSetSomePointers2(void) {
    s32 i;

    memset(startOfMinigamePtrStruct, 0, 0x78000);
    for (i = 0; i < 0x13FF; i++) {
        *(u8**)(startOfMinigamePtrStruct + i * 0x60) = startOfMinigamePtrStruct + (i + 1) * 0x60;
    }
    lbl_803CBC74 = startOfMinigamePtrStruct;
    lbl_803CBC78 = FALSE;
    *(void**)lbl_803CBC84 = NULL;
    *(void**)(lbl_803CBC84 + 0x4) = NULL;
    initGroupPool();
    initCosTable();
    lbl_803CBC7C = 0;
}

void minigamesGXStuff(void) {
    ParticleGroup* g;
    ParticleGroup* found;
    BOOL result;
    GXTexObj texObj;

    if (lbl_803CBC78 != FALSE) {
        lbl_803CBC78 = FALSE;
        g = ((ParticleGroup*)lbl_803CBC84)->next;
        while (g != NULL) {
            found = g;
            g = g->next;
            if (found->update != NULL) {
                if (found->prev != NULL) {
                    found->prev->next = found->next;
                }
                if (found->next != NULL) {
                    found->next->prev = found->prev;
                }
                found->update = NULL;
                fn_80033794(found->nodes);
                found->prev = NULL;
                found->next = lbl_803CBC80;
                lbl_803CBC80 = found;
            }
        }
        ((ParticleGroup*)lbl_803CBC84)->next = NULL;
        return;
    }

    if (((ParticleGroup*)lbl_803CBC84)->next == NULL) {
        return;
    }

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetCullMode(GX_CULL_NONE);
    GXInitTexObj(&texObj, lbl_800F7840, 4, 4, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, lbl_803CC5F4, lbl_803CC5F4, lbl_803CC5F4, GX_FALSE, GX_FALSE, 0);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetProjection((void*)returnFloatFromModeIndex(returnsCurrentMode()), 0);
    GXLoadPosMtxImm(lbl_8017FFE0, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    SetFogNone();

    g = ((ParticleGroup*)lbl_803CBC84)->next;
    while (g != NULL) {
        if (g->update != NULL) {
            result = g->update((u8*)g);
            if (result != FALSE) {
                found = g;
            }
        }
        g = g->next;
        if (result != FALSE && found->update != NULL) {
            if (found->prev != NULL) {
                found->prev->next = found->next;
            }
            if (found->next != NULL) {
                found->next->prev = found->prev;
            }
            found->update = NULL;
            fn_80033794(found->nodes);
            found->prev = NULL;
            found->next = lbl_803CBC80;
            lbl_803CBC80 = found;
        }
    }
}

void minigamesSetSomePointers(void) {
    lbl_803CBC78 = TRUE;
    initNodePool();
    lbl_803CBC74 = startOfMinigamePtrStruct;
    lbl_803CBC78 = FALSE;
    *(void**)lbl_803CBC84 = NULL;
    *(void**)(lbl_803CBC84 + 0x4) = NULL;
    initGroupPool();
    initCosTable();
    lbl_803CBC7C = 0;
}

void fn_8003414C(Mtx src) {
    ParticleGfx* gfx = (ParticleGfx*)lbl_8017EC00;
    Vec* q;
    f32* m;

    PSMTXCopy(src, gfx->viewB);
    fn_800118AC(src, gfx->viewInv);
    PSMTXCopy(gfx->viewInv, gfx->viewA);
    m = &gfx->viewA[0][0];
    m[3] = lbl_803CC5F4;
    m[7] = lbl_803CC5F4;
    m[11] = lbl_803CC5F4;

    q = gfx->quad;

    q[0].x = lbl_803CC650;
    q[0].y = lbl_803CC650;
    q[0].z = lbl_803CC5F4;
    q[1].x = lbl_803CC5F0;
    q[1].y = lbl_803CC650;
    q[1].z = lbl_803CC5F4;
    q[2].x = lbl_803CC5F0;
    q[2].y = lbl_803CC5F0;
    q[2].z = lbl_803CC5F4;
    q[3].x = lbl_803CC650;
    q[3].y = lbl_803CC5F0;
    q[3].z = lbl_803CC5F4;

    multVecArray(gfx->viewA, q, 4);
}

void fn_80034120(Mtx dest) {
    PSMTXCopy(lbl_8017FFE0, dest);
}

void fn_800340F4(Mtx dest) {
    PSMTXCopy(graphicRelatedStructMaybe.mtx, dest);
}

void fn_8003403C(f32 x, f32 y) {
    s32 i;

    lbl_80180010[0].x = 0.5f * -x;
    lbl_80180010[0].y = 0.5f * -y;
    lbl_80180010[0].z = 0.0f;
    lbl_80180010[1].x = 0.5f * x;
    lbl_80180010[1].y = 0.5f * -y;
    lbl_80180010[1].z = 0.0f;
    lbl_80180010[2].x = 0.5f * x;
    lbl_80180010[2].y = 0.5f * y;
    lbl_80180010[2].z = 0.0f;
    lbl_80180010[3].x = 0.5f * -x;
    lbl_80180010[3].y = 0.5f * y;
    lbl_80180010[3].z = 0.0f;
    for (i = 0; i < 4; i++) {
        PSMTXMultVec(graphicRelatedStructMaybe.mtx, &lbl_80180010[i], &lbl_80180010[i]);
    }
}

void setParticleXform(f32 scaleX, f32 scaleY, f32 rot) {
    Mtx xform;
    Mtx rotMtx;
    int i;

    lbl_80180010[0].x = 0.5f * -scaleX;
    lbl_80180010[0].y = 0.5f * -scaleY;
    lbl_80180010[0].z = 0.0f;
    lbl_80180010[1].x = 0.5f * scaleX;
    lbl_80180010[1].y = 0.5f * -scaleY;
    lbl_80180010[1].z = 0.0f;
    lbl_80180010[2].x = 0.5f * scaleX;
    lbl_80180010[2].y = 0.5f * scaleY;
    lbl_80180010[2].z = 0.0f;
    lbl_80180010[3].x = 0.5f * -scaleX;
    lbl_80180010[3].y = 0.5f * scaleY;
    lbl_80180010[3].z = 0.0f;
    PSMTXRotRad(rotMtx, 'z', MTXDegToRad(rot));
    PSMTXConcat(graphicRelatedStructMaybe.mtx, rotMtx, xform);
    for (i = 0; i < 4; i++) {
        PSMTXMultVec(xform, &lbl_80180010[i], &lbl_80180010[i]);
    }
}

void fn_80033CC8(void* particle, int texture) {
    FlareNode* item = particle;
    ParticleTextures* base = (ParticleTextures*)texture;
    s32 k;

    fn_80033B58(base, item->texIndex, GX_CLAMP, GX_CLAMP);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (k = 0; k < 4; k++) {
        u16* uv;

        GXPosition3f32(item->pos.x + lbl_80180010[k].x, item->pos.y + lbl_80180010[k].y, item->pos.z + lbl_80180010[k].z);
        GXColor1u32(item->color);
        uv = (u16*)(lbl_800F7860 + (item->uvIndex + k) * 4);
        GXTexCoord2f32((f32)uv[0], (f32)uv[1]);
    }
}

void fn_80033B58(void* file, int idx, int wrapS, int wrapT) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    TextureBody* tex;
    ParticleTextures* base = file;

    if (base == NULL) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        return;
    }
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
    tex = &base->entries[base->entries[idx].unk1C];
    if (tex->tlut != NULL) {
        GXInitTexObjCI(&texObj, tex->pixels, tex->width, tex->height, tex->gxFormat, wrapS, wrapT, GX_FALSE, GX_TLUT0);
        GXInitTlutObj(&tlutObj, tex->tlut, tex->tlutFormat, tex->tlutEntries);
        GXLoadTlut(&tlutObj, GX_TLUT0);
    } else {
        GXInitTexObj(&texObj, tex->pixels, tex->width, tex->height, tex->gxFormat, wrapS, wrapT, GX_FALSE);
    }
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, tex->minLOD, tex->maxLOD, tex->lodBias, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
}

void* allocParticleEffect(void* update, int priority, int kind, int count, int requireAll, u8 type) {
    ParticleGroup* g;

    g = fn_800337CC(lbl_803CBC80, count, requireAll);
    return linkNewGroup(g, update, type, priority, kind);
}

void* fn_800339F0(int arg0, u8 arg1) {
    return findGroupAfter((ParticleGroup*)arg0, arg1);
}

void freeParticleEffect(void* effect) {
    ParticleGroup* g = effect;

    if (g->update == NULL) {
        return;
    }
    if (g->prev != NULL) {
        g->prev->next = g->next;
    }
    if (g->next != NULL) {
        g->next->prev = g->prev;
    }
    g->update = NULL;
    fn_80033794(g->nodes);
    g->prev = NULL;
    g->next = lbl_803CBC80;
    lbl_803CBC80 = g;
}

BOOL particleGroupTypeExists(u8 id) {
    ParticleGroup* g = ((ParticleGroup*)lbl_803CBC84)->next;

    while (g != NULL) {
        if (g->type == id) {
            return TRUE;
        }
        g = g->next;
    }
    return FALSE;
}

void pitchingMachinePitching(u8 arg0) {
    ParticleGroup* node = ((ParticleGroup*)lbl_803CBC84)->next;
    ParticleGroup* found;

    while (node != NULL) {
        found = (node->type == arg0) ? node : NULL;
        node = node->next;
        if (found != NULL && found->update != NULL) {
            if (found->prev != NULL) {
                found->prev->next = found->next;
            }
            if (found->next != NULL) {
                found->next->prev = found->prev;
            }
            found->update = NULL;
            fn_80033794(found->nodes);
            found->prev = NULL;
            found->next = lbl_803CBC80;
            lbl_803CBC80 = found;
        }
    }
}

void* fn_800337CC(void* buf, int count, int requireAll) {
    s32 taken = 0;
    ParticleNode* cur = lbl_803CBC74;
    ParticleNode* last = NULL;

    if (buf != NULL) {
        while (cur != NULL && count != 0) {
            last = cur;
            cur = cur->next;
            taken++;
            count--;
        }
        if (requireAll != 0 && count != 0) {
            return NULL;
        }
        ((ParticleGroup*)buf)->count = taken;
        if (taken != 0) {
            ((ParticleGroup*)buf)->nodes = lbl_803CBC74;
            lbl_803CBC74 = cur;
            if (last != NULL) {
                last->next = NULL;
            }
        } else {
            ((ParticleGroup*)buf)->nodes = NULL;
        }
    }
    return buf;
}

void fn_80033794(void* particles) {
    u8* tail = (u8*)particles;

    while (tail != NULL && *(u8**)tail != NULL) {
        tail = *(u8**)tail;
    }
    if (tail != NULL) {
        *(void**)tail = lbl_803CBC74;
        lbl_803CBC74 = particles;
    }
}

void fn_80033620(ParticleGroup* group) {
    ParticleNode* node = group->nodes;
    ParticleNode* best;
    u32 count = 0;

    while (node != NULL && group->count > count) {
        ParticleNode* next = node->next;

        if (node->delay <= 0 && node->life != 0) {
            Vec tmp;
            Vec cand;
            f32 bestZ;
            ParticleNode* nodeNext;
            ParticleNode* bestNext;
            NodeBlob saved;

            PSMTXMultVec(lbl_8017FFE0, &node->pos, &tmp);
            bestZ = tmp.z;
            best = NULL;
            for (; next != NULL; next = next->next) {
                if (next->delay <= 0 && next->life != 0) {
                    PSMTXMultVec(lbl_8017FFE0, &next->pos, &cand);
                    if (bestZ > cand.z) {
                        best = next;
                        bestZ = cand.z;
                    }
                }
            }
            if (best != NULL) {
                nodeNext = node->next;
                bestNext = best->next;
                saved = *(NodeBlob*)node;
                *(NodeBlob*)node = *(NodeBlob*)best;
                *(NodeBlob*)best = saved;
                node->next = nodeNext;
                best->next = bestNext;
            }
        }
        node = node->next;
        count++;
    }
}

f32 fn_800335EC(s32 angle) {
    s32 idx = angle + 0x600;

    if (idx < 0) {
        idx = -idx;
    }
    idx &= 0x7FF;
    if (idx >= 0x401) {
        idx = 0x800 - idx;
    }
    return maybeCosineArray[idx];
}

f32 fn_800335BC(s32 angle) {
    s32 idx;

    if (angle < 0) {
        angle = -angle;
    }
    idx = angle & 0x7FF;
    if (idx >= 0x401) {
        idx = 0x800 - idx;
    }
    return maybeCosineArray[idx];
}

#pragma dont_inline on
void fn_800332B8(Vec* in, Vec* out, f32 lo1, f32 hi1, f32 lo2, f32 hi2) {
    Vec cross;
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec copy;
    Quaternion quat;
    Mtx rot;
    f32 angle;
    s32 a;
    s32 b;

    if (in != NULL) {
        memcpy(&copy, in, sizeof(Vec));
        in = &copy;
    }

    a = (s32)(2048.0f * (lo1 / 360.0f) + 0.5f);
    a = (hi1 != lo1) ? a + rand() % (s32)(2048.0f * ((hi1 - lo1) / 360.0f) + 0.5f) : a;
    out->x = fn_800335EC(a - 0x600);
    out->y = fn_800335EC(a);

    b = (s32)(2048.0f * (lo2 / 360.0f) + 0.5f);
    if (hi2 != lo2) {
        b += rand() % (s32)(2048.0f * ((hi2 - lo2) / 360.0f) + 0.5f);
    }
    out->z = out->x * fn_800335EC(b);
    out->x = out->x * fn_800335EC(b - 0x600);

    if (in != NULL && PSVECMag(in)) {
        angle = (f32)acos(PSVECDotProduct(&up, in));
        PSVECCrossProduct(&up, in, &cross);
        if (PSVECMag(&cross)) {
            C_QUATRotAxisRad(&quat, &cross, angle);
            PSMTXQuat(rot, &quat);
            PSMTXMultVec(rot, out, out);
        } else {
            PSVECScale(out, PSVECMag(in), out);
        }
    }
}
#pragma dont_inline reset

void fn_800330CC(s32 count, void* owner, Vec* pos, Vec* vel, s32 a7, u32 a8, f32 f1, f32 f2) {
    ParticleGroup* g;

    g = fn_800337CC(lbl_803CBC80, count, TRUE);
    g = linkNewGroupOrNull(g, fn_800328E0, 1, 0x80, 0);
    if (g != NULL) {
        g->texture = a8;
        memcpy((u8*)g + 0x18, pos, 0xC);
        memcpy((u8*)g + 0x24, vel, 0xC);
        *(f32*)((u8*)g + 0x30) = f1;
        *(s32*)((u8*)g + 0x34) = a7;
        *(f32*)((u8*)g + 0x38) = -0.4f;
        *(f32*)((u8*)g + 0x3C) = -0.0001f;
        *(void**)((u8*)g + 0x40) = owner;
        *(f32*)((u8*)g + 0x44) = f2;
    }
}

BOOL fn_800328E0(u8* group) {
    u8* node = *(u8**)(group + 0xC);
    Mtx rot;
    GXTexObj texObj;
    Quaternion q;
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec dirc;
    Vec axis;
    Vec v;
    GXTlutObj tlutObj;
    ParticleGfx* gfx = (ParticleGfx*)lbl_8017EC00;
    Vec* quad;
    Vec* qp;
    u8* paused;
    u8* base;
    u8* tex;
    s32 alive = 0;
    s32 idx;
    u32 i;
    int c;
    s32 ang;
    s32 r1;
    s32 r2;
    f32 s;
    f32 co;
    f32 sa;
    f32 ca;
    f32 speed;
    f32 mix;
    f32 w;
    f32 h;

    quad = gfx->quad;
    w = *(f32*)(node + 0x38);
    h = *(f32*)(node + 0x3C);
    quad[0].x = 0.5f * -w;
    quad[0].y = 0.5f * -h;
    quad[0].z = 0.0f;
    quad[1].x = 0.5f * w;
    quad[1].y = 0.5f * -h;
    quad[1].z = 0.0f;
    quad[2].x = 0.5f * w;
    quad[2].y = 0.5f * h;
    quad[2].z = 0.0f;
    quad[3].x = 0.5f * -w;
    quad[3].y = 0.5f * h;
    quad[3].z = 0.0f;
    for (i = 0, qp = quad; i < 4; i++, qp++) {
        PSMTXMultVec(gfx->viewA, qp, qp);
    }

    memcpy(&dirc, group + 0x24, sizeof(Vec));
    s = (f32)acos(PSVECDotProduct(&up, &dirc));
    PSVECCrossProduct(&up, &dirc, &axis);
    s *= 0.5f;
    sa = sin(s);
    ca = cos(s);
    q.x = axis.x * sa;
    q.y = axis.y * sa;
    q.z = axis.z * sa;
    q.w = ca;
    PSMTXQuat(rot, &q);

    paused = lbl_80366158;
    do {
        if (*(s16*)(node + 0x48) > 0) {
            *(s16*)(node + 0x48) -= (paused[0x28] == 0);
            alive++;
            continue;
        }
        if (*(s16*)(node + 0x4A) != 0) {
            if (paused[0x28] == 0) {
                *(f32*)(node + 0x30) = 0.0f;
                *(f32*)(node + 0x28) = 0.0f;
                *(f32*)(node + 0x2C) = 0.16344418f * *(f32*)(node + 0x34);
                *(f32*)(node + 0x28) = 0.001f * (-*(f32*)(node + 0x10) * *(f32*)(node + 0x34)) + *(f32*)(node + 0x28);
                *(f32*)(node + 0x2C) = 0.001f * (-*(f32*)(node + 0x14) * *(f32*)(node + 0x34)) + *(f32*)(node + 0x2C);
                *(f32*)(node + 0x30) = 0.001f * (-*(f32*)(node + 0x18) * *(f32*)(node + 0x34)) + *(f32*)(node + 0x30);
                for (i = 0; i < 3; i++) {
                    c = node[0x40 + i] + (s8)node[0x44 + i];
                    if (c < 0) {
                        c = 0;
                    } else if (c > 0xFF) {
                        c = 0xFF;
                    }
                    node[0x40 + i] = c;
                    *(f32*)(node + 0x1C + i * 4) = *(f32*)(node + 0x28 + i * 4) / *(f32*)(node + 0x34);
                    *(f32*)(node + 0x10 + i * 4) = *(f32*)(node + 0x10 + i * 4) + *(f32*)(node + 0x1C + i * 4);
                    *(f32*)(node + 0x4 + i * 4) = *(f32*)(node + 0x4 + i * 4) + *(f32*)(node + 0x10 + i * 4);
                }
                c = node[0x40 + i] + (s8)node[0x44 + i];
                if (c < 0) {
                    c = 0;
                } else if (c > 0xFF) {
                    c = 0xFF;
                }
                node[0x40 + i] = c;
                if (*(f32*)(node + 0x14) > 0.0f && *(f32*)(node + 0x8) >= *(f32*)(group + 0x3C)) {
                    *(f32*)(node + 0x14) = *(f32*)(node + 0x14) * *(f32*)(group + 0x38);
                    *(s16*)(node + 0x4A) -= 1;
                }
                if (fabs(*(f32*)(node + 0x4)) > 300.0 || fabs(*(f32*)(node + 0xC)) > 300.0) {
                    *(s16*)(node + 0x4A) = 0;
                }
            }
            base = *(u8**)(group + 0x10);
            idx = node[0x4D];
            if (base == NULL) {
                GXSetTevOrder(0, 0, 0, 4);
            } else {
                GXSetTevOrder(0, 0, 1, 4);
                tex = base + (*(u16*)((u8*)(base + idx * 0x20) + 0x20)) * 0x20 + 0x4;
                if (*(void**)(tex + 0x4) != NULL) {
                    GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                    GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                    GXLoadTlut(&tlutObj, 0);
                } else {
                    GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
                }
                GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
                GXLoadTexObj(&texObj, 1);
            }
            GXBegin(0x80, 0, 4);
            drawQuadVerts(node, quad);
            alive++;
            continue;
        }
        if (*(s32*)(group + 0x34) == 0) {
            continue;
        }
        mix = lbl_803CB7FC;
        ang = (s32)(512.0f * (1.0f - mix) + 512.0f * mix * (f32)rand() / 32767.0f);
        if (ang < 0) {
            c = -ang;
        } else {
            c = ang;
        }
        c &= 0x7FF;
        if (c >= 0x401) {
            c = 0x800 - c;
        }
        ca = gfx->cosTable[c];
        c = abs(ang + 0x600) & 0x7FF;
        if (c >= 0x401) {
            c = 0x800 - c;
        }
        sa = gfx->cosTable[c];
        r1 = rand();
        r2 = rand();
        speed = *(f32*)(group + 0x30) / 60.0f * (f32)(0x5A + (r2 & 0xF)) / 100.0f / 0.001f;
        *(f32*)(node + 0x34) = 0.001f;
        *(f32*)(node + 0x4) = *(f32*)(group + 0x18);
        *(f32*)(node + 0x8) = *(f32*)(group + 0x1C);
        *(f32*)(node + 0xC) = *(f32*)(group + 0x20);
        v.x = speed * ca * fn_800335EC(r1 - 0x600);
        v.y = -speed * sa;
        v.z = speed * ca * fn_800335EC(r1);
        v.y = v.y + 0.16344418f;
        PSMTXMultVec(rot, &v, &v);
        *(f32*)(node + 0x10) = v.x;
        *(f32*)(node + 0x14) = v.y;
        *(f32*)(node + 0x18) = v.z;
        *(f32*)(node + 0x38) = *(f32*)(group + 0x44);
        *(f32*)(node + 0x3C) = *(f32*)(group + 0x44);
        *(u32*)(node + 0x40) = *(u32*)(group + 0x40);
        *(s32*)(node + 0x44) = 0;
        *(s16*)(node + 0x4A) = 2;
        *(s16*)(node + 0x48) = r1 & lbl_803CB7F8;
        node[0x4D] = 0xFF;
        alive++;
    } while ((node = *(u8**)node) != NULL);

    if (*(s32*)(group + 0x34) > 0) {
        *(s32*)(group + 0x34) -= 1;
    }
    return alive == 0;
}

void fn_800324EC(u16 id, s32 player, s32 other, void* extra) {
    Vec pos;
    Vec v;
    u32 colors[32];
    FlareParams* params;
    ParticleGroup* g;
    FlareNode* node;
    u32 i;

    if (player < 0 || player >= HUGE_ANIM_OBJECT_COUNT || hugeAnimStruct.objects[player] == NULL) {
        return;
    }
    getAnimRelatedCoordinates(player, id, &pos);
    if (other >= 0 && other < HUGE_ANIM_OBJECT_COUNT && hugeAnimStruct.objects[other] != NULL) {
        getAnimRelatedCoordinates(other, id, &v);
        PSVECSubtract(&v, &pos, &v);
        PSVECScale(&v, 0.5f, &v);
        PSVECAdd(&pos, &v, &pos);
    }

    v.x = lbl_8017FFE0[0][3];
    v.y = lbl_8017FFE0[1][3];
    v.z = lbl_8017FFE0[2][3];
    colors[0] = (lbl_800F787C.red << 24) | (lbl_800F787C.green << 16) | (lbl_800F787C.blue << 8) | 0xFF;
    for (i = 1; i < 32; i++) {
        colors[i] = colors[0];
    }
    params = &lbl_800F787C;
    params->texture = lbl_803CBD0C;
    g = allocParticleEffect(fn_8002E828, 0x80, 0, 1, TRUE, 6);
    if (g != NULL) {
        g->texture = params->texture;
        node = (FlareNode*)g->nodes;
        node->pos.x = pos.x;
        node->pos.y = pos.y;
        node->pos.z = pos.z;
        node->color = 0xFFFFFF00;
        node->peakAlpha = params->peakAlpha;
        node->initialLife = node->life = params->life;
        node->halfLife = params->life / 2;
        node->sizeX = node->sizeY = node->size = params->size / 100000.0f;
        node->endSize = params->endSize / 100000.0f;
        node->texIndex = params->texIndex;
    }
    if (extra != NULL) {
        fn_8002A1CC(&pos, extra);
    }
}

void fn_80032284(Vec* pos) {
    FlareParams cfg;
    ParticleGroup* g;
    FlareNode* node;
    f32 size;

    memcpy(&cfg, &lbl_800F787C, sizeof(cfg));
    cfg.texture = lbl_803CBD0C;
    cfg.peakAlpha = 0xFF;
    cfg.size = 500000;
    cfg.endSize = 700000;
    cfg.life = 0x20;

    g = fn_800337CC(lbl_803CBC80, 1, TRUE);
    g = linkNewGroupOrNull(g, fn_8002E3DC, 7, 0x80, 0);
    if (g != NULL) {
        g->texture = cfg.texture;
        node = (FlareNode*)g->nodes;
        node->pos.x = pos->x;
        node->pos.y = pos->y;
        node->pos.z = pos->z;
        node->color = 0xFFFFFF00;
        node->rgba[3] = (u8)cfg.peakAlpha;
        node->peakAlpha = cfg.peakAlpha;
        node->initialLife = node->life = cfg.life;
        node->halfLife = cfg.life / 2;
        size = (f32)cfg.size / 100000.0f;
        node->size = size;
        node->sizeY = size;
        node->sizeX = size;
        node->endSize = (f32)cfg.endSize / 100000.0f;
        node->texIndex = (u8)cfg.texIndex;
    }
}

void fn_80032064(Vec* pos, u8* params) {
    FlareParams* cfg = &lbl_800F787C;
    ParticleGroup* g;
    FlareNode* node;
    f32 size;
    f32 div = 100000.0f;

    lbl_800F787C.texture = lbl_803CBD0C;
    g = fn_800337CC(lbl_803CBC80, 1, TRUE);
    g = linkNewGroupOrNull(g, fn_8002E828, 6, 0x80, 0);
    if (g != NULL) {
        g->texture = cfg->texture;
        node = (FlareNode*)g->nodes;
        node->pos.x = pos->x;
        node->pos.y = pos->y;
        node->pos.z = pos->z;
        node->color = 0xFFFFFF00;
        node->peakAlpha = cfg->peakAlpha;
        node->initialLife = node->life = cfg->life;
        node->halfLife = cfg->life / 2;
        size = (f32)cfg->size / div;
        node->size = size;
        node->sizeY = size;
        node->sizeX = size;
        node->endSize = (f32)cfg->endSize / div;
        node->texIndex = cfg->texIndex;
    }

    fn_8002A1CC(pos, params);
}

s32 fn_80032038(const f32* a, const f32* b) {
    const ParticleSortEntry* ea = (const ParticleSortEntry*)a;
    const ParticleSortEntry* eb = (const ParticleSortEntry*)b;

    if (ea->z > eb->z) {
        return 1;
    }
    if (ea->z < eb->z) {
        return -1;
    }
    return 0;
}

void* fn_80031F34(void* head, s32 count) {
    return sortNodesByDepth(head, count, lbl_8017FFE0);
}

void fn_80031CA4(s32 arg0, u8* arg1) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    found = findGroupAfter(NULL, 5);
    if (found != NULL) {
        g = fn_800337CC(&tmp, *(s32*)(arg1 + 0x8), TRUE);
        if (g != NULL) {
            fn_800317C4(g, (Vec*)arg0, arg1);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = fn_800337CC(lbl_803CBC80, *(s32*)(arg1 + 0x8), TRUE);
        g = linkNewGroup(g, fn_80031034, 5, 0x11, 0);
        if (g != NULL) {
            g->_18 = 0;
            fn_800317C4(g, (Vec*)arg0, arg1);
        }
    }
}

void fn_800317C4(void* group, Vec* pos, u8* cfg) {
    u8* g = (u8*)group;
    s32* c = (s32*)cfg;
    u8* node = *(u8**)(g + 0xC);
    s32 i;
    s32 angle;
    f32 s;
    f32 co;
    f32 sinV;
    f32 cosV;
    f32 vel;
    f32 theta;
    f32 scale;

    *(s32*)(g + 0x10) = c[0];
    for (i = 0; i < (*(u16*)(g + 0x14) & 0xFFF); i++) {
        angle = (i * 0x5000 / (*(u16*)(g + 0x14) & 0xFFF) + 5) / 10;
        sinV = fn_800335EC(angle);
        cosV = fn_800335EC(angle - 0x600);
        *(f32*)(node + 0x4) = pos->x;
        *(f32*)(node + 0x8) = pos->y;
        *(f32*)(node + 0xC) = pos->z;

        vel = (f32)c[4] / 100000.0f * (1.0f - 0.01f * lbl_803CB800 + 0.02 * lbl_803CB800 * (rand() % 256) / 256.0);
        *(f32*)(node + 0x10) = sinV * vel;
        *(f32*)(node + 0x14) = 0.0f;
        *(f32*)(node + 0x18) = cosV * vel;
        *(f32*)(node + 0x34) = 0.0f;

        theta = (f32)c[0x30 / 4] / 100000.0f * 3.1415927f / 180.0f * (f32)(0x80 - rand() % 256) / 128.0f
                + (f32)c[0x44 / 4] / 100000.0f * 3.1415927f / 180.0f;
        s = sin(theta);
        co = cos(theta);
        scale = (f32)c[3] / 100000.0f;
        *(f32*)(node + 0x38) = scale * (s - co);
        *(f32*)(node + 0x3C) = scale * (co + s);
        *(f32*)(node + 0x1C) = 0.01f * (f32)(8 - rand() % 16) + (f32)c[3] / 100000.0f;
        *(f32*)(node + 0x20) = (f32)c[8] / 100000.0f;
        *(f32*)(node + 0x24) = (f32)c[9] / 100000.0f;
        *(s32*)(node + 0x2C) = c[6] - c[7];
        *(f32*)(node + 0x28) = (f32)c[5] / 100000.0f * (1.0f - 0.01f * lbl_803CB800 + 0.02 * lbl_803CB800 * (rand() % 256) / 256.0);
        *(s32*)(node + 0x40) = c[0x40 / 4];
        *(s32*)(node + 0x30) = c[0x2C / 4];
        *(f32*)(node + 0x34) = (f32)c[0x48 / 4] / 100000.0f;
        node[0x44] = c[0x4C / 4];
        *(s16*)(node + 0x48) = *(s16*)(node + 0x4A) = c[6];
        node[0x4C] = 1;
        node[0x4E] = 0;
        node[0x4D] = c[1];
        node[0x4F] = c[0x28 / 4];
        node = *(u8**)node;
    }
}

BOOL fn_80031034(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    u8* node;
    u8* tex;
    u8* base;
    u8** link;
    u8* removedHead;
    u8* removedTail;
    ParticleGfx* gfx = (ParticleGfx*)lbl_8017EC00;
    Vec* quad;
    Vec shift;
    Vec half;
    s32 alive;
    s32 blend;
    s32 alpha;
    s32 i;
    f32 off;

    alive = 0;
    GXLoadPosMtxImm(gfx->viewB, 0);
    GXSetZMode(1, 3, group[0x18]);
    blend = -1;

    node = sortNodesByDepth(*(u8**)(group + 0xC), *(u16*)(group + 0x14) & 0xFFF, gfx->viewB);
    *(u8**)(group + 0xC) = node;

    quad = gfx->quad;
    removedTail = NULL;
    removedHead = NULL;
    link = (u8**)(group + 0xC);
    do {
        if (blend != node[0x4F]) {
            blend = node[0x4F];
            if (node[0x4F] != 0) {
                GXSetBlendMode(1, 4, 1, 0);
            } else {
                GXSetBlendMode(1, 4, 5, 0);
            }
        }

        if (node[0x44] == 0) {
            off = (*(f32*)(node + 0x38) * *(f32*)(node + 0x38) > *(f32*)(node + 0x3C) * *(f32*)(node + 0x3C))
                      ? *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f
                      : *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            if (off > 0.0f) {
                off = -off;
            }
            off *= *(f32*)(node + 0x34);
            quad[0].x = -*(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f;
            quad[0].y = off - *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            quad[0].z = 0.0f;
            quad[1].x = -*(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            quad[1].y = *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f + off;
            quad[1].z = 0.0f;
            quad[2].x = *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f;
            quad[2].y = *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f + off;
            quad[2].z = 0.0f;
            quad[3].x = *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            quad[3].y = off - *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f;
            quad[3].z = 0.0f;
        } else {
            half.x = *(f32*)(node + 0x38) / 2.0f;
            half.y = *(f32*)(node + 0x3C) / 2.0f;
            half.z = 0.0f;
            shift.x = *(f32*)(node + 0x3C) / 2.0f;
            shift.y = -*(f32*)(node + 0x38) / 2.0f;
            shift.z = 0.0f;
            PSVECAdd(&half, &shift, &shift);
            PSVECNormalize(&shift, &shift);
            PSVECScale(&shift, *(f32*)(node + 0x34), &shift);
            quad[0].x = shift.x - *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f;
            quad[0].y = shift.y - *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            quad[0].z = 0.0f;
            quad[1].x = shift.x - *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            quad[1].y = *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f + shift.y;
            quad[1].z = 0.0f;
            quad[2].x = *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f + shift.x;
            quad[2].y = *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f + shift.y;
            quad[2].z = 0.0f;
            quad[3].x = *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f + shift.x;
            quad[3].y = shift.y - *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f;
            quad[3].z = 0.0f;
        }

        if (*(s32*)(node + 0x2C) <= *(s16*)(node + 0x4A)) {
            if (lbl_80366158[0x28] == 0) {
                *(f32*)(node + 0x1C) = *(f32*)(node + 0x1C) * *(f32*)(node + 0x20);
            }
            alpha = *(s32*)(node + 0x30) * (*(s16*)(node + 0x48) - *(s16*)(node + 0x4A)) /
                    (*(s16*)(node + 0x48) - *(s32*)(node + 0x2C));
        } else {
            if (lbl_80366158[0x28] == 0) {
                *(f32*)(node + 0x1C) = *(f32*)(node + 0x1C) * *(f32*)(node + 0x24);
            }
            alpha = *(s32*)(node + 0x30) * *(s16*)(node + 0x4A) / *(s32*)(node + 0x2C);
        }

        for (i = 0; i < 4; i++) {
            PSMTXMultVec(gfx->viewA, &quad[i], &quad[i]);
        }

        base = *(u8**)(group + 0x10);
        if (base == NULL) {
            GXSetTevOrder(0, 0, 0, 4);
        } else {
            GXSetTevOrder(0, 0, 1, 4);
            tex = base + (*(u16*)(base + node[0x4D] * 0x20 + 0x20)) * 0x20 + 0x4;
            if (*(void**)(tex + 0x4) != NULL) {
                GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                GXLoadTlut(&tlutObj, 0);
            } else {
                GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
            }
            GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
            GXLoadTexObj(&texObj, 1);
        }

        GXBegin(0x80, 0, 4);
        drawQuadVerts(node, quad);

        if (alpha < 0) {
            *(s16*)(node + 0x4A) = 0;
        } else if (lbl_80366158[0x28] == 0) {
            *(f32*)(node + 0x4) = *(f32*)(node + 0x4) + *(f32*)(node + 0x10);
            *(f32*)(node + 0x8) = *(f32*)(node + 0x8) + *(f32*)(node + 0x14);
            *(f32*)(node + 0xC) = *(f32*)(node + 0xC) + *(f32*)(node + 0x18);
            *(f32*)(node + 0x10) = *(f32*)(node + 0x10) * *(f32*)(node + 0x28);
            *(f32*)(node + 0x14) = *(f32*)(node + 0x14) * *(f32*)(node + 0x28);
            *(f32*)(node + 0x18) = *(f32*)(node + 0x18) * *(f32*)(node + 0x28);
            node[0x43] = alpha;
            *(s16*)(node + 0x4A) -= 1;
        }

        if (*(s16*)(node + 0x4A) == 0) {
            *link = *(u8**)node;
            if (removedTail != NULL) {
                *(u8**)removedTail = node;
            } else {
                removedHead = node;
            }
            removedTail = node;
            *(u8**)node = NULL;
            ((ParticleGroup*)group)->count -= 1;
        } else {
            link = (u8**)node;
            alive++;
        }
    } while ((node = *link) != NULL);

    if (removedHead != NULL) {
        fn_80033794(removedHead);
    }
    return alive == 0;
}

void fn_80030D88(s32 arg0, s32 arg1, u8* arg2, s32 id) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    if (*(s32*)(arg2 + 0x8) <= 0) {
        return;
    }

    found = findGroupAfter(NULL, id);
    if (found != NULL) {
        g = fn_800337CC(&tmp, *(s32*)(arg2 + 0x8), TRUE);
        if (g != NULL) {
            fn_80030720(g, (Vec*)arg0, (Vec*)arg1, arg2);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = fn_800337CC(lbl_803CBC80, *(s32*)(arg2 + 0x8), TRUE);
        g = linkNewGroup(g, fn_80031034, id, 0x11, 0);
        if (g != NULL) {
            g->_18 = 0;
            fn_80030720(g, (Vec*)arg0, (Vec*)arg1, arg2);
        }
    }
}

void fn_80030720(void* group, Vec* pos, Vec* dir, u8* cfg) {
    u8* g = (u8*)group;
    s32* c = (s32*)cfg;
    u8* node = *(u8**)(g + 0xC);
    Mtx rot;
    Mtx xform;
    Vec tmp;
    Vec axis;
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec cross;
    Quaternion quat;
    f32 mag;
    f32 s;
    f32 co;
    f32 angle;
    f32 theta;
    f32 scale;
    f32 speed;
    s32 i;

    *(s32*)(g + 0x10) = c[0];
    PSVECNormalize(dir, &axis);
    PSVECCrossProduct(&up, &axis, &cross);
    mag = PSVECMag(&cross);

    for (i = 0; i < (*(u16*)(g + 0x14) & 0xFFF); i++) {
        if (i & 1) {
            angle = -angle;
        } else {
            if (mag == 0.0f) {
                PSMTXIdentity(xform);
            } else {
                f32 half;

                angle = (f32)c[0x38 / 4] / 100000.0f * 6.2831855f / 360.0f;
                half = ((f32)c[0x3C / 4] / 100000.0f * 6.2831855f / 360.0f - angle) / 2.0f;
                C_QUATRotAxisRad(&quat, &cross, -(half * (f32)(8 - rand() % 16) / 8.0f + (angle + half)));
                PSMTXQuat(xform, &quat);
            }
            angle = (f32)c[0x34 / 4] / 100000.0f * 6.2831855f / 360.0f * (f32)(8 - rand() % 16) / 8.0f;
        }
        PSMTXRotRad(rot, 'Y', angle);
        PSMTXConcat(rot, xform, rot);
        PSMTXMultVec(rot, &axis, &tmp);

        *(f32*)(node + 0x4) = pos->x;
        *(f32*)(node + 0x8) = pos->y;
        *(f32*)(node + 0xC) = pos->z;
        speed = (f32)c[4] / 100000.0f * (1.0f - 0.01f * lbl_803CB800 + 0.02 * lbl_803CB800 * (rand() % 256) / 256.0);
        *(f32*)(node + 0x10) = tmp.x * speed;
        *(f32*)(node + 0x14) = tmp.y;
        *(f32*)(node + 0x18) = tmp.z * speed;
        *(f32*)(node + 0x34) = 0.0f;

        theta = (f32)c[0x30 / 4] / 100000.0f * 3.1415927f / 180.0f * (f32)(0x80 - rand() % 256) / 128.0f
               + (f32)c[0x44 / 4] / 100000.0f * 3.1415927f / 180.0f;
        s = sin(theta);
        co = cos(theta);
        scale = (f32)c[3] / 100000.0f;
        *(f32*)(node + 0x38) = scale * (s - co);
        *(f32*)(node + 0x3C) = scale * (co + s);
        *(f32*)(node + 0x1C) = 0.01f * (f32)(8 - rand() % 16) + (f32)c[3] / 100000.0f;
        *(f32*)(node + 0x20) = (f32)c[8] / 100000.0f;
        *(f32*)(node + 0x24) = (f32)c[9] / 100000.0f;
        *(s32*)(node + 0x2C) = c[6] - c[7];
        *(f32*)(node + 0x28) = (f32)c[5] / 100000.0f * (1.0f - 0.01f * lbl_803CB800 + 0.02 * lbl_803CB800 * (rand() % 256) / 256.0);
        *(s32*)(node + 0x40) = c[16];
        *(s32*)(node + 0x30) = c[11];
        *(f32*)(node + 0x34) = (f32)c[18] / 100000.0f;
        node[0x44] = c[19];
        *(s16*)(node + 0x48) = *(s16*)(node + 0x4A) = c[6];
        node[0x4C] = 1;
        node[0x4E] = 0;
        node[0x4D] = c[1];
        node[0x4F] = c[10];
        node = *(u8**)node;
    }
}

void fn_80030470(s32 arg0, s32 arg1, s32 arg2, u8* arg3, u8 id) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    found = findGroupAfter(NULL, id);
    if (found != NULL) {
        g = fn_800337CC(&tmp, *(s32*)(arg3 + 0x8), TRUE);
        if (g != NULL) {
            fn_8002FDB8(g, (Vec*)arg0, (Vec*)arg1, (Vec*)arg2, arg3);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = fn_800337CC(lbl_803CBC80, *(s32*)(arg3 + 0x8), TRUE);
        g = linkNewGroup(g, fn_80031034, id, 0x11, 0);
        if (g != NULL) {
            g->_18 = 0;
            fn_8002FDB8(g, (Vec*)arg0, (Vec*)arg1, (Vec*)arg2, arg3);
        }
    }
}

void fn_8002FDB8(void* group, Vec* pos, Vec* dir, Vec* vel, u8* cfg) {
    u8* g = (u8*)group;
    s32* c = (s32*)cfg;
    u8* node;
    Mtx rot;
    Mtx xform;
    Vec side;
    Vec axis;
    Vec cross;
    Vec up = {0.0f, 1.0f, 0.0f};
    Quaternion quat;
    f32 mag;
    f32 spin;
    f32 half;
    f32 lo;
    f32 angle;
    f32 scale;
    f32 az;
    f32 sz;
    s32 i;

    *(s32*)(g + 0x10) = c[0];
    PSVECNormalize(dir, &axis);
    PSVECCrossProduct(&up, &axis, &cross);
    mag = PSVECMag(&cross);

    node = *(u8**)(g + 0xC);
    for (i = 0; i < (*(u16*)(g + 0x14) & 0xFFF); i++) {
        if (i & 1) {
            angle = -spin;
        } else {
            if (mag == 0.0f) {
                PSMTXIdentity(xform);
            } else {
                lo = (f32)c[0x38 / 4] / 100000.0f * 6.2831855f / 360.0f;
                half = ((f32)c[0x3C / 4] / 100000.0f * 6.2831855f / 360.0f - lo) / 2.0f;
                C_QUATRotAxisRad(&quat, &cross, -(half * (f32)(8 - rand() % 16) / 8.0f + (lo + half)));
                PSMTXQuat(xform, &quat);
            }
            angle = (f32)c[0x34 / 4] / 100000.0f * 6.2831855f / 360.0f * (f32)(8 - rand() % 16) / 8.0f;
        }
        PSMTXRotRad(rot, 'Y', angle);
        PSMTXConcat(rot, xform, rot);
        PSMTXMultVec(rot, dir, &axis);

        *(f32*)(node + 0x4) = pos->x;
        *(f32*)(node + 0x8) = pos->y;
        *(f32*)(node + 0xC) = pos->z;
        *(f32*)(node + 0x10) = vel->x * c[4];
        *(f32*)(node + 0x14) = vel->y * c[4];
        *(f32*)(node + 0x18) = vel->z * c[4];

        PSVECAdd(pos, &axis, &axis);
        PSMTXMultVec(lbl_8017FFE0, pos, &side);
        PSMTXMultVec(lbl_8017FFE0, &axis, &axis);
        sz = side.z;
        az = axis.z;
        if (sz != az) {
            if (az != 0.0f) {
                scale = sz / az;
                axis.z = sz;
                axis.x *= scale;
                axis.y *= scale;
            } else {
                scale = az / sz;
                side.z = az;
                side.x *= scale;
                side.y *= scale;
            }
        }
        PSVECSubtract(&side, &axis, &axis);
        if (PSVECMag(&axis)) {
            PSVECNormalize(&axis, &axis);
        } else {
            axis.x = 0.0f;
            axis.y = 1.0f;
            axis.z = 0.0f;
        }
        side.x = -axis.y;
        side.y = axis.x;
        side.z = axis.z;
        PSVECAdd(&axis, &side, &axis);

        spin = (f32)c[0x30 / 4] / 100000.0f * 6.2831855f / 360.0f * (f32)(8 - rand() % 16) / 8.0f;
        PSMTXRotRad(rot, 'Y', spin);
        PSMTXMultVec(rot, &axis, &axis);
        *(f32*)(node + 0x38) = axis.x;
        *(f32*)(node + 0x3C) = axis.y;

        *(f32*)(node + 0x1C) = 0.01f * (f32)(8 - rand() % 16) + (f32)c[3] / 100000.0f;
        *(f32*)(node + 0x20) = (f32)c[8] / 100000.0f;
        *(f32*)(node + 0x24) = (f32)c[9] / 100000.0f;
        *(s32*)(node + 0x2C) = c[6] - c[7];
        *(f32*)(node + 0x28) = (f32)c[5] / 100000.0f * (1.0f - 0.01f * lbl_803CB804 + 0.02 * lbl_803CB804 * (rand() % 256) / 256.0);
        *(s32*)(node + 0x40) = c[0x40 / 4];
        *(s32*)(node + 0x30) = c[0x2C / 4];
        *(f32*)(node + 0x34) = (f32)c[0x48 / 4] / 100000.0f;
        node[0x44] = c[0x4C / 4];
        *(s16*)(node + 0x48) = *(s16*)(node + 0x4A) = c[6];
        node[0x4C] = 1;
        node[0x4E] = 0;
        node[0x4D] = c[1];
        node[0x4F] = c[0x28 / 4];
        node = *(u8**)node;
    }
}

BOOL fn_8002F9FC(u8* group) {
    ParticleGroup* emitter = (ParticleGroup*)group;
    FlareNode* node = (FlareNode*)emitter->nodes;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    do {
        fn_8003403C(node->sizeX, node->sizeY);
        if (node->subtract != 0) {
            GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
        } else {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
        }
        fn_80033CC8(node, emitter->texture);
        node = node->next;
    } while (node != NULL);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    return TRUE;
}

void fn_8002F5F4(Vec* start, Vec* dir, u8* hdr) {
    ParticleGroup* g;
    s32* col;
    u8* node;
    u8* next;
    s32* c = (s32*)hdr;
    Vec p;
    f32 first;
    f32 sum;
    f32 span;
    f32 step;
    f32 size;
    s32 i;

    first = (f32)c[6] / 100000.0f;
    step = (f32)-c[7] * first / (f32)(c[2] - 1);
    sum = step + first;
    g = fn_800337CC(lbl_803CBC80, c[2] * 2, TRUE);
    g = linkNewGroupOrNull(g, fn_8002F9FC, 8, 0x80, 0);
    if (g != NULL) {
        span = sum - step;
        g->texture = c[0];
        col = c;
        node = (u8*)g->nodes;
        i = 0;
        do {
            PSVECScale(dir, step + (f32)i * span / (f32)(c[2] - 1), &p);
            PSVECAdd(start, &p, &p);
            *(f32*)(node + 0x4) = p.x;
            *(f32*)(node + 0x8) = p.y;
            *(f32*)(node + 0xC) = p.z;
            if (i >= c[2] - c[3]) {
                size = (f32)c[5] / 100000.0f +
                       ((f32)c[4] / 100000.0f - (f32)c[5] / 100000.0f) * (f32)(c[2] - i - 1) / (f32)c[3];
            } else {
                size = (f32)c[4] / 100000.0f;
            }
            *(f32*)(node + 0x38) = *(f32*)(node + 0x3C) = size;
            i++;
            *(u32*)(node + 0x40) = (c[8] << 24) | ((c[8] << 8) | (c[8] << 16)) | 0xFF;
            node[0x4D] = c[1];
            node[0x4E] = 0;
            node[0x4F] = 1;
            next = *(u8**)node;
            *(f32*)(next + 0x4) = p.x;
            *(f32*)(next + 0x8) = p.y;
            *(f32*)(next + 0xC) = p.z;
            *(f32*)(next + 0x38) = *(f32*)(next + 0x3C) = size;
            *(u32*)(next + 0x40) = (c[8] << 24) | ((c[8] << 8) | (c[8] << 16)) | 0xFF;
            next[0x4D] = col[9];
            next[0x4E] = 0;
            next[0x4F] = 0;
            col++;
            node = *(u8**)next;
        } while (node != NULL);
    }
}

void fn_8002F258(Vec* pos, s32 id, u8* cfg) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    u8* tail;

    found = findGroupAfter(NULL, 6);
    if (found != NULL) {
        g = fn_800337CC(&tmp, 1, TRUE);
        if (g != NULL) {
            initPulseNode(g, pos, id, (s32*)cfg);
            tail = (u8*)found->nodes;
            while (*(u8**)tail != NULL) {
                tail = *(u8**)tail;
            }
            *(u8**)tail = (u8*)g->nodes;
            found->count += 1;
        }
    } else {
        g = fn_800337CC(lbl_803CBC80, 1, TRUE);
        g = linkNewGroup(g, fn_8002ECA0, 6, 0x10, 0);
        if (g != NULL) {
            initPulseNode(g, pos, id, (s32*)cfg);
        }
    }
}

BOOL fn_8002F1AC(Vec* src, s32 key) {
    ParticleGroup* effect = findGroupAfter(NULL, 6);
    u8* node;

    if (effect != NULL && lbl_80366158[0x28] == 0) {
        node = (u8*)effect->nodes;
        while (node != NULL) {
            if (*(s32*)(node + 0x20) == key) {
                memcpy(node + 0x4, src, sizeof(Vec));
                *(s16*)(node + 0x4A) += 1;
                return TRUE;
            }
            node = *(u8**)node;
        }
    }
    return FALSE;
}

BOOL fn_8002ECA0(u8* group) {
    GXTexObj texObj;
    Vec dir;
    GXTlutObj tlutObj;
    u8* node = *(u8**)(group + 0xC);
    u8** link = (u8**)(group + 0xC);
    u8* removedHead = NULL;
    u8* removedTail = NULL;
    s32 alive = 0;
    u8* base;
    f32 zero;
    u8* tex;
    f32 mag;
    s32 prim;
    s32 a;
    s32 idx;

    GXSetBlendMode(1, 4, 5, 0);
    GXSetZMode(1, 3, 0);
    zero = lbl_803CC5F4;

    do {
        PSVECSubtract((Vec*)(node + 0x4), (Vec*)(node + 0x10), &dir);
        base = *(u8**)(group + 0x10);
        idx = node[0x4D];
        if (base == NULL) {
            GXSetTevOrder(0, 0, 0, 4);
        } else {
            GXSetTevOrder(0, 0, 1, 4);
            tex = base + (*(u16*)(base + idx * 0x20 + 0x20)) * 0x20 + 0x4;
            if (*(void**)(tex + 0x4) != NULL) {
                GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                GXLoadTlut(&tlutObj, 0);
            } else {
                GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
            }
            GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
            GXLoadTexObj(&texObj, 1);
        }
        mag = PSVECMag(&dir);
        if (mag != zero) {
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, *(f32*)(node + 0x1C) * lbl_803CC5F0, &dir);
            prim = GX_TRIANGLESTRIP;
        } else {
            dir.x = zero;
            dir.y = zero;
            dir.z = -(*(f32*)(node + 0x1C)) * lbl_803CC5F0;
            prim = GX_QUADS;
        }
        a = *(s32*)(node + 0x24) * *(s16*)(node + 0x4A) / *(s32*)(node + 0x28);
        if (a > *(s32*)(node + 0x24)) {
            a = *(s32*)(node + 0x24);
        }
        node[0x43] = a;

        GXBegin(prim, 0, 8);
        GXPosition3f32(*(f32*)(node + 0x4) + dir.x - dir.z, *(f32*)(node + 0x8), dir.x + (*(f32*)(node + 0xC) + dir.z));
        GXColor1u32(*(u32*)(node + 0x40));
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(dir.z + (*(f32*)(node + 0x4) + dir.x), *(f32*)(node + 0x8), *(f32*)(node + 0xC) + dir.z - dir.x);
        GXColor1u32(*(u32*)(node + 0x40));
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(*(f32*)(node + 0x4) - dir.z, *(f32*)(node + 0x8), *(f32*)(node + 0xC) + dir.x);
        GXColor1u32(*(u32*)(node + 0x40));
        GXTexCoord2f32(0.0f, 0.25f);
        GXPosition3f32(*(f32*)(node + 0x4) + dir.z, *(f32*)(node + 0x8), *(f32*)(node + 0xC) - dir.x);
        GXColor1u32(*(u32*)(node + 0x40));
        GXTexCoord2f32(1.0f, 0.25f);
        GXPosition3f32(*(f32*)(node + 0x10) - dir.z, *(f32*)(node + 0x14), *(f32*)(node + 0x18) + dir.x);
        GXColor1u32(*(u32*)(node + 0x40));
        GXTexCoord2f32(0.0f, 0.75f);
        GXPosition3f32(*(f32*)(node + 0x10) + dir.z, *(f32*)(node + 0x14), *(f32*)(node + 0x18) - dir.x);
        GXColor1u32(*(u32*)(node + 0x40));
        GXTexCoord2f32(1.0f, 0.75f);
        GXPosition3f32(*(f32*)(node + 0x10) - dir.x - dir.z, *(f32*)(node + 0x14), dir.x + (*(f32*)(node + 0x18) - dir.z));
        GXColor1u32(*(u32*)(node + 0x40));
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(dir.z + (*(f32*)(node + 0x10) - dir.x), *(f32*)(node + 0x14), *(f32*)(node + 0x18) - dir.z - dir.x);
        GXColor1u32(*(u32*)(node + 0x40));
        GXTexCoord2f32(1.0f, 1.0f);

        *(s16*)(node + 0x4A) -= (lbl_80366158[0x28] == 0);
        if (*(s16*)(node + 0x4A) == 0) {
            *link = *(u8**)node;
            if (removedTail != NULL) {
                *(u8**)removedTail = node;
            } else {
                removedHead = node;
            }
            removedTail = node;
            *(u8**)node = NULL;
            ((ParticleGroup*)group)->count--;
        } else {
            link = (u8**)node;
            alive++;
        }
        node = *link;
    } while (node != NULL);

    if (removedHead != NULL) {
        fn_80033794(removedHead);
    }
    return alive == 0;
}

BOOL fn_8002E828(u8* arg) {
    ParticleGroup* group = (ParticleGroup*)arg;
    FlareNode* node = (FlareNode*)group->nodes;
    s32 alive = 0;

    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    do {
        node->life -= (node->life > 0) & (lbl_80366158[0x28] == 0);
        if (node->life > node->halfLife) {
            node->rgba[3] = node->peakAlpha * (node->initialLife - node->life) / node->halfLife;
        } else {
            node->rgba[3] = node->peakAlpha * node->life / node->halfLife;
        }
        node->sizeX = node->sizeY =
            node->size + ((node->endSize - node->size) * (f32)(node->initialLife - node->life)) / (f32)node->initialLife;
        fn_8003403C(node->sizeX, node->sizeY);
        fn_80033CC8(node, group->texture);
        alive += node->life > 0;
        node = node->next;
    } while (node != NULL);
    return alive == 0;
}

BOOL fn_8002E3DC(u8* arg) {
    ParticleGroup* group = (ParticleGroup*)arg;
    FlareNode* node = (FlareNode*)group->nodes;
    s32 alive = 0;

    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    do {
        if (lbl_80366158[0x28] == 0) {
            node->life -= (node->life > 0) & (lbl_80366158[0x28] == 0);
            node->rgba[3] -= node->peakAlpha / node->initialLife;
            node->sizeX = node->sizeY =
                (node->endSize - node->size) * ((f32)(node->initialLife - node->life) / (f32)node->initialLife) + node->size;
        }
        fn_8003403C(node->sizeX, node->sizeY);
        fn_80033CC8(node, group->texture);
        alive += node->life > 0;
        node = node->next;
    } while (node != NULL);
    return alive == 0;
}

void spawnPeachStarEffect(Vec* from, Vec* to, u8* desc) {
    f32 angLo;
    s32* c = (s32*)desc;
    ParticleGroup* g;
    u8* gb;
    u8* node;
    Vec dir;
    s32 sign = 1;
    s32 angle;
    f32 sizeLo;
    f32 sizeRange;
    f32 turnLo1;
    f32 turnHi1;
    f32 turnLo2;
    f32 turnHi2;
    f32 spread;
    f32 radius;
    f32 cs;
    f32 sn;
    f32 angRange;

    turnLo1 = (f32)c[9] / 100000.0f;
    turnHi1 = (f32)c[10] / 100000.0f;
    turnLo2 = (f32)c[11] / 100000.0f;
    turnHi2 = (f32)c[12] / 100000.0f;
    sizeLo = (f32)c[4] / 100000.0f;
    sizeRange = (f32)c[5] / 100000.0f - sizeLo;
    angLo = 45.0f + (f32)c[16] / 100000.0f;
    angRange = (f32)(c[17] - c[16]) / 100000.0f;
    PSVECSubtract(to, from, &dir);
    spread = (f32)c[6] / 100000.0f;
    g = fn_800337CC(lbl_803CBC80, c[2], TRUE);
    g = linkNewGroupOrNull(g, fn_8002D82C, 9, 0x80, 0);
    if (g != NULL) {
        gb = (u8*)g;
        g->texture = c[0];
        *(s32*)(gb + 0x30) = c[13];
        memcpy(gb + 0x18, to, sizeof(Vec));
        memcpy(gb + 0x24, to, sizeof(Vec));
        node = (u8*)g->nodes;
        do {
            *(s16*)(node + 0x48) = rand() % c[7];
            *(s16*)(node + 0x4A) = c[3] - *(s16*)(node + 0x48) - rand() % c[8];
            *(f32*)(node + 0x4) = from->x;
            *(f32*)(node + 0x8) = from->y;
            *(f32*)(node + 0xC) = from->z;
            *(f32*)(node + 0x10) = dir.x / (f32)(*(s16*)(node + 0x4A) - 1);
            *(f32*)(node + 0x14) = dir.y / (f32)(*(s16*)(node + 0x4A) - 1);
            *(f32*)(node + 0x18) = dir.z / (f32)(*(s16*)(node + 0x4A) - 1);
            fn_800332B8(NULL, (Vec*)(node + 0x28), turnLo1, turnHi1, turnLo2, turnHi2);
            PSVECScale((Vec*)(node + 0x28), spread * (0.5f * (f32)(rand() % 256) + 0.75f), (Vec*)(node + 0x28));
            *(f32*)(node + 0x28) = *(f32*)(node + 0x28) * (f32)sign;
            sign = -sign;
            PSVECScale((Vec*)(node + 0x28), 0.5f * (f32)-*(s16*)(node + 0x4A), (Vec*)(node + 0x1C));
            PSVECAdd((Vec*)(node + 0x10), (Vec*)(node + 0x1C), (Vec*)(node + 0x10));
            *(f32*)(node + 0x34) = 1.0f;
            if (angRange) {
                angle = (s32)(0.5f + 2048.0f * (angLo + angRange * (f32)rand() / 32767.0f) / 360.0f);
                radius = 1.4142135f * ((sizeLo + sizeRange * (f32)rand() / 32767.0f) / 2.0f);
                cs = fn_800335EC(angle - 0x600);
                sn = fn_800335EC(angle);
                *(f32*)(node + 0x38) = radius * cs;
                *(f32*)(node + 0x3C) = radius * sn;
                node[0x4F] = (rand() & 1) ? 0x1B : 0xE4;
            } else {
                *(f32*)(node + 0x3C) = *(f32*)(node + 0x38) = (sizeLo + sizeRange * (f32)rand() / 32767.0f) / 2.0f;
                node[0x4F] = 0xB1;
            }
            *(s32*)(node + 0x40) = -1;
            *(s32*)(node + 0x44) = 0;
            node[0x4D] = c[1];
        } while ((node = *(u8**)node) != NULL);
    }
}

void setPeachStarEffectTarget(Vec* target) {
    u8* effect = (u8*)findGroupAfter(NULL, 9);

    if (effect != NULL) {
        memcpy(effect + 0x24, effect + 0x18, sizeof(Vec));
        memcpy(effect + 0x18, target, sizeof(Vec));
    }
}

BOOL fn_8002D82C(u8* group) {
    GXTexObj texObj;
    Vec eye;
    GXTlutObj tlutObj;
    Mtx ident;
    ParticleUV* uvs = (ParticleUV*)lbl_800F78C0;
    ParticleUV* uv;
    u8* paused;
    u8* node;
    u8* base;
    u8* tex;
    s32 alive = 0;
    s32 idx;
    s32 i;
    s32 c;

    base = *(u8**)(group + 0x10);
    node = *(u8**)(group + 0xC);
    idx = node[0x4D];
    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetTevOrder(0, 0, 1, 4);
        tex = base + ((TextureBody*)(base + 4))[idx].unk1C * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, 0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
        }
        GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
        GXLoadTexObj(&texObj, 1);
    }

    PSMTXIdentity(ident);
    GXLoadPosMtxImm(ident, 0);
    GXSetCullMode(0);
    GXSetZMode(1, 7, 0);
    GXSetBlendMode(1, 4, 1, 0);
    paused = lbl_80366158;
    do {
        if (*(s16*)(node + 0x4A) == 0) {
            continue;
        }
        alive++;
        if (*(s16*)(node + 0x48) != 0) {
            *(s16*)(node + 0x48) -= (paused[0x28] == 0);
            continue;
        }
        PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &eye);
        GXBegin(0x80, 0, 4);
        GXPosition3f32(eye.x - *(f32*)(node + 0x38), eye.y - *(f32*)(node + 0x3C), eye.z);
        GXColor1u32(*(u32*)(node + 0x40));
        uv = &uvs[node[0x4F] & 3];
        GXTexCoord2f32(uv->u, uv->v);
        GXPosition3f32(eye.x + *(f32*)(node + 0x3C), eye.y - *(f32*)(node + 0x38), eye.z);
        GXColor1u32(*(u32*)(node + 0x40));
        uv = &uvs[(node[0x4F] >> 2) & 3];
        GXTexCoord2f32(uv->u, uv->v);
        GXPosition3f32(eye.x + *(f32*)(node + 0x38), eye.y + *(f32*)(node + 0x3C), eye.z);
        GXColor1u32(*(u32*)(node + 0x40));
        uv = &uvs[(node[0x4F] >> 4) & 3];
        GXTexCoord2f32(uv->u, uv->v);
        GXPosition3f32(eye.x - *(f32*)(node + 0x3C), eye.y + *(f32*)(node + 0x38), eye.z);
        GXColor1u32(*(u32*)(node + 0x40));
        uv = &uvs[(node[0x4F] >> 6) & 3];
        GXTexCoord2f32(uv->u, uv->v);
        if (paused[0x28] != 0) {
            continue;
        }
        *(s16*)(node + 0x4A) -= 1;
        for (i = 0; i < 3; i++) {
            c = node[0x40 + i] + (s8)node[0x44 + i];
            if (c < 0) {
                c = 0;
            } else if (c > 0xFF) {
                c = 0xFF;
            }
            node[0x40 + i] = c;
            *(f32*)(node + 0x1C + i * 4) = *(f32*)(node + 0x28 + i * 4) / *(f32*)(node + 0x34);
            *(f32*)(node + 0x10 + i * 4) = *(f32*)(node + 0x10 + i * 4) + *(f32*)(node + 0x1C + i * 4);
            *(f32*)(node + 0x4 + i * 4) = *(f32*)(node + 0x4 + i * 4) + *(f32*)(node + 0x10 + i * 4);
        }
        c = node[0x40 + i] + (s8)node[0x44 + i];
        if (c < 0) {
            c = 0;
        } else if (c > 0xFF) {
            c = 0xFF;
        }
        node[0x40 + i] = c;
        if (*(s16*)(node + 0x4A) <= *(s32*)(group + 0x30) && node[0x47] == 0) {
            node[0x47] = -0x100 / *(s16*)(node + 0x4A);
        }
    } while ((node = *(u8**)node) != NULL);

    GXLoadPosMtxImm(lbl_8017FFE0, 0);
    return alive == 0;
}

void spawnDaisyStarEffect(Vec* from, Vec* to, u8* desc) {
    f32 scaleLo;
    f32 velLo;
    f32 velRange;
    s32* c = (s32*)desc;
    ParticleGroup* g;
    u8* gb;
    u8* node;
    Vec unit;
    s32 lo;
    s32 range;
    s32 lifeLo;
    s32 lifeRange;
    s32 delayLo;
    s32 delayRange;
    s32 angle;
    s32 v;
    f32 scaleRange;
    f32 turnLo1;
    f32 turnHi1;
    f32 turnLo2;
    f32 turnHi2;
    f32 spinLo;
    f32 spinRange;
    f32 aLo;
    f32 aRange;
    f32 bLo;
    f32 bRange;
    f32 radLo;
    f32 radRange;
    f32 cLo;
    f32 cRange;
    f32 dLo;
    f32 dRange;
    f32 posLo;
    f32 posRange;
    f32 val;
    f32 radius;
    f32 cs;
    f32 sn;
    s32 sign = 1;

    g = fn_800337CC(lbl_803CBC80, c[2], TRUE);
    g = linkNewGroupOrNull(g, fn_8002C56C, 0xA, 0x80, 0);
    if (g != NULL) {
        gb = (u8*)g;
        lo = (s32)((f32)c[4] * ((f32)c[5] / 100000.0f));
        range = (s32)((f32)c[4] * ((f32)c[6] / 100000.0f) - (f32)lo);
        lifeLo = c[9];
        lifeRange = c[10] - lifeLo;
        delayLo = c[11];
        delayRange = c[12] - delayLo;
        scaleLo = (f32)c[7] / 100000.0f;
        scaleRange = (f32)(c[8] - c[7]) / 100000.0f;
        turnLo1 = (f32)c[15] / 100000.0f;
        turnHi1 = (f32)c[16] / 100000.0f;
        turnLo2 = (f32)c[17] / 100000.0f;
        turnHi2 = (f32)c[18] / 100000.0f;
        spinLo = (f32)c[21] / 100000.0f;
        spinRange = (f32)(c[22] - c[21]) / 100000.0f;
        velLo = (f32)c[19] / 100000.0f;
        velRange = (f32)(c[20] - c[19]) / 100000.0f;
        aLo = (f32)c[25] / 100000.0f;
        aRange = (f32)(c[26] - c[25]) / 100000.0f;
        bLo = (f32)c[27] / 100000.0f;
        bRange = (f32)(c[28] - c[27]) / 100000.0f;
        radLo = (f32)c[13] / 100000.0f;
        radRange = (f32)(c[14] - c[13]) / 100000.0f;
        cLo = (f32)c[23] / 100000.0f;
        cRange = (f32)(c[24] - c[23]) / 100000.0f;
        dLo = (f32)c[29] / 100000.0f;
        dRange = (f32)(c[30] - c[29]) / 100000.0f;
        posLo = (f32)c[31] / 100000.0f;
        posRange = (f32)(c[32] - c[31]) / 100000.0f;
        g->texture = c[0];
        *(s32*)(gb + 0x3C) = c[1];
        *(s16*)(gb + 0x40) = c[4];
        *(f32*)(gb + 0x18) = from->x;
        *(f32*)(gb + 0x1C) = from->y;
        *(f32*)(gb + 0x20) = from->z;
        *(f32*)(gb + 0x24) = to->x;
        *(f32*)(gb + 0x28) = to->y;
        *(f32*)(gb + 0x2C) = to->z;
        PSVECSubtract(to, from, (Vec*)(gb + 0x30));
        node = (u8*)g->nodes;
        do {
            *(u16*)(node + 0x3A) = c[3] * rand() / 0x7FFF;
            angle = lo + range * rand() / 0x7FFF;
            v = (s32)((f32)angle * (scaleLo + scaleRange * (f32)rand() / 32767.0f));
            *(s16*)(node + 0x3C) = *(s16*)(node + 0x42) = v;
            *(s16*)(node + 0x3E) = *(s16*)(node + 0x44) = angle - *(u16*)(node + 0x42);
            *(s16*)(node + 0x40) = *(s16*)(node + 0x46) = lifeLo + lifeRange * rand() / 0x7FFF;
            *(f32*)(node + 0x10) = velLo + velRange * (f32)rand() / 32767.0f;
            *(f32*)(node + 0x14) = 0.0f;
            *(f32*)(node + 0x18) = 0.0f;
            fn_800332B8((Vec*)(node + 0x10), (Vec*)(node + 0x10), turnLo1, turnHi1, turnLo2, turnHi2);
            *(f32*)(node + 0x10) = *(f32*)(node + 0x10) * (f32)sign;
            sign *= -1;
            PSVECNormalize((Vec*)(node + 0x10), &unit);
            PSVECScale(&unit, posLo + posRange * (f32)rand() / 32767.0f, (Vec*)(node + 0x4));
            *(f32*)(node + 0x24) = aLo + aRange * (f32)rand() / 32767.0f;
            *(f32*)(node + 0x28) = (bLo + bRange * (f32)rand() / 32767.0f) - *(f32*)(node + 0x24);
            *(f32*)(node + 0x2C) = dLo + dRange * (f32)rand() / 32767.0f;
            *(f32*)(node + 0x34) = cLo + cRange * (f32)rand() / 32767.0f;
            val = spinLo + spinRange * (f32)rand() / 32767.0f;
            angle = (s32)(0.5f + 2048.0f * val / 360.0f);
            radius = 1.4142135f * ((radLo + radRange * (f32)rand() / 32767.0f) / 2.0f);
            cs = fn_800335EC(angle - 0x600);
            sn = fn_800335EC(angle);
            *(f32*)(node + 0x1C) = radius * cs;
            *(f32*)(node + 0x20) = radius * sn;
            *(s32*)(node + 0x30) = -1;
            *(s16*)(node + 0x38) = (rand() & 1) ? 0x123 : 0x321;
            *(s16*)(node + 0x48) = delayLo + delayRange * rand() / 0x7FFF;
        } while ((node = *(u8**)node) != NULL);
    }
}

void setDaisyStarEffectTarget(Vec* target) {
    u8* effect = (u8*)findGroupAfter(NULL, 0xA);

    if (effect != NULL && *(u16*)(effect + 0x40) != 0) {
        ((Vec*)(effect + 0x24))->x = target->x;
        ((Vec*)(effect + 0x24))->y = target->y;
        ((Vec*)(effect + 0x24))->z = target->z;
        PSVECSubtract((Vec*)(effect + 0x24), (Vec*)(effect + 0x18), (Vec*)(effect + 0x30));
    }
}

BOOL fn_8002C56C(u8* group) {
    GXTexObj texObj;
    Mtx ident;
    Mtx rot;
    u8* node;
    u8* base;
    u8* tex;
    u8* paused;
    ParticleUV* uvs = (ParticleUV*)lbl_800F78C0;
    ParticleUV* uv;
    Vec v2;
    Vec delta;
    Vec v1;
    GXTlutObj tlutObj;
    s32 alive = 0;
    s32 idx;
    s32 rem;
    u32 elapsed;
    s32 total;
    s32 angle;
    f32 s;
    f32 e;

    base = *(u8**)(group + 0x10);
    node = *(u8**)(group + 0xC);
    idx = *(s32*)(group + 0x3C);
    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetTevOrder(0, 0, 1, 4);
        tex = base + ((TextureBody*)(base + 4))[idx].unk1C * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, 0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
        }
        GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
        GXLoadTexObj(&texObj, 1);
    }

    PSMTXIdentity(ident);
    GXLoadPosMtxImm(ident, 0);
    GXSetCullMode(0);
    GXSetZMode(1, 7, 0);
    GXSetBlendMode(1, 4, 1, 0);
    paused = lbl_80366158;
    if (paused[0x28] == 0 && *(u16*)(group + 0x40) != 0) {
        *(u16*)(group + 0x40) -= 1;
    }

    do {
        if (*(u16*)(node + 0x40) == 0) {
            continue;
        }
        alive++;
        rem = *(u16*)(node + 0x3C) + *(u16*)(node + 0x3E) + *(u16*)(node + 0x40);
        total = *(u16*)(node + 0x42) + *(u16*)(node + 0x46) + *(u16*)(node + 0x44);
        elapsed = total - rem;
        if (*(u16*)(node + 0x3A) != 0) {
            *(u16*)(node + 0x3A) -= (paused[0x28] == 0);
            continue;
        }
        if (*(u16*)(node + 0x3C) != 0) {
            s = 1.0f - easeCos((f32)*(u16*)(node + 0x3C) / (f32)*(u16*)(node + 0x42));
            PSVECAdd((Vec*)(group + 0x30), (Vec*)(node + 0x4), &v1);
            PSVECScale(&v1, *(f32*)(node + 0x2C) * s, &v2);
            PSVECScale((Vec*)(node + 0x10), *(f32*)(node + 0x24) * s, &delta);
            *(u16*)(node + 0x3C) -= (paused[0x28] == 0);
        } else if (*(u16*)(node + 0x3E) != 0) {
            e = easeCos((f32)*(u16*)(node + 0x3E) / (f32)*(u16*)(node + 0x44));
            PSVECAdd((Vec*)(group + 0x30), (Vec*)(node + 0x4), &v1);
            PSVECScale(&v1, 1.0 - e + *(f32*)(node + 0x2C) * e, &v2);
            PSVECScale((Vec*)(node + 0x10), *(f32*)(node + 0x24) * e, &delta);
            *(u16*)(node + 0x3E) -= (paused[0x28] == 0);
        } else {
            e = easeCos((f32)*(u16*)(node + 0x40) / (f32)*(u16*)(node + 0x46));
            PSVECAdd((Vec*)(group + 0x30), (Vec*)(node + 0x4), &v1);
            memcpy(&v2, &v1, sizeof(Vec));
            PSVECScale((Vec*)(node + 0x10), *(f32*)(node + 0x28) * (1.0f - e), &delta);
            *(u16*)(node + 0x40) -= (paused[0x28] == 0);
        }

        if ((u16)(total - elapsed) < *(u16*)(node + 0x48)) {
            node[0x33] = (u16)(total - elapsed) * 0xFF / *(u16*)(node + 0x48);
        }
        angle = (s32)(*(f32*)(node + 0x34) * (f32)elapsed) & 0xFFFF;
        if (angle != 0) {
            PSMTXRotAxisRad(rot, &v1, 0.017453292f * (f32)(u16)angle);
            PSMTXMultVec(rot, &delta, &delta);
        }
        PSVECAdd((Vec*)(group + 0x18), &v2, &v2);
        PSVECAdd(&v2, &delta, &v2);
        PSMTXMultVec(lbl_8017FFE0, &v2, &v2);

        GXBegin(0x80, 0, 4);
        GXPosition3f32(v2.x - *(f32*)(node + 0x1C), v2.y - *(f32*)(node + 0x20), v2.z);
        GXColor1u32(*(u32*)(node + 0x30));
        uv = &uvs[(*(u16*)(node + 0x38) & 0xF)];
        GXTexCoord2f32(uv->u, uv->v);
        GXPosition3f32(v2.x + *(f32*)(node + 0x20), v2.y - *(f32*)(node + 0x1C), v2.z);
        GXColor1u32(*(u32*)(node + 0x30));
        uv = &uvs[((*(u16*)(node + 0x38) >> 4) & 0xF)];
        GXTexCoord2f32(uv->u, uv->v);
        GXPosition3f32(v2.x + *(f32*)(node + 0x1C), v2.y + *(f32*)(node + 0x20), v2.z);
        GXColor1u32(*(u32*)(node + 0x30));
        uv = &uvs[((*(u16*)(node + 0x38) >> 8) & 0xF)];
        GXTexCoord2f32(uv->u, uv->v);
        GXPosition3f32(v2.x - *(f32*)(node + 0x20), v2.y + *(f32*)(node + 0x1C), v2.z);
        GXColor1u32(*(u32*)(node + 0x30));
        uv = &uvs[((*(u16*)(node + 0x38) >> 12) & 0xF)];
        GXTexCoord2f32(uv->u, uv->v);
    } while ((node = *(u8**)node) != NULL);

    GXLoadPosMtxImm(lbl_8017FFE0, 0);
    return alive == 0;
}

void fn_8002C2D0(Vec* pos, Vec* dir, u8* cfg) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    found = findGroupAfter(NULL, 5);
    if (found != NULL) {
        g = fn_800337CC(&tmp, *(s32*)(cfg + 0x8), TRUE);
        if (g != NULL) {
            fn_8002BC84(g, pos, dir, cfg);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = fn_800337CC(lbl_803CBC80, *(s32*)(cfg + 0x8), TRUE);
        g = linkNewGroup(g, fn_80031034, 5, 0x11, 0);
        if (g != NULL) {
            g->_18 = 0;
            fn_8002BC84(g, pos, dir, cfg);
        }
    }
}

void fn_8002BC84(void* group, Vec* pos, Vec* dir, u8* cfg) {
    s32* c = (s32*)cfg;
    u8* node = *(u8**)((u8*)group + 0xC);
    Mtx rot;
    Vec vs[2] = {{0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};
    f32 angle;
    f32 base;
    f32 range;
    f32 theta;
    f32 spin;
    f32 half;
    f32 s;
    f32 co;

    *(s32*)((u8*)group + 0x10) = c[0];
    base = (f32)c[13] / 100000.0f;
    range = (f32)(c[14] - c[13]) / 100000.0f;
    PSVECNormalize(dir, &vs[1]);
    spin = (f32)acos(PSVECDotProduct(&vs[0], &vs[1]));
    PSVECCrossProduct(&vs[0], &vs[1], &vs[1]);
    PSMTXRotAxisRad(rot, &vs[1], spin);
    angle = 360.0f * (f32)rand() / (f32)c[2] / 32767.0f;
    half = (f32)c[3] / 100000.0f;
    do {
        if (c[2] == 1) {
            memcpy(node + 0x4, pos, sizeof(Vec));
            memcpy(node + 0x10, dir, sizeof(Vec));
            PSVECScale((Vec*)(node + 0x10), (f32)c[4] / 100000.0f * (0.95f + 0.1f * (f32)rand() / 32767.0f),
                       (Vec*)(node + 0x10));
        } else {
            vs[1].x = 0.0f;
            vs[1].y = (f32)cos(angle);
            vs[1].z = (f32)sin(angle);
            angle += 360.0f / (f32)c[2];
            PSMTXMultVec(rot, &vs[1], &vs[1]);
            PSVECScale(&vs[1], (f32)c[15] / 100000.0f, &vs[1]);
            PSVECAdd(pos, &vs[1], (Vec*)(node + 0x4));
            PSVECScale(&vs[1], base + range * (f32)rand() / 32767.0f, (Vec*)(node + 0x10));
            PSVECScale(dir, (f32)c[4] / 100000.0f * (0.95f + 0.1f * (f32)rand() / 32767.0f), &vs[1]);
            PSVECAdd((Vec*)(node + 0x10), &vs[1], (Vec*)(node + 0x10));
        }
        theta = 3.1415927f * ((f32)c[11] / 100000.0f) / 180.0f * (f32)(0x3FFF - rand()) / 32767.0f;
        s = sin(theta);
        co = cos(theta);
        *(f32*)(node + 0x38) = half * (s - co);
        *(f32*)(node + 0x3C) = half * (co + s);
        *(f32*)(node + 0x1C) = 0.01f * (f32)(8 - rand() % 16) + (f32)c[3] / 100000.0f;
        *(f32*)(node + 0x20) = (f32)c[8] / 100000.0f;
        *(f32*)(node + 0x24) = (f32)c[9] / 100000.0f;
        *(s32*)(node + 0x2C) = c[6] - c[7];
        *(f32*)(node + 0x28) = (f32)c[5] / 100000.0f * (1.0f - 0.01f * lbl_803CB80C + 0.02 * lbl_803CB80C * (rand() % 256) / 256.0);
        *(s32*)(node + 0x40) = c[12];
        *(s32*)(node + 0x30) = c[10];
        *(f32*)(node + 0x34) = 0.0f;
        node[0x44] = 0;
        *(s16*)(node + 0x48) = *(s16*)(node + 0x4A) = c[6];
        node[0x4C] = 1;
        node[0x4E] = 0;
        node[0x4D] = c[1];
        node[0x4F] = 0;
    } while ((node = *(u8**)node) != NULL);
}

void fn_8002B7F8(Vec* src, u8* desc, u8 flag) {
    ParticleGroup listA;
    ParticleGroup listB;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleGroup* second;
    u8* gb;
    u8* tail;
    s32* c = (s32*)desc;

    if (((u8*)&g_d_GameSettings)[0x55] != 0) {
        return;
    }
    found = findGroupAfter(NULL, 0xE);
    if (found != NULL) {
        g = fn_800337CC(&listA, c[18], TRUE);
        if (g != NULL) {
            gb = (u8*)g;
            if (flag && c[2] != 0) {
                second = fn_800337CC(&listB, c[2], TRUE);
                if (second == NULL) {
                    *(ParticleNode**)(gb + 0x18) = NULL;
                    *(u16*)(gb + 0x1C) = 0;
                } else {
                    *(ParticleNode**)(gb + 0x18) = second->nodes;
                    *(u16*)(gb + 0x1C) = second->count;
                }
            } else {
                *(ParticleNode**)(gb + 0x18) = NULL;
                *(u16*)(gb + 0x1C) = 0;
            }
            fn_8002B400(gb, desc, src);
            tail = (u8*)found->nodes;
            while (*(u8**)tail != NULL) {
                tail = *(u8**)tail;
            }
            *(u8**)tail = (u8*)((ParticleGroup*)gb)->nodes;
            found->count += c[18];
            if (*(u8**)((u8*)found + 0x18) != NULL) {
                tail = *(u8**)((u8*)found + 0x18);
                while (*(u8**)tail != NULL) {
                    tail = *(u8**)tail;
                }
                *(u8**)tail = *(u8**)(gb + 0x18);
            } else {
                *(u8**)((u8*)found + 0x18) = *(u8**)(gb + 0x18);
            }
            *(u16*)((u8*)found + 0x1C) += *(u16*)(gb + 0x1C);
        }
    } else {
        g = fn_800337CC(lbl_803CBC80, c[18], TRUE);
        g = linkNewGroup(g, fn_8002B014, 0xE, 0x80, 0);
        if (g != NULL) {
            gb = (u8*)g;
            g->texture = c[0];
            if (flag) {
                second = fn_800337CC(&listA, c[2], TRUE);
                if (second == NULL) {
                    return;
                }
                *(ParticleNode**)(gb + 0x18) = second->nodes;
                *(u16*)(gb + 0x1C) = c[2];
            } else {
                *(ParticleNode**)(gb + 0x18) = NULL;
                *(u16*)(gb + 0x1C) = 0;
            }
            fn_8002B400((u8*)g, desc, src);
        }
    }
}

void fn_8002B400(u8* group, u8* desc, Vec* src) {
    u8* node;
    s32 delay;
    s32 i;
    f32 w;
    f64 base1;
    s32* c = (s32*)desc;
    f32* d = (f32*)desc;

    delay = i = 0;
    node = *(u8**)(group + 0xC);
    base1 = -0.1;
    do {
        node[0x4E] = 0;
        *(s16*)(node + 0x4A) = (s16)c[19];
        node[0x4D] = (u8)c[17];
        w = d[21];
        *(f32*)(node + 0x3C) = w;
        *(f32*)(node + 0x38) = w;
        node[0x42] = 0xFF;
        node[0x41] = 0xFF;
        node[0x40] = 0xFF;
        node[0x43] = (u8)c[24];
        node[0x4C] = 2;
        *(f32*)(node + 0x4) = src->x;
        *(f32*)(node + 0x8) = base1 + -src->y;
        *(f32*)(node + 0xC) = src->z;
        *(s16*)(node + 0x1C) = (s16)c[20];
        *(s16*)(node + 0x1E) = (s16)c[19];
        *(f32*)(node + 0x10) = (d[22] - d[21]) / (f32)*(s16*)(node + 0x1C);
        *(s16*)(node + 0x18) = (s16)((c[25] - c[24]) / *(s16*)(node + 0x1C));
        *(f32*)(node + 0x14) = (d[23] - d[22]) / (f32)(*(s16*)(node + 0x1E) - *(s16*)(node + 0x1C));
        *(s16*)(node + 0x1A) = (s16)((c[26] - c[25]) / (*(s16*)(node + 0x1E) - *(s16*)(node + 0x1C)));
        *(s16*)(node + 0x48) = delay;
    } while ((node = *(u8**)node) != NULL);

    {
    f32 half = 0.017453292f;
    f64 base = -0.1;
    f32 k = 0.5f;

    node = *(u8**)(group + 0x18);
    while (node != NULL) {
        node[0x4E] = 0;
        *(s16*)(node + 0x4A) = (s16)c[3];
        node[0x4D] = (u8)c[1];
        *(f32*)(node + 0x38) = d[8];
        *(f32*)(node + 0x3C) = d[5];
        node[0x42] = 0xFF;
        node[0x41] = 0xFF;
        node[0x40] = 0xFF;
        node[0x43] = (u8)c[11];
        node[0x4C] = 1;
        *(f32*)(node + 0x4) = d[14] * (f32)cos((half * d[15] + (f32)i * (half * (d[16] / (f32)c[2])))) + src->x;
        *(f32*)(node + 0x8) = base + (-src->y - *(f32*)(node + 0x3C) * k);
        *(f32*)(node + 0xC) = d[14] * (f32)sin((half * d[15] + (f32)i * (half * (d[16] / (f32)c[2])))) + src->z;
        *(s16*)(node + 0x24) = (s16)c[4];
        *(s16*)(node + 0x26) = (s16)c[3];
        *(f32*)(node + 0x10) = (d[6] - d[5]) / (f32)*(s16*)(node + 0x24);
        *(f32*)(node + 0x18) = (d[9] - d[8]) / (f32)*(s16*)(node + 0x24);
        *(s16*)(node + 0x20) = (s16)((c[12] - c[11]) / *(s16*)(node + 0x24));
        *(f32*)(node + 0x14) = (d[7] - d[6]) / (f32)(*(s16*)(node + 0x26) - *(s16*)(node + 0x24));
        *(f32*)(node + 0x1C) = (d[10] - d[9]) / (f32)(*(s16*)(node + 0x26) - *(s16*)(node + 0x24));
        *(s16*)(node + 0x22) = (s16)((c[13] - c[12]) / (*(s16*)(node + 0x26) - *(s16*)(node + 0x24)));
        *(s16*)(node + 0x48) = delay;
        delay += 2;
        i++;
        node = *(u8**)node;
    }
    }
}

BOOL fn_8002B014(u8* group) {
    u8* node;
    u8** link;
    u8* removedHead;
    u8* removedTail;
    u8* tail;
    s32 alive = 0;
    u32 count;

    count = *(u16*)(group + 0x14) & 0xFFF;
    if (count != 0) {
        node = fn_80031F34(*(u8**)(group + 0xC), *(u16*)(group + 0x14) & 0xFFF);
        *(u8**)(group + 0xC) = node;
        link = (u8**)(group + 0xC);
        removedHead = NULL;
        removedTail = NULL;
        do {
            if (*(s16*)(node + 0x4A) != 0) {
                if (*(s16*)(node + 0x48) <= 0) {
                    if (fn_8002AC68(group, node)) {
                        *link = *(u8**)node;
                        if (removedTail != NULL) {
                            *(u8**)removedTail = node;
                        } else {
                            removedHead = node;
                        }
                        removedTail = node;
                        *(u8**)node = NULL;
                        ((ParticleGroup*)group)->count -= 1;
                    } else {
                        link = (u8**)node;
                        alive++;
                    }
                } else {
                    *(s16*)(node + 0x48) -= 1;
                    link = (u8**)node;
                    alive++;
                }
            }
        } while ((node = *link) != NULL);

        if (removedHead != NULL) {
            node = removedHead;
            do {
                node[0x4C] = 0;
                *(s16*)(node + 0x48) = 0;
                node = *(u8**)node;
            } while (node != NULL);
            fn_80033794(removedHead);
        }
    }

    count = *(u16*)(group + 0x1C);
    if (count != 0) {
        node = fn_80031F34(*(u8**)(group + 0x18), *(u16*)(group + 0x1C));
        *(u8**)(group + 0x18) = node;
        link = (u8**)(group + 0x18);
        removedHead = removedTail = NULL;
        do {
            if (*(s16*)(node + 0x4A) != 0) {
                if (*(s16*)(node + 0x48) <= 0) {
                    if (fn_8002A85C(group, node)) {
                        *link = *(u8**)node;
                        if (removedTail != NULL) {
                            *(u8**)removedTail = node;
                        } else {
                            removedHead = node;
                        }
                        removedTail = node;
                        *(u8**)node = NULL;
                        *(u16*)(group + 0x1C) -= 1;
                    } else {
                        link = (u8**)node;
                        alive++;
                    }
                } else {
                    *(s16*)(node + 0x48) -= 1;
                    link = (u8**)node;
                    alive++;
                }
            }
        } while ((node = *link) != NULL);

        if (removedHead != NULL) {
            node = removedHead;
            do {
                node[0x4C] = 0;
                *(s16*)(node + 0x48) = 0;
                node = *(u8**)node;
            } while (node != NULL);
            fn_80033794(removedHead);
        }
    }
    return alive == 0;
}

u8 fn_8002AC68(u8* group, u8* item) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    Vec corners[4];
    u8* base = *(u8**)(group + 0x10);
    u8* tex;
    s32 alpha;
    s32 idx = item[0x4D];
    s32 k;

    corners[0].x = -*(f32*)(item + 0x38) * 0.5f;
    corners[0].z = *(f32*)(item + 0x3C) * 0.5f;
    corners[1].x = *(f32*)(item + 0x38) * 0.5f;
    corners[1].z = *(f32*)(item + 0x3C) * 0.5f;
    corners[2].x = *(f32*)(item + 0x38) * 0.5f;
    corners[2].z = -*(f32*)(item + 0x3C) * 0.5f;
    corners[3].x = -*(f32*)(item + 0x38) * 0.5f;
    corners[3].z = -*(f32*)(item + 0x3C) * 0.5f;
    corners[3].y = 0.0f;
    corners[2].y = 0.0f;
    corners[1].y = 0.0f;
    corners[0].y = 0.0f;

    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetTevOrder(0, 0, 1, 4);
        tex = base + ((TextureBody*)(base + 4))[idx].unk1C * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, 0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
        }
        GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
        GXLoadTexObj(&texObj, 1);
    }

    GXSetZMode(1, 3, 0);
    GXSetBlendMode(1, 4, 6, 0);
    GXBegin(0x80, 0, 4);
    for (k = 0; k < 4; k++) {
        u16* uv;

        GXPosition3f32(*(f32*)(item + 0x4) + corners[k].x, *(f32*)(item + 0x8) + corners[k].y, *(f32*)(item + 0xC) + corners[k].z);
        GXColor1u32(*(u32*)(item + 0x40));
        uv = (u16*)(lbl_800F7860 + (item[0x4E] + k) * 4);
        GXTexCoord2f32((f32)uv[0], (f32)uv[1]);
    }

    alpha = item[0x43];
    if (*(s16*)(item + 0x1E) - *(s16*)(item + 0x4A) < *(s16*)(item + 0x1C)) {
        *(f32*)(item + 0x38) = *(f32*)(item + 0x38) + *(f32*)(item + 0x10);
        *(f32*)(item + 0x3C) = *(f32*)(item + 0x38);
        alpha += *(s16*)(item + 0x18);
    } else {
        *(f32*)(item + 0x38) = *(f32*)(item + 0x38) + *(f32*)(item + 0x14);
        *(f32*)(item + 0x3C) = *(f32*)(item + 0x38);
        alpha += *(s16*)(item + 0x1A);
    }
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha > 0xFF) {
        alpha = 0xFF;
    }
    item[0x43] = (u8)alpha;
    *(s16*)(item + 0x4A) -= 1;
    return *(s16*)(item + 0x4A) == 0;
}

u8 fn_8002A85C(u8* group, u8* item) {
    ParticleGroup* emitter = (ParticleGroup*)group;
    GlowParticle* p = (GlowParticle*)item;
    s32 alpha;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
    fn_8003403C(p->w, p->h);
    fn_80033CC8(p, emitter->texture);
    alpha = p->color[3];
    if (p->life - p->remaining < p->switchAge) {
        p->w += p->growWA;
        p->h += p->growHA;
        alpha += p->fadeA;
        p->pos.y -= p->growHA / 2;
    } else {
        p->w += p->growWB;
        p->h += p->growHB;
        alpha += p->fadeB;
        p->pos.y -= p->growHB / 2;
    }
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha > 255) {
        alpha = 255;
    }
    p->color[3] = alpha;
    p->remaining--;
    return p->remaining == 0;
}

void fn_8002A1CC(Vec* pos, u8* cfg) {
    f32 step;
    f32 yaw;
    s32* c = (s32*)cfg;
    ParticleGroup* g;
    u8* node;
    s32 left;
    s32 life;
    s32 lifeRange;
    f32 speedLo;
    f32 speedRange;
    f32 boostLo;
    f32 boostRange;
    f32 aLo;
    f32 aRange;
    f32 cLo;
    f32 cRange;
    f32 bLo;
    f32 bRange;
    f32 dLo;
    f32 dRange;
    f32 pitch;

    g = fn_800337CC(lbl_803CBC80, c[2], TRUE);
    g = linkNewGroupOrNull(g, fn_80029CC8, 0xB, 0x80, 0);
    if (g != NULL) {
        g->texture = c[0];
        memcpy((u8*)g + 0x18, pos, sizeof(Vec));
        speedLo = (f32)c[7] / 100000.0f;
        speedRange = (f32)c[8] / 100000.0f - speedLo;
        boostLo = (f32)c[9] / 100000.0f;
        boostRange = (f32)c[10] / 100000.0f - boostLo;
        aLo = (f32)c[11] / 100000.0f;
        aRange = (f32)c[12] / 100000.0f - aLo;
        cLo = (f32)c[15] / 100000.0f;
        cRange = (f32)c[16] / 100000.0f - cLo;
        bLo = (f32)c[13] / 100000.0f;
        bRange = (f32)c[14] / 100000.0f - bLo;
        dLo = (f32)c[17] / 100000.0f;
        dRange = (f32)c[18] / 100000.0f - dLo;
        left = c[3];
        lifeRange = c[6] - c[5];
        step = 360.0f / (f32)(s32)(f32)sqrt((f64)c[3]);
        pitch = -180.0f;
        yaw = pitch;
        node = (u8*)g->nodes;
        do {
            node[0x4D] = c[1];
            if (left-- != 0) {
                *(s16*)(node + 0x48) = 0;
            } else {
                *(s16*)(node + 0x48) = c[4] * rand() / 0x7FFF;
            }
            *(s16*)(node + 0x46) = *(s16*)(node + 0x4A) = c[5] + lifeRange * rand() / 0x7FFF;
            memcpy(node + 0x4, pos, sizeof(Vec));
            fn_800332B8(NULL, (Vec*)(node + 0x10), yaw, yaw + step, pitch, pitch + step);
            yaw += step;
            if (yaw >= 180.0f) {
                pitch += step;
                yaw -= 360.0f;
                if (pitch >= 180.0f) {
                    pitch -= 360.0f;
                }
            }
            PSVECScale((Vec*)(node + 0x10), boostLo + boostRange * (f32)rand() / 32767.0f, (Vec*)(node + 0x1C));
            PSVECScale((Vec*)(node + 0x10), speedLo + speedRange * (f32)rand() / 32767.0f, (Vec*)(node + 0x10));
            *(f32*)(node + 0x28) = aLo + aRange * (f32)rand() / 32767.0f;
            *(f32*)(node + 0x2C) = bLo + bRange * (f32)rand() / 32767.0f;
            *(f32*)(node + 0x30) = (cLo + cRange * (f32)rand() / 32767.0f) - *(f32*)(node + 0x28);
            *(f32*)(node + 0x34) = (dLo + dRange * (f32)rand() / 32767.0f) - *(f32*)(node + 0x2C);
            *(s32*)(node + 0x40) = c[19];
            node[0x44] = node[0x43];
        } while ((node = *(u8**)node) != NULL);
    }
}

BOOL fn_80029CC8(u8* group) {
    Mtx ident = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}};
    struct {
        Vec perp;
        Vec quad[4];
    } corners;
    Vec proj;
    GXTexObj texObj;
    Vec eye;
    Vec p;
    GXTlutObj tlutObj;
    u8* node;
    u8* base;
    u8* tex;
    s32 count;
    s32 idx;
    s32 elapsed;
    f32 scaleA;
    f32 scaleB;

    count = *(u16*)(group + 0x14) & 0xFFF;
    GXLoadPosMtxImm(ident, 0);
    GXSetZMode(1, 7, 1);
    GXSetBlendMode(1, 4, 1, 0);
    PSMTXMultVec(lbl_8017FFE0, (Vec*)(group + 0x18), &eye);
    base = *(u8**)(group + 0x10);
    node = *(u8**)(group + 0xC);
    idx = node[0x4D];
    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetTevOrder(0, 0, 1, 4);
        tex = base + ((TextureBody*)(base + 4))[idx].unk1C * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, 0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
        }
        GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
        GXLoadTexObj(&texObj, 1);
    }

    while (node != NULL) {
        if (*(s16*)(node + 0x48) != 0) {
            *(s16*)(node + 0x48) -= 1;
        } else if (*(s16*)(node + 0x4A) != 0) {
            PSVECAdd((Vec*)(node + 0x10), (Vec*)(node + 0x1C), (Vec*)(node + 0x10));
            PSVECAdd((Vec*)(node + 0x4), (Vec*)(node + 0x10), (Vec*)(node + 0x4));
            node[0x43] = node[0x44] * *(s16*)(node + 0x4A) / *(s16*)(node + 0x46);
            if (eye.z <= -1.0f) {
                PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &p);
                proj.x = eye.x * p.z / eye.z;
                proj.y = eye.y * p.z / eye.z;
                proj.z = p.z;
                PSVECSubtract(&p, &proj, &proj);
                corners.perp.x = -proj.y;
                corners.perp.y = proj.x;
                corners.perp.z = 0.0f;
                proj.z = 0.0f;
                elapsed = *(s16*)(node + 0x46) - *(s16*)(node + 0x4A);
                scaleA = *(f32*)(node + 0x28) + *(f32*)(node + 0x30) * (f32)elapsed / (f32)*(s16*)(node + 0x46);
                scaleB = *(f32*)(node + 0x2C) + *(f32*)(node + 0x34) * (f32)elapsed / (f32)*(s16*)(node + 0x46);
                PSVECScale(&proj, scaleB, &proj);
                PSVECScale(&corners.perp, scaleA / 2.0f, &corners.perp);
                PSVECAdd(&p, &corners.perp, &corners.quad[0]);
                PSVECSubtract(&p, &corners.perp, &corners.quad[1]);
                PSVECSubtract(&corners.quad[1], &proj, &corners.quad[2]);
                PSVECSubtract(&corners.quad[0], &proj, &corners.quad[3]);
                GXBegin(0x80, 0, 4);
                GXPosition3f32(corners.quad[0].x, corners.quad[0].y, corners.quad[0].z);
                GXColor1u32(*(u32*)(node + 0x40));
                GXTexCoord2f32(0.0f, 1.0f);
                GXPosition3f32(corners.quad[1].x, corners.quad[1].y, corners.quad[1].z);
                GXColor1u32(*(u32*)(node + 0x40));
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(corners.quad[2].x, corners.quad[2].y, corners.quad[2].z);
                GXColor1u32(*(u32*)(node + 0x40));
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(corners.quad[3].x, corners.quad[3].y, corners.quad[3].z);
                GXColor1u32(*(u32*)(node + 0x40));
                GXTexCoord2f32(1.0f, 1.0f);
            }
            *(s16*)(node + 0x4A) -= 1;
        } else {
            count--;
        }
        node = *(u8**)node;
    }

    GXLoadPosMtxImm(lbl_8017FFE0, 0);
    return count == 0;
}

void fn_800297F0(void* group, Vec* origin, Vec* dirIn, u8* cfg) {
    f32 yaw;
    u8* g = (u8*)group;
    s32* c = (s32*)cfg;
    u8* node;
    s32 lifeRange;
    s32 b14;
    u8 b12;
    f32 sizeLo;
    f32 sizeRange;
    f32 heightLo;
    f32 heightRange;
    f32 rotLo;
    f32 rotRange;
    f32 gap;
    f32 yawRange;
    f32 pitchRange;
    f32 pitch;
    f32 step;

    *(s32*)(g + 0x10) = c[0];
    lifeRange = c[4] - c[3];
    sizeLo = (f32)c[5] / 100000.0f;
    sizeRange = (f32)c[6] / 100000.0f - sizeLo;
    heightLo = (f32)c[9] / 100000.0f;
    heightRange = (f32)c[10] / 100000.0f - heightLo;
    rotLo = (f32)c[7] / 100000.0f / 360.0f;
    rotRange = (f32)c[8] / 100000.0f / 360.0f - rotLo;
    gap = (f32)c[11] / 100000.0f;
    node = *(u8**)(g + 0xC);
    if (dirIn != NULL) {
        yaw = (f32)c[18] / 100000.0f;
        yawRange = (f32)(c[19] - c[18]) / 100000.0f;
        pitch = (f32)c[16] / 100000.0f;
        pitchRange = (f32)(c[17] - c[16]) / 100000.0f;
    } else {
        step = 360.0f / (f32)(s32)(f32)sqrt((f64)c[2]);
        pitch = -180.0f;
        yaw = pitch;
        pitchRange = step;
        yawRange = step;
    }
    b12 = (u8)c[12];
    if (c[14] != 0) {
        b14 = (b12 + c[14] - 1) / c[14];
    } else {
        b14 = 0;
    }
    do {
        node[0x3C] = c[1];
        *(s16*)(node + 0x38) = 0;
        *(s16*)(node + 0x3A) = c[3] + lifeRange * rand() / 0x7FFF;
        *(f32*)(node + 0x30) = heightLo + heightRange * (f32)rand() / 32767.0f;
        *(f32*)(node + 0x4) = origin->x;
        *(f32*)(node + 0x8) = origin->y - *(f32*)(node + 0x30) / 2.0f;
        *(f32*)(node + 0xC) = origin->z;
        fn_800332B8(dirIn, (Vec*)(node + 0x10), yaw, yaw + yawRange, pitch, pitch + pitchRange);
        if (dirIn == NULL) {
            yaw += yawRange;
            if (yaw >= 180.0f) {
                pitch += pitchRange;
                yaw -= 360.0f;
                if (pitch >= 180.0f) {
                    pitch -= 360.0f;
                }
            }
        } else {
            pitch = -(pitch + pitchRange);
        }
        PSVECScale((Vec*)(node + 0x10), sizeLo + sizeRange * (f32)rand() / 32767.0f, (Vec*)(node + 0x10));
        *(f32*)(node + 0x24) = *(f32*)(node + 0x1C) = 0.0f;
        *(f32*)(node + 0x20) = gap;
        *(f32*)(node + 0x28) = *(f32*)(node + 0x2C) = rotLo + rotRange * (f32)rand() / 32767.0f;
        *(s32*)(node + 0x34) = c[12];
        node[0x40] = b12;
        node[0x3D] = c[13];
        node[0x3E] = c[14];
        node[0x3F] = b14;
        node[0x41] = c[15];
        node[0x42] = c[20];
    } while ((node = *(u8**)node) != NULL);
}

void fn_8002955C(Vec* pos, Vec* dirIn, u8* cfg) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    found = findGroupAfter(NULL, 0xC);
    if (found != NULL) {
        g = fn_800337CC(&tmp, *(s32*)(cfg + 0x8), TRUE);
        if (g != NULL) {
            fn_800297F0(g, pos, dirIn, cfg);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = fn_800337CC(lbl_803CBC80, *(s32*)(cfg + 0x8), TRUE);
        g = linkNewGroup(g, fn_80028F48, 0xC, 0x80, 0);
        if (g != NULL) {
            fn_800297F0(g, pos, dirIn, cfg);
        }
    }
}

BOOL fn_80028F48(u8* group) {
    GXTexObj texObj;
    MtxBlob mtx;
    u8** link;
    u8* removedHead;
    u8* removedTail;
    u8* base;
    u8* tex;
    Vec pos;
    f32 angle;
    f32 hs;
    f32 hc;
    s32 a;
    s32 k;
    s32 n;
    s32 j;
    s32 idx;
    s32 prevTex;
    s32 prevBlend = -1;
    s32 prevZ = -1;
    u8* node = *(u8**)(group + 0xC);
    GXTlutObj tlutObj;

    prevTex = -1;

    mtx = *(MtxBlob*)lbl_800E67F0;
    GXLoadPosMtxImm(mtx.m, 0);
    GXSetZMode(1, 7, 1);

    link = (u8**)(group + 0xC);
    removedTail = NULL;
    removedHead = NULL;
    do {
        if (*(s16*)(node + 0x38) != 0) {
            *(s16*)(node + 0x38) -= (lbl_80366158[0x28] == 0);
        } else if (*(s16*)(node + 0x3A) > 0) {
            idx = node[0x3C];
            if (idx != prevTex) {
                prevTex = idx;
                base = *(u8**)(group + 0x10);
                if (base == NULL) {
                    GXSetTevOrder(0, 0, 0, 4);
                } else {
                    GXSetTevOrder(0, 0, 1, 4);
                    tex = base + (*(u16*)(base + idx * 0x20 + 0x20)) * 0x20 + 0x4;
                    if (*(void**)(tex + 0x4) != NULL) {
                        GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                        GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                        GXLoadTlut(&tlutObj, 0);
                    } else {
                        GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
                    }
                    GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
                    GXLoadTexObj(&texObj, 1);
                }
            }
            if (node[0x41] != prevBlend) {
                prevBlend = node[0x41];
                if (node[0x41] != 0) {
                    GXSetBlendMode(1, 4, 1, 0);
                } else {
                    GXSetBlendMode(1, 4, 5, 0);
                }
            }
            if (node[0x42] != prevZ) {
                prevZ = node[0x42];
                if (node[0x42] != 0) {
                    GXSetZMode(1, 3, 0);
                } else {
                    GXSetZMode(1, 7, 0);
                }
            }

            if (lbl_80366158[0x28] == 0) {
                PSVECAdd((Vec*)(node + 0x10), (Vec*)(node + 0x1C), (Vec*)(node + 0x10));
                PSVECAdd((Vec*)(node + 0x4), (Vec*)(node + 0x10), (Vec*)(node + 0x4));
                if (*(f32*)(node + 0x8) >= -*(f32*)(node + 0x30)) {
                    *(f32*)(node + 0x8) = -*(f32*)(node + 0x30);
                    *(f32*)(node + 0x14) = -0.5f * *(f32*)(node + 0x14);
                }
                *(f32*)(node + 0x28) = *(f32*)(node + 0x28) + *(f32*)(node + 0x2C);
                if (*(f32*)(node + 0x28) > 2048.0f) {
                    *(f32*)(node + 0x28) = *(f32*)(node + 0x28) - 2048.0f;
                }
                if (*(s16*)(node + 0x3A) < node[0x3F]) {
                    a = node[0x37] - (s8)node[0x3E];
                    /* clamp to zero, same as if (a < 0) a = 0 */
                    node[0x37] = a & ~(a >> 31);
                } else if (*(s8*)(node + 0x3D) != 0 && node[0x37] < node[0x40]) {
                    a = node[0x37] + *(s8*)(node + 0x3D);
                    if (a > node[0x40]) {
                        a = node[0x40];
                    }
                    node[0x37] = a;
                }
            }

            PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &pos);
            hc = *(f32*)(node + 0x30) * 0.5f;
            angle = 2048.0f * *(f32*)(node + 0x28);
            hs = hc * fn_800335BC((s32)angle);
            hc = hc * fn_800335EC((s32)angle);

            GXBegin(0x80, 0, 4);
            GXPosition3f32(pos.x + hs, pos.y + hc, pos.z);
            GXColor1u32(*(u32*)(node + 0x34));
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(pos.x + hc, pos.y - hs, pos.z);
            GXColor1u32(*(u32*)(node + 0x34));
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(pos.x - hs, pos.y - hc, pos.z);
            GXColor1u32(*(u32*)(node + 0x34));
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(pos.x - hc, pos.y + hs, pos.z);
            GXColor1u32(*(u32*)(node + 0x34));
            GXTexCoord2f32(0.0f, 1.0f);

            *(s16*)(node + 0x3A) -= (lbl_80366158[0x28] == 0);
            if (*(s16*)(node + 0x3A) == 0) {
                *link = *(u8**)node;
                if (removedTail != NULL) {
                    *(u8**)removedTail = node;
                } else {
                    removedHead = node;
                }
                removedTail = node;
                *(u8**)node = NULL;
                ((ParticleGroup*)group)->count--;
                continue;
            }
        }
        link = (u8**)node;
    } while ((node = *link) != NULL);

    if (removedHead != NULL) {
        fn_80033794(removedHead);
    }

    GXLoadPosMtxImm(lbl_8017FFE0, 0);
    return ((ParticleGroup*)group)->count == 0;
}

void fn_80028628(Vec* from, Vec* to, u8* desc, FireworkPoint* ids, u32* colors, u8* desc2, s32 flag) {
    ParticleGroup* g;
    FireworkPoint* rec;
    s32* c = (s32*)desc;
    u8* node;
    u8* cur;
    u8* item;
    Mtx rot;
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec side;
    Vec axis;
    Vec dir;
    Vec fromCopy;
    Quaternion quat;
    f32 speed;
    f32 spread;
    f32 height;
    f32 ratio;
    s32 n;
    s32 v;
    s32 i;
    s32 cnt;

    n = (c[0x24 / 4] + 2) / 7 + 1;
    if (n < 1) {
        n = 1;
    }
    g = fn_800337CC(lbl_803CBC80, ((FireworkHeader*)ids)->b.count * n, TRUE);
    g = linkNewGroupOrNull(g, fn_80027968, 4, 0x12, 0);
    if (g != NULL) {
        PSVECSubtract(to, from, &dir);
        speed = (f32)c[2] / 100000.0f;
        spread = (f32)c[5] / 100000.0f;
        height = (f32)c[6] / 100000.0f;
        PSVECNormalize(&dir, &dir);
        memcpy(&side, &dir, sizeof(Vec));
        side.y = 0.0f;
        if (PSVECMag(&side)) {
            PSVECNormalize(&side, &side);
            PSVECCrossProduct(&up, &side, &axis);
            if (!PSVECMag(&axis) || axis.y > 0.0f) {
                axis.x = 0.0f;
                axis.y = 1.0f;
                axis.z = 0.0f;
            } else {
                axis.x = 0.0f;
                axis.y = -1.0f;
                axis.z = 0.0f;
            }
            C_QUATRotAxisRad(&quat, &axis, (f32)acos(PSVECDotProduct(&up, &side)));
            PSMTXQuat(rot, &quat);
        } else {
            PSMTXRotRad(rot, 'x', 1.5707964f);
        }

        node = (u8*)g->nodes;
        axis.x = 0.0f;
        axis.y = -1.0f;
        ratio = (f32)c[3] / 100000.0f / ((f32)c[4] / 100000.0f);
        axis.z = 0.0f;
        rec = ids + 1;
        if (flag != 0) {
            if (lbl_803CBC70 != NULL) {
                item = lbl_803CBC70;
            } else {
                item = (u8*)insertSceneTask(fn_8002852C, 5);
                lbl_803CBC70 = item;
                *(u16*)(item + 0x14) = 0xC8;
                *(u16*)(item + 0x16) = 0x868;
                *(u16*)(item + 0x18) = 0x592;
                item[0x25] = 1;
            }
            if (colors != NULL) {
                *(u32*)(item + 0x1E) = colors[rec->color.raw];
            } else {
                *(u32*)(item + 0x1E) = NIBBLES_TO_BYTES(rec->color.raw);
            }
            v = item[0x1E] + c[0x44 / 4];
            if (v > 0xFF) {
                v = 0xFF;
            }
            item[0x1E] = v;
            v = item[0x1F] + c[0x44 / 4];
            if (v > 0xFF) {
                v = 0xFF;
            }
            item[0x1F] = v;
            v = item[0x20] + c[0x44 / 4];
            if (v > 0xFF) {
                v = 0xFF;
            }
            item[0x20] = v;
            item[0x21] = c[0x3C / 4];
            item[0x23] = item[0x24] = c[0x40 / 4];
            item[0x22] = 1;
            fn_8003A540(1);
        }
        *(u8*)((u8*)g + 0x54) = c[0x28 / 4];
        g->texture = c[0];
        *(u8**)((u8*)g + 0x48) = desc2;
        *(u8*)((u8*)g + 0x4C) = *(u8*)((u8*)g + 0x4D) = c[0x30 / 4];
        *(u8*)((u8*)g + 0x4E) = c[0x2C / 4];
        *(u8*)((u8*)g + 0x4F) = 0;
        *(u8*)((u8*)g + 0x55) = c[0x34 / 4];
        *(u8*)((u8*)g + 0x56) = c[0x38 / 4];
        spread = -spread;
        while (node != NULL) {
            side.x = ((f32)rec->x.raw - (f32)(s32)((ids->x.raw >> 1) & 0x7FFF)) / (f32)ids->x.raw;
            side.y = ((f32)rec->y.raw - (f32)(s32)((ids->y.raw >> 1) & 0x7FFF)) / (f32)ids->y.raw;
            if (((FireworkHeader*)ids)->b.hasZ) {
                side.z = ((f32)rec->z.raw - (f32)(s32)((ids->z.raw >> 1) & 0x7FFF)) / (f32)ids->z.raw;
            } else {
                side.z = 0.0f;
            }
            PSMTXMultVec(rot, &side, &side);
            *(f32*)(node + 0x40) = -side.x * ratio;
            *(f32*)(node + 0x44) = -side.y * ratio;
            *(f32*)(node + 0x48) = -side.z * ratio;
            fromCopy.x = from->x;
            fromCopy.y = from->y;
            fromCopy.z = from->z;
            *(f32*)(node + 0x38) = spread;
            *(f32*)(node + 0x4C) = height;
            *(s16*)(node + 0x52) = (s16)(100.0f * speed);
            if (colors != NULL) {
                *(u32*)(node + 0x3C) = colors[rec->color.raw];
            } else {
                *(u32*)(node + 0x3C) = NIBBLES_TO_BYTES(rec->color.raw);
            }
            node[0x3F] = c[0x1C / 4];
            node[0x56] = c[0x20 / 4];
            *(u16*)(node + 0x50) = (c[0x1C / 4] + c[0x20 / 4] - 1) / c[0x20 / 4];
            cnt = c[0x24 / 4];
            memset(node + 8, 0, 0x30);
            node[0x5A] = cnt;
            node[0x58] = 0;
            node[0x5B] = 0;
            cur = node;
            node[0x57] = (cnt + 2) / 7;
            node[0x59] = 0;
            i = node[0x57];
            while (i-- != 0) {
                *(u8**)(*(u8**)cur + 4) = cur;
                cur = *(u8**)cur;
                memset(cur + 8, 0, 0x54);
            }
            *(u8**)(node + 4) = cur;
            node[0x58] = (node[0x58] + 1) % 4;
            if (node[0x57] != 0) {
                cur = *(u8**)(node + 4);
                node[0x59] = (node[0x59] + 1) % 7;
                while (*(u8**)(cur + 4) != node) {
                    memcpy(cur + 8 + node[0x59] * 12, *(u8**)(cur + 4) + 8 + node[0x59] * 12, 12);
                    cur = *(u8**)(cur + 4);
                }
                memcpy(cur + 8 + node[0x59] * 12, node + 8 + node[0x58] * 12, 12);
            }
            memcpy(node + 8 + node[0x58] * 12, &fromCopy, 12);
            if (node[0x5B] < node[0x5A]) {
                node[0x5B]++;
            }
            *(u16*)(node + 0x54) = c[1];
            node = **(u8***)(node + 4);
            rec++;
        }
        *(s32*)((u8*)g + 0x50) = 2;
        ((f32*)((u8*)g + 0x18))[0] = -92.5f;
        ((f32*)((u8*)g + 0x18))[1] = -36.0f;
        ((f32*)((u8*)g + 0x18))[2] = 53.0f;
        ((f32*)((u8*)g + 0x18))[3] = -47.5f;
        ((f32*)((u8*)g + 0x18))[4] = 0.0f;
        ((f32*)((u8*)g + 0x18))[5] = 118.0f;
        ((f32*)((u8*)g + 0x18))[6] = 29.0f;
        ((f32*)((u8*)g + 0x18))[7] = -36.0f;
        ((f32*)((u8*)g + 0x18))[8] = 66.0f;
        ((f32*)((u8*)g + 0x18))[9] = 83.0f;
        ((f32*)((u8*)g + 0x18))[10] = 0.0f;
        ((f32*)((u8*)g + 0x18))[11] = 122.0f;
    }
}

void fn_8002852C(void) {
    u8* item = (u8*)currentDrawingItem;
    u8* out;

    if (--item[0x23] == 0) {
        lbl_803CBC70 = NULL;
        characterLightingRelated(&inputParams[((u8*)&g_d_GameSettings)[0x54] * 0x2C], lbl_80367318);
        removeCurrentDrawingItem();
    } else {
        item[0x1A] = item[0x1E];
        item[0x1B] = item[0x1F];
        item[0x1C] = item[0x20];
        characterLightingRelated(item + 0x14, lbl_80367318);

        out = lbl_803C5090;
        out[0x1D] = 9;
        *(f32*)out = lbl_803CC608;
        *(u16*)(out + 0x14) = 0x1C0;
        out[0x19] = item[0x22];
        out[0x18] = 1;
        out[0x1A] = item[0x1E];
        out[0x1B] = item[0x1F];
        out[0x1C] = item[0x20];
        out[0x17] = (item[0x21] * item[0x23]) / item[0x24];
    }
}

BOOL fn_80027968(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    Mtx ident = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}};
    ParticleGfx* gfx = (ParticleGfx*)lbl_8017EC00;
    u8* node;
    u8* base;
    u8* tex;
    u8* cur;
    u8* anim;
    Vec eye;
    Vec tmp;
    union {
        u32 word;
        u8 b[4];
    } color;
    s32 alive = 0;
    s32 i = 0;
    s32 step = 0;
    s32 idx;
    s32 n;
    s32 j;
    s32 k;
    s32 nBoxes;
    BOOL horizontal;
    f32 half;
    f32 hw;
    f32* widths;
    u32* colors;
    Vec* pts;
    Vec* dp;
    f32* dw;
    u32* dc;

    node = *(u8**)(group + 0xC);
    if (*(u32*)(group + 0x48) != 0) {
        if (group[0x4D]-- == 0) {
            group[0x4D] = group[0x4C];
            step = 1;
            group[0x4F] = (group[0x4F] + 1) % group[0x4E];
        }
    }
    GXSetCullMode(0);
    GXLoadPosMtxImm(ident, 0);
    GXSetCurrentMtx(0);
    GXSetZMode(1, 3, 0);
    GXSetBlendMode(1, 4, 1, 0);
    GXSetTevOrder(0, 0, 1, 4);

    base = *(u8**)(group + 0x10);
    if (base != NULL) {
        idx = *(u16*)(node + 0x54);
        if (base == NULL) {
            GXSetTevOrder(0, 0, 0, 4);
        } else {
            GXSetTevOrder(0, 0, 1, 4);
            tex = base + ((TextureBody*)(base + 4))[idx].unk1C * 0x20 + 0x4;
            if (*(void**)(tex + 0x4) != NULL) {
                GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                GXLoadTlut(&tlutObj, 0);
            } else {
                GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
            }
            GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
            GXLoadTexObj(&texObj, 1);
        }
    }

    do {
        if (*(s16*)(node + 0x50) > 0) {
            if (lbl_80366158[0x28] == 0) {
                PSVECScale((Vec*)(node + 0x40), *(f32*)(node + 0x38), &tmp);
                PSVECAdd((Vec*)(node + 0x40), &tmp, (Vec*)(node + 0x40));
                *(f32*)(node + 0x44) = *(f32*)(node + 0x44) + *(f32*)(node + 0x4C);
            }
            PSMTXMultVec(gfx->viewB, (Vec*)(node + 0x40), &eye);
            eye.x -= gfx->viewB[0][3];
            eye.y -= gfx->viewB[1][3];
            eye.z -= gfx->viewB[2][3];
            horizontal = fabs(eye.x) < fabs(eye.y);
            half = (f32)*(s16*)(node + 0x52) / 100.0f * 0.5f;
            hw = half * (f32)group[0x54] / 100.0f;
            color.word = *(u32*)(node + 0x3C);
            n = node[0x5B];
            widths = gfx->widths;
            colors = gfx->colors;
            pts = gfx->pts;
            j = n;
            while (j-- != 0) {
                if (j < node[0x5B] && j >= 0) {
                    if (j < 4) {
                        memcpy(&tmp, node + 8 + ((node[0x58] - j + 4) % 4) * 12, 12);
                    } else {
                        s32 q = j - 4;
                        s32 hops = q / 7;
                        s32 m;

                        cur = *(u8**)node;
                        if (q >= 7) {
                            for (m = hops; m != 0; m--) {
                                cur = *(u8**)cur;
                            }
                            q -= hops * 7;
                        }
                        memcpy(&tmp, cur + 8 + ((node[0x59] - q + 7) % 7) * 12, 12);
                    }
                }
                PSMTXMultVec(gfx->viewB, &tmp, pts);
                pts++;
                color.b[3] = node[0x3F] * (node[0x5B] - 1 - j) / node[0x5B];
                *colors++ = color.word;
                *widths++ = hw * (f32)(node[0x5B] - 1 - j) / (f32)node[0x5B];
            }
            PSVECAdd(&tmp, (Vec*)(node + 0x40), &tmp);
            PSMTXMultVec(gfx->viewB, &tmp, &eye);
            dp = gfx->pts;
            dc = gfx->colors;
            dw = gfx->widths;
            GXBegin(0x98, 0, (u16)((node[0x5B] + 1) * 2));
            if (horizontal) {
                for (k = 0; k < node[0x5B]; k++) {
                    GXPosition3f32(dp->x - *dw, dp->y, dp->z);
                    GXColor1u32(*dc);
                    GXTexCoord2f32(0.0f, 0.5f);
                    GXPosition3f32(dp->x + *dw, dp->y, dp->z);
                    GXColor1u32(*dc);
                    GXTexCoord2f32(1.0f, 0.5f);
                    dp++;
                    dw++;
                    dc++;
                }
                GXPosition3f32(eye.x - hw, eye.y, eye.z);
                GXColor1u32(*(u32*)(node + 0x3C));
                GXTexCoord2f32(0.0f, 0.5f);
                GXPosition3f32(eye.x + hw, eye.y, eye.z);
                GXColor1u32(*(u32*)(node + 0x3C));
                GXTexCoord2f32(1.0f, 0.5f);
            } else {
                for (k = 0; k < node[0x5B]; k++) {
                    GXPosition3f32(dp->x, dp->y - *dw, dp->z);
                    GXColor1u32(*dc);
                    GXTexCoord2f32(0.0f, 0.5f);
                    GXPosition3f32(dp->x, dp->y + *dw, dp->z);
                    GXColor1u32(*dc);
                    GXTexCoord2f32(1.0f, 0.5f);
                    dp++;
                    dw++;
                    dc++;
                }
                GXPosition3f32(eye.x, eye.y - hw, eye.z);
                GXColor1u32(*(u32*)(node + 0x3C));
                GXTexCoord2f32(0.0f, 0.5f);
                GXPosition3f32(eye.x, eye.y + hw, eye.z);
                GXColor1u32(*(u32*)(node + 0x3C));
                GXTexCoord2f32(1.0f, 0.5f);
            }

            half = (f32)*(s16*)(node + 0x52) / 100.0f * 0.5f;
            GXBegin(0x80, 0, 4);
            GXPosition3f32(eye.x - half, eye.y - half, eye.z);
            GXColor1u32(*(u32*)(node + 0x3C));
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(eye.x - half, eye.y + half, eye.z);
            GXColor1u32(*(u32*)(node + 0x3C));
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(eye.x + half, eye.y + half, eye.z);
            GXColor1u32(*(u32*)(node + 0x3C));
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(eye.x + half, eye.y - half, eye.z);
            GXColor1u32(*(u32*)(node + 0x3C));
            GXTexCoord2f32(1.0f, 0.0f);

            if (step != 0 && i % group[0x4E] == group[0x4F] && lbl_80366158[0x28] == 0) {
                ParticleGroup* sub;

                PSVECScale((Vec*)(node + 0x40), -1.0f, &eye);
                color.b[3] = 0;
                color.b[0] = group[0x55] + group[0x56] * node[0x3C] / 255;
                color.b[1] = group[0x55] + group[0x56] * node[0x3D] / 255;
                color.b[2] = group[0x55] + group[0x56] * node[0x3E] / 255;
                anim = *(u8**)(group + 0x48);
                *(u32*)(anim + 0x40) = color.word;
                fn_80030D88((s32)&tmp, (s32)&eye, *(u8**)(group + 0x48), 5);
                sub = findGroupAfter(NULL, 5);
                if (sub != NULL) {
                    sub->_18 = 0;
                }
            }

            if (lbl_80366158[0x28] == 0) {
                nBoxes = *(s32*)(group + 0x50);
                cur = group;
                for (k = 0; k < nBoxes; k++, cur += 0x18) {
                    if (tmp.x >= *(f32*)(cur + 0x18) && tmp.y >= *(f32*)(cur + 0x1C) && tmp.z >= *(f32*)(cur + 0x20) &&
                        tmp.x <= *(f32*)(cur + 0x24) && tmp.y <= *(f32*)(cur + 0x28) && tmp.z <= *(f32*)(cur + 0x2C)) {
                        break;
                    }
                }
                if (k < nBoxes) {
                    *(s16*)(node + 0x50) = 0;
                    goto next;
                }
                node[0x58] = (node[0x58] + 1) % 4;
                if (node[0x57] != 0) {
                    cur = *(u8**)(node + 4);
                    node[0x59] = (node[0x59] + 1) % 7;
                    while (*(u8**)(cur + 4) != node) {
                        memcpy(cur + 8 + node[0x59] * 12, *(u8**)(cur + 4) + 8 + node[0x59] * 12, 12);
                        cur = *(u8**)(cur + 4);
                    }
                    memcpy(cur + 8 + node[0x59] * 12, node + 8 + node[0x58] * 12, 12);
                }
                memcpy(node + 8 + node[0x58] * 12, &tmp, 12);
                if (node[0x5B] < node[0x5A]) {
                    node[0x5B]++;
                }
                {
                    s32 fade = node[0x3F] - group[0x56];

                    if (fade < 0) {
                        fade = 0;
                    }
                    node[0x3F] = fade;
                }
                *(s16*)(node + 0x50) -= 1;
            }
        next:
            alive++;
        }
        i++;
    } while ((node = **(u8***)(node + 4)) != NULL);

    GXLoadPosMtxImm(gfx->viewB, 0);
    GXSetTevOrder(0, 0, 0, 4);
    return alive == 0;
}

void fn_80027918(u8 id, f32 value) {
    void* group = NULL;

    while ((group = findGroupAfter(group, id)) != NULL) {
        ((ParticleGroup*)group)->_1C = value;
    }
}

void fn_80027674(f32 scale, s32 arg0, s32 arg1, u8* arg2, u8 id) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    found = findGroupAfter(NULL, id);
    if (found != NULL) {
        g = fn_800337CC(&tmp, *(s32*)(arg2 + 0x8), TRUE);
        if (g != NULL) {
            fn_80027300((u8*)g, (Vec*)arg0, arg1, arg2, scale);
            tail = found->nodes;
            while (tail != NULL && tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = fn_800337CC(lbl_803CBC80, *(s32*)(arg2 + 0x8), TRUE);
        g = linkNewGroup(g, fn_80026E58, id, 0x80, 1);
        if (g != NULL) {
            fn_80027300((u8*)g, (Vec*)arg0, arg1, arg2, scale);
        }
    }
}

#pragma dont_inline on
void fn_80027300(u8* group, Vec* pos, s32 value, u8* cfg, f32 scale) {
    f32 step;
    f32 yaw;
    s32* c = (s32*)cfg;
    u8* node;
    s32 pitchRange;
    s32 lifeRange;
    f32 zVal;
    f32 xLo;
    f32 xRange;
    f32 yLo;
    f32 yRange;
    f32 pitch;

    ((ParticleGroup*)group)->texture = c[0];
    *(f32*)(group + 0x1C) = 1.0f;
    *(s16*)(group + 0x20) = c[1];
    *(s32*)(group + 0x18) = value;
    node = *(u8**)(group + 0xC);
    step = 360.0f / (f32)(s32)(f32)sqrt((f64)c[2]);
    pitchRange = c[5] - c[4];
    lifeRange = c[7] - c[6];
    xLo = (f32)c[8] / 100000.0f;
    xRange = (f32)c[9] / 100000.0f - xLo;
    yLo = (f32)c[10] / 100000.0f;
    yRange = (f32)c[11] / 100000.0f - yLo;
    zVal = (f32)c[3] / 100000.0f;
    pitch = -180.0f;
    yaw = pitch;
    do {
        fn_800332B8(NULL, (Vec*)(node + 0x4), yaw, yaw + step, pitch, pitch + step);
        yaw += step;
        if (yaw >= 180.0f) {
            pitch += step;
            yaw -= 360.0f;
            if (pitch >= 180.0f) {
                pitch -= 360.0f;
            }
        }
        PSVECScale((Vec*)(node + 0x4), scale, (Vec*)(node + 0x4));
        PSVECAdd(pos, (Vec*)(node + 0x4), (Vec*)(node + 0x4));
        *(f32*)(node + 0x10) = xLo + xRange * (f32)rand() / 32767.0f;
        *(f32*)(node + 0x14) = yLo + yRange * (f32)rand() / 32767.0f;
        *(f32*)(node + 0x18) = zVal;
        *(s32*)(node + 0x1C) = c[15];
        *(s16*)(node + 0x22) = *(s16*)(node + 0x20) = c[4] + pitchRange * rand() / 0x7FFF;
        *(s16*)(node + 0x24) = c[6] + lifeRange * rand() / 0x7FFF;
        node[0x2A] = c[12];
        *(s16*)(node + 0x26) = c[13];
        *(s16*)(node + 0x28) = c[14];
        *(s32*)(node + 0x1C) = c[15];
    } while ((node = *(u8**)node) != NULL);
}
#pragma dont_inline reset

BOOL fn_80026E58(u8* group) {
    Mtx ident = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}};
    GXTexObj texObj;
    Vec eye;
    Vec tgt;
    GXTlutObj tlutObj;
    u8* node;
    u8* base;
    u8* tex;
    u8* paused;
    s32 dead = 0;
    s32 idx;
    s32 alpha;

    node = *(u8**)(group + 0xC);
    if (*(f32*)(group + 0x1C) > 0.0f) {
        GXLoadPosMtxImm(ident, 0);
        GXSetZMode(1, 7, 0);
        GXSetBlendMode(1, 4, 1, 0);
        base = *(u8**)(group + 0x10);
        idx = *(s16*)(group + 0x20);
        if (base == NULL) {
            GXSetTevOrder(0, 0, 0, 4);
        } else {
            GXSetTevOrder(0, 0, 1, 4);
            tex = base + ((TextureBody*)(base + 4))[idx].unk1C * 0x20 + 0x4;
            if (*(void**)(tex + 0x4) != NULL) {
                GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                GXLoadTlut(&tlutObj, 0);
            } else {
                GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
            }
            GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
            GXLoadTexObj(&texObj, 1);
        }

        tgt.x = (*(Vec**)(group + 0x18))->x;
        tgt.y = (*(Vec**)(group + 0x18))->y;
        tgt.z = (*(Vec**)(group + 0x18))->z;
        paused = lbl_80366158;
        do {
            if (*(s16*)(node + 0x24) > 0) {
                *(s16*)(node + 0x24) -= (paused[0x28] == 0);
                continue;
            }
            if (*(s16*)(node + 0x20) > 0) {
                if (paused[0x28] == 0) {
                    *(f32*)(node + 0x10) = *(f32*)(node + 0x10) + *(f32*)(node + 0x14);
                    PSVECSubtract((Vec*)(node + 0x4), &tgt, &eye);
                    PSVECScale(&eye, *(f32*)(node + 0x10), &eye);
                    PSVECAdd(&tgt, &eye, (Vec*)(node + 0x4));
                }
                PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &eye);
                if (*(s16*)(node + 0x20) > *(s16*)(node + 0x22) - *(s16*)(node + 0x26)) {
                    alpha = node[0x2A] * (*(s16*)(node + 0x22) - *(s16*)(node + 0x20)) / *(s16*)(node + 0x26);
                } else if (*(s16*)(node + 0x28) != 0) {
                    alpha = node[0x2A] * *(s16*)(node + 0x20) / *(s16*)(node + 0x28);
                } else {
                    alpha = node[0x2A];
                }
                if (alpha > node[0x2A]) {
                    alpha = node[0x2A];
                }
                node[0x1F] = (s32)((f32)alpha * *(f32*)(group + 0x1C));
                GXBegin(0x80, 0, 4);
                GXPosition3f32(eye.x - *(f32*)(node + 0x18), eye.y - *(f32*)(node + 0x18), eye.z);
                GXColor1u32(*(u32*)(node + 0x1C));
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(eye.x - *(f32*)(node + 0x18), eye.y + *(f32*)(node + 0x18), eye.z);
                GXColor1u32(*(u32*)(node + 0x1C));
                GXTexCoord2f32(0.0f, 1.0f);
                GXPosition3f32(eye.x + *(f32*)(node + 0x18), eye.y + *(f32*)(node + 0x18), eye.z);
                GXColor1u32(*(u32*)(node + 0x1C));
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(eye.x + *(f32*)(node + 0x18), eye.y - *(f32*)(node + 0x18), eye.z);
                GXColor1u32(*(u32*)(node + 0x1C));
                GXTexCoord2f32(1.0f, 0.0f);
                *(s16*)(node + 0x20) -= (paused[0x28] == 0);
            } else {
                dead++;
            }
        } while ((node = *(u8**)node) != NULL);
        GXLoadPosMtxImm(lbl_8017FFE0, 0);
    }
    return dead == (*(u16*)(group + 0x14) & 0xFFF) || *(f32*)(group + 0x1C) == 0.0f;
}

void fn_80026998(ParticleSpawnParams* src) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    if (src != NULL) {
        found = findGroupAfter(NULL, 0xF);
        if (found != NULL) {
            g = fn_800337CC(&tmp, src->count, TRUE);
            if (g != NULL) {
                initSparkNodes(g, src);
                tail = found->nodes;
                if (tail != NULL) {
                    while (tail->next != NULL) {
                        tail = tail->next;
                    }
                    tail->next = g->nodes;
                } else {
                    found->nodes = g->nodes;
                }
                found->count += g->count;
            }
        } else {
            ParticleGroup* ng;
            ng = fn_800337CC(lbl_803CBC80, src->count, TRUE);
            if (linkNewGroup(ng, maybeTexOrSpriteRelated, 0xF, 0x80, 0) != NULL) {
                initSparkNodes(ng, src);
            }
        }
    }
}

BOOL maybeTexOrSpriteRelated(u8* group) {
    s32 alive = 0;
    GXTexObj texObj;
    Vec tmp;
    GXTlutObj tlutObj;
    ParticleGfx* gfx = (ParticleGfx*)lbl_8017EC00;
    Vec* quad;
    Vec* qp;
    Vec* q;
    f32 w;
    f32 h;
    u8* node;
    u8** link;
    u8* removedHead;
    u8* removedTail;
    u8* base;
    u8* tex;
    u8* tail;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    s32 idx;
    s32 c;

    count = *(u16*)(group + 0x14) & 0xFFF;
    node = *(u8**)(group + 0xC);
    i = 0;
    if (count != 0) {
        u8* buf = _OSAllocFromHeap(0x20, count * 16);
        u8* cursor = buf;
        u8* p;

        while (node != NULL) {
            if (i >= count) {
                OSReport(lbl_800E688C);
                break;
            }
            *(u8**)cursor = node;
            PSMTXMultVec(gfx->viewB, (Vec*)(node + 0x4), &tmp);
            *(f32*)(cursor + 0x4) = tmp.z;
            cursor += 0x8;
            i++;
            node = *(u8**)node;
        }
        fn_800C07BC(buf, buf + count * 8, count, 8, fn_80032038);
        node = *(u8**)buf;

        p = buf;
        while (--count != 0) {
            *(u8**)(*(u8**)p) = *(u8**)(p + 0x8);
            p += 0x8;
        }
        *(u8**)(*(u8**)p) = NULL;
        fn_800ACFB0(buf);
    }
    *(u8**)(group + 0xC) = node;
    link = (u8**)(group + 0xC);
    removedTail = NULL;
    removedHead = NULL;
    GXSetZMode(1, 3, 0);
    GXSetBlendMode(1, 4, 6, 0);
    quad = gfx->quad;

    do {
        if (*(s16*)(node + 0x4A) != 0) {
            q = gfx->quad;
            w = *(f32*)(node + 0x38);
            h = *(f32*)(node + 0x3C);
            quad[0].z = 0.0f;
            quad[1].z = 0.0f;
            quad[2].z = 0.0f;
            quad[0].x = 0.5f * -w;
            quad[0].y = 0.5f * -h;
            quad[1].x = 0.5f * w;
            quad[1].y = 0.5f * -h;
            quad[2].x = 0.5f * w;
            quad[2].y = 0.5f * h;
            quad[3].x = 0.5f * -w;
            quad[3].y = 0.5f * h;
            quad[3].z = 0.0f;
            for (i = 0, qp = q; i < 4; i++, qp++) {
                PSMTXMultVec(gfx->viewA, qp, qp);
            }

            base = *(u8**)(group + 0x10);
            idx = node[0x4D];
            if (base == NULL) {
                GXSetTevOrder(0, 0, 0, 4);
            } else {
                GXSetTevOrder(0, 0, 1, 4);
                tex = base + (*(u16*)((u8*)(base + idx * 0x20) + 0x20)) * 0x20 + 0x4;
                if (*(void**)(tex + 0x4) != NULL) {
                    GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                    GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                    GXLoadTlut(&tlutObj, 0);
                } else {
                    GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
                }
                GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
                GXLoadTexObj(&texObj, 1);
            }

            GXBegin(0x80, 0, 4);
            for (k = 0; k < 4; k++) {
                u16* uv;

                GXPosition3f32(*(f32*)(node + 0x4) + q->x, *(f32*)(node + 0x8) + q->y, *(f32*)(node + 0xC) + q->z);
                GXColor1u32(*(u32*)(node + 0x40));
                uv = (u16*)(lbl_800F7860 + (node[0x4E] + k) * 4);
                GXTexCoord2f32((f32)uv[0], (f32)uv[1]);
                q++;
            }

            *(f32*)(node + 0x38) = *(f32*)(node + 0x38) + *(f32*)(node + 0x50);
            *(f32*)(node + 0x3C) = *(f32*)(node + 0x38);
            c = node[0x43] + *(s32*)(node + 0x54);
            if (c > 0xFF) {
                c = 0xFF;
            } else if (c < 0) {
                c = 0;
            }
            node[0x43] = c;
            *(f32*)(node + 0x4) = *(f32*)(node + 0x4) + *(f32*)(node + 0x10);
            *(f32*)(node + 0x8) = *(f32*)(node + 0x8) - *(f32*)(node + 0x14);
            *(f32*)(node + 0xC) = *(f32*)(node + 0xC) + *(f32*)(node + 0x18);
            *(f32*)(node + 0x10) = *(f32*)(node + 0x10) + *(f32*)(node + 0x1C);
            *(f32*)(node + 0x14) = *(f32*)(node + 0x14) + *(f32*)(node + 0x20);
            *(f32*)(node + 0x18) = *(f32*)(node + 0x18) + *(f32*)(node + 0x24);
            *(s16*)(node + 0x4A) -= 1;
            if (*(s16*)(node + 0x4A) == 0) {
                *link = *(u8**)node;
                if (removedTail != NULL) {
                    *(u8**)removedTail = node;
                } else {
                    removedHead = node;
                }
                removedTail = node;
                *(u8**)node = NULL;
                ((ParticleGroup*)group)->count -= 1;
            } else {
                link = (u8**)node;
                alive++;
            }
        }
    } while ((node = *link) != NULL);

    if (removedHead != NULL) {
        node = removedHead;
        do {
            node[0x4C] = 0;
            *(s16*)(node + 0x48) = 0;
            node = *(u8**)node;
        } while (node != NULL);
        fn_80033794(removedHead);
    }
    return alive == 0;
}
