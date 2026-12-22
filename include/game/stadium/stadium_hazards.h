#ifndef __GAME_STADIUM_STADIUM_HAZARDS_H_
#define __GAME_STADIUM_STADIUM_HAZARDS_H_

// Types and data shared by the per-stadium files: the particles their hazards emit, the texture
// index inside a model's display list, and the ball hit markers.

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "C3/actor.h"
#include "Dolphin/OS/OSCache.h"
#include "C3/skinning.h"
#include "C3/geoPalette.h"
#include "game/stadium/stadium_framework.h"
#include "main/effects/particle_effects.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "musyx/musyx.h"

typedef void (*StadiumObjectCallback)(StadiumObject* obj);
typedef int (*StadiumBallHitCallback)(int idx, int arg2, void* arg3);

// A ParticleNode as the stadium hazards use it: everything the shared drawing code does not read
// (0x1C to 0x37 and 0x4F on) holds the hazard's own values.
typedef struct _HazardParticle {
    /*0x00*/ struct _HazardParticle* next;
    /*0x04*/ Vec pos;
    /*0x10*/ Vec vel;
    /*0x1C*/ union {
        Vec startPos;
        struct {
            /*0x1C*/ f32 size;       // starting size of a flame, full size of a smoke puff
            /*0x20*/ f32 growthRate; // 0 to 1
            /*0x24*/ f32 alphaLevel; // alpha before rounding
        };
    };
    /*0x28*/ u8 _28[0x38 - 0x28];
    /*0x38*/ f32 sizeX;
    /*0x3C*/ f32 sizeY;
    /*0x40*/ u8 colorR;
    /*0x41*/ u8 colorG;
    /*0x42*/ u8 colorB;
    /*0x43*/ u8 alpha;
    /*0x44*/ u8 _44[0x48 - 0x44];
    /*0x48*/ s16 delay; // frames until the particle appears
    /*0x4A*/ s16 life;
    /*0x4C*/ u8 index;
    /*0x4D*/ u8 texIndex;
    /*0x4E*/ u8 _4E;
    /*0x4F*/ union {
        u8 lifeSpan; // the value life started from
        E(u8, BOOL) isShrinking;
        E(u8, BOOL) isRingPuff;
    };
    /*0x50*/ E(u8, BOOL) drawAfterModel;
    /*0x51*/ u8 _51[0x58 - 0x51];
} HazardParticle; // size: 0x58

// A ParticleGroup as the stadium hazards use it; 0x18 on belongs to the hazard.
typedef struct _HazardParticleGroup {
    /*0x00*/ struct _HazardParticleGroup* prev;
    /*0x04*/ struct _HazardParticleGroup* next;
    /*0x08*/ BOOL (*update)(struct _HazardParticleGroup* group); // NULL once the group is freed
    /*0x0C*/ HazardParticle* particles;
    /*0x10*/ u32 texture;
    /*0x14*/ u16 kind : 4;
    /*0x14*/ u16 count : 12;
    /*0x16*/ u8 priority;
    /*0x17*/ u8 active : 1;
    /*0x17*/ u8 type : 7;
    /*0x18*/ union {
        // Flames: emitted from a fixed point.
        struct {
            /*0x18*/ Vec origin;
            /*0x24*/ u8 flameIndex;
            /*0x25*/ u8 _25;
        };
        // Smoke, trails and explosions: follow an object for a number of frames.
        struct {
            /*0x18*/ Vec* targetPos;
            /*0x1C*/ u8 _1C[0x20 - 0x1C];
            /*0x20*/ struct _StadiumObject* target;
            /*0x24*/ s32 framesLeft;
        };
        // Sand bursts.
        struct {
            /*0x18*/ s32 burstFramesLeft;
            /*0x1C*/ u8 _1C_burst[0x20 - 0x1C];
            /*0x20*/ void* owner;
        };
    };
    /*0x28*/ u8 _28[0x60 - 0x28];
} HazardParticleGroup; // size: 0x60

// Display list entries with this id set the texture; the low bits of the setting are its index.
#define DISPLAY_STATE_TEXTURE 1
#define DISPLAY_STATE_TEXTURE_INDEX 0x1FFF

// The setting of entry `state` in the display list of bone `bone` of a stadium object's model.
#define MODEL_DISPLAY_STATE(model, bone, state) \
    (&(model)->actor->boneArray[bone]->dispObj->displayData->displayStateList[state])

// The ball hit markers: 2D records placed on screen over the point where the ball hit a hazard.
// Records come in pairs, and the second one is used while the ball has not bounced twice.
typedef enum _HIT_MARKER_STATE {
    HIT_MARKER_OFF = 0,
    HIT_MARKER_QUEUED = 1,
    HIT_MARKER_PLAYING = 2,
} HIT_MARKER_STATE;

// UIRecord.unk69[0] once a record's animation has played to its end.
#define UI_RECORD_ANIM_DONE 2

#define HIT_MARKER_RECORD(scene, marker) \
    ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (marker)].object)

// An entry of hugeAnimStruct.objects, the animated characters (0 to 8 are the fielders).
typedef struct _StadiumCharacter {
    /*0x00*/ u8 _00[0x34];
    /*0x34*/ Vec pos;
} StadiumCharacter;

typedef struct _StadiumLightInput {
    Vec pos;
    GXColor color;
} StadiumLightInput;

extern StadiumLightInput lbl_80367318[4];

// State of the full-screen blur; the same struct as UIBlurState in main/graphics/screen_capture.c.
typedef struct _StadiumBlurState {
    /*0x00*/ f32 scale;
    /*0x04*/ f32 f4;
    /*0x08*/ f32 jitterX;
    /*0x0C*/ f32 jitterY;
    /*0x10*/ u16 width;
    /*0x12*/ u16 height;
    /*0x14*/ u16 textureHeight;
    /*0x16*/ u8 _16;
    /*0x17*/ u8 alpha;
    /*0x18*/ u8 textMode;
    /*0x19*/ u8 repeat;
    /*0x1A*/ u8 red;
    /*0x1B*/ u8 green;
    /*0x1C*/ u8 blue;
    /*0x1D*/ u8 flags;
    /*0x1E*/ u8 _1E[2];
} StadiumBlurState; // size: 0x20

extern StadiumBlurState lbl_803C5090;

// The state block in main/system/main.c, a plain u8[0x30] there.
extern struct {
    /*0x00*/ u8 _00[0x28];
    /*0x28*/ E(u8, BOOL) isSimulationPaused;
    /*0x29*/ u8 _29[0x30 - 0x29];
} lbl_80366158;
#define HAZARDS_ANIMATE (lbl_80366158.isSimulationPaused == 0)

// Plays one of the current stadium's hazard sounds at its volume and reverb from the sound tables.
static inline SND_VOICEID playStadiumHazardSound(s32 sound) {
    SND_VOICEID voice;
    u8 level;
    s32 stadium = g_d_GameSettings.StadiumID;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        level = lbl_3_data_84B8[sound * 2];
    } else {
        level = stadiumHazardSoundFxRelated[stadium * 0x1E + sound * 2];
    }
    voice = sndFXStartEx(stadiumHazardSoundIDs[stadium] + sound, level, 63, 0);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        level = lbl_3_data_84B8[sound * 2 + 1];
    } else {
        level = stadiumHazardSoundFxRelated[stadium * 0x1E + sound * 2 + 1];
    }
    sndFXCtrl(voice, 91, level);
    return voice;
}

#endif // !__GAME_STADIUM_STADIUM_HAZARDS_H_
