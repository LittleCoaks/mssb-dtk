#include "main/effects/hand_foot_effects.h"
#include "main/effects/File_0x8004ac00.h"
#include "main/effects/dust.h"
#include "main/effects/particle_effects.h"
#include "main/effects/File_0x8004ad54.h"
#include "game/ball/collision_primitives.h"
#include "Dolphin/mtx.h"
#include "main/model/character_model.h"
#define HUGE_ANIM_OBJECT_T CharacterModel
#include "HugeAnimStruct.h"
#include "main/model/File_0x8001b80c.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/system_state.h"
#include "main/system/video_rate.h"

// 0x8004ABD8-0x8004B284: one translation unit by its .sdata/.sbss/.sdata2/.data
// (docs/splits.md, 2026-11-21): the former effects/hand_foot_effects.c, File_0x8004ac00.c
// and File_0x8004ad54.c plus takeDryBonesHitByPitch ... resetEffectState.

/* Entry of animEffectTypes that plays nothing. */
#define ANIM_EFFECT_NONE 0xB

typedef void (*HandEffectFn)();

void spawnSlideDust();
void spawnOnFireEffect();
void hitByPitchEffect();
void spawnFootstepDust();
void flareBurstEffect();
void runCharacterAnimEffect();
void spawnMontyMoleDust(CharacterModel* obj, int arg1, int arg2, f32 frame);
void runAnimEventOneShotHook();
void runAnimEventLoopHook();
void batterHitByPitchEffect(CharacterModel* obj, int arg1, int arg2, f32 frame);

s16 baseSlideDustStartFrames[NUM_CHOOSABLE_CHARACTERS] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};

s16 baseSlideDustEndFrames[NUM_CHOOSABLE_CHARACTERS] = {
    28, 20, 36, 27, 14, 24, 28, 24, 24, 29, 16, 19,
    29, 29, 25, 30, 26, 28, 29, 20, 30, 28, 28, 28,
    30, 30, 30, 20, 34, 29, 29, 29, 29, 30, 30, 30,
    30, 30, 20, 26, 30, 26, 29, 30, 26, 26, 26, 26,
    26, 26, 26, 26, 20, 20,
};

s16 bodyCheckSlideDustStartFrames[NUM_CHOOSABLE_CHARACTERS] = {
    20, 20, 20, 25, 5, 6, 14, 14, 14, 21, 8, 14,
    20, 22, 99, 22, 22, 17, 13, 20, 16, 6, 6, 6,
    9, 9, 9, 4, 31, 22, 22, 22, 22, 14, 14, 14,
    14, 99, 8, 23, 20, 32, 20, 16, 22, 22, 22, 22,
    20, 20, 20, 20, 4, 4,
};

s16 bodyCheckSlideDustEndFrames[NUM_CHOOSABLE_CHARACTERS] = {
    32, 32, 27, 30, 13, 13, 32, 19, 19, 35, 29, 20,
    40, 33, 99, 40, 39, 27, 28, 33, 23, 22, 22, 22,
    26, 26, 26, 20, 47, 33, 33, 33, 33, 25, 25, 25,
    25, 99, 14, 30, 35, 34, 40, 23, 39, 39, 39, 39,
    32, 32, 32, 32, 20, 20,
};

s16 homeOrBackSlideDustStartFrames[NUM_CHOOSABLE_CHARACTERS] = {
    18, 12, 30, 20, 7, 7, 20, 3, 3, 21, 4, 12,
    21, 21, 10, 23, 20, 20, 18, 1, 21, 9, 9, 9,
    9, 9, 9, 5, 29, 21, 21, 21, 21, 21, 21, 21,
    21, 9, 8, 20, 24, 22, 21, 21, 20, 20, 20, 20,
    20, 20, 20, 20, 5, 5,
};

s16 homeOrBackSlideDustEndFrames[NUM_CHOOSABLE_CHARACTERS] = {
    28, 20, 36, 27, 14, 24, 28, 24, 24, 29, 16, 19,
    29, 29, 25, 30, 26, 28, 29, 20, 30, 28, 28, 28,
    30, 30, 30, 20, 34, 29, 29, 29, 29, 30, 30, 30,
    30, 30, 20, 26, 30, 26, 29, 30, 26, 26, 26, 26,
    26, 26, 26, 26, 20, 20,
};

s16 slidingCatchThrowDustStartFrames[NUM_CHOOSABLE_CHARACTERS] = {
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99,
};

s16 slidingCatchThrowDustEndFrames[NUM_CHOOSABLE_CHARACTERS] = {
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99,
};

s16 slidingCatchDustStartFrames[NUM_CHOOSABLE_CHARACTERS] = {
    10, 10, 14, 13, 13, 13, 99, 10, 10, 3, 10, 10,
    11, 9, 99, 9, 10, 10, 10, 10, 11, 10, 10, 10,
    10, 10, 10, 10, 9, 9, 9, 9, 9, 99, 99, 99,
    99, 99, 10, 10, 10, 99, 11, 11, 14, 14, 14, 14,
    10, 10, 10, 10, 10, 10,
};

s16 slidingCatchDustEndFrames[NUM_CHOOSABLE_CHARACTERS] = {
    30, 30, 28, 30, 30, 28, 25, 27, 27, 30, 28, 28,
    20, 25, 99, 25, 28, 23, 28, 28, 25, 30, 30, 30,
    30, 30, 30, 22, 25, 25, 25, 25, 25, 99, 99, 99,
    99, 99, 19, 29, 34, 99, 20, 25, 17, 17, 17, 17,
    30, 30, 30, 30, 22, 22,
};

s16 skidDustStartFrames[NUM_CHOOSABLE_CHARACTERS] = {
    12, 14, 8, 9, 9, 14, 12, 15, 15, 13, 12, 10,
    17, 99, 21, 22, 21, 14, 13, 13, 15, 9, 9, 9,
    9, 9, 9, 6, 27, 21, 21, 21, 21, 13, 13, 13,
    13, 7, 15, 9, 13, 15, 17, 15, 21, 21, 21, 21,
    12, 12, 12, 12, 6, 6,
};

s16 skidDustEndFrames[NUM_CHOOSABLE_CHARACTERS] = {
    15, 22, 13, 12, 13, 22, 15, 22, 22, 16, 19, 13,
    45, 99, 28, 22, 25, 27, 22, 21, 20, 10, 10, 10,
    14, 14, 14, 11, 30, 28, 28, 28, 28, 25, 25, 25,
    25, 11, 16, 13, 18, 18, 45, 20, 25, 25, 25, 25,
    15, 15, 15, 15, 11, 11,
};

s16 onFireStartFrames[NUM_CHOOSABLE_CHARACTERS] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};

s16 onFireEndFrames[NUM_CHOOSABLE_CHARACTERS] = {
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99,
};

s16 hitByPitchFallFrames[NUM_CHOOSABLE_CHARACTERS] = {
    22, 56, 99, 55, 28, 17, 50, 16, 29, 99, 35, 65,
    30, 41, 47, 19, 15, 35, 38, 16, 40, 12, 12, 12,
    13, 13, 13, 16, 18, 41, 41, 41, 41, 36, 36, 36,
    36, 46, 94, 20, 22, 52, 30, 40, 15, 15, 15, 15,
    6, 6, 6, 6, 16, 16,
};

u8 animEffectTypes[0x75] = {
    11, 11, 11, 11, 11, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    1, 11, 11, 11, 11, 11, 11, 11, 11, 11, 0, 0, 4, 11, 11, 11,
    11, 11, 3, 11, 4, 8, 11, 11, 5, 5, 5, 5, 5, 3, 3, 3,
    0, 11, 0, 0, 0, 11, 3, 3, 11, 11, 11, 3, 11, 11, 11, 11,
    11, 6, 11, 6, 11, 11, 7, 11, 10, 11, 11, 11, 11, 11, 11, 11,
    11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    11, 11, 9, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    11, 11, 11, 11, 11,
};

HandEffectFn animEffectHandlers[11] = {
    spawnSlideDust,
    spawnOnFireEffect,
    hitByPitchEffect,
    spawnFootstepDust,
    flareBurstEffect,
    runCharacterAnimEffect,
    (HandEffectFn)spawnMontyMoleDust,
    runAnimEventOneShotHook,
    runAnimEventLoopHook,
    (HandEffectFn)batterHitByPitchEffect,
    (HandEffectFn)pitcherTakesMoundEffect,
};

SkidMarkParams skidMarkParams = {NULL, 5, 40000, 128, 64};

ParticleBurstParams knockbackDustParamsData = {
    NULL, 4, 2, 80000, 30000, 78000, 50, 5, 109000, 101000, 0, 40, 0xC35000, 0x7A1200, 0, 0, 0xFFFFFF00, 0, 75000, 0,
};

BOOL animEffectsEnabled = TRUE;
ParticleBurstParams* knockbackDustParams = &knockbackDustParamsData;
__declspec(section ".sdata") s32 lbl_803CB850[4] = {45, 0, 0, -1};

void* effectTexture;
s32 peteyHitByPitchPending;
s32 dryBonesHitByPitchPending;
BOOL setHandOnFireAsPitcher;
s32 marioHandFireStarted;
s32 marioHandFireStartFrame;

void setAnimEffectsEnabled(BOOL value) {
    animEffectsEnabled = value;
}

s32 getMarioHandFireStarted(void) {
    return marioHandFireStarted;
}

BOOL marioHandOnFire_endFireAnimation(BOOL clear) {
    BOOL wasOnFire = setHandOnFireAsPitcher;
    if (clear) {
        setHandOnFireAsPitcher = FALSE;
    }
    return wasOnFire;
}



void pitcherTakesMoundEffect(CharacterModel* obj, int arg1, int arg2, f32 frame) {
    if (g_System.animationsFrozen == 1) {
        return;
    }
    if (obj->charId == CHAR_ID_MARIO) {
        if (frame >= (f32)marioHandFireStartFrame && frame <= (f32)lbl_803CB850[0]) {
            setHandOnFireAsPitcher = TRUE;
            if (IS_ANIMATION_FRAME(frame, 0.5)) {
                marioHandFireStarted = TRUE;
            } else {
                marioHandFireStarted = FALSE;
            }
        }
    } else if (obj->charId == CHAR_ID_MONTY) {
        spawnMontyMoleDust(obj, arg1, arg2, frame);
    }
}

extern u8 surfaceDustColors[][3];
extern void extendSkidMark(Vec* pos, s32 id);
extern void spawnSkidMark(Vec* pos, s32 id, SkidMarkParams* params);
extern void spawnParticleBurst(Vec* pos, Vec* dir, ParticleBurstParams* params, s32 groupType);

s32 takeDryBonesHitByPitch(BOOL clear) {
    s32 old = dryBonesHitByPitchPending;

    if (clear) {
        dryBonesHitByPitchPending = 0;
    }
    return old;
}

s32 takePeteyHitByPitch(BOOL clear) {
    s32 old = peteyHitByPitchPending;

    if (clear) {
        peteyHitByPitchPending = 0;
    }
    return old;
}

void batterHitByPitchEffect(CharacterModel* obj, int arg1, int arg2, f32 frame) {
    s8 charId = obj->charId;

    switch (charId) {
    case CHAR_ID_DRYBONES_GRAY:
    case CHAR_ID_DRYBONES_GREEN:
    case CHAR_ID_DRYBONES_RED:
    case CHAR_ID_DRYBONES_BLUE:
        if (frame < ANIMATION_STEP) {
            dryBonesHitByPitchPending = 1;
        }
        break;
    }
    animEffectHandlers[2](obj, arg1, arg2, frame);
}

int getStadiumSurface(STADIUM_ID stadiumID, int collisionType) {
    int baseType = collisionType & 0x7F;
    int ret;

    switch (stadiumID) {
    case STADIUM_ID_MARIO_STADIUM:
        if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = SURFACE_MARIO_GRASS;
        } else {
            ret = SURFACE_MARIO_GROUND;
        }
        break;
    case STADIUM_ID_BOWSERS_CASTLE:
        ret = SURFACE_CASTLE;
        break;
    case STADIUM_ID_WARIO_PALACE:
        if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = SURFACE_WARIO_GRASS;
        } else {
            ret = SURFACE_WARIO_GROUND;
        }
        break;
    case STADIUM_ID_YOHSI_PARK:
        if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = SURFACE_YOSHI_GRASS;
        } else {
            ret = SURFACE_YOSHI_GROUND;
        }
        break;
    case STADIUM_ID_PEACH_GARDEN:
        if (baseType == BALL_COLLISION_TYPE_WATER) {
            ret = SURFACE_PEACH_WATER;
        } else if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = SURFACE_PEACH_GRASS;
        } else {
            ret = SURFACE_PEACH_GROUND;
        }
        break;
    case STADIUM_ID_DK_JUNGLE:
        if (baseType == BALL_COLLISION_TYPE_WATER) {
            ret = SURFACE_DK_WATER;
        } else {
            ret = SURFACE_DK_GROUND;
        }
        break;
    case STADIUM_ID_TOY_FIELD:
        ret = SURFACE_TOY_FIELD;
        break;
    default:
        ret = SURFACE_MARIO_GROUND;
        break;
    }
    return ret;
}

static inline void footEffect(s32 index) {
    CharacterModel* obj = hugeAnimStruct.objectPtrs[index];
    Vec v;
    Mtx rot;

    knockbackDustParamsData.color =
        ((u8)surfaceDustColors[getStadiumSurface(g_d_GameSettings.StadiumID, obj->surfaceType)][0] << 24) |
        ((u8)surfaceDustColors[getStadiumSurface(g_d_GameSettings.StadiumID, obj->surfaceType)][1] << 16) |
        ((u8)surfaceDustColors[getStadiumSurface(g_d_GameSettings.StadiumID, obj->surfaceType)][2] << 8);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    PSMTXRotRad(rot, 'Y', obj->rotation.y);
    PSMTXMultVec(rot, &v, &v);
    spawnParticleBurst(&obj->pos, &v, knockbackDustParams, PARTICLE_GROUP_TYPE_BURST);
    if (obj->charId != CHAR_ID_BOO && obj->charId != CHAR_ID_KINGBOO) {
        if (obj->footFlags & 2) {
            getAnimRelatedCoordinates(index, PART_LEFT_FOOT, (struct _VecXYZ*)&v);
            extendSkidMark(&v, index * 2);
        }
        if (obj->footFlags & 4) {
            getAnimRelatedCoordinates(index, PART_RIGHT_FOOT, (struct _VecXYZ*)&v);
            extendSkidMark(&v, index * 2 + 1);
        }
    }
}

void updateKnockbackDust(s32 index) {
    CharacterModel* obj = hugeAnimStruct.objectPtrs[index];
    Vec v;
    Mtx rot;

    knockbackDustParamsData.color =
        ((u8)surfaceDustColors[getStadiumSurface(g_d_GameSettings.StadiumID, obj->surfaceType)][0] << 24) |
        ((u8)surfaceDustColors[getStadiumSurface(g_d_GameSettings.StadiumID, obj->surfaceType)][1] << 16) |
        ((u8)surfaceDustColors[getStadiumSurface(g_d_GameSettings.StadiumID, obj->surfaceType)][2] << 8);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    PSMTXRotRad(rot, 'Y', obj->rotation.y);
    PSMTXMultVec(rot, &v, &v);
    spawnParticleBurst(&obj->pos, &v, knockbackDustParams, PARTICLE_GROUP_TYPE_BURST);
    if (obj->charId == CHAR_ID_BOO || obj->charId == CHAR_ID_KINGBOO) {
        return;
    }
    if (obj->footFlags & 2) {
        getAnimRelatedCoordinates(index, PART_LEFT_FOOT, (struct _VecXYZ*)&v);
        extendSkidMark(&v, index * 2);
    }
    if (obj->footFlags & 4) {
        getAnimRelatedCoordinates(index, PART_RIGHT_FOOT, (struct _VecXYZ*)&v);
        extendSkidMark(&v, index * 2 + 1);
    }
}

void startKnockbackDust(s32 index) {
    CharacterModel* obj = hugeAnimStruct.objectPtrs[index];
    Vec v;

    knockbackDustParams->texture = effectTexture;
    skidMarkParams.texture = effectTexture;
    if (obj->charId == CHAR_ID_BOO || obj->charId == CHAR_ID_KINGBOO) {
        return;
    }
    footEffect(index);
    if (obj->footFlags & 2) {
        getAnimRelatedCoordinates(index, PART_LEFT_FOOT, (struct _VecXYZ*)&v);
        spawnSkidMark(&v, index * 2, &skidMarkParams);
    }
    if (obj->footFlags & 4) {
        getAnimRelatedCoordinates(index, PART_RIGHT_FOOT, (struct _VecXYZ*)&v);
        spawnSkidMark(&v, index * 2 + 1, &skidMarkParams);
    }
}

void setEffectTexture(void* texture) {
    effectTexture = texture;
}

void runAnimEffectOfType(s32 type, s32 a, s32 b, s32 c) {
    if (type != ANIM_EFFECT_NONE) {
        animEffectHandlers[type](a, b, c);
    }
}

void runAnimEffect(s32 a, s32 index, s32 c) {
    s32 type;

    if (animEffectsEnabled != 0 && index >= 0 && index < (s32)ARRAY_COUNT(animEffectTypes)) {
        type = (s8)animEffectTypes[index];
        if (type != ANIM_EFFECT_NONE) {
            animEffectHandlers[type](a, index, c);
        }
    }
}

void resetEffectState(void) {
    effectTexture = NULL;
    peteyHitByPitchPending = 0;
    dryBonesHitByPitchPending = 0;
}
