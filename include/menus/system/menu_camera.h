#ifndef __MENUS_SYSTEM_MENU_CAMERA_H_
#define __MENUS_SYSTEM_MENU_CAMERA_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "Dolphin/mtx.h"
#include "menus/system/menu_work.h"

typedef struct CamPreset {
    /* 0x00 */ Vec eye;
    /* 0x0C */ Vec target;
    /* 0x18 */ f32 pitch;
    /* 0x1C */ f32 yaw;
    /* 0x20 */ f32 fov;
} CamPreset;

/* The camera block of the menu scenes (menuCamera). The trophy room code (rep_0DE0.h) lays out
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

extern CamPreset menuCameraPresets[20];
extern f32 menuCameraSpringParams[3][6];

/* Fields of the menus work area (menuWork + 0x190000) owned by the menu camera.
 * Vec fields hold x, y, z at +0, +4, +8. */
#define MENU_CAM_EYE                0x7608 /* Vec: current (spring-smoothed) eye */
#define MENU_CAM_TARGET             0x7614 /* Vec: current (spring-smoothed) look-at target */
#define MENU_CAM_EYE_PREV           0x7620 /* Vec: eye spring, previous position */
#define MENU_CAM_EYE_SPRING         0x762C /* Vec: eye spring, current output */
#define MENU_CAM_TARGET_PREV        0x7638 /* Vec: target spring, previous position */
#define MENU_CAM_TARGET_SPRING      0x7644 /* Vec: target spring, current output */
#define MENU_CAM_CLAMPED_EYE        0x7650 /* Vec: eye after the scene-bounds clamp (snap only) */
#define MENU_CAM_IN_BOUNDS_TARGET   0x765C /* Vec: look-at x/z, updated only while inside the bounds */
#define MENU_CAM_EYE_SPRING_K       0x7668 /* f32: eye spring stiffness */
#define MENU_CAM_EYE_SPRING_DAMP    0x766C /* f32: eye spring damping */
#define MENU_CAM_EYE_SPRING_REST    0x7670 /* f32: eye spring rest length */
#define MENU_CAM_TARGET_SPRING_K    0x7674 /* f32: target spring stiffness */
#define MENU_CAM_TARGET_SPRING_DAMP 0x7678 /* f32: target spring damping */
#define MENU_CAM_TARGET_SPRING_REST 0x767C /* f32: target spring rest length */
#define MENU_CAM_FOLLOW_SLOT        0x774A /* s16: character slot the camera follows, -1 = none */
#define MENU_CAM_MODE               0x7845 /* u8: MENU_CAM_MODE_* */
#define MENU_CAM_UNBOUNDED          0x7848 /* u8: nonzero skips the scene-bounds clamps */
#define MENU_CAM_PRESET             0x7849 /* u8: index into menuCameraPresets */
#define MENU_CAM_SPRING_ENABLED     0x7855 /* u8: springs on (set by menuCamera_setSpringPreset) */
#define MENU_CAM_EYE_FOLLOWS_SLOT   0x7856 /* u8: 1 = eye is offset by the followed slot too */

#define MENU_CAM_MODE_PRESET          0
#define MENU_CAM_MODE_DEBUG_FREE_LOOK 1

void menuCamera_springTarget(void *view, Vec *position);
void menuCamera_springTarget2D(void *view, Vec *position);
void menuCamera_springEye(void *view, Vec *position);
void menuCamera_updateDebugFreeLook(Mtx view);
void menuCamera_updatePreset(Mtx view);
void menuCamera_update(Mtx view);
void menuCamera_snapToPreset(Mtx view);
void menuCamera_setEyeFollowsSlot(u8 follow);
void menuCamera_setFollowSlot(s16 slot);
void menuCamera_setSpringPreset(s32 preset);
void menuCamera_resetSpring(s32 preset);

#endif // !__MENUS_SYSTEM_MENU_CAMERA_H_
