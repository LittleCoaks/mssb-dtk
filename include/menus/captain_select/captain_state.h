#ifndef __MENUS_CAPTAIN_STATE_H_
#define __MENUS_CAPTAIN_STATE_H_

#include "main/model/actor_util.h"
#include "Dolphin/mtx.h"

#define CAP_PORT_COUNT 4

typedef struct {
    /* 0x00 */ Mtx viewMtx;
    /* 0x30 */ u16 pitch;
    /* 0x32 */ u16 yaw;
    /* 0x34 */ float sideSpeed;    // along the camera's right axis, per frame
    /* 0x38 */ float forwardSpeed; // along its yaw direction, per frame
    /* 0x3C */ float targetX;
    /* 0x40 */ float targetY;
    /* 0x44 */ float targetZ;
    /* 0x48 */ float eyeX;
    /* 0x4C */ float eyeY;
    /* 0x50 */ float eyeZ;
    /* 0x54 */ int _54; // only set to 0
} CaptainSelectCamera; // size: 0x58

/* One of the two draw buffers of a CapEntry. */
typedef struct {
    /* 0x00 */ void *buffer;
    /* 0x04 */ ActRelatedEffect effect;
    /* 0x60 */ s8 index;
    /* 0x61 */ s8 objIndex; // -1 while unused
    /* 0x62 */ u8 _62[2];
} CapBuffer; // size: 0x64

#endif // !__MENUS_CAPTAIN_STATE_H_
