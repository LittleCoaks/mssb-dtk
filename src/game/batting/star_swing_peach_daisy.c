#define SQRT2_LINKAGE static
#include "game/batting/star_swing_peach_daisy.h"
#define REP_HEADER_DATA_FN getRepHeaderData_starSwingPeachDaisy
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/rand.h"
#include "main/effects/particle_effects.h"
#include "Dolphin/stl.h"
#include "static/UnknownHomes_Static.h"

extern s16 pitchConstantsArray[][7];

// The part of the shared effects block (g_SceneEffects, used by ~30 units) that this
// unit reads.
typedef struct _StarSwingSharedEffectsBlock {
    u8 _000[0x4];
    u32 texture;
    u8 _008[0x464 - 0x8];
    s16 starEffectFrames;
    u8 _466[0x480 - 0x466];
} StarSwingSharedEffectsBlock;

extern StarSwingSharedEffectsBlock g_SceneEffects;

extern void setDaisyStarEffectTarget(VecXYZ* pos);
extern void setPeachStarEffectTarget(VecXYZ* pos);
extern void spawnDaisyStarEffect(VecXYZ* pos, VecXYZ* vel, DaisyStarEffectParams* entry);

// lbl_3_data_26F78: star-pitch effect tuning, indexed by side (0 = Peach, 1 = Daisy)
static DriftParams starPitchTargets[2] = {
    // Peach
    {
        0, 22, 0x80, 0, {50000, 100000}, 10, 0x20, 0x20,
        {-3000000, 6000000}, {-4500000, 4500000}, 0x80, {-100000, 0}, {0, 0}
    },
    // Daisy
    {
        0, 40, 0x80, 0, {70000, 90000}, 10, 0x20, 0x20,
        {-3000000, 6000000}, {-4500000, 4500000}, 0x80, {-100000, 0}, {-4500000, 4500000}
    },
};

// lbl_3_data_27008: star-swing effect tuning; target gives the 60-90% random target range
static DriftParams starSwingTargets[2] = {
    // Peach
    {
        0, 22, 0x100, 0, {80000, 150000}, 50, 0x20, 0x20,
        {-6000000, 6000000}, {-4500000, 4500000}, 0x20, {6000000, 9000000}, {0, 0}
    },
    // Daisy
    {
        0, 40, 0x100, 0, {80000, 150000}, 50, 0x20, 0x20,
        {-6000000, 6000000}, {-4500000, 4500000}, 0x20, {6000000, 9000000}, {-4500000, 4500000}
    },
};

// lbl_3_data_27098: Daisy swing targets the frame the ball falls below this height (2.0)
static int daisySwingTargetHeight = 200000;

// lbl_3_data_2709C: Daisy star-swing effect; .frames is read by ball_physics.c
static DaisyStarEffectParams daisySwingEffect = {
    0, 40, 0x100, 30, 10000, 90000, 100000, 60000, 70000, 30, 40, 0x20, 0x20, 80000, 150000, -6000000, 6000000, -4500000, 4500000, 2000000, 3000000, -4500000, 4500000, 400000, 800000, 70000, 80000, -100000, -120000, 25000, 50000, 0, 25000
};

// lbl_3_data_27120: Daisy star-pitch effect
static DaisyStarEffectParams daisyPitchEffect = {
    0, 40, 0x80, 30, 10000, 90000, 100000, 80000, 90000, 20, 30, 0x80, 0x80, 70000, 90000, -3000000, 6000000, -4500000, 4500000, 1500000, 2000000, -4500000, 4500000, 400000, 800000, 70000, 80000, -100000, -120000, 25000, 50000, 0, 25000
};

// .text:0x0015C024 size:0x20C mapped:0x8079B0B8
void peachDaisyStarPitch_stepPhysics(VecXYZ* pos, VecXYZ* vel, VecXYZ* accel, BOOL applySteer) {
    f32 steer = 0.0f;
    s16* pc = pitchConstantsArray[g_Pitcher.specialPitchTypeCode];

    if (pos->z <= g_Pitcher.pitchZ_whenAirResistanceStarts) {
        f32 z = vel->z - vel->z * g_Pitcher.airResistance_veloAdj;
        if (z < -0.05f) {
            vel->x -= vel->x * g_Pitcher.airResistance_veloAdj;
            vel->y -= vel->y * g_Pitcher.airResistance_veloAdj;
            vel->z = z;
        }
    }

    vel->x *= g_Pitcher.decelerationFactor;
    vel->y *= g_Pitcher.decelerationFactor;
    vel->z *= g_Pitcher.decelerationFactor;

    vel->x += accel->x;

    pos->x += vel->x;
    pos->y += vel->y;
    pos->z += vel->z;

    if (applySteer) {
        f32 amount = LinearInterpolateToNewRange((f32)g_Pitcher.calced_curve, 1.0f, 100.0f, pc[1], pc[2]);
        u16 held;
        amount = 0.00005f * amount;
        held = g_Controls[g_GameLogic.teams[g_GameLogic.teamFielding]].buttonInput;

        if (held & INPUT_BUTTON_LEFT) {
            steer = -1.0f;
        } else if (held & INPUT_BUTTON_RIGHT) {
            steer = 1.0f;
        }

        if (steer) {
            vel->x = amount * steer;
        }
    }
}

// .text:0x0015C014 size:0x10 mapped:0x8079B0A8
int daisyStarSwing_getReappearFrame(void) {
    return daisySwingEffect.frames;
}

// .text:0x0015C000 size:0x14 mapped:0x8079B094
void daisyStarSwing_end(void) {
    daisySwingEffect.frames = 2;
}

// .text:0x0015BAA0 size:0x560 mapped:0x8079AB34
void peachDaisyStarEffect_setup(int side) {
    VecXYZ vA, vB, accel;
    int mode;
    int i;

    if (g_GameLogic.bOD_framesInLiveBallScene >= 0) {
        mode = 2;
    } else {
        mode = g_Ball.framesSinceHit > 0;
    }

    switch (mode) {
    case 0:
        if (g_SceneEffects.starEffectFrames != 0) {
            break;
        }

        {
            f32 endZ = (f32)starPitchTargets[side].target[0] / 100000.0f;

            memcpy(&vA, &g_Pitcher.ballCurrentPosition, sizeof(VecXYZ));
            memcpy(&vB, &g_Pitcher.ballVelocity, sizeof(VecXYZ));
            memcpy(&accel, &g_Pitcher.pitchCurveVeloV1, sizeof(VecXYZ));

            starPitchTargets[side].frameCount = 0;
            while (vA.z > endZ) {
                peachDaisyStarPitch_stepPhysics(&vA, &vB, &accel, FALSE);
                starPitchTargets[side].frameCount++;
            }

            vA.y = -vA.y;
            vB.x = g_Pitcher.ballCurrentPosition.x;
            vB.y = -g_Pitcher.ballCurrentPosition.y;
            vB.z = g_Pitcher.ballCurrentPosition.z;

            if (side) {
                daisyPitchEffect.texture = g_SceneEffects.texture;
                daisyPitchEffect.frames = starPitchTargets[side].frameCount;
                spawnDaisyStarEffect(&vB, &vA, &daisyPitchEffect);
            } else {
                starPitchTargets[side].texture = g_SceneEffects.texture;
                spawnPeachStarEffect((Vec*)&vB, (Vec*)&vA, &starPitchTargets[side]);
            }
        }
        break;

    case 1:
    case 2:
        if (side) {
            daisySwingEffect.texture = g_SceneEffects.texture;
            memcpy(&vA, &g_Ball.AtBat_Contact_BallPos, sizeof(VecXYZ));

            i = 0;
            while (g_Ball.physicsSubstruct.futureCoordsAndDist[i + 1].pos.y >=
                   g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y) {
                i++;
            }

            {
                f32 thresh = (f32)daisySwingTargetHeight / 100000.0f;
                while (g_Ball.physicsSubstruct.futureCoordsAndDist[i + 1].pos.y >= thresh) {
                    i++;
                }
            }

            daisySwingEffect.frames = i;
            memcpy(&vB, &g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos, sizeof(VecXYZ));

            vA.y = -vA.y;
            vB.y = -vB.y;
            spawnDaisyStarEffect(&vA, &vB, &daisySwingEffect);
        } else {
            f32 lo, range;

            starSwingTargets[side].texture = g_SceneEffects.texture;
            lo = (f32)starSwingTargets[side].target[0] / 100000.0f / 100.0f;
            range = (f32)starSwingTargets[side].target[1] / 100000.0f / 100.0f - lo;

            i = 0;
            while (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y <
                   g_Ball.physicsSubstruct.futureCoordsAndDist[i + 1].pos.y) {
                i++;
            }

            lo += range * (f32)rand() / RAND_EBISAWA_MAX;
            starSwingTargets[side].frameCount = (int)(lo * (f32)(g_Ball.hangtimeOfHit - i) + (f32)i);

            memcpy(&vA, &g_Ball.AtBat_Contact_BallPos, sizeof(VecXYZ));
            memcpy(&vB, &g_Ball.physicsSubstruct.futureCoordsAndDist[starSwingTargets[side].frameCount].pos,
                   sizeof(VecXYZ));

            vA.y = -vA.y;
            vB.y = -vB.y;
            spawnPeachStarEffect((Vec*)&vA, (Vec*)&vB, &starSwingTargets[side]);
        }
        break;
    }
}

// .text:0x0015B79C size:0x304 mapped:0x8079A830
void peachDaisyStarPitch_updateEffectTarget(BOOL side) {
    VecXYZ pos, vel, accel;
    f32 endZ = (f32)starPitchTargets[side].target[0] / 100000.0f;

    memcpy(&pos, &g_Pitcher.ballCurrentPosition, sizeof(VecXYZ));
    memcpy(&vel, &g_Pitcher.ballVelocity, sizeof(VecXYZ));
    memcpy(&accel, &g_Pitcher.pitchCurveVeloV1, sizeof(VecXYZ));

    while (pos.z > endZ) {
        peachDaisyStarPitch_stepPhysics(&pos, &vel, &accel, TRUE);
    }

    pos.y = -pos.y;

    if (side) {
        setDaisyStarEffectTarget(&pos);
    } else {
        setPeachStarEffectTarget(&pos);
    }
}
