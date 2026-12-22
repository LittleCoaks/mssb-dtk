#include <string.h>
#include "main/ui/ui_draw.h"
#include "Dolphin/stl.h"
#include "main/graphics/sprt.h"
#include "main/ui/ui_keyframe.h"
#include "main/ui/File_0x800363d8.h"
#include <math.h>

/* The UI sprite buffer the handlers fill: drawUIKeyframeElement reads it as a
 * HUDSprite, SetSpriteRect as a SpriteRectBuf, the others as raw bytes. */
u8 uiSpriteBuffer[0x90];

u8 lbl_803CBBE4;
f32 uiPlaneDistance;
f32 uiDesignDistance;
u32 uiSpriteTexture;

void drawSpriteQuad(void* sprite);

typedef struct UIKeyEntry {
    /* 0x0 */ u16 key;
    /* 0x2 */ u16 value;
    /* 0x4 */ u8 payload[8];
} UIKeyEntry; // size 0xC

typedef struct UIPartHeader {
    /* 0x0 */ u16 count;
    /* 0x2 */ u16 subSize;
} UIPartHeader;

typedef struct UIPartList {
    /* 0x0 */ u32 count;
    /* 0x4 */ u32 unk4;
    /* 0x8 */ UIPartHeader* parts[1];
} UIPartList;

/* Types 2 and 3 store the number of changes and the record length in words. */
typedef struct UILayoutDelta {
    u16 type;
    u16 _02;
    u16 count;
    u16 words;
} UILayoutDelta;

typedef struct UILayoutSpan {
    u16 offset;
    u16 length;
} UILayoutSpan;

/* Steps past one keyframe record: size class 0 is the part's sub size in
 * words, 1 the layout's slot count, 2 and 3 the record's own word count. */
static inline u8* advanceUIRecord(u8* rec, u32 subWords, u32 slotWords) {
    u8* next = rec;

    switch (*(u16*)rec & 0x7FFF) {
    case 0:
        next = rec + subWords * 4;
        break;
    case 1:
        next = rec + slotWords * 4;
        break;
    case 2:
        next = rec + ((UILayoutDelta*)rec)->words * 4;
        break;
    case 3:
        next = rec + ((UILayoutDelta*)rec)->words * 4;
        break;
    }
    return next;
}

/* If an index occurs twice, the earlier value wins. */
static inline void applyLayoutWords(u8* rec, u8* base) {
    s32 n;
    u32* values;
    u16* indices;

    n = ((UILayoutDelta*)rec)->count;
    values = (u32*)rec + ((UILayoutDelta*)rec)->words - n;
    indices = (u16*)rec;
    while (n-- != 0) {
        ((u32*)base)[indices[n + 4]] = values[n];
    }
}

static inline void applyLayoutSpans(u8* rec, u8* base) {
    s32 n;
    u8* val;
    UILayoutSpan* span;

    n = ((UILayoutDelta*)rec)->count;
    span = (UILayoutSpan*)(rec + sizeof(UILayoutDelta));
    val = (u8*)((n << 2) + (u32)rec);
    val += sizeof(UILayoutDelta);
    while (n-- != 0) {
        memcpy(base + span->offset, val, span->length);
        val += span->length;
        span++;
    }
}

static inline u8* initLayoutDelta(u8* out, u32 bytes, u8* part, u8* rec) {
    u8* base;

    memset(out, 0, bytes);
    base = out + 4;
    memcpy(base, part + 8, *(u16*)(part + 2) - 4);
    memcpy(out, rec, 4);
    return base;
}

// Multiplies four RGBA colours by a tint, channel by channel (255 = 1.0).
static inline void modulateColors(UIDrawBlock* block, u32 tint) {
    u32 r[4], g[4], b[4], a[4];
    u32 tintR[4], tintG[4], tintB[4], tintA[4];
    int i;

    for (i = 0; i < 4; i++) {
        r[i] = (block->colors[i].rgba & 0xFF000000) >> 24;
        g[i] = (block->colors[i].rgba & 0x00FF0000) >> 16;
        b[i] = (block->colors[i].rgba & 0x0000FF00) >> 8;
        a[i] = block->colors[i].rgba & 0x000000FF;
        tintR[i] = (tint & 0xFF000000) >> 24;
        tintG[i] = (tint & 0x00FF0000) >> 16;
        tintB[i] = (tint & 0x0000FF00) >> 8;
        tintA[i] = tint & 0x000000FF;

        tintR[i] = tintR[i] * r[i] / 255;
        tintG[i] = tintG[i] * g[i] / 255;
        tintB[i] = tintB[i] * b[i] / 255;
        tintA[i] = tintA[i] * a[i] / 255;

        block->colors[i].rgba = (tintR[i] << 24) | (tintG[i] << 16) | (tintB[i] << 8) | tintA[i];
    }
}

typedef struct HUDKeyEntry {
    /* 0x0 */ u16 key;
    /* 0x2 */ u16 value;
    /* 0x4 */ u8 payload[8];
} HUDKeyEntry; // size 0xC

typedef struct HUDKeyList {
    /* 0x0 */ u16 count;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ HUDKeyEntry entries[1];
} HUDKeyList;

/* Fills out with the full record rec: a base copy, a whole record or the base patched by a delta. */
static inline void loadUIRecord(u8* out, UILayout* layout, u8* part, u8* rec) {
    switch (*(u16*)rec & 0x7FFF) {
    case 0:
        memset(out, 0, layout->unk0[5] * 4);
        memcpy(out, part + 4, *(u16*)(part + 2));
        break;
    case 1:
        memcpy(out, rec, layout->unk0[5] * 4);
        break;
    case 2:
        applyLayoutWords(rec, initLayoutDelta(out, layout->unk0[5] * 4, part, rec));
        break;
    case 3:
        applyLayoutSpans(rec, initLayoutDelta(out, layout->unk0[5] * 4, part, rec));
        break;
    }
}

/* Bit 15 of a record's type word: the records after it, up to the next record without the bit,
 * belong to the same frame. */
typedef struct UIRecordFlags {
    u8 chained : 1;
} UIRecordFlags;

int runUIElementAttachCallbacks(u32* frame, struct UILayout* layout, int elementIndex, Mtx mtx, u32 arg4, u32 arg5,
                             u32* arg6, s16* path) {
    UIPartList* elem;
    HUDKeyEntry* key;
    UIPartHeader** partPtr;
    u8* sel[2];
    UIKeyframe frames[2];
    UIKeyframe* from;
    UIKeyframe* to;
    UIDrawBlock block;
    Mtx m1;
    Vec2f pathPos[2];
    u32 frameVal;
    u32 childFrame;
    u32 childArg6;
    u32 result;
    u32 curTime;
    UIPartHeader* part;
    s32 remaining;
    u8* rec;
    s32 i;
    HUDKeyList* keys;
    u8* base;
    s32 n;
    u8* val;
    UILayoutSpan* span;
    u32* values;
    u16* indices;

    if (path != NULL) {
        path[0] = elementIndex;
    }

    elem = *(UIPartList**)(layout->elementTable + elementIndex * 4 + 8);
    frameVal = *frame;
    result = 0;
    keys = (HUDKeyList*)elem->parts[0];
    elementIndex = elem->count & 0x7FFFFFFF;
    i = keys->count;
    key = &keys->entries[i];
    *arg6 = 0;

    /* The first part is the element's timeline, searched from its last key. */
    for (; i != 0; i--) {
        key--;
        if (frameVal >= (u32)key->key << 16) {
            *arg6 = (u32)key->payload;
            result = key->value + 1;
            if (key->value == 0) {
                frameVal %= (u32)key->key << 16;
            } else if (key->value == 2) {
                u32 loopStart = (u32)*(u16*)*arg6 << 16;

                frameVal = loopStart + (frameVal - loopStart) % (((u32)key->key << 16) - loopStart);
            }
            *frame = frameVal;
            break;
        }
    }

    elementIndex--;
    partPtr = &elem->parts[elementIndex];
    uiSpriteBuffer[0x7F] = 0;
    if (path != NULL) {
        path[1] = 0;
    }

    /* The other parts are drawn from the last one down to the second. */
    do {
        part = *partPtr--;
        rec = sel[1] = (u8*)(part + 1);
        remaining = part->count;

        while (remaining-- != 0) {
            u16 time = *(u16*)(rec + 2);

            sel[0] = rec;
            curTime = time;
            if (frameVal < time << 16) {
                sel[1] = rec;
                rec = advanceUIRecord(rec, (u32)part->subSize >> 2, layout->unk0[5]);
            } else {
                if (((UIRecordFlags*)rec)->chained) {
                    for (; remaining != 0; remaining--) {
                        rec = advanceUIRecord(rec, (u32)part->subSize >> 2, layout->unk0[5]);
                        if (((remaining != 1) & ((UIRecordFlags*)rec)->chained) == 0) {
                            curTime = *(u16*)(rec + 2);
                        }
                    }
                }

                for (i = 0; i < 2; i++) {
                    switch (*(u16*)sel[i] & 0x7FFF) {
                    case 0:
                        memset(&frames[i], 0, layout->unk0[5] * 4);
                        memcpy(&frames[i], part + 1, part->subSize);
                        break;
                    case 1:
                        memcpy(&frames[i], sel[i], layout->unk0[5] * 4);
                        break;
                    case 2:
                        memset(&frames[i], 0, layout->unk0[5] * 4);
                        base = (u8*)&frames[i] + 4;
                        memcpy(base, (u8*)part + 8, part->subSize - 4);
                        memcpy(&frames[i], sel[i], 4);
                        n = ((UILayoutDelta*)sel[i])->count;
                        values = (u32*)sel[i] + ((UILayoutDelta*)sel[i])->words - n;
                        indices = (u16*)sel[i];
                        while (n-- != 0) {
                            ((u32*)base)[indices[n + 4]] = values[n];
                        }
                        break;
                    case 3:
                        memset(&frames[i], 0, layout->unk0[5] * 4);
                        keys = (HUDKeyList*)((u8*)&frames[i] + 4);
                        memcpy((u8*)keys, (u8*)part + 8, part->subSize - 4);
                        memcpy(&frames[i], sel[i], 4);
                        n = ((UILayoutDelta*)sel[i])->count;
                        span = (UILayoutSpan*)(sel[i] + sizeof(UILayoutDelta));
                        val = (u8*)((n << 2) + (u32)sel[i]);
                        val += sizeof(UILayoutDelta);
                        while (n-- != 0) {
                            memcpy((u8*)keys + span->offset, val, span->length);
                            val += span->length;
                            span++;
                        }
                        break;
                    }
                }

                from = &frames[0];
                if (frames[1].mode == 0) {
                    to = from;
                } else {
                    to = &frames[1];
                }
                if (frames[0].mode != 0) {
                    f32 t = 1.0f;
                    u32 num = frameVal - ((u32)frames[0].time << 16);
                    u32 den = ((u32)to->time - frames[0].time) << 16;

                    if (num < den) {
                        t = (f32)num / (f32)den;
                    }
                    if (frames[0].onPath) {
                        uiPathPointAt(pathPos, t, from, to);
                    }
                    arg4 |= blendUIKeyframes(m1, &block, from, to, pathPos, t, to->z);
                    PSMTXConcat(mtx, m1, m1);
                    modulateColors(&block, arg5);

                    switch (frames[0].mode) {
                    case 1:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                        if (path != NULL) {
                            void (*cb)(u8*, Mtx) = *(void (**)(u8*, Mtx))(uiSpriteBuffer + 0x88);

                            if (cb != NULL) {
                                *(s16**)(uiSpriteBuffer + 0x6C) = path;
                                *(Mtx**)(uiSpriteBuffer + 0x64) = &m1;
                                *(u32*)(uiSpriteBuffer + 0x68) = block.colors[0].rgba;
                                cb(uiSpriteBuffer, m1);
                            }
                        }
                        if (frames[0].mode == 3) {
                            childFrame = frameVal - (curTime << 16);
                            runUIElementAttachCallbacks(&childFrame, layout, frames[0].textureIndex, m1, arg4,
                                                     block.colors[0].rgba, &childArg6, path + 2);
                        }
                        break;
                    }
                }
                break;
            }
        }

        if (path != NULL) {
            path[1] += 1;
        }
    } while (--elementIndex != 0);

    return result;
}

typedef struct HUDSprite {
    /* 0x00 */ f32 v00;
    /* 0x04 */ f32 v04;
    /* 0x08 */ f32 v08;
    /* 0x0C */ u32 w0C;
    /* 0x10 */ u8 unk10[0x4];
    /* 0x14 */ f32 v14;
    /* 0x18 */ f32 v18;
    /* 0x1C */ f32 v1C;
    /* 0x20 */ u32 w20;
    /* 0x24 */ u8 unk24[0x4];
    /* 0x28 */ f32 v28;
    /* 0x2C */ f32 v2C;
    /* 0x30 */ f32 v30;
    /* 0x34 */ u32 w34;
    /* 0x38 */ u8 unk38[0x4];
    /* 0x3C */ f32 v3C;
    /* 0x40 */ f32 v40;
    /* 0x44 */ f32 v44;
    /* 0x48 */ u32 w48;
    /* 0x4C */ u32 w4C;
    /* 0x50 */ s16 s50;
    /* 0x52 */ s16 s52;
    /* 0x54 */ u8 b54;
    /* 0x55 */ u8 b55;
    /* 0x56 */ u8 unk56[0x1A];
    /* 0x70 */ u32 w70;
    /* 0x74 */ u8 unk74[0x8];
    /* 0x7C */ u16 h7C;
    /* 0x7E */ u8 b7E;
    /* 0x7F */ u8 b7F;
    /* 0x80 */ u8 unk80[0x4];
    /* 0x84 */ u32 (*callback)(void* sprite);
    /* 0x88 */ u8 unk88[0x8];
} HUDSprite; // size 0x90

typedef struct UIMtx {
    Mtx m;
} UIMtx;

const Mtx zeroMtx = {0};

#define HUD_SPRITE ((HUDSprite*)uiSpriteBuffer)

void drawUIDisc(UIKeyframe* key, Mtx mtx, UIDrawBlock* block);
void drawUIRing(UIKeyframe* key, Mtx mtx, UIDrawBlock* block);
void setSpriteAlphaTestDisabled(u8 flag);
void clearSpriteLayerZ(void);

s32 drawUIKeyframeElement(u32* frame, UILayout* layout, int elementIndex, Mtx mtx, u32 arg4, u32 arg5, u32* arg6,
                       TextureHeader* textures) {
    UIPartList* elem;
    HUDKeyEntry* key;
    UIPartHeader** partPtr;
    u8* sel[2];
    UIKeyframe frames[2];
    UIKeyframe* from;
    UIKeyframe* to;
    UIDrawBlock block;
    Mtx m1;
    Mtx depthMtx;
    f32 quad[16];
    Vec2f pathPos[2];
    u32 frameVal;
    u32 drawIt;
    u32 childArg6;
    u32 result;
    u32 curTime;
    UIPartHeader* part;
    s32 i;
    HUDKeyList* keys;
    s32 remaining;
    u8* rec;
    u8* val;
    UILayoutSpan* span;
    u8* base;
    s32 n;
    u32* values;
    u16* indices;
    s32* corners;

    elem = *(UIPartList**)(layout->elementTable + elementIndex * 4 + 8);
    frameVal = *frame;
    result = 0;
    keys = (HUDKeyList*)elem->parts[0];
    elementIndex = elem->count & 0x7FFFFFFF;
    i = keys->count;
    key = &keys->entries[i];
    *arg6 = 0;

    /* The first part is the element's timeline, searched from its last key. */
    for (; i != 0; i--) {
        key--;
        if (frameVal >= (u32)key->key << 16) {
            *arg6 = (u32)key->payload;
            result = key->value + 1;
            if (key->value == 0) {
                frameVal %= (u32)key->key << 16;
            } else if (key->value == 2) {
                u32 loopStart = (u32)*(u16*)*arg6 << 16;

                frameVal = loopStart + (frameVal - loopStart) % (((u32)key->key << 16) - loopStart);
            }
            *frame = frameVal;
            break;
        }
    }

    elementIndex--;
    partPtr = &elem->parts[elementIndex];
    uiSpriteBuffer[0x7F] = 0;
    corners = (s32*)block.corners;

    /* The other parts are drawn from the last one down to the second. */
    do {
        part = *partPtr--;
        rec = sel[1] = (u8*)(part + 1);
        remaining = part->count;

        while (remaining-- != 0) {
            u16 time = *(u16*)(rec + 2);

            sel[0] = rec;
            curTime = time;
            if (frameVal < time << 16) {
                sel[1] = rec;
                rec = advanceUIRecord(rec, (u32)part->subSize >> 2, layout->unk0[5]);
            } else {
                if (((UIRecordFlags*)rec)->chained) {
                    for (; remaining != 0; remaining--) {
                        rec = advanceUIRecord(rec, (u32)part->subSize >> 2, layout->unk0[5]);
                        if (((remaining != 1) & ((UIRecordFlags*)rec)->chained) == 0) {
                            curTime = *(u16*)(rec + 2);
                        }
                    }
                }

                for (i = 0; i < 2; i++) {
                    switch (*(u16*)sel[i] & 0x7FFF) {
                    case 0:
                        memset(&frames[i], 0, layout->unk0[5] * 4);
                        memcpy(&frames[i], part + 1, part->subSize);
                        break;
                    case 1:
                        memcpy(&frames[i], sel[i], layout->unk0[5] * 4);
                        break;
                    case 2:
                        memset(&frames[i], 0, layout->unk0[5] * 4);
                        base = (u8*)&frames[i] + 4;
                        memcpy(base, (u8*)part + 8, part->subSize - 4);
                        memcpy(&frames[i], sel[i], 4);
                        n = ((UILayoutDelta*)sel[i])->count;
                        values = (u32*)sel[i] + ((UILayoutDelta*)sel[i])->words - n;
                        indices = (u16*)sel[i];
                        while (n-- != 0) {
                            ((u32*)base)[indices[n + 4]] = values[n];
                        }
                        break;
                    case 3:
                        memset(&frames[i], 0, layout->unk0[5] * 4);
                        keys = (HUDKeyList*)((u8*)&frames[i] + 4);
                        memcpy((u8*)keys, (u8*)part + 8, part->subSize - 4);
                        memcpy(&frames[i], sel[i], 4);
                        n = ((UILayoutDelta*)sel[i])->count;
                        span = (UILayoutSpan*)(sel[i] + sizeof(UILayoutDelta));
                        val = (u8*)((n << 2) + (u32)sel[i]);
                        val += sizeof(UILayoutDelta);
                        while (n-- != 0) {
                            memcpy((u8*)keys + span->offset, val, span->length);
                            val += span->length;
                            span++;
                        }
                        break;
                    }
                }

                from = &frames[0];
                if (frames[1].mode == 0) {
                    to = from;
                } else {
                    to = &frames[1];
                }
                if (frames[0].mode != 0) {
                    f32 t = 1.0f;
                    u32 num = frameVal - ((u32)frames[0].time << 16);
                    u32 den = ((u32)to->time - frames[0].time) << 16;

                    if (num < den) {
                        t = (f32)num / (f32)den;
                    }
                    if (frames[0].onPath) {
                        uiPathPointAt(pathPos, t, from, to);
                    }
                    arg4 |= blendUIKeyframes(m1, &block, from, to, pathPos, t, to->z);
                    PSMTXConcat(mtx, m1, m1);

                    if (frames[0].clearFirst) {
                        clearSpriteLayerZ();
                    }
                    setSpriteAlphaTestDisabled(frames[0].flag01);
                    if (frames[0].flag01) {
                        f32 depth = m1[2][3];
                        f32 scale = -depth / 1280.0f;

                        *(UIMtx*)depthMtx = *(const UIMtx*)zeroMtx;
                        depthMtx[0][0] = depthMtx[1][1] = depthMtx[2][2] = scale;
                        depthMtx[2][3] = depth;
                        PSMTXInverse(depthMtx, depthMtx);
                        PSMTXConcat(depthMtx, m1, m1);
                        depthMtx[0][0] = depthMtx[1][1] = depthMtx[2][2] = 1.0f / 1280.0f;
                        depthMtx[2][3] = -1.0f;
                        PSMTXConcat(depthMtx, m1, m1);
                    }

                    modulateColors(&block, arg5);

                    if (frames[0].mode != 3) {
                        switch (frames[0].renderMode) {
                        case 0:
                            setTextRenderingMode(1);
                            if (frames[0].mode != 3 && frames[0].clearFirst) {
                                clearSpriteLayerZ();
                            }
                            break;
                        case 1:
                            setTextRenderingMode(2);
                            break;
                        case 2:
                            setTextRenderingMode(3);
                            break;
                        }
                    }

                    switch (frames[0].mode) {
                    case 1: {
                        quad[0] = 0.0f;
                        quad[1] = 0.0f;
                        quad[6] = 256.0f;
                        quad[7] = 256.0f;
                        quad[2] = 256.0f;
                        quad[3] = 0.0f;
                        quad[4] = 0.0f;
                        quad[5] = 256.0f;
                        AddVec2iToQuad(quad, m1, corners);

                        HUD_SPRITE->b7E = 0;
                        HUD_SPRITE->v00 = quad[0];
                        HUD_SPRITE->v04 = quad[1];
                        HUD_SPRITE->v08 = quad[2];
                        HUD_SPRITE->v14 = quad[4];
                        HUD_SPRITE->v18 = quad[5];
                        HUD_SPRITE->v1C = quad[6];
                        HUD_SPRITE->v28 = quad[12];
                        HUD_SPRITE->v2C = quad[13];
                        HUD_SPRITE->v30 = quad[14];
                        HUD_SPRITE->v3C = quad[8];
                        HUD_SPRITE->v40 = quad[9];
                        HUD_SPRITE->v44 = quad[10];
                        HUD_SPRITE->h7C = arg4 | frames[0].flag20;
                        HUD_SPRITE->w0C = block.colors[0].rgba;
                        HUD_SPRITE->w20 = block.colors[3].rgba;
                        HUD_SPRITE->w34 = block.colors[2].rgba;
                        HUD_SPRITE->w48 = block.colors[1].rgba;
                        drawIt = 1;
                        if (frames[0].useCallback && HUD_SPRITE->callback != NULL) {
                            drawIt = HUD_SPRITE->callback(HUD_SPRITE);
                        }
                        if (drawIt != 0) {
                            drawSpriteQuad(uiSpriteBuffer);
                        }
                        break;
                    }
                    case UI_KEYFRAME_DISC: {
                        drawIt = 1;
                        if (frames[0].useCallback && HUD_SPRITE->callback != NULL) {
                            HUD_SPRITE->w70 = 0;
                            HUD_SPRITE->h7C = 1;
                            HUD_SPRITE->b7E = 1;
                            memcpy(HUD_SPRITE, m1, sizeof(Mtx));
                            HUD_SPRITE->w48 = block.colors[0].rgba;
                            HUD_SPRITE->w4C = block.colors[1].rgba;
                            HUD_SPRITE->s50 = frames[0].pivot.x;
                            HUD_SPRITE->s52 = frames[0].pivot.y;
                            HUD_SPRITE->v40 = 128.0f;
                            HUD_SPRITE->v44 = block.discRadius;
                            HUD_SPRITE->b54 = block.discSegments;
                            HUD_SPRITE->b55 = block.discArcSegments;
                            drawIt = HUD_SPRITE->callback(HUD_SPRITE);
                        }
                        if (drawIt != 0) {
                            if (0.0f == block.discRadius) {
                                drawUIDisc(from, m1, &block);
                            } else {
                                drawUIRing(from, m1, &block);
                            }
                        }
                        break;
                    }
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                        SetSpriteRect((u8*)from, (u8*)textures, m1, corners, arg4);
                        drawIt = 1;
                        if (frames[0].useCallback && HUD_SPRITE->callback != NULL) {
                            drawIt = HUD_SPRITE->callback(HUD_SPRITE);
                        }
                        if (drawIt != 0) {
                            DrawSprite_TexObj(uiSpriteBuffer, (void*)uiSpriteTexture);
                        }
                        break;
                    case 3:
                        drawIt = frameVal - (curTime << 16);
                        drawUIKeyframeElement(&drawIt, layout, frames[0].textureIndex, m1, arg4, block.colors[0].rgba,
                                           &childArg6, textures);
                        break;
                    }
                }
                setSpriteAlphaTestDisabled(0);
                break;
            }
        }
    } while (--elementIndex != 0);

    return result;
}


void setUIPartField(UILayout* layout, u8* part, const void* src, u32 offset, u32 size) {
    u32 n;
    u8* rec;
    s32 i;
    u32 len;
    s32 k;
    s32 j;
    u32 word;
    u8* blk;

    rec = part + 4;
    for (i = 0; i < *(u16*)part; i++) {
        switch (*(u16*)rec & 0x7FFF) {
        case 0:
            if (*(u16*)(part + 2) < offset + size && *(u16*)(part + 2) - offset == 0) {
                break;
            }
        case 1:
            memcpy(rec + offset, src, size);
            break;
        case 2: {
            /* count u16 word indices, padded to 4 bytes, then the u32 values */
            u32 start;
            u32 indexBytes;

            indexBytes = ((((UILayoutDelta*)rec)->count + 1) << 1) & ~3;
            start = offset - 4;
            for (k = 0; k < ((UILayoutDelta*)rec)->count; k++) {
                word = ((u16*)rec)[k + 4] * 4;
                if (word >= start + size) {
                    break;
                }
                if (word + 4 > start) {
                    n = word + 4 - start;
                    if (n < 4) {
                        if (n > size) {
                            n = size;
                        }
                        memcpy((u8*)&((u32*)(rec + sizeof(UILayoutDelta) + indexBytes))[k] + 4 - n, src, n);
                    } else {
                        n = start + size - word;
                        if (n < 4) {
                            memcpy(&((u32*)(rec + sizeof(UILayoutDelta) + indexBytes))[k],
                                   (const u8*)src + size + 4 - n, n);
                        } else {
                            memcpy(&((u32*)(rec + sizeof(UILayoutDelta) + indexBytes))[k],
                                   (const u8*)src + word - start, 4);
                        }
                    }
                }
            }
            break;
        }
        case 3: {
            /* count spans, then their bytes back to back */
            u32 skip;
            u32 start;

            blk = rec + ((UILayoutDelta*)rec)->count * 4 + sizeof(UILayoutDelta);
            start = offset - 4;
            for (j = 0; j < ((UILayoutDelta*)rec)->count; j++) {
                word = ((UILayoutSpan*)rec)[j + 2].offset;
                len = ((UILayoutSpan*)rec)[j + 2].length;
                if (word >= start + size) {
                    break;
                }
                if (word + len > start) {
                    skip = start - word;
                    if (skip < len) {
                        n = len - skip;
                        if (n > size) {
                            n = size;
                        }
                        memcpy(blk + skip, src, n);
                    } else {
                        if (start + size < word + len) {
                            n = start + size - word;
                            word -= start;
                            memcpy(blk, (const u8*)src + word, n);
                        } else {
                            word -= start;
                            memcpy(blk, (const u8*)src + word, len);
                        }
                    }
                }
                blk += len;
            }
            break;
        }
        }
        rec = advanceUIRecord(rec, (u32)*(u16*)(part + 2) >> 2, layout->unk0[5]);
    }
}

u32 getUIPartRecord(void* layoutArg, u32 elementIndex, u32 partIndex, int frame, LayoutFrameInfo* outArg) {
    UILayout* layout = (UILayout*)layoutArg;
    u8* elem = *(u8**)(layout->elementTable + elementIndex * 4 + 8);
    u8* part;
    u8* rec;
    u32 bytes;
    s32 remaining;
    u8* out;

    if (partIndex >= (*(u32*)elem & 0x7FFFFFFF) - 1) {
        return 0;
    }
    part = *(u8**)(elem + (partIndex + 1) * 4 + 8);
    remaining = *(u16*)part - frame;
    if (remaining <= 0) {
        return 0;
    }

    rec = part + 4;
    /* The first record describes the last frame. */
    while (--remaining != 0) {
        rec = advanceUIRecord(rec, (u32)*(u16*)(part + 2) >> 2, layout->unk0[5]);
    }

    bytes = layout->unk0[5] * 4;
    out = (u8*)outArg;
    switch (*(u16*)rec & 0x7FFF) {
    case 0:
        memset(out, 0, bytes);
        memcpy(out, part + 4, *(u16*)(part + 2));
        break;
    case 1:
        memcpy(out, rec, bytes);
        break;
    case 2:
        applyLayoutWords(rec, initLayoutDelta(out, bytes, part, rec));
        break;
    case 3:
        applyLayoutSpans(rec, initLayoutDelta(out, bytes, part, rec));
        break;
    }
    return 1;
}

/* A part of a layout that drawUIAnimElement plays: its keyframes in time order. */
typedef struct UIAnimPart {
    /* 0x0 */ u16 count;
    /* 0x2 */ u16 subSize;
    /* 0x4 */ UIAnimRecord records[1];
} UIAnimPart;


void buildUIAnimQuad(UIAnimRecord* rec, Mtx mtx, UIDrawBlock* block, u32 flagBits);
void drawUIAnimDisc(UIAnimRecord* rec, Mtx mtx, UIDrawBlock* block);
void drawUIAnimRing(UIAnimRecord* rec, Mtx mtx, UIDrawBlock* block);
void buildUIAnimSprite(UIAnimRecord* rec, TextureHeader* textures, void* mtxA, void* block, u32 arg4);

s32 drawUIAnimElement(u32* frame, struct UILayout* layout, int elementIndex, Mtx mtx, u32 arg4, u32 arg5,
                            u32* arg6, TextureHeader* textures) {
    UIPartList* elem;
    HUDKeyList* keys;
    HUDKeyEntry* key;
    UIPartHeader** partPtr;
    UIPartHeader* part;
    UIAnimRecord* rec;
    UIAnimRecord* next;
    UIDrawBlock block;
    Mtx m1;
    Vec2f pathPos[2];
    u32 frameVal;
    u32 drawIt;
    u32 childArg6;
    u32 result;
    UIColorTable* colorTable;
    u32 curTime;
    s32 i;
    s32 remaining;
    s32 idx;

    elem = *(UIPartList**)(layout->elementTable + elementIndex * 4 + 8);
    frameVal = *frame;
    result = 0;
    keys = (HUDKeyList*)elem->parts[0];
    elementIndex = elem->count;
    i = keys->count;
    key = &keys->entries[i];
    colorTable = layout->colorTable;
    *arg6 = 0;

    /* The first part is the element's timeline, searched from its last key. */
    for (; i != 0; i--) {
        key--;
        if (frameVal >= (u32)key->key << 16) {
            *arg6 = (u32)key->payload;
            result = key->value + 1;
            if (key->value == 0) {
                frameVal %= (u32)key->key << 16;
            } else if (key->value == 2) {
                u32 loopStart = (u32)*(u16*)*arg6 << 16;

                frameVal = loopStart + (frameVal - loopStart) % (((u32)key->key << 16) - loopStart);
            }
            *frame = frameVal;
            break;
        }
    }

    elementIndex--;
    partPtr = &elem->parts[elementIndex];
    uiSpriteBuffer[0x7F] = 0;

    /* The other parts are drawn from the last one down to the second. */
    do {
        part = *partPtr--;
        remaining = idx = part->count;
        next = rec = &((UIAnimPart*)part)->records[remaining];
        next--;

        while (remaining-- != 0) {
            u16 time;

            idx--;
            rec--;

            time = rec->time;
            curTime = time;
            if (frameVal < time << 16) {
                next = rec;
            } else {
                if (rec->flag20) {
                    UIAnimRecord* p = rec;

                    for (; remaining != 0; remaining--) {
                        p--;
                        if (((remaining != 1) & p->flag20) == 0) {
                            curTime = p->time;
                        }
                    }
                }

                if (next->drawOp == 0) {
                    next = rec;
                }
                if (rec->drawOp != 0) {
                    f32 t = 1.0f;
                    u32 num = frameVal - ((u32)time << 16);
                    u32 den = ((u32)next->time - time) << 16;

                    if (num < den) {
                        t = (f32)num / (f32)den;
                    }

                    if (rec->onPath) {
                        if ((rec - 1)->onPath && idx != 0) {
                            if ((rec + 1)->onPath) {
                                interpolatePointsBezier_Vec2s(pathPos, rec - 1, rec, rec + 1, rec + 2, 1, t);
                            } else {
                                interpolatePointsBezier_Vec2s(pathPos, rec - 1, rec - 1, rec, rec + 1, 2, t);
                            }
                        } else if (idx == 0) {
                            interpolatePointsBezier_Vec2s(pathPos, rec, rec + 1, rec + 1, rec + 2, 0, t);
                        } else {
                            interpolatePointsBezier_Vec2s(pathPos, rec, rec + 1, rec + 2, rec + 2, 0, t);
                        }
                    }

                    arg4 |= blendUIAnimKeyframes(m1, &block, rec, next, colorTable, pathPos, t);
                    PSMTXConcat(mtx, m1, m1);

                    modulateColors(&block, arg5);

                    switch (rec->renderMode) {
                    case 0:
                        setTextRenderingMode(1);
                        break;
                    case 1:
                        setTextRenderingMode(2);
                        break;
                    case 2:
                        setTextRenderingMode(3);
                        break;
                    }

                    switch (rec->drawOp) {
                    case 1:
                    case UI_DRAW_QUAD_CORNER_COLORS:
                        buildUIAnimQuad(rec, m1, &block, arg4);
                        drawIt = 1;
                        if (HUD_SPRITE->callback != NULL && rec->useCallback) {
                            drawIt = HUD_SPRITE->callback(HUD_SPRITE);
                        }
                        if (drawIt != 0) {
                            drawSpriteQuad(uiSpriteBuffer);
                        }
                        break;
                    case UI_DRAW_DISC:
                        drawIt = 1;
                        if (HUD_SPRITE->callback != NULL && rec->useCallback) {
                            *(UIAnimRecord**)(uiSpriteBuffer + 0x78) = rec;
                            HUD_SPRITE->w70 = 0;
                            HUD_SPRITE->h7C = 1;
                            HUD_SPRITE->b7E = 1;
                            memcpy(HUD_SPRITE, m1, sizeof(Mtx));
                            HUD_SPRITE->w48 = block.colors[0].rgba;
                            HUD_SPRITE->w4C = block.colors[1].rgba;
                            HUD_SPRITE->s50 = rec->pivot.x;
                            HUD_SPRITE->s52 = rec->pivot.y;
                            HUD_SPRITE->v40 = 128.0f;
                            HUD_SPRITE->v44 = block.discRadius;

                            HUD_SPRITE->b54 = block.discSegments;
                            HUD_SPRITE->b55 = block.discArcSegments;
                            drawIt = HUD_SPRITE->callback(HUD_SPRITE);
                        }
                        if (drawIt != 0) {
                            if (0.0f == block.discRadius) {
                                drawUIAnimDisc(rec, m1, &block);
                            } else {
                                drawUIAnimRing(rec, m1, &block);
                            }
                        }
                        break;
                    case 4:
                        buildUIAnimSprite(rec, textures, m1, &block, arg4);
                        drawIt = 1;
                        if (HUD_SPRITE->callback != NULL && rec->useCallback) {
                            drawIt = HUD_SPRITE->callback(HUD_SPRITE);
                        }
                        if (drawIt != 0) {
                            DrawSprite_TexObj(uiSpriteBuffer, (void*)uiSpriteTexture);
                        }
                        break;
                    case 5:
                        drawIt = frameVal - (curTime << 16);
                        drawUIAnimElement(&drawIt, layout, rec->index, m1, arg4, block.colors[0].rgba,
                                                &childArg6, textures);
                        break;
                    }
                }
                break;
            }
        }
    } while (--elementIndex != 0);

    return result;
}

s32 drawUIElement(u32* frame, UILayout* layout, int elementIndex, Mtx mtx, u32 arg4, u32 arg5, u32* arg6,
                    TextureHeader* textures) {
    s16 path[60];

    if (layout->unk6 == 0) {
        return drawUIAnimElement(frame, layout, elementIndex, mtx, arg4, arg5, arg6, textures);
    } else if ((*(UILayoutElement**)(layout->elementTable + elementIndex * 4 + 8))->flags & 0x80000000) {
        path[0] = -1;
        path[1] = 0;
        return runUIElementAttachCallbacks(frame, layout, elementIndex, mtx, arg4, arg5, arg6, &path[2]);
    } else {
        return drawUIKeyframeElement(frame, layout, elementIndex, mtx, arg4, arg5, arg6, textures);
    }
}

typedef struct SpriteVertex {
    f32 pos[3];
    u32 color;
    s16 u;
    s16 v;
} SpriteVertex;

typedef struct SpriteRectBuf {
    SpriteVertex verts[4];
    u8 unk50[0x20];
    u8* base;
    u8 unk74[8];
    u16 flags;
    u8 unk7e;
    u8 unk7f[0x11];
} SpriteRectBuf;


/* A flag byte read as bits (sprite +8, record flags): 0x80 and 0x40 pick the
 * vertex order. */
typedef struct SpriteFlagByte {
    u8 b80 : 1;
    u8 b40 : 1;
    u8 b20 : 1;
    u8 rest : 5;
} SpriteFlagByte;

static void SetVertexPos(SpriteVertex* vtx, const f32* corner) {
    vtx->pos[0] = corner[0];
    vtx->pos[1] = corner[1];
    vtx->pos[2] = corner[2];
}

void drawSpriteFan(void* vtx, s32 count);
void DrawNullSprite(void* vtx, s32 count);

void drawUIRing(UIKeyframe* key, Mtx mtx, UIDrawBlock* block) {
    SpriteVertex verts[516];
    f32 outer[257][3];
    f32 inner[257][3];
    Vec out;
    Vec p;
    f32 radii[2];
    s16 angle;
    u32 point;
    s32 step;
    s32 count;
    u32 axis;
    f32 sn;
    s32 edge;
    u32 colors[2];
    f32 radians;
    f32 cs;
    u32 sample;
    u32 columns;
    f32 zOffset;
    u32 vertex;

    if (((SpriteFlagByte*)&key->u.disc._29)->b80) {
        if (block->discArcSegments == 0) {
            return;
        }
    }

    zOffset = key->_1A;
    if (block->discRadius > 128.0f) {
        radii[1] = 128.0f;
        colors[1] = block->colors[1].rgba;
        radii[0] = block->discRadius;
        colors[0] = block->colors[0].rgba;
    } else {
        radii[0] = 128.0f;
        colors[0] = block->colors[1].rgba;
        radii[1] = block->discRadius;
        colors[1] = block->colors[0].rgba;
    }

    for (count = 0; count < 2; count++) {
        p.x = 128.0f + radii[count];
        p.y = 128.0f;
        p.z = key->z + zOffset;
        PSMTXMultVec(mtx, &p, &out);
        if (count != 0) {
            inner[0][0] = out.x;
            inner[0][1] = out.y;
            inner[0][2] = out.z;
        } else {
            outer[0][0] = out.x;
            outer[0][1] = out.y;
            outer[0][2] = out.z;
        }
    }

    if (block->discArcSegments != 0) {
        count = block->discArcSegments;
    } else {
        count = block->discSegments - 1;
    }
    angle = 0;
    step = 0x10000 / block->discSegments;
    sample = 1;
    do {
        angle -= step;
        radians = angle * 0.0000958738f;
        sn = sin(radians);
        cs = cos(radians);
        for (edge = 0; edge < 2; edge++) {
            p.x = cs * radii[edge] + 128.0f;
            p.y = sn * radii[edge] + 128.0f;
            p.z = key->z + zOffset;
            PSMTXMultVec(mtx, &p, &out);
            if (edge != 0) {
                inner[sample][0] = out.x;
                inner[sample][1] = out.y;
                inner[sample][2] = out.z;
            } else {
                outer[sample][0] = out.x;
                outer[sample][1] = out.y;
                outer[sample][2] = out.z;
            }
        }
        sample++;
    } while (--count != 0);

    if (!((SpriteFlagByte*)&key->u.disc._29)->b80) {
        sample = block->discSegments;
        inner[sample][0] = inner[0][0];
        inner[sample][1] = inner[0][1];
        inner[sample][2] = inner[0][2];
        outer[sample][0] = outer[0][0];
        outer[sample][1] = outer[0][1];
        outer[sample][2] = outer[0][2];
    }

    if (((SpriteFlagByte*)&key->u.disc._29)->b80) {
        columns = (block->discArcSegments + 1) * 2;
    } else {
        columns = (block->discSegments + 1) * 2;
    }
    memset(verts, 0, sizeof(verts));
    for (vertex = 0, point = 0; vertex < columns; vertex += 2, point++) {
        for (axis = 0; axis < 3; axis++) {
            verts[vertex].pos[axis] = outer[point][axis];
            verts[vertex + 1].pos[axis] = inner[point][axis];
        }
        verts[vertex].color = colors[0];
        verts[vertex + 1].color = colors[1];
    }
    DrawNullSprite(verts, columns);
}

void drawUIAnimRing(UIAnimRecord* rec, Mtx mtx, UIDrawBlock* block) {
    SpriteVertex verts[516];
    f32 outer[257][3];
    f32 inner[257][3];
    Mtx m;
    Vec out;
    Vec p;
    f32 radii[2];
    f32 sn;
    f32 cs;
    f32 radians;
    s16 angle;
    s32 step;
    s32 count;
    u32 columns;
    u32 colors[2];
    u32 sample;
    u32 vertex;
    u32 axis;
    s32 edge;
    u32 point;

    if (((SpriteFlagByte*)((u8*)rec + 0x25))->b80) {
        if (block->discArcSegments == 0) {
            return;
        }
    }

    PSMTXCopy(mtx, m);
    if (block->discRadius > 128.0f) {
        radii[1] = 128.0f;
        colors[1] = block->colors[1].rgba;
        radii[0] = block->discRadius;
        colors[0] = block->colors[0].rgba;
    } else {
        radii[0] = 128.0f;
        colors[0] = block->colors[1].rgba;
        radii[1] = block->discRadius;
        colors[1] = block->colors[0].rgba;
    }

    for (count = 0; count < 2; count++) {
        p.x = 128.0f + radii[count];
        p.y = 128.0f;
        p.z = 0.0f;
        PSMTXMultVec(m, &p, &out);
        if (count != 0) {
            inner[0][0] = out.x;
            inner[0][1] = out.y;
            inner[0][2] = out.z;
        } else {
            outer[0][0] = out.x;
            outer[0][1] = out.y;
            outer[0][2] = out.z;
        }
    }

    if (block->discArcSegments != 0) {
        count = block->discArcSegments;
    } else {
        count = block->discSegments - 1;
    }
    angle = 0;
    step = 0x10000 / block->discSegments;
    sample = 1;
    do {
        angle -= step;
        radians = angle * 0.0000958738f;
        sn = sin(radians);
        cs = cos(radians);
        for (edge = 0; edge < 2; edge++) {
            p.x = cs * radii[edge] + 128.0f;
            p.y = sn * radii[edge] + 128.0f;
            p.z = 0.0f;
            PSMTXMultVec(m, &p, &out);
            if (edge != 0) {
                inner[sample][0] = out.x;
                inner[sample][1] = out.y;
                inner[sample][2] = out.z;
            } else {
                outer[sample][0] = out.x;
                outer[sample][1] = out.y;
                outer[sample][2] = out.z;
            }
        }
        sample++;
    } while (--count != 0);

    if (!((SpriteFlagByte*)((u8*)rec + 0x25))->b80) {
        sample = block->discSegments;
        inner[sample][0] = inner[0][0];
        inner[sample][1] = inner[0][1];
        inner[sample][2] = inner[0][2];
        outer[sample][0] = outer[0][0];
        outer[sample][1] = outer[0][1];
        outer[sample][2] = outer[0][2];
    }

    if (((SpriteFlagByte*)((u8*)rec + 0x25))->b80) {
        columns = (block->discArcSegments + 1) * 2;
    } else {
        columns = (block->discSegments + 1) * 2;
    }
    for (vertex = 0, point = 0; vertex < columns; vertex += 2, point++) {
        for (axis = 0; axis < 3; axis++) {
            verts[vertex].pos[axis] = outer[point][axis];
            verts[vertex + 1].pos[axis] = inner[point][axis];
        }
        verts[vertex].color = colors[0];
        verts[vertex + 1].color = colors[1];
    }
    DrawNullSprite(verts, columns);
}

void drawUIDisc(UIKeyframe* key, Mtx mtx, UIDrawBlock* block) {
    Vec center;
    Vec p;
    SpriteVertex verts[259];
    s32 j;
    s16 angle;
    s32 step;
    s32 segments;
    s32 count;
    f32 sn;
    f32 f;
    f32 cs;

    if (((SpriteFlagByte*)&key->u.disc._29)->b80) {
        if (block->discArcSegments == 0) {
            return;
        }
    }

    center.x = 128.0f;
    center.y = 128.0f;
    center.z = key->_1A;
    PSMTXMultVec(mtx, &center, (Vec*)&verts[0]);
    verts[0].color = block->colors[0].rgba;
    p.x = 128.0f + center.x;
    p.y = center.y;
    p.z = key->z + key->_1A;
    PSMTXMultVec(mtx, &p, (Vec*)&verts[1]);
    verts[1].color = block->colors[1].rgba;

    if (block->discArcSegments != 0) {
        segments = block->discArcSegments;
        count = segments + 2;
    } else {
        count = block->discSegments + 2;
        segments = block->discSegments - 1;
    }
    step = 0x10000 / block->discSegments;
    angle = 0;
    j = 2;
    do {
        angle -= step;
        f = angle * 0.0000958738f;
        sn = sin(f);
        cs = cos(f);
        p.x = 128.0f * cs + center.x;
        p.y = 128.0f * sn + center.y;
        p.z = key->_1A;
        PSMTXMultVec(mtx, &p, (Vec*)&verts[j]);
        verts[j].color = block->colors[1].rgba;
        j++;
    } while (--segments != 0);

    if (block->discArcSegments == 0) {
        verts[block->discSegments + 1].pos[0] = verts[1].pos[0];
        verts[block->discSegments + 1].pos[1] = verts[1].pos[1];
        verts[block->discSegments + 1].pos[2] = verts[1].pos[2];
        verts[block->discSegments + 1].color = block->colors[1].rgba;
    }
    drawSpriteFan(verts, count);
}

void drawColoredSpriteFan(Vec* pts, u32* colors, s32 count);

typedef struct Vec3i {
    s32 x, y, z;
} Vec3i;

/* Transforms a point by a matrix and rounds each result toward zero. src->z scales the
 * translation column; drawUIAnimDisc never sets it, as in the original game. */
static inline void MultVecRound(Mtx m, Vec* src, Vec3i* dst) {
    dst->x = m[0][0] * src->x + m[0][1] * src->y + m[0][3] * src->z;
    dst->y = m[1][0] * src->x + m[1][1] * src->y + m[1][3] * src->z;
    dst->z = m[2][0] * src->x + m[2][1] * src->y + m[2][3] * src->z;
}

void drawUIAnimDisc(UIAnimRecord* rec, Mtx mtx, UIDrawBlock* block) {
    Vec verts[257];
    u32 colors[257];
    Vec center;
    Vec pt;
    Vec* v;
    s16 angle;
    s32 step;
    s32 i;
    s32 j;
    s32 n;
    Vec3i r;
    f32 s;
    f32 a;

    if (((SpriteFlagByte*)((u8*)rec + 0x25))->b80) {
        if (block->discArcSegments == 0) {
            return;
        }
    }
    v = verts;
    for (j = 257; j != 0; j--) {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        v++;
    }
    colors[0] = block->colors[0].rgba;
    angle = 0;
    center.x = 128 - rec->pivot.x;
    center.y = 128 - rec->pivot.y;
    MultVecRound(mtx, &center, &r);
    verts[0].x = r.x;
    verts[0].y = r.y;
    verts[0].z = r.z;
    pt.x = 128.0f + center.x;
    pt.y = 128.0f + center.y;
    colors[1] = block->colors[1].rgba;
    step = 0x10000 / block->discSegments;
    MultVecRound(mtx, &pt, &r);
    verts[1].x = r.x;
    verts[1].y = r.y;
    verts[1].z = r.z;
    n = block->discSegments;
    if (n != block->discArcSegments) {
        n = block->discArcSegments + 1;
    }
    i = n;
    do {
        angle -= step;
        a = 0.0000958738f * angle;
        s = sin(a);
        pt.x = 128.0f * (f32)cos(a) + center.x;
        pt.y = 128.0f * s + center.y;
        MultVecRound(mtx, &pt, &r);
        verts[i].x = r.x;
        verts[i].y = r.y;
        verts[i].z = r.z;
        colors[i] = block->colors[1].rgba;
    } while (--i != 0);
    if (block->discSegments == block->discArcSegments) {
        verts[block->discArcSegments + 1].x = verts[1].x;
        verts[block->discArcSegments + 1].y = verts[1].y;
        verts[block->discArcSegments + 1].z = verts[1].z;
        colors[block->discArcSegments + 1] = block->colors[1].rgba;
    }
    drawColoredSpriteFan(verts, colors, block->discArcSegments + 2);
}

void getSinCos(f32 angle, f32* out) {
    out[0] = sin(angle);
    out[1] = cos(angle);
}

void buildUIAnimQuad(UIAnimRecord* rec, Mtx mtx, UIDrawBlock* block, u32 flagBits) {
    f32 quad[16];
    SpriteRectBuf* buf;

    quad[0] = 0.0f;
    quad[1] = 0.0f;
    quad[6] = 256.0f;
    quad[7] = 256.0f;
    quad[2] = 256.0f;
    quad[3] = 0.0f;
    quad[4] = 0.0f;
    quad[5] = 256.0f;
    AddVec2iToQuad(quad, mtx, (s32*)block->corners);

    buf = (SpriteRectBuf*)uiSpriteBuffer;
    buf->unk7e = 0;
    *(UIAnimRecord**)(buf->unk74 + 4) = rec;
    buf->verts[0].color = block->colors[0].rgba;
    SetVertexPos(&buf->verts[0], &quad[0]);
    SetVertexPos(&buf->verts[1], &quad[4]);
    SetVertexPos(&buf->verts[2], &quad[12]);
    SetVertexPos(&buf->verts[3], &quad[8]);
    buf->flags = rec->flag10 | (flagBits | (rec->drawOp == UI_DRAW_QUAD_CORNER_COLORS));
    if (buf->flags != 0) {
        buf->verts[1].color = block->colors[3].rgba;
        buf->verts[2].color = block->colors[2].rgba;
        buf->verts[3].color = block->colors[1].rgba;
    } else {
        buf->verts[1].color = block->colors[0].rgba;
        buf->verts[2].color = block->colors[0].rgba;
        buf->verts[3].color = block->colors[0].rgba;
    }
}

#define SPRITE_RECT_BUF ((SpriteRectBuf*)uiSpriteBuffer)

/* The index for each image is in the first halfword of the following record. */
typedef struct {
    /* 0x00 */ u8 _00[sizeof(TextureRecord)];
    /* 0x20 */ TextureRecord entries[1];
} SpriteTextureFile;

typedef struct {
    /* 0x00 */ u8 _00[8];
    /* 0x08 */ u16 height;
    /* 0x0A */ u16 width;
} SpriteTextureImage;

static inline SpriteTextureImage* spriteImage(SpriteTextureFile* file, u16 index) {
    return (SpriteTextureImage*)((u8*)file + file->entries[index].index * sizeof(TextureRecord) + 4);
}

void SetSpriteRect(u8* sprite, u8* base, Mtx mtx, s32* vec2i, u32 flagBits) {
    SpriteTextureFile* file = (SpriteTextureFile*)base;
    f32 quad[16];
    SpriteTextureImage* rect;
    f32 x = 0.0f;
    f32 y = 0.0f;

    rect = spriteImage(file, *(u16*)(sprite + 6));
    uiSpriteTexture = (u32)rect;

    quad[0] = x;
    quad[1] = y;
    quad[2] = x + (f32)rect->width;
    quad[3] = y;
    quad[4] = x;
    quad[5] = y + (f32)rect->height;
    quad[6] = quad[2];
    quad[7] = quad[5];

    AddVec2iToQuad(quad, mtx, vec2i);

    SPRITE_RECT_BUF->unk7e = 0;
    SPRITE_RECT_BUF->verts[0].color = vec2i[8];
    SPRITE_RECT_BUF->verts[1].color = vec2i[9];
    SPRITE_RECT_BUF->verts[2].color = vec2i[10];
    SPRITE_RECT_BUF->verts[3].color = vec2i[11];
    if (((SpriteFlagByte*)(sprite + 8))->b80 && ((SpriteFlagByte*)(sprite + 8))->b40) {
        SetVertexPos(&SPRITE_RECT_BUF->verts[0], &quad[12]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[1], &quad[4]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[2], &quad[0]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[3], &quad[8]);
    } else if (((SpriteFlagByte*)(sprite + 8))->b80) {
        SetVertexPos(&SPRITE_RECT_BUF->verts[0], &quad[4]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[1], &quad[12]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[2], &quad[8]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[3], &quad[0]);
    } else if (((SpriteFlagByte*)(sprite + 8))->b40) {
        SetVertexPos(&SPRITE_RECT_BUF->verts[0], &quad[8]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[1], &quad[0]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[2], &quad[4]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[3], &quad[12]);
    } else {
        SetVertexPos(&SPRITE_RECT_BUF->verts[0], &quad[0]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[1], &quad[8]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[2], &quad[12]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[3], &quad[4]);
    }

    SPRITE_RECT_BUF->verts[0].u = 0;
    SPRITE_RECT_BUF->verts[0].v = 0;
    SPRITE_RECT_BUF->verts[1].u = 0;
    SPRITE_RECT_BUF->verts[1].v = 0x400;
    SPRITE_RECT_BUF->verts[2].u = 0x400;
    SPRITE_RECT_BUF->verts[2].v = 0x400;
    SPRITE_RECT_BUF->verts[3].u = 0x400;
    SPRITE_RECT_BUF->verts[3].v = 0;

    SPRITE_RECT_BUF->base = base;
    SPRITE_RECT_BUF->flags = flagBits | ((sprite[8] >> 5) & 1);
}

void buildUIAnimSprite(UIAnimRecord* rec, TextureHeader* textures, void* mtxA, void* blockArg, u32 flagBits) {
    SpriteTextureFile* file = (SpriteTextureFile*)textures;
    f32 quad[16];
    SpriteTextureImage* rect;
    f32 x = 0.0f;
    f32 y = 0.0f;

    rect = spriteImage(file, rec->index);
    uiSpriteTexture = (u32)rect;

    quad[0] = x;
    quad[1] = y;
    quad[2] = x + (f32)rect->width;
    quad[3] = y;
    quad[4] = x;
    quad[5] = y + (f32)rect->height;
    quad[6] = quad[2];
    quad[7] = quad[5];

    AddVec2iToQuad(quad, (f32(*)[4])mtxA, (s32*)blockArg);

    SPRITE_RECT_BUF->unk7e = 0;
    *(UIAnimRecord**)(SPRITE_RECT_BUF->unk74 + 4) = rec;
    SPRITE_RECT_BUF->verts[0].color = ((s32*)blockArg)[8];
    SPRITE_RECT_BUF->verts[1].color = ((s32*)blockArg)[9];
    SPRITE_RECT_BUF->verts[2].color = ((s32*)blockArg)[10];
    SPRITE_RECT_BUF->verts[3].color = ((s32*)blockArg)[11];
    if (rec->flag80 && rec->flag40) {
        SetVertexPos(&SPRITE_RECT_BUF->verts[0], &quad[12]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[1], &quad[4]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[2], &quad[0]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[3], &quad[8]);
    } else if (rec->flag80) {
        SetVertexPos(&SPRITE_RECT_BUF->verts[0], &quad[4]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[1], &quad[12]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[2], &quad[8]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[3], &quad[0]);
    } else if (rec->flag40) {
        SetVertexPos(&SPRITE_RECT_BUF->verts[0], &quad[8]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[1], &quad[0]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[2], &quad[4]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[3], &quad[12]);
    } else {
        SetVertexPos(&SPRITE_RECT_BUF->verts[0], &quad[0]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[1], &quad[8]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[2], &quad[12]);
        SetVertexPos(&SPRITE_RECT_BUF->verts[3], &quad[4]);
    }

    SPRITE_RECT_BUF->verts[0].u = 0;
    SPRITE_RECT_BUF->verts[0].v = 0;
    SPRITE_RECT_BUF->verts[1].u = 0;
    SPRITE_RECT_BUF->verts[1].v = 1;
    SPRITE_RECT_BUF->verts[2].u = 1;
    SPRITE_RECT_BUF->verts[2].v = 1;
    SPRITE_RECT_BUF->verts[3].u = 1;
    SPRITE_RECT_BUF->verts[3].v = 0;

    SPRITE_RECT_BUF->base = (u8*)textures;
    SPRITE_RECT_BUF->flags = flagBits | rec->flag10;
}

void AddVec2iToQuad(f32* quad, Mtx mtx, s32* vec2i) {
    Mtx m;
    f32 pts[4][4];
    s32 v0 = vec2i[0];
    s32 v1 = vec2i[1];
    s32 v2 = vec2i[2];
    s32 v3 = vec2i[3];
    s32 v4 = vec2i[4];
    s32 v5 = vec2i[5];
    s32 v6 = vec2i[6];
    s32 v7 = vec2i[7];

    pts[0][0] = quad[0] + (f32)v0;
    pts[0][1] = quad[1] + (f32)v1;
    pts[0][2] = 0.0f;
    pts[1][0] = quad[2] + (f32)v2;
    pts[1][1] = quad[3] + (f32)v3;
    pts[1][2] = 0.0f;
    pts[2][0] = quad[4] + (f32)v4;
    pts[2][1] = quad[5] + (f32)v5;
    pts[2][2] = 0.0f;
    pts[3][0] = quad[6] + (f32)v6;
    pts[3][1] = quad[7] + (f32)v7;
    pts[3][2] = 0.0f;

    PSMTXCopy(mtx, m);
    PSMTXMultVec(m, (Vec*)pts[0], (Vec*)pts[0]);
    PSMTXMultVec(m, (Vec*)pts[1], (Vec*)pts[1]);
    PSMTXMultVec(m, (Vec*)pts[2], (Vec*)pts[2]);
    PSMTXMultVec(m, (Vec*)pts[3], (Vec*)pts[3]);

    quad[0] = pts[0][0];
    quad[1] = pts[0][1];
    quad[4] = pts[1][0];
    quad[5] = pts[1][1];
    quad[8] = pts[2][0];
    quad[9] = pts[2][1];
    quad[12] = pts[3][0];
    quad[13] = pts[3][1];
    quad[2] = pts[0][2];
    quad[6] = pts[1][2];
    quad[10] = pts[2][2];
    quad[14] = pts[3][2];
}
