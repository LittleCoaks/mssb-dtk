#include "main/graphics/sprt.h"
#include "Dolphin/gd/GDTexture.h"
#include "Dolphin/mtx.h"
#include "Dolphin/os.h"

typedef struct SpriteBufEntry SpriteBufEntry;

struct SpriteBufEntry {
    /*0x00*/ s32 mode;
    /*0x04*/ void (*fn)(SpriteBufEntry* entry);
    /*0x08*/ GDCurrentDL* rec;
};

typedef struct SpriteVertex {
    /*0x00*/ Vec pos;
    /*0x0C*/ u32 color;
    /*0x10*/ s16 st[2];
} SpriteVertex; // size: 0x14

typedef struct SpriteProjection {
    /*0x00*/ f32 type;
    /*0x04*/ f32 p[6];
} SpriteProjection; // size: 0x1C

typedef struct SpriteTexObj {
    /*0x00*/ u32 image;
    /*0x04*/ u32 tlut;
    /*0x08*/ u16 height;
    /*0x0A*/ u16 width;
    /*0x0C*/ u8 wrapS;
    /*0x0D*/ u8 wrapT;
    /*0x0E*/ u8 minFilter;
    /*0x0F*/ u8 magFilter;
    /*0x10*/ f32 lodBias;
    /*0x14*/ u8 _14;
    /*0x15*/ u8 minLod;
    /*0x16*/ u8 maxLod;
    /*0x17*/ u8 format;
    /*0x18*/ u16 tlutCount;
    /*0x1A*/ u8 tlutFormat;
} SpriteTexObj;

typedef struct SpriteRenderState {
    /*0x00*/ Mtx mtx;
    /*0x30*/ SpriteProjection projection;
    /*0x4C*/ SpriteTexObj* tex[7];
    /*0x68*/ u16 lastUse[8];
    /*0x78*/ u32 zModeReg; // last GX z-mode BP register value written (register id 0x40 in the top byte)
    /*0x7C*/ u32 savedZModeReg;
    /*0x80*/ s32 lastPrimitive;
    /*0x84*/ u16 serial;
    /*0x86*/ u16 width;
    /*0x88*/ u16 height;
    /*0x8A*/ u8 renderingMode;
    /*0x8B*/ u8 textured;
    /*0x8C*/ u8 disableAlphaTest;
    /*0x8D*/ u8 alphaMode;
} SpriteRenderState;

extern void fn_800B2240(SpriteBufEntry* entry);
extern s32 fn_800B1EBC(SpriteTexObj* tex, s32 id, u32 width, u32 height);

/* Draw handles, projections, an unreferenced block, the current and previous
 * render-state sets and the display lists. */
static u32 lbl_802FE8B8[24];
static SpriteProjection lbl_802FE918[24];
static u8 lbl_802FEBB8[0x40];
static SpriteRenderState lbl_802FEBF8[24];
static SpriteRenderState lbl_802FF978[24];
static GDCurrentDL lbl_803006F8[2][24];
extern SpriteVertex lbl_803C8A24[];

extern void addDrawCallback(s32 phase, SpriteBufEntry* node);

/* ---- sdata / sbss / data / rodata owned by this unit ---- */

u8 lbl_803CBB18[8] = {0x61, 0x28, 0x3B, 0xF0, 0x40, 0x00, 0x00, 0x00};
u8 lbl_803CBB20[8] = {0x61, 0x28, 0x3B, 0xF0, 0x41, 0x00, 0x00, 0x00};
s32 lbl_803CBB28 = 0x280;
s32 lbl_803CBB2C = 0x1E0;
s32 lbl_803CBB30 = 1;
SpriteRenderState* currentSpriteRenderState = (SpriteRenderState*)lbl_802FEBF8;
SpriteRenderState* lbl_803CBB38 = (SpriteRenderState*)lbl_802FF978;
s32 lbl_803CBB3C = 0x400;
SpriteProjection* lbl_803CBB40[2] = {(SpriteProjection*)lbl_802FE918, NULL};

GDCurrentDL* lbl_803CC1E4;
s32 lbl_803CC1E0;
u32* lbl_803CC1D8[2];
s32 lbl_803CC1D4;
s32 lbl_803CC1D0;
s32 lbl_803CC1CC;
s32 lbl_803CC1C8;
s32 lbl_803CC1C4;
GDCurrentDL* lbl_803CC1C0;

SpriteBufEntry lbl_80111340[2][24] = {
    {{0, fn_800B2240, 0}},
    {{0, fn_800B2240, 0}},
};
u32 lbl_80111580[8] = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF};
s16 lbl_801115A0[4][2] = { { 0, 0 }, { 0, 1 }, { 1, 1 }, { 1, 0 } };
Mtx44 lbl_801115B0 = {
    { 0.003125f, 0.0f, 0.0f, -1.0f },
    { 0.0f, -0.004464286f, 0.0f, 1.0f },
    { 0.0f, 0.0f, -0.000000059604645f, -1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
};
SpriteVertex lbl_801115F0[4] = {
    { { 0.0f, 0.0f, -16777215.0f }, 0, { 0, 0 } },
    { { 0.0f, 448.0f, -16777215.0f }, 0, { 0, 1 } },
    { { 640.0f, 448.0f, -16777215.0f }, 0, { 1, 1 } },
    { { 640.0f, 0.0f, -16777215.0f }, 0, { 1, 0 } },
};

/* ---- helpers ---- */

static inline void setSpriteProjection(SpriteProjection* proj, Mtx44 m, s32 type) {
    s32 col = (type == GX_ORTHOGRAPHIC) + 2;

    proj->type = type;
    proj->p[0] = m[0][0];
    proj->p[1] = m[0][col];
    proj->p[2] = m[1][1];
    proj->p[3] = m[1][col];
    proj->p[4] = m[2][2];
    proj->p[5] = m[2][3];
}

static inline BOOL setSpriteZMode(GXBool compareEnable, GXCompare func, GXBool updateEnable) {
    u32 reg = compareEnable | (func << 1) | (updateEnable << 4) | (0x40 << 24);

    if (currentSpriteRenderState->zModeReg == reg) {
        return FALSE;
    }
    currentSpriteRenderState->zModeReg = reg;
    return TRUE;
}

static inline void spriteReserve(s32 size) {
    size -= lbl_803CC1C0->end - lbl_803CC1C0->pDisplayListData;
    if (size > 0) {
        if (AllocateSprite(lbl_803CC1D4, size) > 0) {
            OSPanic("sprt.c", 415, "SPRITE BUFFER OVERFLOW\n");
        }
    }
}

/* DrawSprite tests the first vertex colour and the quad's corner positions, then carries on the same way whatever
 * the result. Each check returns the dirty flag it was given on both paths. */
static inline s32 spriteCheckColor(s32 dirty, SpriteVertex* v) {
    if (v[0].color == 0) {
        return dirty;
    }
    return dirty;
}

static inline s32 spriteCheckCorners(s32 dirty, SpriteVertex* v) {
    if ((v[0].pos.x == 0.0f && v[0].pos.y == 0.0f) || (v[1].pos.x == 0.0f && v[1].pos.y == 0.0f) ||
        (v[2].pos.x == 0.0f && v[2].pos.y == 0.0f) || v[3].pos.x == 0.0f) {
        return dirty;
    }
    return dirty;
}

/* ---- functions ---- */

// MWCC places this file's .bss statics in the order functions first use them.
// These unreferenced leaves use them in the target's order before any other
// function; mwld dead-strips them.
static u32* spriteHandles(void) {
    return lbl_802FE8B8;
}

static SpriteProjection* spriteProjections(void) {
    return lbl_802FE918;
}

static u8* spriteUnused(void) {
    return lbl_802FEBB8;
}

static SpriteRenderState* spriteStates(void) {
    return lbl_802FEBF8;
}

static SpriteRenderState* spritePrevStates(void) {
    return lbl_802FF978;
}

static GDCurrentDL (*spriteLists(void))[24] {
    return lbl_803006F8;
}

void fn_800B0D28(u32* sizes) {
    lbl_803CC1D8[0] = sizes;
    lbl_803CC1D8[1] = sizes;
}

void fn_800B0D38(s32 index, s32 mode) {
    if (index >= 0 && index < lbl_803CBB30) {
        lbl_80111340[1][index].mode = mode;
        lbl_80111340[0][index].mode = mode;
    }
}

s32 AllocateSprite(s32 indexArg, s32 size) {
    s32 amount;
    s32 i;
    u8* src;
    u8* dst;
    s32 lo;
    s32 hi;
    s32 moved;
    s32 last;
    u8* flushStart;
    s32 index = indexArg;
    s32 avail;
    u8* flushEnd;
    s32 need;

    if (size <= 0) {
        return 0;
    }
    if (size < lbl_803CBB3C) {
        size = lbl_803CBB3C * ((lbl_803CBB3C - 1 + size) / lbl_803CBB3C);
    } else {
        size = (size + 31) / 32 * 32;
    }
    need = size;
    last = lbl_803CBB30 - 1;
    lo = index;
    hi = index;
    flushEnd = lbl_803CC1E4[0].begin;
    flushStart = lbl_803CC1E4[last].end;
    do {
        lo -= lo > 0;
        avail = lbl_803CC1E4[lo].length - ((lbl_803CC1E4[lo].pDisplayListData - lbl_803CC1E4[lo].begin + 31) & ~31);
        amount = (lo != index) * (need <= avail ? need : avail);
        if (amount != 0) {
            lbl_803CC1E4[lo].length -= amount;
            lbl_803CC1E4[lo].end -= amount;
            src = lbl_803CC1E4[lo + 1].begin;
            moved = 0;
            i = lo;
            do {
                i++;
                moved += lbl_803CC1E4[i].length;
                lbl_803CC1E4[i].begin -= amount;
                lbl_803CC1E4[i].end -= amount;
                lbl_803CC1E4[i].pDisplayListData -= amount;
            } while (i < index);
            if (moved != 0) {
                dst = src - amount;
                memmove(dst, src, moved);
                if (flushStart > dst) {
                    flushStart = dst;
                }
                if (flushEnd < src) {
                    flushEnd = src;
                }
            }
            need -= amount;
            lbl_803CC1E4[index].length += amount;
            lbl_803CC1E4[index].end += amount;
        }
        hi += hi < last;
        avail = lbl_803CC1E4[hi].length - ((lbl_803CC1E4[hi].pDisplayListData - lbl_803CC1E4[hi].begin + 31) & ~31);
        amount = (hi != index) * (need <= avail ? need : avail);
        if (amount != 0) {
            lbl_803CC1E4[hi].length -= amount;
            lbl_803CC1E4[hi].end -= amount;
            src = lbl_803CC1E4[index + 1].begin;
            moved = 0;
            for (i = index + 1; i <= hi; i++) {
                moved += lbl_803CC1E4[i].length;
                lbl_803CC1E4[i].begin += amount;
                lbl_803CC1E4[i].end += amount;
                lbl_803CC1E4[i].pDisplayListData += amount;
            }
            if (moved != 0) {
                dst = src + amount;
                memmove(dst, src, moved);
                if (flushEnd < dst) {
                    flushEnd = dst;
                }
                if (flushStart > src) {
                    flushStart = src;
                }
            }
            need -= amount;
            lbl_803CC1E4[index].length += amount;
            lbl_803CC1E4[index].end += amount;
        }
    } while (need > 0 && (lo != 0 || last - hi != 0));
    if (flushStart < flushEnd) {
        DCStoreRange(flushStart, flushEnd - flushStart);
    }
    if (need > 0) {
        return need;
    }
    return 0;
}

void fn_800B117C(u8 value) {
    currentSpriteRenderState->disableAlphaTest = value;
}

void fn_800B1188(void) {
    SpriteProjection savedProjection;
    u8 savedMode;
    u32 savedZMode;
    s16 one;

    memcpy(&savedProjection, &lbl_803CBB38->projection, sizeof(SpriteProjection));
    savedZMode = lbl_803CBB38->zModeReg;
    savedMode = lbl_803CBB38->disableAlphaTest;
    one = 1 << lbl_803CC1C8;
    lbl_801115F0[3].st[0] = one;
    lbl_801115F0[2].st[0] = one;
    lbl_801115F0[2].st[1] = one;
    lbl_801115F0[1].st[1] = one;
    setSpriteProjection(&currentSpriteRenderState->projection, lbl_801115B0, GX_ORTHOGRAPHIC);
    fn_800B117C(1);
    setSpriteZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    DrawSprite(GX_QUADS, lbl_801115F0, 4, NULL, 0, 0);
    memcpy(&currentSpriteRenderState->projection, &savedProjection, sizeof(SpriteProjection));
    currentSpriteRenderState->disableAlphaTest = savedMode;
    currentSpriteRenderState->zModeReg = savedZMode;
}

void DrawNullSprite(void* vtx, s32 count) {
    DrawSprite(GX_TRIANGLESTRIP, vtx, count, NULL, 0, 0);
}

void drawSpriteFan(void* vtx, s32 count) {
    DrawSprite(GX_TRIANGLEFAN, vtx, count, NULL, 0, 0);
}

void renderSprite(void* vtx, void* tex, u32 sMax, u32 tMax) {
    DrawSprite(GX_QUADS, vtx, 4, tex, sMax, tMax);
}

void DrawSprite_TexObj(void* vtx, void* texObj) {
    DrawSprite(GX_QUADS, vtx, 4, texObj, ((SpriteTexObj*)texObj)->width, ((SpriteTexObj*)texObj)->height);
}

void drawSpriteQuad(void* vtx) {
    DrawSprite(GX_QUADS, vtx, 4, NULL, 0, 0);
}

void fn_800B13C0(Vec* pos, u32* colors, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        memcpy(&lbl_803C8A24[i].pos, &pos[i], sizeof(Vec));
        lbl_803C8A24[i].color = colors[i];
        memcpy(lbl_803C8A24[i].st, lbl_801115A0[0], sizeof(lbl_801115A0[0]));
    }
    DrawSprite(GX_TRIANGLEFAN, lbl_803C8A24, count, NULL, 0, 0);
}

void fn_800B1468(Vec* pos, u32 color, SpriteTexObj* tex) {
    SpriteVertex verts[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        memcpy(&verts[i].pos, &pos[i], sizeof(Vec));
        verts[i].color = color;
        memcpy(verts[i].st, lbl_801115A0[i], sizeof(lbl_801115A0[i]));
    }
    DrawSprite(GX_QUADS, verts, 4, tex, tex->width, tex->height);
}

static inline s32 updateSpriteProjection(void) {
    if (memcmp(&lbl_803CBB38->projection, &currentSpriteRenderState->projection, sizeof(SpriteProjection)) != 0) {
        memcpy(&lbl_803CBB38->projection, &currentSpriteRenderState->projection, sizeof(SpriteProjection));
        spriteReserve(0x21);
        lbl_803CC1C0->pDisplayListData[0] = 0x10;
        *(u16*)(lbl_803CC1C0->pDisplayListData + 1) = 6;
        *(u16*)(lbl_803CC1C0->pDisplayListData + 3) = 0x1020;
        lbl_803CC1C0->pDisplayListData += 5;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&currentSpriteRenderState->projection.p[0];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&currentSpriteRenderState->projection.p[1];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&currentSpriteRenderState->projection.p[2];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&currentSpriteRenderState->projection.p[3];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&currentSpriteRenderState->projection.p[4];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&currentSpriteRenderState->projection.p[5];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = currentSpriteRenderState->projection.type;
        lbl_803CC1C0->pDisplayListData += 4;
        return 1;
    }
    return 0;
}

static inline s32 updateSpriteView(void) {
    if (memcmp(lbl_803CBB38->mtx, currentSpriteRenderState->mtx, sizeof(Mtx)) != 0) {
        PSMTXCopy(currentSpriteRenderState->mtx, lbl_803CBB38->mtx);
        spriteReserve(0x35);
        lbl_803CC1C0->pDisplayListData[0] = 0x10;
        *(u16*)(lbl_803CC1C0->pDisplayListData + 1) = 11;
        *(u16*)(lbl_803CC1C0->pDisplayListData + 3) = 0;
        lbl_803CC1C0->pDisplayListData += 5;
        memcpy(lbl_803CC1C0->pDisplayListData, currentSpriteRenderState->mtx, sizeof(Mtx));
        lbl_803CC1C0->pDisplayListData += sizeof(Mtx);
        return 1;
    }
    return 0;
}

static inline s32 updateSpriteBlend(void) {
    if (lbl_803CBB38->renderingMode != currentSpriteRenderState->renderingMode) {
        lbl_803CBB38->renderingMode = currentSpriteRenderState->renderingMode;
        spriteReserve(10);
        __GDCurrentDL = lbl_803CC1C0;
        switch (currentSpriteRenderState->renderingMode) {
        case 0:
            GDSetBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO, GX_LO_CLEAR);
            break;
        case 1:
            GDSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            break;
        case 2:
            GDSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
            break;
        case 3:
            GDSetBlendMode(GX_BM_SUBTRACT, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            break;
        }
        return 1;
    }
    return 0;
}

static inline s32 updateSpriteAlphaCompare(void) {
    s32 mode = 0;

    if (currentSpriteRenderState->disableAlphaTest != 0) {
        mode = 2;
    }
    if (lbl_803CBB38->alphaMode == mode) {
        return 0;
    }
    lbl_803CBB38->alphaMode = mode;
    if (mode != 0) {
        if (lbl_803CBB38->zModeReg != 0x40000013) {
            lbl_803CBB38->zModeReg = 0x40000013;
            spriteReserve(5);
            lbl_803CC1C0->pDisplayListData[0] = 0x61;
            *(u32*)(lbl_803CC1C0->pDisplayListData + 1) = 0x40000013;
            lbl_803CC1C0->pDisplayListData += 5;
        }
        spriteReserve(5);
        __GDCurrentDL = lbl_803CC1C0;
        GDSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        __GDCurrentDL = NULL;
    } else {
        if (lbl_803CBB38->zModeReg != currentSpriteRenderState->zModeReg) {
            lbl_803CBB38->zModeReg = currentSpriteRenderState->zModeReg;
            spriteReserve(5);
            lbl_803CC1C0->pDisplayListData[0] = 0x61;
            *(u32*)(lbl_803CC1C0->pDisplayListData + 1) = currentSpriteRenderState->zModeReg;
            lbl_803CC1C0->pDisplayListData += 5;
        }
        spriteReserve(5);
        __GDCurrentDL = lbl_803CC1C0;
        GDSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
        __GDCurrentDL = NULL;
    }
    return 1;
}

static inline s32 updateSpriteZMode(void) {
    if (lbl_803CBB38->zModeReg != currentSpriteRenderState->zModeReg) {
        lbl_803CBB38->zModeReg = currentSpriteRenderState->zModeReg;
        spriteReserve(5);
        lbl_803CC1C0->pDisplayListData[0] = 0x61;
        *(u32*)(lbl_803CC1C0->pDisplayListData + 1) = lbl_803CBB38->zModeReg;
        lbl_803CC1C0->pDisplayListData += 5;
        return 1;
    }
    return 0;
}

void DrawSprite(u32 prim, void* verts, s32 count, void* tex, u32 width, u32 height) {
    s32 dirty;
    s32 changed;
    u8* cmd;
    u8* hdr;
    u16 n;
    s32 size;

    dirty = FALSE;
    if (tex != NULL) {
        __GDCurrentDL = lbl_803CC1C0;
        dirty = fn_800B1EBC(tex, 0, width, height);
        __GDCurrentDL = NULL;
    }
    dirty |= updateSpriteProjection();
    dirty |= updateSpriteView();
    dirty |= updateSpriteBlend();
    changed = updateSpriteAlphaCompare();
    if (changed == 0) {
        changed = updateSpriteZMode();
    }
    dirty = spriteCheckColor(dirty | changed, verts);
    dirty = spriteCheckCorners(dirty, verts);
    if ((currentSpriteRenderState->textured == 1) == !tex) {
        cmd = lbl_803CBB20;
        if (tex == NULL) {
            cmd = lbl_803CBB18;
        }
        spriteReserve(5);
        memcpy(lbl_803CC1C0->pDisplayListData, cmd, 5);
        dirty = TRUE;
        lbl_803CC1C0->pDisplayListData += 5;
        currentSpriteRenderState->textured = tex != NULL;
    }
    if (currentSpriteRenderState->lastPrimitive >= 0 && dirty == 0) {
        hdr = lbl_803CC1C0->begin + currentSpriteRenderState->lastPrimitive;
        n = *(u16*)(hdr + 1);
        size = n * sizeof(SpriteVertex) + 3;
        if (hdr[0] == GX_QUADS && (s32)prim == GX_QUADS && lbl_803CC1C0->pDisplayListData == hdr + size &&
            n < 0xFFFF - count) {
            size = count * sizeof(SpriteVertex);
            spriteReserve(size);
            hdr = lbl_803CC1C0->begin + currentSpriteRenderState->lastPrimitive;
            memcpy(lbl_803CC1C0->pDisplayListData, verts, size);
            lbl_803CC1C0->pDisplayListData += size;
            *(u16*)(hdr + 1) += count;
            return;
        }
    }
    size = count * sizeof(SpriteVertex);
    currentSpriteRenderState->lastPrimitive = lbl_803CC1C0->pDisplayListData - lbl_803CC1C0->begin;
    spriteReserve(size + 3);
    lbl_803CC1C0->pDisplayListData[0] = prim;
    *(u16*)(lbl_803CC1C0->pDisplayListData + 1) = count;
    lbl_803CC1C0->pDisplayListData += 3;
    memcpy(lbl_803CC1C0->pDisplayListData, verts, size);
    lbl_803CC1C0->pDisplayListData += size;
}

s32 fn_800B1EBC(SpriteTexObj* tex, s32 idArg, u32 width, u32 height) {
    u16 v;
    u32 map;
    u32 tmem;
    s32 dirty;
    u32 blocks;
    s32 wrapS;
    s32 wrapT;
    u16 bits;
    u32 id;

    id = idArg;
    map = id + 1;
    currentSpriteRenderState->lastUse[id] = currentSpriteRenderState->serial;
    dirty = FALSE;
    currentSpriteRenderState->serial++;
    if (currentSpriteRenderState->tex[id] != tex) {
        currentSpriteRenderState->tex[id] = tex;
        spriteReserve(((tex->tlut != 0) * 7 + 4) * 5);
        if (tex->tlut != 0) {
            blocks = 1;
            while (blocks * 16 < tex->tlutCount) {
                blocks *= 2;
            }
            tmem = (id << 13) + 0xC0000;
            GDLoadTlut(tex->tlut, tmem, blocks);
            GDSetTexTlut(map, tmem, tex->tlutFormat);
        }
        wrapS = tex->wrapS;
        if (wrapS != GX_CLAMP) {
            v = tex->width;
            bits = 0;
            while (v != 0) {
                bits += v & 1;
                v >>= 1;
            }
            if (bits > 1) {
                wrapS = GX_CLAMP;
            }
        }
        wrapT = tex->wrapT;
        if (wrapT != GX_CLAMP) {
            v = tex->height;
            bits = 0;
            while (v != 0) {
                bits += v & 1;
                v >>= 1;
            }
            if (bits > 1) {
                wrapT = GX_CLAMP;
            }
        }
        GDSetTexLookupMode(map, wrapS, wrapT, tex->minFilter, tex->magFilter, tex->minLod, tex->maxLod, tex->lodBias, 0, 0, 0);
        GDSetTexImgAttr(map, tex->width, tex->height, tex->format);
        GDSetTexImgPtr(map, tex->image);
        dirty = TRUE;
    }
    if (currentSpriteRenderState->width != width || currentSpriteRenderState->height != height) {
        currentSpriteRenderState->width = width;
        currentSpriteRenderState->height = height;
        spriteReserve(15);
        GDSetTexCoordScale2(id, width, 0, 0, height, 0, 0);
        dirty = TRUE;
    }
    return dirty;
}

void setTextRenderingMode(s32 mode) {
    currentSpriteRenderState->renderingMode = mode;
}

BOOL fn_800B216C(GXBool compareEnable, GXCompare func, GXBool updateEnable) {
    return setSpriteZMode(compareEnable, func, updateEnable);
}

void fn_800B21A8(int mode) {
    if (mode == 2) {
        u32 prev = currentSpriteRenderState->zModeReg;

        if (fn_800B216C(GX_TRUE, GX_LESS, GX_TRUE)) {
            currentSpriteRenderState->savedZModeReg = prev;
        }
    } else if (mode != 0) {
        fn_800B216C(GX_TRUE, GX_LEQUAL, GX_TRUE);
    } else {
        fn_800B216C(GX_TRUE, GX_ALWAYS, GX_TRUE);
    }
}

void fn_800B2240(SpriteBufEntry* layer) {
    GDCurrentDL* dl = layer->rec;
    GXColor fogColor;
    GXTexObj texObj;
    Mtx identity;

    GXSetScissor(lbl_803CC1CC, lbl_803CC1D0, lbl_803CBB28, lbl_803CBB2C);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetZCompLoc(GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetCullMode(GX_CULL_NONE);
    /* GXSetFog sends only the high 24 bits to the BP fog color register. */
    fogColor.r = fogColor.g = fogColor.b = 0;
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, fogColor);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, lbl_803CC1C8);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXInitTexObj(&texObj, lbl_80111580, 4, 4, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetProjectionv((f32*)lbl_803CBB40[0]);
    PSMTXIdentity(identity);
    GXLoadPosMtxImm(identity, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXCallDisplayList(dl->begin, dl->pDisplayListData - dl->begin);
}

void selectSpriteRenderState(s32 idx) {
    SpriteRenderState* state = (SpriteRenderState*)lbl_802FEBF8 + idx;

    lbl_803CC1D4 = idx;
    currentSpriteRenderState = state;
    lbl_803CBB38 = state + 24;
    lbl_803CBB40[0] = (SpriteProjection*)lbl_802FE918 + idx;
    lbl_803CC1C0 = lbl_803CC1E4 + idx;
}

void fn_800B251C(void) {
    u32* handle;
    s32 i;
    u32 len;
    SpriteBufEntry* layer;

    if (lbl_803CC1C0 != NULL) {
        handle = lbl_802FE8B8;
        lbl_803CC1C0 = lbl_803CC1E4;
        for (i = 0; i < lbl_803CBB30; i++) {
            len = lbl_803CC1C0->pDisplayListData - lbl_803CC1C0->begin;
            if (len != 0) {
                while (len & 31) {
                    len++;
                    *lbl_803CC1C0->pDisplayListData = 0;
                    lbl_803CC1C0->pDisplayListData++;
                }
                DCStoreRangeNoSync(lbl_803CC1C0->begin, len);
                layer = &lbl_80111340[lbl_803CC1C4][i];
                layer->rec = lbl_803CC1C0;
                layer->fn = fn_800B2240;
                addDrawCallback(*handle, layer);
            }
            handle++;
            lbl_803CC1C0++;
        }
        lbl_803CC1D4 = lbl_803CBB30;
        lbl_803CC1C4 ^= 1;
        lbl_803CC1E4 = lbl_803006F8[lbl_803CC1C4];
        currentSpriteRenderState = &lbl_802FEBF8[lbl_803CBB30];
        lbl_803CBB38 = currentSpriteRenderState + 24;
        lbl_803CBB40[0] = &lbl_802FE918[lbl_803CBB30];
        lbl_803CC1C0 = &lbl_803CC1E4[lbl_803CBB30];
        lbl_803CC1C0->end = lbl_803CC1E4[0].begin + lbl_803CC1E0;
        while (lbl_803CC1D4 != 0) {
            lbl_803CC1D4--;
            lbl_803CC1C0--;
            currentSpriteRenderState--;
            lbl_803CBB38--;
            lbl_803CBB40[0]--;
            memset(currentSpriteRenderState, 0, sizeof(SpriteRenderState));
            PSMTXIdentity(currentSpriteRenderState->mtx);
            memcpy(&currentSpriteRenderState->projection, lbl_803CBB40[0], sizeof(SpriteProjection));
            currentSpriteRenderState->renderingMode = 1;
            currentSpriteRenderState->lastPrimitive = -1;
            memcpy(lbl_803CBB38, currentSpriteRenderState, sizeof(SpriteRenderState));
            if (lbl_803CC1D8[lbl_803CC1C4] != NULL) {
                lbl_803CC1C0->length = lbl_803CC1D8[lbl_803CC1C4][lbl_803CC1D4];
                lbl_803CC1C0->begin = lbl_803CC1C0->end - lbl_803CC1C0->length;
                if (lbl_803CC1D4 != 0) {
                    lbl_803CC1C0[-1].end = lbl_803CC1C0->begin;
                }
            }
            lbl_803CC1C0->pDisplayListData = lbl_803CC1C0->begin;
        }
        lbl_803CC1D8[lbl_803CC1C4] = NULL;
    }
}

void fn_800B27A4(s32 shift) {
    s16 one;

    if (shift >= 0 && shift <= 14) {
        one = 1 << shift;
        lbl_803CC1C8 = shift;
        lbl_801115A0[3][0] = one;
        lbl_801115A0[2][1] = one;
        lbl_801115A0[2][0] = one;
        lbl_801115A0[1][1] = one;
    }
}

void fn_800B27DC(Mtx44 m, GXProjectionType type) {
    setSpriteProjection(&currentSpriteRenderState->projection, m, type);
}

void fn_800B2854(u8* buf, s32 size, Mtx44 proj, s32 projType, s32 count, u32* handles, u32* sizes) {
    s32 half;
    SpriteProjection* dst;
    u8* front;
    u8* back;
    GDCurrentDL* dl;
    s32 i;
    s32 n;

    lbl_803CBB30 = count;
    lbl_803CC1E0 = size / 2;
    memcpy(lbl_802FE8B8, handles, count * sizeof(u32));
    half = size;
    half /= 2;
    front = buf;
    back = front + half;
    dl = lbl_803006F8[0];
    half /= count;
    for (i = 0; i < count; i++) {
        if (sizes != NULL) {
            n = sizes[i];
        } else {
            n = half;
        }
        GDInitGDLObj(dl, front, n);
        GDInitGDLObj(dl + 24, back, n);
        dst = &lbl_803CBB40[0][i];
        setSpriteProjection(dst, proj, projType);
        front += n;
        back += n;
        dl++;
    }
    lbl_803CC1D4 = lbl_803CBB30;
    currentSpriteRenderState = &lbl_802FEBF8[lbl_803CBB30];
    lbl_803CBB38 = currentSpriteRenderState + 24;
    lbl_803CC1E4 = lbl_803006F8[lbl_803CC1C4];
    lbl_803CC1C0 = &lbl_803CC1E4[lbl_803CBB30];
    lbl_803CBB40[0] = &lbl_802FE918[lbl_803CBB30];
    lbl_803CC1C0->end = lbl_803CC1E4[0].begin + lbl_803CC1E0;
    while (lbl_803CC1D4 != 0) {
        lbl_803CC1D4--;
        lbl_803CC1C0--;
        currentSpriteRenderState--;
        lbl_803CBB38--;
        lbl_803CBB40[0]--;
        memset(currentSpriteRenderState, 0, sizeof(SpriteRenderState));
        PSMTXIdentity(currentSpriteRenderState->mtx);
        memcpy(&currentSpriteRenderState->projection, lbl_803CBB40[0], sizeof(SpriteProjection));
        currentSpriteRenderState->renderingMode = 1;
        currentSpriteRenderState->lastPrimitive = -1;
        memcpy(lbl_803CBB38, currentSpriteRenderState, sizeof(SpriteRenderState));
    }
    lbl_803CC1D8[1] = NULL;
    lbl_803CC1D8[0] = NULL;
}
