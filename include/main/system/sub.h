#ifndef __SYSTEM_SUB_H_
#define __SYSTEM_SUB_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"
#include "main/graphics/camera_projection.h"

/* The part of a TextureRecord after its 4-byte index header; texture palettes
 * hand out pointers to this (TextureRecord.pixels onwards). */
typedef struct TextureBody {
    /* 0x00 */ void* pixels;
    /* 0x04 */ void* tlut;
    /* 0x08 */ u16 height;
    /* 0x0A */ u16 width;
    /* 0x0C */ u8 wrapS;
    /* 0x0D */ u8 wrapT;
    /* 0x0E */ u8 minFilter;
    /* 0x0F */ u8 magFilter;
    /* 0x10 */ f32 lodBias;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 minLOD;
    /* 0x16 */ u8 maxLOD;
    /* 0x17 */ u8 gxFormat;
    /* 0x18 */ u16 tlutEntries;
    /* 0x1A */ u8 tlutFormat;
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ u16 redirectIndex; // the texture to draw when this one is asked for (the index of the TextureRecord after it)
    /* 0x1E */ u16 unk1E;
} TextureBody; // size 0x20

/* Ring buffer of points. Pushes write at head; reads walk from head (newest)
 * back towards tail (oldest). */
typedef struct VecRing {
    /* 0x00 */ Vec* buffer;
    /* 0x04 */ s32 capacity;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 head;
    /* 0x10 */ s32 tail;
    /* 0x14 */ s32 cursor;
    /* 0x18 */ s32 advance; // 0 until the first push, so it lands on index 0
} VecRing;

struct CharacterModel;

extern TextureBody nullTex;

BOOL vecRingPeekTail(VecRing* ring, Vec* out);
BOOL vecRingPrev(VecRing* ring, Vec* out);
BOOL vecRingPeekHead(VecRing* ring, Vec* out);
void vecRingPush(VecRing* ring, Vec* point);
void vecRingInit(VecRing* ring, Vec* buffer, s32 capacity);

void gOz_GXSetTexture(GXTevMode mode, int texCoordFrac, BOOL useNormals);
void getProjectionVector(Mtx44 mtx, f32* projection, GXProjectionType type);
void SetDisplayStateTexture(TextureBody* texture, int texMap, int tlutName);
void projectPointsToScreen(camera_803c639c_s* camera, Mtx view, Vec* src, f32* dst, int count, int flipY);
void insertionSort(int (*compare)(const void*, const void*), void* src, void* dst, int size, int count);
int getTiledTexelOffset(int x, int y, int width, int bytesPerPixel);
BOOL isStarMissionComplete(int charID, int mission);
u32 multBottomBits_asFloat(u32 value, u32 scale);
u32 byteWiseMultiply(u32 scale, u32 color);
int LERPToNewRange_Float(int value, int inMin, int inMax, int outMin, int outMax);
f32 LinearInterpolateToNewRange(f32 value, f32 prevMin, f32 prevMax, f32 nextMin, f32 nextMax);
BOOL isCharacterUnlocked(int charID);
int getHandMorphTarget(struct CharacterModel* obj, int arm);

int copyTextureRect(TextureBody* src, TextureBody* dst, int srcX, int srcY, s32 width, s32 height, int dstX, int dstY);

#endif // !__SYSTEM_SUB_H_
