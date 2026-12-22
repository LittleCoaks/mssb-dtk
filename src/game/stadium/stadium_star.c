#define SQRT2_LINKAGE static
#include "game/stadium/stadium_star.h"
#define REP_HEADER_DATA_FN getRepHeaderData_stadiumStar
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/animation/scene_effects.h"
#include "game/sound/m_sound.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/scene_task_list.h"

// The part of the shared effects block (g_SceneEffects, used by ~30 units) that the
// stadium star effect owns.
typedef struct _StadiumStarState {
    /*0x000*/ u8 _000[0x3AC];
    /*0x3AC*/ u32 flags;
    /*0x3B0*/ u8 _3B0[0x3E8 - 0x3B0];
    /*0x3E8*/ Vec starPos;
    /*0x3F4*/ Vec starRot;
    /*0x400*/ u8 _400[4];
    /*0x404*/ s16 starFrames;
    /*0x406*/ u8 _406[4];
    /*0x40A*/ u8 starActive;
    /*0x40B*/ u8 _40B[0x479 - 0x40B];
    /*0x479*/ u8 _479;
    /*0x47A*/ u8 _47A[0x480 - 0x47A];
} StadiumStarState; // size: 0x480

#define STADIUM_STAR_FRAMES 80
#define STADIUM_STAR_MAX_STARS 5
#define SFX_STAR_AWARDED 0x19D

extern StadiumStarState g_SceneEffects;

// .text:0x000CB7E8 size:0xC0 mapped:0x8070A87C
void stadiumStarAwarded(f32 x, f32 y, f32 z) {
    g_SceneEffects.starPos.x = x;
    g_SceneEffects.starPos.y = y;
    g_SceneEffects.starPos.z = z;
    g_SceneEffects.starRot.z = 0.0f;
    g_SceneEffects.starRot.y = 0.0f;
    g_SceneEffects.starRot.x = 0.0f;
    g_SceneEffects.starFrames = STADIUM_STAR_FRAMES;
    g_SceneEffects.starActive = TRUE;
    g_SceneEffects.flags |= 4;
    insertSceneTask(stadiumStarAnimation, (u16)(currentDrawingItem->priority + 1));
    playSoundEffect(SFX_STAR_AWARDED);
    if (g_GameLogic.TeamStars[g_GameLogic.teamBatting] < STADIUM_STAR_MAX_STARS) {
        g_GameLogic.TeamStars[g_GameLogic.teamBatting]++;
    }
    g_GameLogic.stadiumStarObtained = TRUE;
}

// .text:0x000CB7D4 size:0x14 mapped:0x8070A868
void stadiumStar_stop(void) {
    g_SceneEffects.starFrames = 0;
}

// .text:0x000CB738 size:0x9C mapped:0x8070A7CC
void stadiumStarAnimation(void) {
    StadiumStarState* star = &g_SceneEffects;

    if (g_d_GameSettings._55 != 0 || star->_479 != 0 || star->starFrames-- == 0) {
        star->starActive = FALSE;
        removeCurrentDrawingItem();
    } else {
        stadiumStar_installDrawHooks();
        star->starPos.y += -0.03125f;
        star->starRot.y += 0.15707964f;
    }
}
