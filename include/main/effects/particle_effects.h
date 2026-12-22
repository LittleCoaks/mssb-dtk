#ifndef __EFFECTS_PARTICLE_EFFECTS_H_
#define __EFFECTS_PARTICLE_EFFECTS_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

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
    /*0x4E*/ u8 _4E[2];
    /*0x50*/ f32 sizeStep;
    /*0x54*/ s32 alphaStep;
} ParticleNode;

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
    /*0x18*/ u8 _18;
    /*0x19*/ u8 _19[3];
    /*0x1C*/ f32 _1C;
    /*0x20*/ u8 _20[0x40];
} ParticleGroup;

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

typedef struct DriftParams {
    /* 0x00 */ u32 texture;
    /* 0x04 */ s32 tex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 frameCount;
    /* 0x10 */ s32 size[2];
    /* 0x18 */ s32 speed;
    /* 0x1C */ s32 delay;
    /* 0x20 */ s32 lifeVar;
    /* 0x24 */ s32 yaw[2];
    /* 0x2C */ s32 pitch[2];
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
void* allocParticleEffect(void* update, int priority, int kind, int count, int requireAll, u8 type);

void setParticleXform(f32 scaleX, f32 scaleY, f32 rot);

void resetParticleSystem(void);
void updateAndDrawParticles(void);
void initParticleSystem(void);

#endif // !__EFFECTS_PARTICLE_EFFECTS_H_
