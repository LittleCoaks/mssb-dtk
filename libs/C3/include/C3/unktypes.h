#ifndef _DOLPHIN_CP_UNKTYPES_H_
#define _DOLPHIN_CP_UNKTYPES_H_

// uncategorized types go in here.

#include "mssbTypes.h"
#include "Dolphin/gx.h"

#include "charPipeline/texPalette.h"

typedef struct {
    /* 0x00 */ char *positionArray;
    /* 0x04 */ u16 numPositions;
    /* 0x06 */ u8 quantizeInfo;
    /* 0x07 */ u8 compCount;
} PositionData;

typedef struct {
    /* 0x00 */ char * colorArray;
    /* 0x04 */ u16 numColors;
    /* 0x06 */ u8 quantizeInfo;
    /* 0x07 */ u8 compCount;
} ColorData;

typedef struct {
    /* 0x00 */ u32 versionNumber;
    /* 0x04 */ u32 userDataSize;
    /* 0x08 */ void *userData;
    /* 0x0C */ u32 numDescriptors;
    /* 0x10 */ TEXDescriptorPtr descriptorArray;
} TEXPaletteData, *TEXPaletteDataPtr;

typedef struct {
    /* 0x00 */ char * textureCoordArray;
    /* 0x04 */ u16 numTextureCoords;
    /* 0x06 */ u8 quantizeInfo;
    /* 0x07 */ u8 compCount;
    /* 0x08 */ char * texturePaletteName;
    /* 0x0C */ TEXPalettePtr texturePalette;
} TextureData;

typedef struct {
    /* 0x00 */ char * normalArray;
    /* 0x04 */ u16 numNormals;
    /* 0x06 */ u8 quantizeInfo;
    /* 0x07 */ u8 compCount;
    /* 0x08 */ f32 ambientPercentage;
} LightingData;

// How a texture combines with the ones below it.
typedef enum DO_TEX_BLEND {
    DO_TEX_BLEND_ALPHA = 0,
    DO_TEX_BLEND_ADD = 1,
    DO_TEX_BLEND_SUBTRACT = 2,
} DO_TEX_BLEND;

typedef enum DO_TEV_FLAG {
    DO_TEV_NO_FOG = 0x10,
    DO_TEV_SHADOW_PLAY = 0x20,   // gets the shadow map outside the at-bat scene
    DO_TEV_SHADOW_AT_BAT = 0x40, // gets the shadow map in the at-bat scene
    DO_TEV_ENV_MAP = 0x80,
} DO_TEV_FLAG;

#define DO_HIGHLIGHT_ON 0x80
#define DO_HIGHLIGHT_SIZE_MASK 0x7F // percent

typedef struct {
    /* 0x00 */ u8 id; // 1 texture, 2 vertex description, 3 TEV, 4 matrix
    /* 0x01 */ union { // TEV entries
        u8 envMapIntensity; // with DO_TEV_ENV_MAP; 0 uses the alpha drawn so far
        u8 highlight;       // without it: DO_HIGHLIGHT_ON and the size
    };
    /* 0x02 */ union {
        E(u16, DO_TEX_BLEND) texBlend; // texture entries
        u16 tevFlags; // TEV entries: DO_TEV_FLAG. With any set, the highlight is masked by the next texture's alpha
    };
    /* 0x04 */ u32 setting;
    /* 0x08 */ char * primitiveList;
    /* 0x0C */ u32 listSize;
} DisplayStateList;

typedef struct {
    /* 0x00 */ char * primitiveBank;
    /* 0x04 */ DisplayStateList * displayStateList;
    /* 0x08 */ u16 numStateEntries;
    /* 0x0A */ u16 pad16;
} DisplayData;

typedef struct KeyFrame {
    /* 0x00 */ f32 time;
    /* 0x04 */ char * setting;
    /* 0x08 */ char * interpolation;
} KeyFrame;

typedef struct {
    /* 0x00 */ char * Prev;
    /* 0x04 */ char * Next;
    /* 0x08 */ char * Parent;
    /* 0x0C */ char * Children;
} Branch;

#endif // _DOLPHIN_CP_UNKTYPES_H_
