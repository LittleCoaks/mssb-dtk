#ifndef __GAME_CAMERA_CUTSCENE_STATE_H_
#define __GAME_CAMERA_CUTSCENE_STATE_H_

#include "mssbTypes.h"
#include "game/math/vectors.h"

// Slots are the fielders 0-8 and the runners 9-12.
#define CUTSCENE_SLOT_COUNT 13

typedef enum _CUTSCENE_KIND {
    /* 0 */ CUTSCENE_KIND_STAR_CHANCE_VS,
    /* 1 */ CUTSCENE_KIND_1, // camera scene 107, whose script is empty
    /* 2 */ CUTSCENE_KIND_CHAMPIONSHIP,
    /* 3 */ CUTSCENE_KIND_HOME_RUN_END,
    /* 4 */ CUTSCENE_KIND_HOME_RUN_TROT,
    /* 5 */ CUTSCENE_KIND_BATTER_CELEBRATION, // after a single, double or triple
} CUTSCENE_KIND;

typedef enum _CUTSCENE_WALK_MODE {
    /* 0 */ CUTSCENE_WALK_MODE_NONE,
    /* 1 */ CUTSCENE_WALK_MODE_TARGET_SPEED,    // the speed in camWalkTargets
    /* 2 */ CUTSCENE_WALK_MODE_CHARACTER_SPEED, // the speed in characterWalkSpeeds
    /* 3 */ CUTSCENE_WALK_MODE_DURING_ANIM,     // arrive as the animation ends
} CUTSCENE_WALK_MODE;

// Where one slot is walking to. Set by the CAM_CMD_WALK_TO commands, moved by versus_screens.c.
typedef struct CutsceneWalk {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ f32 angle; // facing now, turned toward targetAngle
    /*0x10*/ f32 targetAngle;
    /*0x14*/ f32 speed;
    /*0x18*/ f32 dist;
    /*0x1C*/ f32 stopFrames; // stops walking with this many animation frames left
    /*0x20*/ f32 walkFrames;
    /*0x24*/ u8 _24[4];
    /*0x28*/ u8 doneInd;
    /*0x29*/ u8 activeInd;
    /*0x2A*/ u8 _2A[2];
} CutsceneWalk; // size: 0x2C

// The cut scene being played by versus_screens.c with a camera script. match_main.c owns the object
// (cutsceneStateStorage) and points g_pCutsceneState at it.
typedef struct CutsceneState {
    /*0x000*/ CutsceneWalk walks[CUTSCENE_SLOT_COUNT];
    /*0x23C*/ s16 frame;
    /*0x23E*/ s16 endFrame;
    /*0x240*/ s16 setupEntry[CUTSCENE_SLOT_COUNT]; // last anim setup row applied to the slot, -1 for none
#if VERSION >= VERSION_JP // the demos have no wait for the championship pose
    /*0x25A*/ s16 championshipPoseFrame;
#endif
    /*0x25C*/ u8 activeInd;
    /*0x25D*/ u8 kind; // CUTSCENE_KIND
    /*0x25E*/ u8 _25E; // only set by animSetup_startScript, from its script
    /*0x25F*/ u8 _25F; // set to 1, never read
    /*0x260*/ s8 situation; // vsSituations row, -1 for none
    /*0x261*/ u8 visibleInd[CUTSCENE_SLOT_COUNT];
    /*0x26E*/ u8 setupAppliedInd[CUTSCENE_SLOT_COUNT]; // cleared once the slot's object has been moved, never read
    /*0x27B*/ s8 lastSituationRank;
    /*0x27C*/ s8 skippedInd;
    /*0x27D*/ u8 _27D; // cleared, never read
    /*0x27E*/ s8 shakeCameraInd; // DK's and Bowser's steps shake the camera during a home run trot
    /*0x27F*/ s8 walkMode; // CUTSCENE_WALK_MODE
#if VERSION >= VERSION_JP // the demos can always skip the championship scene
    /*0x280*/ s8 skipAllowedInd;
    /*0x281*/ u8 _281[3];
#endif
} CutsceneState; // size: 0x284

extern CutsceneState* g_pCutsceneState;

#endif // !__GAME_CAMERA_CUTSCENE_STATE_H_
