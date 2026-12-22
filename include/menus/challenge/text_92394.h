#ifndef __MENUS_CHALLENGE_TEXT_92394_H_
#define __MENUS_CHALLENGE_TEXT_92394_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

typedef struct Text92394Entry Text92394Entry;

typedef void (*Text92394Fn)(Text92394Entry *entry);

// Entry in the array at challengeState + 0x21E0, stride 0xBC.
struct Text92394Entry {
    /* 0x00 */ u8 _pad0[0x78];
    /* 0x78 */ s32 slot;
    /* 0x7C */ u8 _pad1[0x90 - 0x7C];
    /* 0x90 */ s16 state;
    /* 0x92 */ u8 _pad2[0xA6 - 0x92];
    /* 0xA6 */ s16 unkA6;
    /* 0xA8 */ u8 _pad3[0xAB - 0xA8];
    /* 0xAB */ u8 unkAB;
    /* 0xAC */ u8 _pad4[0xB8 - 0xAC];
    /* 0xB8 */ Text92394Fn unkB8;
}; // size 0xBC

void mapObject_loopAnim(Text92394Entry *entry);
void mapObject_show_idle2(Text92394Entry *entry);
void mapObject_show_idle(Text92394Entry *entry);
void mapObject_show_start(Text92394Entry *entry);
void mapObject_show(Text92394Entry *entry);
void mapObject_hide_idle(Text92394Entry *entry);
void mapObject_hide_start(Text92394Entry *entry);
void mapObject_hide(Text92394Entry *entry);
void mapObject_runState(Text92394Entry *entry);
void mapObjects_updateTask(void);
void mapObject_setState(s32 slot, u8 value);
void springToDistance(Vec *out, Vec *a, Vec *b, Vec *c, f32 t, f32 kA, f32 kB, f32 kC);

#endif // !__MENUS_CHALLENGE_TEXT_92394_H_
