#ifndef __MENUS_SYSTEM_MENU_UTILS_H_
#define __MENUS_SYSTEM_MENU_UTILS_H_

#include "mssbTypes.h"

typedef struct Unk8Rec {
    /* 0x0 */ u32 unk0;
    /* 0x4 */ s32 unk4;
} Unk8Rec;

void fn_2_1254(void);
u32 readValueBySize(u8 *p, int off, int type);
void addSaturateS16(s16 *p, int v);
void addSaturateU8(u8 *p, int v);
void addSaturateU16(u16 *p, int v);
void addSaturateS32(u32 *p, u16 v);
void insertionSortByKey(Unk8Rec *arr, int n, int desc);
int glyphStringEquals(u16 *a, u16 *b);
int glyphStringWidth(u16 *s);
int randomRange(int a, int b);
u32 menuRandomNext(void);

#endif // !__MENUS_SYSTEM_MENU_UTILS_H_
