#ifndef __GAME_STADIUM_STA_C5_H_
#define __GAME_STADIUM_STA_C5_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "game/ball/collision_primitives.h"
#include "game/stadium/stadium_framework.h"

typedef struct _DKJungleAnimNode {
    /*0x00*/ u8 _00[0x60];
    /*0x60*/ u8 _60;
    /*0x61*/ u8 _61[0xA4 - 0x61];
    /*0xA4*/ u8 _A4;
} DKJungleAnimNode;

typedef struct _DKJungleAnimList {
    /*0x00*/ u8 _00[6];
    /*0x06*/ u16 count;
    /*0x08*/ u8 _08[0x10];
    /*0x18*/ DKJungleAnimNode** nodes;
} DKJungleAnimList;

typedef struct _DKJungleActor {
    /*0x00*/ DKJungleAnimList* list;
    /*0x04*/ u8 _04[0x54];
    /*0x58*/ u8 applyAnimation;
    /*0x59*/ u8 _59;
    /*0x5A*/ u8 _5A[2];
    /*0x5C*/ f32 animFrame;
} DKJungleActor;

typedef struct _DKJungleObject {
    /*0x00*/ u8 _00[0x74];
    /*0x74*/ DKJungleActor* actor;
} DKJungleObject;

// Control local that has the size of the whole per-object control block (0x44).
typedef struct _DKJungleObjControl {
    Control ctrl;
} DKJungleObjControl;

typedef struct _DKJungleKlaptrapData {
    /*0x00*/ Vec pos;
    /*0x0C*/ f32 rotY;
    /*0x10*/ u8 usedFlag;
    /*0x11*/ u8 _11;
    /*0x12*/ u8 _12;
    /*0x13*/ u8 _13;
    /*0x14*/ u8 zone;
    /*0x15*/ u8 _15[3];
} DKJungleKlaptrapData; // size: 0x18

typedef struct _DKJungleKlaptrap {
    /*0x00*/ u8 ctrlType;
    /*0x01*/ u8 _01[0x73];
    /*0x74*/ DKJungleActor* actor;
    /*0x78*/ u8 _78[0x90 - 0x78];
    /*0x90*/ u8 isVisible : 1;
    /*0x90*/ u8 _90b : 7;
    /*0x91*/ u8 _91[8];
    /*0x99*/ u8 isReset;
    /*0x9A*/ u8 _9A[2];
    /*0x9C*/ u8 index;
    /*0x9D*/ u8 _9D[3];
    /*0xA0*/ Vec pos;
    /*0xAC*/ f32 yaw;
    /*0xB0*/ f32 pitch;
    /*0xB4*/ f32 turnAngle;
    /*0xB8*/ f32 hitAngle;
    /*0xBC*/ f32 velY;
    /*0xC0*/ u8 attachSlot;
    /*0xC1*/ s8 targetFielder;
    /*0xC2*/ u8 targetCharId;
    /*0xC3*/ s8 targetOwnerId;
    /*0xC4*/ s8 turnDir;
    /*0xC5*/ u8 zone;
    /*0xC6*/ u8 state;
    /*0xC7*/ u8 timer;
    /*0xC8*/ u8 awarded;
} DKJungleKlaptrap;

// Entry of the hugeAnimStruct object table at +0x2C50 that a klaptrap can be carried by.
typedef struct _DKJungleCarrier {
    /*0x000*/ u8 _000[0x44];
    /*0x044*/ f32 rotY;
    /*0x048*/ u8 _048[0x254 - 0x48];
    /*0x254*/ s8 animIdx;
    /*0x255*/ s8 ownerId;
    /*0x256*/ u8 _256[4];
    /*0x25A*/ u8 fieldingArm;
    /*0x25B*/ u8 _25B[2];
    /*0x25D*/ u8 _25D;
} DKJungleCarrier;

// Barrel object in stadiumObjectCollision.objects; shares its leading layout with DKJungleKlaptrap.
typedef struct _DKJungleBarrel {
    /*0x00*/ u8 ctrlType;
    /*0x01*/ u8 _01[0x73];
    /*0x74*/ DKJungleActor* actor;
    /*0x78*/ u8 _78[0x90 - 0x78];
    /*0x90*/ u8 isVisible : 1;
    /*0x90*/ u8 _90b : 7;
    /*0x91*/ u8 _91[8];
    /*0x99*/ u8 isReset;
    /*0x9A*/ u8 _9A[2];
    /*0x9C*/ u8 index;
    /*0x9D*/ u8 _9D[3];
    /*0xA0*/ Vec pos;
    /*0xAC*/ f32 launcherX;
    /*0xB0*/ f32 launcherZ;
    /*0xB4*/ f32 yaw;
    /*0xB8*/ f32 velY;
    /*0xBC*/ f32* cannonYaw;
    /*0xC0*/ u8 _C0;
    /*0xC1*/ u8 state;
    /*0xC2*/ u8 actorIndices[2];
    /*0xC4*/ u8 dustTimer;
    /*0xC5*/ u8 objectIndex;
} DKJungleBarrel;

typedef struct _DKJungleCannonEmitter {
    /*0x00*/ u8 _00[8];
    /*0x08*/ u32 _08;
} DKJungleCannonEmitter;

// Cannon object in stadiumObjectCollision.objects; shares its leading layout with DKJungleBarrel.
typedef struct _DKJungleCannon {
    /*0x00*/ u8 ctrlType;
    /*0x01*/ u8 _01[0x7B];
    /*0x7C*/ void (*callback)(struct _StadiumObject* obj);
    /*0x80*/ u8 _80[0x99 - 0x80];
    /*0x99*/ u8 isReset;
    /*0x9A*/ u8 _9A[2];
    /*0x9C*/ u8 index;
    /*0x9D*/ u8 _9D[3];
    /*0xA0*/ DKJungleBarrel* barrel;
    /*0xA4*/ DKJungleCannonEmitter* emitter;
    /*0xA8*/ Vec pos;
    /*0xB4*/ Vec vel;
    /*0xC0*/ f32 yaw;
    /*0xC4*/ u8 mode;
    /*0xC5*/ u8 objectIndex;
} DKJungleCannon;

typedef struct _DKJungleSmokeParticle {
    /*0x00*/ struct _DKJungleSmokeParticle* next;
    /*0x04*/ Vec pos;
    /*0x10*/ Vec vel;
    /*0x1C*/ f32 spinSpeed;
    /*0x20*/ f32 angle;
    /*0x24*/ f32 spinDir;
    /*0x28*/ f32 burstSize;
    /*0x2C*/ f32 finalSize;
    /*0x30*/ u8 _30[0x38 - 0x30];
    /*0x38*/ f32 width;
    /*0x3C*/ f32 height;
    /*0x40*/ u8 color[3];
    /*0x43*/ u8 alpha;
    /*0x44*/ u8 _44[4];
    /*0x48*/ s16 startDelay;
    /*0x4A*/ s16 framesLeft;
    /*0x4C*/ u8 _4C;
    /*0x4D*/ u8 _4D;
    /*0x4E*/ u8 _4E;
    /*0x4F*/ u8 index;
} DKJungleSmokeParticle; // size: 0x50

typedef struct _DKJungleSmokeEmitter {
    /*0x00*/ u8 _00[0x0C];
    /*0x0C*/ DKJungleSmokeParticle* particles;
    /*0x10*/ u32 texture;
} DKJungleSmokeEmitter;

typedef struct _DKJungleZoneCorner {
    /*0x00*/ f32 x;
    /*0x04*/ f32 z;
} DKJungleZoneCorner;

typedef struct _DKJungleBarrelLauncher {
    /*0x00*/ Vec pos;
    /*0x0C*/ f32 rotY;
    /*0x10*/ u8 usedFlag;
    /*0x11*/ u8 _11[3];
} DKJungleBarrelLauncher; // size: 0x14

// One entry of the drawBufferIndex-indexed function table.
typedef struct _DKJungleDrawFuncEntry {
    /*0x00*/ u32 tag;
    /*0x04*/ void (*func)(void);
} DKJungleDrawFuncEntry; // size: 0x8

typedef struct _DKJungleDrawFuncTable {
    /*0x00*/ DKJungleDrawFuncEntry entries[2];
} DKJungleDrawFuncTable; // size: 0x10

typedef struct _DKJungleVertexData {
    /*0x00*/ void* data;
    /*0x04*/ u8 _04[2];
    /*0x06*/ u8 format;
    /*0x07*/ u8 stride;
} DKJungleVertexData;

typedef enum _DKJungleEntryKind {
    DKJUNGLE_ENTRY_SETUP_VTX = 2,
    DKJUNGLE_ENTRY_SETUP_EFFECT = 3,
} DKJungleEntryKind;

typedef struct _DKJungleDrawEntry {
    /*0x00*/ u8 kind;
    /*0x01*/ u8 _01[3];
    /*0x04*/ u32 vtxDescBits;
    /*0x08*/ void* displayList;
    /*0x0C*/ u32 displayListSize;
} DKJungleDrawEntry; // size: 0x10

typedef struct _DKJungleDrawList {
    /*0x00*/ u8 _00[4];
    /*0x04*/ DKJungleDrawEntry* entries;
    /*0x08*/ u16 count;
} DKJungleDrawList;

typedef struct _DKJungleDispObj {
    /*0x00*/ DKJungleVertexData* vertices;
    /*0x04*/ u8 _04[0x0C];
    /*0x10*/ DKJungleDrawList* drawList;
    /*0x14*/ u8 _14[4];
    /*0x18*/ Mtx mtx;
} DKJungleDispObj;

typedef struct _DKJungleActEffect {
    /*0x00*/ u32 file;
    /*0x04*/ u8 _04[0x0C];
    /*0x10*/ f32 _10;
    /*0x14*/ u8 _14[0x48];
} DKJungleActEffect; // size: 0x5C

// State of the full-screen blur; the same struct as UIBlurState in main/graphics/screen_capture.c.
typedef struct _StadiumBlurState {
    /*0x00*/ f32 scale;
    /*0x04*/ f32 f4;
    /*0x08*/ f32 jitterX;
    /*0x0C*/ f32 jitterY;
    /*0x10*/ u16 width;
    /*0x12*/ u16 height;
    /*0x14*/ u16 textureHeight;
    /*0x16*/ u8 _16;
    /*0x17*/ u8 alpha;
    /*0x18*/ u8 textMode;
    /*0x19*/ u8 repeat;
    /*0x1A*/ u8 red;
    /*0x1B*/ u8 green;
    /*0x1C*/ u8 blue;
    /*0x1D*/ u8 flags;
    /*0x1E*/ u8 _1E[2];
} StadiumBlurState; // size: 0x20

extern StadiumBlurState lbl_803C5090;
extern u8 drawBufferIndex;
void fn_8003A144(void);
void addDrawCallback(s32 arg0, void* arg1);

void dkJungle_updateAmbientSound(void);
int dkJungle_getComponentSize(u8 flags);
void dkJungle_setupScreenTexGen(DKJungleDispObj* obj, Mtx view);
void dkJungle_updateDistortionSway(void);
void dkJungle_drawDistortionDispObj(DKJungleDispObj* obj, Mtx view);
void dkJungle_setupDistortionWarp(Vec* pos);
void dkJungle_updateNoiseTexture(void);
void dkJungle_initNoiseTexture(void);
void dkJungle_drawDistortion(void);
void dkJungle_distortionTask(void);
void dkJungle_disableZWrite(void);
void fn_3_EEFD0(void);
void klaptrapHitAnimation(int idx);
void fn_3_EF218(void);
void dkKlaptrapSpawnDust(DKJungleKlaptrap* obj);
void dkKlaptrapSetAnimBank(StadiumObject* obj, u8 idx);
void dkKlaptrapStartTurnHome(DKJungleKlaptrap* obj);
u8 isPosOutsideKlaptrapZone(Vec pos, u8 zone);
BOOL dkKlaptrapWouldLeaveZone(Vec pos, u8 zone);
void dkKlaptrapBlinkOut(DKJungleKlaptrap* obj);
void dkKlaptrapFlatten(DKJungleKlaptrap* obj);
void dkKlaptrapLaunchedUpdate(DKJungleKlaptrap* obj);
void dkKlaptrapFollowFielder(DKJungleKlaptrap* obj);
void dkKlaptrapAttachedTask(void);
void dkKlaptrapChaseUpdate(DKJungleKlaptrap* obj);
void dkKlaptrapRoamUpdate(DKJungleKlaptrap* obj);
void klaptrapControl(StadiumObject* o);
void dkKlaptrapStopAnimation(DKJungleObject* obj);
void dkKlaptrapMoveHome(DKJungleKlaptrap* obj);
void dkKlaptrapReset(DKJungleKlaptrap* obj);
void dkBarrelOnHitByBall(void);
void dkBarrelBreakUpdate(DKJungleBarrel* obj);
void dkBarrelStartBreak(DKJungleBarrel* obj);
void handleDKJungleBarrel(DKJungleBarrel* barrel);
void dkBarrelSpawnGroundDust(DKJungleBarrel* barrel);
void dkBarrelKnockFielder(DKJungleBarrel* barrel, s8 fielderIdx);
s32 dkBarrel_collisionWithFielder(DKJungleBarrel* barrel);
void dkBarrelCheckKlaptrapHit_unused(DKJungleBarrel* barrel, DKJungleKlaptrap* klaptrap);
void dkBarrelAdvanceMotion(DKJungleBarrel* barrel);
void dkBarrelSetPath(DKJungleBarrel* barrel, f32 x, f32 z);
void dkBarrelLaunch(DKJungleBarrel* barrel, f32 x, f32 z);
u32 binomialCoefficient(u32 n, u32 k);
void initBinomialTable(void);
void fn_3_F3A04(DKJungleObject* obj);
void dkBarrelSetTransform(DKJungleBarrel* obj, f32 x, f32 y, f32 z, f32 angle);
void dkBarrelMoveToLauncher(DKJungleBarrel* obj);
void dkBarrelReset(DKJungleBarrel* obj);
BOOL dkBarrelSmokeUpdate(DKJungleSmokeEmitter* emitter);
void dkBarrelSmokeInit(DKJungleSmokeEmitter* emitter);
void dkBarrelSpawnSmoke(void);
void dkCannonOnHitByBall(void);
void fn_3_F469C(void);
void dkJungleBarrelCannonCutsceneUpdate(StadiumObject* o);
void dkCannonRecoilUpdate(DKJungleCannon* cannon);
void dkCannonStartRecoil(DKJungleCannon* cannon);
void dkCannonRecoilUpdate_unused(DKJungleCannon* cannon);
void chooseBarrelLauncher_unused(void);
void handleBarrelFiring(DKJungleCannon* cannon);
void dkJungleBarrelCannonUpdate(StadiumObject* o);
void dkCannonReset(DKJungleCannon* cannon);
int dkJungle_findObjectIndexById(u8 id);
int dkJungle_compareU32(const u32* a, const u32* b);
int dkJungle_compareF32(const f32* a, const f32* b);
void dkJungle_fadeObjectsInFrontOfBall(Mtx view);
struct _StadiumDrawOrder;
void processJungleObjectCollisions(Mtx view, struct _StadiumDrawOrder* order);
TriangleGroup* dkJungle_getHazardTriangles(int offset, Mtx m);
void dkJungle_buildSurfaceBoundingBox_unused(s32* idx);
void dkJungle_buildKlaptrapBoundingBoxes(s32* idx);
void dkJungle_buildCannonBoundingBoxes(s32* count);
void dkJungle_buildBarrelBoundingBox(s32* idx);
void dkJungle_buildBoundingBoxes(void);
void dkJungle_cleanup(void);
void loadDKJungle(void** files);

#endif // !__GAME_STADIUM_STA_C5_H_
