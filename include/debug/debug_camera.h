#ifndef __DEBUG_DEBUG_CAMERA_H_
#define __DEBUG_DEBUG_CAMERA_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

typedef struct DbgCamInput {
    s8 lookX;
    s8 lookY;
    s8 turnX;
    s8 turnY;
    u8 moveFwd;
    u8 moveBack;
} DbgCamInput;

struct DbgCam;
typedef void (*DbgCamCallback)(struct DbgCam *cam, u16 hold, u16 trg, u16 rep, DbgCamInput *input);

typedef struct DbgCam {
    Mtx view;
    Mtx44 proj;
    Vec pos;
    Vec dir;
    Vec up;
    u8 pad94[0x10];
    f32 yaw;
    f32 pitch;
    f32 moveSpeed; // units per second at full stick
    f32 turnSpeed; // degrees per second
    f32 zoomRate;
    f32 zoom;
    f32 invZoom;
    f32 nearPlane;
    f32 farPlane;
    f32 frustum[4];
    DbgCamCallback callback;
} DbgCam;

/* The first-person camera of the skin test; the wave and chain tests hold one too. */
typedef struct DbgCamera {
    /*0x00*/ Mtx view;
    /*0x30*/ u16 pitch;
    /*0x32*/ u16 yaw;
    /*0x34*/ f32 strafe;
    /*0x38*/ f32 forward;
    /*0x3C*/ Vec target;
    /*0x48*/ Vec eye;
    /*0x54*/ u8 pad54[4];
} DbgCamera;

void dbgCam_control(DbgCam *cam, u16 hold, u16 trg, u16 rep, DbgCamInput *input);
void dbgCam_load(DbgCam *cam, u32 mtxId);
void dbgCam_updateMatrices(DbgCam *cam);
void dbgCam_init(DbgCam *cam);

#endif // !__DEBUG_DEBUG_CAMERA_H_
