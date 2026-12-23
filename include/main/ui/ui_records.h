#ifndef __MAIN_UI_UI_RECORDS_H_
#define __MAIN_UI_UI_RECORDS_H_

#include "mssbTypes.h"
#include "main/ui/bezier.h"
#include "Dolphin/mtx.h"
#include "main/system/scene_task_list.h"

/* ---- 2D menu scene graphics ---------------------------------------------
 * Every 2D menu (main menu, Options, Records, the pause screens...) is a set
 * of UI RECORDS in one DOL pool (menuGraphicsStructures, 0x8039C3E0), each
 * naming a LAYOUT ELEMENT inside a loaded texture/layout CONTAINER. A screen
 * is built from a DESCRIPTOR LIST by addGraphicsElementToScene onto a
 * drawing-script node, kept reachable by HANDLE through graphicsRelatedArray
 * (node->firstHandle + handle), animated by updateAndDrawUIRecords stepping a
 * per-record 16.16 frame counter, and freed by node with
 * removeGraphicsElementFromScene (by handle; it never walks children).
 *
 * Layout traced live on GYQE01 by ProjectRio-ASM (Include/Rio/MenuScene.h,
 * docs/menu_scenes.md), as read by updateAndDrawUIRecords (0x80035168) and
 * allocateGraphicsSlot (0x80034F50). The text engine sees the same records
 * as TextGraphicsObject (text/text_channel.h): a text record keeps its glyph
 * string at +0x0C, so +0x0C..+0x48 is element specific. */

#define UI_OVERRIDE_COUNT 10

/* An RGBA colour, compared as a word and blended by channel. */
typedef union UIColor {
    u32 rgba;
    u8 channels[4];
} UIColor;

typedef struct UIRecord {
    /* 0x00 */ struct UIRecord* parent;     // 0 = top level
    /* 0x04 */ struct UIRecord* next;       // next sibling in the parent's child list
    /* 0x08 */ struct UIRecord* firstChild;
    /* 0x0C */ Mtx localMtx;                // text records keep u16 glyphs[0x24] here
    /* 0x3C */ Vec trans;                   // translation used to build the local matrix
    /* 0x48 */ Vec pos;                     // offset in the parent's space
    /* 0x54 */ u32 flags;                   // 0 = free; bit 1 = visible; bit 2 = text record
    /* 0x58 */ u32 rgba;                    // multiplier on the layout's vertex colours
    /* 0x5C */ u32 frame;                   // animation frame, 16.16 fixed
    /* 0x60 */ u32 rate;                    // frames per frame, 16.16 (normally 0x10000)
    /* 0x64 */ u16 elementIndex;            // layout element index in the container
    /* 0x66 */ u8 textureSlot;              // textureContainerSlots index
    /* 0x67 */ u8 layer;                    // draw layer (from the descriptor)
    /* 0x68 */ u8 playMode;                 // UI_PLAY_*
    /* 0x69 */ u8 animResult;               // UI_ANIM_*, from the last drawUIElement
    /* 0x6A */ u8 _6A[0x2];
    /* 0x6C */ f32 worldScale;              // worldSpace only: size of one layout unit
    /* 0x70 */ u8 worldSpace;               // pos is a point on the field and the record faces the camera
    /* 0x71 */ u8 zPreset;                  // setSpriteZPreset argument
    /* 0x72 */ s16 anchorSub;               // which of the parent's anchors places this child
    /* 0x74 */ UIColor drawColor;           // rgba, multiplied by the parent's colour
    /* 0x78 */ Mtx anchor;                  // 3x4 matrix the parent's anchor wrote this frame
    /* 0xA8 */ u8 attachedThisFrame;        // set when the parent attached it; cleared after drawing
    /* 0xA9 */ u8 _padA9[0x3];
    /* 0xAC */ u16 textureOverride[UI_OVERRIDE_COUNT]; // per-part texture override, 0xFFFF = none
} UIRecord; // size 0xC0

#define UI_RECORD_COUNT   864
#define UI_FLAG_VISIBLE   2
#define UI_FLAG_TEXT      4
#define UI_NO_OVERRIDE    0xFFFF

#define UI_PLAY_STOP      0
#define UI_PLAY_FORWARD   1
#define UI_PLAY_BACKWARD  4

/* UIRecord.animResult: 0 before the element's first end key, else that key's endAction + 1. */
#define UI_ANIM_PLAYING   0
#define UI_ANIM_RESTARTED 1
#define UI_ANIM_ENDED     2
#define UI_ANIM_LOOPED    3

/* One record descriptor, as allocateGraphicsSlot reads it. A list ends in a
 * descriptor whose type is 3. parent is a handle in the same list, or 0xFF
 * for a top-level record. mode 0 = visible and stopped, 1 = visible and
 * playing, 2/3 = created hidden. */
typedef struct UIRecordDescriptor {
    /* 0x00 */ u16 type;                    // 3 = end of list
    /* 0x02 */ u16 elementIndex;
    /* 0x04 */ Vec2f pos;
    /* 0x0C */ u32 rgba;                    // 0xFFFFFFFF
    /* 0x10 */ u8 mode;
    /* 0x11 */ u8 layer;
    /* 0x12 */ s16 parent;                  // 0xFF = none
    /* 0x14 */ u8 tag;
    /* 0x18 */ f32 worldScale;
    /* 0x1C */ E(u8, BOOL) worldSpace;
    /* 0x1D */ u8 zPreset;
    /* 0x1E */ s16 anchorSub;
} UIRecordDescriptor; // size 0x20

#define UI_DESC_END       3
#define UI_DESC_TEXT      1 // a text record: allocateGraphicsSlot sets UI_FLAG_TEXT
#define UI_NO_PARENT      0xFF

/* UIRecordDescriptor.mode */
#define UI_DESC_STOPPED        0
#define UI_DESC_PLAYING        1
#define UI_DESC_HIDDEN         2
#define UI_DESC_HIDDEN_PLAYING 3

/* A descriptor with the usual values: no offset from its anchor, not tinted, and on the screen rather than the field.
 * The macro is ours, to keep the lists readable. */
#define UI_DESC(element, mode, layer, parent, tag, anchorSub) \
    {0, element, {0.0f, 0.0f}, 0xFFFFFFFF, mode, layer, parent, tag, 0.0f, FALSE, 1, anchorSub}

/* The tag of the container that rel_loader.c loads at the start and that stays loaded. */
#define UI_TAG_GLYPH_SHEETS 1

/* A texture record inside a loaded container (0x20 bytes each, right after
 * the container's u16 count). Pointers are relocated in RAM. */
typedef struct TextureRecord {
    /* 0x00 */ u16 index;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ void* pixels;
    /* 0x08 */ void* tlut;                  // palette (palette formats only)
    /* 0x0C */ u16 height;
    /* 0x0E */ u16 width;
    /* 0x10 */ u8 wrapS;                    // GXTexWrapMode
    /* 0x11 */ u8 wrapT;
    /* 0x12 */ u8 minFilter;                // GXTexFilter
    /* 0x13 */ u8 magFilter;
    /* 0x14 */ f32 lodBias;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 minLOD;
    /* 0x1A */ u8 maxLOD;
    /* 0x1B */ u8 gxFormat;                 // GXTexFmt (8 = C4, 9 = C8, ...)
    /* 0x1C */ u16 tlutEntries;
    /* 0x1E */ u8 tlutFormat;
    /* 0x1F */ u8 _1F;
} TextureRecord; // size 0x20

typedef struct TextureHeader {
    /* 0x00 */ u16 count;
    /* 0x02 */ u16 _02;
    /* 0x04 */ TextureRecord records[1];    // count of them (records[i] is at +0x20*i from the header)
} TextureHeader;

/* A loaded container occupies one slot; slots are found by the tag the
 * screen loaded the container under (textureContainerTags). The layout at
 * +0x38: +8 -> element table {u32 count|flags; u32; u32 elem[count]},
 * element -> {u32 nparts|flags; u32; u32 part[nparts]},
 * part -> {u16 count; u16 subSize; sub-records...}. */
typedef struct TextureContainerSlot {
    /* 0x00 */ Mtx mtx;                   // reset to identity on unregister
    /* 0x30 */ void* buffer;
    /* 0x34 */ TextureHeader* textures;
    /* 0x38 */ void* layout;
} TextureContainerSlot; // size 0x3C

#define TEXTURE_SLOT_COUNT 0x14
#define TEXTURE_TAG_COUNT 0x360

extern UIRecord menuGraphicsStructures[UI_RECORD_COUNT];        // 0x8039C3E0
extern s16 textureContainerTags[TEXTURE_TAG_COUNT];             // 0x8023D6C0, -1 = free
extern TextureContainerSlot textureContainerSlots[TEXTURE_SLOT_COUNT]; // 0x803C4BE0

/* updateAndDrawUIRecords draws pool records [uiDrawLoopStart, uiDrawLoopEnd)
 * each frame, then the text pass. Stock values 0 and UI_RECORD_COUNT. */
extern u32 uiDrawLoopStart;   // 0x803CBC98
extern u32 uiDrawLoopEnd;     // 0x803CB814

/* A 2D menu scene node's view of its scratch area: its records are
 * graphicsRelatedArray[firstHandle + handle].object. */
typedef struct MenuScene {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u16 firstHandle;
    /* 0x16 */ u16 handleCount;
} MenuScene;

// UIRecord.frame is 16.16 fixed point: the frame number is the upper half.
#define UI_FRAME(n) ((n) << 16)
#define UI_FRAME_NUMBER(frame) ((frame) >> 16)

// The record behind a handle of the scene.
#define UI_RECORD(scene, handle) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (handle)].object)
// Record `i` of the group that starts at handle `base`. The compiler sees these additions in this order, which some
// code needs in order to match, so UI_RECORD(scene, base + i) is not always the same.
#define UI_RECORD_AT(scene, base, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (base) + (i)].object)

/* Builds the descriptor list's records on `node` (a DrawingSceneStruct whose
 * firstHandle/handleCount span in graphicsRelatedArray receives them). */
void addGraphicsElementToScene(DrawingSceneStruct* node, UIRecordDescriptor* descriptors);

#endif // !__MAIN_UI_UI_RECORDS_H_
