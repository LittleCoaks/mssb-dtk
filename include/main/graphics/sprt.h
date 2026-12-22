#ifndef __GRAPHICS_SPRT_H_
#define __GRAPHICS_SPRT_H_

#include "mssbTypes.h"
#include "Dolphin/GX/GXEnum.h"
#include "Dolphin/mtx.h"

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

#endif // !__GRAPHICS_SPRT_H_
