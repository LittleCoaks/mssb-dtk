#ifndef __MODEL_ACTOR_OBJECT_H_
#define __MODEL_ACTOR_OBJECT_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "C3/actor.h"

/* ActorObjectEntry.loopAnim bits. */
#define LOOP_ANIM_LOOP 1  /* the animation loops */
#define LOOP_ANIM_APPLY 2 /* updateBoneParam is due, with the loop bit as its argument */

typedef struct ActorObjectEntry ActorObjectEntry;
struct ActorObjectEntry {
    /* 0x00 */ Actor* actor;
    /* 0x04 */ void* anim;           // ANIMBank handed to ACTSetAnimation
    /* 0x08 */ void (*callback)(ActorObjectEntry* entry); // run by drawActorObjectEntry before drawing
    /* 0x0C */ u16 slot;
    /* 0x0E */ u16 seqNum;           // ACTSetAnimation sequence number
    /* 0x10 */ Control control;      // copied into actor->worldControl when applyControl is set
    /* 0x54 */ f32 speed;            // ACTSetSpeed
    /* 0x58 */ u8 animPending;       // the four pending flags are consumed by updateActorObjectTable
    /* 0x59 */ u8 framePending;
    /* 0x5A */ u8 speedPending;
    /* 0x5B */ u8 loopAnim;         // LOOP_ANIM_APPLY: pending, LOOP_ANIM_LOOP: loop the animation
    /* 0x5C */ f32 frame;            // setActorAnimFrame
    /* 0x60 */ f32 blendTime;        // ACTSetAnimation's time
    /* 0x64 */ u16 rootMotionStartBone; // when the two differ, the movement between them is
    /* 0x66 */ u16 rootMotionEndBone;   // taken off the actor position
    /* 0x68 */ u32 mirrorBones;     // bone index map for a mirrored actor, or 0
    /* 0x6C */ u8 applyControl;
    /* 0x6D */ u8 drawArgCount;      // number of drawArgs drawActorObjectEntry forwards (0-8)
    /* 0x6E */ u8 _6E[2];
    /* 0x70 */ u32 drawArgs[8];
}; // size: 0x90

/* Allocated by ActorObjectInitTable with `count` entries. */
typedef struct ActorObjectTable {
    /* 0x00 */ u16 count;
    /* 0x04 */ Mtx mtx;
    /* 0x34 */ ActorObjectEntry entries[1];
} ActorObjectTable;

void* ActorObjectInitTable(u16 count);

void drawActorObjectEntry(void* model, Mtx m);

void initActorObjectEntry(void* table, u16 index, u16 slot, void* data, int anim, int arg5);

void updateActorObjectTable(ActorObjectTable* table, Mtx m);
void applyActorControl(ActorObjectEntry* entry);

#endif // !__MODEL_ACTOR_OBJECT_H_
