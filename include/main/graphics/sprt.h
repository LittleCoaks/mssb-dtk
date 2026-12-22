#ifndef __GRAPHICS_SPRT_H_
#define __GRAPHICS_SPRT_H_

#include "mssbTypes.h"
#include "Dolphin/GX/GXEnum.h"

s32 AllocateSprite(s32 slot, s32 size);

void DrawNullSprite(void* vtx, s32 count);

void renderSprite(void* vtx, void* tex, u32 sMax, u32 tMax);

void DrawSprite_TexObj(void* vtx, void* texObj);

void DrawSprite(u32 flags, void* vtx, s32 count, void* texObj, u32 width, u32 height);

void setTextRenderingMode(s32 mode);
BOOL setSpriteZMode(GXBool compareEnable, GXCompare func, GXBool updateEnable);
void setSpriteZPreset(int mode);

#endif // !__GRAPHICS_SPRT_H_
