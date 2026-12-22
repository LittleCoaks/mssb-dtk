#ifndef __MENUS_SYSTEM_MENU_CAMERA_H_
#define __MENUS_SYSTEM_MENU_CAMERA_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "Dolphin/mtx.h"

typedef struct CamPreset {
    /* 0x00 */ Vec eye;
    /* 0x0C */ Vec target;
    /* 0x18 */ f32 pitch;
    /* 0x1C */ f32 yaw;
    /* 0x20 */ f32 fov;
} CamPreset;

// The eye and target springs. Preset 0 turns them off.
typedef struct CamSpringParams {
    /* 0x00 */ f32 eyeK;
    /* 0x04 */ f32 eyeDamp;
    /* 0x08 */ f32 eyeRest;
    /* 0x0C */ f32 targetK;
    /* 0x10 */ f32 targetDamp;
    /* 0x14 */ f32 targetRest;
} CamSpringParams;

/* The camera block of the menu scenes (menuCamera). The trophy room code (records_trophy_scene.h) lays out
 * the same block without a field of view. */
typedef struct MenuCamera {
    /* 0x00 */ Mtx view;
    /* 0x30 */ u16 pitch;
    /* 0x32 */ u16 yaw;
    /* 0x34 */ f32 strafeSpeed;  // free look: sideways speed
    /* 0x38 */ f32 forwardSpeed; // free look: forward speed
    /* 0x3C */ f32 fov;
    /* 0x40 */ Vec target;
    /* 0x4C */ Vec eye;
    /* 0x58 */ s32 _58; // cleared on snap, never read
} MenuCamera;

extern MenuCamera menuCamera;
extern CamPreset menuCameraPresets[20];
extern CamSpringParams menuCameraSpringParams[3];

// Not declared here, because the callers declare them with other parameters:
// menuCamera_snapToPreset(Mtx view) (called without the argument), menuCamera_setFollowSlot(s16 slot)
// and menuCamera_setEyeFollowsSlot(u8 follow).
void menuCamera_springTarget(void *view, Vec *position);
void menuCamera_springTarget2D(void *view, Vec *position);
void menuCamera_springEye(void *view, Vec *position);
void menuCamera_updateDebugFreeLook(Mtx view);
void menuCamera_updatePreset(Mtx view);
void menuCamera_update(Mtx view);
void menuCamera_setSpringPreset(s32 preset);
void menuCamera_resetSpring(s32 preset);

#endif // !__MENUS_SYSTEM_MENU_CAMERA_H_
