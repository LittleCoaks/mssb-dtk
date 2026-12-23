#ifndef _C3_ACTOR_ACTORANIM_H_
#define _C3_ACTOR_ACTORANIM_H_

#include "mssbTypes.h"
#include "C3/actor.h"

f32 ACTGetBoneAnimTimeLeft(void* actor, u16 bone);
f32 ACTGetAnimTimeLeft(void *ptr);
void ACTSetLoop(void* actor, int loop);
void AnimateActorBones(void* actor);
void ACTSetPlayForward(void* actor, BOOL forward);
f32 ACTGetAnimTime(void* actor);
void setActorAnimFrame(void* actor, f32 frame);
void ACTFreeAnimPipes(void* actor);

// ACTSetAnimation is declared in C3/actor.h (6-parameter form, proven by the
// target: r3=actor, r4/r5/r6 forwarded to ANIMGetSequence, f1=startFrame,
// f2=time).

#endif // _C3_ACTOR_ACTORANIM_H_
