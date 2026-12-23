#ifndef _C3_GEOPALETTE_DISPLAYOBJECT_H_
#define _C3_GEOPALETTE_DISPLAYOBJECT_H_

#include "mssbTypes.h"
#include "Dolphin/GX/GXPixel.h"
#include "Dolphin/GX/GXEnum.h"
#include "Dolphin/mtx.h"
#include "C3/geoPalette.h"
#include "C3/geoPalette/geoPalette.h"

typedef struct FogSettings {
    /* 0x00 */ GXFogType type;
    /* 0x04 */ f32 startZ;
    /* 0x08 */ f32 endZ;
    /* 0x0C */ f32 nearZ;
    /* 0x10 */ f32 farZ;
    /* 0x14 */ GXColor color;
} FogSettings; // size: 0x18

extern FogSettings fogSettings;

extern struct Light* highlightLight;
typedef void (*DOTevStageCallback)(GXTevStageID stage, int arg1, int arg2, GXTexCoordID coord, GXTexMapID map);

extern u32 sphereMapEnabled; // allows the environment map and highlight stages; nothing clears it
extern DOTevStageCallback sTevStageCallback;
extern f32 envMapOffsetX;
extern f32 envMapOffsetY;
typedef void (*DOTevSetupCallback)(struct DODisplayObj* dispObj, GXTevStageID* stage, GXTexCoordID* coord,
                                   GXTexMapID* map, u8* numTevStages, u8* numTexGens, MtxPtr camera);

extern DOTevSetupCallback sTevSetupCallback;
extern Mtx* SkinForwardArray;
extern Mtx* SkinInverseArray;
extern GXTlutObj doTlutObjs[8];
extern GXTexObj doTexObjs[8];
extern DOShadowStageCallback shadowStageCallback;
extern u8 texBlendModes[8]; // DO_TEX_BLEND of each texture map
extern f32 highlightSize;
extern void* overrideHighlightSize;

void DOClearTevSetupCallback(void);
void DOSetTevSetupCallback(DOTevSetupCallback callback);
void DOSetEnvMapOffset(s32 mask, f32 x, f32 y);
void DOSetTevStageCallback(DOTevStageCallback callback);
void SetFogNone(void);
void SetFog(GXFogType type, f32 startZ, f32 endZ, f32 nearZ, f32 farZ, GXColor color);
void SetFogNoneAgain(void);
void DOOverrideHighlightSize(void* enable, f32 size);
void setLITLightPtr(void* light);
void GetColorFromQuant(void* src, u32 format, u8* r, u8* g, u8* b, u8* a);
void DOSetShadowTexObj(struct DODisplayObj* dispObj, void* texObj);
void InitDisplayObjWithLayout(struct DODisplayObj* dispObj, DODisplayLayout* layout);

#endif // !_C3_GEOPALETTE_DISPLAYOBJECT_H_
