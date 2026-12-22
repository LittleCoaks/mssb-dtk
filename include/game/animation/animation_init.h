#ifndef __GAME_ANIMATION_ANIMATION_INIT_H_
#define __GAME_ANIMATION_ANIMATION_INIT_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"
#include "game/animation/anim_object.h"

#define ANIM_SLOT_COUNT 13

/* One row of the setup tables (animSetupEntries, animSetupFielderEntries, animSetupScriptEntries). */
typedef struct AnimSetupEntry {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ f32 direction;
    /*0x10*/ s16 animId;
    /*0x12*/ s16 startFrame;
    /*0x14*/ u8 slot;
    /*0x15*/ u8 _15;
    /*0x16*/ u8 loop;
    /*0x17*/ u8 startMode;
    /*0x18*/ u8 _18;
    /*0x19*/ E(u8, BOOL) keepPosition;
    /*0x1A*/ u8 _1A[2];
} AnimSetupEntry; // size: 0x1C

/* One actor of a cut-scene, 0x2C bytes each. The camera script fills pos, walkSpeed and arriveFrames. */
typedef struct CutsceneActor {
    /*0x00*/ VecXYZ pos; // where the actor walks to
    /*0x0C*/ f32 angle;
    /*0x10*/ f32 targetAngle;
    /*0x14*/ f32 walkSpeed; // per frame
    /*0x18*/ f32 distance;  // to pos when the walk was set up
    /*0x1C*/ f32 startFramesLeft; // CUTSCENE_MOVE_WITH_ANIM: start walking once the animation has this many frames left
    /*0x20*/ f32 walkFrames;
    /*0x24*/ u8 _24[4];
    /*0x28*/ E(u8, BOOL) done;
    /*0x29*/ E(u8, BOOL) active;
    /*0x2A*/ u8 _2A[2];
} CutsceneActor; // size: 0x2C

/* AnimScreenState.mode */
typedef enum CUTSCENE_MODE {
    CUTSCENE_MODE_STAR_CHANCE = 0,
    CUTSCENE_MODE_1 = 1, // fn_3_230D4, never reached
    CUTSCENE_MODE_CHAMPIONSHIP = 2,
    CUTSCENE_MODE_HOME_RUN_END = 3,
    CUTSCENE_MODE_HOME_RUN_TROT = 4,
    CUTSCENE_MODE_HIT_CELEBRATION = 5
} CUTSCENE_MODE;

/* AnimScreenState.moveMode */
typedef enum CUTSCENE_MOVE {
    CUTSCENE_MOVE_SET_SPEED = 1,
    CUTSCENE_MOVE_CHARACTER_SPEED = 2,
    CUTSCENE_MOVE_WITH_ANIM = 3 // arrive as the current animation ends
} CUTSCENE_MOVE;

/* The block pointed to by g_pCutsceneState. */
typedef struct AnimScreenState {
    /*0x000*/ CutsceneActor actors[ANIM_SLOT_COUNT];
    /*0x23C*/ s16 frame;
    /*0x23E*/ s16 endFrame;
    /*0x240*/ s16 setupIndex[ANIM_SLOT_COUNT]; // row of the setup table each actor was placed from, -1 = not used
    /*0x25A*/ s16 commandFrames; // frames the camera script has waited in its current command
    /*0x25C*/ E(u8, BOOL) active;
    /*0x25D*/ E(u8, CUTSCENE_MODE) mode;
    /*0x25E*/ u8 cameraScene;
    /*0x25F*/ u8 _25F;
    /*0x260*/ s8 situation; // row of vsSituations, -1 = none
    /*0x261*/ u8 displayState[ANIM_SLOT_COUNT];
    /*0x26E*/ u8 isPosed[ANIM_SLOT_COUNT]; // set up by animSetup_applyEntry and not yet synced to the play
    /*0x27B*/ s8 lastSituationPriority;
    /*0x27C*/ E(s8, BOOL) skipped;
    /*0x27D*/ u8 _27D;
    /*0x27E*/ E(s8, BOOL) footstepShakeActive;
    /*0x27F*/ E(s8, CUTSCENE_MOVE) moveMode;
    /*0x280*/ E(s8, BOOL) canSkip;
    /*0x281*/ u8 _281[0x284 - 0x281];
} AnimScreenState; // size: 0x284

void animSetup_applyFielderEntry(int setupIndex);
void animSetup_applyEntry(int setupIndex, int queueAnim);
void animSetup_resetState(int value);
void animSetup_clearSlots(void);
void fn_3_24F20(void);
void animSetup_startScript(int scriptIndex);
void initializeAnimations(void);

#endif // !__GAME_ANIMATION_ANIMATION_INIT_H_
