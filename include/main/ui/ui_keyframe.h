#ifndef __UI_UI_KEYFRAME_H_
#define __UI_UI_KEYFRAME_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "main/ui/bezier.h"
#include "main/ui/ui_records.h"

typedef struct Vec2s {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} Vec2s;

typedef struct Vec2l {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
} Vec2l;

#define UI_SCALE_ONE 1024.0f       // a record's scale of 1.0
#define UI_ANGLE_FULL_TURN 4096.0f // a record's angle units in one turn

/* UIKeyframe.type, low 15 bits: how the record is stored. Bit 15: the records after it, up to one
 * without the bit, belong to the same frame. */
#define UI_RECORD_BASE 0  // a copy of the part's first record
#define UI_RECORD_FULL 1  // a whole record
#define UI_RECORD_WORDS 2 // the first record with some words changed
#define UI_RECORD_SPANS 3 // the first record with some byte ranges changed

/* UIKeyframe.mode */
#define UI_KEYFRAME_NONE 0
#define UI_KEYFRAME_QUAD 1
#define UI_KEYFRAME_DISC 2
#define UI_KEYFRAME_ELEMENT 3 // another element
#define UI_KEYFRAME_SPRITE 4  // 4 to 7: a textured sprite

/* UIKeyframe.renderMode: the sprite blend mode. ui_draw.c maps these to SPRITE_BLEND_ALPHA, _DST_ALPHA and _SUBTRACT. */
#define UI_RENDER_ALPHA 0
#define UI_RENDER_DST_ALPHA 1
#define UI_RENDER_SUBTRACT 2

/* One keyframe of a menu, background or HUD element. getUIPartRecord hands out the same record as a
 * LayoutFrameInfo. */
typedef struct UIKeyframe {
    /* 0x00 */ u16 type; // UI_RECORD_x
    /* 0x02 */ u16 time;
    /* 0x04 */ u8 mode; // UI_KEYFRAME_x
    /* 0x05 */ u8 renderMode;
    /* 0x06 */ u16 textureIndex; // mode 3: the element to draw
    /* 0x08 */ u8 flipX : 1;
    u8 flipY : 1;
    u8 flag20 : 1;
    u8 onPath : 1; // the position comes from uiPathPointAt
    u8 useCallback : 1;
    u8 cornerColors : 1; // one colour per corner, not one for all four
    u8 flag02 : 1;
    u8 noAlphaTest : 1; // also redraws the element at a depth of 1, at the same size on screen
    /* 0x09 */ u8 clearFirst : 1; // drawUIKeyframeElement calls clearSpriteLayerZ before drawing
    u8 : 7;
    /* 0x0A */ u8 _0A[0x2];
    /* 0x0C */ Vec2s scale;
    /* 0x10 */ Vec2s pivot;
    /* 0x14 */ Vec2s pos;
    /* 0x18 */ s16 z;
    /* 0x1A */ s16 discZ; // added to a disc's z
    /* 0x1C */ union {
        struct {
            /* 0x1C */ UIColor colors[4];
            /* 0x2C */ s16 rot[3];
            /* 0x32 */ u8 _32[0x2];
            /* 0x34 */ Vec2s pathPoints[2]; // control points of the path into and out of this keyframe
            /* 0x3C */ u8 _3C[0x4];
            /* 0x40 */ s16 rect[8];
        } sprite;
        struct {
            /* 0x1C */ u16 _1C;
            /* 0x1E */ u16 segments;
            /* 0x20 */ UIColor colors[2];
            /* 0x28 */ u8 radius;
            /* 0x29 */ u8 arcOnly : 1; // arcSegments of 0 draws nothing, not the full circle
            u8 : 7;
            /* 0x2A */ u8 arcSegments;
            /* 0x2B */ u8 _2B;
            /* 0x2C */ s16 rot[3];
            /* 0x32 */ u8 _32[0x2];
            /* 0x34 */ Vec2s pathPoints[2];
        } disc;
    } u;
} UIKeyframe; // size 0x50

/* UIAnimRecord.drawOp */
#define UI_DRAW_NONE 0
#define UI_DRAW_QUAD 1               // in one colour
#define UI_DRAW_QUAD_CORNER_COLORS 2 // a colour per corner
#define UI_DRAW_DISC 3
#define UI_DRAW_SPRITE 4
#define UI_DRAW_ELEMENT 5 // another element

/* One keyframe in the layouts that drawUIAnimElement plays. */
typedef struct UIAnimRecord {
    /* 0x00 */ u8 renderMode : 4;
    u8 drawOp : 4; // UI_DRAW_x
    /* 0x01 */ u8 flipX : 1;
    u8 flipY : 1;
    u8 chained : 1; // the records before it, up to one without the bit, belong to the same frame
    u8 flag10 : 1;
    u8 onPath : 1; // the position comes from interpolatePointsBezier_Vec2s
    u8 useCallback : 1;
    u8 turnsAboutY : 1; // rot turns about Y, not Z
    u8 flag01 : 1;
    /* 0x02 */ u16 index; // drawOp 2: the row of the colour table; 5: the element to draw
    /* 0x04 */ Vec2s pos;
    /* 0x08 */ UIColor color;
    /* 0x0C */ u16 time;
    /* 0x0E */ s16 rot;
    /* 0x10 */ Vec2s scale;
    /* 0x14 */ Vec2s pivot;
    /* 0x18 */ union {
        Vec2s corners[4];
        struct {
            /* 0x18 */ u16 radius;
            /* 0x1A */ u16 segments;
            /* 0x1C */ u32 colors[2];
            /* 0x24 */ u8 _24;
            /* 0x25 */ u8 arcOnly : 1; // as in UIKeyframe
            u8 : 7;
            /* 0x26 */ u8 arcSegments;
            /* 0x27 */ u8 _27;
        } disc;
    } u;
} UIAnimRecord; // size 0x28

typedef struct UIColorTable {
    /* 0x0 */ u8 _0[0x4];
    /* 0x4 */ UIColor rows[1][4];
} UIColorTable;

/* The blended values of two records. A disc is drawn between a radius of 128 and discRadius. */
typedef struct UIDrawBlock {
    /* 0x00 */ Vec2l corners[4];
    /* 0x20 */ UIColor colors[4];
    /* 0x30 */ f32 discRadius;
    /* 0x34 */ u16 discSegments;   // in a full circle
    /* 0x36 */ u8 discArcSegments; // drawn; 0 = the full circle
} UIDrawBlock;

void uiPathPointAt(Vec2f* out, f32 t, UIKeyframe* from, UIKeyframe* to);
/* interpolatePointsBezier_Vec2s mode: the segment of the four points to interpolate. */
#define BEZIER_SEGMENT_FIRST 0  // p0 to p1
#define BEZIER_SEGMENT_MIDDLE 1 // p1 to p2
#define BEZIER_SEGMENT_LAST 2   // p2 to p3; the else branch in ui_draw.c, where rec + 1 is not on the path
void interpolatePointsBezier_Vec2s(Vec2f* out, UIAnimRecord* p0, UIAnimRecord* p1, UIAnimRecord* p2, UIAnimRecord* p3, u32 mode, f32 t);
u32 blendUIKeyframes(Mtx dest, UIDrawBlock* out, UIKeyframe* from, UIKeyframe* to, Vec2f* pathPos, f32 t, f32 z);
u32 blendUIAnimKeyframes(Mtx dest, UIDrawBlock* out, UIAnimRecord* from, UIAnimRecord* to, UIColorTable* colorTable, Vec2f* pathPos, f32 t);

struct UILayout;
void relocateUILayout(struct UILayout* layout);

#endif // !__UI_UI_KEYFRAME_H_
