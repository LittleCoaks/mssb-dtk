#ifndef __MENUS_SYSTEM_MENU_WORK_BUFFER_H_
#define __MENUS_SYSTEM_MENU_WORK_BUFFER_H_

#include "mssbTypes.h"

typedef void (*MenuEntryUpdate)(void *scene, void *entry);

typedef struct MenuEntry {
    /* 0x00 */ MenuEntryUpdate update;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s16 slot;
    /* 0x0A */ s16 row;
    /* 0x0C */ s16 group;
    /* 0x0E */ s16 handle;
    /* 0x10 */ s16 index;
    /* 0x12 */ s16 _12;
    /* 0x14 */ s16 _14;
    /* 0x16 */ u8 _16[2];
} MenuEntry;

enum {
    SMALL_MENU_GROUPS = 10,
    LARGE_MENU_GROUPS = 70,
    MENU_GROUP_CAPACITY = 0x360,
    MENU_FLAG_ROWS = 13
};

typedef struct SmallMenuTable {
    /* 0x00000 */ MenuEntry entries[SMALL_MENU_GROUPS][MENU_GROUP_CAPACITY];
    /* 0x32A00 */ u8 _32A00[4];
    /* 0x32A04 */ u8 flags[MENU_FLAG_ROWS][SMALL_MENU_GROUPS];
    /* 0x32A86 */ E(u8, BOOL) closeRequested;
} SmallMenuTable;

typedef struct LargeMenuTable {
    /* 0x000000 */ MenuEntry entries[LARGE_MENU_GROUPS][MENU_GROUP_CAPACITY];
    /* 0x162600 */ u8 _162600[4];
    /* 0x162604 */ u8 flags[MENU_FLAG_ROWS][LARGE_MENU_GROUPS];
    /* 0x162992 */ E(u8, BOOL) closeRequested;
} LargeMenuTable;

typedef struct MenuWorkBuffer {
    /* 0x000000 */ LargeMenuTable large;
    /* 0x162994 */ u8 _162994[4];
    /* 0x162998 */ SmallMenuTable small;
    /* 0x195420 */ u8 _195420[4];
    /* 0x195424 */ u32 memoryLow;
    /* 0x195428 */ u32 memoryHigh;
    /* 0x19542C */ u8 _19542C[0x1972BC - 0x19542C];
    /* 0x1972BC */ u8 _1972BC[0x1976B0 - 0x1972BC];
    /* 0x1976B0 */ s32 movieFrame;
    /* 0x1976B4 */ u32 movieTicks;
    /* 0x1976B8 */ u32 movieCueIndex;
    /* 0x1976BC */ BOOL movieCueActive;
    /* 0x1976C0 */ s32 challengeFrames;
    /* 0x1976C4 */ u8 _1976C4[0x1978FB - 0x1976C4];
    /* 0x1978FB */ u8 _1978FB;
} MenuWorkBuffer;

typedef struct TeamStarTexture {
    u8 _0[4];
    void *texture;
    u32 *file;
    u8 _0C[0x510 - 0xC]; // Common group remainder. Only the first 0xC bytes have known users.
} TeamStarTexture;

extern TeamStarTexture lbl_2_bss_1034C;
extern MenuWorkBuffer menuWorkBuffer;

#endif // !__MENUS_SYSTEM_MENU_WORK_BUFFER_H_
