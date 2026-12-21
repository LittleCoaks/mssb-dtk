#include "Dolphin/os.h"
#include "Dolphin/GX/GXEnum.h"
#include "math.h"
#include "C3/anim/animPipe.h"
#include "C3/charPipeline.h"

enum {
    ANIM_TYPE_TRANS = 1 << 0,
    ANIM_TYPE_SCALE = 1 << 1,
    ANIM_TYPE_ROT_EULER = 1 << 2,
    ANIM_TYPE_ROT_QUAT = 1 << 3,
    ANIM_TYPE_MTX = 1 << 4,
    ANIM_TYPE_SCALE_QUAT = 1 << 5
};

enum {
    ANIM_HOLD = 0,
    ANIM_LINEAR = 1,
    ANIM_BEZIER = 2,
    ANIM_HERMITE = 3,
    ANIM_SQUAD = 4,
    ANIM_SQUAD_EASE = 5,
    ANIM_SLERP = 6
};

typedef struct AnimationEase {
    s16 incoming;
    s16 outgoing;
} AnimationEase;

typedef struct AnimationQuatAux {
    s16 incoming[4];
    s16 outgoing[4];
    AnimationEase ease;
} AnimationQuatAux;

static const Quaternion sIdentityQuat0 = {0.0f, 0.0f, 0.0f, 1.0f};
static const Quaternion sIdentityQuat1 = {0.0f, 0.0f, 0.0f, 1.0f};
static const Quaternion sIdentityQuat2 = {0.0f, 0.0f, 0.0f, 1.0f};

f32 lbl_803CBB48 = 1.0f / 16384.0f;
f32 lbl_803CBB4C = 1.0f / 16384.0f;
u8 lbl_803CBB50 = GX_S16;
u8 lbl_803CBB51 = GX_S16;

static inline f32 sinF(f32 angle) {
    return sin(angle);
}

static inline void BlendQuat(Quaternion* from, Quaternion* to, Quaternion* out, f32 first, f32 second) {
    out->x = first * from->x + second * to->x;
    out->y = first * from->y + second * to->y;
    out->z = first * from->z + second * to->z;
    out->w = first * from->w + second * to->w;
}

static inline void SlerpOpposite(Quaternion* from, Quaternion* out, f32 time, f32* step) {
    f32 first;
    f32 second;

    *step = 1.5707964f * time;
    first = sinF(1.5707964f - *step);
    second = sinF(*step);
    BlendQuat(from, out, out, first, second);
}

#define SLERP_ARC(from, to, out, cosine, time, step) do {                    \
    f32 angle;                                                               \
    f32 reciprocal;                                                          \
    f32 first;                                                               \
    f32 second;                                                              \
    if (1.0f - (cosine) > 0.000001f) {                                       \
        angle = (f32)acos(cosine);                                           \
        (step) = (time) * angle;                                             \
        reciprocal = 1.0f / sinF(angle);                                     \
        first = reciprocal * sinF(angle - (step));                           \
        second = reciprocal * sinF((step));                                  \
    } else {                                                                 \
        first = 1.0f - (time);                                               \
        second = (time);                                                     \
    }                                                                        \
    BlendQuat((from), (to), (out), first, second);                           \
} while (0)

static inline void SlerpQuat(Quaternion* from, Quaternion* to, Quaternion* out, f32 time) {
    f32 cosine = from->x * to->x + from->y * to->y + from->z * to->z + from->w * to->w;
    f32 step;

    if (1.0f + cosine > 0.000001f) {
        SLERP_ARC(from, to, out, cosine, time, step);
    } else {
        out->x = -to->y;
        out->y = to->x;
        out->z = -to->w;
        out->w = to->z;
        SlerpOpposite(from, out, time, &step);
    }
}

/* The sampler consumes its time fraction. Squad still needs the fraction for its second pair. */
static inline void SlerpTrackQuat(Quaternion* from, Quaternion* to, Quaternion* out, f32* time) {
    f32 toY;
    f32 toW;
    f32 toZ;
    f32 toX;
    f32 cosine;

    cosine = from->x * (toX = to->x) + from->y * (toY = to->y) +
             from->z * (toZ = to->z) + from->w * (toW = to->w);
    if (1.0f + cosine > 0.000001f) {
        SLERP_ARC(from, to, out, cosine, *time, *time);
    } else {
        out->x = -toY;
        out->y = toX;
        out->z = -toW;
        out->w = toZ;
        SlerpOpposite(from, out, *time, time);
    }
}

#undef SLERP_ARC

void Squad(Quaternion* q0, Quaternion* a, Quaternion* b, Quaternion* q1, Quaternion* out, f32 t) {
    Quaternion tmp0;
    Quaternion tmp1;
    f32 h;

    h = 2.0f * (1.0f - t) * t;
    SlerpQuat(q0, q1, &tmp0, t);
    SlerpQuat(a, b, &tmp1, t);
    SlerpQuat(&tmp0, &tmp1, out, h);
}

static inline u32 GetTypeSize(u8 type) {
    switch (type) {
    case GX_U8:
    case GX_S8:
        return 1;
    case GX_U16:
    case GX_S16:
        return 2;
    case GX_F32:
        return 4;
    default:
        return 0;
    }
}

static inline s32 GetScaleInterpolationSize(struct ANIMAnimTrack* track, s32 vectorSize) {
    s32 size = 0;

    if (track->animType & ANIM_TYPE_SCALE) {
        u32 mode = (track->interpolationType >> 2) & 3;
        if (mode == ANIM_BEZIER) {
            size = vectorSize * 2;
        }
        if (mode == ANIM_HERMITE) {
            size = vectorSize * 2 + sizeof(AnimationEase);
        }
    }
    return size;
}

/* The interpolation helpers from here to WrapAngles are plain static functions.
 * The compiler inlines them at every call and still emits a standalone copy of
 * each, which the linker drops. */
static f32 GetFraction(struct ANIMPipe* pipe, KeyFrame* current, KeyFrame* next) {
    f32 time = 0.0f;
    f32 elapsed = pipe->time - current->time;
    f32 start = current->time;

    if (elapsed == time) {
        return time;
    } else if (next->time > start) {
        time = elapsed / (next->time - start);
    } else if (pipe->currentTrack->animTime >= start) {
        time = 1.0f;
    } else {
        time = elapsed / (pipe->currentTrack->animTime - start);
    }
    return time;
}

static f32 EaseTime(f32 time, f32 easeOut, f32 easeIn) {
    f32 sum = easeOut + easeIn;
    f32 coefficient;
    f32 reciprocal;
    f32 remaining;

    if (time != 0.0f && time != 1.0f) {
        if (sum == 0.0f) {
            return time;
        } else {
            if (sum > 1.0f) {
                reciprocal = 1.0f / sum;
                easeOut *= reciprocal;
                easeIn *= reciprocal;
                coefficient = 0.5f - reciprocal;
            } else {
                coefficient = 0.5f - (1.0f / sum);
            }
            if (time < easeOut) {
                time *= time * (coefficient / easeOut);
            } else if (time < 1.0f - easeIn) {
                time = coefficient * (2.0f * time - easeOut);
            } else {
                remaining = 1.0f - time;
                time = -(remaining * (remaining * (coefficient / easeIn)) - 1.0f);
            }
        }
    }
    return time;
}

static inline f32 BezierAxis(f32 from, f32 to, f32 outgoing, f32 incoming, f32 tripleTime,
                             f32 inverseTime, f32 tripleSquare, f32 cube) {
    f32 last = cube * to;
    f32 first = inverseTime * from + tripleTime * (outgoing + from);
    f32 second = tripleSquare * (incoming + to) + inverseTime * first;
    return last + inverseTime * second;
}

// Samples cubic Bezier control offsets for a three-component animation channel.
static void BezierVec(f32* result, const f32* from, const f32* to, const f32* outgoing,
                      const f32* incoming, f32 time) {
    s32 axis;
    f32 tripleSquare;
    f32 tripleTime;
    f32 cube;
    f32 inverseTime;
    f32 square = time * time;

    cube = time * square;
    inverseTime = 1.0f - time;
    tripleTime = 3.0f * time;
    tripleSquare = 3.0f * square;
    for (axis = 0; axis < 3; axis++) {
        result[axis] = BezierAxis(from[axis], to[axis], outgoing[axis], incoming[axis],
                                  tripleTime, inverseTime, tripleSquare, cube);
    }
}

static void HermiteVec(f32* result, const f32* from, const f32* to, const f32* outgoing,
                       const f32* incoming, f32 time) {
    f32 square = time * time;
    f32 cube = square * time;
    f32 difference = 2.0f * cube - 3.0f * square;
    f32 nextTangentWeight;
    f32 currentTangentWeight;
    f32 nextWeight;
    f32 currentWeight;
    s32 axis;

    nextTangentWeight = -square + cube;
    nextWeight = -difference;
    currentWeight = 1.0f + difference;
    currentTangentWeight = -(2.0f * square - time);
    currentTangentWeight = cube + currentTangentWeight;
    for (axis = 0; axis < 3; axis++) {
        result[axis] = nextTangentWeight * incoming[axis] +
                       (currentTangentWeight * outgoing[axis] +
                        (currentWeight * from[axis] + nextWeight * to[axis]));
    }
}

static void WrapAngles(f32* current, f32* next) {
    f32 difference = *current - *next;

    if (difference > 180.0f) {
        *current -= 360.0f;
    } else if (difference < -180.0f) {
        *next -= 360.0f;
    }
}

void GetData(u8 type, void* src, f32* dst, f32 scale, u8 count) {
    u8 i;

    switch (type) {
    case GX_U8:
        for (i = 0; i < count; i++) {
            dst[i] = (f32)((u8*)src)[i] * scale;
        }
        break;
    case GX_S8:
        for (i = 0; i < count; i++) {
            dst[i] = (f32)((s8*)src)[i] * scale;
        }
        break;
    case GX_U16:
        for (i = 0; i < count; i++) {
            dst[i] = (f32)((u16*)src)[i] * scale;
        }
        break;
    case GX_S16:
        for (i = 0; i < count; i++) {
            dst[i] = (f32)((s16*)src)[i] * scale;
        }
        break;
    case GX_F32:
        for (i = 0; i < count; i++) {
            dst[i] = ((f32*)src)[i];
        }
        break;
    }
}

void DoTranslationAnimation(struct ANIMPipe* pipe, KeyFrame* current, KeyFrame* next) {
    f32 from[3];
    f32 to[3];
    f32 result[3];
    f32 outgoing[3];
    f32 incoming[3];
    f32 currentEase;
    f32 nextEase;
    f32 scale = 1.0f / (f32)(1 << (pipe->currentTrack->quantizeInfo & 0xF));
    s32 vectorSize;
    u8 type;
    s32 offset;
    f32 time;
    u32 scaleMode;
    u32 rotationMode;
    char* payload;

    type = pipe->currentTrack->quantizeInfo >> 4;
    vectorSize = GetTypeSize(type) * 3;
    offset = 0;
    if (pipe->currentTrack->animType & ANIM_TYPE_SCALE) {
        offset = GetTypeSize(type) * 3;
        if (pipe->currentTrack->animType & ANIM_TYPE_SCALE_QUAT) {
            offset += GetTypeSize(type) * 4;
        }
    }
    if (pipe->currentTrack->animType & ANIM_TYPE_ROT_EULER) {
        offset += vectorSize;
    }
    if (pipe->currentTrack->animType & ANIM_TYPE_ROT_QUAT) {
        offset += sizeof(s16) * 4;
    }
    GetData(type, &current->setting[offset], from, scale, 3);
    GetData(type, &next->setting[offset], to, scale, 3);
    time = GetFraction(pipe, current, next);
    offset = 0;
    if (pipe->currentTrack->animType & ANIM_TYPE_SCALE) {
        scaleMode = (u8)(pipe->currentTrack->interpolationType >> 2) & 3;
        if (scaleMode == ANIM_BEZIER) {
            offset = vectorSize * 2;
        }
        if (scaleMode == ANIM_HERMITE) {
            offset = vectorSize * 2 + sizeof(AnimationEase);
        }
    }
    if (pipe->currentTrack->animType & ANIM_TYPE_ROT_QUAT) {
        rotationMode = (u8)(pipe->currentTrack->interpolationType >> 4) & 7;
        if (rotationMode == ANIM_SQUAD) {
            offset += sizeof(AnimationQuatAux) - sizeof(AnimationEase);
        }
        if (rotationMode == ANIM_SQUAD_EASE) {
            offset += sizeof(AnimationQuatAux);
        }
    } else if (pipe->currentTrack->animType & ANIM_TYPE_ROT_EULER) {
        rotationMode = (u8)(pipe->currentTrack->interpolationType >> 4) & 7;
        if (rotationMode == ANIM_BEZIER) {
            offset += vectorSize * 2;
        }
        if (rotationMode == ANIM_HERMITE) {
            offset += vectorSize * 2 + sizeof(AnimationEase);
        }
    }
    switch (pipe->currentTrack->interpolationType & 3) {
    case ANIM_HOLD:
        result[0] = from[0];
        result[1] = from[1];
        result[2] = from[2];
        break;
    case ANIM_LINEAR: {
        f32 inverseTime = 1.0f - time;
        result[0] = time * to[0] + inverseTime * from[0];
        result[1] = time * to[1] + inverseTime * from[1];
        result[2] = time * to[2] + inverseTime * from[2];
        break;
    }
    case ANIM_BEZIER:
        GetData(type, current->interpolation + offset + vectorSize, outgoing, scale, 3);
        GetData(type, &next->interpolation[offset], incoming, scale, 3);
        BezierVec(result, from, to, outgoing, incoming, time);
        break;
    case ANIM_HERMITE:
        payload = current->interpolation + offset + vectorSize;
        GetData(type, payload, outgoing, scale, 3);
        GetData(lbl_803CBB51, &((AnimationEase*)&payload[vectorSize])->outgoing, &currentEase, lbl_803CBB4C, 1);
        payload = &next->interpolation[offset];
        GetData(type, payload, incoming, scale, 3);
        GetData(lbl_803CBB51, &payload[vectorSize * 2], &nextEase, lbl_803CBB4C, 1);
        time = EaseTime(time, currentEase, nextEase);
        HermiteVec(result, from, to, outgoing, incoming, time);
        break;
    default:
        OSPanic("animPipe.c", 546, "Unknown pInterpolation pSetting!(未知の補間タイプが指定されています)");
        break;
    }
    CTRLSetTranslation(pipe->control, result[0], result[1], result[2]);
}

void DoScaleAnimation(struct ANIMPipe* pipe, KeyFrame* current, KeyFrame* next, u8 mode) {
    f32 from[3];
    f32 to[3];
    f32 result[3];
    f32 outgoing[3];
    f32 incoming[3];
    Quaternion fromQuat = sIdentityQuat0;
    Quaternion toQuat = sIdentityQuat1;
    Quaternion resultQuat = sIdentityQuat2;
    f32 currentEase;
    f32 nextEase;
    f32 scale = 1.0f / (f32)(1 << (pipe->currentTrack->quantizeInfo & 0xF));
    s32 vectorSize;
    u8 type;
    f32 time;
    char* payload;

    type = pipe->currentTrack->quantizeInfo >> 4;
    vectorSize = GetTypeSize(type) * 3;
    GetData(type, current->setting, from, scale, 3);
    GetData(type, next->setting, to, scale, 3);
    if (pipe->currentTrack->animType & ANIM_TYPE_SCALE_QUAT) {
        GetData(type, &current->setting[vectorSize], &fromQuat.x, scale, 4);
        GetData(type, &next->setting[vectorSize], &toQuat.x, scale, 4);
    }
    time = GetFraction(pipe, current, next);
    switch ((pipe->currentTrack->interpolationType >> 2) & 3) {
    case ANIM_HOLD:
        result[0] = from[0];
        result[1] = from[1];
        result[2] = from[2];
        if (pipe->currentTrack->animType & ANIM_TYPE_SCALE_QUAT) {
            resultQuat.x = fromQuat.x;
            resultQuat.y = fromQuat.y;
            resultQuat.z = fromQuat.z;
            resultQuat.w = fromQuat.w;
        }
        break;
    case ANIM_LINEAR: {
        f32 inverseTime = 1.0f - time;
        result[0] = time * to[0] + inverseTime * from[0];
        result[1] = time * to[1] + inverseTime * from[1];
        result[2] = time * to[2] + inverseTime * from[2];
        if (pipe->currentTrack->animType & ANIM_TYPE_SCALE_QUAT) {
            SlerpTrackQuat(&fromQuat, &toQuat, &resultQuat, &time);
        }
        break;
    }
    case ANIM_BEZIER:
        GetData(type, &current->interpolation[vectorSize], outgoing, scale, 3);
        GetData(type, next->interpolation, incoming, scale, 3);
        BezierVec(result, from, to, outgoing, incoming, time);
        if (pipe->currentTrack->animType & ANIM_TYPE_SCALE_QUAT) {
            SlerpTrackQuat(&fromQuat, &toQuat, &resultQuat, &time);
        }
        break;
    case ANIM_HERMITE:
        payload = &current->interpolation[vectorSize];
        GetData(type, payload, outgoing, scale, 3);
        GetData(lbl_803CBB51, &((AnimationEase*)&payload[vectorSize])->outgoing, &currentEase, lbl_803CBB4C, 1);
        GetData(type, next->interpolation, incoming, scale, 3);
        GetData(lbl_803CBB51, &next->interpolation[vectorSize * 2], &nextEase, lbl_803CBB4C, 1);
        time = EaseTime(time, currentEase, nextEase);
        HermiteVec(result, from, to, outgoing, incoming, time);
        if (pipe->currentTrack->animType & ANIM_TYPE_SCALE_QUAT) {
            SlerpTrackQuat(&fromQuat, &toQuat, &resultQuat, &time);
        }
        break;
    default:
        OSPanic("animPipe.c", 424, "Unknown pInterpolation pSetting!(未知の補間タイプが指定されています)");
        break;
    }
    CTRLSetScale(pipe->control, result[0], result[1], result[2]);
    CTRL_SetQuatUnk(pipe->control, resultQuat.x, resultQuat.y, resultQuat.z, resultQuat.w);
}

void DoEulerAnimation(struct ANIMPipe* pipe, KeyFrame* current, KeyFrame* next) {
    f32 from[3];
    f32 to[3];
    f32 result[3];
    f32 outgoing[3];
    f32 incoming[3];
    f32 scale = 1.0f / (f32)(1 << (pipe->currentTrack->quantizeInfo & 0xF));
    s32 vectorSize;
    u8 type;
    s32 offset;
    f32 time;

    type = pipe->currentTrack->quantizeInfo >> 4;
    vectorSize = GetTypeSize(type) * 3;
    offset = 0;
    if (pipe->currentTrack->animType & ANIM_TYPE_SCALE) {
        offset = vectorSize;
    }
    GetData(type, &current->setting[offset], from, scale, 3);
    GetData(type, &next->setting[offset], to, scale, 3);
    time = GetFraction(pipe, current, next);
    offset = GetScaleInterpolationSize(pipe->currentTrack, vectorSize);
    switch ((pipe->currentTrack->interpolationType >> 4) & 7) {
    case ANIM_HOLD:
        result[0] = from[0];
        result[1] = from[1];
        result[2] = from[2];
        break;
    case ANIM_LINEAR: {
        f32* nextAxis = to;
        f32* currentAxis = from;
        f32* resultAxis = result;
        s32 count;
        f32 inverseTime = 1.0f - time;
        for (count = 0; count < 3; count++) {
            WrapAngles(currentAxis, nextAxis);
            *resultAxis++ = time * *nextAxis++ + inverseTime * *currentAxis++;
        }
        break;
    }
    case ANIM_BEZIER:
        GetData(type, current->interpolation + offset + vectorSize, outgoing, scale, 3);
        GetData(type, &next->interpolation[offset], incoming, scale, 3);
        BezierVec(result, from, to, outgoing, incoming, time);
        break;
    case ANIM_HERMITE:
        OSPanic("animPipe.c", 301, "Hermite pInterpolation not yet supported for Euler angles(Hermite補間はオイラー角制御ではサポートされていません)");
        break;
    default:
        OSPanic("animPipe.c", 304, "Unknown pInterpolation pSetting!(未知の補間タイプが指定されています)");
        break;
    }
    CTRLSetRotation(pipe->control, result[0], result[1], result[2]);
}

void DoQuatAnimation(struct ANIMPipe* pipe, KeyFrame* current, KeyFrame* next) {
    Quaternion result;
    Quaternion from;
    Quaternion to;
    Quaternion outgoing;
    Quaternion incoming;
    f32 nextEase;
    f32 currentEase;
    u8 type = pipe->currentTrack->quantizeInfo >> 4;
    s32 vectorSize = GetTypeSize(type) * 3;
    s32 settingOffset = 0;
    s32 auxiliaryOffset;
    f32 time;
    f32 easedTime;

    if (pipe->currentTrack->animType & ANIM_TYPE_SCALE) {
        settingOffset = GetTypeSize(type) * 3;
        if (pipe->currentTrack->animType & ANIM_TYPE_SCALE_QUAT) {
            settingOffset += GetTypeSize(type) * 4;
        }
    }
    GetData(lbl_803CBB50, &current->setting[settingOffset], &from.x, lbl_803CBB48, 4);
    GetData(lbl_803CBB50, &next->setting[settingOffset], &to.x, lbl_803CBB48, 4);
    time = GetFraction(pipe, current, next);
    easedTime = time;
    auxiliaryOffset = GetScaleInterpolationSize(pipe->currentTrack, vectorSize);
    switch ((pipe->currentTrack->interpolationType >> 4) & 7) {
    case ANIM_SQUAD_EASE:
        GetData(lbl_803CBB51, &((AnimationQuatAux*)&next->interpolation[auxiliaryOffset])->ease.incoming, &nextEase, lbl_803CBB4C, 1);
        GetData(lbl_803CBB51, &((AnimationQuatAux*)&current->interpolation[auxiliaryOffset])->ease.outgoing, &currentEase, lbl_803CBB4C, 1);
        time = EaseTime(time, currentEase, nextEase);
        easedTime = time;
        /* fallthrough */
    case ANIM_SQUAD:
        GetData(lbl_803CBB50, ((AnimationQuatAux*)&current->interpolation[auxiliaryOffset])->outgoing, &outgoing.x, lbl_803CBB48, 4);
        GetData(lbl_803CBB50, &next->interpolation[auxiliaryOffset], &incoming.x, lbl_803CBB48, 4);
        Squad(&from, &outgoing, &incoming, &to, &result, easedTime);
        break;
    case ANIM_SLERP:
        SlerpTrackQuat(&from, &to, &result, &time);
        break;
    case ANIM_HOLD:
        result.x = from.x;
        result.y = from.y;
        result.z = from.z;
        result.w = from.w;
        break;
    default:
        OSPanic("animPipe.c", 225, "Unknown pInterpolation pSetting!");
        break;
    }
    CTRLSetQuat(pipe->control, result.x, result.y, result.z, result.w);
}

void ANIMTick(struct ANIMPipe* animPipe, u8 unk) {
    KeyFrame* currentFrame;
    KeyFrame* nextFrame;
    KeyFrame* frame;
    f32 scale;

    if (animPipe == NULL || animPipe->currentTrack == NULL) {
        return;
    }

    ANIMGetKeyFrameFromTrack(animPipe->currentTrack, animPipe->time, &currentFrame, &nextFrame, &animPipe->unk14);

    if (animPipe->currentTrack->animType & ANIM_TYPE_MTX) {
        frame = currentFrame;
        scale = 1.0f / (f32)(1 << (animPipe->currentTrack->quantizeInfo & 0xF));
        ((f32*)frame->setting)[0] *= scale;
        ((f32*)frame->setting)[1] *= scale;
        ((f32*)frame->setting)[2] *= scale;
        ((f32*)frame->setting)[3] *= scale;
        ((f32*)frame->setting)[4] *= scale;
        ((f32*)frame->setting)[5] *= scale;
        ((f32*)frame->setting)[6] *= scale;
        ((f32*)frame->setting)[7] *= scale;
        ((f32*)frame->setting)[8] *= scale;
        ((f32*)frame->setting)[9] *= scale;
        ((f32*)frame->setting)[10] *= scale;
        ((f32*)frame->setting)[11] *= scale;
        CTRLSetMatrix(animPipe->control, (MtxPtr)frame->setting);
        return;
    }

    if (animPipe->currentTrack->animType & ANIM_TYPE_SCALE) {
        DoScaleAnimation(animPipe, currentFrame, nextFrame, unk);
    }
    if (animPipe->currentTrack->animType & ANIM_TYPE_ROT_QUAT) {
        DoQuatAnimation(animPipe, currentFrame, nextFrame);
    } else if (animPipe->currentTrack->animType & ANIM_TYPE_ROT_EULER) {
        DoEulerAnimation(animPipe, currentFrame, nextFrame);
    }
    if (animPipe->currentTrack->animType & ANIM_TYPE_TRANS) {
        DoTranslationAnimation(animPipe, currentFrame, nextFrame);
    }

    animPipe->unk04 = animPipe->time;

    if (animPipe->unk17 == 1) {
        animPipe->time += animPipe->unk08;
        if (animPipe->time > animPipe->currentTrack->animTime) {
            if (animPipe->unk18 != 0) {
                animPipe->time -= animPipe->currentTrack->animTime;
            } else {
                animPipe->time = animPipe->currentTrack->animTime;
            }
        }
    } else {
        animPipe->time -= animPipe->unk08;
        if (animPipe->time < 0.0f) {
            if (animPipe->unk18 != 0) {
                animPipe->time += animPipe->currentTrack->animTime;
            } else {
                animPipe->time = 0.0f;
            }
        }
    }
}

void ANIMBind(struct ANIMPipe* animPipe, Control* control, struct ANIMAnimTrack* animTrack, f32 time) {
    if (animTrack == NULL) {
        return;
    }
    control->type = 0;
    animPipe->control = control;
    animPipe->currentTrack = animTrack;
    animPipe->time = time;
    animPipe->unk04 = time;
    animPipe->replaceHierarchyCtrl = animTrack->replaceHierarchyCtrl;
    animPipe->unk14 = 0;
}
