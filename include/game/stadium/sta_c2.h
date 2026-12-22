#ifndef __GAME_STADIUM_STA_C2_H_
#define __GAME_STADIUM_STA_C2_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "game/stadium/stadium_framework.h"

typedef struct _PalaceHazeParticle {
    /*0x00*/ struct _PalaceHazeParticle* next;
    /*0x04*/ Vec origin;
    /*0x10*/ f32 velX;
    /*0x14*/ f32 _14;
    /*0x18*/ f32 velZ;
    /*0x1C*/ f32 scale;
    /*0x20*/ f32 _20;
    /*0x24*/ f32 alpha;
    /*0x28*/ u8 _28[0x38 - 0x28];
    /*0x38*/ f32 _38;
    /*0x3C*/ f32 _3C;
    /*0x40*/ u8 _40[3];
    /*0x43*/ u8 alphaByte;
    /*0x44*/ u8 _44[4];
    /*0x48*/ s16 _48;
    /*0x4A*/ s16 _4A;
    /*0x4C*/ u8 index;
    /*0x4D*/ u8 _4D;
    /*0x4E*/ u8 _4E;
    /*0x4F*/ u8 _4F;
} PalaceHazeParticle;

typedef struct _PalaceHazeEmitter {
    /*0x00*/ u8 _00[0x0C];
    /*0x0C*/ PalaceHazeParticle* particles;
    /*0x10*/ u32 _10;
    /*0x14*/ u8 _14[4];
    /*0x18*/ Vec origin;
    /*0x24*/ u8 kind;
    /*0x25*/ u8 _25;
} PalaceHazeEmitter;

typedef struct _ChainChompPhysicsParams {
    /*0x00*/ f32 restLength;
    /*0x04*/ f32 restitution;
    /*0x08*/ f32 stiffness;
    /*0x0C*/ f32 damping;
    /*0x10*/ f32 groundFriction;
    /*0x14*/ f32 dragCoefficient;
    /*0x18*/ f32 externalForceScale;
    /*0x1C*/ f32 dampingA;
    /*0x20*/ s32 solverIterations;
    /*0x24*/ f32 dampingB;
} ChainChompPhysicsParams;

typedef struct _PalaceChompPlacement {
    /*0x00*/ Vec position;
    /*0x0C*/ u8 usedFlag;
    /*0x0D*/ u8 _0D[3];
    /*0x10*/ Vec awakeRotation;
    /*0x1C*/ Vec sleepRotation;
    /*0x28*/ f32 _28[2];
    /*0x30*/ u8 sideSelector;
    /*0x31*/ u8 _31[3];
} PalaceChompPlacement; // size: 0x34

typedef enum _PalaceChompState {
    PALACE_CHOMP_ASLEEP = 0,
    PALACE_CHOMP_AWAKE = 1,
    PALACE_CHOMP_WAKING = 2,
    PALACE_CHOMP_STALKING = 3,
    PALACE_CHOMP_ATTACKING = 4,
    PALACE_CHOMP_HOPPING_HOME = 5,
} PalaceChompState;

typedef struct _PalaceChompObj {
    /*0x00*/ u8 _00[0x8C];
    /*0x8C*/ StadiumObjectEffect* effect;
    /*0x90*/ u8 hasShadow : 1;
    /*0x90*/ u8 _90b : 7;
    /*0x91*/ u8 _91[8];
    /*0x99*/ u8 flags;
    /*0x9A*/ u8 _9A[2];
    /*0x9C*/ u8 index;
    /*0x9D*/ u8 _9D[3];
    /*0xA0*/ Vec pos;
    /*0xAC*/ Vec velo;
    /*0xB8*/ Vec* homePos;
    /*0xBC*/ f32 targetYaw;
    /*0xC0*/ f32 yaw;
    /*0xC4*/ StadiumLink* links;
    /*0xC8*/ s16 attacksRemaining;
    /*0xCA*/ u8 state;
    /*0xCB*/ u8 priorState;
    /*0xCC*/ u8 _CC;
    /*0xCD*/ u8 _CD;
    /*0xCE*/ u8 _CE[0xE8 - 0xCE];
} PalaceChompObj; // size: 0xE8

typedef struct _PalaceTornadoPlacement {
    /*0x00*/ Vec restPos;
    /*0x0C*/ u8 usedFlag;
    /*0x0D*/ u8 _0D;
    /*0x0E*/ u8 group;
    /*0x0F*/ u8 _0F;
    /*0x10*/ f32 restYaw;
    /*0x14*/ f32 _14[3];
    /*0x20*/ f32 rangeBaseA;
    /*0x24*/ f32 rangeSpanA;
    /*0x28*/ f32 rangeBaseB;
    /*0x2C*/ f32 rangeSpanB;
    /*0x30*/ f32 spinRate;
} PalaceTornadoPlacement; // size: 0x34

typedef struct _PalaceEffectParticle {
    /*0x00*/ struct _PalaceEffectParticle* next;
    /*0x04*/ Vec pos;
    /*0x10*/ Vec vel;
    /*0x1C*/ Vec prevPos;
    /*0x28*/ u8 _28[0x38 - 0x28];
    /*0x38*/ f32 sizeA;
    /*0x3C*/ f32 sizeB;
    /*0x40*/ u8 colorR;
    /*0x41*/ u8 colorG;
    /*0x42*/ u8 colorB;
    /*0x43*/ u8 alpha;
    /*0x44*/ u8 _44[4];
    /*0x48*/ s16 age;
    /*0x4A*/ s16 lifetime;
    /*0x4C*/ u8 _4C;
    /*0x4D*/ u8 kind;
    /*0x4E*/ u8 _4E;
    /*0x4F*/ u8 _4F;
} PalaceEffectParticle; // size: 0x50

typedef struct _PalaceEffect {
    /*0x00*/ u8 _00[0x08];
    /*0x08*/ void* link;
    /*0x0C*/ PalaceEffectParticle* particles;
    /*0x10*/ u32 _10;
    /*0x14*/ u8 _14[4];
    /*0x18*/ s32 _18;
    /*0x1C*/ u8 _1C[4];
    /*0x20*/ void* owner;
} PalaceEffect;

typedef struct _PalaceScaleSource {
    /*0x00*/ u8 _00[0xBC];
    /*0xBC*/ f32 scale;
} PalaceScaleSource;

typedef struct _PalaceHazeObj {
    /*0x00*/ u8 _00[0x90];
    /*0x90*/ u8 hasShadow : 1;
    /*0x90*/ u8 _90b : 7;
    /*0x91*/ u8 _91;
    /*0x92*/ u8 alpha;
    /*0x93*/ u8 _93[0x0D];
    /*0xA0*/ StadiumObject* source;
    /*0xA4*/ PalaceScaleSource* scaleSrc;
    /*0xA8*/ PalaceEffect* effect;
} PalaceHazeObj;

typedef struct _PalaceNadoRingObj {
    /*0x00*/ u8 _00[0x90];
    /*0x90*/ u8 hasShadow : 1;
    /*0x90*/ u8 _90b : 7;
    /*0x91*/ u8 _91;
    /*0x92*/ u8 alpha;
    /*0x93*/ u8 _93[0x0D];
    /*0xA0*/ StadiumObject* source;
    /*0xA4*/ f32 baseX;
    /*0xA8*/ u8 _A8[4];
    /*0xAC*/ f32 baseZ;
    /*0xB0*/ f32 offsetX;
    /*0xB4*/ u8 _B4[4];
    /*0xB8*/ f32 offsetZ;
    /*0xBC*/ f32 radius;
} PalaceNadoRingObj;

typedef struct _PalaceNadoObj {
    /*0x00*/ u8 _00[0x74];
    /*0x74*/ StadiumModel* model;
    /*0x78*/ u8 _78[0x24];
    /*0x9C*/ u8 index;
    /*0x9D*/ u8 _9D[3];
    /*0xA0*/ Vec pos;
    /*0xAC*/ Quaternion quat;
    /*0xBC*/ f32 speed;
    /*0xC0*/ f32 yaw;
    /*0xC4*/ f32 _C4;
    /*0xC8*/ f32 _C8;
    /*0xCC*/ f32 spread;
    /*0xD0*/ s8 dir;
    /*0xD1*/ u8 state;
    /*0xD2*/ u8 _D2[0x16];
} PalaceNadoObj;

typedef struct _PalaceSpinObj {
    /*0x00*/ u8 _00[0x74];
    /*0x74*/ ACTActor* model;
    /*0x78*/ u8 _78[0x18];
    /*0x90*/ u8 hasShadow : 1;
    /*0x90*/ u8 _90b : 7;
    /*0x91*/ u8 _91[0x0B];
    /*0x9C*/ u8 index;
    /*0x9D*/ u8 _9D[3];
    /*0xA0*/ f32 frame;
    /*0xA4*/ f32 rate;
    /*0xA8*/ u8* stateFlag;
    /*0xAC*/ u8 timer;
    /*0xAD*/ u8 _AD;
} PalaceSpinObj;

typedef struct _PalaceSlotObject {
    /*0x00*/ u8 _00[0xAC];
    /*0xAC*/ u8 animPhase;
} PalaceSlotObject;

typedef struct _PalaceStarActor {
    /*0x00*/ u8 _00[0x0C];
    /*0x0C*/ f32 frame;
    /*0x10*/ f32 rate;
    /*0x14*/ u8 _14[0x1A - 0x14];
    /*0x1A*/ s16 _1A;
    /*0x1C*/ u8 _1C[0x24 - 0x1C];
    /*0x24*/ u16 endFrame;
    /*0x26*/ u8 _26[0x58 - 0x26];
    /*0x58*/ s8 _58;
} PalaceStarActor;

typedef struct _PalaceStarObj {
    /*0x00*/ u8 _00[0x8C];
    /*0x8C*/ PalaceStarActor* actor;
    /*0x90*/ u8 hasShadow : 1;
    /*0x90*/ u8 _90b : 7;
    /*0x91*/ u8 _91;
    /*0x92*/ u8 alpha;
    /*0x93*/ u8 _93[9];
    /*0x9C*/ u8 index;
    /*0x9D*/ u8 _9D[3];
    /*0xA0*/ PalaceEffect* effect;
    /*0xA4*/ u8 awarded;
} PalaceStarObj;

void ccsChompModel_setAnimForState(StadiumObject* obj);
void ccsChompModel_setEyeTexture(StadiumObject* obj);
void ccsChompModel_updateChain(StadiumObject* obj);
void ccsChompModel_update(StadiumObject* obj);
void ccsChompModel_layOutChain(StadiumObject* obj);
void ccsChompModel_resetZzz(void);
void ccsChompModel_initLinks(StadiumLink* links);
void ccsChompModel_initChain(void);
void ccsChompModel_reset(PalaceChompObj* obj);
void ccs_resetPalaceObjects(void);
void palaceMinigameObjectLoading(void** files, u32* ids);
void palaceHitMarker_stop(void);
E(u8, BOOL) palaceFlame_isOnScreen(Vec pos, f32 width, f32 height);
void worldToScreen(f32 x, f32 y, f32 z, s16* outX, s16* outY);
void fn_8003403C(f32 w, f32 h);
void palaceFlame_respawnParticle(PalaceHazeParticle* p, PalaceHazeEmitter* emitter);
void palaceFlame_updateParticle(PalaceHazeParticle* p);
BOOL palaceFlame_update(PalaceHazeEmitter* emitter);
void palaceFlame_init(PalaceHazeEmitter* emitter, u8 kind);
void palaceFlame_spawnAll(void);
void palaceHitMarker_update(void);
void palaceHitMarker_setScreenPos(Vec* p, int idx);
void palaceHitMarker_queueSlot8(void);
void fn_3_CED30(void);
void fn_3_CED34(void);
void palaceDust_preDraw(void);
void palaceDust_update(void);
void palaceSandStar_updateRingPuff(PalaceEffectParticle* p, u32 arg);
void palaceSandStar_updateImpactPuff(PalaceEffectParticle* p, u32 arg);
BOOL palaceSandStar_updateBurst(PalaceEffect* effect);
void palaceSandStar_initBurst(PalaceStarObj* obj, Vec pos);
void palaceSandStar_ballHit(int idx);
void palaceSandStar_preDraw(void);
void palaceSandStar_update(PalaceStarObj* obj);
void palaceTree_preDraw(void);
void palaceTree_update(StadiumObject* obj);
void palaceNadoSand_respawnParticle(PalaceEffectParticle* p, PalaceEffect* effect);
BOOL palaceNadoSand_updateParticles(PalaceEffect* effect);
void palaceNadoSand_initParticles(PalaceHazeObj* obj);
void palaceNadoSand_preDraw(void);
void palaceNadoSand_update(StadiumObject* o);
void palaceNadoRing_preDraw(void);
void palaceNadoRing_update(StadiumObject* o);
void palaceHitMarker_queueSlot2(void);
void palaceNado_preDraw(void);
int fn_3_D052C(void);
void palaceNado_carryBall(PalaceNadoObj* obj);
f32 palaceNado_pickReleaseAngle(StadiumObject* obj);
void palaceNado_update(StadiumObject* o);
void palaceNado_setPosition(PalaceNadoObj* obj, f32 x, f32 y, f32 z, f32 restYaw, f32 yaw);
void palaceNado_reset(PalaceNadoObj* obj);
void chainChomp_preDrawLink(void);
void chainChomp_updateLink(StadiumObject* obj);
void chainChomp_orientLink(StadiumObject* obj);
void chompZzz_faceCamera(StadiumObject* obj);
void chompZzz_update(PalaceSpinObj* obj);
void chomp_ballHit(int idx);
void chomp_setEyeTexture(StadiumObject* obj);
void chainChomp_solveSpringForces(ChainChompPhysicsParams* params, StadiumLink* links, int count, Vec* force);
void chainChomp_simulateAndCollide(ChainChompPhysicsParams* params, StadiumLink* links, int count, Vec* force,
                                   StadiumObject* owner);
void chainChomp_updateChain(StadiumObject* obj);
struct _InMemBallType* chomp_getBallInSight(StadiumObject* obj);
BOOL chomp_isChainStretched(StadiumObject* obj);
void chomp_knockOutFielder(PalaceChompObj* obj, s8 fielderIdx);
s8 chomp_findTargetFielder(PalaceChompObj* obj);
Vec* chomp_findActorInRange(StadiumObject* obj);
void chompState5_hopHome(PalaceChompObj* obj);
void chomp_attack(PalaceChompObj* obj);
void chompState3_longDistanceAttack_Stalk(PalaceChompObj* obj);
void chompState2_waking(PalaceChompObj* obj);
void chompState1_awake(PalaceChompObj* obj);
void chompState0_asleep(PalaceChompObj* obj);
void palaceChainChompControl(StadiumObject* o);
void chainChomp_layOutChain(StadiumObject* obj);
void chomp_resetPosition(PalaceChompObj* obj);
void chomp_resetForInning(PalaceChompObj* obj);
void chainChomp_initLinks(StadiumLink* links);
void chainChomp_initChains(void);
int palace_findObjectIndexById(u8 id);
int palace_compareU32(const u32* a, const u32* b);
int palace_compareF32(const f32* a, const f32* b);
void palace_fadeObjectsInFrontOfBall(Mtx view);
struct _StadiumDrawOrder;
void palace_sortObjectsByDepth(Mtx view, struct _StadiumDrawOrder* order);
void processPalaceSingleBoundingBox(s32* idx);
void processPalaceSandStarBoundingBoxes(s32* idx);
void processPalaceUnusedHazardBoundingBoxes(s32* idx);
void processPalaceTornadoBoundingBoxes(s32* idx);
void processPalaceChompBoundingBoxes(s32* idx);
void initWarioPalaceCollisionBoxes(void);
void loadWarioPalace(void** files);

#endif // !__GAME_STADIUM_STA_C2_H_
