#ifndef __EFFECTS_PARTICLE_EFFECTS_H_
#define __EFFECTS_PARTICLE_EFFECTS_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "Dolphin/mtx.h"
#include "main/effects/dust.h"
#include "game/animation/firework_point.h"

typedef struct FlareParams {
    /*0x00*/ u32 texture;
    /*0x04*/ s32 texIndex;
    /*0x08*/ s32 size;
    /*0x0C*/ s32 endSize;
    /*0x10*/ s32 peakAlpha;
    /*0x14*/ s32 life;
    /*0x18*/ u32 _18[8];
    /*0x38*/ u32 red;
    /*0x3C*/ u32 green;
    /*0x40*/ u32 blue;
} FlareParams;

/* ParticleGroup.type: which effect a group belongs to. spawn* functions find a group of their type and add to it. */
typedef enum PARTICLE_GROUP_TYPE {
    PARTICLE_GROUP_TYPE_BOUNCE = 1,
    PARTICLE_GROUP_TYPE_FIREWORK = 4,
    PARTICLE_GROUP_TYPE_BURST = 5,
    PARTICLE_GROUP_TYPE_FADING_FLARE = 7,
    PARTICLE_GROUP_TYPE_FIREBALL = 8,
    PARTICLE_GROUP_TYPE_PEACH_STAR = 9,
    PARTICLE_GROUP_TYPE_DAISY_STAR = 0xA,
    PARTICLE_GROUP_TYPE_RADIAL = 0xB,
    PARTICLE_GROUP_TYPE_ROTATING = 0xC,
    PARTICLE_GROUP_TYPE_WATER_SPLASH = 0xE,
    PARTICLE_GROUP_TYPE_SPARK = 0xF,
} PARTICLE_GROUP_TYPE;

typedef struct ParticleNode {
    /*0x00*/ struct ParticleNode* next;
    /*0x04*/ Vec pos;
    /*0x10*/ Vec vel;
    /*0x1C*/ Vec acc;
    /*0x28*/ f32 _28;
    /*0x2C*/ s32 _2C;
    /*0x30*/ s32 _30;
    /*0x34*/ f32 _34;
    /*0x38*/ f32 sizeX;
    /*0x3C*/ f32 sizeY;
    /*0x40*/ u8 colorR;
    /*0x41*/ u8 colorG;
    /*0x42*/ u8 colorB;
    /*0x43*/ u8 alpha;
    /*0x44*/ u8 _44[4];
    /*0x48*/ s16 delay;
    /*0x4A*/ s16 life;
    /*0x4C*/ u8 kind;
    /*0x4D*/ u8 texIndex;
    /*0x4E*/ u8 uvIndex; // first corner's row in particleQuadTexCoords (drawParticleQuad)
    /*0x4F*/ u8 _4F;
    /*0x50*/ f32 sizeStep;
    /*0x54*/ s32 alphaStep;
    /*0x58*/ u8 _58[8];
} ParticleNode; // size: 0x60; effects lay their own node struct over this

typedef struct ParticleGroup {
    /*0x00*/ struct ParticleGroup* prev;
    /*0x04*/ struct ParticleGroup* next;
    /*0x08*/ BOOL (*update)(u8* group);
    /*0x0C*/ ParticleNode* nodes;
    /*0x10*/ u32 texture;
    /*0x14*/ u16 kind : 4;
    /*0x14*/ u16 count : 12;
    /*0x16*/ u8 priority;
    /*0x17*/ u8 active : 1;
    /*0x17*/ u8 type : 7;
    /*0x18*/ u8 zWrite; // the rest belongs to the effect: this is the burst particles' use
    /*0x19*/ u8 _19[3];
    /*0x1C*/ f32 alphaScale; // charge particles
    /*0x20*/ u8 _20[0x40];
} ParticleGroup; // size: 0x60

typedef struct ParticleSpawnParams {
    /*0x00*/ u32 texture;
    /*0x04*/ s32 texIndex;
    /*0x08*/ s32 count;
    /*0x0C*/ s32 life;
    /*0x10*/ Vec vel;
    /*0x1C*/ f32 velScale;
    /*0x20*/ Vec acc;
    /*0x2C*/ f32 accScale;
    /*0x30*/ f32 sizeStart;
    /*0x34*/ f32 sizeEnd;
    /*0x38*/ s32 alphaStart;
    /*0x3C*/ s32 alphaEnd;
    /*0x40*/ Vec pos;
    /*0x4C*/ u8 color[3];
    /*0x4F*/ u8 _4F;
} ParticleSpawnParams; // size: 0x50

/* The params structs below multiply sizes, speeds, factors and angles (in degrees) by 100000.
 * A pair is a {min, max} range that each particle picks from. */

// Sprites that tumble and fall: grass blades and confetti.
typedef struct RotatingParticleParams {
    /* 0x00 */ void* texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 life[2];
    /* 0x14 */ s32 speed[2];
    /* 0x1C */ s32 spin[2]; // degrees per frame
    /* 0x24 */ s32 size[2];
    /* 0x2C */ s32 gravity;
    /* 0x30 */ u32 color; // RGBA; its alpha is the alpha to fade in to
    /* 0x34 */ s32 fadeInStep;
    /* 0x38 */ s32 fadeOutStep;
    /* 0x3C */ s32 additive;
    /* 0x40 */ s32 azimuth[2]; // both ranges are only used with a direction
    /* 0x48 */ s32 elevation[2];
    /* 0x50 */ s32 depthTest;
} RotatingParticleParams; // size: 0x54

// Streaks that fly out of a point in every direction.
typedef struct RadialParticleParams {
    /* 0x00 */ void* texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 undelayedCount; // particles that start at once
    /* 0x10 */ s32 maxDelay;       // for the others
    /* 0x14 */ s32 life[2];
    /* 0x1C */ s32 speed[2];
    /* 0x24 */ s32 accel[2];
    /* 0x2C */ s32 startWidth[2];
    /* 0x34 */ s32 startLength[2];
    /* 0x3C */ s32 endWidth[2];
    /* 0x44 */ s32 endLength[2];
    /* 0x4C */ u32 color;
} RadialParticleParams; // size: 0x50

// Particles drawn in towards a point.
typedef struct ChargeParticleParams {
    /* 0x00 */ u32 texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 halfSize;
    /* 0x10 */ s32 life[2];
    /* 0x18 */ s32 delay[2];
    /* 0x20 */ s32 pull[2];     // fraction of the distance left after a frame
    /* 0x28 */ s32 pullStep[2]; // added to pull every frame
    /* 0x30 */ s32 peakAlpha;
    /* 0x34 */ s32 fadeInFrames;
    /* 0x38 */ s32 fadeOutFrames;
    /* 0x3C */ u32 color;
} ChargeParticleParams; // size: 0x40

// Particles that spread out from the ball, close in on a target and scatter from it.
typedef struct DaisyStarParams {
    /* 0x00 */ u32 texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 maxDelay;
    /* 0x10 */ s32 frames;            // frames until the target
    /* 0x14 */ s32 travelTime[2];     // fraction of frames
    /* 0x1C */ s32 spreadTime[2];     // fraction of the travel time
    /* 0x24 */ s32 scatterFrames[2];
    /* 0x2C */ s32 fadeFrames[2];
    /* 0x34 */ s32 size[2];
    /* 0x3C */ s32 elevation[2];
    /* 0x44 */ s32 azimuth[2];
    /* 0x4C */ s32 radius[2];
    /* 0x54 */ s32 tilt[2];
    /* 0x5C */ s32 swirlSpeed[2];     // degrees per frame around the path
    /* 0x64 */ s32 travelRadius[2];   // scales radius before the target
    /* 0x6C */ s32 scatterRadius[2];  // scales radius after it
    /* 0x74 */ s32 spreadDistance[2]; // fraction of the path covered while spreading out
    /* 0x7C */ s32 targetOffset[2];
} DaisyStarParams; // size: 0x84

// A row of glowing sprites whose last ones shrink to tailSize.
typedef struct FireballParams {
    /* 0x00 */ u32 texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 tailCount;
    /* 0x10 */ s32 size;
    /* 0x14 */ s32 tailSize;
    /* 0x18 */ s32 length;
    /* 0x1C */ s32 center; // the part of length behind the start
    /* 0x20 */ s32 brightness;
    /* 0x24 */ s32 glowTexIndex[1]; // one per sprite (count entries)
} FireballParams;

typedef struct SkidMarkParams {
    /* 0x00 */ void* texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 width;
    /* 0x0C */ s32 peakAlpha;
    /* 0x10 */ s32 life;
} SkidMarkParams; // size: 0x14

typedef struct FireworkParams {
    /* 0x00 */ u32 texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 size;
    /* 0x0C */ s32 radius;
    /* 0x10 */ s32 radiusDivisor; // the first frame's speed is radius / this
    /* 0x14 */ s32 drag;
    /* 0x18 */ s32 gravity;
    /* 0x1C */ s32 startAlpha;
    /* 0x20 */ s32 fadeStep;
    /* 0x24 */ s32 trailLength;
    /* 0x28 */ s32 trailWidthPercent;
    /* 0x2C */ s32 batchCount;    // sparks take turns, in this many batches
    /* 0x30 */ s32 spawnInterval; // frames between batches
    /* 0x34 */ s32 sparkBaseColor;
    /* 0x38 */ s32 sparkColorScale;
    /* 0x3C */ s32 flashAlpha;
    /* 0x40 */ s32 flashFrames;
    /* 0x44 */ s32 flashColorAdd;
} FireworkParams; // size: 0x48

typedef struct DriftParams {
    /* 0x00 */ u32 texture;
    /* 0x04 */ s32 tex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 frameCount;
    /* 0x10 */ s32 size[2];
    /* 0x18 */ s32 speed;
    /* 0x1C */ s32 delay;
    /* 0x20 */ s32 lifeVar;
    /* 0x24 */ s32 elevation[2];
    /* 0x2C */ s32 azimuth[2];
    /* 0x34 */ s32 fadeAge;
    /* 0x38 */ s32 target[2]; /* pitch end Z or swing timing range */
    /* 0x40 */ s32 angle[2];
} DriftParams; // size: 0x48

// A puff of particles left behind the ball by the Bowser and Wario star swings, spread in a ring
// around its direction of travel. Sizes, speeds, factors and angles are multiplied by 100000.
typedef struct BallTrailParams {
    /* 0x00 */ u32 texture;
    /* 0x04 */ s32 texIndex;
    /* 0x08 */ s32 count; // 1 puts the particle on the ball instead of on the ring
    /* 0x0C */ s32 scale;
    /* 0x10 */ s32 speed;
    /* 0x14 */ s32 velocityFactor;
    /* 0x18 */ s32 life;
    /* 0x1C */ s32 fadeInFrames;
    /* 0x20 */ s32 initialScaleFactor;
    /* 0x24 */ s32 finalScaleFactor;
    /* 0x28 */ s32 peakAlpha;
    /* 0x2C */ s32 tiltSpread; // degrees
    /* 0x30 */ u32 color;
    /* 0x34 */ s32 spreadSpeed[2]; // {min, max} away from the ring's centre
    /* 0x3C */ s32 ringRadius;
} BallTrailParams; // size: 0x40

void spawnBallTrailParticles(Vec* pos, Vec* dir, u8* params); // BallTrailParams
void spawnPeachStarEffect(Vec* start, Vec* end, DriftParams* params);
BOOL updateAndDrawSparkParticles(u8* group);
void spawnSparkParticles(ParticleSpawnParams* src);

void freeParticleList(void* particles);
ParticleGroup* allocParticleNodes(void* buf, int count, int requireAll);
void freeParticleGroupsOfType(u8 arg0);
BOOL particleGroupTypeExists(u8 id);
void freeParticleEffect(void* effect);
void* findParticleGroup(int arg0, u8 arg1);
#define PARTICLE_PRIORITY_DEFAULT US_JP_DEMO(0x80, 0x80, 0) // most effects; the demos pass 0
void* allocParticleEffect(void* update, int priority, int kind, int count, int requireAll, u8 type);

void setParticleXform(f32 scaleX, f32 scaleY, f32 rot);

void resetParticleSystem(void);
void updateAndDrawParticles(void);
void initParticleSystem(void);

extern u16 particleQuadTexCoords[];
extern FlareParams flareParams;
void setParticleViewMtx(Mtx src);
void getParticleViewMtx(Mtx dest);
void getParticleRotationMtx(Mtx dest);
void loadParticleTexture(void* file, int idx, int wrapS, int wrapT);
f32 particleSin(s32 angle);
f32 particleCos(s32 angle);
void spawnBouncingParticles(s32 count, u32 color, Vec* start, Vec* direction, f32 speed, u32 spawnFrames, f32 size, s32 texture);
void spawnFlareBurstAtBone(u16 id, s32 player, s32 other, RadialParticleParams* params);
void spawnFadingFlare(Vec* pos);
void spawnFlareBurst(Vec* pos, RadialParticleParams* params);
void* sortParticleList(void* head, s32 count);
void spawnParticleBurst(Vec* position, Vec* direction, void* config, s32 id);
void spawnAlignedParticleBurst(Vec* start, Vec* dir, Vec* vel, ParticleBurstParams* params, int id);
void spawnFireball(Vec* start, Vec* dir, void* header);
void spawnSkidMark(Vec* pos, s32 id, SkidMarkParams* params);
BOOL extendSkidMark(Vec* src, s32 id);
void setPeachStarEffectTarget(Vec* target);
void spawnDaisyStarEffect(Vec* from, Vec* to, DaisyStarParams* params);
void setDaisyStarEffectTarget(Vec* target);
void spawnRotatingParticles(Vec* pos, Vec* dirIn, RotatingParticleParams* params);
void spawnFirework(Vec* from, Vec* to, FireworkParams* params, FireworkPoint* pattern, u32* colors, ParticleBurstParams* sparkParams, s32 flash);
void setParticleGroupAlpha(u8 id, f32 value);
void sortParticleGroupByDepth(struct ParticleGroup* group);
void spawnChargeParticles(f32 scale, Vec* origin, Vec* target, ChargeParticleParams* params, u8 id);

#endif // !__EFFECTS_PARTICLE_EFFECTS_H_
