#ifndef __UI_FILE_0X800204CC_H_
#define __UI_FILE_0X800204CC_H_

#include "mssbTypes.h"
#include "main/ui/scene_transition.h"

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

#endif // !__UI_FILE_0X800204CC_H_
