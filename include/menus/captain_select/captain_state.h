#ifndef __MENUS_CAPTAIN_STATE_H_
#define __MENUS_CAPTAIN_STATE_H_

#include "main/model/character_model.h"
#include "Dolphin/mtx.h"

#define CAP_PORT_COUNT 4

typedef struct {
    /* 0x00 */ Mtx viewMtx;
    /* 0x30 */ u16 pitch;
    /* 0x32 */ u16 yaw;
    /* 0x34 */ float sideSpeed;    // along the camera's right axis, per frame
    /* 0x38 */ float forwardSpeed; // along its yaw direction, per frame
    /* 0x3C */ Vec target;
    /* 0x48 */ Vec eye;
    /* 0x54 */ int _54; // only set to 0
} CaptainSelectCamera; // size: 0x58

/* The relocated file table of a loaded captain model. */
#define MODEL_FILES(model) ((u32 *)(model)->modelData)

#endif // !__MENUS_CAPTAIN_STATE_H_
