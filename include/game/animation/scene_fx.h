#ifndef __GAME_ANIMATION_SCENE_FX_H_
#define __GAME_ANIMATION_SCENE_FX_H_

// g_SceneEffects, the block of state shared by the in-game effects. scene_effects.c owns it.

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"
#include "main/model/morph_tracks.h"
#include "main/model/actor_object.h"
#include "main/system/scene_task_list.h"

/* SunLayer.kind. drawSun draws kinds 0 to 3. SUN_LAYER_KIND_SUN_POS is not a layer: setSunLocation stops at the first entry of this kind and stores its pos as the sun's position. */
typedef enum _SUN_LAYER_KIND {
    SUN_LAYER_KIND_SPIN = 0,          // quad turned by the sun's spin angle
    SUN_LAYER_KIND_SPIN_MIRRORED = 1, // as SPIN, with the cosine negated
    SUN_LAYER_KIND_SQUARE = 2,        // axis-aligned square, alpha falls with distance from screen centre
    SUN_LAYER_KIND_TILTED = 3,        // quad tilted and spun by a quaternion, alpha falls with distance
    SUN_LAYER_KIND_SUN_POS = 4,
} SUN_LAYER_KIND;

typedef struct _SunLayer {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ s16 texture;
    /*0x0E*/ E(u8, SUN_LAYER_KIND) kind;
    /*0x0F*/ u8 zMode; // setSpriteZPreset mode: 0 = no depth test, 2 = GX_LESS, else GX_LEQUAL
} SunLayer; // size: 0x10

typedef struct _SceneStarMarker {
    /*0x00*/ u32 _00;
    /*0x04*/ VecXYZ pos;
    /*0x10*/ VecXYZ rot;
    /*0x1C*/ u8 _1C[4];
    /*0x20*/ s16 framesLeft;
    /*0x22*/ u8 _22[4];
    /*0x26*/ u8 active;
    /*0x27*/ u8 _27;
} SceneStarMarker;

/* SceneFx.flags: each on-screen effect has a "start" bit, set by whoever triggers it, and a "running" bit
 * that contactWord_update swaps it for. */
typedef enum SCENE_FX_FLAG {
    SCENE_FX_CONTACT_WORD_START = 0x001,
    SCENE_FX_CONTACT_WORD_RUNNING = 0x002,
    SCENE_FX_STAR_MARKER_START = 0x004,
    SCENE_FX_STAR_MARKER_RUNNING = 0x008,
    SCENE_FX_STAR_PITCH_START = 0x010,
    SCENE_FX_STAR_PITCH_RUNNING = 0x020,
    SCENE_FX_CAPTAIN_SWING_START = 0x040, // captain star swing
    SCENE_FX_CAPTAIN_SWING_RUNNING = 0x080,
    SCENE_FX_STAR_SWING_START = 0x100, // star swing of any other character
    SCENE_FX_STAR_SWING_RUNNING = 0x200,

    SCENE_FX_CONTACT_WORD = SCENE_FX_CONTACT_WORD_START | SCENE_FX_CONTACT_WORD_RUNNING,
    SCENE_FX_STAR_MARKER = SCENE_FX_STAR_MARKER_START | SCENE_FX_STAR_MARKER_RUNNING,
    SCENE_FX_STAR_PITCH = SCENE_FX_STAR_PITCH_START | SCENE_FX_STAR_PITCH_RUNNING,
    SCENE_FX_CAPTAIN_SWING = SCENE_FX_CAPTAIN_SWING_START | SCENE_FX_CAPTAIN_SWING_RUNNING,
    SCENE_FX_STAR_SWING = SCENE_FX_STAR_SWING_START | SCENE_FX_STAR_SWING_RUNNING
} SCENE_FX_FLAG;

typedef struct _SceneFx {
    /*0x000*/ DrawingSceneStruct* sceneItem;
    /*0x004*/ u32 texture;
    /*0x008*/ void* hudModel;
    /*0x00C*/ u32* contactWordFiles; // 44 offsets relative to the table before relocation
    /*0x010*/ ActorObjectTable* actorList;
    /*0x014*/ MorphEffect effects[10];
    /*0x3AC*/ u32 flags; // enum SCENE_FX_FLAG
    /*0x3B0*/ u8 hudLoaded;
    /*0x3B1*/ u8 _3B1;
    /*0x3B2*/ u8 _3B2[0x2];
    /*0x3B4*/ u8* textures;
    /*0x3B8*/ SunLayer* sunLayers;
    /*0x3BC*/ VecXYZ sunPos;
    /*0x3C8*/ u32 sunTick;
    /*0x3CC*/ u32 sunPeriod;
    /*0x3D0*/ f32 sunFlareTilt;    // how far a tilted layer leans, by its distance from the screen centre
    /*0x3D4*/ f32 sunFlareSpin;    // how far it turns, by the sun's place on the screen
    /*0x3D8*/ f32 sunFlareStretch; // how much it grows, by its distance from the screen centre
    /*0x3DC*/ f32 sunFlareSize;    // size of a layer whose pos.z is 100
    /*0x3E0*/ u8 sunActive;
    /*0x3E1*/ u8 sunOnScreen;
    /*0x3E2*/ u8 sunVisible;
    /*0x3E3*/ u8 _3E3[0x1];
    /*0x3E4*/ SceneStarMarker starMarker;
    /*0x40C*/ void* effectFiles[3];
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
