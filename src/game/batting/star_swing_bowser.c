#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_starSwingBowser
#include "game/batting/star_swing_bowser.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/mtx.h"
#include "game/animation/scene_fx.h"
#include "main/effects/particle_effects.h"

extern struct { u8 _00[0x28]; u8 _28; } lbl_80366158;

static BallTrailParams bowserStarSwingEmitters[3] = {
    {0, 4, 6, 110000, 1000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xFFFFFF00, {0, 50000}, 20000},
    {0, 4, 6, 110000, 1000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xFFFFFF00, {0, 50000}, 20000},
    {0, 4, 6, 150000, 1000, 90000, 40, 1, 102000, 101000, 100, 2000000, 0xFFFFFF00, {0, 50000}, 20000},
};

// .text:0x0015F574 size:0xD4 mapped:0x8079E608
void bowserStarSwing_spawnTrail(void) {
    VecXYZ delta;
    VecXYZ* position;
    int effectIndex;

    if (g_GameLogic.bOD_framesInLiveBallScene >= 0) {
        effectIndex = 2;
    } else {
        int frames = g_Ball.framesSinceHit;
        effectIndex = frames > 0;
    }

    position = &g_SceneEffects.starEffectPos;
    PSVECSubtract((Vec*)&g_SceneEffects.starEffectPrevPos, (Vec*)position, (Vec*)&delta);
    if (PSVECMag((Vec*)&delta)) {
        bowserStarSwingEmitters[effectIndex].texture = g_SceneEffects.texture;
        if (lbl_80366158._28 == FALSE) {
            fn_8002C2D0((Vec*)position, (Vec*)&delta, (u8*)&bowserStarSwingEmitters[effectIndex]);
        }
    }
}
