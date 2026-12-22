#ifndef __UI_SCENE_TRANSITION_H_
#define __UI_SCENE_TRANSITION_H_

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

#endif // !__UI_SCENE_TRANSITION_H_
