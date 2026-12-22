#ifndef __MENUS_SYSTEM_MENU_ACTOR_H_
#define __MENUS_SYSTEM_MENU_ACTOR_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

typedef struct {
    /* 0x00 */ void (*beforeDraw)(s32 index);
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec rotation;
    /* 0x1C */ u8 _1C[0x26 - 0x1C];
    /* 0x26 */ u8 unk26; // the challenge map copies it from its object (0xAA)
    /* 0x27 */ u8 _pad27;
} MenuActorEntry; // size 0x28

#endif // !__MENUS_SYSTEM_MENU_ACTOR_H_
