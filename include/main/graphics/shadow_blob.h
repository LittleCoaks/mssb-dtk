#ifndef __MAIN_GRAPHICS_SHADOW_BLOB_H_
#define __MAIN_GRAPHICS_SHADOW_BLOB_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"
#include "C3/geoPalette.h"
#include "main/ui/ui_records.h"
#include "main/system/sub.h"
#include "Dolphin/vec.h"

s32 getShadowMapSuppressed(void);
void setShadowMapSuppressed(s32 value);
void setFlatDrawStateCallback(void (*func)(void));

#define TEX_SLOT_COUNT 13
#define SHADOW_SLOT_COUNT 64

/* One queued shadow blob (ring of SHADOW_SLOT_COUNT, filled at head). */
typedef struct ShadowSlot {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec dir;
    /* 0x18 */ Vec side;
    /* 0x24 */ u8 alpha;
    /* 0x25 */ u8 index;
    /* 0x26 */ u8 flag;
    /* 0x27 */ u8 _27;
} ShadowSlot; // size 0x28

/* TexSlotTable.texKind: how a slot's texture is stored. */
typedef enum TEX_KIND {
    TEX_KIND_NONE = 0,
    TEX_KIND_DIRECT = 1,
    TEX_KIND_COLOR_INDEXED = 2, // the texture uses a TLUT
} TEX_KIND;

/* Per-slot texture objects; slots are indexed like hugeAnimStruct.actors. */
typedef struct TexSlotTable {
    /* 0x000 */ ShadowSlot slots[SHADOW_SLOT_COUNT];
    /* 0xA00 */ u16 head; // next slot to fill
    /* 0xA02 */ u16 tail; // oldest slot, moved on when the ring is full
    /* 0xA04 */ u8 _A04[0x80];
    /* 0xA84 */ GXTexObj texObj[TEX_SLOT_COUNT];
    /* 0xC24 */ GXTlutObj tlutObj[TEX_SLOT_COUNT];
    /* 0xCC0 */ E(u8, TEX_KIND) texKind[TEX_SLOT_COUNT];
    /* 0xCD0 */ f32 texScale[TEX_SLOT_COUNT][2];
    /* 0xD38 */ u8 enabled;
} TexSlotTable; // size 0xD3C (0xD40 with the .bss alignment pad)

extern TexSlotTable g_ShadowBlobTable;

void setShadowBlobTexScale(int slot, f32 scaleS, f32 scaleT);
void setShadowBlobTexture(int slot, TextureBody* texture, f32 scaleS, f32 scaleT);
void setShadowBlobColor(u8 r, u8 g, u8 b);
void resetShadowBlobs(u8 value);
/* DisplayStateList.id values. The same ids as the switch in C3's SetState (libs/C3 geoPalette/DisplayObject.c):
 * 1 texture, 2 vertex description, 3 custom callback, 4 skin matrices. */
typedef enum DISPLAY_STATE_KIND {
    DISPLAY_STATE_KIND_TEXTURE = 1,
    DISPLAY_STATE_KIND_VTX_DESC = 2,
    DISPLAY_STATE_KIND_CALLBACK = 3,
    DISPLAY_STATE_KIND_SKIN_MTX = 4,
} DISPLAY_STATE_KIND;

void drawDisplayObjectFlat(struct DODisplayObj* dispObj, MtxPtr camera, int flag);
void setupFlatShadowTev(void);
void initStadiumRampTexObj(TextureRecord* texture);

void captureShadowTexture(void);
void queueShadowBlob(int idx, Vec* pos, Vec* dir, int flag);
u8 getShadowGreyLevel(void);
void setShadowGreyLevel(u8 value);

#endif // !__MAIN_GRAPHICS_SHADOW_BLOB_H_
