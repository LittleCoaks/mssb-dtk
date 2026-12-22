#include "main/effects/particle_effects.h"
#include "main/system/sub.h"
#include "Dolphin/mtx.h"
#include <string.h>
#include "Dolphin/GX/GXTexture.h"
#include "Dolphin/GX/GXTev.h"
#include "Dolphin/GX/GXPixel.h"
#include <math.h>
#include "main/system/scene_task_list.h"

static u8 particleGroups[0x600];
static u8 particleNodes[0x78000];
static Vec particleQuad[4];
static Mtx particleView __attribute__((aligned(32)));
static Mtx particleInverse;
static Mtx particleRotation;
static u8 lbl_8017FD6C[0x20C]; /* Unidentified range after the 1025 cosine samples. */
static f32 particleCosine[0x401];
static Vec particlePositions[18];
static u32 particleColors[18];
static f32 particleWidths[18];

extern u8 lbl_80366158[];
f32 particleSin(s32 angle);
f32 particleCos(s32 angle);
void* sortParticleList(void* head, s32 count);
void spawnParticleBurst(Vec* pos, Vec* dir, void* params, s32 id);
void randomDirectionInRange(Vec* in, Vec* out, f32 lo1, f32 hi1, f32 lo2, f32 hi2);
void fn_800118AC(void* a, void* b);
void mergeSort(void* base, void* scratch, int count, int size, s32 (*cmp)(const f32*, const f32*));
void* _OSAllocFromHeap(s32 alignment, s32 size);
void freeMemoryBlock(void* block);
void OSReport(const char* message, ...);
s32 compareParticleZ(const f32* a, const f32* b);
u8 updateAndDrawWaterRipple(u8* group, u8* item);
u8 updateAndDrawSplashSpray(u8* group, u8* item);
BOOL drawFireball(u8* group);
BOOL updateAndDrawFlares(u8* group);
BOOL updateAndDrawFirework(u8* group);
BOOL updateAndDrawSparkParticles(u8* group);
extern u8 inputParams[];
extern u8 lbl_80367318[];
extern u8 lbl_803C5090[0x20];
void characterLightingRelated(void* input, void* output);
void SetFogNone(void);
u32 returnsCurrentMode(void);
void* returnFloatFromModeIndex(int mode);
BOOL updateAndDrawBouncingParticles(u8* group);

u8 activeParticleGroups[8];
void* particleGroupFreeList;
u32 lbl_803CBC7C;
E(u8, BOOL) particleResetPending;
void* particleNodeFreeList;
u8* fireworkLightTask;

s32 bounceDelayMask = 63;
f32 bounceSpread = 0.05f;
s32 burstSpeedVariance = 10;
f32 alignedBurstSpeedVariance = 10.0f;
s32 easeCosIterations = 1;
f32 ballTrailSpeedVariance = 10.0f;

typedef struct ParticleTextures {
    u16 count;
    u16 _02;
    TextureBody entries[1];
} ParticleTextures;

typedef struct DriftParticle {
    /* 0x00 */ struct DriftParticle* next;
    /* 0x04 */ union {
        Vec pos;
        f32 posAxis[3];
    };
    /* 0x10 */ union {
        Vec vel;
        f32 velAxis[3];
    };
    /* 0x1C */ union {
        Vec accel;
        f32 accelAxis[3];
    };
    /* 0x28 */ union {
        Vec force;
        f32 forceAxis[3];
    };
    /* 0x34 */ f32 mass;
    /* 0x38 */ f32 w;
    /* 0x3C */ f32 h;
    /* 0x40 */ union {
        u32 rgba;
        u8 color[4];
    };
    /* 0x44 */ union {
        u32 drgba;
        s8 dcolor[4];
    };
    /* 0x48 */ s16 delay;
    /* 0x4A */ s16 remaining;
    /* 0x4C */ u8 _4C;
    /* 0x4D */ u8 tex;
    /* 0x4E */ u8 _4E;
    /* 0x4F */ u8 texCoords;
} DriftParticle;

typedef struct DriftEmitter {
    /* 0x00 */ u8 _00[0x0C];
    /* 0x0C */ DriftParticle* particles;
    /* 0x10 */ u32 texture;
    /* 0x14 */ u8 _14[4];
    /* 0x18 */ Vec target;
    /* 0x24 */ Vec previousTarget;
    /* 0x30 */ s32 fadeAge;
} DriftEmitter;

typedef struct ArcEmitter {
    /* 0x00 */ u8 _00[0x0C];
    /* 0x0C */ DriftParticle* particles;
    /* 0x10 */ u32 texture;
    /* 0x14 */ u8 _14[0x4];
    /* 0x18 */ Vec start;
    /* 0x24 */ Vec direction;
    /* 0x30 */ f32 speed;
    /* 0x34 */ s32 spawnFrames;
    /* 0x38 */ f32 bounce;
    /* 0x3C */ f32 ground;
    /* 0x40 */ u32 color;
    /* 0x44 */ f32 size;
} ArcEmitter;

typedef struct SwirlParams {
    /* 0x00 */ u32 texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 scale;
    /* 0x10 */ s32 speed;
    /* 0x14 */ s32 velocityFactor;
    /* 0x18 */ s32 life;
    /* 0x1C */ s32 fadeInFrames;
    /* 0x20 */ s32 initialScaleFactor;
    /* 0x24 */ s32 finalScaleFactor;
    /* 0x28 */ s32 additive;
    /* 0x2C */ s32 peakAlpha;
    /* 0x30 */ s32 tiltSpread;
    /* 0x34 */ u8 _34[0x40 - 0x34];
    /* 0x40 */ u32 color;
    /* 0x44 */ s32 tilt;
    /* 0x48 */ s32 offset;
    /* 0x4C */ s32 offsetMode;
} SwirlParams;

typedef struct SwirlParticle {
    /* 0x00 */ struct SwirlParticle* next;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec vel;
    /* 0x1C */ f32 scale;
    /* 0x20 */ f32 initialScaleFactor;
    /* 0x24 */ f32 finalScaleFactor;
    /* 0x28 */ f32 velocityFactor;
    /* 0x2C */ s32 fadeOutFrames;
    /* 0x30 */ s32 peakAlpha;
    /* 0x34 */ f32 offset;
    /* 0x38 */ f32 cornerX;
    /* 0x3C */ f32 cornerY;
    /* 0x40 */ union {
        u32 color;
        u8 rgba[4];
    };
    /* 0x44 */ u8 offsetMode;
    /* 0x45 */ u8 _45[3];
    /* 0x48 */ s16 life;
    /* 0x4A */ s16 remaining;
    /* 0x4C */ u8 _4C;
    /* 0x4D */ u8 texIndex;
    /* 0x4E */ u8 _4E;
    /* 0x4F */ u8 additive;
} SwirlParticle;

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
    /*0x18*/ u32 _18[8];
    /*0x38*/ u32 red;
    /*0x3C*/ u32 green;
    /*0x40*/ u32 blue;
} FlareParams;

u16 particleWhiteTexture[4][4] __attribute__((aligned(32))) = {
    {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF},
    {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF},
    {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF},
    {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF},
};
u16 particleQuadTexCoords[] = {0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1};
FlareParams flareParams = {
    0, 6, 0, 1000000, 200, 20, {0, 10, 20, 0, 0, 20, 40, 1}, 200, 255, 64,
};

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

extern u32 effectTexture;
void spawnRadialParticles();
BOOL updateAndDrawFadingFlares(u8* group);
BOOL updateAndDrawBurstParticles(u8* group);
void initRotatingParticles(void* group, Vec* origin, Vec* dirIn, u8* cfg);
void initBallTrailParticles(void* group, Vec* pos, Vec* dir, u8* cfg);
BOOL updateAndDrawRotatingParticles(u8* group);
#include "Dolphin/GX/GXFifo.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXLight.h"
#include "Dolphin/GX/GXTransform.h"
#include "HugeAnimStruct.h"
void initChargeParticles(u8* group, Vec* pos, s32 value, u8* cfg, f32 scale);
BOOL updateAndDrawChargeParticles(u8* group);
void initParticleBurst(void* group, Vec* pos, Vec* dir, u8* cfg);
void initAlignedParticleBurst(void* group, Vec* pos, Vec* dir, Vec* vel, u8* cfg);
BOOL updateAndDrawSkidMarks(u8* group);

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

typedef struct RibbonEmitter {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ ParticleTextures* file;
    /* 0x14 */ u8 _14[0x18 - 0x14];
    /* 0x18 */ f32 bounds[12];
    /* 0x48 */ SwirlParams* swirl;
    /* 0x4C */ u8 spawnInterval;
    /* 0x4D */ u8 spawnTimer;
    /* 0x4E */ u8 batchCount;
    /* 0x4F */ u8 batch;
    /* 0x50 */ s32 boxCount;
    /* 0x54 */ u8 widthPercent;
    /* 0x55 */ u8 baseColor;
    /* 0x56 */ u8 colorScale;
} RibbonEmitter;

typedef struct RibbonLink {
    /* 0x00 */ struct RibbonLink* next;
    /* 0x04 */ struct RibbonLink* prev;
    /* 0x08 */ Vec pts[7];
} RibbonLink;

typedef struct RibbonParticle {
    /* 0x00 */ RibbonLink* next;
    /* 0x04 */ RibbonLink* tail;
    /* 0x08 */ Vec pts[4];
    /* 0x38 */ f32 velocityScale;
    union {
        /* 0x3C */ u32 rgba;
        /* 0x3C */ u8 color[4];
    };
    /* 0x40 */ Vec vel;
    /* 0x4C */ f32 accelY;
    /* 0x50 */ s16 life;
    /* 0x52 */ s16 size;
    /* 0x54 */ u16 texIndex;
    /* 0x56 */ u8 fadeStep;
    /* 0x57 */ u8 links;
    /* 0x58 */ u8 head;
    /* 0x59 */ u8 linkHead;
    /* 0x5A */ u8 len;
    /* 0x5B */ u8 filled;
} RibbonParticle;

#define NIBBLES_TO_BYTES(c) \
    (((c) & 0xF) | (((c) & 0xF) << 4) | (((c) & 0xF0) << 4) | (((c) & 0xF0) << 8) | (((c) & 0xF00) << 8) | \
     (((c) & 0xF00) << 12) | (((c) & 0xF000) << 12) | (((c) & 0xF000) << 16))

typedef struct ParticleBox {
    Vec min;
    Vec max;
} ParticleBox;

typedef struct ParticleSortEntry {
    u8* node;
    f32 z;
} ParticleSortEntry;

static inline void* sortNodesByDepth(void* head, s32 count, Mtx m) {
    u32 n;
    u8* buf;
    u8* cursor;
    u8* node;
    s32 i;
    u8* p;
    Vec tmp;

    i = 0;
    n = count;
    if ((s32)n != 0) {
        buf = _OSAllocFromHeap(0x20, (int)count * 16);
        node = head;
        cursor = buf;
        while (node != NULL) {
            if (i >= count) {
                OSReport("zsort particle err.\n");
                break;
            }
            *(u8**)cursor = node;
            PSMTXMultVec(m, (Vec*)(node + 0x4), &tmp);
            *(f32*)(cursor + 0x4) = tmp.z;
            cursor += 0x8;
            i++;
            node = *(u8**)node;
        }
        mergeSort(buf, buf + count * 8, count, 8, compareParticleZ);
        head = *(void**)buf;

        p = buf;
        while (--n != 0) {
            *(u8**)(*(u8**)p) = *(u8**)(p + 0x8);
            p += 0x8;
        }
        *(void**)(*(u8**)p) = NULL;
        freeMemoryBlock(buf);
    }
    return head;
}

void setParticleQuadSize(f32 x, f32 y);

static inline void drawQuadVerts(u8* node, Vec* quad) {
    s32 k;

    for (k = 0; k < 4; k++) {
        u16* uv;

        GXPosition3f32(*(f32*)(node + 0x4) + quad[k].x, *(f32*)(node + 0x8) + quad[k].y, *(f32*)(node + 0xC) + quad[k].z);
        GXColor1u32(*(u32*)(node + 0x40));
        uv = &particleQuadTexCoords[(node[0x4E] + k) * 2];
        GXTexCoord2f32((f32)uv[0], (f32)uv[1]);
    }
}

static inline ParticleGroup* findGroupAfter(ParticleGroup* g, u8 id) {
    if (g == NULL) {
        g = (ParticleGroup*)activeParticleGroups;
    }
    while ((g = g->next) != NULL) {
        if (g->type == id) {
            break;
        }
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

ParticleUV particleQuadUVs[] = {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}};

static inline f32 easeCos(f32 t) {
    f32 fr = t - (f32)(s32)t;
    f32 whole = t - fr;
    s32 n;

    if (fr > 1.0f) {
        fr -= (f32)(s32)fr;
    }
    n = easeCosIterations;
    while (n--) {
        fr = (1.0f - particleSin((s32)(1024.0f * fr))) / 2.0f;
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

static inline void initNodePool(void) {
    s32 i;

    memset(particleNodes, 0, sizeof(particleNodes));
    for (i = 0; i < 0x13FF; i++) {
        *(u8**)(particleNodes + i * 0x60) = particleNodes + (i + 1) * 0x60;
    }
}

static inline void initGroupPool(void) {
    s32 i;

    memset(particleGroups, 0, sizeof(particleGroups));
    for (i = 0; i < 0xF; i++) {
        *(u8**)(particleGroups + i * 0x60 + 0x4) = particleGroups + (i + 1) * 0x60;
    }
    particleGroupFreeList = particleGroups;
}

static inline void initCosTable(void) {
    s32 i;

    for (i = 0; i < 0x401; i++) {
        particleCosine[i] = (f32)cos(3.141592654 * (double)i / 1025.0);
    }
}

static f32 particleRadiansPerDegree(void);

/* Forward declarations: definitions are in reverse address order (-inline deferred). */
void initParticleSystem(void);
void updateAndDrawParticles(void);
void resetParticleSystem(void);
void setParticleViewMtx(Mtx src);
void getParticleViewMtx(Mtx dest);
void getParticleRotationMtx(Mtx dest);
void setParticleQuadSize(f32 x, f32 y);
void setParticleXform(f32 scaleX, f32 scaleY, f32 rot);
void drawParticleQuad(void* particle, int texture);
void loadParticleTexture(void* file, int idx, int wrapS, int wrapT);
void* allocParticleEffect(void* update, int priority, int kind, int count, int requireAll, u8 type);
void* findParticleGroup(int arg0, u8 arg1);
void freeParticleEffect(void* effect);
BOOL particleGroupTypeExists(u8 id);
void freeParticleGroupsOfType(u8 arg0);
ParticleGroup* allocParticleNodes(void* buf, int count, int requireAll);
void freeParticleList(void* particles);
void sortParticleGroupByDepth(ParticleGroup* group);
f32 particleCos(s32 angle);
f32 particleSin(s32 angle);
void randomDirectionInRange(Vec* in, Vec* out, f32 lo1, f32 hi1, f32 lo2, f32 hi2);
void spawnBouncingParticles(s32 count, u32 color, Vec* start, Vec* direction, f32 speed, u32 spawnFrames, f32 size, s32 texture);
BOOL updateAndDrawBouncingParticles(u8* group);
void spawnFlareBurstAtBone(u16 id, s32 player, s32 other, void* extra);
void spawnFadingFlare(Vec* pos);
void spawnFlareBurst(Vec* pos, u8* params);
s32 compareParticleZ(const f32* a, const f32* b);
void* sortParticleList(void* head, s32 count);
void spawnParticleRing(s32 arg0, u8* arg1);
void initParticleRing(ParticleGroup* g, Vec* pos, u8* cfg);
BOOL updateAndDrawBurstParticles(u8* group);
void spawnParticleBurst(Vec* pos, Vec* dir, void* params, s32 id);
void initParticleBurst(void* group, Vec* pos, Vec* dir, u8* cfg);
void spawnAlignedParticleBurst(Vec* start, Vec* dir, Vec* end, u8* params, int id);
void initAlignedParticleBurst(void* group, Vec* pos, Vec* dir, Vec* vel, u8* cfg);
BOOL drawFireball(u8* group);
void spawnFireball(Vec* start, Vec* dir, u8* hdr);
void spawnSkidMark(Vec* pos, s32 id, u8* cfg);
BOOL extendSkidMark(Vec* src, s32 key);
BOOL updateAndDrawSkidMarks(u8* group);
BOOL updateAndDrawFlares(u8* group);
BOOL updateAndDrawFadingFlares(u8* group);
void setPeachStarEffectTarget(Vec* target);
BOOL updateAndDrawPeachStarEffect(u8* group);
void spawnDaisyStarEffect(Vec* from, Vec* to, u8* desc);
void setDaisyStarEffectTarget(Vec* target);
BOOL updateAndDrawDaisyStarEffect(u8* group);
void initBallTrailParticles(void* group, Vec* pos, Vec* dir, u8* cfg);
void spawnWaterSplash(Vec* src, u8* desc, u8 flag);
void initWaterSplash(u8* group, u8* desc, Vec* src);
BOOL updateAndDrawWaterSplash(u8* group);
u8 updateAndDrawWaterRipple(u8* group, u8* item);
u8 updateAndDrawSplashSpray(u8* group, u8* item);
void spawnRadialParticles(Vec* pos, u8* cfg);
BOOL updateAndDrawRadialParticles(u8* group);
void initRotatingParticles(void* group, Vec* origin, Vec* dirIn, u8* cfg);
void spawnRotatingParticles(Vec* pos, Vec* dirIn, u8* cfg);
BOOL updateAndDrawRotatingParticles(u8* group);
void spawnFirework(Vec* from, Vec* to, u8* desc, FireworkPoint* ids, u32* colors, u8* desc2, s32 flag);
void updateFireworkLight(void);
BOOL updateAndDrawFirework(u8* group);
void setParticleGroupAlpha(u8 id, f32 value);
void spawnChargeParticles(f32 scale, s32 arg0, s32 arg1, u8* arg2, u8 id);
void initChargeParticles(u8* group, Vec* pos, s32 value, u8* cfg, f32 scale);
BOOL updateAndDrawChargeParticles(u8* group);
void spawnSparkParticles(ParticleSpawnParams* src);
BOOL updateAndDrawSparkParticles(u8* group);

void initParticleSystem(void) {
    s32 i;

    memset(particleNodes, 0, sizeof(particleNodes));
    for (i = 0; i < 0x13FF; i++) {
        *(u8**)(particleNodes + i * 0x60) = particleNodes + (i + 1) * 0x60;
    }
    particleNodeFreeList = particleNodes;
    particleResetPending = FALSE;
    *(void**)activeParticleGroups = NULL;
    *(void**)(activeParticleGroups + 0x4) = NULL;
    initGroupPool();
    initCosTable();
    lbl_803CBC7C = 0;
}

void updateAndDrawParticles(void) {
    ParticleGroup* g;
    ParticleGroup* found;
    BOOL result;
    GXTexObj texObj;

    if (particleResetPending != FALSE) {
        particleResetPending = FALSE;
        g = ((ParticleGroup*)activeParticleGroups)->next;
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
                freeParticleList(found->nodes);
                found->prev = NULL;
                found->next = particleGroupFreeList;
                particleGroupFreeList = found;
            }
        }
        ((ParticleGroup*)activeParticleGroups)->next = NULL;
        return;
    }

    if (((ParticleGroup*)activeParticleGroups)->next == NULL) {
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
    GXInitTexObj(&texObj, particleWhiteTexture, 4, 4, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, 0);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetProjection((void*)returnFloatFromModeIndex(returnsCurrentMode()), 0);
    GXLoadPosMtxImm(particleView, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    SetFogNone();

    g = ((ParticleGroup*)activeParticleGroups)->next;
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
            freeParticleList(found->nodes);
            found->prev = NULL;
            found->next = particleGroupFreeList;
            particleGroupFreeList = found;
        }
    }
}

void resetParticleSystem(void) {
    particleResetPending = TRUE;
    initNodePool();
    particleNodeFreeList = particleNodes;
    particleResetPending = FALSE;
    *(void**)activeParticleGroups = NULL;
    *(void**)(activeParticleGroups + 0x4) = NULL;
    initGroupPool();
    initCosTable();
    lbl_803CBC7C = 0;
}

void setParticleViewMtx(Mtx src) {
    PSMTXCopy(src, particleView);
    fn_800118AC(src, particleInverse);
    PSMTXCopy(particleInverse, particleRotation);
    particleRotation[2][3] = 0.0f;
    particleRotation[1][3] = 0.0f;
    particleRotation[0][3] = 0.0f;
    setParticleQuadSize(1.0f, 1.0f);
}

void getParticleViewMtx(Mtx dest) {
    PSMTXCopy(particleView, dest);
}

void getParticleRotationMtx(Mtx dest) {
    PSMTXCopy(particleRotation, dest);
}

void setParticleQuadSize(f32 x, f32 y) {
    s32 i;

    particleQuad[0].x = 0.5f * -x;
    particleQuad[0].y = 0.5f * -y;
    particleQuad[0].z = 0.0f;
    particleQuad[1].x = 0.5f * x;
    particleQuad[1].y = 0.5f * -y;
    particleQuad[1].z = 0.0f;
    particleQuad[2].x = 0.5f * x;
    particleQuad[2].y = 0.5f * y;
    particleQuad[2].z = 0.0f;
    particleQuad[3].x = 0.5f * -x;
    particleQuad[3].y = 0.5f * y;
    particleQuad[3].z = 0.0f;
    for (i = 0; i < 4; i++) {
        PSMTXMultVec(particleRotation, &particleQuad[i], &particleQuad[i]);
    }
}

void setParticleXform(f32 scaleX, f32 scaleY, f32 rot) {
    Mtx xform;
    Mtx rotMtx;
    int i;

    particleQuad[0].x = 0.5f * -scaleX;
    particleQuad[0].y = 0.5f * -scaleY;
    particleQuad[0].z = 0.0f;
    particleQuad[1].x = 0.5f * scaleX;
    particleQuad[1].y = 0.5f * -scaleY;
    particleQuad[1].z = 0.0f;
    particleQuad[2].x = 0.5f * scaleX;
    particleQuad[2].y = 0.5f * scaleY;
    particleQuad[2].z = 0.0f;
    particleQuad[3].x = 0.5f * -scaleX;
    particleQuad[3].y = 0.5f * scaleY;
    particleQuad[3].z = 0.0f;
    PSMTXRotRad(rotMtx, 'z', MTXDegToRad(rot));
    PSMTXConcat(particleRotation, rotMtx, xform);
    for (i = 0; i < 4; i++) {
        PSMTXMultVec(xform, &particleQuad[i], &particleQuad[i]);
    }
}

void drawParticleQuad(void* particle, int texture) {
    FlareNode* item = particle;
    ParticleTextures* base = (ParticleTextures*)texture;
    s32 k;

    loadParticleTexture(base, item->texIndex, GX_CLAMP, GX_CLAMP);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (k = 0; k < 4; k++) {
        u16* uv;

        GXPosition3f32(item->pos.x + particleQuad[k].x, item->pos.y + particleQuad[k].y, item->pos.z + particleQuad[k].z);
        GXColor1u32(item->color);
        uv = &particleQuadTexCoords[(item->uvIndex + k) * 2];
        GXTexCoord2f32((f32)uv[0], (f32)uv[1]);
    }
}

void loadParticleTexture(void* file, int idx, int wrapS, int wrapT) {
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
    ParticleGroup* g = allocParticleNodes(particleGroupFreeList, count, requireAll);
    ParticleGroup* prev;

    if (g == NULL) {
        return NULL;
    }
    prev = (ParticleGroup*)activeParticleGroups;
    particleGroupFreeList = ((ParticleGroup*)particleGroupFreeList)->next;
    g->update = update;
    g->priority = priority;
    g->type = type;
    g->active = TRUE;
    g->kind = kind;
    g->next = NULL;
    g->prev = NULL;

    while (prev->next != NULL && prev->next->priority < g->priority) {
        prev = prev->next;
    }
    g->next = prev->next;
    if (g->next != NULL) {
        g->next->prev = g;
    }
    g->prev = prev;
    prev->next = g;
    return g;
}

void* findParticleGroup(int arg0, u8 arg1) {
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
    freeParticleList(g->nodes);
    g->prev = NULL;
    g->next = particleGroupFreeList;
    particleGroupFreeList = g;
}

BOOL particleGroupTypeExists(u8 id) {
    ParticleGroup* g = ((ParticleGroup*)activeParticleGroups)->next;

    while (g != NULL) {
        if (g->type == id) {
            return TRUE;
        }
        g = g->next;
    }
    return FALSE;
}

void freeParticleGroupsOfType(u8 arg0) {
    ParticleGroup* node = ((ParticleGroup*)activeParticleGroups)->next;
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
            freeParticleList(found->nodes);
            found->prev = NULL;
            found->next = particleGroupFreeList;
            particleGroupFreeList = found;
        }
    }
}

ParticleGroup* allocParticleNodes(void* buf, int count, int requireAll) {
    s32 taken = 0;
    ParticleNode* cur = particleNodeFreeList;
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
            ((ParticleGroup*)buf)->nodes = particleNodeFreeList;
            particleNodeFreeList = cur;
            if (last != NULL) {
                last->next = NULL;
            }
        } else {
            ((ParticleGroup*)buf)->nodes = NULL;
        }
    }
    return buf;
}

void freeParticleList(void* particles) {
    u8* tail = (u8*)particles;

    while (tail != NULL && *(u8**)tail != NULL) {
        tail = *(u8**)tail;
    }
    if (tail != NULL) {
        *(void**)tail = particleNodeFreeList;
        particleNodeFreeList = particles;
    }
}

void sortParticleGroupByDepth(ParticleGroup* group) {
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

            PSMTXMultVec(particleView, &node->pos, &tmp);
            bestZ = tmp.z;
            best = NULL;
            for (; next != NULL; next = next->next) {
                if (next->delay <= 0 && next->life != 0) {
                    PSMTXMultVec(particleView, &next->pos, &cand);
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

f32 particleCos(s32 angle) {
    s32 idx = angle + 0x600;

    if (idx < 0) {
        idx = -idx;
    }
    idx &= 0x7FF;
    if (idx >= 0x401) {
        idx = 0x800 - idx;
    }
    return particleCosine[idx];
}

f32 particleSin(s32 angle) {
    s32 idx;

    if (angle < 0) {
        angle = -angle;
    }
    idx = angle & 0x7FF;
    if (idx >= 0x401) {
        idx = 0x800 - idx;
    }
    return particleCosine[idx];
}

#pragma dont_inline on
void randomDirectionInRange(Vec* in, Vec* out, f32 minElevation, f32 maxElevation, f32 minAzimuth, f32 maxAzimuth) {
    Vec axis;
    Vec referenceAxis = {1.0f, 0.0f, 0.0f};
    Vec direction;
    Quaternion quat;
    Mtx rot;
    s32 elevation;
    s32 azimuth;

    if (in != NULL) {
        memcpy(&direction, in, sizeof(Vec));
        in = &direction;
    }

    elevation = (s32)(2048.0f * (minElevation / 360.0f) + 0.5f);
    elevation = (maxElevation != minElevation)
                    ? elevation + rand() % (s32)(2048.0f * ((maxElevation - minElevation) / 360.0f) + 0.5f)
                    : elevation;
    out->x = particleCos(elevation - 0x600);
    out->y = particleCos(elevation);

    azimuth = (s32)(2048.0f * (minAzimuth / 360.0f) + 0.5f);
    if (maxAzimuth != minAzimuth) {
        azimuth += rand() % (s32)(2048.0f * ((maxAzimuth - minAzimuth) / 360.0f) + 0.5f);
    }
    out->z = out->x * particleCos(azimuth);
    if ((s32)azimuth < 0) {
        azimuth = -azimuth;
    }
    azimuth &= 0x7FF;
    if (azimuth >= 0x401) {
        azimuth = 0x800 - azimuth;
    }
    out->x *= particleCosine[azimuth];

    if (in != NULL && PSVECMag(in)) {
        quat.w = (f32)acos(PSVECDotProduct(&referenceAxis, in));
        PSVECCrossProduct(&referenceAxis, in, &axis);
        if (PSVECMag(&axis)) {
            C_QUATRotAxisRad(&quat, &axis, quat.w);
            PSMTXQuat(rot, &quat);
            PSMTXMultVec(rot, out, out);
        } else {
            PSVECScale(out, PSVECMag(in), out);
        }
    }
}
#pragma dont_inline reset

void spawnBouncingParticles(s32 count, u32 color, Vec* start, Vec* direction, f32 speed, u32 spawnFrames, f32 size, s32 texture) {
    ArcEmitter* emitter;

    emitter = (ArcEmitter*)allocParticleEffect(updateAndDrawBouncingParticles, 0x80, 0, count, TRUE, 1);
    if (emitter != NULL) {
        emitter->texture = texture;
        memcpy(&emitter->start, start, sizeof(Vec));
        memcpy(&emitter->direction, direction, sizeof(Vec));
        emitter->speed = speed;
        emitter->spawnFrames = spawnFrames;
        emitter->bounce = -0.4f;
        emitter->ground = -0.0001f;
        emitter->color = color;
        emitter->size = size;
    }
}

static inline void stepDrift(DriftParticle* p) {
    s32 i;
    s32 c;

    for (i = 0; i < 3; i++) {
        c = p->color[i] + p->dcolor[i];
        if (c < 0) {
            c = 0;
        } else if (c > 255) {
            c = 255;
        }
        p->color[i] = c;
        p->accelAxis[i] = p->forceAxis[i] / p->mass;
        p->velAxis[i] += p->accelAxis[i];
        p->posAxis[i] += p->velAxis[i];
    }
    c = p->color[i] + p->dcolor[i];
    if (c < 0) {
        c = 0;
    } else if (c > 255) {
        c = 255;
    }
    p->color[i] = c;
}

BOOL updateAndDrawBouncingParticles(u8* group) {
    ArcEmitter* emitter = (ArcEmitter*)group;
    s32 yaw;
    DriftParticle* p = emitter->particles;
    s32 alive = 0;
    s32 pitch;
    s32 index;
    s32 sineIndex;
    Quaternion q;
    Vec referenceAxis = {0.0f, -1.0f, 0.0f};
    Vec direction;
    Vec axis;
    Vec velocity;
    Mtx rotation;
    f32 halfSin;
    f32 angle;
    f32 sinPitch;
    f32 cosPitch;
    f32 speed;
    f32 spread;

    setParticleQuadSize(p->w, p->h);
    memcpy(&direction, &emitter->direction, sizeof(Vec));
    angle = acos(PSVECDotProduct(&referenceAxis, &direction));
    PSVECCrossProduct(&referenceAxis, &direction, &axis);
    angle *= 0.5f;
    halfSin = sin(angle);
    q.w = cos(angle);
    q.x = axis.x * halfSin;
    q.y = axis.y * halfSin;
    q.z = axis.z * halfSin;
    PSMTXQuat(rotation, &q);
    do {
        if (p->delay > 0) {
            p->delay -= (lbl_80366158[0x28] == 0);
        } else if (p->remaining != 0) {
            if (lbl_80366158[0x28] == 0) {
                p->force.z = 0.0f;
                p->force.x = 0.0f;
                p->force.y = 0.16344418f * p->mass;
                p->force.x += 0.001f * (-p->vel.x * p->mass);
                p->force.y += 0.001f * (-p->vel.y * p->mass);
                p->force.z += 0.001f * (-p->vel.z * p->mass);
                stepDrift(p);
                if (p->vel.y > 0.0f && p->pos.y >= emitter->ground) {
                    p->vel.y *= emitter->bounce;
                    p->remaining--;
                }
                if (fabs(p->pos.x) > 300.0 || fabs(p->pos.z) > 300.0) {
                    p->remaining = 0;
                }
            }
            drawParticleQuad(p, emitter->texture);
        } else if (emitter->spawnFrames != 0) {
            spread = bounceSpread;
            pitch = 512.0f * (1.0f - spread) + 512.0f * spread * rand() / 32767.0f;
            index = pitch;
            if (index < 0) {
                index = -index;
            }
            index &= 0x7FF;
            if (index >= 0x401) {
                index = 0x800 - index;
            }
            cosPitch = particleCosine[index];
            sineIndex = pitch + 0x600;
            if (sineIndex < 0) {
                sineIndex = -sineIndex;
            }
            sineIndex &= 0x7FF;
            if (sineIndex >= 0x401) {
                sineIndex = 0x800 - sineIndex;
            }
            sinPitch = particleCosine[sineIndex];
            yaw = rand();
            speed = emitter->speed / 60.0f * ((rand() & 0xF) + 90) / 100.0f;
            speed /= 0.001f;
            p->mass = 0.001f;
            p->pos.x = emitter->start.x;
            p->pos.y = emitter->start.y;
            p->pos.z = emitter->start.z;
            index = yaw;
            if (index < 0) {
                index = -index;
            }
            index &= 0x7FF;
            if (index >= 0x401) {
                index = 0x800 - index;
            }
            velocity.x = speed * cosPitch * particleCosine[index];
            velocity.y = -speed * sinPitch;
            velocity.z = speed * cosPitch * particleCos(yaw);
            velocity.y += 0.16344418f;
            PSMTXMultVec(rotation, &velocity, &velocity);
            p->vel.x = velocity.x;
            p->vel.y = velocity.y;
            p->vel.z = velocity.z;
            p->w = emitter->size;
            p->h = emitter->size;
            p->rgba = emitter->color;
            p->drgba = 0;
            p->remaining = 2;
            p->delay = yaw & bounceDelayMask;
            p->tex = 0xFF;
        } else {
            continue;
        }
        alive++;
    } while ((p = p->next) != NULL);
    if (emitter->spawnFrames > 0) {
        emitter->spawnFrames--;
    }
    return alive == 0;
}

void spawnFlareBurstAtBone(u16 id, s32 player, s32 other, void* extra) {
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

    v.x = particleView[0][3];
    v.y = particleView[1][3];
    v.z = particleView[2][3];
    colors[0] = (flareParams.red << 24) | (flareParams.green << 16) | (flareParams.blue << 8) | 0xFF;
    for (i = 1; i < 32; i++) {
        colors[i] = colors[0];
    }
    params = &flareParams;
    params->texture = effectTexture;
    g = allocParticleEffect(updateAndDrawFlares, 0x80, 0, 1, TRUE, 6);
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
        spawnRadialParticles(&pos, extra);
    }
}

void spawnFadingFlare(Vec* pos) {
    FlareParams cfg;
    ParticleGroup* g;
    FlareNode* node;
    f32 size;

    memcpy(&cfg, &flareParams, sizeof(cfg));
    cfg.texture = effectTexture;
    cfg.peakAlpha = 0xFF;
    cfg.size = 500000;
    cfg.endSize = 700000;
    cfg.life = 0x20;

    g = allocParticleEffect(updateAndDrawFadingFlares, 0x80, 0, 1, TRUE, 7);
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

void spawnFlareBurst(Vec* pos, u8* params) {
    FlareParams* cfg = &flareParams;
    ParticleGroup* g;
    FlareNode* node;
    f32 size;
    f32 div = 100000.0f;

    flareParams.texture = effectTexture;
    g = allocParticleEffect(updateAndDrawFlares, 0x80, 0, 1, TRUE, 6);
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

    spawnRadialParticles(pos, params);
}

s32 compareParticleZ(const f32* a, const f32* b) {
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

void* sortParticleList(void* head, s32 count) {
    int n = count;
    return sortNodesByDepth(head, n, particleView);
}

void spawnParticleRing(s32 arg0, u8* arg1) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    found = findGroupAfter(NULL, 5);
    if (found != NULL) {
        g = allocParticleNodes(&tmp, *(s32*)(arg1 + 0x8), TRUE);
        if (g != NULL) {
            initParticleRing(g, (Vec*)arg0, arg1);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = allocParticleEffect(updateAndDrawBurstParticles, 0x11, 0, *(s32*)(arg1 + 0x8), TRUE, 5);
        if (g != NULL) {
            g->_18 = 0;
            initParticleRing(g, (Vec*)arg0, arg1);
        }
    }
}

void initParticleRing(ParticleGroup* g, Vec* pos, u8* cfg) {
    const SwirlParams* params = (const SwirlParams*)cfg;
    SwirlParticle* node = (SwirlParticle*)g->nodes;
    s32 i;
    s32 index;
    s32 angle;
    f32 sine;
    f32 cosine;
    f32 vel;
    f32 theta;
    f32 scale;

    g->texture = params->texture;
    for (i = 0; i < g->count; i++) {
        angle = (i * 0x5000 / g->count + 5) / 10;
        index = __abs(angle + 0x600) & 0x7FF;
        if (index >= 0x401) {
            index = 0x800 - index;
        }
        sine = particleCosine[index];
        cosine = particleSin(angle);
        node->pos.x = pos->x;
        node->pos.y = pos->y;
        node->pos.z = pos->z;

        vel = (f32)params->speed / 100000.0f * (1.0f - 0.01f * burstSpeedVariance + 0.02 * burstSpeedVariance * (rand() % 256) / 256.0);
        node->vel.x = sine * vel;
        node->vel.y = 0.0f;
        node->vel.z = cosine * vel;
        node->offset = 0.0f;

        theta = (f32)params->tiltSpread / 100000.0f * 3.1415927f / 180.0f * (f32)(0x80 - rand() % 256) / 128.0f
                + (f32)params->tilt / 100000.0f * 3.1415927f / 180.0f;
        sine = sin(theta);
        cosine = cos(theta);
        scale = (f32)params->scale / 100000.0f;
        node->cornerX = scale * (sine - cosine);
        node->cornerY = scale * (cosine + sine);
        node->scale = 0.01f * (f32)(8 - rand() % 16) + (f32)params->scale / 100000.0f;
        node->initialScaleFactor = (f32)params->initialScaleFactor / 100000.0f;
        node->finalScaleFactor = (f32)params->finalScaleFactor / 100000.0f;
        node->fadeOutFrames = params->life - params->fadeInFrames;
        node->velocityFactor = (f32)params->velocityFactor / 100000.0f
                               * (1.0f - 0.01f * burstSpeedVariance + 0.02 * burstSpeedVariance * (rand() % 256) / 256.0);
        node->color = params->color;
        node->peakAlpha = params->peakAlpha;
        node->offset = (f32)params->offset / 100000.0f;
        node->offsetMode = params->offsetMode;
        node->life = node->remaining = params->life;
        node->_4C = 1;
        node->_4E = 0;
        node->texIndex = params->texIndex;
        node->additive = params->additive;
        node = node->next;
    }
}

static inline SwirlParticle* sortSwirlParticles(SwirlParticle* head, int count) {
    s32 n;
    ParticleSortEntry* buf;
    ParticleSortEntry* cursor;
    SwirlParticle* node;
    s32 i;
    ParticleSortEntry* p;
    Vec tmp;

    i = 0;
    n = count;
    if (count != 0) {
        buf = _OSAllocFromHeap(0x20, count * 2 * sizeof(ParticleSortEntry));
        node = head;
        cursor = buf;
        while (node != NULL) {
            if (i >= count) {
                OSReport("zsort particle err.\n");
                break;
            }
            cursor->node = (u8*)node;
            PSMTXMultVec(particleView, &node->pos, &tmp);
            cursor->z = tmp.z;
            cursor++;
            i++;
            node = node->next;
        }
        mergeSort(buf, buf + count, count, sizeof(ParticleSortEntry), compareParticleZ);
        head = (SwirlParticle*)buf->node;

        p = buf;
        while (--n != 0) {
            ((SwirlParticle*)p->node)->next = (SwirlParticle*)p[1].node;
            p++;
        }
        ((SwirlParticle*)p->node)->next = NULL;
        freeMemoryBlock(buf);
    }
    return head;
}

BOOL updateAndDrawBurstParticles(u8* group) {
    ParticleGroup* e = (ParticleGroup*)group;
    s32 alive = 0;
    s32 blend;
    SwirlParticle** link;
    SwirlParticle* dead;
    SwirlParticle* tail;
    SwirlParticle* p;
    s32 alpha;
    s32 i;
    f32 r;
    f32 ofs;
    Vec a;
    Vec b;

    GXLoadPosMtxImm(particleView, GX_PNMTX0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, e->_18);
    blend = -1;
    {
        s32 count = e->count;
        p = sortSwirlParticles((SwirlParticle*)e->nodes, count);
    }
    e->nodes = (ParticleNode*)p;
    link = (SwirlParticle**)&e->nodes;
    tail = NULL;
    dead = NULL;
    do {
        if (blend != p->additive) {
            blend = p->additive;
            if (p->additive != 0) {
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
            } else {
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            }
        }
        if (p->offsetMode == 0) {
            if (p->cornerX * p->cornerX > p->cornerY * p->cornerY) {
                r = p->scale * p->cornerX / 2.0f;
            } else {
                r = p->scale * p->cornerY / 2.0f;
            }
            ofs = r;
            if (r > 0.0f) {
                ofs = -r;
            }
            ofs *= p->offset;
            particleQuad[0].x = -p->scale * p->cornerX / 2.0f;
            particleQuad[0].y = ofs - p->scale * p->cornerY / 2.0f;
            particleQuad[0].z = 0.0f;
            particleQuad[1].x = -p->scale * p->cornerY / 2.0f;
            particleQuad[1].y = p->scale * p->cornerX / 2.0f + ofs;
            particleQuad[1].z = 0.0f;
            particleQuad[2].x = p->scale * p->cornerX / 2.0f;
            particleQuad[2].y = p->scale * p->cornerY / 2.0f + ofs;
            particleQuad[2].z = 0.0f;
            particleQuad[3].x = p->scale * p->cornerY / 2.0f;
            particleQuad[3].y = ofs - p->scale * p->cornerX / 2.0f;
            particleQuad[3].z = 0.0f;
        } else {
            a.x = p->cornerX / 2.0f;
            a.y = p->cornerY / 2.0f;
            a.z = 0.0f;
            b.x = p->cornerY / 2.0f;
            b.y = -p->cornerX / 2.0f;
            b.z = 0.0f;
            PSVECAdd(&a, &b, &b);
            PSVECNormalize(&b, &b);
            PSVECScale(&b, p->offset, &b);
            particleQuad[0].x = b.x - p->scale * p->cornerX / 2.0f;
            particleQuad[0].y = b.y - p->scale * p->cornerY / 2.0f;
            particleQuad[0].z = 0.0f;
            particleQuad[1].x = b.x - p->scale * p->cornerY / 2.0f;
            particleQuad[1].y = p->scale * p->cornerX / 2.0f + b.y;
            particleQuad[1].z = 0.0f;
            particleQuad[2].x = p->scale * p->cornerX / 2.0f + b.x;
            particleQuad[2].y = p->scale * p->cornerY / 2.0f + b.y;
            particleQuad[2].z = 0.0f;
            particleQuad[3].x = p->scale * p->cornerY / 2.0f + b.x;
            particleQuad[3].y = b.y - p->scale * p->cornerX / 2.0f;
            particleQuad[3].z = 0.0f;
        }
        if (p->fadeOutFrames <= p->remaining) {
            if (lbl_80366158[0x28] == 0) {
                p->scale *= p->initialScaleFactor;
            }
            alpha = p->peakAlpha * (p->life - p->remaining) / (p->life - p->fadeOutFrames);
        } else {
            if (lbl_80366158[0x28] == 0) {
                p->scale *= p->finalScaleFactor;
            }
            alpha = p->peakAlpha * p->remaining / p->fadeOutFrames;
        }
        for (i = 0; i < 4; i++) {
            PSMTXMultVec(particleRotation, &particleQuad[i], &particleQuad[i]);
        }
        drawParticleQuad(p, e->texture);
        if (alpha < 0) {
            p->remaining = 0;
        } else if (lbl_80366158[0x28] == 0) {
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
            p->vel.x *= p->velocityFactor;
            p->vel.y *= p->velocityFactor;
            p->vel.z *= p->velocityFactor;
            p->rgba[3] = alpha;
            p->remaining--;
        }
        if (p->remaining == 0) {
            *link = p->next;
            if (tail != NULL) {
                tail->next = p;
            } else {
                dead = p;
            }
            tail = p;
            p->next = NULL;
            e->count--;
        } else {
            link = &p->next;
            alive++;
        }
        p = *link;
    } while (p != NULL);
    if (dead != NULL) {
        freeParticleList(dead);
    }
    return alive == 0;
}

void spawnParticleBurst(Vec* position, Vec* direction, void* config, s32 id) {
    SwirlParams* params = (SwirlParams*)config;
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    if (params->count <= 0) {
        return;
    }

    found = findGroupAfter(NULL, id);
    if (found != NULL) {
        g = allocParticleNodes(&tmp, params->count, TRUE);
        if (g != NULL) {
            initParticleBurst(g, position, direction, (u8*)params);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = allocParticleEffect(updateAndDrawBurstParticles, 0x11, 0, params->count, TRUE, id);
        if (g != NULL) {
            g->_18 = 0;
            initParticleBurst(g, position, direction, (u8*)params);
        }
    }
}

void initParticleBurst(void* group, Vec* pos, Vec* dir, u8* cfg) {
    u8* g = (u8*)group;
    s32* c = (s32*)cfg;
    u8* node = *(u8**)(g + 0xC);
    Mtx rot;
    Mtx xform;
    Vec tmp;
    Vec axis;
    Vec referenceAxis = {0.0f, -1.0f, 0.0f};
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
    PSVECCrossProduct(&referenceAxis, &axis, &cross);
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
        speed = (f32)c[4] / 100000.0f * (1.0f - 0.01f * burstSpeedVariance + 0.02 * burstSpeedVariance * (rand() % 256) / 256.0);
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
        *(f32*)(node + 0x28) = (f32)c[5] / 100000.0f * (1.0f - 0.01f * burstSpeedVariance + 0.02 * burstSpeedVariance * (rand() % 256) / 256.0);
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

void spawnAlignedParticleBurst(Vec* start, Vec* dir, Vec* end, u8* params, int id) {
    ParticleGroup* found = findGroupAfter(NULL, id);

    if (found != NULL) {
        ParticleGroup tmp;
        ParticleNode* tail;
        ParticleGroup* added = allocParticleNodes(&tmp, *(s32*)(params + 0x8), TRUE);

        if (added != NULL) {
            initAlignedParticleBurst(added, start, dir, end, params);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = added->nodes;
            found->count += added->count;
        }
    } else {
        found = allocParticleEffect(updateAndDrawBurstParticles, 0x11, 0, *(s32*)(params + 0x8), TRUE, id);
        if (found != NULL) {
            found->_18 = 0;
            initAlignedParticleBurst(found, start, dir, end, params);
        }
    }
}

void initAlignedParticleBurst(void* group, Vec* pos, Vec* dir, Vec* vel, u8* cfg) {
    u8* g = (u8*)group;
    s32* c = (s32*)cfg;
    u8* node;
    Mtx rot;
    Mtx xform;
    Vec side;
    Vec axis;
    Vec cross;
    Vec referenceAxis = {0.0f, -1.0f, 0.0f};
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
    PSVECCrossProduct(&referenceAxis, &axis, &cross);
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
        PSMTXMultVec(particleView, pos, &side);
        PSMTXMultVec(particleView, &axis, &axis);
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
        *(f32*)(node + 0x28) = (f32)c[5] / 100000.0f * (1.0f - 0.01f * alignedBurstSpeedVariance + 0.02 * alignedBurstSpeedVariance * (rand() % 256) / 256.0);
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

BOOL drawFireball(u8* group) {
    ParticleGroup* emitter = (ParticleGroup*)group;
    FlareNode* node = (FlareNode*)emitter->nodes;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    do {
        setParticleQuadSize(node->sizeX, node->sizeY);
        if (node->subtract != 0) {
            GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
        } else {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
        }
        drawParticleQuad(node, emitter->texture);
        node = node->next;
    } while (node != NULL);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    return TRUE;
}

void spawnFireball(Vec* start, Vec* dir, u8* hdr) {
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
    g = allocParticleEffect(drawFireball, 0x80, 0, c[2] * 2, TRUE, 8);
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

void spawnSkidMark(Vec* pos, s32 id, u8* cfg) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    u8* tail;

    found = findGroupAfter(NULL, 6);
    if (found != NULL) {
        g = allocParticleNodes(&tmp, 1, TRUE);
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
        g = allocParticleEffect(updateAndDrawSkidMarks, 0x10, 0, 1, TRUE, 6);
        if (g != NULL) {
            initPulseNode(g, pos, id, (s32*)cfg);
        }
    }
}

BOOL extendSkidMark(Vec* src, s32 key) {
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

BOOL updateAndDrawSkidMarks(u8* group) {
    GXTexObj texObj;
    Vec dir;
    GXTlutObj tlutObj;
    u8* node = *(u8**)(group + 0xC);
    s32 alive = 0;
    u8* removedHead;
    u8* removedTail;
    u8** link = (u8**)(group + 0xC);
    u8* base;
    f32 zero;
    u8* tex;
    f32 mag;
    s32 prim;
    s32 a;
    s32 idx;

    removedTail = NULL;
    removedHead = NULL;
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZMode(1, 3, 0);
    zero = 0.0f;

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
            PSVECScale(&dir, *(f32*)(node + 0x1C) / 2.0f, &dir);
            prim = GX_TRIANGLESTRIP;
        } else {
            dir.x = zero;
            dir.y = zero;
            dir.z = -(*(f32*)(node + 0x1C)) / 2.0f;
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
        freeParticleList(removedHead);
    }
    return alive == 0;
}

BOOL updateAndDrawFlares(u8* arg) {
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
        setParticleQuadSize(node->sizeX, node->sizeY);
        drawParticleQuad(node, group->texture);
        alive += node->life > 0;
        node = node->next;
    } while (node != NULL);
    return alive == 0;
}

BOOL updateAndDrawFadingFlares(u8* arg) {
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
        setParticleQuadSize(node->sizeX, node->sizeY);
        drawParticleQuad(node, group->texture);
        alive += node->life > 0;
        node = node->next;
    } while (node != NULL);
    return alive == 0;
}

void spawnPeachStarEffect(Vec* start, Vec* end, DriftParams* params) {
    f32 speed;
    f32 sizeMin;
    f32 sizeRange;
    f32 yawMin;
    f32 yawMax;
    f32 pitchMin;
    f32 pitchMax;
    f32 angleBase;
    f32 angleRange;
    Vec d;
    DriftEmitter* e;
    DriftParticle* p;
    s32 a;
    f32 size;
    f32 w;
    f32 h;
    s32 i;
    s32 sign = 1;

    yawMin = params->yaw[0] / 100000.0f;
    yawMax = params->yaw[1] / 100000.0f;
    pitchMin = params->pitch[0] / 100000.0f;
    pitchMax = params->pitch[1] / 100000.0f;
    sizeMin = params->size[0] / 100000.0f;
    sizeRange = params->size[1] / 100000.0f - sizeMin;
    angleBase = 45.0f + params->angle[0] / 100000.0f;
    angleRange = (params->angle[1] - params->angle[0]) / 100000.0f;
    PSVECSubtract(end, start, &d);
    speed = params->speed / 100000.0f;
    e = allocParticleEffect(updateAndDrawPeachStarEffect, 0x80, 0, params->count, TRUE, 9);
    if (e != NULL) {
        e->texture = params->texture;
        e->fadeAge = params->fadeAge;
        memcpy(&e->target, end, sizeof(Vec));
        memcpy(&e->previousTarget, end, sizeof(Vec));
        p = e->particles;
        do {
            p->delay = rand() % params->delay;
            p->remaining = params->frameCount - p->delay - rand() % params->lifeVar;
            p->pos.x = start->x;
            p->pos.y = start->y;
            p->pos.z = start->z;
            p->vel.x = d.x / (f32)(p->remaining - 1);
            p->vel.y = d.y / (f32)(p->remaining - 1);
            p->vel.z = d.z / (f32)(p->remaining - 1);
            randomDirectionInRange(NULL, &p->force, yawMin, yawMax, pitchMin, pitchMax);
            PSVECScale(&p->force, speed * (0.5f * (rand() % 256) + 0.75f), &p->force);
            p->force.x *= sign;
            sign = -sign;
            PSVECScale(&p->force, 0.5f * -p->remaining, &p->accel);
            PSVECAdd(&p->vel, &p->accel, &p->vel);
            p->mass = 1.0f;
            if (angleRange) {
                a = 2048.0f * (angleBase + angleRange * rand() / 32767.0f) / 360.0f + 0.5f;
                size = 1.4142135f * ((sizeMin + sizeRange * rand() / 32767.0f) / 2.0f);
                i = a;
                if (i < 0) {
                    i = -i;
                }
                i &= 0x7FF;
                if (i >= 0x401) {
                    i = 0x800 - i;
                }
                w = size * particleCosine[i];
                h = size * particleCos(a);
                p->w = w;
                p->h = h;
                p->texCoords = (rand() & 1) ? 0x1B : 0xE4;
            } else {
                p->h = p->w = (sizeMin + sizeRange * rand() / 32767.0f) / 2.0f;
                p->texCoords = 0xB1;
            }
            p->rgba = 0xFFFFFFFF;
            p->drgba = 0;
            p->tex = params->tex;
            p = p->next;
        } while (p != NULL);
    }
}

void setPeachStarEffectTarget(Vec* target) {
    DriftEmitter* effect = (DriftEmitter*)findGroupAfter(NULL, 9);

    if (effect != NULL) {
        memcpy(&effect->previousTarget, &effect->target, sizeof(Vec));
        memcpy(&effect->target, target, sizeof(Vec));
    }
}

BOOL updateAndDrawPeachStarEffect(u8* group) {
    GXTexObj texObj;
    Vec eye;
    GXTlutObj tlutObj;
    Mtx ident;
    ParticleUV* uvs = particleQuadUVs;
    ParticleUV* uv;
    u8* paused;
    u8* node;
    u8* base;
    u8* tex;
    s32 alive = 0;
    s32 idx;
    s32 i;
    u8* axis;
    u8* channel;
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
        PSMTXMultVec(particleView, (Vec*)(node + 0x4), &eye);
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
        for (axis = node, i = 0; i < 3; i++, axis += sizeof(f32)) {
            channel = node + i;
            c = channel[0x40] + (s8)channel[0x44];
            if (c < 0) {
                c = 0;
            } else if (c > 0xFF) {
                c = 0xFF;
            }
            channel[0x40] = c;
            *(f32*)(axis + 0x1C) = *(f32*)(axis + 0x28) / *(f32*)(node + 0x34);
            *(f32*)(axis + 0x10) += *(f32*)(axis + 0x1C);
            *(f32*)(axis + 0x4) += *(f32*)(axis + 0x10);
        }
        channel = node + i;
        c = channel[0x40] + (s8)channel[0x44];
        if (c < 0) {
            c = 0;
        } else if (c > 0xFF) {
            c = 0xFF;
        }
        channel[0x40] = c;
        if (*(s16*)(node + 0x4A) <= *(s32*)(group + 0x30) && node[0x47] == 0) {
            node[0x47] = -0x100 / *(s16*)(node + 0x4A);
        }
    } while ((node = *(u8**)node) != NULL);

    GXLoadPosMtxImm(particleView, 0);
    return alive == 0;
}

void spawnDaisyStarEffect(Vec* from, Vec* to, u8* desc) {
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
    f32 scaleLo;
    f32 scaleRange;
    f32 turnLo1;
    f32 turnHi1;
    f32 turnLo2;
    f32 turnHi2;
    f32 velLo;
    f32 velRange;
    f32 spinLo;
    f32 spinRange;
    f32 radLo;
    f32 radRange;
    f32 cLo;
    f32 cRange;
    f32 aLo;
    f32 aRange;
    f32 bLo;
    f32 bRange;
    f32 dLo;
    f32 dRange;
    f32 posLo;
    f32 posRange;
    f32 val;
    f32 width;
    f32 radius;
    f32 sn;
    s32 sign = 1;

    g = allocParticleEffect(updateAndDrawDaisyStarEffect, 0x80, 0, c[2], TRUE, 0xA);
    if (g != NULL) {
        gb = (u8*)g;
        lo = (s32)((f32)c[4] * ((f32)c[5] / 100000.0f));
        range = (s32)((f32)c[4] * ((f32)c[6] / 100000.0f) - (f32)lo);
        scaleLo = (f32)c[7] / 100000.0f;
        scaleRange = (f32)(c[8] - c[7]) / 100000.0f;
        lifeLo = c[9];
        lifeRange = c[10] - lifeLo;
        delayLo = c[11];
        delayRange = c[12] - delayLo;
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
            randomDirectionInRange((Vec*)(node + 0x10), (Vec*)(node + 0x10), turnLo1, turnHi1, turnLo2, turnHi2);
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
            width = radius * particleCos(angle - 0x600);
            sn = particleCos(angle);
            *(f32*)(node + 0x1C) = width;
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

BOOL updateAndDrawDaisyStarEffect(u8* group) {
    GXTexObj texObj;
    Mtx ident;
    Mtx rot;
    u8* node;
    u8* base;
    u8* tex;
    u8* paused;
    ParticleUV* uvs = particleQuadUVs;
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
    u16 middleDuration;
    u16 finalDuration;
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
        middleDuration = *(u16*)(node + 0x44);
        finalDuration = *(u16*)(node + 0x46);
        alive++;
        rem = *(u16*)(node + 0x3C) + *(u16*)(node + 0x3E) + *(u16*)(node + 0x40);
        total = *(u16*)(node + 0x42) + middleDuration + finalDuration;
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
            e = easeCos((f32)*(u16*)(node + 0x3E) / (f32)middleDuration);
            PSVECAdd((Vec*)(group + 0x30), (Vec*)(node + 0x4), &v1);
            PSVECScale(&v1, 1.0 - e + *(f32*)(node + 0x2C) * e, &v2);
            PSVECScale((Vec*)(node + 0x10), *(f32*)(node + 0x24) * e, &delta);
            *(u16*)(node + 0x3E) -= (paused[0x28] == 0);
        } else {
            e = easeCos((f32)*(u16*)(node + 0x40) / (f32)finalDuration);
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
        PSMTXMultVec(particleView, &v2, &v2);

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

    GXLoadPosMtxImm(particleView, 0);
    return alive == 0;
}

void spawnBallTrailParticles(Vec* pos, Vec* dir, u8* cfg) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    found = findGroupAfter(NULL, 5);
    if (found != NULL) {
        g = allocParticleNodes(&tmp, *(s32*)(cfg + 0x8), TRUE);
        if (g != NULL) {
            initBallTrailParticles(g, pos, dir, cfg);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = allocParticleEffect(updateAndDrawBurstParticles, 0x11, 0, *(s32*)(cfg + 0x8), TRUE, 5);
        if (g != NULL) {
            g->_18 = 0;
            initBallTrailParticles(g, pos, dir, cfg);
        }
    }
}

void initBallTrailParticles(void* group, Vec* pos, Vec* dir, u8* cfg) {
    s32* c = (s32*)cfg;
    u8* node = *(u8**)((u8*)group + 0xC);
    Mtx rot;
    Vec vs[2] = {{1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};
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
        *(f32*)(node + 0x28) = (f32)c[5] / 100000.0f * (1.0f - 0.01f * ballTrailSpeedVariance + 0.02 * ballTrailSpeedVariance * (rand() % 256) / 256.0);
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

void spawnWaterSplash(Vec* src, u8* desc, u8 flag) {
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
        g = allocParticleNodes(&listA, c[18], TRUE);
        if (g != NULL) {
            gb = (u8*)g;
            if (flag && c[2] != 0) {
                second = allocParticleNodes(&listB, c[2], TRUE);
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
            initWaterSplash(gb, desc, src);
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
        g = allocParticleEffect(updateAndDrawWaterSplash, 0x80, 0, c[18], TRUE, 0xE);
        if (g != NULL) {
            gb = (u8*)g;
            g->texture = c[0];
            if (flag) {
                second = allocParticleNodes(&listA, c[2], TRUE);
                if (second == NULL) {
                    return;
                }
                *(ParticleNode**)(gb + 0x18) = second->nodes;
                *(u16*)(gb + 0x1C) = c[2];
            } else {
                *(ParticleNode**)(gb + 0x18) = NULL;
                *(u16*)(gb + 0x1C) = 0;
            }
            initWaterSplash((u8*)g, desc, src);
        }
    }
}

void initWaterSplash(u8* group, u8* desc, Vec* src) {
    u8* node;
    s32 i;
    f32 w;
    f64 base1;
    s32* c = (s32*)desc;
    f32* d = (f32*)desc;

    i = 0;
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
        *(s16*)(node + 0x48) = 0;
    } while ((node = *(u8**)node) != NULL);

    {
    f32 radiansPerDegree = particleRadiansPerDegree();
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
        *(f32*)(node + 0x4) = d[14] * (f32)cos((radiansPerDegree * d[15] + (f32)i * (radiansPerDegree * (d[16] / (f32)c[2])))) + src->x;
        *(f32*)(node + 0x8) = base + (-src->y - *(f32*)(node + 0x3C) * k);
        *(f32*)(node + 0xC) = d[14] * (f32)sin((radiansPerDegree * d[15] + (f32)i * (radiansPerDegree * (d[16] / (f32)c[2])))) + src->z;
        *(s16*)(node + 0x24) = (s16)c[4];
        *(s16*)(node + 0x26) = (s16)c[3];
        *(f32*)(node + 0x10) = (d[6] - d[5]) / (f32)*(s16*)(node + 0x24);
        *(f32*)(node + 0x18) = (d[9] - d[8]) / (f32)*(s16*)(node + 0x24);
        *(s16*)(node + 0x20) = (s16)((c[12] - c[11]) / *(s16*)(node + 0x24));
        *(f32*)(node + 0x14) = (d[7] - d[6]) / (f32)(*(s16*)(node + 0x26) - *(s16*)(node + 0x24));
        *(f32*)(node + 0x1C) = (d[10] - d[9]) / (f32)(*(s16*)(node + 0x26) - *(s16*)(node + 0x24));
        *(s16*)(node + 0x22) = (s16)((c[13] - c[12]) / (*(s16*)(node + 0x26) - *(s16*)(node + 0x24)));
        *(s16*)(node + 0x48) = i * 2;
        i++;
        node = *(u8**)node;
    }
    }
}

static f32 particleRadiansPerDegree(void) {
    return 0.017453292f;
}

BOOL updateAndDrawWaterSplash(u8* group) {
    u32 count;
    s32 alive = 0;
    u8* node;
    u8** link;
    u8* tail;
    u8* removedTail;
    u8* removedHead;

    count = *(u16*)(group + 0x14) & 0xFFF;
    if (count != 0) {
        node = sortParticleList(*(u8**)(group + 0xC), *(u16*)(group + 0x14) & 0xFFF);
        *(u8**)(group + 0xC) = node;
        removedHead = removedTail = NULL;
        link = (u8**)(group + 0xC);
        do {
            if (*(s16*)(node + 0x4A) != 0) {
                if (*(s16*)(node + 0x48) <= 0) {
                    if (updateAndDrawWaterRipple(group, node)) {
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
            freeParticleList(removedHead);
        }
    }

    count = *(u16*)(group + 0x1C);
    if (count != 0) {
        node = sortParticleList(*(u8**)(group + 0x18), *(u16*)(group + 0x1C));
        *(u8**)(group + 0x18) = node;
        link = (u8**)(group + 0x18);
        removedHead = removedTail = NULL;
        do {
            if (*(s16*)(node + 0x4A) != 0) {
                if (*(s16*)(node + 0x48) <= 0) {
                    if (updateAndDrawSplashSpray(group, node)) {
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
            freeParticleList(removedHead);
        }
    }
    return alive == 0;
}

u8 updateAndDrawWaterRipple(u8* group, u8* item) {
    Vec corners[4];
    ParticleNode* p = (ParticleNode*)item;
    s32 alpha;
    u8* base = *(u8**)(group + 0x10);
    u8* tex;
    s32 idx = p->texIndex;
    s32 k;
    GXTexObj texObj;
    GXTlutObj tlutObj;

    corners[0].x = -p->sizeX / 2;
    corners[0].z = p->sizeY / 2;
    corners[1].x = p->sizeX / 2;
    corners[1].z = p->sizeY / 2;
    corners[2].x = p->sizeX / 2;
    corners[2].z = -p->sizeY / 2;
    corners[3].x = -p->sizeX / 2;
    corners[3].z = -p->sizeY / 2;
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

        GXPosition3f32(p->pos.x + corners[k].x, p->pos.y + corners[k].y, p->pos.z + corners[k].z);
        GXColor1u32(*(u32*)(item + 0x40));
        uv = &particleQuadTexCoords[(item[0x4E] + k) * 2];
        GXTexCoord2f32((f32)uv[0], (f32)uv[1]);
    }

    alpha = p->alpha;
    if (*(s16*)(item + 0x1E) - p->life < *(s16*)(item + 0x1C)) {
        p->sizeX += *(f32*)(item + 0x10);
        p->sizeY = p->sizeX;
        alpha += *(s16*)(item + 0x18);
    } else {
        p->sizeX += *(f32*)(item + 0x14);
        p->sizeY = p->sizeX;
        alpha += *(s16*)(item + 0x1A);
    }
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha > 0xFF) {
        alpha = 0xFF;
    }
    p->alpha = (u8)alpha;
    p->life -= 1;
    return p->life == 0;
}

u8 updateAndDrawSplashSpray(u8* group, u8* item) {
    ParticleGroup* emitter = (ParticleGroup*)group;
    GlowParticle* p = (GlowParticle*)item;
    s32 alpha;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
    setParticleQuadSize(p->w, p->h);
    drawParticleQuad(p, emitter->texture);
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

void spawnRadialParticles(Vec* pos, u8* cfg) {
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

    g = allocParticleEffect(updateAndDrawRadialParticles, 0x80, 0, c[2], TRUE, 0xB);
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
            randomDirectionInRange(NULL, (Vec*)(node + 0x10), yaw, yaw + step, pitch, pitch + step);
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

BOOL updateAndDrawRadialParticles(u8* group) {
    Mtx ident = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}};
    Vec quad[4];
    struct {
        Vec proj;
        Vec perp;
    } axis;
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
    GXLoadPosMtxImm(ident, GX_PNMTX0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    PSMTXMultVec(particleView, (Vec*)(group + 0x18), &eye);
    base = *(u8**)(group + 0x10);
    node = *(u8**)(group + 0xC);
    idx = node[0x4D];
    if (base == NULL) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    } else {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
        tex = base + ((TextureBody*)(base + 4))[idx].unk1C * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), GX_CLAMP, GX_CLAMP, GX_FALSE, GX_TLUT0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, GX_TLUT0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), GX_CLAMP, GX_CLAMP, GX_FALSE);
        }
        GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&texObj, GX_TEXMAP1);
    }

    while (node != NULL) {
        if (*(s16*)(node + 0x48) != 0) {
            *(s16*)(node + 0x48) -= 1;
        } else if (*(s16*)(node + 0x4A) != 0) {
            PSVECAdd((Vec*)(node + 0x10), (Vec*)(node + 0x1C), (Vec*)(node + 0x10));
            PSVECAdd((Vec*)(node + 0x4), (Vec*)(node + 0x10), (Vec*)(node + 0x4));
            node[0x43] = node[0x44] * *(s16*)(node + 0x4A) / *(s16*)(node + 0x46);
            if (eye.z <= -1.0f) {
                PSMTXMultVec(particleView, (Vec*)(node + 0x4), &p);
                axis.proj.x = eye.x * p.z / eye.z;
                axis.proj.y = eye.y * p.z / eye.z;
                axis.proj.z = p.z;
                PSVECSubtract(&p, &axis.proj, &axis.proj);
                axis.perp.x = -axis.proj.y;
                axis.perp.y = axis.proj.x;
                axis.proj.z = 0.0f;
                axis.perp.z = 0.0f;
                elapsed = *(s16*)(node + 0x46) - *(s16*)(node + 0x4A);
                scaleA = *(f32*)(node + 0x28) + *(f32*)(node + 0x30) * (f32)elapsed / (f32)*(s16*)(node + 0x46);
                scaleB = *(f32*)(node + 0x2C) + *(f32*)(node + 0x34) * (f32)elapsed / (f32)*(s16*)(node + 0x46);
                PSVECScale(&axis.proj, scaleB, &axis.proj);
                PSVECScale(&axis.perp, scaleA / 2.0f, &axis.perp);
                PSVECAdd(&p, &axis.perp, &quad[0]);
                PSVECSubtract(&p, &axis.perp, &quad[1]);
                PSVECSubtract(&quad[1], &axis.proj, &quad[2]);
                PSVECSubtract(&quad[0], &axis.proj, &quad[3]);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(quad[0].x, quad[0].y, quad[0].z);
                GXColor1u32(*(u32*)(node + 0x40));
                GXTexCoord2f32(0.0f, 1.0f);
                GXPosition3f32(quad[1].x, quad[1].y, quad[1].z);
                GXColor1u32(*(u32*)(node + 0x40));
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(quad[2].x, quad[2].y, quad[2].z);
                GXColor1u32(*(u32*)(node + 0x40));
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(quad[3].x, quad[3].y, quad[3].z);
                GXColor1u32(*(u32*)(node + 0x40));
                GXTexCoord2f32(1.0f, 1.0f);
            }
            *(s16*)(node + 0x4A) -= 1;
        } else {
            count--;
        }
        node = *(u8**)node;
    }

    GXLoadPosMtxImm(particleView, GX_PNMTX0);
    return count == 0;
}

void initRotatingParticles(void* group, Vec* origin, Vec* dirIn, u8* cfg) {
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
        randomDirectionInRange(dirIn, (Vec*)(node + 0x10), yaw, yaw + yawRange, pitch, pitch + pitchRange);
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

void spawnRotatingParticles(Vec* pos, Vec* dirIn, u8* cfg) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    found = findGroupAfter(NULL, 0xC);
    if (found != NULL) {
        g = allocParticleNodes(&tmp, *(s32*)(cfg + 0x8), TRUE);
        if (g != NULL) {
            initRotatingParticles(g, pos, dirIn, cfg);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = allocParticleEffect(updateAndDrawRotatingParticles, 0x80, 0, *(s32*)(cfg + 0x8), TRUE, 0xC);
        if (g != NULL) {
            initRotatingParticles(g, pos, dirIn, cfg);
        }
    }
}

BOOL updateAndDrawRotatingParticles(u8* group) {
    GXTexObj texObj;
    MtxBlob mtx;
    static const MtxBlob identity = {{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}}};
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
    u8* node;
    s32 prevBlend;
    s32 prevZ;
    s32 prevTex;
    GXTlutObj tlutObj;

    node = *(u8**)(group + 0xC);
    prevBlend = -1;
    prevZ = -1;
    prevTex = -1;

    mtx = identity;
    GXLoadPosMtxImm(mtx.m, GX_PNMTX0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);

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
                    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
                } else {
                    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
                    tex = base + (*(u16*)(base + idx * 0x20 + 0x20)) * 0x20 + 0x4;
                    if (*(void**)(tex + 0x4) != NULL) {
                        GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), GX_CLAMP, GX_CLAMP, GX_FALSE, GX_TLUT0);
                        GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                        GXLoadTlut(&tlutObj, GX_TLUT0);
                    } else {
                        GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), GX_CLAMP, GX_CLAMP, GX_FALSE);
                    }
                    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), GX_FALSE, GX_FALSE, GX_ANISO_1);
                    GXLoadTexObj(&texObj, GX_TEXMAP1);
                }
            }
            if (node[0x41] != prevBlend) {
                prevBlend = node[0x41];
                if (node[0x41] != 0) {
                    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
                } else {
                    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                }
            }
            if (node[0x42] != prevZ) {
                prevZ = node[0x42];
                if (node[0x42] != 0) {
                    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
                } else {
                    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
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

            PSMTXMultVec(particleView, (Vec*)(node + 0x4), &pos);
            hc = *(f32*)(node + 0x30) / 2.0f;
            angle = 2048.0f * *(f32*)(node + 0x28);
            hs = hc * particleSin((s32)angle);
            hc = hc * particleCos((s32)angle);

            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(pos.x + hs, pos.y + hc, pos.z);
            GXColor1u32(*(u32*)(node + 0x34));
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(pos.x + hc, pos.y - hs, pos.z);
            GXColor1u32(*(u32*)(node + 0x34));
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(pos.x - hs, pos.y - hc, pos.z);
            GXColor1u32(*(u32*)(node + 0x34));
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(pos.x - hc, pos.y + hs, pos.z);
            GXColor1u32(*(u32*)(node + 0x34));
            GXTexCoord2f32(1.0f, 0.0f);

            *(s16*)(node + 0x3A) -= (lbl_80366158[0x28] == 0);
        }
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
        link = (u8**)node;
    } while ((node = *link) != NULL);

    if (removedHead != NULL) {
        freeParticleList(removedHead);
    }

    GXLoadPosMtxImm(particleView, GX_PNMTX0);
    return ((ParticleGroup*)group)->count == 0;
}

static inline void pushRibbon(RibbonParticle* p, Vec* pos) {
    RibbonLink* link;

    p->head = (p->head + 1) % 4;
    if (p->links != 0) {
        link = p->tail;
        p->linkHead = (p->linkHead + 1) % 7;
        while (link->prev != (RibbonLink*)p) {
            memcpy(&link->pts[p->linkHead], &link->prev->pts[p->linkHead], sizeof(Vec));
            link = link->prev;
        }
        memcpy(&link->pts[p->linkHead], &p->pts[p->head], sizeof(Vec));
    }
    memcpy(&p->pts[p->head], pos, sizeof(Vec));
    if (p->filled < p->len) {
        p->filled++;
    }
}

void spawnFirework(Vec* from, Vec* to, u8* desc, FireworkPoint* ids, u32* colors, u8* desc2, s32 flag) {
    ParticleGroup* g;
    FireworkPoint* rec;
    s32* c = (s32*)desc;
    u8* node;
    u8* cur;
    u8* item;
    Mtx rot;
    Vec referenceAxis = {0.0f, 0.0f, -1.0f};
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
    g = allocParticleEffect(updateAndDrawFirework, 0x12, 0, ((FireworkHeader*)ids)->b.count * n, TRUE, 4);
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
            PSVECCrossProduct(&referenceAxis, &side, &axis);
            if (!PSVECMag(&axis) || axis.y > 0.0f) {
                axis.x = 0.0f;
                axis.y = 1.0f;
                axis.z = 0.0f;
            } else {
                axis.x = 0.0f;
                axis.y = -1.0f;
                axis.z = 0.0f;
            }
            C_QUATRotAxisRad(&quat, &axis, (f32)acos(PSVECDotProduct(&referenceAxis, &side)));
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
            if (fireworkLightTask != NULL) {
                item = fireworkLightTask;
            } else {
                item = (u8*)insertSceneTask(updateFireworkLight, 5);
                fireworkLightTask = item;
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
            pushRibbon((RibbonParticle*)node, &fromCopy);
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

void updateFireworkLight(void) {
    u8* item = (u8*)currentDrawingItem;
    u8* out;

    if (--item[0x23] == 0) {
        fireworkLightTask = NULL;
        characterLightingRelated(&inputParams[((u8*)&g_d_GameSettings)[0x54] * 0x2C], lbl_80367318);
        removeCurrentDrawingItem();
    } else {
        item[0x1A] = item[0x1E];
        item[0x1B] = item[0x1F];
        item[0x1C] = item[0x20];
        characterLightingRelated(item + 0x14, lbl_80367318);

        out = lbl_803C5090;
        out[0x1D] = 9;
        *(f32*)out = 1.0f;
        *(u16*)(out + 0x14) = 0x1C0;
        out[0x19] = item[0x22];
        out[0x18] = 1;
        out[0x1A] = item[0x1E];
        out[0x1B] = item[0x1F];
        out[0x1C] = item[0x20];
        out[0x17] = (item[0x21] * item[0x23]) / item[0x24];
    }
}

BOOL updateAndDrawFirework(u8* arg) {
    RibbonEmitter* e = (RibbonEmitter*)arg;
    Mtx identity = { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f } };
    f32 spriteHalfScale;
    s32 n;
    Vec pos;
    RibbonParticle* p;
    Vec eye;
    f64 absX;
    f64 absY;
    s32 alive;
    BOOL offsetX;
    RibbonLink* link;
    f32 halfWidth;
    Vec* pt;
    f32 trailSize;
    f32 halfSize;
    s32 alpha;
    f32 scaledWidth;
    u32* colors;
    s32 i;
    f32 spriteSize;
    f32* width;
    BOOL spawn;
    f32 trailHalfScale;
    s32 k;
    ParticleGroup* swirlGroup;
    union {
        u32 rgba;
        u8 bytes[4];
    } color;

    alive = 0;
    i = 0;
    spawn = FALSE;
    p = (RibbonParticle*)((ParticleGroup*)arg)->nodes;
    if (((RibbonEmitter*)arg)->swirl != NULL) {
        if (e->spawnTimer-- == 0) {
            spawn = TRUE;
            e->spawnTimer = e->spawnInterval;
            e->batch = (e->batch + 1) % e->batchCount;
        }
    }
    GXSetCullMode(GX_CULL_NONE);
    GXLoadPosMtxImm(identity, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
    if (e->file != NULL) {
        loadParticleTexture(e->file, p->texIndex, GX_CLAMP, GX_CLAMP);
    }
    do {
        if (p->life > 0) {
            if (lbl_80366158[0x28] == 0) {
                PSVECScale(&p->vel, p->velocityScale, &pos);
                PSVECAdd(&p->vel, &pos, &p->vel);
                p->vel.y += p->accelY;
            }
            PSMTXMultVec(particleView, &p->vel, &eye);
            eye.x -= particleView[0][3];
            eye.y -= particleView[1][3];
            eye.z -= particleView[2][3];
            absX = fabs(eye.x);
            absY = fabs(eye.y);
            offsetX = absX < absY;
            pt = particlePositions;
            colors = particleColors;
            width = particleWidths;
            trailHalfScale = 0.5f;
            trailSize = p->size / 100.0f;
            halfWidth = trailSize * trailHalfScale;
            scaledWidth = halfWidth * e->widthPercent;
            halfWidth = scaledWidth / 100.0f;
            color.rgba = p->rgba;
            n = p->filled;
            while (n-- != 0) {
                if (n < p->filled && n >= 0) {
                    if (n < 4) {
                        memcpy(&pos, &p->pts[(p->head - n + 4) % 4], sizeof(Vec));
                    } else {
                        k = n - 4;
                        link = p->next;
                        while (k >= 7) {
                            link = link->next;
                            k -= 7;
                        }
                        memcpy(&pos, &link->pts[(p->linkHead - k + 7) % 7], sizeof(Vec));
                    }
                }
                PSMTXMultVec(particleView, &pos, pt);
                pt++;
                color.bytes[3] = p->color[3] * (p->filled - 1 - n) / p->filled;
                *colors++ = color.rgba;
                *width++ = halfWidth * (p->filled - 1 - n) / p->filled;
            }
            PSVECAdd(&pos, &p->vel, &pos);
            PSMTXMultVec(particleView, &pos, &eye);
            pt = particlePositions;
            colors = particleColors;
            width = particleWidths;
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (p->filled + 1) * 2);
            if (offsetX) {
                for (k = 0; k < p->filled; k++) {
                    GXPosition3f32(pt->x - *width, pt->y, pt->z);
                    GXColor1u32(*colors);
                    GXTexCoord2f32(0.0f, 0.5f);
                    GXPosition3f32(pt->x + *width, pt->y, pt->z);
                    GXColor1u32(*colors);
                    GXTexCoord2f32(1.0f, 0.5f);
                    pt++;
                    width++;
                    colors++;
                }
                GXPosition3f32(eye.x - halfWidth, eye.y, eye.z);
                GXColor1u32(p->rgba);
                GXTexCoord2f32(0.0f, 0.5f);
                GXPosition3f32(eye.x + halfWidth, eye.y, eye.z);
                GXColor1u32(p->rgba);
                GXTexCoord2f32(1.0f, 0.5f);
            } else {
                for (k = 0; k < p->filled; k++) {
                    GXPosition3f32(pt->x, pt->y - *width, pt->z);
                    GXColor1u32(*colors);
                    GXTexCoord2f32(0.0f, 0.5f);
                    GXPosition3f32(pt->x, pt->y + *width, pt->z);
                    GXColor1u32(*colors);
                    GXTexCoord2f32(1.0f, 0.5f);
                    pt++;
                    width++;
                    colors++;
                }
                GXPosition3f32(eye.x, eye.y - halfWidth, eye.z);
                GXColor1u32(p->rgba);
                GXTexCoord2f32(0.0f, 0.5f);
                GXPosition3f32(eye.x, eye.y + halfWidth, eye.z);
                GXColor1u32(p->rgba);
                GXTexCoord2f32(1.0f, 0.5f);
            }
            spriteHalfScale = 0.5f;
            spriteSize = p->size / 100.0f;
            halfSize = spriteSize * spriteHalfScale;
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(eye.x - halfSize, eye.y - halfSize, eye.z);
            GXColor1u32(p->rgba);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(eye.x - halfSize, eye.y + halfSize, eye.z);
            GXColor1u32(p->rgba);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(eye.x + halfSize, eye.y + halfSize, eye.z);
            GXColor1u32(p->rgba);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(eye.x + halfSize, eye.y - halfSize, eye.z);
            GXColor1u32(p->rgba);
            GXTexCoord2f32(1.0f, 0.0f);
            if (spawn && e->batch == i % e->batchCount && lbl_80366158[0x28] == 0) {
                PSVECScale(&p->vel, -1.0f, &eye);
                color.bytes[3] = 0;
                color.bytes[0] = e->baseColor + e->colorScale * p->color[0] / 255;
                color.bytes[1] = e->baseColor + e->colorScale * p->color[1] / 255;
                color.bytes[2] = e->baseColor + e->colorScale * p->color[2] / 255;
                e->swirl->color = color.rgba;
                spawnParticleBurst(&pos, &eye, e->swirl, 5);
                swirlGroup = findGroupAfter(NULL, 5);
                if (swirlGroup != NULL) {
                    swirlGroup->_18 = 0;
                }
            }
            if (lbl_80366158[0x28] == 0) {
                for (k = 0; k < e->boxCount; k++) {
                    if (pos.x >= e->bounds[k * 6 + 0] && pos.y >= e->bounds[k * 6 + 1] && pos.z >= e->bounds[k * 6 + 2] &&
                        pos.x <= e->bounds[k * 6 + 3] && pos.y <= e->bounds[k * 6 + 4] && pos.z <= e->bounds[k * 6 + 5]) {
                        break;
                    }
                }
                if (k < e->boxCount) {
                    p->life = 0;
                } else {
                    pushRibbon(p, &pos);
                    alpha = p->color[3] - p->fadeStep;
                    if (alpha < 0) {
                        alpha = 0;
                    }
                    p->color[3] = alpha;
                    p->life--;
                }
            }
            alive++;
        }
        i++;
        p = (RibbonParticle*)p->tail->next;
    } while (p != NULL);
    GXLoadPosMtxImm(particleView, GX_PNMTX0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    return alive == 0;
}

void setParticleGroupAlpha(u8 id, f32 value) {
    void* group = NULL;

    while ((group = findGroupAfter(group, id)) != NULL) {
        ((ParticleGroup*)group)->_1C = value;
    }
}

void spawnChargeParticles(f32 scale, s32 arg0, s32 arg1, u8* arg2, u8 id) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    found = findGroupAfter(NULL, id);
    if (found != NULL) {
        g = allocParticleNodes(&tmp, *(s32*)(arg2 + 0x8), TRUE);
        if (g != NULL) {
            initChargeParticles((u8*)g, (Vec*)arg0, arg1, arg2, scale);
            tail = found->nodes;
            while (tail != NULL && tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = allocParticleEffect(updateAndDrawChargeParticles, 0x80, 1, *(s32*)(arg2 + 0x8), TRUE, id);
        if (g != NULL) {
            initChargeParticles((u8*)g, (Vec*)arg0, arg1, arg2, scale);
        }
    }
}

#pragma dont_inline on
void initChargeParticles(u8* group, Vec* pos, s32 value, u8* cfg, f32 scale) {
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
    pitch = -180.0f;
    xLo = (f32)c[8] / 100000.0f;
    xRange = (f32)c[9] / 100000.0f - xLo;
    yLo = (f32)c[10] / 100000.0f;
    yRange = (f32)c[11] / 100000.0f - yLo;
    zVal = (f32)c[3] / 100000.0f;
    yaw = pitch;
    do {
        randomDirectionInRange(NULL, (Vec*)(node + 0x4), yaw, yaw + step, pitch, pitch + step);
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

BOOL updateAndDrawChargeParticles(u8* group) {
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
                PSMTXMultVec(particleView, (Vec*)(node + 0x4), &eye);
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
        GXLoadPosMtxImm(particleView, 0);
    }
    return dead == (*(u16*)(group + 0x14) & 0xFFF) || *(f32*)(group + 0x1C) == 0.0f;
}

void spawnSparkParticles(ParticleSpawnParams* src) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    if (src != NULL) {
        found = findGroupAfter(NULL, 0xF);
        if (found != NULL) {
            g = allocParticleNodes(&tmp, src->count, TRUE);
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
            g = allocParticleEffect(updateAndDrawSparkParticles, 0x80, 0, src->count, TRUE, 0xF);
            if (g != NULL) {
                initSparkNodes(g, src);
            }
        }
    }
}

static inline ParticleNode* sortParticleNodes(ParticleNode* node, s32* remaining) {
    ParticleSortEntry* buf;
    Vec tmp;
    ParticleSortEntry* pos;
    ParticleSortEntry* cursor;
    s32 i;

    i = 0;
    if (*remaining != 0) {
        buf = _OSAllocFromHeap(0x20, *remaining * 2 * sizeof(ParticleSortEntry));
        cursor = buf;

        while (node != NULL) {
            if (i >= *remaining) {
                OSReport("zsort particle err.\n");
                break;
            }
            cursor->node = (u8*)node;
            PSMTXMultVec(particleView, &node->pos, &tmp);
            cursor->z = tmp.z;
            cursor++;
            i++;
            node = node->next;
        }
        mergeSort(buf, buf + *remaining, *remaining, sizeof(ParticleSortEntry), compareParticleZ);
        node = (ParticleNode*)buf->node;

        pos = buf;
        while (--(*remaining) != 0) {
            ((ParticleNode*)pos->node)->next = (ParticleNode*)pos[1].node;
            pos++;
        }
        ((ParticleNode*)pos->node)->next = NULL;
        freeMemoryBlock(buf);
    }

    return node;
}

BOOL updateAndDrawSparkParticles(u8* group) {
    ParticleGroup* e = (ParticleGroup*)group;
    ParticleNode* node;
    ParticleNode** link;
    s32 count;
    ParticleNode* removedHead;
    ParticleNode* removedTail;
    s32 alive;
    s32 c;

    count = e->count;
    alive = 0;
    node = sortParticleNodes(e->nodes, &count);
    e->nodes = node;
    link = &e->nodes;
    removedHead = removedTail = NULL;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);

    do {
        if (node->life != 0) {
            setParticleQuadSize(node->sizeX, node->sizeY);
            drawParticleQuad(node, e->texture);

            node->sizeX = node->sizeX + node->sizeStep;
            node->sizeY = node->sizeX;
            c = node->alpha;
            c += node->alphaStep;
            if (c > 0xFF) {
                c = 0xFF;
            } else if (c < 0) {
                c = 0;
            }
            node->alpha = c;
            node->pos.x = node->pos.x + node->vel.x;
            node->pos.y = node->pos.y - node->vel.y;
            node->pos.z = node->pos.z + node->vel.z;
            node->vel.x = node->vel.x + node->acc.x;
            node->vel.y = node->vel.y + node->acc.y;
            node->vel.z = node->vel.z + node->acc.z;
            node->life -= 1;
            if (node->life == 0) {
                *link = node->next;
                if (removedTail != NULL) {
                    removedTail->next = node;
                } else {
                    removedHead = node;
                }
                removedTail = node;
                node->next = NULL;
                e->count -= 1;
            } else {
                link = &node->next;
                alive++;
            }
        }
    } while ((node = *link) != NULL);

    if (removedHead != NULL) {
        node = removedHead;
        do {
            node->kind = 0;
            node->delay = 0;
            node = node->next;
        } while (node != NULL);
        freeParticleList(removedHead);
    }
    return alive == 0;
}
