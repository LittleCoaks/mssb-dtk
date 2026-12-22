#define SQRT2_LINKAGE static
#include "game/stadium/stadium_star.h"
#define REP_HEADER_DATA_FN getRepHeaderData_stadiumStar
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/animation/scene_effects.h"
#include "game/animation/scene_fx.h"
#include "game/sound/m_sound.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/scene_task_list.h"

#define SCENE_FX_STADIUM_STAR 4 // bit in g_SceneEffects.flags
// Frames left before the star disappears. scene_fx.h has no name for it yet.
#define STADIUM_STAR_FRAMES_LEFT(marker) (*(s16*)&(marker)._1C[4])

#define STADIUM_STAR_FRAMES 80
#define STADIUM_STAR_MAX_STARS 5
#define SFX_STAR_AWARDED 0x19D

// .text:0x000CB7E8 size:0xC0 mapped:0x8070A87C
void stadiumStarAwarded(f32 x, f32 y, f32 z) {
    g_SceneEffects.starMarker.pos.x = x;
    g_SceneEffects.starMarker.pos.y = y;
    g_SceneEffects.starMarker.pos.z = z;
    g_SceneEffects.starMarker.rot.z = 0.0f;
    g_SceneEffects.starMarker.rot.y = 0.0f;
    g_SceneEffects.starMarker.rot.x = 0.0f;
    STADIUM_STAR_FRAMES_LEFT(g_SceneEffects.starMarker) = STADIUM_STAR_FRAMES;
    g_SceneEffects.starMarker.active = TRUE;
    g_SceneEffects.flags |= SCENE_FX_STADIUM_STAR;
    insertSceneTask(stadiumStarAnimation, (u16)(currentDrawingItem->priority + 1));
    playSoundEffect(SFX_STAR_AWARDED);
    if (g_GameLogic.TeamStars[g_GameLogic.teamBatting] < STADIUM_STAR_MAX_STARS) {
        g_GameLogic.TeamStars[g_GameLogic.teamBatting]++;
    }
    g_GameLogic.stadiumStarObtained = TRUE;
}

// .text:0x000CB7D4 size:0x14 mapped:0x8070A868
// Not called.
void stadiumStar_stop(void) {
    STADIUM_STAR_FRAMES_LEFT(g_SceneEffects.starMarker) = 0;
}

// .text:0x000CB738 size:0x9C mapped:0x8070A7CC
void stadiumStarAnimation(void) {
    SceneFx* fx = &g_SceneEffects;

    if (g_d_GameSettings._55 != 0 || fx->paused || STADIUM_STAR_FRAMES_LEFT(fx->starMarker)-- == 0) {
        fx->starMarker.active = FALSE;
        removeCurrentDrawingItem();
    } else {
        stadiumStar_installDrawHooks();
        fx->starMarker.pos.y += -0.03125f;
        fx->starMarker.rot.y += 0.15707964f;
    }
}
