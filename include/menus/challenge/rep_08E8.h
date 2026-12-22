#ifndef __MENUS_CHALLENGE_REP_08E8_H_
#define __MENUS_CHALLENGE_REP_08E8_H_

#include "mssbTypes.h"

void fn_2_46C88(void *self);
BOOL fn_2_46D00(void);
void challenge_addStatCounter(s32 delta);
void menuList_moveCursor(s16 *cursor, s16 *page, s16 count, s16 pageSize, u32 flags);
void fn_2_472C4(s16 *cursor, s16 *page, s16 count, s16 pageSize, s16 flags);
void fn_2_474F8(void);
void freeMenuAnimBank(void);
void fn_2_47540(void);
void freeMenuModelData(void);
void fn_2_477C0(void);
void fn_2_478F4(void);
void fn_2_47AFC(void);
void fn_2_47B24(u16 *list);
void fn_2_47CFC(void);
void fn_2_47FF8(void);
void fn_2_481B8(void);
void fn_2_481F4(void);
void fn_2_487A0(void);
void addMenuDrawCallback(void);
void fn_2_48A1C(void);
void fn_2_48BE0(void);
void fn_2_48D08(void);
void fn_2_48D54(void);
void fn_2_48DB4(void);
void fn_2_4906C(void);
u16 *formatNumberGlyphs(void *output, s32 value, s32 flags, s32 width, s32 unused);
void fn_2_49DB8(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, s32 p10);
void fn_2_49E5C(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9);
s32 glyphStringPixelWidth(u16 *str, u16 idx);
u16 *fn_2_49F7C(u16 *str, s32 capacity, u16 ch, s32 pos);
s32 glyphStrlen(u16 *str);
u16 *glyphStrcpy(u16 *dst, u16 *src);
s32 glyphStrcmp(u16 *a, u16 *b);
s16 wrapAngleS16(s16 angle);
f32 wrapAngleRad(f32 angle);
f32 atan2Safe(f32 x, f32 y);
s16 atan2ToSAng(f32 x, f32 y);
s32 radToSAng(f32 angle);
s16 sAngDistance(s16 a, s16 b);
void fn_2_4A340(void);
void fn_2_4A6E8(void);
void fn_2_4AB1C(void);
void fn_2_4ACF8(void);
void fn_2_4AEE4(void);

#endif // !__MENUS_CHALLENGE_REP_08E8_H_
