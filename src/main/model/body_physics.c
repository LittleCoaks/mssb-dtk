#include <string.h>
#include <math.h>
#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "main/system/scene_task_list.h"
#include "main/model/File_0x8001b80c.h"
#include "main/model/hand_items.h"
#include "main/model/File_0x800bdd74.h"
#include "C3/actor.h"
#include "C3/skinning.h"

#define BONE_NONE 0xFFFF

#define FRAME_RATE 60.0f
#define FRAME_TIME (1.0f / 60.0f)
#define GRAVITY 9.80665f
#define TUNING_SCALE 100000.0f // RigidBodyTuning holds fixed-point values
#define ROD_SAMPLES 10 // drag acts at the points 0..ROD_SAMPLES along a rod
#define HAND_TRACK_RELEASE 0x10000000 // getHandTrackFlags: the hand has let go

#include "main/model/character_model.h"
#define HUGE_ANIM_OBJECT_T CharacterModel
#include "HugeAnimStruct.h"

// .text 0x80037054-0x80039AA8: one translation unit by its literal pool (docs/splits.md,
// 2026-11-20). Three small simulations, stepped from 60 Hz frames: a rigid rod (RigidBody),
// a rope of point masses (RopeNode), and the body that takes over a tracked bone (TrackCapture).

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

#define RIGID_BODY_STATE_SIZE (sizeof(RigidBody) - sizeof(f32)) // all but `step`

/* Ground contact of one rod end. */
typedef enum RodContact {
    CONTACT_TOO_DEEP = -1,
    CONTACT_NONE = 0,
    CONTACT_TOUCHING = 1,
} RodContact;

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

/* DrawingSceneStruct task that follows a bone and releases the body with its motion (startBodyHoldTask). */
typedef struct RigidBodyTask {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ void (*callback)(BOOL);
    /* 0x18 */ RigidBody* body;
    /* 0x1C */ void* handTrack;
    /* 0x20 */ Vec pos; // the bone's, last frame
    /* 0x2C */ Quaternion quat;
    /* 0x3C */ u16 bone;
    /* 0x3E */ u8 objectIndex;
} RigidBodyTask; // size: 0x40

typedef enum TrackState {
    TRACK_STATE_IDLE = -1,
    TRACK_STATE_START = 0,
    TRACK_STATE_MEASURE = 1,
    TRACK_STATE_RELEASED = 2, // first simulated frame
} TrackState;

/* Capture state of the tracked actor (trackedBodyUpdate). */
typedef struct TrackCapture {
    /* 0x00 */ Mtx mtx;
    /* 0x30 */ Vec spin;
    /* 0x3C */ Vec vel;
    /* 0x48 */ Vec center;  // the body's center, local to the bone
    /* 0x54 */ Vec ends[2]; // local
    /* 0x6C */ Vec inertia;
    /* 0x78 */ E(s32, TrackState) state; // 3 after the first simulated frame
    /* 0x7C */ s32 srcBone; // + slot
    /* 0x80 */ s32 dstBone;
    /* 0x84 */ s32 _84;
} TrackCapture; // size 0x88

Vec trackedBodyAddedVel = { 0.0f, 0.0f, 0.0f };
Vec trackedBodyFixedVel = { 0.0f, 0.0f, 0.0f };
TrackCapture trackedBody = {
    { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f } },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, -0.89597f, 0.0f },
    { { 0.0f, -0.89597f, 0.0f }, { 0.0f, 0.89597f, 0.0f } },
    { 0.23933218f, 0.02711064f, 0.23933218f },
    TRACK_STATE_START,
    0x19,
    0x24,
    0,
};

s16 lbl_803CB818 = -1;
f32 trackedBodyTimeScale = 1.0f;
s32 lbl_803CB820 = -1;
f32 trackedBodyVelScale = 0.25f;

/* .sbss is laid out in reverse declaration order. */
u8 lbl_803CBCA2;
u8 trackedBodyHasBounced;
u8 trackedBodyUseFixedVel;

s32 rodSumForcesGroundSpring(RigidBody* obj, RigidBodyTuning* tuning);
void rodSumForcesSampled(RigidBody* obj);
void rodPlaceOnBone(RigidBody* obj, Vec* bonePos, Quaternion* boneQuat, Vec* prevPos, Quaternion* prevQuat);
void trackedBodyUpdate(CharacterModel* anim, Actor* actor, u8 slot);
void releasedBodyStep(TrackCapture* body, f32 ground, f32 restLimit);

/* Advances a body one frame, with the ground as a spring (rodSumForcesGroundSpring). World y points up. */
s32 rodStepGroundSpring(RigidBody* obj, RigidBodyTuning* tuning) {
    Vec move;
    f32 maxSpin;
    Vec accel;
    Vec spinChange;
    f32 spin;
    Quaternion q;
    f32 timeLeft;
    RigidBody body;

    obj->step = obj->timeStep;
    timeLeft = FRAME_TIME;
    memcpy(&body, obj, sizeof(RigidBody));
    do {
        rodSumForcesGroundSpring(&body, tuning);
        PSVECScale(&body.force, body.invMass * body.step, &accel);
        PSVECAdd(&body.vel, &accel, &body.vel);
        PSVECScale(&body.vel, body.step, &move);
        PSVECAdd(&body.pos, &move, &body.pos);
        maxSpin = (f32)tuning->maxSpin / TUNING_SCALE;
        spinChange.x = body.inertia.x * body.localSpin.x;
        spinChange.y = body.inertia.y * body.localSpin.y;
        spinChange.z = body.inertia.z * body.localSpin.z;
        PSVECCrossProduct(&body.localSpin, &spinChange, &spinChange);
        PSVECSubtract(&body.localTorque, &spinChange, &spinChange);
        spinChange.x = spinChange.x * body.invInertia.x;
        spinChange.y = spinChange.y * body.invInertia.y;
        spinChange.z = spinChange.z * body.invInertia.z;
        PSVECScale(&spinChange, body.step, &spinChange);
        PSVECAdd(&body.localSpin, &spinChange, &body.localSpin);
        if (maxSpin) {
            spin = PSVECMag(&body.localSpin);
            if (spin > maxSpin) {
                PSVECScale(&body.localSpin, maxSpin / spin, &body.localSpin);
            }
        }
        memcpy(&q, &body.localSpin, sizeof(Vec));
        q.w = 0.0f;
        PSQUATMultiply(&body.quat, &q, &q);
        PSQUATScale(&q, 0.5f * body.step, &q);
        PSQUATAdd(&body.quat, &q, &body.quat);
        PSMTXQuat(body.rot, &body.quat);
        PSMTXInverse(body.rot, body.invRot);
        PSMTXTransApply(body.rot, body.mtx, body.pos.x, body.pos.y, body.pos.z);
        PSMTXMultVec(body.invRot, &body.vel, &body.localVel);
        timeLeft -= body.step;
    } while (timeLeft > 0.0f);
    memcpy(obj, &body, sizeof(RigidBody));
    return 0;
}

/* Sums the forces on a body: drag, gravity, and the ground at y = 0 under each end. */
s32 rodSumForcesGroundSpring(RigidBody* obj, RigidBodyTuning* tuning) {
    Vec worldPoints[2];
    Vec points[2];
    Vec pointVel;
    Vec force;
    Vec slip;
    Vec oldForce;
    Vec torque;
    Vec down;
    f32 groundSpring = tuning->groundSpring / TUNING_SCALE;
    f32 groundDamping = tuning->groundDamping / TUNING_SCALE;
    f32 maxGroundForce = tuning->maxGroundForce / TUNING_SCALE;
    f32 minGroundForce = tuning->minGroundForce / TUNING_SCALE;
    f32 minTorque = tuning->minTorque / TUNING_SCALE;
    f32 maxDepth = tuning->maxDepth / TUNING_SCALE;
    f32 groundFriction = tuning->groundFriction / TUNING_SCALE;
    f32 push;
    f32 mag;
    s32 i;

    memcpy(&oldForce, &obj->force, sizeof(Vec));
    memset(&obj->force, 0, sizeof(Vec));
    memset(&obj->localForce, 0, sizeof(Vec));
    memset(&obj->localTorque, 0, sizeof(Vec));
    down.z = 0.0f;
    down.x = 0.0f;
    down.y = -obj->radius;
    PSMTXMultVec(obj->invRot, &down, &down);
    PSVECScale(&obj->vel, -obj->drag, &force);
    PSVECAdd(&obj->force, &force, &obj->force);
    PSVECScale(&obj->localSpin, -obj->drag, &torque);
    ((f32*)&torque)[obj->axis] = 0.0f;
    PSVECAdd(&obj->localTorque, &torque, &obj->localTorque);

    i = 2;
    while (i-- != 0) {
        PSVECAdd(i == 1 ? &obj->endB : &obj->endA, &down, &points[i]);
        PSMTXMultVec(obj->mtx, &points[i], &worldPoints[i]);
        memset(&force, 0, sizeof(Vec));
        force.y = -worldPoints[i].y;
        if (force.y >= 0.0f) {
            if (maxDepth && force.y > maxDepth) {
                force.y = maxDepth;
            }
            PSVECCrossProduct(&points[i], &obj->localSpin, &pointVel);
            PSMTXMultVec(obj->rot, &pointVel, &pointVel);
            PSVECAdd(&obj->vel, &pointVel, &pointVel);
            push = groundSpring * force.y + groundDamping * -pointVel.y;
            force.y = push;
            mag = fabs(push);
            if (maxGroundForce && mag > maxGroundForce) {
                force.y = maxGroundForce * (push / mag);
            } else if (mag < minGroundForce) {
                continue;
            }
            if (groundFriction) {
                slip.x = -pointVel.x;
                slip.y = 0.0f;
                slip.z = -pointVel.z;
                PSVECScale(&slip, groundFriction, &slip);
                force.x = force.x + slip.x;
                force.z = force.z + slip.z;
            }
            PSVECAdd(&obj->force, &force, &obj->force);
            PSMTXMultVec(obj->invRot, &force, &force);
            PSVECCrossProduct(&points[i], &force, &torque);
            PSVECAdd(&obj->localTorque, &torque, &obj->localTorque);
        }
    }

    force.x = 0.0f;
    force.y = -GRAVITY * obj->mass;
    force.z = 0.0f;
    PSVECAdd(&obj->force, &force, &obj->force);
    if (PSVECMag(&obj->localTorque) < minTorque) {
        memset(&obj->localTorque, 0, sizeof(Vec));
    }
    return 0;
}

/* Sets up a rod along one local axis. `center` is the share of the length on endB's side of the center of mass. */
void rodInit(RigidBody* obj, s32 axis, s32 substeps, f32 length, f32 center, f32 radius, f32 mass) {
    obj->axis = axis;
    obj->endB.x = 0.0f;
    obj->endB.y = 0.0f;
    obj->endB.z = 0.0f;
    ((f32*)&obj->endB)[axis] = -length * center;
    obj->endA.x = 0.0f;
    obj->endA.y = 0.0f;
    obj->endA.z = 0.0f;
    ((f32*)&obj->endA)[axis] = length + ((f32*)&obj->endB)[axis];
    PSVECSubtract(&obj->endA, &obj->endB, &obj->rod);
    obj->mass = mass;
    obj->invMass = 1.0f / mass;
    obj->radius = radius;
    obj->inertia.x = obj->inertia.y = obj->inertia.z = mass * (radius * radius / 4.0f + length * length / 12.0f);
    ((f32*)&obj->inertia)[axis] = radius * (mass * radius) / 2.0f;
    obj->invInertia.x = 1.0f / obj->inertia.x;
    obj->invInertia.y = 1.0f / obj->inertia.y;
    obj->invInertia.z = 1.0f / obj->inertia.z;
    obj->substeps = substeps;
    obj->timeStep = FRAME_TIME / (f32)obj->substeps;
    obj->drag = 0.0f;
    obj->restitution = 0.5f;
    PSMTXIdentity(obj->rot);
    PSMTXIdentity(obj->invRot);
    PSMTXIdentity(obj->mtx);
    obj->pos.z = 0.0f;
    obj->pos.y = 0.0f;
    obj->pos.x = 0.0f;
    obj->quat.z = 0.0f;
    obj->quat.y = 0.0f;
    obj->quat.x = 0.0f;
    obj->quat.w = 1.0f;
    obj->localForce.z = 0.0f;
    obj->localForce.y = 0.0f;
    obj->localForce.x = 0.0f;
    obj->vel.z = 0.0f;
    obj->vel.y = 0.0f;
    obj->vel.x = 0.0f;
    obj->localVel.z = 0.0f;
    obj->localVel.y = 0.0f;
    obj->localVel.x = 0.0f;
    obj->localTorque.z = 0.0f;
    obj->localTorque.y = 0.0f;
    obj->localTorque.x = 0.0f;
    obj->localSpin.z = 0.0f;
    obj->localSpin.y = 0.0f;
    obj->localSpin.x = 0.0f;
    obj->contactB = FALSE;
    obj->contactA = FALSE;
}

void endBodyHoldTask(void) {
    removeCurrentDrawingItem();
}

/* Follows the bone until the hand track releases the body, then hands it the bone's motion. */
void bodyHoldTask(void) {
    RigidBodyTask* task = (RigidBodyTask*)currentDrawingItem;
    CharacterModel* obj;
    Actor* actor;
    u16 slot;
    Mtx mtx;
    Vec pos;
    Quaternion quat;

    obj = hugeAnimStruct.objectPtrs[task->objectIndex];
    actor = hugeAnimStruct.actorTables[0]->entries[obj->actorSlot].actor;
    if (obj != NULL) {
        slot = obj->partBones[task->bone];
    } else {
        slot = BONE_NONE;
    }
    PSMTXCopy(actor->boneArray[slot]->forwardMtx, mtx);
    mtx[2][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[0][3] = 0.0f;
    C_QUATMtx(&quat, mtx);
    getAnimRelatedCoordinates(task->objectIndex, task->bone, (struct _VecXYZ*)&pos);
    if (getHandTrackFlags(task->handTrack) & HAND_TRACK_RELEASE) {
        rodPlaceOnBone(task->body, &pos, &quat, &task->pos, &task->quat);
        currentDrawingItem->func = endBodyHoldTask;
    } else {
        memcpy(&task->pos, &pos, sizeof(Vec));
        memcpy(&task->quat, &quat, sizeof(Quaternion));
    }
}

/* Starts a task that holds a body at a bone until the hand track releases it. */
void startBodyHoldTask(RigidBody* body, int objectIndex, void (*callback)(BOOL), u16 bone, void* handTrack) {
    RigidBodyTask* task;

    if (hugeAnimStruct.objectPtrs[objectIndex] != NULL) {
        task = (RigidBodyTask*)insertSceneTask(bodyHoldTask, 0x6001);
        task->body = body;
        task->objectIndex = objectIndex;
        task->bone = bone;
        task->handTrack = handTrack;
        task->callback = callback;
    }
}

/* Applies a world-space force at endA. Callers pass a third value, which is not used. */
void rodApplyForce(RigidBody* obj, Vec* force, f32 unused) {
    Vec localForce;
    Vec point;
    Vec torque;

    PSVECScale(&obj->rod, 1.0f, &point);
    PSVECAdd(&point, &obj->endB, &point);
    PSMTXMultVec(obj->invRot, force, &localForce);
    PSVECAdd(&obj->localForce, &localForce, &obj->localForce);
    PSVECCrossProduct(&point, &localForce, &torque);
    PSVECAdd(&obj->localTorque, &torque, &obj->localTorque);
}

/* Advances a body one frame, bouncing its ends off the ground. A step that ends too deep in the
 * ground is retried at half the length. World y points down. */
s32 rodStepBounce(RigidBody* obj) {
    RigidBody* saved = obj;
    RigidBody work; // obj points here from now on
    Vec worldEnds[2];
    Vec t;
    Vec normal;
    Vec oldVel;
    Vec oldSpin;
    Vec pointVel;
    Quaternion q;
    Vec* ends[2];
    s32 contact[2];
    f32 timeLeft = obj->timeStep;
    f32 denom;
    s32 i;

    obj = &work;
    memcpy(obj, saved, RIGID_BODY_STATE_SIZE);
    ends[0] = &obj->endB;
    ends[1] = &obj->endA;
    PSMTXMultVec(obj->mtx, &obj->endB, &worldEnds[0]);
    PSMTXMultVec(obj->mtx, &obj->endA, &worldEnds[1]);
    obj->step = obj->timeStep;
    do {
        PSMTXMultVec(obj->invRot, &obj->vel, &obj->localVel);
        rodSumForcesSampled(obj);
        PSVECScale(&obj->localForce, obj->invMass * obj->step, &t);
        PSMTXMultVec(obj->rot, &t, &t);
        PSVECAdd(&obj->vel, &t, &obj->vel);
        PSVECScale(&obj->vel, obj->step, &t);
        PSVECAdd(&obj->pos, &t, &obj->pos);
        t.x = obj->inertia.x * obj->localSpin.x;
        t.y = obj->inertia.y * obj->localSpin.y;
        t.z = obj->inertia.z * obj->localSpin.z;
        PSVECCrossProduct(&obj->localSpin, &t, &t);
        PSVECSubtract(&obj->localTorque, &t, &t);
        PSVECScale(&t, obj->step, &t);
        obj->localSpin.x = t.x * obj->invInertia.x + obj->localSpin.x;
        obj->localSpin.y = t.y * obj->invInertia.y + obj->localSpin.y;
        obj->localSpin.z = t.z * obj->invInertia.z + obj->localSpin.z;
        PSVECScale(&obj->localSpin, obj->step, (Vec*)&q);
        q.w = 0.0f;
        PSQUATMultiply(&obj->quat, &q, &q);
        PSQUATScale(&q, 0.5f * obj->step, &q);
        PSQUATAdd(&obj->quat, &q, &q);
        if (q.x || q.y || q.z || q.w) {
            PSQUATNormalize(&q, &obj->quat);
        } else {
            memcpy(&obj->quat, &q, sizeof(Quaternion));
        }
        obj->localTorque.z = 0.0f;
        obj->localTorque.y = 0.0f;
        obj->localTorque.x = 0.0f;
        obj->localForce.z = 0.0f;
        obj->localForce.y = 0.0f;
        obj->localForce.x = 0.0f;
        PSMTXQuat(obj->rot, &obj->quat);
        PSMTXInverse(obj->rot, obj->invRot);
        PSMTXTransApply(obj->rot, obj->mtx, obj->pos.x, obj->pos.y, obj->pos.z);
        PSMTXMultVec(obj->mtx, &obj->endB, &worldEnds[0]);
        PSMTXMultVec(obj->mtx, &obj->endA, &worldEnds[1]);
        contact[0] = worldEnds[0].y < -obj->radius  ? CONTACT_NONE
                     : worldEnds[0].y > obj->radius ? CONTACT_TOO_DEEP
                                                      : CONTACT_TOUCHING;
        contact[1] = worldEnds[1].y < -obj->radius  ? CONTACT_NONE
                     : worldEnds[1].y > obj->radius ? CONTACT_TOO_DEEP
                                                      : CONTACT_TOUCHING;
        if (contact[0] == CONTACT_NONE) {
            obj->contactB = FALSE;
        } else if (obj->contactB) {
            contact[0] = CONTACT_NONE;
        }
        if (contact[1] == CONTACT_NONE) {
            obj->contactA = FALSE;
        } else if (obj->contactA) {
            contact[1] = CONTACT_NONE;
        }
        if (contact[0] != CONTACT_TOO_DEEP && contact[1] != CONTACT_TOO_DEEP) {
            PSMTXMultVec(obj->invRot, &obj->vel, &obj->localVel);
            memcpy(&oldVel, &obj->localVel, sizeof(Vec));
            memcpy(&oldSpin, &obj->localSpin, sizeof(Vec));
            normal.x = 0.0f;
            normal.y = 1.0f;
            normal.z = 0.0f;
            PSMTXMultVec(obj->invRot, &normal, &normal);
            i = 1;
            do {
                if (contact[i] != CONTACT_NONE) {
                    PSVECCrossProduct(&oldSpin, ends[i], &t);
                    PSVECAdd(&oldVel, &t, &t);
                    PSMTXMultVec(obj->rot, &t, &pointVel);
                    if (pointVel.y > 0.0f) {
                        PSVECCrossProduct(ends[i], &normal, &pointVel);
                        pointVel.x = pointVel.x * obj->invInertia.x;
                        pointVel.y = pointVel.y * obj->invInertia.y;
                        pointVel.z = pointVel.z * obj->invInertia.z;
                        PSVECCrossProduct(&pointVel, ends[i], &pointVel);
                        denom = obj->invMass + PSVECDotProduct(&normal, &pointVel);
                        PSVECScale(&normal, (1.0f + obj->restitution) * -PSVECDotProduct(&t, &normal) / denom, &t);
                        PSVECScale(&t, obj->invMass, &pointVel);
                        PSVECAdd(&obj->localVel, &pointVel, &obj->localVel);
                        PSVECCrossProduct(ends[i], &t, &t);
                        t.x = t.x * obj->invInertia.x;
                        t.y = t.y * obj->invInertia.y;
                        t.z = t.z * obj->invInertia.z;
                        PSVECAdd(&obj->localSpin, &t, &obj->localSpin);
                    }
                    if (i != 0) {
                        obj->contactA = TRUE;
                    } else {
                        obj->contactB = TRUE;
                    }
                }
            } while (i-- != 0);
            PSMTXMultVec(obj->rot, &obj->localVel, &obj->vel);
            timeLeft -= obj->step;
            if (obj->step < timeLeft) {
                obj->step = timeLeft;
            }
            memcpy(saved, obj, RIGID_BODY_STATE_SIZE);
        } else {
            memcpy(obj, saved, RIGID_BODY_STATE_SIZE);
            obj->step *= 0.5f;
        }
    } while (timeLeft > 0.0f);
    return 0;
}

/* Adds gravity, and drag and ground support sampled along the rod. World y points down. */
void rodSumForcesSampled(RigidBody* obj) {
    Vec point;
    Vec force;
    Vec pointVel;
    Vec support;
    Vec torque;
    s32 i;

    force.x = 0.0f;
    force.y = GRAVITY * obj->mass;
    force.z = 0.0f;
    PSMTXMultVec(obj->invRot, &force, &force);
    PSVECAdd(&obj->localForce, &force, &obj->localForce);
    for (i = 0; i <= ROD_SAMPLES; i++) {
        PSVECScale(&obj->rod, (f32)i / (f32)ROD_SAMPLES, &point);
        PSVECAdd(&obj->endB, &point, &point);
        PSVECCrossProduct(&obj->localSpin, &point, &pointVel);
        PSVECAdd(&pointVel, &obj->localVel, &pointVel);
        PSVECScale(&pointVel, obj->drag, &force);
        if (obj->contactB && obj->contactA) {
            support.x = 0.0f;
            support.y = -GRAVITY * obj->mass / (2.0f * ROD_SAMPLES);
            support.z = 0.0f;
            if (i > 0 && i < ROD_SAMPLES) {
                support.y *= 2.0f;
            }
            PSMTXMultVec(obj->invRot, &support, &support);
            PSVECAdd(&force, &support, &force);
        } else if ((obj->contactB && i == 0) || (obj->contactA && i == ROD_SAMPLES)) {
            support.x = 0.0f;
            support.y = -GRAVITY * obj->mass;
            support.z = 0.0f;
            PSMTXMultVec(obj->invRot, &support, &support);
            PSVECAdd(&force, &support, &force);
        }
        PSVECAdd(&obj->localForce, &force, &obj->localForce);
        PSVECCrossProduct(&point, &force, &torque);
        PSVECAdd(&obj->localTorque, &torque, &obj->localTorque);
    }
}

/* Rebuilds the matrices from the position and rotation. */
f32 (*rodUpdateMatrices(RigidBody* obj))[4] {
    PSMTXQuat(obj->rot, &obj->quat);
    PSMTXInverse(obj->rot, obj->invRot);
    PSMTXTransApply(obj->rot, obj->mtx, obj->pos.x, obj->pos.y, obj->pos.z);
    return obj->mtx;
}

/* Places endB of a body on a bone and derives its spin from the bone's last two poses. The
 * velocity is worked out the same way, then cleared. */
void rodPlaceOnBone(RigidBody* obj, Vec* bonePos, Quaternion* boneQuat, Vec* prevPos, Quaternion* prevQuat) {
    Mtx mtx;
    Mtx prevRot;
    Vec center;
    Quaternion turn;
    f32 angle;

    center.x = -obj->endB.x;
    center.y = -obj->endB.y;
    center.z = -obj->endB.z;
    PSMTXQuat(obj->rot, boneQuat);
    PSMTXInverse(obj->rot, obj->invRot);
    PSMTXTransApply(obj->rot, obj->mtx, bonePos->x, bonePos->y, bonePos->z);
    PSMTXMultVec(obj->mtx, &center, &obj->pos);
    memcpy(&obj->quat, boneQuat, sizeof(Quaternion));
    PSMTXQuat(prevRot, prevQuat);
    PSMTXTransApply(prevRot, mtx, prevPos->x, prevPos->y, prevPos->z);
    PSMTXMultVec(mtx, &center, &center);
    PSVECSubtract(&obj->pos, &center, &center);
    PSVECScale(&center, FRAME_RATE, &obj->vel);
    PSMTXMultVec(obj->invRot, &obj->vel, &obj->localVel);
    memset(&obj->vel, 0, sizeof(Vec));
    memset(&obj->localVel, 0, sizeof(Vec));
    PSMTXQuat(mtx, boneQuat);
    PSMTXQuat(prevRot, prevQuat);
    PSMTXInverse(prevRot, prevRot);
    PSMTXConcat(mtx, prevRot, mtx);
    C_QUATMtx(&turn, mtx);
    turn.w = acos(turn.w);
    angle = FRAME_RATE * (2.0f * turn.w);
    turn.w = sin(turn.w);
    if (turn.w) {
        PSVECScale((Vec*)&turn, angle / turn.w, &obj->localSpin);
    } else {
        obj->localSpin.x = angle;
        obj->localSpin.y = 0.0f;
        obj->localSpin.z = 0.0f;
    }
}

/* Sets up a rod along the local y axis, with one substep per frame. */
void rodInitY(RigidBody* obj, f32 length, f32 center, f32 radius, f32 mass) {
    obj->endB.x = 0.0f;
    obj->endB.y = -length * center;
    obj->endB.z = 0.0f;
    obj->endA.x = 0.0f;
    obj->endA.y = length + obj->endB.y;
    obj->endA.z = 0.0f;
    PSVECSubtract(&obj->endA, &obj->endB, &obj->rod);
    obj->mass = mass;
    obj->invMass = 1.0f / mass;
    obj->radius = radius;
    obj->inertia.x = obj->inertia.z = mass * (radius * radius / 4.0f + length * length / 12.0f);
    obj->inertia.y = radius * (mass * radius) / 2.0f;
    obj->invInertia.x = obj->invInertia.z = 1.0f / obj->inertia.x;
    obj->invInertia.y = 1.0f / obj->inertia.y;
    obj->substeps = 1;
    obj->timeStep = FRAME_TIME / (f32)obj->substeps;
    obj->drag = 0.0f;
    obj->restitution = 0.5f;
    PSMTXIdentity(obj->rot);
    PSMTXIdentity(obj->mtx);
    obj->pos.z = 0.0f;
    obj->pos.y = 0.0f;
    obj->pos.x = 0.0f;
    obj->quat.z = 0.0f;
    obj->quat.y = 0.0f;
    obj->quat.x = 0.0f;
    obj->quat.w = 1.0f;
    obj->localForce.z = 0.0f;
    obj->localForce.y = 0.0f;
    obj->localForce.x = 0.0f;
    obj->vel.z = 0.0f;
    obj->vel.y = 0.0f;
    obj->vel.x = 0.0f;
    obj->localVel.z = 0.0f;
    obj->localVel.y = 0.0f;
    obj->localVel.x = 0.0f;
    obj->localTorque.z = 0.0f;
    obj->localTorque.y = 0.0f;
    obj->localTorque.x = 0.0f;
    obj->localSpin.z = 0.0f;
    obj->localSpin.y = 0.0f;
    obj->localSpin.x = 0.0f;
    obj->contactB = FALSE;
    obj->contactA = FALSE;
}

/* Sums the forces on each node: gravity, wind on the last node, the links' springs, drag and floor friction. */
void ropeSumForces(RopeParams* rope, RopeNode* nodes, s32 count, Vec* wind) {
    Vec vel;
    Vec v;
    Vec resist;
    RopeNode* node;
    RopeNode* prev;
    s32 i;
    s32 j;
    s32 link;
    f32 len;
    f32 damp;
    f32 mag;
    f32 speed;
    f32 friction;
    f32 spring;

    for (j = 0; j < count; j++) {
        memset(&nodes[j].force, 0, sizeof(Vec));
        if (nodes[j].pinned == 0) {
            nodes[j].force.y = -GRAVITY * nodes[j].mass;
        }
        if (j == count - 1) {
            PSVECAdd(&nodes[j].force, wind, &nodes[j].force);
        }
    }

    link = count;
    while (--link != 0) {
        node = &nodes[link];
        prev = &nodes[link - 1];
        PSVECSubtract(&node->pos, &prev->pos, &v);
        PSVECSubtract(&node->vel, &prev->vel, &vel);
        len = PSVECMag(&v);
        if (len != 0.0f) {
            spring = rope->stiffness * (len - rope->restLength);
            damp = rope->damping * (PSVECDotProduct(&vel, &v) / len);
            PSVECNormalize(&v, &v);
            PSVECScale(&v, -(spring + damp), &v);
            if (node->pinned == 0) {
                PSVECAdd(&node->force, &v, &node->force);
            }
            PSVECScale(&v, -1.0f, &v);
            if (prev->pinned == 0) {
                PSVECAdd(&prev->force, &v, &prev->force);
            }
        }
    }

    node = nodes;
    for (i = 0; i < count; i++) {
        if (node->pinned == 0) {
            memcpy(&vel, &node->vel, sizeof(Vec));
            memcpy(&v, &node->force, sizeof(Vec));
            PSVECScale(&v, node->invMass, &v);
            PSVECScale(&v, rope->timeStep, &v);
            PSVECAdd(&vel, &v, &vel);
            memset(&resist, 0, sizeof(Vec));
            mag = PSVECMag(&vel);
            if (mag) {
                PSVECScale(&vel, -1.0f, &v);
                PSVECNormalize(&v, &v);
                PSVECScale(&v, rope->drag * (mag * mag), &v);
                PSVECAdd(&resist, &v, &resist);
            }
            if (node->pos.y <= node->floorY) {
                if (node->force.y < 0.0f) {
                    friction = node->force.y * rope->friction;
                    if (friction < 0.0f) {
                        friction = -friction;
                    }
                    memcpy(&v, &node->force, sizeof(Vec));
                    v.y = 0.0f;
                    mag = PSVECMag(&v);
                    vel.y = 0.0f;
                    speed = PSVECMag(&vel);
                    if (speed || mag > friction) {
                        if (speed) {
                            PSVECNormalize(&vel, &v);
                        } else {
                            PSVECNormalize(&v, &v);
                        }
                        PSVECScale(&v, -friction, &v);
                        PSVECAdd(&resist, &v, &resist);
                    } else {
                        PSVECScale(&node->force, -1.0f, &v);
                        PSVECAdd(&resist, &v, &resist);
                    }
                }
            }
            PSVECAdd(&node->force, &resist, &node->force);
        }
        node++;
    }
}

/* Advances a rope one frame (Verlet integration). */
void ropeStep(RopeParams* rope, RopeNode* nodes, s32 count, Vec* wind) {
    Vec accel;
    Vec windStep;
    Vec move;
    Vec newPos;
    RopeNode* node;
    f32 timeStepSq;
    f32 velScale;
    s32 i;
    s32 step;

    PSVECScale(wind, rope->timeStep, &windStep);
    for (step = 0; step < rope->substeps; step++) {
        ropeSumForces(rope, nodes, count, &windStep);
        node = nodes;
        for (i = 0; i < count; i++) {
            PSVECScale(&node->force, node->invMass, &accel);
            velScale = rope->velScale;
            timeStepSq = rope->timeStepSq;
            PSVECScale(&node->pos, 2.0f, &newPos);
            PSVECSubtract(&newPos, &node->prevPos, &newPos);
            PSVECScale(&accel, timeStepSq, &move);
            PSVECAdd(&newPos, &move, &newPos);
            PSVECSubtract(&newPos, &node->prevPos, &node->vel);
            PSVECScale(&node->vel, velScale, &node->vel);
            memcpy(&node->prevPos, &node->pos, sizeof(Vec));
            memcpy(&node->pos, &newPos, sizeof(Vec));
            if (node->pinned == 0) {
                f32 depth = node->pos.y - node->floorY;
                if (depth < 0.0f) {
                    node->pos.y -= depth * rope->floorPush;
                    depth = node->prevPos.y - node->floorY;
                    node->prevPos.y -= depth * rope->floorPush;
                }
            }
            node++;
        }
    }
}

/* Lays out a rope straight up from the floor, with the first node pinned. */
RopeNode* ropeInit(s32 count, RopeParams* rope, RopeNode* nodes, f32 floorY, f32 mass) {
    RopeNode* node;
    f32 innerMass;
    s32 i;

    memset(nodes, 0, count * sizeof(RopeNode));
    innerMass = 2.0f * mass;
    node = nodes;
    for (i = 0; i < count; i++) {
        if (i == 0) {
            node->mass = mass;
        } else if (i == count - 1) {
            node->mass = mass;
        } else {
            node->mass = innerMass;
        }
        node->floorY = floorY;
        node->invMass = 1.0f / node->mass;
        node->pos.x = 0.0f;
        node->pos.y = rope->restLength * (f32)i + floorY;
        node->pos.z = 0.0f;
        memcpy(&node->prevPos, &node->pos, sizeof(Vec));
        node->pinned = (i == 0);
        node++;
    }
    return nodes;
}

/* Default rope tuning. */
void ropeSetDefaults(RopeParams* rope) {
    rope->restLength = 0.8f;
    rope->floorPush = 0.5f;
    rope->stiffness = 100.0f;
    rope->damping = 5.0f;
    rope->friction = 1.5f;
    rope->drag = 0.001f;
    rope->substeps = 8;
    rope->timeStep = 1.0f / rope->substeps / FRAME_RATE;
    rope->timeStepSq = rope->timeStep * rope->timeStep;
    rope->velScale = 1.0f / (2.0f * rope->timeStep);
}

void startTrackedBody(CharacterModel* anim, ActorObjectEntry* entry, s32 slot) {
    if (trackedBody.state < TRACK_STATE_START) {
        trackedBody.state = TRACK_STATE_START;
    }
    trackedBodyUpdate(anim, entry->actor, (u8)slot);
}


#define TRACK_BODY_MASS 3.375f
#define TRACK_BONE(obj, actor, bone) ((actor)->boneArray[(obj)->partBones[bone]])

/* Places the output bone where the simulated body is. */
static inline void writeTrackedBone(TrackCapture* body, CharacterModel* anim, Actor* actor, Vec* pos) {
    sBone* bone = TRACK_BONE(anim, actor, body->dstBone);

    PSMTXCopy(body->mtx, bone->forwardMtx);
    PSVECScale(&body->center, -1.0f, pos);
    PSMTXMultVec(body->mtx, pos, pos);
    bone->forwardMtx[0][3] = pos->x;
    bone->forwardMtx[1][3] = pos->y;
    bone->forwardMtx[2][3] = pos->z;
}

/* Runs the tracked body: two frames that copy the bone and measure its motion, then the free simulation. */
void trackedBodyUpdate(CharacterModel* anim, Actor* actor, u8 slot) {
    TrackCapture* body = &trackedBody;
    sBone* srcBone;
    Vec pos;
    Vec prevPos;
    Mtx rotRate;
    Mtx m;
    f32 dt = FRAME_TIME * trackedBodyTimeScale;
    s32 i;

    srcBone = TRACK_BONE(anim, actor, body->srcBone + slot);
    if (body->state < TRACK_STATE_START) {
        return;
    }
    if (body->state == TRACK_STATE_START) {
        PSMTXCopy(srcBone->forwardMtx, body->mtx);
        PSMTXMultVec(srcBone->forwardMtx, &body->center, &pos);
        body->mtx[0][3] = pos.x;
        body->mtx[1][3] = pos.y;
        body->mtx[2][3] = pos.z;
        writeTrackedBone(body, anim, actor, &pos);
        body->state++;
    } else if (body->state == TRACK_STATE_MEASURE) {
        PSMTXMultVec(srcBone->forwardMtx, &body->center, &pos);
        prevPos.x = body->mtx[0][3];
        prevPos.y = body->mtx[1][3];
        prevPos.z = body->mtx[2][3];
        PSVECSubtract(&pos, &prevPos, &body->vel);
        if (trackedBodyUseFixedVel != 0) {
            memcpy(&body->vel, &trackedBodyFixedVel, sizeof(Vec));
        } else {
            PSVECAdd(&body->vel, &trackedBodyAddedVel, &body->vel);
        }
        PSVECScale(&body->vel, trackedBodyVelScale, &body->vel);
        PSVECScale(&body->vel, 1.0f / dt, &body->vel);
        for (i = 0; i < 3; i++) {
            rotRate[i][0] = (srcBone->forwardMtx[i][0] - body->mtx[i][0]) / dt;
            rotRate[i][1] = (srcBone->forwardMtx[i][1] - body->mtx[i][1]) / dt;
            rotRate[i][2] = (srcBone->forwardMtx[i][2] - body->mtx[i][2]) / dt;
        }
        rotRate[2][3] = 0.0f;
        rotRate[1][3] = 0.0f;
        rotRate[0][3] = 0.0f;
        PSMTXTranspose(srcBone->forwardMtx, m);
        PSMTXConcat(rotRate, m, rotRate);
        body->spin.x = rotRate[2][1];
        body->spin.y = rotRate[0][2];
        body->spin.z = rotRate[1][0];
        PSMTXMultVec(m, &body->spin, &body->spin);
        PSMTXCopy(srcBone->forwardMtx, body->mtx);
        body->mtx[0][3] = pos.x;
        body->mtx[1][3] = pos.y;
        body->mtx[2][3] = pos.z;
        PSVECScale(&body->spin, 0.5f * trackedBodyVelScale, &body->spin);
        writeTrackedBone(body, anim, actor, &pos);
        body->state++;
    } else {
        PSMTXTrans(m, hugeAnimStruct.poolObjects[0].pos.x, hugeAnimStruct.poolObjects[0].pos.y,
                   hugeAnimStruct.poolObjects[0].pos.z);
        PSMTXInverse(m, m);
        releasedBodyStep(body, -0.12675f, 1.8f);
        writeTrackedBone(body, anim, actor, &pos);
        body->state += body->state == TRACK_STATE_RELEASED;
    }
}

/* Advances the released body: gravity, its spin, and bounces off the ground plane at `ground`. It is laid
 * flat on the ground once its energy drops to `restLimit`. World y points down. */
void releasedBodyStep(TrackCapture* body, f32 ground, f32 restLimit) {
    Mtx rot;
    Mtx m;
    Quaternion turn;
    Vec v;
    Vec sum;
    Vec w;
    Vec gyro;
    Vec impulse;
    f32 invX;
    f32 invY;
    f32 invZ;
    f32 dt;
    f32 mag;
    f32 halfDt;
    f32 halfAngle;
    f32 sinHalf;
    f32 cosHalf;
    f32 invMag;
    f32 height;
    f32 energy;
    f32 denom;
    f32 gravity = 20.0f;
    s32 i;

    dt = FRAME_TIME * trackedBodyTimeScale;
    invX = 1.0f / body->inertia.x;
    invY = 1.0f / body->inertia.y;
    invZ = 1.0f / body->inertia.z;
    mag = PSVECMag(&body->spin);
    if (mag >= 50.0f) {
        PSVECScale(&body->spin, 50.0f / mag, &body->spin);
    }
    halfDt = 0.5f * dt;
    PSVECScale(&body->vel, halfDt, &v);
    PSMTXTransApply(body->mtx, body->mtx, v.x, v.y, v.z);
    PSVECScale(&body->vel, 0.5f * -dt, &v);
    PSVECAdd(&body->vel, &v, &body->vel);
    body->vel.y = gravity * dt + body->vel.y;
    PSVECScale(&body->vel, halfDt, &v);
    PSMTXTransApply(body->mtx, body->mtx, v.x, v.y, v.z);

    memcpy(&w, &body->spin, sizeof(Vec));
    memset(&sum, 0, sizeof(Vec));
    gyro.x = invX * (body->inertia.y - body->inertia.z);
    gyro.y = invY * (body->inertia.z - body->inertia.x);
    gyro.z = invZ * (body->inertia.x - body->inertia.y);
    PSVECScale(&gyro, dt, &gyro);
    for (i = 0; i < 4; i++) {
        v.x = gyro.x * (w.y * w.z - 0.2f * w.x);
        v.y = gyro.y * (w.z * w.x - 0.2f * w.y);
        v.z = gyro.z * (w.x * w.y - 0.2f * w.z);
        if (i == 1 || i == 2) {
            PSVECScale(&v, 2.0f, &v);
        }
        PSVECAdd(&sum, &v, &sum);
        // BUG: a Runge-Kutta stage starts from the spin plus half of v, not from half of v alone.
        PSVECScale(&v, 0.5f, &w);
    }
    PSVECScale(&sum, 1.0f / 6.0f, &v);
    PSVECAdd(&body->spin, &v, &body->spin);

    mag = PSVECMag(&body->spin);
    invMag = 1.0f / mag;
    if (mag > 0.0001f) {
        halfAngle = 0.5f * (-mag * dt);
        sum.x = sin(halfAngle);
        sum.y = cos(halfAngle);
        PSVECScale(&body->spin, invMag * sum.x, (Vec*)&turn);
        turn.w = sum.y;
    } else {
        turn.w = 1.0f;
        turn.x = turn.y = turn.z = 0.0f;
    }
    PSMTXQuat(rot, &turn);
    PSMTXConcat(body->mtx, rot, body->mtx);

    for (i = 0; i < 2; i++) {
        PSMTXMultVec(body->mtx, &body->ends[i], &v);
        height = v.y;
        if (height > ground) {
            PSMTXCopy(body->mtx, m);
            m[0][3] = m[1][3] = m[2][3] = 0.0f;
            PSVECCrossProduct(&body->spin, &body->ends[i], &v);
            PSMTXMultVec(m, &v, &v);
            PSVECAdd(&body->vel, &v, &v);
            impulse.y = 1.3f * -v.y;
            impulse.x = v.x;
            impulse.z = v.z;
            sum.x = 0.0f;
            sum.y = -1.0f;
            sum.z = 0.0f;
            PSMTXMultVec(m, &body->ends[i], &w);
            PSMTXScale(m, invX, invY, invZ);
            PSMTXConcat(body->mtx, m, m);
            PSMTXTranspose(body->mtx, rot);
            PSMTXConcat(m, rot, m);
            PSVECCrossProduct(&w, &sum, &v);
            PSMTXMultVec(m, &v, &v);
            PSVECCrossProduct(&v, &w, &v);
            denom = 1.0f / TRACK_BODY_MASS + PSVECDotProduct(&v, &sum);
            impulse.y = impulse.y / denom;
            impulse.x *= -0.1f;
            impulse.z *= -0.1f;
            body->vel.y = body->vel.y + impulse.y / TRACK_BODY_MASS;
            body->vel.x = body->vel.x + impulse.x;
            body->vel.z = body->vel.z + impulse.z;
            PSMTXTranspose(body->mtx, rot);
            rot[0][3] = rot[1][3] = rot[2][3] = 0.0f;
            PSMTXMultVec(rot, &impulse, &v);
            PSVECCrossProduct(&body->ends[i], &v, &v);
            sum.x = body->spin.x * body->inertia.x;
            sum.y = body->spin.y * body->inertia.y;
            sum.z = body->spin.z * body->inertia.z;
            PSVECAdd(&sum, &v, &v);
            body->spin.x = v.x * invX;
            body->spin.y = v.y * invY;
            body->spin.z = v.z * invZ;
            body->mtx[1][3] -= height - ground;
            trackedBodyHasBounced = TRUE;
        }
    }

    energy = 0.5f * (body->vel.x * body->vel.x + body->vel.y * body->vel.y + body->vel.z * body->vel.z) +
             0.5f * (body->inertia.x * body->spin.x * body->spin.x + body->inertia.y * body->spin.y * body->spin.y +
                     body->inertia.z * body->spin.z * body->spin.z);
    if (body->mtx[1][3] > 0.0f) {
        energy += body->mtx[1][3] * gravity;
    } else {
        energy -= body->mtx[1][3] * gravity;
    }
    if (energy <= restLimit) {
        Mtx m;
        Quaternion tilt;
        Vec up;
        Vec endB;
        Vec axis;

        body->mtx[1][3] = ground;
        body->vel.x = body->vel.y = body->vel.z = 0.0f;
        body->spin.x = body->spin.y = body->spin.z = 0.0f;
        PSMTXMultVec(body->mtx, &body->ends[0], &axis);
        PSMTXMultVec(body->mtx, &body->ends[1], &endB);
        PSVECSubtract(&axis, &endB, &axis);
        // BUG: this wants asin. The two agree only while the body is almost flat.
        halfAngle = 0.5f * (f32)sin(axis.y / PSVECMag(&axis));
        sinHalf = sin(halfAngle);
        cosHalf = cos(halfAngle);
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = 0.0f;
        PSVECCrossProduct(&up, &axis, &axis);
        PSVECScale(&axis, sinHalf / PSVECMag(&axis), (Vec*)&tilt);
        tilt.w = cosHalf;
        PSMTXQuat(m, &tilt);
        PSMTXConcat(m, body->mtx, m);
        PSMTXCopy(m, body->mtx);
    }
}

/* Stops tracking. */
void trackedBodyStop(void) {
    trackedBody.state = TRACK_STATE_IDLE;
    lbl_803CBCA2 = 0;
    memset(&trackedBodyAddedVel, 0, sizeof(Vec));
    lbl_803CB818 = -1;
    lbl_803CB820 = -1;
    trackedBodyHasBounced = FALSE;
}

