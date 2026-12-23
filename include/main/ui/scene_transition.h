#ifndef __UI_SCENE_TRANSITION_H_
#define __UI_SCENE_TRANSITION_H_

#include "mssbTypes.h"

void changeSceneWithPortrait(E(u8, SCENE_TRANSITION) request, s8 charID);

typedef struct {
    /*0x00*/ void* texture;       // loaded UI texture block (loadSceneTransitionTexture)
    /*0x04*/ void* image;         // the texture record drawLoadingTipTexture draws
    /*0x08*/ u16 duration;        // frames of the running fade
    /*0x0A*/ u8 _0A[2];
    /*0x0C*/ u16 requestDuration; // duration passed with the request, in frames (0 = no animation)
    /*0x0E*/ u16 fade;            // overlay alpha, 0..255
    /*0x10*/ E(u8, SCENE_TRANSITION) state;   // running transition, advanced by updateSceneTransition
    /*0x11*/ E(u8, SCENE_TRANSITION) request; // pending request, NONE = none
    /*0x12*/ E(u8, BOOL) done;             // set when a fade-out has finished
    /*0x13*/ E(u8, BOOL) covered;          // set while the screen is fully covered
    /*0x14*/ E(s8, CHAR_ID) transitionPortraitCharID;
    /*0x15*/ u8 _15;
    /*0x16*/ E(u8, BOOL) overlayActive;
    /*0x17*/ u8 _17;
    /*0x18*/ u8 textureFile;
    /*0x19*/ u8 textureStage;     // 0 idle, 1 loading, 2 ready
    /*0x1A*/ u8 textureAlpha;     // alpha of the loaded texture, faded in by drawLoadingTipTexture
    /*0x1B*/ u8 textureFileLast;  // 0xFF = none
} SceneChangeState; // the object at sceneTransition

/* updateSceneTransition's task: a MenuScene, then its own state. */
typedef struct SceneTransitionTask {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u16 firstHandle;
    /* 0x16 */ u16 handleCount;
    /* 0x18 */ u16 frame; // of the running fade
    /* 0x1A */ u16 _1A;
    /* 0x1C */ u16 captionBlock; // text block of the loading tip's caption
    /* 0x1E */ u16 _1E;
} SceneTransitionTask;

void changeScene(E(u8, SCENE_TRANSITION) request, u16 duration);

// Screen transition IDs (scene_transition.c). changeScene and
// changeSceneWithPortrait take one as a request and
// store it in SceneChangeState.request; updateSceneTransition runs the transition and
// keeps its state in SceneChangeState.state. Requests and states share
// these values: a request of N usually enters state N.
//
// Each style covers the screen, holds it covered (SceneChangeState.covered is
// set), then waits for the request that reveals it again and sets
// SceneChangeState.done. changeScene turns a reveal request of FADE_IN,
// RANDOM_IN or LOADING_IN into the one that matches the style now covering the
// screen. A duration of 0 skips the animated part.
typedef enum _SCENE_TRANSITION {
    /*  0 */ SCENE_TRANSITION_NONE,           // no transition running, no request
    /*  1 */ SCENE_TRANSITION_FADE_IN,        // black overlay (record 0) fades out, revealing the screen
    /*  2 */ SCENE_TRANSITION_FADE_HOLD,      // screen covered by black; waits for FADE_IN
    /*  3 */ SCENE_TRANSITION_FADE_OUT,       // fade to black
    /*  4 */ SCENE_TRANSITION_RANDOM_OUT,     // fade in record 1, showing element 0x15 or 0x09 picked at random
    /*  5 */ SCENE_TRANSITION_RANDOM_HOLD,    // screen covered by record 1; waits for RANDOM_IN
    /*  6 */ SCENE_TRANSITION_RANDOM_IN,      // record 1 fades out
    /*  7 */ SCENE_TRANSITION_OVERLAY_PLAY,   // startTransitionOverlayTask plays the transitionOverlayRecordDescs element once, then sets done
    /*  8 */ SCENE_TRANSITION_OVERLAY_SKIPPED, // OVERLAY_PLAY or OVERLAY_SHOW asked with duration 0; nothing handles it
    /*  9 */ SCENE_TRANSITION_OVERLAY_SHOW,   // startTransitionOverlayTask shows the transitionOverlayRecordDescs element; no request in the game uses it
    /* 10 */ SCENE_TRANSITION_PORTRAIT_IN,    // challenge portrait screen (record 2) fades out
    /* 11 */ SCENE_TRANSITION_PORTRAIT_HOLD,  // portrait screen up (covered from frame 10); waits for PORTRAIT_IN
    /* 12 */ SCENE_TRANSITION_PORTRAIT_OUT,   // plays the portrait screen in, drawing transitionPortraitCharID
    /* 13 */ SCENE_TRANSITION_LOADING_IN,     // loading screen (record 3, texture and caption 0x92 + textureFile) fades out
    /* 14 */ SCENE_TRANSITION_LOADING_HOLD,   // loading screen up; waits for LOADING_IN
    /* 15 */ SCENE_TRANSITION_LOADING_OUT,    // fade in the loading screen picked by pickLoadingTip
} SCENE_TRANSITION;

// The change to a match: the demos show a random picture where the finished game shows the loading screen.
#define SCENE_TRANSITION_TO_MATCH US_JP_DEMO(SCENE_TRANSITION_LOADING_OUT, SCENE_TRANSITION_LOADING_OUT, SCENE_TRANSITION_RANDOM_OUT)

extern SceneChangeState sceneTransition;
BOOL loadSceneTransitionTexture(s32 file);
BOOL loadStadiumUIFile(void);
void initSceneTransition(void);
s32 restoreMasterVolume(void (*callback)(void));
s32 muteMasterVolume(void (*callback)(void));

#endif // !__UI_SCENE_TRANSITION_H_
