#ifndef __MODEL_BODY_PHYSICS_H_
#define __MODEL_BODY_PHYSICS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "main/model/actor_object.h"
#include "main/model/character_model.h"

/*
 * The types of main/model/body_physics.c, which the debug scenes also use.
 */

/*
 * A rigid rod (the inertia of a solid cylinder), set up by rodInit or rodInitY. Vectors are in world
 * space unless the name says `local`.
 */
typedef struct RigidBody {
    /* 0x000 */ Vec endA;         // rod ends, local
    /* 0x00C */ Vec endB;
    /* 0x018 */ Vec rod;          // endA - endB
    /* 0x024 */ f32 mass;
    /* 0x028 */ f32 invMass;
    /* 0x02C */ f32 radius;
    /* 0x030 */ Vec inertia;      // diagonal of the local inertia tensor
    /* 0x03C */ Vec invInertia;
    /* 0x048 */ f32 timeStep;     // one frame / substeps
    /* 0x04C */ s32 substeps;
    /* 0x050 */ f32 drag;
    /* 0x054 */ f32 restitution;
    /* 0x058 */ Mtx mtx;          // local to world
    /* 0x088 */ Mtx rot;
    /* 0x0B8 */ Mtx invRot;
    /* 0x0E8 */ Vec pos;
    /* 0x0F4 */ Quaternion quat;
    /* 0x104 */ Vec force;
    /* 0x110 */ Vec localForce;
    /* 0x11C */ Vec vel;
    /* 0x128 */ Vec localVel;
    /* 0x134 */ Vec localTorque;
    /* 0x140 */ Vec localSpin;    // angular velocity
    /* 0x14C */ E(u8, BOOL) contactA; // endA rests on the ground
    /* 0x14D */ E(u8, BOOL) contactB;
    /* 0x14E */ u8 axis;          // 0-2: the local axis the rod lies on
    /* 0x14F */ u8 _14F;
    /* 0x150 */ f32 step;         // current substep length
} RigidBody; // size: 0x154

/* Tuning for rodSumForcesGroundSpring, in 1/100000ths. */
typedef struct RigidBodyTuning {
    /* 0x00 */ s32 groundSpring;
    /* 0x04 */ s32 groundDamping;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 maxGroundForce;
    /* 0x10 */ s32 minGroundForce;
    /* 0x14 */ s32 minTorque;
    /* 0x18 */ s32 maxDepth;
    /* 0x1C */ s32 maxSpin;
    /* 0x20 */ s32 groundFriction;
} RigidBodyTuning;

/* One point mass of a rope. */
typedef struct RopeNode {
    /* 0x00 */ f32 mass;
    /* 0x04 */ f32 invMass;
    /* 0x08 */ f32 floorY;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec prevPos;
    /* 0x24 */ Vec vel;
    /* 0x30 */ Vec force;
    /* 0x3C */ u32 pinned;
} RopeNode; // size: 0x40

/* Set by ropeSetDefaults. */
typedef struct RopeParams {
    /* 0x00 */ f32 restLength; // of one link
    /* 0x04 */ f32 floorPush;  // share of the depth below floorY undone per step
    /* 0x08 */ f32 stiffness;
    /* 0x0C */ f32 damping;
    /* 0x10 */ f32 friction;
    /* 0x14 */ f32 drag;
    /* 0x18 */ f32 timeStep;   // one frame / substeps
    /* 0x1C */ f32 timeStepSq;
    /* 0x20 */ s32 substeps;
    /* 0x24 */ f32 velScale;   // 1 / (2 * timeStep)
} RopeParams; // size: 0x28

/* substeps comes last: batSim_init only matches when it is evaluated last. */
void rodInit(RigidBody* obj, s32 axis, f32 length, f32 center, f32 radius, f32 mass, s32 substeps);
f32 (*rodUpdateMatrices(RigidBody* obj))[4];
void rodInitY(RigidBody* obj, f32 length, f32 center, f32 radius, f32 mass);
void rodApplyForce(RigidBody* obj, Vec* force, f32 unused);
s32 rodStepGroundSpring(RigidBody* obj, RigidBodyTuning* tuning);
s32 rodStepBounce(RigidBody* obj);
void ropeStep(RopeParams* rope, RopeNode* nodes, s32 count, Vec* wind);
RopeNode* ropeInit(s32 count, RopeParams* rope, RopeNode* nodes, f32 floorY, f32 mass);
void ropeSetDefaults(RopeParams* rope);

void startBodyHoldTask(RigidBody* body, int objectIndex, void (*callback)(BOOL), u16 bone, void* handTrack);
void startTrackedBody(CharacterModel* anim, ActorObjectEntry* entry, s32 slot);
void trackedBodyStop(void);

#endif // !__MODEL_BODY_PHYSICS_H_
