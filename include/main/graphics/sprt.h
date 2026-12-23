#ifndef __GRAPHICS_SPRT_H_
#define __GRAPHICS_SPRT_H_

#include "mssbTypes.h"
#include "Dolphin/GX/GXEnum.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"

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

/* The vertex DrawSprite takes. */
typedef struct SpriteVertex {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u32 color;
    /* 0x10 */ u16 s;
    /* 0x12 */ u16 t;
} SpriteVertex; // size 0x14

/* setTextRenderingMode: how sprites blend with what is on screen. */
enum {
    SPRITE_BLEND_NONE,
    SPRITE_BLEND_ALPHA,
    SPRITE_BLEND_DST_ALPHA, // the background is scaled by its own alpha
    SPRITE_BLEND_SUBTRACT,
};

s32 AllocateSprite(s32 index, s32 size);

void DrawNullSprite(void* vtx, s32 count);

void renderSprite(void* vtx, void* tex, u32 sMax, u32 tMax);

void DrawSprite_TexObj(void* vtx, void* texObj);

void DrawSprite(u32 flags, void* vtx, s32 count, void* texObj, u32 width, u32 height);

void setTextRenderingMode(s32 mode);
BOOL setSpriteZMode(GXBool compareEnable, GXCompare func, GXBool updateEnable);
/* setSpriteZPreset modes. The LESS mode also saves the depth state it replaces. */
enum {
    SPRITE_Z_PRESET_NO_TEST = 0,
    SPRITE_Z_PRESET_LEQUAL = 1,
    SPRITE_Z_PRESET_LESS = 2,
};

void setSpriteScissor(s32 x, s32 y, s32 width, s32 height);
void setSpriteZPreset(int mode);

void initSpriteSystem(u8* buf, s32 size, Mtx44 proj, s32 projType, s32 count, u32* handles, u32* sizes);
void setCurrentSpriteProjection(Mtx44 m, GXProjectionType type);
void setSpriteTexCoordShift(s32 shift);
void flushSpriteLayers(void);
void selectSpriteRenderState(s32 idx);
void drawTexturedSpriteQuad(Vec* pos, u32 color, SpriteTexObj* tex);
void drawColoredSpriteFan(Vec* pos, u32* colors, s32 count);
void drawSpriteQuad(void* vtx);
void drawSpriteFan(void* vtx, s32 count);
void clearSpriteLayerZ(void);
void setSpriteAlphaTestDisabled(u8 value);
void setSpriteLayerMode(s32 index, s32 mode);

#endif // !__GRAPHICS_SPRT_H_
