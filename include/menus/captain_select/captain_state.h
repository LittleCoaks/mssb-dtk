#ifndef __MENUS_CAPTAIN_STATE_H_
#define __MENUS_CAPTAIN_STATE_H_

#include "main/model/actor_util.h"
#include "Dolphin/mtx.h"

#define CAP_PORT_COUNT 4

typedef struct {
    /* 0x00 */ Mtx viewMtx;
    /* 0x30 */ u16 unk30;
    /* 0x32 */ u16 unk32;
    /* 0x34 */ float unk34;
    /* 0x38 */ float unk38;
    /* 0x3C */ float unk3C;
    /* 0x40 */ float unk40;
    /* 0x44 */ float unk44;
    /* 0x48 */ float unk48;
    /* 0x4C */ float unk4C;
    /* 0x50 */ float unk50;
    /* 0x54 */ int unk54;
} lbl_2_bss_1010C_t; // size: 0x58

/* One of the two draw buffers of a CapEntry. */
typedef struct {
    /* 0x00 */ void *buffer;
    /* 0x04 */ MorphEffect effect;
    /* 0x60 */ s8 index;
    /* 0x61 */ s8 _61;
    /* 0x62 */ u8 _62[2];
} CapBuffer; // size: 0x64

#endif // !__MENUS_CAPTAIN_STATE_H_
