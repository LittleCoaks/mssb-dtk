#ifndef __GRAPHICS_SHADOW_MAP_H_
#define __GRAPHICS_SHADOW_MAP_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/gx.h"
#include "game/stadium/stadium_framework.h"
#include "Dolphin/vec.h"

struct ActorObjectTable;
struct _ShadowState;
typedef void (*ShadowCallback)(struct ActorObjectTable** table, struct _ShadowState* state);

typedef struct _ShadowCamera {
    /*0x00*/ Vec eye;
    /*0x0C*/ Vec up;
    /*0x18*/ Vec target;
    /*0x24*/ u8 _24[0x2C - 0x24];
    /*0x2C*/ f32 nearPlane;
    /*0x30*/ f32 farPlane;
    /*0x34*/ Vec lightDir;
    /*0x40*/ Mtx viewMtx;
    /*0x70*/ Mtx44 projection;
    /*0xB0*/ Mtx mtxB0;
} ShadowCamera; // size: 0xE0

typedef struct _ShadowState {
    /*0x00*/ E(u8, BOOL) enabled;
    /*0x01*/ u8 _01[0x8 - 0x1];
    /*0x08*/ void* unk08;
    /*0x0C*/ GXTlutObj* tlut;
    /*0x10*/ u8 _10[0x4];
    /*0x14*/ ShadowCamera* camera;
    /*0x18*/ ShadowCallback callback18;
    /*0x1C*/ void (*modelCallback)(StadiumModel* model, Mtx m);
    /*0x20*/ void (*callback20)(void);
    /*0x24*/ u16 pointCount;     // points accumulated by addShadowBoundsPoint since the last reset
    /*0x26*/ u8 _26[2];
    /*0x28*/ f32 bounds[3][2];   // [axis][0] = min, [axis][1] = max of the accumulated points
    /*0x40*/ Vec pointSum;
    /*0x4C*/ u8 _4C;
    /*0x4D*/ s8 unk4D;
    /*0x4E*/ u8 _4E[0x50 - 0x4E];
} ShadowState;

extern ShadowState drawShadows;

void setShadowCopyCallback(void (*func)(void));
void setShadowCallback(ShadowCallback func);
void setShadowModelCallback(void (*func)(StadiumModel* model, Mtx m));
ShadowState* getShadowState(void);

void setShadowDrawFlags(int arg0);
void copyShadowTexture(void);
void drawModelShadow(StadiumModel* model);
void drawActorTableShadows(struct ActorObjectTable* table);
void setShadowViewport(struct ActorObjectTable* table, ShadowCamera* cam);
void setupShadowProjection(ShadowCamera* shadow, ShadowCamera* camera);
void computeShadowBoundsFromFrustum(Mtx m, f32 a, f32 b, f32 c, f32 d, f32 e);
void initShadowMaps(u8 count);

void addShadowBoundsPoint(Vec v);

void resetShadowBounds(void);
MtxPtr getShadowTexMtx(u8 index);
u8 isShadowMapEnabled(void);
u8 GetDrawShadows(void);
void DrawShadows(u8 enable);
void setShadowLightDir(u8 index, Vec v);
void setShadowUpFlipped(BOOL flag);

void loadShadowTlut(void);

#endif // !__GRAPHICS_SHADOW_MAP_H_
