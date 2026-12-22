#ifndef __GAME_ANIMATION_SCENE_FX_H_
#define __GAME_ANIMATION_SCENE_FX_H_

// g_SceneEffects, the block of state shared by the in-game effects. scene_effects.c owns it.

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"
#include "main/model/actor_util.h"
#include "main/model/File_0x800bdd74.h"
#include "main/system/scene_task_list.h"

typedef struct _SunLayer {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ s16 texture;
    /*0x0E*/ u8 kind;
    /*0x0F*/ u8 zMode; // setSpriteZPreset mode: 0 = no depth test, 2 = GX_LESS, else GX_LEQUAL
} SunLayer; // size: 0x10

typedef struct _SceneStarMarker {
    /*0x00*/ u32 _00;
    /*0x04*/ VecXYZ pos;
    /*0x10*/ VecXYZ rot;
    /*0x1C*/ u8 _1C[0xA];
    /*0x26*/ u8 active;
    /*0x27*/ u8 _27;
} SceneStarMarker;

typedef struct _SceneFx {
    /*0x000*/ DrawingSceneStruct* sceneItem;
    /*0x004*/ u32 texture;
    /*0x008*/ void* hudModel;
    /*0x00C*/ u32* contactWordFiles; // 44 offsets relative to the table before relocation
    /*0x010*/ ActorObjectTable* actorList;
    /*0x014*/ ActRelatedEffect effects[10];
    /*0x3AC*/ u32 flags;
    /*0x3B0*/ u8 hudLoaded;
    /*0x3B1*/ u8 _3B1;
    /*0x3B2*/ u8 _3B2[0x2];
    /*0x3B4*/ u8* textures;
    /*0x3B8*/ SunLayer* sunLayers;
    /*0x3BC*/ VecXYZ sunPos;
    /*0x3C8*/ u32 sunTick;
    /*0x3CC*/ u32 sunPeriod;
    /*0x3D0*/ f32 _3D0;
    /*0x3D4*/ f32 _3D4;
    /*0x3D8*/ f32 _3D8;
    /*0x3DC*/ f32 _3DC;
    /*0x3E0*/ u8 sunActive;
    /*0x3E1*/ u8 sunOnScreen;
    /*0x3E2*/ u8 sunVisible;
    /*0x3E3*/ u8 _3E3[0x1];
    /*0x3E4*/ SceneStarMarker starMarker;
    /*0x40C*/ void* _40C[3];
    /*0x418*/ u8 _418;
    /*0x419*/ u8 contactKind;
    /*0x41A*/ u8 contactHandle;
    /*0x41B*/ u8 _41B[0x1];
    /*0x41C*/ VecXYZ contactPos;
    /*0x428*/ VecXYZ starPitchEffectPos;  // where the star pitch and star swing flashes are drawn
    /*0x434*/ VecXYZ starSwingEffectPos;
    /*0x440*/ VecXYZ starEffectPos;
    /*0x44C*/ VecXYZ starEffectPrevPos;
    /*0x458*/ VecXYZ garlicDecoyPrevPos;
    /*0x464*/ s16 starEffectFrames;
    /*0x466*/ E(u8, BOOL) starEffectActive;
    /*0x467*/ E(s8, CAPTAIN_STAR_TYPE) starEffectCaptain;
    /*0x468*/ u8 _468[0x8];
    /*0x470*/ u8 winnerSpotlightActive;
    /*0x471*/ u8 _471[0x1];
    /*0x472*/ u8 winnerSpotlightSlots[5]; // [0] = count, [1..4] = actor slots
    /*0x477*/ E(u8, BOOL) chargeGlowActive[2];
    /*0x479*/ u8 paused;
    /*0x47A*/ u16 garlicLandingBurstFrames[2]; // Wario, Waluigi
    /*0x47E*/ u8 _47E[0x2];
} SceneFx; // size: 0x480

extern SceneFx g_SceneEffects;

#endif // !__GAME_ANIMATION_SCENE_FX_H_
