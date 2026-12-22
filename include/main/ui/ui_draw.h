#ifndef __UI_UI_DRAW_H_
#define __UI_UI_DRAW_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "main/ui/File_0x80034e20.h"

/* A layout's element table lists its elements, and each element lists its parts, in the same form.
 * relocateUILayout turns the entries from offsets into pointers. */
typedef struct UIPointerTable {
    /* 0x0 */ u32 count; // bit 31 in an element: run its attach callbacks, do not draw it
    /* 0x4 */ u32 _4;
    /* 0x8 */ void* entries[1];
} UIPointerTable;

/* The layout a TextureContainerSlot points at (+0x38). */
#define UI_LAYOUT_ANIM_RECORDS 0 // UIAnimRecord records

typedef struct UILayout {
    /* 0x0 */ u16 width;       // top-level records are centred by half of these
    /* 0x2 */ u16 height;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 recordWords;  // size of a full UIKeyframe record
    /* 0x6 */ u16 format;      // UI_LAYOUT_ANIM_RECORDS, else UIKeyframe records
    /* 0x8 */ u8* elementTable; // a UIPointerTable; typing it changes the address code
    /* 0xC */ struct UIColorTable* colorTable; // the corner colours of drawUIAnimElement's records
} UILayout;

int runUIElementAttachCallbacks(u32* frame, struct UILayout* layout, int elementIndex, Mtx mtx, u32 flagBits, u32 tint, u32* keyPayload, s16* path);
s32 drawUIKeyframeElement(u32* frame, struct UILayout* layout, int elementIndex, Mtx mtx, u32 flagBits, u32 tint, u32* keyPayload, TextureHeader* textures);
s32 drawUIAnimElement(u32* frame, struct UILayout* layout, int elementIndex, Mtx mtx, u32 flagBits, u32 tint, u32* keyPayload, TextureHeader* textures);
s32 drawUIElement(u32* frame, UILayout* layout, int elementIndex, Mtx mtx, u32 flagBits, u32 tint, u32* keyPayload,
                    TextureHeader* textures);
void setUIPartField(UILayout* layout, u8* part, const void* data, u32 offset, u32 size);
void SetSpriteRect(struct UIKeyframe* key, TextureHeader* textures, Mtx mtx, s32* corners, u32 flagBits);
void AddVec2iToQuad(f32* quad, Mtx mtx, s32* vec2i);

#endif // !__UI_UI_DRAW_H_
