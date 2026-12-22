#ifndef __MENUS_SYSTEM_MENU_UTILS_H_
#define __MENUS_SYSTEM_MENU_UTILS_H_

#include "mssbTypes.h"

typedef struct SortRecord {
    /* 0x0 */ u32 value; // moved with the key, never read by the sort
    /* 0x4 */ s32 key;
} SortRecord;

void fn_2_1254(void);
u32 readValueBySize(u8 *p, int off, int type);
void addSaturateS16(s16 *p, int v);
void addSaturateU8(u8 *p, int v);
void addSaturateU16(u16 *p, int v);
void addSaturateS32(u32 *p, u16 v);
void insertionSortByKey(SortRecord *arr, int n, BOOL descending);
int glyphStringEquals(u16 *a, u16 *b);
int glyphStringWidth(u16 *s);
int randomRange(int a, int b);
u32 menuRandomNext(void);

// Menu sound effect ids. menuFxVolumes is indexed by id - MENU_SFX_CURSOR.
enum {
    MENU_SFX_CURSOR = 0x1B7,
    MENU_SFX_CONFIRM = 0x1B8,
    MENU_SFX_CANCEL = 0x1B9,
    MENU_SFX_LOCKED = 0x1BA, // a choice that is still locked
    MENU_SFX_OPEN = 0x1BF, // the Z menu or a detail view opens (also in character select)
};

#endif // !__MENUS_SYSTEM_MENU_UTILS_H_
