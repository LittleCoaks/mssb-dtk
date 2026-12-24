#ifndef __MENUS_SYSTEM_MENU_ACTOR_H_
#define __MENUS_SYSTEM_MENU_ACTOR_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

typedef struct {
    /* 0x00 */ void (*beforeDraw)(s32 index);
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec rotation;
    /* 0x1C */ u8 _1C[0x26 - 0x1C];
    /* 0x26 */ E(u8, BOOL) visible; // updateModelAnimations reads it as PMEffect.visible; the challenge map copies MapObject.isVisible here
    /* 0x27 */ u8 _pad27;
} MenuActorEntry; // size 0x28

#endif // !__MENUS_SYSTEM_MENU_ACTOR_H_
