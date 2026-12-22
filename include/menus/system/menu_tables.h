#ifndef __MENUS_SYSTEM_MENU_TABLES_H_
#define __MENUS_SYSTEM_MENU_TABLES_H_

#include "mssbTypes.h"

typedef struct MenuTableTask {
    /* 0x00 */ u8 _00[0x0C];
    /* 0x0C */ struct DrawingSceneStruct *parent;
    /* 0x10 */ s16 childState;
    /* 0x12 */ u8 _12[2];
    /* 0x14 */ u16 firstHandle;
    /* 0x16 */ s16 _16;
    /* 0x18 */ s16 _18;
    /* 0x1A */ u8 _1A[2];
    /* 0x1C */ u16 state;
    /* 0x1E */ u16 _1E;
    /* 0x20 */ u8 _20[8];
    /* 0x28 */ s8 phase;
} MenuTableTask;

void challengeSaveSelectScreen(void);
void fn_2_535B0(void);
void fn_2_5389C(void);
s16 fn_2_53AA4(void *arg);
s16 fn_2_53BC8(void *arg);
void fn_2_53CEC(void *arg);
void fn_2_53DF8(void *arg);
void fn_2_53F04(void *arg);
void fn_2_53F88(void *arg);
void fn_2_5400C(void);
void fn_2_54120(void);
void smallMenuTable_addEntries(void *src, s32 count);
void largeMenuTable_addEntries(void *src, s32 count);
void menuTables_reset(void);
void fn_2_54844(void);
void fn_2_54848(void);
void fn_2_54874(void);
void fn_2_54890(void);

#endif // !__MENUS_SYSTEM_MENU_TABLES_H_
