#include "menus/system/menu_camera.h"
#include "menus/system/menu_work_buffer.h"
#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_menus_menu_camera
#include "header_rep_data.h"
#include "stl/mem.h"
#include "main/graphics/look_at.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/GX/GXTransform.h"
#include "C3/control/frustum.h"

extern MenuWorkBuffer *menuWork;
extern MenuCamera menuCamera;
extern f32 wrapAngleRad(f32 arg0);
void fn_2_68DE8(s32 idx, void *dst);
extern void applyYScale14Over15(void *arg0, void *arg1);

static inline Vec springStep(Vec target, Vec pos, Vec prev, f32 scale, f32 k, f32 damping, f32 rest) {
    Vec toTarget;
    Vec scaledPrev;
    Vec prevDir;
    f32 dist;
    f32 mag;

    PSVECSubtract(&target, &pos, &toTarget);
    dist = PSVECDistance(&target, &pos);
    PSVECSubtract(&prev, &pos, &prevDir);
    PSVECScale(&prevDir, scale, &scaledPrev);
    mag = k * (rest - dist) + damping * (PSVECDotProduct(&scaledPrev, &toTarget) / dist);
    PSVECNormalize(&toTarget, &toTarget);
    PSVECScale(&toTarget, mag * scale, &toTarget);
    PSVECAdd(&target, &toTarget, &target);
    return target;
}

// .text:0x000946DC size:0x178 mapped:0x806D3770
void menuCamera_resetSpring(s32 preset) {
    f32 springOffset = 0.00002f;
    f32 prevOffset = 0.00001f;

    menuWork->cameraEyeSpringK = menuCameraSpringParams[preset][0];
    menuWork->cameraEyeSpringDamp = menuCameraSpringParams[preset][1];
    menuWork->cameraEyeSpringRest = menuCameraSpringParams[preset][2];
    menuWork->cameraTargetSpringK = menuCameraSpringParams[preset][3];
    menuWork->cameraTargetSpringDamp = menuCameraSpringParams[preset][4];
    menuWork->cameraTargetSpringRest = menuCameraSpringParams[preset][5];
    menuWork->cameraEyePrev.x = menuCamera.eye.x;
    menuWork->cameraEyePrev.y = menuCamera.eye.y;
    menuWork->cameraEyePrev.z = menuCamera.eye.z;
    menuWork->cameraEyeSpring.x = prevOffset + menuCamera.eye.x;
    menuWork->cameraEyeSpring.y = prevOffset + menuCamera.eye.y;
    menuWork->cameraEyeSpring.z = prevOffset + menuCamera.eye.z;
    menuWork->cameraTargetPrev.x = prevOffset + menuCamera.target.x;
    menuWork->cameraTargetPrev.y = prevOffset + menuCamera.target.y;
    menuWork->cameraTargetPrev.z = prevOffset + menuCamera.target.z;
    menuWork->cameraTargetSpring.x = springOffset + menuCamera.target.x;
    menuWork->cameraTargetSpring.y = springOffset + menuCamera.target.y;
    menuWork->cameraTargetSpring.z = springOffset + menuCamera.target.z;
}

// .text:0x00094634 size:0xA8 mapped:0x806D36C8
void menuCamera_setSpringPreset(s32 preset) {
    menuWork->cameraEyeSpringK = menuCameraSpringParams[preset][0];
    menuWork->cameraEyeSpringDamp = menuCameraSpringParams[preset][1];
    menuWork->cameraEyeSpringRest = menuCameraSpringParams[preset][2];
    menuWork->cameraTargetSpringK = menuCameraSpringParams[preset][3];
    menuWork->cameraTargetSpringDamp = menuCameraSpringParams[preset][4];
    menuWork->cameraTargetSpringRest = menuCameraSpringParams[preset][5];
    if (preset == 0) {
        menuWork->cameraSpringEnabled = 0;
    } else {
        menuWork->cameraSpringEnabled = 1;
    }
}

// .text:0x0009461C size:0x18 mapped:0x806D36B0
void menuCamera_setFollowSlot(s16 slot) {
    menuWork->cameraFollowSlot = slot;
}

// .text:0x00094604 size:0x18 mapped:0x806D3698
void menuCamera_setEyeFollowsSlot(u8 follow) {
    menuWork->cameraEyeFollowsSlot = follow;
}

// .text:0x00093C64 size:0x9A0 mapped:0x806D2CF8
void menuCamera_snapToPreset(Mtx view) {
    MenuCamera *camera = &menuCamera;
    Mtx44 proj;
    Vec ang;
    Vec offset;
    Vec lookAt;
    s32 idx;

    idx = menuWork->cameraPreset;
    if (menuWork->cameraEyeFollowsSlot == 1) {
        memcpy(&ang, &menuCameraPresets[idx].eye, sizeof(Vec));
        fn_2_68DE8(menuWork->cameraFollowSlot, &offset);
        PSVECAdd(&offset, &ang, &ang);
        memcpy(&camera->eye, &ang, sizeof(Vec));
    } else {
        memcpy(&ang, &menuCameraPresets[idx].eye, sizeof(Vec));
        memcpy(&camera->eye, &ang, sizeof(Vec));
    }

    if (menuWork->cameraUnbounded == 0) {
        if (camera->eye.x <= -10.0f) {
            camera->eye.x = -10.0f;
        }
        if (camera->eye.x >= 11.0f) {
            camera->eye.x = 11.0f;
        }
        if (camera->eye.z <= -50.0f) {
            camera->eye.z = -50.0f;
        }
        if (camera->eye.z >= -22.0f) {
            camera->eye.z = -22.0f;
        }
        memcpy(&menuWork->cameraClampedEye, &camera->eye, sizeof(Vec));
    }
    memcpy(&menuWork->cameraEye, &camera->eye, sizeof(Vec));

    menuWork->cameraEyePrev.x = menuWork->cameraEye.x;
    menuWork->cameraEyePrev.y = menuWork->cameraEye.y;
    menuWork->cameraEyePrev.z = menuWork->cameraEye.z;
    menuWork->cameraEyeSpring.x = 0.00001f + menuWork->cameraEye.x;
    menuWork->cameraEyeSpring.y = 0.00001f + menuWork->cameraEye.y;
    menuWork->cameraEyeSpring.z = 0.00001f + menuWork->cameraEye.z;

    if (menuWork->cameraFollowSlot != -1) {
        fn_2_68DE8(menuWork->cameraFollowSlot, &lookAt);
    } else {
        memcpy(&lookAt, &menuCameraPresets[idx].target, sizeof(Vec));
    }
    memcpy(&menuWork->cameraInBoundsTarget, &lookAt, sizeof(Vec));

    if (menuWork->cameraUnbounded == 0) {
        if (lookAt.x <= -10.0f) {
            lookAt.x = -10.0f;
        } else if (lookAt.x >= 11.0f) {
            lookAt.x = 11.0f;
        } else {
            menuWork->cameraInBoundsTarget.x = lookAt.x;
        }
        if (lookAt.z <= -24.0f) {
            lookAt.z = -24.0f;
        } else if (lookAt.z >= 8.0f) {
            lookAt.z = 8.0f;
        } else {
            menuWork->cameraInBoundsTarget.z = lookAt.z;
        }
    }
    memcpy(&menuWork->cameraTarget, &lookAt, sizeof(Vec));

    menuWork->cameraTargetPrev.x = 0.00001f + menuWork->cameraTarget.x;
    menuWork->cameraTargetPrev.y = 0.00001f + menuWork->cameraTarget.y;
    menuWork->cameraTargetPrev.z = 0.00001f + menuWork->cameraTarget.z;
    menuWork->cameraTargetSpring.x = 0.00002f + menuWork->cameraTarget.x;
    menuWork->cameraTargetSpring.y = 0.00002f + menuWork->cameraTarget.y;
    menuWork->cameraTargetSpring.z = 0.00002f + menuWork->cameraTarget.z;

    menuCamera_springTarget(view, &lookAt);
    memcpy(&menuWork->cameraTarget, &lookAt, sizeof(Vec));
    menuCamera_springEye(view, &lookAt);

    memcpy(&camera->eye, &menuWork->cameraEye, sizeof(Vec));
    memcpy(&camera->target, &menuWork->cameraTarget, sizeof(Vec));

    C_MTXFrustum(proj, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(proj, 0);

    fn_800B806C(0, -240.0f, 240.0f, -320.0f, 320.0f, -512.0f, -1.0f, 1280.0f);

    camera->_58 = 0;
    camera->forwardSpeed = 0.0f;
    camera->pitch = menuCameraPresets[idx].pitch;
    camera->yaw = menuCameraPresets[idx].yaw;
    camera->fov = menuCameraPresets[idx].fov;
}

// .text:0x00093BF8 size:0x6C mapped:0x806D2C8C
void menuCamera_update(Mtx view) {
    switch (menuWork->cameraMode) {
    case MENU_CAM_MODE_PRESET:
        menuCamera_updatePreset(view);
        break;
    case MENU_CAM_MODE_DEBUG_FREE_LOOK:
        menuCamera_updateDebugFreeLook(view);
        break;
    }
    applyYScale14Over15(view, view);
}

// .text:0x000932DC size:0x91C mapped:0x806D2370
void menuCamera_updatePreset(Mtx view) {
    MenuCamera *camera = (MenuCamera *)view;
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec fwd = {0.0f, 0.0f, 1.0f};
    Vec ang;
    Vec offset;
    Vec lookAt;
    Mtx rotX;
    Mtx rotY;
    Mtx rot;
    f32 cosY;
    f32 sinY;
    s32 idx;

    idx = menuWork->cameraPreset;
    camera->pitch = menuCameraPresets[idx].pitch;
    camera->yaw = menuCameraPresets[idx].yaw;
    camera->strafeSpeed = 0.0f;
    camera->forwardSpeed = 0.0f;

    ang.x = camera->pitch;
    ang.y = camera->yaw;
    ang.z = 0.0f;
    PSVECScale(&ang, 0.0000958738f, &ang);

    PSMTXRotRad(rotX, 'X', ang.x);
    PSMTXRotRad(rotY, 'Y', ang.y);
    sinY = rotY[0][2];
    cosY = rotY[0][0];
    PSMTXConcat(rotY, rotX, rot);
    PSMTXMultVec(rot, &fwd, &camera->target);

    camera->eye.x += camera->forwardSpeed * sinY - camera->strafeSpeed * cosY;
    camera->eye.z += camera->forwardSpeed * cosY + camera->strafeSpeed * sinY;
    camera->target.x += camera->eye.x;
    camera->target.y += camera->eye.y;
    camera->target.z += camera->eye.z;

    if (menuWork->cameraEyeFollowsSlot == 1) {
        memcpy(&ang, &menuCameraPresets[idx].eye, sizeof(Vec));
        fn_2_68DE8(menuWork->cameraFollowSlot, &offset);
        PSVECAdd(&offset, &ang, &ang);
        memcpy(&camera->eye, &ang, sizeof(Vec));
    } else {
        memcpy(&ang, &menuCameraPresets[idx].eye, sizeof(Vec));
        memcpy(&camera->eye, &ang, sizeof(Vec));
    }

    if (menuWork->cameraUnbounded == 0) {
        if (camera->eye.x <= -10.0f) {
            camera->eye.x = -10.0f;
        }
        if (camera->eye.x >= 11.0f) {
            camera->eye.x = 11.0f;
        }
        if (camera->eye.z <= -50.0f) {
            camera->eye.z = -50.0f;
        }
        if (camera->eye.z >= -22.0f) {
            camera->eye.z = -22.0f;
        }
    }
    memcpy(&menuWork->cameraEye, &camera->eye, sizeof(Vec));

    if (menuWork->cameraFollowSlot != -1) {
        fn_2_68DE8(menuWork->cameraFollowSlot, &lookAt);
    } else {
        memcpy(&lookAt, &menuCameraPresets[idx].target, sizeof(Vec));
    }

    if (menuWork->cameraUnbounded == 0) {
        if (lookAt.x <= -10.0f) {
            lookAt.x = -10.0f;
        } else if (lookAt.x >= 11.0f) {
            lookAt.x = 11.0f;
        } else {
            menuWork->cameraInBoundsTarget.x = lookAt.x;
        }
        if (lookAt.z <= -24.0f) {
            lookAt.z = -24.0f;
        } else if (lookAt.z >= 8.0f) {
            lookAt.z = 8.0f;
        } else {
            menuWork->cameraInBoundsTarget.z = lookAt.z;
        }
    }
    memcpy(&menuWork->cameraTarget, &lookAt, sizeof(Vec));

    menuCamera_springTarget(view, &lookAt);
    memcpy(&menuWork->cameraTarget, &lookAt, sizeof(Vec));
    menuCamera_springEye(view, &lookAt);

    memcpy(&camera->eye, &menuWork->cameraEye, sizeof(Vec));
    memcpy(&camera->target, &menuWork->cameraTarget, sizeof(Vec));
    camera->fov = menuCameraPresets[idx].fov;

    makeLookAtMatrix(view, &camera->eye, &up, &camera->target);
}

// .text:0x00092F2C size:0x3B0 mapped:0x806D1FC0
void menuCamera_updateDebugFreeLook(Mtx view) {
    MenuCamera *camera = (MenuCamera *)view;
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec ang;
    Vec fwd = {0.0f, 0.0f, 1.0f};
    Mtx rotX;
    Mtx rotY;
    Mtx rot;
    f32 cosY;
    f32 sinY;

    if (!(g_PadInput[menuWork->activePort].hold & INPUT_TRIGGER_Z)) {
        camera->pitch -= g_PadInput[menuWork->activePort].substickY;
        camera->yaw += g_PadInput[menuWork->activePort].substickX;
        camera->strafeSpeed = g_PadInput[menuWork->activePort].stickX / -256.0f;
        camera->forwardSpeed = g_PadInput[menuWork->activePort].stickY / 256.0f;
        camera->eye.y += g_PadInput[menuWork->activePort].triggerR / 1024.0f;
        camera->eye.y -= g_PadInput[menuWork->activePort].triggerL / 1024.0f;
    }

    if (g_PadInput[menuWork->activePort].rep & INPUT_BUTTON_Y) {
        camera->fov -= 0.01f;
    } else if (g_PadInput[menuWork->activePort].rep & INPUT_BUTTON_X) {
        camera->fov += 0.01f;
    }

    ang.x = camera->pitch;
    ang.y = camera->yaw;
    ang.z = 0.0f;
    PSVECScale(&ang, 0.0000958738f, &ang);

    PSMTXRotRad(rotX, 'X', ang.x);
    PSMTXRotRad(rotY, 'Y', ang.y);
    sinY = rotY[0][2];
    cosY = rotY[0][0];
    PSMTXConcat(rotY, rotX, rot);
    PSMTXMultVec(rot, &fwd, &camera->target);

    camera->eye.x += camera->forwardSpeed * sinY - camera->strafeSpeed * cosY;
    camera->eye.z += camera->forwardSpeed * cosY + camera->strafeSpeed * sinY;
    camera->target.x += camera->eye.x;
    camera->target.y += camera->eye.y;
    camera->target.z += camera->eye.z;

    makeLookAtMatrix(view, &camera->eye, &up, &camera->target);
}


// .text:0x00092CB0 size:0x27C mapped:0x806D1D44
void menuCamera_springEye(void *view, Vec *position) {
    Vec result;
    Vec target;
    Vec pos;
    Vec prev;
    Vec eye;

    if (menuWork->cameraSpringEnabled != 0) {
        eye.x = menuWork->cameraEye.x;
        eye.y = menuWork->cameraEye.y;
        eye.z = menuWork->cameraEye.z;
        target.x = menuWork->cameraEyeSpring.x;
        target.y = menuWork->cameraEyeSpring.y;
        target.z = menuWork->cameraEyeSpring.z;
        pos.x = eye.x;
        pos.y = eye.y;
        pos.z = eye.z;
        prev.x = menuWork->cameraEyePrev.x;
        prev.y = menuWork->cameraEyePrev.y;
        prev.z = menuWork->cameraEyePrev.z;
        result = springStep(target, pos, prev, 0.01f, menuWork->cameraEyeSpringK, menuWork->cameraEyeSpringDamp, menuWork->cameraEyeSpringRest);
        menuWork->cameraEye.x = result.x;
        menuWork->cameraEye.y = result.y;
        menuWork->cameraEye.z = result.z;
        menuWork->cameraEyeSpring.x = result.x;
        menuWork->cameraEyeSpring.y = result.y;
        menuWork->cameraEyeSpring.z = result.z;
        menuWork->cameraEyePrev.x = eye.x;
        menuWork->cameraEyePrev.y = eye.y;
        menuWork->cameraEyePrev.z = eye.z;
    }
}

// .text:0x00092A34 size:0x27C mapped:0x806D1AC8
void menuCamera_springTarget2D(void *view, Vec *position) {
    Vec result;
    Vec target;
    Vec pos;
    Vec prev;

    if (menuWork->cameraSpringEnabled != 0) {
        position->x = wrapAngleRad(position->x);
        position->y = wrapAngleRad(position->y);
        target.x = menuWork->cameraTargetSpring.x;
        target.y = menuWork->cameraTargetSpring.y;
        target.z = menuWork->cameraTargetSpring.z;
        pos.x = position->x;
        pos.y = position->y;
        pos.z = 0.0f;
        prev.x = menuWork->cameraTargetPrev.x;
        prev.y = menuWork->cameraTargetPrev.y;
        prev.z = menuWork->cameraTargetPrev.z;
        result = springStep(target, pos, prev, 0.01f, menuWork->cameraTargetSpringK, menuWork->cameraTargetSpringDamp, menuWork->cameraTargetSpringRest);
        menuWork->cameraTargetPrev.x = position->x;
        menuWork->cameraTargetPrev.y = position->y;
        menuWork->cameraTargetPrev.z = 0.0f;
        menuWork->cameraTargetSpring.x = result.x;
        menuWork->cameraTargetSpring.y = result.y;
        menuWork->cameraTargetSpring.z = result.z;
        position->x = result.x;
        position->y = result.y;
    }
}

// .text:0x000927C8 size:0x26C mapped:0x806D185C
void menuCamera_springTarget(void *view, Vec *position) {
    Vec result;
    Vec target;
    Vec pos;
    Vec prev;
    Vec in;

    if (menuWork->cameraSpringEnabled != 0) {
        memcpy(&in, position, sizeof(Vec));
        target.x = menuWork->cameraTargetSpring.x;
        target.y = menuWork->cameraTargetSpring.y;
        target.z = menuWork->cameraTargetSpring.z;
        memcpy(&pos, position, sizeof(Vec));
        prev.x = menuWork->cameraTargetPrev.x;
        prev.y = menuWork->cameraTargetPrev.y;
        prev.z = menuWork->cameraTargetPrev.z;
        result = springStep(target, pos, prev, 0.01f, menuWork->cameraTargetSpringK, menuWork->cameraTargetSpringDamp, menuWork->cameraTargetSpringRest);
        menuWork->cameraTargetPrev.x = position->x;
        menuWork->cameraTargetPrev.y = position->y;
        menuWork->cameraTargetPrev.z = position->z;
        menuWork->cameraTargetSpring.x = result.x;
        menuWork->cameraTargetSpring.y = result.y;
        menuWork->cameraTargetSpring.z = result.z;
        position->x = result.x;
        position->y = result.y;
        position->z = result.z;
    }
}
