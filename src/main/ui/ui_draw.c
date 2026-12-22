#include <string.h>
#include "main/ui/ui_draw.h"
#include "Dolphin/stl.h"
#include "main/graphics/sprt.h"
#include "main/ui/ui_keyframe.h"
#include "main/ui/File_0x800363d8.h"
#include <math.h>

/* The sprite being drawn, a UISprite. */
u8 uiSpriteBuffer[0x90];

u8 uiDrawingWorldSpace;
f32 uiPlaneDistance;
f32 uiDesignDistance;
u32 uiSpriteTexture;

void drawSpriteQuad(void* sprite);

typedef struct UIPartHeader {
    /* 0x0 */ u16 count;
    /* 0x2 */ u16 subSize;
} UIPartHeader;

typedef struct UIPartList {
    /* 0x0 */ u32 count;
    /* 0x4 */ u32 _4;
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
    case UI_RECORD_BASE:
        next = rec + subWords * 4;
        break;
    case UI_RECORD_FULL:
        next = rec + slotWords * 4;
        break;
    case UI_RECORD_WORDS:
        next = rec + ((UILayoutDelta*)rec)->words * 4;
        break;
    case UI_RECORD_SPANS:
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
    memcpy(base, part + 8, ((UIPartHeader*)part)->subSize - 4);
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

/* What happens when an element's frame reaches the key. A loop goes back to the frame in the first
 * halfword of the payload. */
#define UI_END_RESTART 0
#define UI_END_STOP 1
#define UI_END_LOOP 2

typedef struct UITimelineKey {
    /* 0x0 */ u16 time;
    /* 0x2 */ u16 endAction;
    /* 0x4 */ u8 payload[8];
} UITimelineKey; // size 0xC

typedef struct UITimeline {
    /* 0x0 */ u16 count;
    /* 0x2 */ u16 _02;
    /* 0x4 */ UITimelineKey keys[1];
} UITimeline;

/* Fills out with the full record rec: a base copy, a whole record or the base patched by a delta. */
static inline void loadUIRecord(u8* out, UILayout* layout, u8* part, u8* rec) {
    switch (*(u16*)rec & 0x7FFF) {
    case UI_RECORD_BASE:
        memset(out, 0, layout->recordWords * 4);
        memcpy(out, part + 4, ((UIPartHeader*)part)->subSize);
        break;
    case UI_RECORD_FULL:
        memcpy(out, rec, layout->recordWords * 4);
        break;
    case UI_RECORD_WORDS:
        applyLayoutWords(rec, initLayoutDelta(out, layout->recordWords * 4, part, rec));
        break;
    case UI_RECORD_SPANS:
        applyLayoutSpans(rec, initLayoutDelta(out, layout->recordWords * 4, part, rec));
        break;
    }
}

/* Bit 15 of a record's type word: the records after it, up to the next record without the bit,
 * belong to the same frame. */
typedef struct UIRecordFlags {
    u8 chained : 1;
} UIRecordFlags;

/* The sprite handed to the draw callback, which returns whether to draw it as well. */
typedef struct UISprite {
    /* 0x00 */ union {
        SpriteVertex verts[4];
        struct {
            /* 0x00 */ Mtx mtx;
            /* 0x30 */ u8 _30[0x10];
            /* 0x40 */ f32 edgeRadius;
            /* 0x44 */ f32 radius;
            /* 0x48 */ u32 colors[2];
            /* 0x50 */ s16 pivotX;
            /* 0x52 */ s16 pivotY;
            /* 0x54 */ u8 segments;
            /* 0x55 */ u8 arcSegments;
        } disc;
    } u;
    /* 0x58 */ u8 _58[0xC];
    /* 0x64 */ Mtx* attachMtx; // with attachColor and attachPath, for attachCallback
    /* 0x68 */ u32 attachColor;
    /* 0x6C */ s16* attachPath; // {element index, part index}
    /* 0x70 */ TextureHeader* textures; // NULL for a disc
    /* 0x74 */ u8 _74[0x4];
    /* 0x78 */ UIAnimRecord* animRecord; // set by the UIAnimRecord layouts only
    /* 0x7C */ u16 flags;
    /* 0x7E */ u8 isDisc;
    /* 0x7F */ u8 _7F;
    /* 0x80 */ u8 _80[0x4];
    /* 0x84 */ u32 (*drawCallback)(struct UISprite* sprite); // nothing sets it
    /* 0x88 */ void (*attachCallback)(u8* sprite, Mtx mtx);
    /* 0x8C */ u8 _8C[0x4];
} UISprite; // size 0x90

#define UI_SPRITE ((UISprite*)uiSpriteBuffer)

int runUIElementAttachCallbacks(u32* frame, struct UILayout* layout, int elementIndex, Mtx mtx, u32 flagBits, u32 tint,
                             u32* keyPayload, s16* path) {
    UIPartList* elem;
    UITimelineKey* key;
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
    u32 childPayload;
    u32 result;
    u32 curTime;
    UIPartHeader* part;
    s32 remaining;
    u8* rec;
    s32 i;
    UITimeline* keys;
    u8* base;
    s32 n;
    u8* val;
    UILayoutSpan* span;
    u32* values;
    u16* indices;

    if (path != NULL) {
        path[0] = elementIndex;
    }

    elem = ((UIPointerTable*)layout->elementTable)->entries[elementIndex];
    frameVal = *frame;
    result = 0;
    keys = (UITimeline*)elem->parts[0];
    elementIndex = elem->count & 0x7FFFFFFF;
    i = keys->count;
    key = &keys->keys[i];
    *keyPayload = 0;

    /* The first part is the element's timeline, searched from its last key. */
    for (; i != 0; i--) {
        key--;
        if (frameVal >= (u32)key->time << 16) {
            *keyPayload = (u32)key->payload;
            result = key->endAction + 1;
            if (key->endAction == UI_END_RESTART) {
                frameVal %= (u32)key->time << 16;
            } else if (key->endAction == UI_END_LOOP) {
                u32 loopStart = (u32)*(u16*)*keyPayload << 16;

                frameVal = loopStart + (frameVal - loopStart) % (((u32)key->time << 16) - loopStart);
            }
            *frame = frameVal;
            break;
        }
    }

    elementIndex--;
    partPtr = &elem->parts[elementIndex];
    UI_SPRITE->_7F = 0;
    if (path != NULL) {
        path[1] = 0;
    }

    /* The other parts are drawn from the last one down to the second. */
    do {
        part = *partPtr--;
        rec = sel[1] = (u8*)(part + 1);
        remaining = part->count;

        while (remaining-- != 0) {
            u16 time = ((UIKeyframe*)rec)->time;

            sel[0] = rec;
            curTime = time;
            if (frameVal < time << 16) {
                sel[1] = rec;
                rec = advanceUIRecord(rec, (u32)part->subSize >> 2, layout->recordWords);
            } else {
                if (((UIRecordFlags*)rec)->chained) {
                    for (; remaining != 0; remaining--) {
                        rec = advanceUIRecord(rec, (u32)part->subSize >> 2, layout->recordWords);
                        if (((remaining != 1) & ((UIRecordFlags*)rec)->chained) == 0) {
                            curTime = ((UIKeyframe*)rec)->time;
                        }
                    }
                }

                for (i = 0; i < 2; i++) {
                    switch (*(u16*)sel[i] & 0x7FFF) {
                    case UI_RECORD_BASE:
                        memset(&frames[i], 0, layout->recordWords * 4);
                        memcpy(&frames[i], part + 1, part->subSize);
                        break;
                    case UI_RECORD_FULL:
                        memcpy(&frames[i], sel[i], layout->recordWords * 4);
                        break;
                    case UI_RECORD_WORDS:
                        memset(&frames[i], 0, layout->recordWords * 4);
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
                    case UI_RECORD_SPANS:
                        memset(&frames[i], 0, layout->recordWords * 4);
                        keys = (UITimeline*)((u8*)&frames[i] + 4);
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
                if (frames[1].mode == UI_KEYFRAME_NONE) {
                    to = from;
                } else {
                    to = &frames[1];
                }
                if (frames[0].mode != UI_KEYFRAME_NONE) {
                    f32 t = 1.0f;
                    u32 num = frameVal - ((u32)frames[0].time << 16);
                    u32 den = ((u32)to->time - frames[0].time) << 16;

                    if (num < den) {
                        t = (f32)num / (f32)den;
                    }
                    if (frames[0].onPath) {
                        uiPathPointAt(pathPos, t, from, to);
                    }
                    flagBits |= blendUIKeyframes(m1, &block, from, to, pathPos, t, to->z);
                    PSMTXConcat(mtx, m1, m1);
                    modulateColors(&block, tint);

                    switch (frames[0].mode) {
                    case UI_KEYFRAME_QUAD:
                    case UI_KEYFRAME_ELEMENT:
                    case UI_KEYFRAME_SPRITE:
                    case 5:
                    case 6:
                    case 7:
                        if (path != NULL) {
                            void (*cb)(u8*, Mtx) = UI_SPRITE->attachCallback;

                            if (cb != NULL) {
                                UI_SPRITE->attachPath = path;
                                UI_SPRITE->attachMtx = &m1;
                                UI_SPRITE->attachColor = block.colors[0].rgba;
                                cb(uiSpriteBuffer, m1);
                            }
                        }
                        if (frames[0].mode == UI_KEYFRAME_ELEMENT) {
                            childFrame = frameVal - (curTime << 16);
                            runUIElementAttachCallbacks(&childFrame, layout, frames[0].textureIndex, m1, flagBits,
                                                     block.colors[0].rgba, &childPayload, path + 2);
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


typedef struct UIMtx {
    Mtx m;
} UIMtx;

const Mtx zeroMtx = {0};

void drawUIDisc(UIKeyframe* key, Mtx mtx, UIDrawBlock* block);
void drawUIRing(UIKeyframe* key, Mtx mtx, UIDrawBlock* block);
void setSpriteAlphaTestDisabled(u8 flag);
void clearSpriteLayerZ(void);

s32 drawUIKeyframeElement(u32* frame, UILayout* layout, int elementIndex, Mtx mtx, u32 flagBits, u32 tint, u32* keyPayload,
                       TextureHeader* textures) {
    UIPartList* elem;
    UITimelineKey* key;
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
    u32 childPayload;
    u32 result;
    u32 curTime;
    UIPartHeader* part;
    s32 i;
    UITimeline* keys;
    s32 remaining;
    u8* rec;
    u8* val;
    UILayoutSpan* span;
    u8* base;
    s32 n;
    u32* values;
    u16* indices;
    s32* corners;

    elem = ((UIPointerTable*)layout->elementTable)->entries[elementIndex];
    frameVal = *frame;
    result = 0;
    keys = (UITimeline*)elem->parts[0];
    elementIndex = elem->count & 0x7FFFFFFF;
    i = keys->count;
    key = &keys->keys[i];
    *keyPayload = 0;

    /* The first part is the element's timeline, searched from its last key. */
    for (; i != 0; i--) {
        key--;
        if (frameVal >= (u32)key->time << 16) {
            *keyPayload = (u32)key->payload;
            result = key->endAction + 1;
            if (key->endAction == UI_END_RESTART) {
                frameVal %= (u32)key->time << 16;
            } else if (key->endAction == UI_END_LOOP) {
                u32 loopStart = (u32)*(u16*)*keyPayload << 16;

                frameVal = loopStart + (frameVal - loopStart) % (((u32)key->time << 16) - loopStart);
            }
            *frame = frameVal;
            break;
        }
    }

    elementIndex--;
    partPtr = &elem->parts[elementIndex];
    UI_SPRITE->_7F = 0;
    corners = (s32*)block.corners;

    /* The other parts are drawn from the last one down to the second. */
    do {
        part = *partPtr--;
        rec = sel[1] = (u8*)(part + 1);
        remaining = part->count;

        while (remaining-- != 0) {
            u16 time = ((UIKeyframe*)rec)->time;

            sel[0] = rec;
            curTime = time;
            if (frameVal < time << 16) {
                sel[1] = rec;
                rec = advanceUIRecord(rec, (u32)part->subSize >> 2, layout->recordWords);
            } else {
                if (((UIRecordFlags*)rec)->chained) {
                    for (; remaining != 0; remaining--) {
                        rec = advanceUIRecord(rec, (u32)part->subSize >> 2, layout->recordWords);
                        if (((remaining != 1) & ((UIRecordFlags*)rec)->chained) == 0) {
                            curTime = ((UIKeyframe*)rec)->time;
                        }
                    }
                }

                for (i = 0; i < 2; i++) {
                    switch (*(u16*)sel[i] & 0x7FFF) {
                    case UI_RECORD_BASE:
                        memset(&frames[i], 0, layout->recordWords * 4);
                        memcpy(&frames[i], part + 1, part->subSize);
                        break;
                    case UI_RECORD_FULL:
                        memcpy(&frames[i], sel[i], layout->recordWords * 4);
                        break;
                    case UI_RECORD_WORDS:
                        memset(&frames[i], 0, layout->recordWords * 4);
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
                    case UI_RECORD_SPANS:
                        memset(&frames[i], 0, layout->recordWords * 4);
                        keys = (UITimeline*)((u8*)&frames[i] + 4);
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
                if (frames[1].mode == UI_KEYFRAME_NONE) {
                    to = from;
                } else {
                    to = &frames[1];
                }
                if (frames[0].mode != UI_KEYFRAME_NONE) {
                    f32 t = 1.0f;
                    u32 num = frameVal - ((u32)frames[0].time << 16);
                    u32 den = ((u32)to->time - frames[0].time) << 16;

                    if (num < den) {
                        t = (f32)num / (f32)den;
                    }
                    if (frames[0].onPath) {
                        uiPathPointAt(pathPos, t, from, to);
                    }
                    flagBits |= blendUIKeyframes(m1, &block, from, to, pathPos, t, to->z);
                    PSMTXConcat(mtx, m1, m1);

                    if (frames[0].clearFirst) {
                        clearSpriteLayerZ();
                    }
                    setSpriteAlphaTestDisabled(frames[0].noAlphaTest);
                    if (frames[0].noAlphaTest) {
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

                    modulateColors(&block, tint);

                    if (frames[0].mode != UI_KEYFRAME_ELEMENT) {
                        switch (frames[0].renderMode) {
                        case 0:
                            setTextRenderingMode(SPRITE_BLEND_ALPHA);
                            if (frames[0].mode != UI_KEYFRAME_ELEMENT && frames[0].clearFirst) {
                                clearSpriteLayerZ();
                            }
                            break;
                        case 1:
                            setTextRenderingMode(SPRITE_BLEND_DST_ALPHA);
                            break;
                        case 2:
                            setTextRenderingMode(SPRITE_BLEND_SUBTRACT);
                            break;
                        }
                    }

                    switch (frames[0].mode) {
                    case UI_KEYFRAME_QUAD: {
                        quad[0] = 0.0f;
                        quad[1] = 0.0f;
                        quad[6] = 256.0f;
                        quad[7] = 256.0f;
                        quad[2] = 256.0f;
                        quad[3] = 0.0f;
                        quad[4] = 0.0f;
                        quad[5] = 256.0f;
                        AddVec2iToQuad(quad, m1, corners);

                        UI_SPRITE->isDisc = 0;
                        UI_SPRITE->u.verts[0].pos.x = quad[0];
                        UI_SPRITE->u.verts[0].pos.y = quad[1];
                        UI_SPRITE->u.verts[0].pos.z = quad[2];
                        UI_SPRITE->u.verts[1].pos.x = quad[4];
                        UI_SPRITE->u.verts[1].pos.y = quad[5];
                        UI_SPRITE->u.verts[1].pos.z = quad[6];
                        UI_SPRITE->u.verts[2].pos.x = quad[12];
                        UI_SPRITE->u.verts[2].pos.y = quad[13];
                        UI_SPRITE->u.verts[2].pos.z = quad[14];
                        UI_SPRITE->u.verts[3].pos.x = quad[8];
                        UI_SPRITE->u.verts[3].pos.y = quad[9];
                        UI_SPRITE->u.verts[3].pos.z = quad[10];
                        UI_SPRITE->flags = flagBits | frames[0].flag20;
                        UI_SPRITE->u.verts[0].color = block.colors[0].rgba;
                        UI_SPRITE->u.verts[1].color = block.colors[3].rgba;
                        UI_SPRITE->u.verts[2].color = block.colors[2].rgba;
                        UI_SPRITE->u.verts[3].color = block.colors[1].rgba;
                        drawIt = 1;
                        if (frames[0].useCallback && UI_SPRITE->drawCallback != NULL) {
                            drawIt = UI_SPRITE->drawCallback(UI_SPRITE);
                        }
                        if (drawIt != 0) {
                            drawSpriteQuad(uiSpriteBuffer);
                        }
                        break;
                    }
                    case UI_KEYFRAME_DISC: {
                        drawIt = 1;
                        if (frames[0].useCallback && UI_SPRITE->drawCallback != NULL) {
                            UI_SPRITE->textures = NULL;
                            UI_SPRITE->flags = 1;
                            UI_SPRITE->isDisc = 1;
                            memcpy(UI_SPRITE, m1, sizeof(Mtx));
                            UI_SPRITE->u.disc.colors[0] = block.colors[0].rgba;
                            UI_SPRITE->u.disc.colors[1] = block.colors[1].rgba;
                            UI_SPRITE->u.disc.pivotX = frames[0].pivot.x;
                            UI_SPRITE->u.disc.pivotY = frames[0].pivot.y;
                            UI_SPRITE->u.disc.edgeRadius = 128.0f;
                            UI_SPRITE->u.disc.radius = block.discRadius;
                            UI_SPRITE->u.disc.segments = block.discSegments;
                            UI_SPRITE->u.disc.arcSegments = block.discArcSegments;
                            drawIt = UI_SPRITE->drawCallback(UI_SPRITE);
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
                        SetSpriteRect(from, textures, m1, corners, flagBits);
                        drawIt = 1;
                        if (frames[0].useCallback && UI_SPRITE->drawCallback != NULL) {
                            drawIt = UI_SPRITE->drawCallback(UI_SPRITE);
                        }
                        if (drawIt != 0) {
                            DrawSprite_TexObj(uiSpriteBuffer, (void*)uiSpriteTexture);
                        }
                        break;
                    case 3:
                        drawIt = frameVal - (curTime << 16);
                        drawUIKeyframeElement(&drawIt, layout, frames[0].textureIndex, m1, flagBits, block.colors[0].rgba,
                                           &childPayload, textures);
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
    for (i = 0; i < ((UIPartHeader*)part)->count; i++) {
        switch (*(u16*)rec & 0x7FFF) {
        case UI_RECORD_BASE:
            if (((UIPartHeader*)part)->subSize < offset + size && ((UIPartHeader*)part)->subSize - offset == 0) {
                break;
            }
        case UI_RECORD_FULL:
            memcpy(rec + offset, src, size);
            break;
        case UI_RECORD_WORDS: {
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
        case UI_RECORD_SPANS: {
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
        rec = advanceUIRecord(rec, (u32)((UIPartHeader*)part)->subSize >> 2, layout->recordWords);
    }
}

u32 getUIPartRecord(void* layoutArg, u32 elementIndex, u32 partIndex, int frame, LayoutFrameInfo* outArg) {
    UILayout* layout = (UILayout*)layoutArg;
    u8* elem = ((UIPointerTable*)layout->elementTable)->entries[elementIndex];
    u8* part;
    u8* rec;
    u32 bytes;
    s32 remaining;
    u8* out;

    if (partIndex >= (*(u32*)elem & 0x7FFFFFFF) - 1) {
        return 0;
    }
    part = *(u8**)(elem + (partIndex + 1) * 4 + 8); // ->entries[partIndex + 1] does not match
    remaining = ((UIPartHeader*)part)->count - frame;
    if (remaining <= 0) {
        return 0;
    }

    rec = part + 4;
    /* The first record describes the last frame. */
    while (--remaining != 0) {
        rec = advanceUIRecord(rec, (u32)((UIPartHeader*)part)->subSize >> 2, layout->recordWords);
    }

    bytes = layout->recordWords * 4;
    out = (u8*)outArg;
    switch (*(u16*)rec & 0x7FFF) {
    case UI_RECORD_BASE:
        memset(out, 0, bytes);
        memcpy(out, part + 4, ((UIPartHeader*)part)->subSize);
        break;
    case UI_RECORD_FULL:
        memcpy(out, rec, bytes);
        break;
    case UI_RECORD_WORDS:
        applyLayoutWords(rec, initLayoutDelta(out, bytes, part, rec));
        break;
    case UI_RECORD_SPANS:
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

s32 drawUIAnimElement(u32* frame, struct UILayout* layout, int elementIndex, Mtx mtx, u32 flagBits, u32 tint,
                            u32* keyPayload, TextureHeader* textures) {
    UIPartList* elem;
    UITimeline* keys;
    UITimelineKey* key;
    UIPartHeader** partPtr;
    UIPartHeader* part;
    UIAnimRecord* rec;
    UIAnimRecord* next;
    UIDrawBlock block;
    Mtx m1;
    Vec2f pathPos[2];
    u32 frameVal;
    u32 drawIt;
    u32 childPayload;
    u32 result;
    UIColorTable* colorTable;
    u32 curTime;
    s32 i;
    s32 remaining;
    s32 idx;

    elem = ((UIPointerTable*)layout->elementTable)->entries[elementIndex];
    frameVal = *frame;
    result = 0;
    keys = (UITimeline*)elem->parts[0];
    elementIndex = elem->count;
    i = keys->count;
    key = &keys->keys[i];
    colorTable = layout->colorTable;
    *keyPayload = 0;

    /* The first part is the element's timeline, searched from its last key. */
    for (; i != 0; i--) {
        key--;
        if (frameVal >= (u32)key->time << 16) {
            *keyPayload = (u32)key->payload;
            result = key->endAction + 1;
            if (key->endAction == UI_END_RESTART) {
                frameVal %= (u32)key->time << 16;
            } else if (key->endAction == UI_END_LOOP) {
                u32 loopStart = (u32)*(u16*)*keyPayload << 16;

                frameVal = loopStart + (frameVal - loopStart) % (((u32)key->time << 16) - loopStart);
            }
            *frame = frameVal;
            break;
        }
    }

    elementIndex--;
    partPtr = &elem->parts[elementIndex];
    UI_SPRITE->_7F = 0;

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
                if (rec->chained) {
                    UIAnimRecord* p = rec;

                    for (; remaining != 0; remaining--) {
                        p--;
                        if (((remaining != 1) & p->chained) == 0) {
                            curTime = p->time;
                        }
                    }
                }

                if (next->drawOp == UI_DRAW_NONE) {
                    next = rec;
                }
                if (rec->drawOp != UI_DRAW_NONE) {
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

                    flagBits |= blendUIAnimKeyframes(m1, &block, rec, next, colorTable, pathPos, t);
                    PSMTXConcat(mtx, m1, m1);

                    modulateColors(&block, tint);

                    switch (rec->renderMode) {
                    case 0:
                        setTextRenderingMode(SPRITE_BLEND_ALPHA);
                        break;
                    case 1:
                        setTextRenderingMode(SPRITE_BLEND_DST_ALPHA);
                        break;
                    case 2:
                        setTextRenderingMode(SPRITE_BLEND_SUBTRACT);
                        break;
                    }

                    switch (rec->drawOp) {
                    case UI_DRAW_QUAD:
                    case UI_DRAW_QUAD_CORNER_COLORS:
                        buildUIAnimQuad(rec, m1, &block, flagBits);
                        drawIt = 1;
                        if (UI_SPRITE->drawCallback != NULL && rec->useCallback) {
                            drawIt = UI_SPRITE->drawCallback(UI_SPRITE);
                        }
                        if (drawIt != 0) {
                            drawSpriteQuad(uiSpriteBuffer);
                        }
                        break;
                    case UI_DRAW_DISC:
                        drawIt = 1;
                        if (UI_SPRITE->drawCallback != NULL && rec->useCallback) {
                            UI_SPRITE->animRecord = rec;
                            UI_SPRITE->textures = NULL;
                            UI_SPRITE->flags = 1;
                            UI_SPRITE->isDisc = 1;
                            memcpy(UI_SPRITE, m1, sizeof(Mtx));
                            UI_SPRITE->u.disc.colors[0] = block.colors[0].rgba;
                            UI_SPRITE->u.disc.colors[1] = block.colors[1].rgba;
                            UI_SPRITE->u.disc.pivotX = rec->pivot.x;
                            UI_SPRITE->u.disc.pivotY = rec->pivot.y;
                            UI_SPRITE->u.disc.edgeRadius = 128.0f;
                            UI_SPRITE->u.disc.radius = block.discRadius;

                            UI_SPRITE->u.disc.segments = block.discSegments;
                            UI_SPRITE->u.disc.arcSegments = block.discArcSegments;
                            drawIt = UI_SPRITE->drawCallback(UI_SPRITE);
                        }
                        if (drawIt != 0) {
                            if (0.0f == block.discRadius) {
                                drawUIAnimDisc(rec, m1, &block);
                            } else {
                                drawUIAnimRing(rec, m1, &block);
                            }
                        }
                        break;
                    case UI_DRAW_SPRITE:
                        buildUIAnimSprite(rec, textures, m1, &block, flagBits);
                        drawIt = 1;
                        if (UI_SPRITE->drawCallback != NULL && rec->useCallback) {
                            drawIt = UI_SPRITE->drawCallback(UI_SPRITE);
                        }
                        if (drawIt != 0) {
                            DrawSprite_TexObj(uiSpriteBuffer, (void*)uiSpriteTexture);
                        }
                        break;
                    case UI_DRAW_ELEMENT:
                        drawIt = frameVal - (curTime << 16);
                        drawUIAnimElement(&drawIt, layout, rec->index, m1, flagBits, block.colors[0].rgba,
                                                &childPayload, textures);
                        break;
                    }
                }
                break;
            }
        }
    } while (--elementIndex != 0);

    return result;
}

s32 drawUIElement(u32* frame, UILayout* layout, int elementIndex, Mtx mtx, u32 flagBits, u32 tint, u32* keyPayload,
                    TextureHeader* textures) {
    s16 path[60];

    if (layout->format == UI_LAYOUT_ANIM_RECORDS) {
        return drawUIAnimElement(frame, layout, elementIndex, mtx, flagBits, tint, keyPayload, textures);
    } else if (((UIPointerTable*)((UIPointerTable*)layout->elementTable)->entries[elementIndex])->count & 0x80000000) {
        path[0] = -1;
        path[1] = 0;
        return runUIElementAttachCallbacks(frame, layout, elementIndex, mtx, flagBits, tint, keyPayload, &path[2]);
    } else {
        return drawUIKeyframeElement(frame, layout, elementIndex, mtx, flagBits, tint, keyPayload, textures);
    }
}

static void SetVertexPos(SpriteVertex* vtx, const f32* corner) {
    vtx->pos.x = corner[0];
    vtx->pos.y = corner[1];
    vtx->pos.z = corner[2];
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

    if (key->u.disc.arcOnly) {
        if (block->discArcSegments == 0) {
            return;
        }
    }

    zOffset = key->discZ;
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

    if (!key->u.disc.arcOnly) {
        sample = block->discSegments;
        inner[sample][0] = inner[0][0];
        inner[sample][1] = inner[0][1];
        inner[sample][2] = inner[0][2];
        outer[sample][0] = outer[0][0];
        outer[sample][1] = outer[0][1];
        outer[sample][2] = outer[0][2];
    }

    if (key->u.disc.arcOnly) {
        columns = (block->discArcSegments + 1) * 2;
    } else {
        columns = (block->discSegments + 1) * 2;
    }
    memset(verts, 0, sizeof(verts));
    for (vertex = 0, point = 0; vertex < columns; vertex += 2, point++) {
        for (axis = 0; axis < 3; axis++) {
            (&verts[vertex].pos.x)[axis] = outer[point][axis];
            (&verts[vertex + 1].pos.x)[axis] = inner[point][axis];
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

    if (rec->u.disc.arcOnly) {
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

    if (!rec->u.disc.arcOnly) {
        sample = block->discSegments;
        inner[sample][0] = inner[0][0];
        inner[sample][1] = inner[0][1];
        inner[sample][2] = inner[0][2];
        outer[sample][0] = outer[0][0];
        outer[sample][1] = outer[0][1];
        outer[sample][2] = outer[0][2];
    }

    if (rec->u.disc.arcOnly) {
        columns = (block->discArcSegments + 1) * 2;
    } else {
        columns = (block->discSegments + 1) * 2;
    }
    for (vertex = 0, point = 0; vertex < columns; vertex += 2, point++) {
        for (axis = 0; axis < 3; axis++) {
            (&verts[vertex].pos.x)[axis] = outer[point][axis];
            (&verts[vertex + 1].pos.x)[axis] = inner[point][axis];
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

    if (key->u.disc.arcOnly) {
        if (block->discArcSegments == 0) {
            return;
        }
    }

    center.x = 128.0f;
    center.y = 128.0f;
    center.z = key->discZ;
    PSMTXMultVec(mtx, &center, &verts[0].pos);
    verts[0].color = block->colors[0].rgba;
    p.x = 128.0f + center.x;
    p.y = center.y;
    p.z = key->z + key->discZ;
    PSMTXMultVec(mtx, &p, &verts[1].pos);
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
        p.z = key->discZ;
        PSMTXMultVec(mtx, &p, &verts[j].pos);
        verts[j].color = block->colors[1].rgba;
        j++;
    } while (--segments != 0);

    if (block->discArcSegments == 0) {
        verts[block->discSegments + 1].pos.x = verts[1].pos.x;
        verts[block->discSegments + 1].pos.y = verts[1].pos.y;
        verts[block->discSegments + 1].pos.z = verts[1].pos.z;
        verts[block->discSegments + 1].color = block->colors[1].rgba;
    }
    drawSpriteFan(verts, count);
}

void drawColoredSpriteFan(Vec* pts, u32* colors, s32 count);

typedef struct Vec3i {
    s32 x, y, z;
} Vec3i;

/* Transforms a point by a matrix and rounds each result toward zero. src->z scales the
 * translation column. */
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

    if (rec->u.disc.arcOnly) {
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
    // BUG: center.z and pt.z are never set, and MultVecRound scales the translation by them.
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
    UISprite* buf;

    quad[0] = 0.0f;
    quad[1] = 0.0f;
    quad[6] = 256.0f;
    quad[7] = 256.0f;
    quad[2] = 256.0f;
    quad[3] = 0.0f;
    quad[4] = 0.0f;
    quad[5] = 256.0f;
    AddVec2iToQuad(quad, mtx, (s32*)block->corners);

    buf = UI_SPRITE;
    buf->isDisc = 0;
    buf->animRecord = rec;
    buf->u.verts[0].color = block->colors[0].rgba;
    SetVertexPos(&buf->u.verts[0], &quad[0]);
    SetVertexPos(&buf->u.verts[1], &quad[4]);
    SetVertexPos(&buf->u.verts[2], &quad[12]);
    SetVertexPos(&buf->u.verts[3], &quad[8]);
    buf->flags = rec->flag10 | (flagBits | (rec->drawOp == UI_DRAW_QUAD_CORNER_COLORS));
    if (buf->flags != 0) {
        buf->u.verts[1].color = block->colors[3].rgba;
        buf->u.verts[2].color = block->colors[2].rgba;
        buf->u.verts[3].color = block->colors[1].rgba;
    } else {
        buf->u.verts[1].color = block->colors[0].rgba;
        buf->u.verts[2].color = block->colors[0].rgba;
        buf->u.verts[3].color = block->colors[0].rgba;
    }
}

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

void SetSpriteRect(UIKeyframe* key, TextureHeader* textures, Mtx mtx, s32* corners, u32 flagBits) {
    SpriteTextureFile* file = (SpriteTextureFile*)textures;
    f32 quad[16];
    SpriteTextureImage* rect;
    f32 x = 0.0f;
    f32 y = 0.0f;

    rect = spriteImage(file, key->textureIndex);
    uiSpriteTexture = (u32)rect;

    quad[0] = x;
    quad[1] = y;
    quad[2] = x + (f32)rect->width;
    quad[3] = y;
    quad[4] = x;
    quad[5] = y + (f32)rect->height;
    quad[6] = quad[2];
    quad[7] = quad[5];

    AddVec2iToQuad(quad, mtx, corners);

    UI_SPRITE->isDisc = 0;
    UI_SPRITE->u.verts[0].color = corners[8];
    UI_SPRITE->u.verts[1].color = corners[9];
    UI_SPRITE->u.verts[2].color = corners[10];
    UI_SPRITE->u.verts[3].color = corners[11];
    if (key->flipX && key->flipY) {
        SetVertexPos(&UI_SPRITE->u.verts[0], &quad[12]);
        SetVertexPos(&UI_SPRITE->u.verts[1], &quad[4]);
        SetVertexPos(&UI_SPRITE->u.verts[2], &quad[0]);
        SetVertexPos(&UI_SPRITE->u.verts[3], &quad[8]);
    } else if (key->flipX) {
        SetVertexPos(&UI_SPRITE->u.verts[0], &quad[4]);
        SetVertexPos(&UI_SPRITE->u.verts[1], &quad[12]);
        SetVertexPos(&UI_SPRITE->u.verts[2], &quad[8]);
        SetVertexPos(&UI_SPRITE->u.verts[3], &quad[0]);
    } else if (key->flipY) {
        SetVertexPos(&UI_SPRITE->u.verts[0], &quad[8]);
        SetVertexPos(&UI_SPRITE->u.verts[1], &quad[0]);
        SetVertexPos(&UI_SPRITE->u.verts[2], &quad[4]);
        SetVertexPos(&UI_SPRITE->u.verts[3], &quad[12]);
    } else {
        SetVertexPos(&UI_SPRITE->u.verts[0], &quad[0]);
        SetVertexPos(&UI_SPRITE->u.verts[1], &quad[8]);
        SetVertexPos(&UI_SPRITE->u.verts[2], &quad[12]);
        SetVertexPos(&UI_SPRITE->u.verts[3], &quad[4]);
    }

    UI_SPRITE->u.verts[0].s = 0;
    UI_SPRITE->u.verts[0].t = 0;
    UI_SPRITE->u.verts[1].s = 0;
    UI_SPRITE->u.verts[1].t = 0x400;
    UI_SPRITE->u.verts[2].s = 0x400;
    UI_SPRITE->u.verts[2].t = 0x400;
    UI_SPRITE->u.verts[3].s = 0x400;
    UI_SPRITE->u.verts[3].t = 0;

    UI_SPRITE->textures = textures;
    UI_SPRITE->flags = flagBits | key->flag20;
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

    UI_SPRITE->isDisc = 0;
    UI_SPRITE->animRecord = rec;
    UI_SPRITE->u.verts[0].color = ((s32*)blockArg)[8];
    UI_SPRITE->u.verts[1].color = ((s32*)blockArg)[9];
    UI_SPRITE->u.verts[2].color = ((s32*)blockArg)[10];
    UI_SPRITE->u.verts[3].color = ((s32*)blockArg)[11];
    if (rec->flipX && rec->flipY) {
        SetVertexPos(&UI_SPRITE->u.verts[0], &quad[12]);
        SetVertexPos(&UI_SPRITE->u.verts[1], &quad[4]);
        SetVertexPos(&UI_SPRITE->u.verts[2], &quad[0]);
        SetVertexPos(&UI_SPRITE->u.verts[3], &quad[8]);
    } else if (rec->flipX) {
        SetVertexPos(&UI_SPRITE->u.verts[0], &quad[4]);
        SetVertexPos(&UI_SPRITE->u.verts[1], &quad[12]);
        SetVertexPos(&UI_SPRITE->u.verts[2], &quad[8]);
        SetVertexPos(&UI_SPRITE->u.verts[3], &quad[0]);
    } else if (rec->flipY) {
        SetVertexPos(&UI_SPRITE->u.verts[0], &quad[8]);
        SetVertexPos(&UI_SPRITE->u.verts[1], &quad[0]);
        SetVertexPos(&UI_SPRITE->u.verts[2], &quad[4]);
        SetVertexPos(&UI_SPRITE->u.verts[3], &quad[12]);
    } else {
        SetVertexPos(&UI_SPRITE->u.verts[0], &quad[0]);
        SetVertexPos(&UI_SPRITE->u.verts[1], &quad[8]);
        SetVertexPos(&UI_SPRITE->u.verts[2], &quad[12]);
        SetVertexPos(&UI_SPRITE->u.verts[3], &quad[4]);
    }

    UI_SPRITE->u.verts[0].s = 0;
    UI_SPRITE->u.verts[0].t = 0;
    UI_SPRITE->u.verts[1].s = 0;
    UI_SPRITE->u.verts[1].t = 1;
    UI_SPRITE->u.verts[2].s = 1;
    UI_SPRITE->u.verts[2].t = 1;
    UI_SPRITE->u.verts[3].s = 1;
    UI_SPRITE->u.verts[3].t = 0;

    UI_SPRITE->textures = textures;
    UI_SPRITE->flags = flagBits | rec->flag10;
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
