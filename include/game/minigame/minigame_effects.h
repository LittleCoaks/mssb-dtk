#ifndef __GAME_MINIGAME_MINIGAME_EFFECTS_H_
#define __GAME_MINIGAME_MINIGAME_EFFECTS_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "Dolphin/gx.h"
#include "game/animation/anim_object.h"

/* FireballParams (main/effects/particle_effects.h) with room for eight sprites. */
typedef struct _MGFireballParams {
    /*0x00*/ u32 texture;
    /*0x04*/ s32 texIndex;
    /*0x08*/ s32 count;
    /*0x0C*/ s32 tailCount;
    /*0x10*/ s32 size;
    /*0x14*/ s32 tailSize;
    /*0x18*/ s32 length;
    /*0x1C*/ s32 center;
    /*0x20*/ s32 brightness;
    /*0x24*/ s32 glowTexIndex[8];
} MGFireballParams; // size: 0x44

typedef struct _MGParticle {
    /*0x00*/ struct _MGParticle* next;
    /*0x04*/ Vec origin;
    /*0x10*/ f32 velX;
    /*0x14*/ f32 velY;
    /*0x18*/ f32 velZ;
    /*0x1C*/ union {
        /* Chain chomp item sparkles: the item's position. */
        Vec itemPos;
        /* Winner stars: the rotation, which spinX to spinZ add to every frame. */
        Vec rot;
        /* Wall ball note block burst, bounce particles: the angle in degrees. */
        f32 bounceAngle;
        /* Star dash dust: the size scale. */
        f32 dustScale;
    };
    /*0x28*/ f32 spinX;
    /*0x2C*/ f32 spinY;
    /*0x30*/ f32 spinZ;
    /*0x34*/ f32 eyeDistance;
    /*0x38*/ f32 sizeX;
    /*0x3C*/ f32 sizeY;
    /*0x40*/ u8 colorR;
    /*0x41*/ u8 colorG;
    /*0x42*/ u8 colorB;
    /*0x43*/ u8 alpha;
    /*0x44*/ union {
        /* Winner stars: the back colour, RGBA. */
        u32 backColor;
        struct {
            u8 backR;
            u8 backG;
            u8 backB;
            u8 backA;
        };
        /* Chain chomp item sparkles: the score corner the sparkle flies to, and 1 when it adds the points. */
        struct {
            u8 scoreCorner;
            u8 addsPoints;
        };
        /* Barrel batter explosion: the part kind (BARREL_EXPLOSION_PART), the barrel and the bone it sits on. */
        struct {
            u8 partKind;
            u8 barrel;
            u8 bone;
        };
    };
    /*0x48*/ s16 delay;
    /*0x4A*/ s16 life;
    /*0x4C*/ u8 kind;
    /*0x4D*/ u8 texIndex;
    /*0x4E*/ u8 uvIndex;
    /*0x4F*/ union {
        /* Chain chomp item sparkles: the item the sparkle belongs to, 0xFF for none. */
        u8 item;
        /* Wall ball hit puff: nonzero for the dark puff. */
        u8 darkPuff;
        /* Star dash sparks: set to 0 and never read. */
        u8 _4F;
    };
    /*0x50*/ u8 _50;
} MGParticle;

/* Handle returned by allocParticleEffect for a time-limited effect. */
typedef struct _MGEffect {
    /*0x00*/ u8 _00[0xC];
    /*0x0C*/ MGParticle* particles;
    /*0x10*/ u32 texture;
    /*0x14*/ u16 _14 : 4;
    /*0x14*/ u16 count : 12;
    /*0x16*/ u8 _16[2];
    /*0x18*/ s32 frame;
    /*0x1C*/ s32 duration;
} MGEffect;

/* Particle of an effect that follows a position and rotation owned by someone else. */
typedef struct _MGFollowParticle {
    /*0x00*/ struct _MGParticle* next;
    /*0x04*/ Vec origin;
    /*0x10*/ Vec* pos;
    /*0x14*/ Vec* rot;
    /*0x18*/ s16 id;
    /*0x1A*/ u8 _1A[0x38 - 0x1A];
    /*0x38*/ f32 sizeX;
    /*0x3C*/ f32 sizeY;
    /*0x40*/ u8 colorR;
    /*0x41*/ u8 colorG;
    /*0x42*/ u8 colorB;
    /*0x43*/ u8 alpha;
    /*0x44*/ u8 _44[0x48 - 0x44];
    /*0x48*/ s16 delay;
    /*0x4A*/ s16 life;
    /*0x4C*/ u8 kind;
    /*0x4D*/ u8 texIndex;
    /*0x4E*/ u8 uvIndex;
} MGFollowParticle;

typedef struct _MGActor {
    /*0x00*/ u8 _00[0xEC];
    /*0xEC*/ f32 (*mtx)[4];
} MGActor;

typedef struct _MGActorList {
    /*0x00*/ u8 _00[0x18];
    /*0x18*/ MGActor** actors;
} MGActorList;

typedef struct _MGWeatherCtx {
    /*0x00*/ MGActorList* list;
    /*0x04*/ u8 _04[0x6C - 0x04];
    /*0x6C*/ u8 active;
} MGWeatherCtx;

/* Effect whose particles are placed relative to an actor or a fixed position. */
typedef struct _MGWeatherEffect {
    /*0x00*/ u8 _00[0xC];
    /*0x0C*/ MGParticle* particles;
    /*0x10*/ u32 texture;
    /*0x14*/ u8 _14[0x18 - 0x14];
    /*0x18*/ MGWeatherCtx* ctx;
    /*0x1C*/ Vec pos;
} MGWeatherEffect;

/* Effect that moves along a two-segment path while its particles spray out. */
typedef struct _MGPathEffect {
    /*0x00*/ u8 _00[0xC];
    /*0x0C*/ MGParticle* particles;
    /*0x10*/ u32 texture;
    /*0x14*/ u8 _14[0x18 - 0x14];
    /*0x18*/ Vec base;
    /*0x24*/ Vec pos;
    /*0x30*/ f32 span;
    /*0x34*/ s16 total;
    /*0x36*/ s16 remaining;
} MGPathEffect;

/* Star Dash star effect: the actor slot index it follows is stored at +0x18. */
typedef struct _MGStarEffect {
    /*0x00*/ u8 _00[0xC];
    /*0x0C*/ MGParticle* particles;
    /*0x10*/ u32 texture;
    /*0x14*/ u16 _14 : 4;
    /*0x14*/ u16 count : 12;
    /*0x16*/ u8 _16[2];
    /*0x18*/ s8 index;
} MGStarEffect;

/* Node of the piranha spit trail effect: seven trail points per node. */
typedef struct _MGTrailNode {
    /*0x00*/ struct _MGTrailNode* next;
    /*0x04*/ Vec pts[7];
} MGTrailNode;

typedef struct _MGTrailEffect {
    /*0x00*/ u8 _00[0xC];
    /*0x0C*/ MGTrailNode* nodes;
    /*0x10*/ u8 _10[0x18 - 0x10];
    /*0x18*/ u8 done;
} MGTrailEffect;

/* Texture record as read by the quad drawer. */
typedef struct _MGTexRecord {
    /*0x00*/ void* image;
    /*0x04*/ void* tlut;
    /*0x08*/ u16 height;
    /*0x0A*/ u16 width;
    /*0x0C*/ u8 _0C[4];
    /*0x10*/ f32 lodBias;
    /*0x14*/ u8 _14;
    /*0x15*/ u8 minLod;
    /*0x16*/ u8 maxLod;
    /*0x17*/ u8 format;
    /*0x18*/ u16 tlutEntries;
    /*0x1A*/ u8 tlutFormat;
} MGTexRecord;

typedef struct _MGQuadVertex {
    /*0x00*/ Vec pos;
    /*0x0C*/ u32 color;
    /*0x10*/ u16 s;
    /*0x12*/ u16 t;
} MGQuadVertex; // size: 0x14

void chainChomp_spawnTrailEffect(s32 duration);
int chainChomp_updateTrailEffect(MGEffect* effect);
f32 chainChomp_trailScale(s32 frame);
void chainChomp_stopTrailEffect(void);
BOOL piranhaPanic_updateSpitTrailEffect(MGTrailEffect* effect);
Vec* minigameTrail_getPoint(u32 index);
void minigameTrail_alloc(int count);
void minigameTrail_finish(void);
void piranhaPanic_emitFielderHitFire(AnimObject* actor);
void minigameTrail_setPoint(u32 index, f32 x, f32 y, f32 z);
void piranhaPanic_drawSpitTrail(u32 index, f32 x, f32 y, f32 z);
void minigameTrail_drawQuad(Vec* positions, u32 color, MGTexRecord* tex);
void starDash_drawFireBarTrail(u32 index, f32 x, f32 y, f32 z);
void bobOmbFuseSpark_startAtPitch(void);
void bobOmbFuseSpark_spawnAtPitch(void);
void bobOmbFuseSpark_initAtPitch(MGEffect* effect);
void bobOmbFuseSpark_placeParticle(MGParticle* p, Vec* base, Vec* rot);
int bobOmbFuseSpark_updateAtPitch(MGEffect* effect);
void bobOmbFuseSpark_stopAtPitch(void);
void bobOmbFuseSpark_stopAtPitch2(void);
void bobOmbFuseSpark_spawnFollow(s16 id, Vec* pos, Vec* rot);
void bobOmbFuseSpark_spawnFollowEffect(s16 id, Vec* pos, Vec* rot);
void bobOmbFuseSpark_initFollow(MGEffect* effect, s16 id, Vec* pos, Vec* rot);
int bobOmbFuseSpark_updateFollow(MGEffect* effect);
void bobOmbFuseSpark_removeFollow(s16 id);
void bobOmbFuseSpark_stopFollow(void);
void chainChomp_spawnItemSparkle(u8 kind, u8 mode, Vec* pos);
void chainChomp_spawnItemSparkleEffect(u8 kind, u8 mode, Vec* pos);
void chainChomp_initItemSparkleParticles(MGEffect* effect, u8 kind, u8 mode, Vec* pos);
void chainChomp_initItemSparkleParticle(MGParticle* p, Vec* pos, u8 kind, u8 mode, u8 index);
void chainChomp_placeItemSparkleLayer(MGParticle* p, u8 kind);
void chainChomp_initItemSparkleLayer1(MGParticle* p);
void chainChomp_initItemSparkleLayer2(MGParticle* p);
void chainChomp_flyItemSparklesToScore(u8 id, u8 flag);
void chainChomp_initItemSparkleFly(MGParticle* p);
void chainChomp_placeItemSparkle(MGParticle* p, u8 randomize);
int chainChomp_updateItemSparkles(MGEffect* effect);
void chainChomp_updateItemSparkleLayer1(MGEffect* effect, MGParticle* p);
void chainChomp_updateItemSparkleLayer2(MGEffect* effect, MGParticle* p);
void chainChomp_updateItemSparkleFly(MGEffect* effect, MGParticle* p);
void chainChomp_drawItemSparkleOnHud(MGParticle* p, MGEffect* effect);
void chainChomp_stopItemSparkles(void);
void chainChomp_stopItemSparkles2(void);
void wallBall_spawnNoteBlockBurst(MGWeatherCtx* ctx, Vec* pos);
void wallBall_spawnNoteBlockBurstEffect(MGWeatherCtx* ctx, Vec* pos);
void wallBall_initNoteBlockBurst(MGWeatherEffect* effect, MGWeatherCtx* ctx, Vec* pos);
void wallBall_placeNoteParticle(MGWeatherEffect* effect, MGParticle* p);
void wallBall_placeBounceParticle(MGWeatherEffect* effect, MGParticle* p);
BOOL wallBall_updateNoteBlockBurst(MGEffect* base);
void wallBall_updateNoteParticle(MGWeatherEffect* effect, MGParticle* p);
void wallBall_updateBounceParticle(MGWeatherEffect* effect, MGParticle* p);
void wallBall_clearNoteBlockBurst(void);
void wallBall_clearNoteBlockBurst2(void);
void starDash_startSparks(s8 index);
void starDash_spawnSparksEffect(s8 index);
void starDash_initSparksEffect(MGEffect* effect);
void starDash_setupSparks(MGEffect* effect, s8 index);
void starDash_resetSparkParticle(MGParticle* p);
void starDash_randomizeSparkOrigin(MGParticle* p);
int starDash_updateSparks(MGEffect* effect);
void starDash_placeSparkParticle(MGParticle* p);
void starDash_offsetSparkToBone(MGParticle* p);
void starDash_stopSparks(int index);
void starDash_stopSparks2(s8 index);
void starDash_stopAllSparks(void);
void starDash_stopAllSparks2(void);
void starDash_spawnDust(Vec* pos);
void starDash_spawnDustEffect(Vec* pos);
void starDash_initDustParticles(MGEffect* effect, Vec* pos);
int starDash_updateDust(MGEffect* effect);
void starDash_stopDust(void);
void barrelBatter_spawnBarrelExplosion(s8 index);
void barrelBatter_spawnBarrelExplosionEffect(s8 index);
void barrelBatter_initBarrelExplosion(MGEffect* effect);
void barrelBatter_setupBarrelExplosion(MGEffect* effect, s32 barrelIndex);
void barrelBatter_placeExplosionFlash(MGParticle* p);
void barrelBatter_attachExplosionToBone(MGParticle* p);
int barrelBatter_updateBarrelExplosion(MGEffect* effect);
void barrelBatter_updateExplosionFlash(MGEffect* effect, MGParticle* p);
void barrelBatter_updateExplosionEmber(MGEffect* effect, MGParticle* p);
void barrelBatter_releaseBarrelExplosion(s8 index);
void barrelBatter_clearBarrelExplosion(s8 index);
void barrelBatter_clearExplosionParticle(MGParticle* p);
void barrelBatter_stopBarrelExplosions(void);
void chainChomp_spawnLaunchFlash(void);
void chainChomp_spawnLaunchFlashEffect(void);
void chainChomp_initLaunchFlash(MGEffect* effect);
int chainChomp_updateLaunchFlash(MGEffect* effect);
void chainChomp_placeLaunchFlash(MGParticle* p);
void chainChomp_stopLaunchFlash(void);
void wallBall_spawnWallHitPuff(Vec* pos, u8 flag);
void wallBall_spawnWallHitPuffEffect(Vec* pos, u8 flag);
void wallBall_initWallHitPuff(MGEffect* effect, Vec* pos, u8 flag);
int wallBall_updateWallHitPuff(MGEffect* effect);
void wallBall_stopWallHitPuff(void);
void barrelBatter_spawnMachineSparks(s32 frames, Vec* start);
void barrelBatter_spawnMachineSparksEffect(s32 frames, Vec* start);
void barrelBatter_initMachineSparks(MGPathEffect* effect, s32 frames, Vec* start);
void barrelBatter_updateMachineSparkPos(MGPathEffect* effect);
void barrelBatter_respawnMachineSpark(MGPathEffect* effect, MGParticle* p);
int barrelBatter_updateMachineSparks(MGPathEffect* effect);
void barrelBatter_stopMachineSparks(void);
void barrelBatter_spawnReleaseRing(Vec* pos);
void barrelBatter_spawnReleaseRingEffect(Vec* pos);
void barrelBatter_initReleaseRing(MGEffect* effect, Vec* pos);
int barrelBatter_updateReleaseRing(MGEffect* effect);
void barrelBatter_stopReleaseRing(void);
void minigameWinnerStars_setWinners(s32* values, s32 count);
void minigameWinnerStars_spawn(void);
void minigameWinnerStars_spawnOne(s8 index);
void minigameWinnerStars_initEffect(MGStarEffect* effect);
void minigameWinnerStars_resetParticle(MGStarEffect* effect, MGParticle* p);
void minigameWinnerStars_getLaunchVelocity(MGParticle* p, f32 degrees);
int minigameWinnerStars_update(MGStarEffect* effect);
E(u8, BOOL) minigameWinnerStars_rollTurn(void);
void minigameWinnerStars_setupMtx(MGStarEffect* effect, MGParticle* p);
void minigameWinnerStars_drawQuad(MGParticle* p);
void minigameWinnerStars_beginDraw(void);
void minigameWinnerStars_endDraw(void);
void minigameWinnerStars_stop(void);
void piranhaPanic_spawnBombExplosion(Vec* pos);
void piranhaPanic_spawnBombExplosionEffect(Vec* pos);
void piranhaPanic_initBombExplosion(MGEffect* effect, Vec* pos);
int piranhaPanic_updateBombExplosion(MGEffect* effect);
void piranhaPanic_stopBombExplosion(void);

#endif // !__GAME_MINIGAME_MINIGAME_EFFECTS_H_
