#include "C3/actor/actorAnim.h"
#include "C3/anim/animBank.h"
#include "main/system/memory_stack.h"
#include "C3/anim.h"
#include "C3/skinning.h"

f32 ACTGetBoneAnimTimeLeft(void* obj, u16 bone) {
    Actor* actor = obj;

    struct ANIMPipe* pipe = actor->boneArray[bone]->animPipe;
    struct ANIMAnimTrack* track;

    if (pipe != NULL) {
        if (!pipe->playForward) {
            return pipe->time;
        }
        track = pipe->currentTrack;
        if (track != NULL) {
            return track->animTime - pipe->time;
        }
    }
    return 0.0f;
}

f32 ACTGetAnimTimeLeft(void* obj) {
    Actor* actor = obj;
    u32 i;

    for (i = 0; i < actor->totalBones; i++) {
        struct ANIMPipe* pipe = actor->boneArray[i]->animPipe;
        struct ANIMAnimTrack* track;

        if (pipe != NULL) {
            if (!pipe->playForward) {
                return pipe->time;
            }
            track = pipe->currentTrack;
            if (track != NULL) {
                return track->animTime - pipe->time;
            }
        }
    }
    return 0.0f;
}

void ACTSetLoop(void* obj, int loop) {
    Actor* actor = obj;
    u32 i;

    for (i = 0; i < actor->totalBones; i++) {
        if (actor->boneArray[i]->animPipe != NULL) {
            actor->boneArray[i]->animPipe->loop = loop;
        }
    }
}

void AnimateActorBones(void* obj) {
    Actor* actor = obj;
    u32 i;

    actor->blendWeight += actor->blendStep;
    if (actor->blendWeight > 1.0f) {
        actor->blendWeight = 1.0f;
    }
    for (i = 0; i < actor->totalBones; i++) {
        ANIMTick(actor->boneArray[i]->animPipe, actor->blendScale);
    }
}

void ACTSetPlayForward(void* obj, BOOL forward) {
    Actor* actor = obj;
    u32 i;

    for (i = 0; i < actor->totalBones; i++) {
        if (actor->boneArray[i]->animPipe != NULL) {
            actor->boneArray[i]->animPipe->playForward = forward;
        }
    }
}

void ACTSetSpeed(Actor* actor, f32 speed) {
    u32 i;

    for (i = 0; i < actor->totalBones; i++) {
        if (actor->boneArray[i]->animPipe != NULL) {
            actor->boneArray[i]->animPipe->speed = speed;
        }
    }
}

f32 ACTGetAnimTime(void* obj) {
    Actor* actor = obj;
    u32 i;

    for (i = 0; i < actor->totalBones; i++) {
        if (actor->boneArray[i]->animPipe != NULL && actor->boneArray[i]->animPipe->currentTrack != NULL) {
            return actor->boneArray[i]->animPipe->time;
        }
    }
    return 0.0f;
}

void setActorAnimFrame(void* obj, f32 frame) {
    Actor* actor = obj;
    u32 i;

    for (i = 0; i < actor->totalBones; i++) {
        if (actor->boneArray[i]->animPipe != NULL) {
            actor->boneArray[i]->animPipe->time = frame;
        }
    }
}

void ACTFreeAnimPipes(void* obj) {
    Actor* actor = obj;
    int i;

    for (i = actor->totalBones - 1; i >= 0; i--) {
        if (actor->boneArray[i]->animPipe != NULL) {
            freeMemoryBlock(actor->boneArray[i]->animPipe);
            actor->boneArray[i]->animPipe = NULL;
        }
    }
}

void ACTSetAnimation(Actor *actor, ANIMBank *animBank, char *sequenceName, u16 seqNum, f32 startFrame, f32 time) {
    u16 i;
    ANIMSequences* sequence = ANIMGetSequence(animBank, sequenceName, seqNum);
    struct ANIMAnimTrack* track = NULL;

    for (i = 0; i < actor->totalBones; i++) {
        sBone* bone;
        BOOL blend;

        if (sequence != NULL) {
            track = ANIMGetTrackFromSequence(sequence, actor->boneArray[i]->boneID);
        }
        bone = actor->boneArray[i];
        blend = FALSE;
        if (actor->blendWeight < 1.0f && bone->blendFlags != 0) {
            blend = TRUE;
        }
        ACTSetBoneTrack(bone, track, startFrame, blend);
        if (actor->boneArray[i]->blendFlags & (BONE_BLEND_SNAP_X | BONE_BLEND_SNAP_Y | BONE_BLEND_SNAP_Z)) {
            actor->boneArray[i]->blendFlags |= BONE_BLEND_SNAP_ACTIVE;
        } else {
            actor->boneArray[i]->blendFlags &= (u16)~BONE_BLEND_SNAP_ACTIVE;
        }
    }
    actor->blendWeight = time ? 0.0f : 1.0f;
    actor->blendStep = time;
}
