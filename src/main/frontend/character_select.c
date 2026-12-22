#include "main/frontend/File_0x8004ca6c.h"
#include "main/challenge/unlocks.h"
#include "main/frontend/File_0x8004cc18.h"
#include "musyx/musyx.h"
#include "game/UnknownHomes_Game.h"
#include "main/frontend/File_0x8004d57c.h"
#include "main/frontend/File_0x8004e5b4.h"
#include "main/frontend/File_0x8004d93c.h"
#include "main/frontend/File_0x8004e504.h"
#include "game/challenge/star_mission_data.h"
#include "static/UnknownHomes_Static.h"
#include "main/frontend/File_0x8004e62c.h"
#include "main/frontend/File_0x8004ee84.h"
#include "main/frontend/File_0x80050138.h"
#include "main/frontend/File_0x800506e8.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/rand.h"
#include "main/frontend/File_0x80050760.h"
#include "main/frontend/File_0x80050fe8.h"
#include "main/system/sub.h"
#include "main/ui/File_0x80034e20.h"
#include "main/ui/File_0x80034cec.h"
#include "main/ui/File_0x800363d8.h"
#include "main/text/text.h"
#include "game/challenge/challenge_state.h"
#include "main/system/system_state.h"

// 0x8004C9FC-0x80052188: the character-select (CSS) translation unit, one unit by
// its .data/.sdata order (docs/splits.md, 2026-11-21): the former
// File_0x8004ca6c ... File_0x80050fe8 sources in address order, plus unowned
// functions that have no C yet.

#define CHAR_SELECT_BYTE(off) (((u8 *)&charSelectStruct)[off])
#define CSS_S8(off) (((s8 *)&charSelectStruct)[off])

Unk803C5F74 lbl_803C5F74;
CharSelectState charSelectStruct;
extern u8 lbl_800EFBA4[0x10];
extern u8 lbl_800E854C[12];
s32 getUIPartColor(void *scene, s32 a, s32 b, s32 c);

UIRecordDescriptor lbl_800FCA60[160] = {
    { 0, 6, { 0 }, 0xFFFFFFFF, 2, 7, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 15, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 19, { 0 }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 35 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 32 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 29 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 26 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 23 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 20 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 17 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 14 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 11 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 8 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 5 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 2 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 34 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 31 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 28 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 25 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 22 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 19 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 16 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 13 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 10 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 7 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 4 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 1 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 33 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 30 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 27 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 24 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 21 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 18 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 15 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 12 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 9 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 6 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 3 },
    { 0, 17, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 23, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 23, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 23, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 23, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 22, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 22, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 22, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 22, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 35 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 32 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 29 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 26 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 23 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 20 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 17 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 14 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 11 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 8 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 5 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 2 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 34 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 31 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 28 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 25 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 22 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 19 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 16 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 13 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 10 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 7 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 4 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 1 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 33 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 30 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 27 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 24 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 21 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 18 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 15 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 12 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 9 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 6 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 3 },
    { 0, 18, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 35 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 32 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 29 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 26 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 23 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 20 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 17 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 14 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 11 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 8 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 5 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 2 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 34 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 31 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 28 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 25 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 22 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 19 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 16 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 13 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 10 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 7 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 4 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 1 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 33 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 30 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 27 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 24 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 21 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 18 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 15 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 12 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 9 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 6 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 3 },
    { 0, 24, { 0 }, 0xFFFFFFFF, 3, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 21, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};
u8 lbl_800FDE60[CHAR_SELECT_GRID_SLOTS] = {
    35, 32, 29, 26, 23, 20, 17, 14, 11, 8, 5, 2,
    34, 31, 28, 25, 22, 19, 16, 13, 10, 7, 4, 1,
    33, 30, 27, 24, 21, 18, 15, 12, 9, 6, 3, 0,
};
u8 characterIconsOnCSS[CHAR_SELECT_GRID_SLOTS] = {
    0x00, 0x01, 0xFF, 0x04, 0x0B, 0xFF, 0xFF, 0x06, 0x03, 0xFF, 0x02, 0x09,
    0x05, 0x11, 0x0D, 0x27, 0x0E, 0x1C, 0x07, 0x08, 0x0F, 0x25, 0x0A, 0x13,
    0x10, 0x28, 0x0C, 0x14, 0x21, 0x30, 0x12, 0x29, 0x18, 0x15, 0x26, 0x1B,
};
s16 lbl_800FDEA8[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
u8 lbl_800FDEB8[12][12] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 },
    { 1, 0, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 },
    { 2, 1, 3, 0, 4, 5, 6, 7, 8, 9, 10, 11 },
    { 3, 2, 4, 1, 5, 0, 6, 7, 8, 9, 10, 11 },
    { 4, 3, 5, 2, 6, 1, 7, 0, 8, 9, 10, 11 },
    { 5, 4, 6, 3, 7, 2, 8, 1, 9, 0, 10, 11 },
    { 6, 5, 7, 4, 8, 3, 9, 2, 10, 1, 11, 0 },
    { 7, 6, 8, 5, 9, 4, 10, 3, 11, 2, 1, 0 },
    { 8, 7, 9, 6, 10, 5, 11, 4, 3, 2, 1, 0 },
    { 9, 8, 10, 7, 11, 6, 5, 4, 3, 2, 1, 0 },
    { 10, 9, 11, 8, 7, 6, 5, 4, 3, 2, 1, 0 },
    { 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0 },
};
UIRecordDescriptor lbl_800FDF48[52] = {
    { 0, 6, { 0 }, 0xFFFFFFFF, 2, 6, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 15, { 0 }, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 9, { 0 }, 0xFFFFFFFF, 1, 6, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 14, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 14, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 14, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 14, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 13, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 13, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 13, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 13, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 1, 6, 2, 9, { 0 }, 1, 0 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};
u8 lbl_800FE5C8[12] = {
    11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0,
};
u8 mapCaptainCursorPositionToCharID[12] = {
    0x00, 0x01, 0x04, 0x06, 0x02, 0x09, 0x05, 0x11, 0x0B, 0x03, 0x0A, 0x13,
};
u8 lbl_800FE5E0[6][6] = {
    { 0, 1, 2, 3, 4, 5 },
    { 1, 0, 2, 3, 4, 5 },
    { 2, 1, 3, 0, 4, 5 },
    { 3, 2, 4, 1, 5, 0 },
    { 4, 3, 5, 2, 1, 0 },
    { 5, 4, 3, 2, 1, 0 },
};
UIRecordDescriptor lbl_800FE604[25] = {
    { 0, 6, { 0 }, 0xFFFFFFFF, 2, 6, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 16, { 0 }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 9, { 0 }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 7, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 14, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 13, { 0 }, 0xFFFFFFFF, 0, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 8, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 0, 6, 2, 9, { 0 }, 1, 0 },
    { 0, 12, { 0 }, 0xFFFFFFFF, 1, 7, 2, 9, { 0 }, 1, 0 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};
u8 lbl_800FE924[12] = {
    4, 3, 2, 1, 0, 0,
    5, 4, 3, 2, 1, 0,
};
u8 challengeCaptainCharIDArray[12] = {
    0x00, 0x04, 0x0A, 0x06, 0x02, 0x36,
    0x00, 0x04, 0x0A, 0x06, 0x02, 0x09,
};
u8 variantCharIDs[9][5] = {
    { CHAR_ID_KOOPA_GREEN, CHAR_ID_KOOPA_RED, (u8)CHAR_ID_NONE, (u8)CHAR_ID_NONE, (u8)CHAR_ID_NONE },
    { CHAR_ID_SHYGUY_RED, CHAR_ID_SHYGUY_BLUE, CHAR_ID_SHYGUY_YELLOW, CHAR_ID_SHYGUY_GREEN, CHAR_ID_SHYGUY_BLACK },
    { CHAR_ID_PARATROOPA_RED, CHAR_ID_PARATROOPA_GREEN, (u8)CHAR_ID_NONE, (u8)CHAR_ID_NONE, (u8)CHAR_ID_NONE },
    { CHAR_ID_TOAD_RED, CHAR_ID_TOAD_BLUE, CHAR_ID_TOAD_YELLOW, CHAR_ID_TOAD_GREEN, CHAR_ID_TOAD_PURPLE },
    { CHAR_ID_PIANTA_BLUE, CHAR_ID_PIANTA_RED, CHAR_ID_PIANTA_YELLOW, (u8)CHAR_ID_NONE, (u8)CHAR_ID_NONE },
    { CHAR_ID_NOKI_BLUE, CHAR_ID_NOKI_RED, CHAR_ID_NOKI_GREEN, (u8)CHAR_ID_NONE, (u8)CHAR_ID_NONE },
    { CHAR_ID_BRO_HAMMER, CHAR_ID_BRO_FIRE, CHAR_ID_BRO_BOOMERANG, (u8)CHAR_ID_NONE, (u8)CHAR_ID_NONE },
    { CHAR_ID_MAGIKOOPA_BLUE, CHAR_ID_MAGIKOOPA_RED, CHAR_ID_MAGIKOOPA_GREEN, CHAR_ID_MAGIKOOPA_YELLOW, (u8)CHAR_ID_NONE },
    { CHAR_ID_DRYBONES_GRAY, CHAR_ID_DRYBONES_GREEN, CHAR_ID_DRYBONES_RED, CHAR_ID_DRYBONES_BLUE, (u8)CHAR_ID_NONE },
};
UIRecordDescriptor lbl_800FE96C[10] = {
    { 0, US_JP(209, 207), { 0 }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, US_JP(223, 220), { 0 }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 195, { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 0 },
    { 0, US_JP(226, 223), { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 0 },
    { 0, US_JP(202, 201), { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 0 },
    { 0, US_JP(204, 203), { 0 }, 0xFFFFFFFF, 1, 2, 1, 1, { 0 }, 1, 0 },
    { 0, US_JP(211, 209), { 0 }, 0xFFFFFFFF, 0, 2, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 188, { 0 }, 0xFFFFFFFF, 1, 2, 6, 1, { 0 }, 1, 0 },
    { 1, US_JP(212, 210), { 0 }, 0xFFFFFFFF, 0, 2, 1, 1, { 0 }, 1, 0 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};
#if VERSION >= VERSION_US
u16 lbl_800FEAAC[11][3] = {
    { 0xDC, 0xC7, 0x0 },
    { 0xDC, 0xC7, 0x0 },
    { 0xDB, 0xC6, 0x1 },
    { 0xDB, 0xC6, 0x1 },
    { 0xE1, 0xC5, 0x2 },
    { 0xDF, 0xC3, 0x3 },
    { 0xDD, 0xC8, 0x4 },
    { 0xE0, 0xC4, 0x3 },
    { 0xDE, 0xC9, 0x6 },
    { 0xE0, 0xC4, 0x3 },
    { 0xE0, 0xC4, 0x3 },
};
u8 lbl_800FEAF0[11 * 2] = {
    2, 3, 0, 1, 2, 3, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
};
#else
u16 lbl_800FEAAC[10][3] = {
    { 0xDA, 0xC7, 0x0 },
    { 0xDA, 0xC7, 0x0 },
    { 0xD9, 0xC6, 0x1 },
    { 0xD9, 0xC6, 0x1 },
    { 0xDE, 0xC5, 0x2 },
    { 0xDC, 0xC3, 0x3 },
    { 0xDB, 0xC8, 0x4 },
    { 0xDD, 0xC4, 0x3 },
    { 0xDD, 0xC4, 0x3 },
    { 0xDD, 0xC4, 0x3 },
};
u8 lbl_800FEAF0[10 * 2] = {
    2, 3, 0, 1, 2, 3, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
};
#endif

u16 lbl_803CB870[2] = { 0xB, 0xA };
#if VERSION >= VERSION_US
s32 lbl_803CB874 = -1;
s32 lbl_803CB878 = -1;

void fn_8004C9FC(void) {
    lbl_803CB874 = lbl_803CB878;
}

void fn_8004CA08(s32 frames) {
    lbl_803CB878 = frames;
    lbl_803CB874 = frames;
}
#endif

void fn_8004CA14(s32 bankIndex, s32 stringIndex) {
    text_setPtrToWhereCharsAreStored(lbl_803C5F74.unk16, bankIndex, stringIndex);
}

void fn_8004CA48(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    lbl_803C5F74.unk1C = 1;
    lbl_803C5F74.unk0E[0] = arg0;
    lbl_803C5F74.unk0E[1] = arg1;
    lbl_803C5F74.unk0E[2] = arg2;
    lbl_803C5F74.unk0E[3] = arg3;
}

int exitMenu(u16 input) {
    if (lbl_803C5F74.state == 4) {
        if (lbl_803C5F74.unk02 == 0) {
            return 3;
        }
        return 4;
    }
    if (lbl_803C5F74.state == 2) {
#if VERSION >= VERSION_US
        int quiet;

        if (input != 0) {
            lbl_803CB874 = lbl_803CB878;
        }
        if (lbl_803CB874 > 0) {
            lbl_803CB874--;
        }
        quiet = lbl_803CB874 == 0;
        if (quiet) {
            input |= INPUT_BUTTON_A;
        }
        if (input & INPUT_BUTTON_A) {
            if (!quiet) {
                sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, SND_STUDIO_DEFAULT);
            }
            if (lbl_803C5F74.unk02 == 0) {
                return 1;
            }
            return 2;
        }
#else
        if (input & INPUT_BUTTON_A) {
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, SND_STUDIO_DEFAULT);
            return lbl_803C5F74.unk02 == 0 ? 1 : 2;
        }
#endif
        if (input & INPUT_BUTTON_B) {
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, SND_STUDIO_DEFAULT);
            if (lbl_803C5F74.unk02 == 0) {
                lbl_803C5F74.unk02 = 1;
            } else {
                return 2;
            }
        } else if ((input & INPUT_BUTTON_LEFT) && lbl_803C5F74.unk02 == 1) {
            lbl_803C5F74.unk02 = 0;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
        } else if (input & INPUT_BUTTON_RIGHT) {
            if (lbl_803C5F74.unk02 == 0) {
                lbl_803C5F74.unk02 = 1;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
            }
        }
    }
    return 0;
}

void fn_8004CC18(void) {
    lbl_803C5F74.state = 4;
}

void set803c5f77(void) {
    if (lbl_803C5F74.state != 4) {
        lbl_803C5F74.state = 3;
    }
}

void messageBox_open(u8 arg0, u8 arg1, u8 arg2, int arg3, u16 arg4) {
    int i;

    if (lbl_803C5F74.unk00 != 0) {
        return;
    }
    lbl_803C5F74.unk01 = arg0;
    lbl_803C5F74.unk02 = arg2;
    lbl_803C5F74.state = 0;
    lbl_803C5F74.unk04 = arg1;
#if VERSION >= VERSION_US
    lbl_803C5F74.unk1E = 0;
#endif
    for (i = 0; i < 4; i++) {
        lbl_803C5F74.unk06[i] = 0;
        lbl_803C5F74.unk0E[i] = -1;
    }
    lbl_803C5F74.unk1B = 0;
    lbl_803C5F74.unk1C = 0;
    if (arg3 >= 0) {
        lbl_803C5F74.unk1A = arg3;
        lbl_803C5F74.unk18 = arg4;
    } else {
        lbl_803C5F74.unk1A = -1;
    }
}

#define CHAR_SELECT_BYTE(off) (((u8 *)&charSelectStruct)[off])
#define CSS_TEXT_SCENE_RECORD(n) ((UIRecord *)graphicsRelatedArray[((MenuScene *)item)->firstHandle + (n)].object)
/* Record `base + off` of the scene, with the index added in that order. */
#define CSS_SCENE_RECORD_AT(base, off) ((UIRecord *)graphicsRelatedArray[((MenuScene *)item)->firstHandle + (base) + (off)].object)

void messageBox_draw(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    int flags;
    s32 frame;

    if (lbl_803C5F74.state == 0) {
        lbl_803C5F74.state = 1;
        if (lbl_803C5F74.unk1A >= 0) {
            u16 block;

            lbl_803C5F74.unk16 = text_initializeNewChannel((UnkText988Arg *)item, 8, lbl_800FEAAC[lbl_803C5F74.unk01][2],
                                                           lbl_803C5F74.unk1A, lbl_803C5F74.unk18, 0);
            block = lbl_803C5F74.unk16;
            screenTextArray.blocks[block].justify = 1;
            screenTextArray.blocks[block].verticalAlign = 1;
            if (lbl_803C5F74.unk1B != 0) {
                ((void (*)(s32, s16, s16, s16, s16))text_setInsertedValues)(
                    block, lbl_803C5F74.unk06[0], lbl_803C5F74.unk06[1], lbl_803C5F74.unk06[2], lbl_803C5F74.unk06[3]);
            }
            if (lbl_803C5F74.unk1C != 0) {
                text_setSubstringIndices(lbl_803C5F74.unk16, lbl_803C5F74.unk0E[0], lbl_803C5F74.unk0E[1],
                                         lbl_803C5F74.unk0E[2], lbl_803C5F74.unk0E[3]);
            }
        }
    } else if (lbl_803C5F74.state == 1) {
        flags = 0;
        if (lbl_803C5F74.unk01 == 7 || US_JP(lbl_803C5F74.unk01 == 8, FALSE) || lbl_803C5F74.unk01 == US_JP(10, 9)) {
            frame = CSS_TEXT_SCENE_RECORD(1)->frame >> 16;
            if (frame >= 3) {
                flags |= 1;
            }
        } else {
            frame = CSS_TEXT_SCENE_RECORD(3)->frame >> 16;
            if (lbl_803C5F74.unk02 == 0) {
                if (frame >= 5) {
                    flags |= 1;
                    CSS_TEXT_SCENE_RECORD(3)->playMode = UI_PLAY_STOP;
                }
            } else if (frame <= 10) {
                flags |= 1;
                CSS_TEXT_SCENE_RECORD(3)->playMode = UI_PLAY_STOP;
            }
        }
        if (flags == 1) {
            lbl_803C5F74.state = 2;
        }
    } else if (lbl_803C5F74.state == 2) {
        if (lbl_803C5F74.unk01 != 7 && US_JP(lbl_803C5F74.unk01 != 8, TRUE) && lbl_803C5F74.unk01 != US_JP(10, 9)) {
            frame = CSS_TEXT_SCENE_RECORD(3)->frame >> 16;
            if (lbl_803C5F74.unk02 == 0) {
                if (frame <= 5) {
                    CSS_TEXT_SCENE_RECORD(3)->playMode = UI_PLAY_STOP;
                } else {
                    CSS_TEXT_SCENE_RECORD(3)->playMode = UI_PLAY_BACKWARD;
                }
            } else if (frame >= 10) {
                CSS_TEXT_SCENE_RECORD(3)->playMode = UI_PLAY_STOP;
            } else {
                CSS_TEXT_SCENE_RECORD(3)->playMode = UI_PLAY_FORWARD;
            }
        }
    } else if (lbl_803C5F74.state == 3) {
        if (lbl_803C5F74.unk04 != 0) {
            CSS_TEXT_SCENE_RECORD(0)->playMode = UI_PLAY_BACKWARD;
        }
        CSS_TEXT_SCENE_RECORD(1)->playMode = UI_PLAY_BACKWARD;
        if (lbl_803C5F74.unk01 == 7 || US_JP(lbl_803C5F74.unk01 == 8, FALSE) || lbl_803C5F74.unk01 == US_JP(10, 9) ||
            lbl_803C5F74.unk01 == US_JP(9, 8)) {
            flags = 0;
            frame = CSS_TEXT_SCENE_RECORD(1)->frame >> 16;
            if (frame <= 0) {
                flags |= 1;
            }
        } else {
            flags = 0;
            frame = CSS_TEXT_SCENE_RECORD(3)->frame >> 16;
            if (lbl_803C5F74.unk02 == 0) {
                CSS_TEXT_SCENE_RECORD(3)->playMode = UI_PLAY_BACKWARD;
                if (frame <= 0) {
                    flags |= 1;
                }
            } else {
                CSS_TEXT_SCENE_RECORD(3)->playMode = UI_PLAY_FORWARD;
                if (frame >= 15) {
                    flags |= 1;
                }
            }
        }
        if (flags == 1) {
            goto remove;
        }
    } else if (lbl_803C5F74.state == 4) {
        goto remove;
    }

    if (lbl_803C5F74.unk1D != 0) {
        CSS_TEXT_SCENE_RECORD(6)->flags |= UI_FLAG_VISIBLE;
        CSS_TEXT_SCENE_RECORD(6)->playMode = UI_PLAY_FORWARD;
    } else {
        CSS_TEXT_SCENE_RECORD(6)->flags &= ~UI_FLAG_VISIBLE;
    }
    return;

remove:
    if (lbl_803C5F74.unk1A >= 0) {
        text_freeBlock(lbl_803C5F74.unk16);
        fn_8000F8F4(item);
    }
    lbl_803C5F74.state = 4;
    lbl_803C5F74.unk00 = 0;
    removeGraphicsElementFromScene(item);
    removeCurrentDrawingItem();
    lbl_80366158.resetAllowed = 1;
}

#define CSS_TEXT_LAYOUT_ELEMENTS lbl_800FEAAC
#define CSS_TEXT_LAYOUT_ANCHORS  lbl_800FEAF0

void fn_8004D0F0(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    if (lbl_803C5F74.unk00 != 0) {
        removeCurrentDrawingItem();
        return;
    }

    lbl_803C5F74.unk00 = 1;
    addGraphicsElementToScene(item, lbl_800FE96C);
    if (lbl_803C5F74.unk04 == 0) {
        CSS_TEXT_SCENE_RECORD(0)->flags &= ~UI_FLAG_VISIBLE;
    }

    CSS_TEXT_SCENE_RECORD(1)->elementIndex = CSS_TEXT_LAYOUT_ELEMENTS[lbl_803C5F74.unk01][0];
    CSS_TEXT_SCENE_RECORD(2)->elementIndex = CSS_TEXT_LAYOUT_ELEMENTS[lbl_803C5F74.unk01][1];
    CSS_TEXT_SCENE_RECORD(8)->frame = CSS_TEXT_LAYOUT_ELEMENTS[lbl_803C5F74.unk01][2] << 16;
    CSS_TEXT_SCENE_RECORD(2)->anchorSub = CSS_TEXT_LAYOUT_ANCHORS[lbl_803C5F74.unk01 * 2];
    CSS_TEXT_SCENE_RECORD(3)->anchorSub = CSS_TEXT_LAYOUT_ANCHORS[lbl_803C5F74.unk01 * 2 + 1];
    CSS_TEXT_SCENE_RECORD(8)->anchorSub = CSS_TEXT_LAYOUT_ANCHORS[lbl_803C5F74.unk01 * 2];

#if VERSION >= VERSION_US
    if (lbl_803C5F74.unk1E == 1) {
        CSS_TEXT_SCENE_RECORD(3)->elementIndex = 0xE3;
    }
#endif
    if (lbl_803C5F74.unk02 == 1) {
        CSS_TEXT_SCENE_RECORD(3)->frame = 15 << 16;
        CSS_TEXT_SCENE_RECORD(3)->playMode = 4;
    }
    if (lbl_803C5F74.unk01 == 7 || lbl_803C5F74.unk01 == US_JP(10, 9)) {
        CSS_TEXT_SCENE_RECORD(3)->flags &= ~UI_FLAG_VISIBLE;
    }

    if (lbl_803C5F74.unk01 != US_JP(9, 8)) {
        CSS_TEXT_SCENE_RECORD(4)->flags &= ~UI_FLAG_VISIBLE;
        CSS_TEXT_SCENE_RECORD(5)->flags &= ~UI_FLAG_VISIBLE;
    } else {
        load_Icon(item, 4, 1, US_JP(0xCD, 0xCC), lbl_803C5F74.unk02);
        CSS_TEXT_SCENE_RECORD(3)->flags &= ~UI_FLAG_VISIBLE;
    }

    if (lbl_803C5F74.unk01 != US_JP(10, 9)) {
        CSS_TEXT_SCENE_RECORD(6)->flags &= ~UI_FLAG_VISIBLE;
        lbl_803C5F74.unk1D = 0;
    } else {
        lbl_803C5F74.unk1D = 1;
    }

    if (lbl_803C5F74.unk1D != 0) {
        sndFXStartEx(0x1C2, lbl_800EFBA4[11], 0x3F, SND_STUDIO_DEFAULT);
    } else if (lbl_803C5F74.unk01 == 0 || (u8)(lbl_803C5F74.unk01 - 1) <= 4 ||
               lbl_803C5F74.unk01 == 6) {
        sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, SND_STUDIO_DEFAULT);
    }

    ((u16 *)((u8 *)item + 0x18))[0] = 0;
    ((u16 *)((u8 *)item + 0x18))[1] = 0;
    currentDrawingItem->func = messageBox_draw;
}

#define CHAR_SELECT_HALF(off) (*(s16 *)&CHAR_SELECT_BYTE(off))

extern u8 lbl_800EFBA4[];

void fn_8004D460(s32 isCharID, s32 value) {
    s32 values[4];
    s32 i;
    s32 charID;
    s32 slot;
    u8* ids;

    values[0] = value;
    for (i = 0; i < 1; i++) {
        if (charSelectStruct.cursorPos[i] >= 0 && values[i] >= 0) {
            if (!isCharID) {
                charSelectStruct.cursorPos[i] = values[i];
            } else {
                charID = characterStaticIndexes[values[i]].trackerIdx;
                ids = challengeCaptainCharIDArray + charSelectStruct.captainPage * 6;
                for (slot = 0; slot < CHAR_SELECT_GRID_SLOTS; slot++) {
                    if (charID == *ids) {
                        charSelectStruct.cursorPos[i] = slot;
                        break;
                    }
                    ids++;
                }
            }
        }
    }
}

void fn_8004D4F0(int team, int charID, BOOL add) {
    int i;
    u8* ids;
    int id = characterStaticIndexes[charID].trackerIdx;

    ids = challengeCaptainCharIDArray + CHAR_SELECT_BYTE(0x8C) * 6;
    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; ids++, i++) {
        if (id == *ids) {
            if (add) {
                charSelectStruct.slotTeam[i] = team;
            } else {
                charSelectStruct.slotTeam[i] = -1;
            }
            return;
        }
    }
}

int challengeCaptainSelect_returnsCharID(u16 currentHeldInput, u16 newInput, u16 processedInput) {
    s32 slots[CHAR_SELECT_GRID_SLOTS];
    s32 n;
    s32 i;
    s32 rem;

    n = 5;
    if (CHAR_SELECT_BYTE(0x8C) != 0) {
        n = 6;
    }

    CHAR_SELECT_BYTE(0x78) = 3;
    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        slots[i] = -1;
    }

    if (CSS_S8(0x7F) >= 0) {
        CHAR_SELECT_BYTE(0x7F)--;
        if (CHAR_SELECT_BYTE(0x7F) & 1) {
            rem = rand() % n;
            for (i = 0; i < 12; i++) {
                if (slots[i] < 0) {
                    if (rem == 0) {
                        charSelectStruct.cursorPos[0] = i;
                        break;
                    }
                    rem--;
                }
            }
        }
    } else if ((newInput & INPUT_TRIGGER_R) && CSS_S8(0x7F) == -1) {
        CHAR_SELECT_BYTE(0x7F) = 0x1E;
    } else if (processedInput & INPUT_BUTTON_RIGHT) {
        do {
            if (CHAR_SELECT_HALF(0x18) == n - 1) {
                CHAR_SELECT_HALF(0x18) = 0;
            } else {
                CHAR_SELECT_HALF(0x18)++;
            }
        } while (slots[CHAR_SELECT_HALF(0x18)] >= 0);
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (processedInput & INPUT_BUTTON_LEFT) {
        do {
            if (CHAR_SELECT_HALF(0x18) == 0) {
                CHAR_SELECT_HALF(0x18) = n - 1;
            } else {
                CHAR_SELECT_HALF(0x18)--;
            }
        } while (slots[CHAR_SELECT_HALF(0x18)] >= 0);
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }

    CHAR_SELECT_HALF(0x20) = (challengeCaptainCharIDArray + CHAR_SELECT_BYTE(0x8C) * 6)[charSelectStruct.cursorPos[0]];

    if (newInput & INPUT_TRIGGER_L) {
        for (i = 0; i < 9; i++) {
            if (CHAR_SELECT_HALF(0x20) == variantCharIDs[i][0]) {
                CHAR_SELECT_BYTE(0x83 + i)++;
                if (CHAR_SELECT_BYTE(0x83 + i) >= 5) {
                    CHAR_SELECT_BYTE(0x83 + i) = 0;
                } else if (variantCharIDs[i][CHAR_SELECT_BYTE(0x83 + i)] == 0xFF) {
                    CHAR_SELECT_BYTE(0x83 + i) = 0;
                }
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        }
    }

    for (i = 0; i < 9; i++) {
        if (CHAR_SELECT_HALF(0x20) == variantCharIDs[i][0]) {
            CHAR_SELECT_HALF(0x20) = variantCharIDs[i][CHAR_SELECT_BYTE(0x83 + i)];
        }
    }

    return CHAR_SELECT_HALF(0x20);
}

#define CHAR_SELECT_BYTE(off) (((u8 *)&charSelectStruct)[off])


BOOL challengeTransitionRelated(BOOL arg0) {
    if (CHAR_SELECT_BYTE(0x7E) == 0) {
        if (arg0 != 0) {
            CHAR_SELECT_BYTE(0x7E) = 3;
        } else {
            CHAR_SELECT_BYTE(0x7E) = 1;
        }
    }

    if (CHAR_SELECT_BYTE(0x7E) == 2) {
        CHAR_SELECT_BYTE(0x7E) = 0;
        return TRUE;
    }
    return FALSE;
}

void fn_8004D990(u8 arg0, BOOL arg1, u8 arg2) {
    s8 *state = (s8 *)&charSelectStruct;
    s32 i;

    for (i = 0; i < 4; i++) {
        state[0x78 + i] = 0;
        *(s16 *)(state + 0x18 + i * 2) = -1;
        if (arg1 != 0) {
            state[0x7F + i] = -1;
        } else {
            state[0x7F + i] = -2;
        }
    }

    for (i = 0; i < 9; i++) {
        state[0x83 + i] = 0;
    }

    charSelectStruct.cursorPos[0] = 0;
    CHAR_SELECT_BYTE(0x8D) = arg0;
    CHAR_SELECT_BYTE(0x8C) = arg2;

    for (i = 0; i < 4; i++) {
        if (*(s16 *)(state + 0x18 + i * 2) >= 0) {
            *(s16 *)(state + 0x20 + i * 2) =
                (challengeCaptainCharIDArray + CHAR_SELECT_BYTE(0x8C) * 6)[*(s16 *)(state + 0x18 + i * 2)];
        }
    }

    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        state[0x28 + i] = -1;
    }
}

#define CSS_CAPTAIN_SCENE_PHASE (*(u16 *)((u8 *)item + 0x1C))
#define CSS_CAPTAIN_RECORD(n)   CSS_TEXT_SCENE_RECORD(n)

void fn_8004DB90(void) {
    DrawingSceneStruct *item;
    s32 i;
    s32 k;
    s32 frame;
    s32 loopCount;
    u8 *table;
    u32 color;

    item = currentDrawingItem;
    CHAR_SELECT_BYTE(0x92) = 0;
    frame = CSS_CAPTAIN_RECORD(2)->frame >> 16;

    if (CSS_CAPTAIN_SCENE_PHASE == 0) {
        if (frame == 30) {
            CSS_CAPTAIN_RECORD(2)->playMode = 0;
            CSS_CAPTAIN_SCENE_PHASE = 1;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == 1) {
        CHAR_SELECT_BYTE(0x92) = 1;
        if (CHAR_SELECT_BYTE(0x7E) == 3) {
            goto remove;
        }
        if (CHAR_SELECT_BYTE(0x7E) == 1) {
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_SCENE_PHASE = 2;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == 2) {
        if (frame <= 5) {
            goto remove;
        }
    }

    if (CSS_CAPTAIN_SCENE_PHASE != 3) {
        for (i = 0; i < 6; i++) {
            s32 r11;
            s32 r3;
            s32 r17;
            if (charSelectStruct.captainPage == 0 && i == 5) {
                break;
            }
            r11 = i + 11;
            r3 = i + 3;
            r17 = i + 17;
            if (CSS_CAPTAIN_SCENE_PHASE == 0) {
                if ((CSS_CAPTAIN_RECORD(r11)->frame >> 16) >= 5) {
                    CSS_CAPTAIN_RECORD(r11)->playMode = 0;
                }
            } else if (charSelectStruct.slotTeam[i] >= 0) {
                CSS_CAPTAIN_RECORD(r11)->playMode = UI_PLAY_FORWARD;
                color = getUIPartColor(item, 0, 0, charSelectStruct.activePort);
                CSS_SCENE_RECORD_AT(3, i)->rgba = (color & 0xFFFFFF00) | (CSS_SCENE_RECORD_AT(3, i)->rgba & 0xFF);
                CSS_CAPTAIN_RECORD(r3)->playMode = UI_PLAY_FORWARD;
                CSS_CAPTAIN_RECORD(r17)->flags |= UI_FLAG_VISIBLE;
                if ((CSS_CAPTAIN_RECORD(r17)->frame >> 16) <= 12) {
                    CSS_CAPTAIN_RECORD(r17)->frame = 12 << 16;
                    CSS_CAPTAIN_RECORD(r17)->playMode = UI_PLAY_FORWARD;
                    for (k = 0; k < 4; k++) {
                        if (charSelectStruct.cursorTimer[charSelectStruct.activePort] != 0 && charSelectStruct.cursorPos[k] == i) {
                            CSS_SCENE_RECORD_AT(k, 23)->frame = 0;
                        }
                    }
                }
                load_Icon(item, r17, 1, 0x1A, charSelectStruct.slotTeam[i]);
            } else {
                if ((CSS_CAPTAIN_RECORD(r17)->frame >> 16) > 12) {
                    CSS_CAPTAIN_RECORD(r17)->playMode = UI_PLAY_BACKWARD;
                } else {
                    CSS_CAPTAIN_RECORD(r17)->flags &= ~UI_FLAG_VISIBLE;
                }
                for (k = 0; k < 4; k++) {
                    if (charSelectStruct.cursorTimer[charSelectStruct.activePort] != 0 &&
                        charSelectStruct.cursorPos[charSelectStruct.activePort] == i) {
                        if ((CSS_CAPTAIN_RECORD(r11)->frame >> 16) < 15) {
                            CSS_CAPTAIN_RECORD(r11)->playMode = UI_PLAY_FORWARD;
                        } else if ((CSS_CAPTAIN_RECORD(r11)->frame >> 16) > 15) {
                            CSS_CAPTAIN_RECORD(r11)->playMode = UI_PLAY_BACKWARD;
                        } else {
                            CSS_CAPTAIN_RECORD(r11)->playMode = 0;
                        }
                        if ((CSS_CAPTAIN_RECORD(r3)->frame >> 16) < 10) {
                            CSS_CAPTAIN_RECORD(r3)->playMode = UI_PLAY_FORWARD;
                        } else {
                            CSS_CAPTAIN_RECORD(r3)->playMode = 0;
                        }
                        CSS_CAPTAIN_RECORD(r3)->rgba = 0xFFFFFF00 | (CSS_CAPTAIN_RECORD(r3)->rgba & 0xFF);
                        break;
                    }
                }
                if (k >= 4) {
                    if ((CSS_CAPTAIN_RECORD(r11)->frame >> 16) > 5) {
                        CSS_CAPTAIN_RECORD(r11)->playMode = UI_PLAY_BACKWARD;
                    } else {
                        CSS_CAPTAIN_RECORD(r11)->playMode = 0;
                    }
                    if ((CSS_CAPTAIN_RECORD(r3)->frame >> 16) != 0) {
                        CSS_CAPTAIN_RECORD(r3)->playMode = UI_PLAY_BACKWARD;
                    } else {
                        CSS_CAPTAIN_RECORD(r3)->playMode = 0;
                    }
                }
            }
        }
    }

    if (charSelectStruct.cursorTimer[charSelectStruct.activePort] != 0 && CSS_CAPTAIN_SCENE_PHASE == 1) {
        table = lbl_800FE924;
        CSS_CAPTAIN_RECORD(10)->flags |= UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(9)->flags |= UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(23)->flags |= UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(10)->anchorSub = (table + charSelectStruct.captainPage * 6)[charSelectStruct.cursorPos[charSelectStruct.activePort]];
        CSS_CAPTAIN_RECORD(9)->anchorSub = (table + charSelectStruct.captainPage * 6)[charSelectStruct.cursorPos[charSelectStruct.activePort]];
        CSS_CAPTAIN_RECORD(23)->anchorSub = (table + charSelectStruct.captainPage * 6)[charSelectStruct.cursorPos[charSelectStruct.activePort]];
        if ((CSS_CAPTAIN_RECORD(23)->frame >> 16) < 12) {
            CSS_CAPTAIN_RECORD(23)->playMode = UI_PLAY_FORWARD;
        } else {
            CSS_CAPTAIN_RECORD(23)->playMode = 0;
            CSS_CAPTAIN_RECORD(23)->frame = 12 << 16;
        }
    } else {
        CSS_CAPTAIN_RECORD(10)->flags &= ~UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(9)->flags &= ~UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(23)->flags &= ~UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(23)->frame = 0;
    }

    for (i = 0; i < 4; i++) {
        if (CHAR_SELECT_BYTE(0x78 + i) != 0) {
            CHAR_SELECT_BYTE(0x78 + i)--;
        }
    }
    return;

remove:
    CHAR_SELECT_BYTE(0x7E) = 2;
    removeGraphicsElementFromScene(item);
    removeCurrentDrawingItem();
}

void fn_8004E2EC(void) {
    DrawingSceneStruct *item;
    s32 mode = charSelectStruct.captainPage;
    s32 i;

    lbl_800FE604[2].elementIndex = lbl_803CB870[mode];
    addGraphicsElementToScene(item = currentDrawingItem, lbl_800FE604);
    for (i = 0; i < 6; i++) {
        if (i == 5 && mode == 0) {
            continue;
        }
        load_Icon(item, 11 + i, 1, 0x19, (challengeCaptainCharIDArray + mode * 6)[i]);
        CSS_SCENE_RECORD_AT(11, i)->anchorSub = (lbl_800FE924 + mode * 6)[i];
        CSS_SCENE_RECORD_AT(17, i)->flags &= ~UI_FLAG_VISIBLE;
        CSS_SCENE_RECORD_AT(17, i)->anchorSub = (lbl_800FE924 + mode * 6)[i];
        load_Icon(item, 17 + i, 1, 0x1A, charSelectStruct.activePort);
        CSS_SCENE_RECORD_AT(3, i)->anchorSub = (lbl_800FE924 + mode * 6)[i];
    }
    CSS_CAPTAIN_RECORD(10)->frame = charSelectStruct.activePort << 16;
    load_Icon(item, 23, 1, 0x1A, charSelectStruct.activePort);
    if (mode == 0) {
        CSS_CAPTAIN_RECORD(8)->flags &= ~UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(16)->flags &= ~UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(22)->flags &= ~UI_FLAG_VISIBLE;
    }
    CHAR_SELECT_BYTE(0x7E) = 0;
    CHAR_SELECT_BYTE(0x92) = 0;
    CSS_CAPTAIN_SCENE_PHASE = 0;
    currentDrawingItem->func = fn_8004DB90;
}

void storeCursorLocOrCharIDs(BOOL isCharID, int port0, int port1, int port2, int port3) {
    int values[4];
    int i;
    int charID;
    int slot;

    values[0] = port0;
    values[1] = port1;
    values[2] = port2;
    values[3] = port3;
    for (i = 0; i < 4; i++) {
        if (charSelectStruct.cursorPos[i] >= 0 && values[i] >= 0) {
            if (!isCharID) {
                charSelectStruct.cursorPos[i] = values[i];
            } else {
                charID = characterStaticIndexes[values[i]].trackerIdx;
                for (slot = 0; slot < CHAR_SELECT_GRID_SLOTS; slot++) {
                    if (charID == mapCaptainCursorPositionToCharID[slot]) {
                        charSelectStruct.cursorPos[i] = slot;
                        break;
                    }
                }
            }
        }
    }
}

void add_or_RemoveCharToATeam(int team, int charID, BOOL add) {
    int i;
    int id = characterStaticIndexes[charID].trackerIdx;

    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        if (mapCaptainCursorPositionToCharID[i] == id) {
            if (add) {
                charSelectStruct.slotTeam[i] = team;
            } else {
                charSelectStruct.slotTeam[i] = -1;
            }
            return;
        }
    }
}

int captainSelect_processCursorMovement_getCharID(int player, u16 held, u16 pressed, u16 repeat) {
    s32 taken[12];
    s32 count;
    s32 i;
    s32 k;
    s32 r;
    s32 row;
    s32 col;

    charSelectStruct.cursorTimer[player] = 3;
    for (i = 0, count = 12; i < 12; i++) {
        taken[i] = -1;
        if (charSelectStruct.slotTeam[i] >= 0) {
            count--;
            taken[i] = 0;
        } else {
            for (k = 0; k < 4; k++) {
                if (k != player && charSelectStruct.cursorPos[k] == i && charSelectStruct.cursorTimer[k] != 0) {
                    count--;
                    taken[i] = k + 1;
                    break;
                }
            }
        }
    }
    if (charSelectStruct.randomTimer[player] >= 0) {
        charSelectStruct.randomTimer[player]--;
        if (charSelectStruct.randomTimer[player] & 1) {
            r = rand() % count;
            for (i = 0; i < 12; i++) {
                if (taken[i] < 0) {
                    if (r == 0) {
                        charSelectStruct.cursorPos[player] = i;
                        break;
                    }
                    r--;
                }
            }
        }
    } else if ((pressed & INPUT_TRIGGER_R) && charSelectStruct.randomTimer[player] == -1) {
        charSelectStruct.randomTimer[player] = 30;
    } else if (repeat & INPUT_BUTTON_RIGHT) {
        col = charSelectStruct.cursorPos[player] % 6;
        row = charSelectStruct.cursorPos[player] / 6 * 6;
        for (i = 0; i < 6; i++) {
            col++;
            if (col >= 6) {
                col = 0;
            }
            if (taken[col + row] < 0) {
                break;
            }
        }
        charSelectStruct.cursorPos[player] = col + row;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
    } else if (repeat & INPUT_BUTTON_LEFT) {
        col = charSelectStruct.cursorPos[player] % 6;
        row = charSelectStruct.cursorPos[player] / 6 * 6;
        for (i = 0; i < 6; i++) {
            col--;
            if (col < 0) {
                col = 5;
            }
            if (taken[col + row] < 0) {
                break;
            }
        }
        charSelectStruct.cursorPos[player] = col + row;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
    } else if (repeat & INPUT_BUTTON_DOWN) {
        row = (charSelectStruct.cursorPos[player] / 6 + 1) % 2;
        col = charSelectStruct.cursorPos[player] % 6;
        for (k = 0; k < 12; k++) {
            if (taken[row * 6 + lbl_800FE5E0[col][k]] < 0) {
                break;
            }
        }
        if (k < 12) {
            charSelectStruct.cursorPos[player] = row * 6 + lbl_800FE5E0[col][k];
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
        }
    } else if (repeat & INPUT_BUTTON_UP) {
        row = charSelectStruct.cursorPos[player] / 6;
        col = charSelectStruct.cursorPos[player] % 6;
        if (--row < 0) {
            row = 1;
        }
        for (k = 0; k < 12; k++) {
            if (taken[row * 6 + lbl_800FE5E0[col][k]] < 0) {
                break;
            }
        }
        if (k < 12) {
            charSelectStruct.cursorPos[player] = row * 6 + lbl_800FE5E0[col][k];
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
        }
    }
    charSelectStruct.selectedCharID[player] = mapCaptainCursorPositionToCharID[charSelectStruct.cursorPos[player]];
    if (pressed & INPUT_TRIGGER_L) {
        for (i = 0; i < 9; i++) {
            if (charSelectStruct.selectedCharID[player] == variantCharIDs[i][0]) {
                charSelectStruct.variantIndex[i]++;
                if (charSelectStruct.variantIndex[i] >= 5) {
                    charSelectStruct.variantIndex[i] = 0;
                } else if (variantCharIDs[i][charSelectStruct.variantIndex[i]] == (u8)CHAR_ID_NONE) {
                    charSelectStruct.variantIndex[i] = 0;
                }
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (charSelectStruct.selectedCharID[player] == variantCharIDs[i][0]) {
            charSelectStruct.selectedCharID[player] = variantCharIDs[i][charSelectStruct.variantIndex[i]];
        }
    }
    return charSelectStruct.selectedCharID[player];
}

BOOL relatedToTransitions(s32 arg) {
    u8 *state = (u8 *)&charSelectStruct;

    if (state[0x7D] == 0) {
        if (arg == 2) {
            state[0x7D] = 4;
            state[0x8F] = 1;
        } else if (arg != 0) {
            state[0x7D] = 3;
        } else {
            state[0x7D] = 1;
        }
    }

    if (state[0x7D] == 2) {
        state[0x7D] = 0;
        return TRUE;
    }
    return FALSE;
}

void fn_8004EEF4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s8 *state = (s8 *)&charSelectStruct;
    s32 i;

    for (i = 0; i < 4; i++) {
        state[0x78 + i] = 0;
        *(s16 *)(state + 0x18 + i * 2) = -1;
        if (arg4) {
            state[0x7F + i] = -1;
        } else {
            state[0x7F + i] = -2;
        }
    }

    for (i = 0; i < 9; i++) {
        state[0x83 + i] = 0;
    }

    if (arg0) {
        charSelectStruct.cursorPos[0] = 0;
    }
    if (arg1) {
        charSelectStruct.cursorPos[1] = 1;
    }
    if (arg2) {
        charSelectStruct.cursorPos[2] = 1;
    }
    if (arg3) {
        charSelectStruct.cursorPos[3] = 1;
    }

    for (i = 0; i < 4; i++) {
        if (*(s16 *)(state + 0x18 + i * 2) >= 0) {
            *(s16 *)(state + 0x20 + i * 2) = mapCaptainCursorPositionToCharID[*(s16 *)(state + 0x18 + i * 2)];
        }
    }

    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        state[0x28 + i] = -1;
    }
}

void fn_8004F10C(void) {
    DrawingSceneStruct *item;
    s32 i;
    s32 k;
    s32 frame;
    s32 done;

    item = currentDrawingItem;
    CHAR_SELECT_BYTE(0x92) = 0;
    frame = CSS_CAPTAIN_RECORD(2)->frame >> 16;

    if (CSS_CAPTAIN_SCENE_PHASE == 0) {
        done = 0;
        if (frame == 15) {
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_STOP;
            done = 1;
        }
        if ((CSS_CAPTAIN_RECORD(1)->frame >> 16) == 15) {
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_STOP;
            done++;
        }
        if (done == 2) {
            CSS_CAPTAIN_SCENE_PHASE = 1;
            charSelectStruct._90 = 0;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == 1) {
        charSelectStruct._91[1] = 1;
        if (charSelectStruct._7C[1] == 3) {
            goto remove;
        }
        if (charSelectStruct._7C[1] == 1) {
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_SCENE_PHASE = 2;
        } else if (charSelectStruct._7C[1] == 4) {
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_FORWARD;
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_FORWARD;
            CSS_CAPTAIN_SCENE_PHASE = 3;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == 2) {
        if (frame <= 5) {
            goto remove;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == 3) {
        charSelectStruct._7C[1] = 2;
        if (charSelectStruct._8E == 2) {
            goto remove;
        }
        done = 0;
        if ((CSS_CAPTAIN_RECORD(2)->frame >> 16) >= 55) {
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_STOP;
            done = 1;
        }
        if ((CSS_CAPTAIN_RECORD(1)->frame >> 16) >= 50) {
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_STOP;
            done++;
        }
        if (done >= 2) {
            charSelectStruct._8E = 2;
        }
    }

    if (CSS_CAPTAIN_SCENE_PHASE != 3) {
        for (i = 0; i < 12; i++) {
            s32 rec23 = i + 23;
            s32 rec3 = i + 3;
            s32 rec35 = i + 35;
            if (CSS_CAPTAIN_SCENE_PHASE == 0) {
                if ((CSS_CAPTAIN_RECORD(rec23)->frame >> 16) >= 5) {
                    CSS_CAPTAIN_RECORD(rec23)->playMode = UI_PLAY_STOP;
                }
            } else if (charSelectStruct.slotTeam[i] >= 0) {
                CSS_CAPTAIN_RECORD(rec23)->playMode = UI_PLAY_FORWARD;
                CSS_CAPTAIN_RECORD(rec3)->playMode = UI_PLAY_FORWARD;
                CSS_CAPTAIN_RECORD(rec35)->flags |= UI_FLAG_VISIBLE;
                if ((CSS_CAPTAIN_RECORD(rec35)->frame >> 16) <= 12) {
                    CSS_CAPTAIN_RECORD(rec35)->frame = 12 << 16;
                    CSS_CAPTAIN_RECORD(rec35)->playMode = UI_PLAY_FORWARD;
                    for (k = 0; k < 4; k++) {
                        if (charSelectStruct.cursorTimer[k] != 0 && charSelectStruct.cursorPos[k] == i) {
                            CSS_SCENE_RECORD_AT(k, 47)->frame = 0;
                        }
                    }
                }
                if (charSelectStruct.markerVariant[charSelectStruct.slotTeam[i]] != 0) {
                    load_Icon(item, rec35, 1, 0x1A, (s8)charSelectStruct.slotTeam[i] + 4);
                } else {
                    load_Icon(item, rec35, 1, 0x1A, charSelectStruct.slotTeam[i]);
                }
            } else {
                if ((CSS_CAPTAIN_RECORD(rec35)->frame >> 16) > 12) {
                    CSS_CAPTAIN_RECORD(rec35)->playMode = UI_PLAY_BACKWARD;
                } else {
                    CSS_CAPTAIN_RECORD(rec35)->flags &= ~UI_FLAG_VISIBLE;
                }
                for (k = 0; k < 4; k++) {
                    if (charSelectStruct.cursorTimer[k] != 0 && charSelectStruct.cursorPos[k] == i) {
                        if ((CSS_CAPTAIN_RECORD(rec23)->frame >> 16) < 15) {
                            CSS_CAPTAIN_RECORD(rec23)->playMode = UI_PLAY_FORWARD;
                        } else if ((CSS_CAPTAIN_RECORD(rec23)->frame >> 16) > 15) {
                            CSS_CAPTAIN_RECORD(rec23)->playMode = UI_PLAY_BACKWARD;
                        } else {
                            CSS_CAPTAIN_RECORD(rec23)->playMode = UI_PLAY_STOP;
                        }
                        if ((CSS_CAPTAIN_RECORD(rec3)->frame >> 16) < 10) {
                            CSS_CAPTAIN_RECORD(rec3)->playMode = UI_PLAY_FORWARD;
                        } else {
                            CSS_CAPTAIN_RECORD(rec3)->playMode = UI_PLAY_STOP;
                        }
                        CSS_CAPTAIN_RECORD(rec3)->rgba = 0xFFFFFF00 | (CSS_CAPTAIN_RECORD(rec3)->rgba & 0xFF);
                        break;
                    }
                }
                if (k >= 4) {
                    if ((CSS_CAPTAIN_RECORD(rec23)->frame >> 16) > 5) {
                        CSS_CAPTAIN_RECORD(rec23)->playMode = UI_PLAY_BACKWARD;
                    } else {
                        CSS_CAPTAIN_RECORD(rec23)->playMode = UI_PLAY_STOP;
                    }
                    if ((CSS_CAPTAIN_RECORD(rec3)->frame >> 16) != 0) {
                        CSS_CAPTAIN_RECORD(rec3)->playMode = UI_PLAY_BACKWARD;
                    } else {
                        CSS_CAPTAIN_RECORD(rec3)->playMode = UI_PLAY_STOP;
                    }
                }
            }
        }
    }

    for (i = 0; i < 4; i++) {
        if (charSelectStruct.cursorTimer[i] != 0 && CSS_CAPTAIN_SCENE_PHASE == 1) {
            if (charSelectStruct.markerVariant[i] != 0) {
                load_Icon(item, 47 + i, 1, 0x1A, i + 4);
            } else {
                load_Icon(item, 47 + i, 1, 0x1A, i);
            }
            CSS_SCENE_RECORD_AT(i, 19)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 15)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 47)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 19)->anchorSub = lbl_800FE5C8[charSelectStruct.cursorPos[i]];
            CSS_SCENE_RECORD_AT(i, 15)->anchorSub = lbl_800FE5C8[charSelectStruct.cursorPos[i]];
            CSS_SCENE_RECORD_AT(i, 47)->anchorSub = lbl_800FE5C8[charSelectStruct.cursorPos[i]];
            if ((CSS_SCENE_RECORD_AT(i, 47)->frame >> 16) < 12) {
                CSS_SCENE_RECORD_AT(i, 47)->playMode = UI_PLAY_FORWARD;
            } else {
                CSS_SCENE_RECORD_AT(i, 47)->playMode = UI_PLAY_STOP;
                CSS_SCENE_RECORD_AT(i, 47)->frame = 12 << 16;
            }
        } else {
            CSS_SCENE_RECORD_AT(i, 19)->flags &= ~UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 15)->flags &= ~UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 47)->flags &= ~UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 47)->frame = 0;
        }
    }

    for (i = 0; i < 4; i++) {
        if (charSelectStruct.cursorTimer[i] != 0) {
            charSelectStruct.cursorTimer[i]--;
        }
    }
    return;

remove:
    charSelectStruct._7C[1] = 2;
    charSelectStruct._8E = 0;
    removeGraphicsElementFromScene(item);
    removeCurrentDrawingItem();
}

void fn_8004F964(void) {
    DrawingSceneStruct *item;
    s32 i;
    s32 j;
    s8 team;

    addGraphicsElementToScene(item = currentDrawingItem, lbl_800FDF48);
    if (charSelectStruct._90 != 0) {
        CSS_CAPTAIN_RECORD(2)->frame = 55 << 16;
        CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_BACKWARD;
    }
    if (charSelectStruct._90 != 0) {
        CSS_CAPTAIN_RECORD(1)->frame = 50 << 16;
        CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_BACKWARD;
    } else {
        CSS_CAPTAIN_RECORD(1)->frame = 0;
        CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_FORWARD;
    }

    for (i = 0; i < 12; i++) {
        load_Icon(item, 23 + i, 1, 0x19, mapCaptainCursorPositionToCharID[i]);
        CSS_SCENE_RECORD_AT(23, i)->anchorSub = lbl_800FE5C8[i];
        if (charSelectStruct._90 != 0) {
            for (j = 0; j < 12; j++) {
                if (lbl_800E854C[j] == mapCaptainCursorPositionToCharID[i]) {
                    CSS_SCENE_RECORD_AT(23, i)->frame = 5 << 16;
                    CSS_SCENE_RECORD_AT(23, i)->playMode = 0;
                    break;
                }
            }
        }
        CSS_SCENE_RECORD_AT(35, i)->flags &= ~UI_FLAG_VISIBLE;
        CSS_SCENE_RECORD_AT(35, i)->anchorSub = lbl_800FE5C8[i];
        CSS_SCENE_RECORD_AT(3, i)->anchorSub = lbl_800FE5C8[i];
        if (charSelectStruct.slotTeam[i] >= 0) {
            CSS_SCENE_RECORD_AT(23, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(23, i)->playMode = 0;
            CSS_SCENE_RECORD_AT(3, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(3, i)->playMode = 0;
            CSS_SCENE_RECORD_AT(35, i)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(35, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(35, i)->playMode = 0;
            team = charSelectStruct.slotTeam[i];
            if (charSelectStruct.markerVariant[team] != 0) {
                load_Icon(item, 35 + i, 1, 0x1A, team + 4);
            } else {
                load_Icon(item, 35 + i, 1, 0x1A, team);
            }
        }
    }

    for (i = 0; i < 4; i++) {
        CSS_SCENE_RECORD_AT(19, i)->frame = i << 16;
        if (charSelectStruct.markerVariant[i] != 0) {
            load_Icon(item, 47 + i, 1, 0x1A, i + 4);
        } else {
            load_Icon(item, 47 + i, 1, 0x1A, i);
        }
    }

    CHAR_SELECT_BYTE(0x7D) = 0;
    CHAR_SELECT_BYTE(0x92) = 0;
    CSS_CAPTAIN_SCENE_PHASE = 0;
    charSelectStruct._8E = 1;
    currentDrawingItem->func = fn_8004F10C;
}

int getCursorCharacter(int team) {
    int slot = charSelectStruct.cursorPos[team];

    if (charSelectStruct.slotUnavailable[slot] != 0) {
        return -1;
    }
    return characterIconsOnCSS[slot];
}

void markCharacterUnavailable(int charID) {
    int i;

    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        if (characterIconsOnCSS[i] == charID) {
            charSelectStruct.slotUnavailable[i] = 1;
            return;
        }
    }
}

int fn_8004FDE8(int portA, int portB) {
    s32 candidates[8];
    s32 state[CHAR_SELECT_GRID_SLOTS];
    s32 count;
    s32 i;
    s32 p;
    s32 cur;

    if (charSelectStruct.cursorPos[portA] != charSelectStruct.cursorPos[portB]) {
        return -2;
    }

    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        state[i] = -1;
        if (charSelectStruct.slotUnavailable[i] != 0) {
            state[i] = 0;
        } else if (charSelectStruct.slotTeam[i] >= 0) {
            state[i] = 0;
        } else if (characterIconsOnCSS[i] == 0xFF) {
            state[i] = 5;
        } else {
            for (p = 0; p < 4; p++) {
                if (charSelectStruct.cursorPos[p] == i && charSelectStruct.cursorTimer[p] != 0) {
                    state[i] = p + 1;
                    break;
                }
            }
        }
    }

    cur = charSelectStruct.cursorPos[portA];
    for (i = 0; i < 8; i++) {
        candidates[i] = -1;
    }
    count = 0;
    if (cur - 13 >= 0 && state[cur - 13] < 0) {
        candidates[0] = cur - 13;
        count = 1;
    }
    if (cur - 12 >= 0 && state[cur - 12] < 0) {
        candidates[count++] = cur - 12;
    }
    if (cur - 11 >= 0 && state[cur - 11] < 0) {
        candidates[count++] = cur - 11;
    }
    if (cur - 1 >= 0 && state[cur - 1] < 0) {
        candidates[count++] = cur - 1;
    }
    if (cur + 1 < CHAR_SELECT_GRID_SLOTS && state[cur + 1] < 0) {
        candidates[count++] = cur + 1;
    }
    if (cur + 11 < CHAR_SELECT_GRID_SLOTS && state[cur + 11] < 0) {
        candidates[count++] = cur + 11;
    }
    if (cur + 12 < CHAR_SELECT_GRID_SLOTS && state[cur + 12] < 0) {
        candidates[count++] = cur + 12;
    }
    if (cur + 13 < CHAR_SELECT_GRID_SLOTS && state[cur + 13] < 0) {
        candidates[count++] = cur + 13;
    }

    cur = candidates[rand() % count];
    charSelectStruct.cursorPos[portB] = cur;
    return characterIconsOnCSS[cur];
}

void cssLoadingRelated_1(BOOL valuesAreCharIDs, int cursor0, int cursor1, int cursor2, int cursor3, BOOL excludeAllCursors) {
    int requests[4];
    int avail[CHAR_SELECT_GRID_SLOTS];
    int count;
    int i;
    int trackerIdx;
    int j;
    int p;
    int r;

    requests[0] = cursor0;
    requests[1] = cursor1;
    requests[2] = cursor2;
    requests[3] = cursor3;

    for (i = 0; i < 4; i++) {
        if (charSelectStruct.cursorPos[i] >= 0 && requests[i] >= 0) {
            if (valuesAreCharIDs == FALSE) {
                charSelectStruct.cursorPos[i] = requests[i];
            } else {
                trackerIdx = characterStaticIndexes[requests[i]].trackerIdx;
                for (j = 0; j < CHAR_SELECT_GRID_SLOTS; j++) {
                    if (trackerIdx == characterIconsOnCSS[j]) {
                        charSelectStruct.cursorPos[i] = j;
                        break;
                    }
                }
            }
        }
    }

    if (cursor0 == -3 || cursor1 == -3 || cursor2 == -3 || cursor3 == -3) {
        for (j = 0, count = CHAR_SELECT_GRID_SLOTS; j < CHAR_SELECT_GRID_SLOTS; j++) {
            avail[j] = 1;
            if (charSelectStruct.slotTeam[j] >= 0) {
                avail[j] = 0;
                count--;
            } else if (characterIconsOnCSS[j] == 0xFF) {
                avail[j] = 0;
                count--;
            } else if (characterStaticIndexes[characterIconsOnCSS[j]]._4 == 0) {
                avail[j] = 0;
                count--;
            } else {
                for (p = 0; p < 4; p++) {
                    if (charSelectStruct.cursorPos[p] == j &&
                        (charSelectStruct.cursorTimer[p] != 0 || excludeAllCursors)) {
                        avail[j] = 0;
                        count--;
                        break;
                    }
                }
            }
        }

        for (i = 0; i < 4; i++) {
            if (requests[i] == -3) {
                r = rand() % count;
                for (j = 0; j < CHAR_SELECT_GRID_SLOTS; j++) {
                    if (avail[j] != 0) {
                        if (r == 0) {
                            charSelectStruct.cursorPos[i] = j;
#if VERSION >= VERSION_US
                            charSelectStruct.cursorTimer[i] = 3;
#endif
                            avail[j] = 0;
                            count--;
                            break;
                        }
                        r--;
                    }
                }
            }
        }
    }

    if (cursor0 <= -2 || cursor1 <= -2 || cursor2 <= -2 || cursor3 <= -2) {
        for (j = 0, count = CHAR_SELECT_GRID_SLOTS; j < CHAR_SELECT_GRID_SLOTS; j++) {
            avail[j] = -1;
            if (charSelectStruct.slotUnavailable[j] != 0) {
                avail[j] = 0;
                count--;
            } else if (charSelectStruct.slotTeam[j] >= 0) {
                avail[j] = 0;
                count--;
            } else if (characterIconsOnCSS[j] == 0xFF) {
                avail[j] = 5;
                count--;
            } else {
                for (p = 0; p < 4; p++) {
                    if (charSelectStruct.cursorPos[p] == j && charSelectStruct.cursorTimer[p] != 0) {
                        avail[j] = p + 1;
                        count--;
                        break;
                    }
                }
            }
        }

        for (i = 0; i < 4; i++) {
            if (requests[i] == -2) {
                r = rand() % count;
                for (j = 0; j < CHAR_SELECT_GRID_SLOTS; j++) {
                    if (avail[j] < 0) {
                        if (r == 0) {
                            charSelectStruct.cursorPos[i] = j;
                            count--;
                            break;
                        }
                        r--;
                    }
                }
            }
        }
    }
}

void addOrRemoveCharacterToTeam(int team, int charID, BOOL add) {
    int i;
    int id = characterStaticIndexes[charID].trackerIdx;

    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        if (characterIconsOnCSS[i] == id) {
            if (add) {
                charSelectStruct.slotTeam[i] = team;
            } else {
                charSelectStruct.slotTeam[i] = -1;
            }
            return;
        }
    }
}

s32 charGrid_moveCursor(s32 player, u16 held, u16 pressed, u16 repeat, s32 solo) {
    s32 taken[CHAR_SELECT_GRID_SLOTS];
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    s32 r;
    s32 col;
    s16 slot;

    count = CHAR_SELECT_GRID_SLOTS;
    charSelectStruct.cursorTimer[player] = 3;
    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        taken[i] = -1;
        if (charSelectStruct.slotUnavailable[i] != 0 && charSelectStruct.randomTimer[player] >= 0) {
            count--;
            taken[i] = 0;
        } else if (charSelectStruct.slotTeam[i] >= 0 && charSelectStruct.randomTimer[player] >= 0) {
            count--;
            taken[i] = 0;
        } else if (characterIconsOnCSS[i] == (u8)CHAR_ID_NONE) {
            count--;
            taken[i] = 5;
        } else if (solo != 1) {
            for (j = 0; j < 4; j++) {
                if (j != player && charSelectStruct.cursorPos[j] == i && charSelectStruct.cursorTimer[j] != 0) {
                    count--;
                    taken[i] = j + 1;
                    break;
                }
            }
        }
    }
    if (charSelectStruct.randomTimer[player] >= 0) {
        charSelectStruct.randomTimer[player]--;
        if (charSelectStruct.randomTimer[player] & 1) {
            r = rand() % count;
            for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
                if (taken[i] < 0) {
                    if (r == 0) {
                        charSelectStruct.cursorPos[player] = i;
                        break;
                    }
                    r--;
                }
            }
        }
    } else if ((pressed & INPUT_TRIGGER_R) && charSelectStruct.randomTimer[player] == -1) {
        charSelectStruct.randomTimer[player] = 30;
    } else if (repeat & INPUT_BUTTON_RIGHT) {
        col = charSelectStruct.cursorPos[player] % 12;
        j = charSelectStruct.cursorPos[player] / 12 * 12;
        for (i = 0; i < 12; i++) {
            col++;
            if (col >= 12) {
                col = 0;
            }
            if (taken[col + j] < 0) {
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
                break;
            }
        }
        charSelectStruct.cursorPos[player] = col + j;
    } else if (repeat & INPUT_BUTTON_LEFT) {
        col = charSelectStruct.cursorPos[player] % 12;
        j = charSelectStruct.cursorPos[player] / 12 * 12;
        for (i = 0; i < 12; i++) {
            col--;
            if (col < 0) {
                col = 11;
            }
            if (taken[col + j] < 0) {
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
                break;
            }
        }
        charSelectStruct.cursorPos[player] = col + j;
    } else if (repeat & INPUT_BUTTON_DOWN) {
        j = (charSelectStruct.cursorPos[player] / 12 + 1) % 3;
        col = charSelectStruct.cursorPos[player] % 12;
        for (k = 0; k < 12; k++) {
            if (taken[j * 12 + lbl_800FDEB8[col][k]] < 0) {
                break;
            }
        }
        if (k < 12) {
            charSelectStruct.cursorPos[player] = j * 12 + lbl_800FDEB8[col][k];
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
        }
    } else if (repeat & INPUT_BUTTON_UP) {
        j = charSelectStruct.cursorPos[player] / 12;
        col = charSelectStruct.cursorPos[player] % 12;
        if (--j < 0) {
            j = 2;
        }
        for (k = 0; k < 12; k++) {
            if (taken[j * 12 + lbl_800FDEB8[col][k]] < 0) {
                break;
            }
        }
        if (k < 12) {
            charSelectStruct.cursorPos[player] = j * 12 + lbl_800FDEB8[col][k];
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
        }
    }
    slot = charSelectStruct.cursorPos[player];
    if (charSelectStruct.slotTeam[slot] >= 0) {
        return CHAR_ID_NONE;
    }
    if (charSelectStruct.slotUnavailable[slot] != 0) {
        return CHAR_ID_NONE;
    }
    charSelectStruct.selectedCharID[player] = characterIconsOnCSS[slot];
    if (pressed & INPUT_TRIGGER_L) {
        for (i = 0; i < 9; i++) {
            if (charSelectStruct.selectedCharID[player] == variantCharIDs[i][0]) {
                charSelectStruct.variantIndex[i]++;
                if (charSelectStruct.variantIndex[i] >= 5) {
                    charSelectStruct.variantIndex[i] = 0;
                } else if (variantCharIDs[i][charSelectStruct.variantIndex[i]] == (u8)CHAR_ID_NONE) {
                    charSelectStruct.variantIndex[i] = 0;
                }
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, SND_STUDIO_DEFAULT);
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (charSelectStruct.selectedCharID[player] == variantCharIDs[i][0]) {
            charSelectStruct.selectedCharID[player] = variantCharIDs[i][charSelectStruct.variantIndex[i]];
        }
    }
    return charSelectStruct.selectedCharID[player];
}

s32 fn_80050F78(s32 arg) {
    if (CHAR_SELECT_BYTE(0x7C) == 0) {
        if (arg == 2) {
            CHAR_SELECT_BYTE(0x7C) = 4;
            CHAR_SELECT_BYTE(0x90) = 1;
        } else if (arg != 0) {
            CHAR_SELECT_BYTE(0x7C) = 3;
        } else {
            CHAR_SELECT_BYTE(0x7C) = 1;
        }
    }

    if (CHAR_SELECT_BYTE(0x7C) == 2) {
        CHAR_SELECT_BYTE(0x7C) = 0;
        return TRUE;
    }
    return FALSE;
}

/* File_0x80050fe8 viewed charSelectStruct as s8[0x94]. */
#define charSelectStruct (*(s8(*)[0x94])&charSelectStruct)

void css_initValues(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s8 *state;
    s32 i;

    charSelectStruct[0x91] = a5;

    for (i = 0; i < 0x24; i++) {
        charSelectStruct[0x4C + i] = 0;
    }

    if (a5 != 0) {
        for (i = 0; i < 0x24; i++) {
            if (characterIconsOnCSS[i] != 0xFF && !isCharacterUnlocked(characterIconsOnCSS[i])) {
                charSelectStruct[0x4C + i] = 1;
            }
        }
    }

    state = charSelectStruct;
    for (i = 0; i < 4; i++) {
        state[0x78 + i] = 0;
        *(s16 *)&state[0x18 + i * 2] = -1;
        state[0x74 + i] = 0;
        if (a4 != 0) {
            state[0x7F + i] = -1;
        } else {
            state[0x7F + i] = -2;
        }
    }

    for (i = 0; i < 9; i++) {
        state[0x83 + i] = 0;
    }

    if (a0 != 0) {
        ((s16 *)&charSelectStruct[0x18])[0] = 0;
        if (a0 == 2) {
            charSelectStruct[0x74] = 1;
        }
    }
    if (a1 != 0) {
        ((s16 *)&charSelectStruct[0x18])[1] = 1;
        if (a1 == 2) {
            charSelectStruct[0x75] = 1;
        }
    }
    if (a2 != 0) {
        ((s16 *)&charSelectStruct[0x18])[2] = 3;
        if (a2 == 2) {
            charSelectStruct[0x76] = 1;
        }
    }
    if (a3 != 0) {
        ((s16 *)&charSelectStruct[0x18])[3] = 4;
        if (a3 == 2) {
            charSelectStruct[0x77] = 1;
        }
    }

    for (i = 0; i < 4; i++) {
        if (*(s16 *)(state + 0x18 + i * 2) >= 0) {
            *(s16 *)(state + 0x20 + i * 2) = characterIconsOnCSS[*(s16 *)(state + 0x18 + i * 2)];
        }
    }

    for (i = 0; i < 0x24; i++) {
        state[0x28 + i] = -1;
    }
}

#undef charSelectStruct

void fn_8005138C(void) {
    DrawingSceneStruct *item;
    s32 i;
    s32 k;
    s32 frame;

    item = currentDrawingItem;
    CHAR_SELECT_BYTE(0x92) = 0;
    frame = CSS_CAPTAIN_RECORD(2)->frame >> 16;

    if (CSS_CAPTAIN_SCENE_PHASE == 0) {
        if (frame >= 20) {
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_STOP;
            CSS_CAPTAIN_SCENE_PHASE = 1;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == 1) {
        CHAR_SELECT_BYTE(0x92) = 1;
        if (CHAR_SELECT_BYTE(0x7C) == 3) {
            goto remove;
        }
        if (CHAR_SELECT_BYTE(0x7C) == 1) {
            CSS_CAPTAIN_RECORD(2)->elementIndex = 0x13;
            CSS_CAPTAIN_RECORD(2)->frame = 20 << 16;
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_FORWARD;
            CSS_CAPTAIN_SCENE_PHASE = 2;
        } else if (CHAR_SELECT_BYTE(0x7C) == 4) {
            CSS_CAPTAIN_RECORD(2)->elementIndex = 0x14;
            CSS_CAPTAIN_RECORD(2)->frame = 20 << 16;
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_SCENE_PHASE = 3;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == 2) {
        if (frame <= 0) {
            goto remove;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == 3) {
        if ((CSS_CAPTAIN_RECORD(1)->frame >> 16) >= 50) {
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_STOP;
        }
        if ((CSS_CAPTAIN_RECORD(2)->frame >> 16) == 0) {
            CHAR_SELECT_BYTE(0x7C) = 2;
        }
        if (CHAR_SELECT_BYTE(0x8E) != 0) {
            goto remove;
        }
    }

    if (CSS_CAPTAIN_SCENE_PHASE != 3) {
        for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
            s32 rec47 = i + 47;
            s32 rec3 = i + 3;
            s32 rec119 = i + 119;
            if (characterIconsOnCSS[i] == 0xFF) {
                continue;
            }
            if (CSS_CAPTAIN_SCENE_PHASE == 0) {
                if ((CSS_CAPTAIN_RECORD(rec47)->frame >> 16) >= 5) {
                    CSS_CAPTAIN_RECORD(rec47)->playMode = UI_PLAY_STOP;
                }
            } else if (charSelectStruct.slotTeam[i] >= 0) {
                CSS_CAPTAIN_RECORD(rec47)->playMode = UI_PLAY_FORWARD;
                CSS_CAPTAIN_RECORD(rec3)->playMode = UI_PLAY_FORWARD;
                CSS_CAPTAIN_RECORD(rec119)->flags |= UI_FLAG_VISIBLE;
                if ((CSS_CAPTAIN_RECORD(rec119)->frame >> 16) <= 12) {
                    CSS_CAPTAIN_RECORD(rec119)->frame = 12 << 16;
                    CSS_CAPTAIN_RECORD(rec119)->playMode = UI_PLAY_FORWARD;
                    for (k = 0; k < 4; k++) {
                        if (charSelectStruct.cursorTimer[k] != 0 && charSelectStruct.cursorPos[k] == i) {
                            CSS_SCENE_RECORD_AT(k, 155)->frame = 0;
                        }
                    }
                }
                if (CHAR_SELECT_BYTE(0x74 + charSelectStruct.slotTeam[i]) != 0) {
                    load_Icon(item, rec119, 1, 0x1A, (s8)charSelectStruct.slotTeam[i] + 4);
                } else {
                    load_Icon(item, rec119, 1, 0x1A, charSelectStruct.slotTeam[i]);
                }
            } else {
                if ((CSS_CAPTAIN_RECORD(rec119)->frame >> 16) > 12) {
                    CSS_CAPTAIN_RECORD(rec119)->playMode = UI_PLAY_BACKWARD;
                } else {
                    CSS_CAPTAIN_RECORD(rec119)->flags &= ~UI_FLAG_VISIBLE;
                }
                for (k = 0; k < 4; k++) {
                    if (charSelectStruct.cursorTimer[k] != 0 && charSelectStruct.cursorPos[k] == i) {
                        if ((CSS_CAPTAIN_RECORD(rec47)->frame >> 16) < 15) {
                            CSS_CAPTAIN_RECORD(rec47)->playMode = UI_PLAY_FORWARD;
                        } else if ((CSS_CAPTAIN_RECORD(rec47)->frame >> 16) > 15) {
                            CSS_CAPTAIN_RECORD(rec47)->playMode = UI_PLAY_BACKWARD;
                        } else {
                            CSS_CAPTAIN_RECORD(rec47)->playMode = UI_PLAY_STOP;
                        }
                        if ((CSS_CAPTAIN_RECORD(rec3)->frame >> 16) < 10) {
                            CSS_CAPTAIN_RECORD(rec3)->playMode = UI_PLAY_FORWARD;
                        } else {
                            CSS_CAPTAIN_RECORD(rec3)->playMode = UI_PLAY_STOP;
                        }
                        CSS_CAPTAIN_RECORD(rec3)->rgba = 0xFFFFFF00 | (CSS_CAPTAIN_RECORD(rec3)->rgba & 0xFF);
                        break;
                    }
                }
                if (k >= 4) {
                    if ((CSS_CAPTAIN_RECORD(rec47)->frame >> 16) > 5) {
                        CSS_CAPTAIN_RECORD(rec47)->playMode = UI_PLAY_BACKWARD;
                    } else {
                        CSS_CAPTAIN_RECORD(rec47)->playMode = UI_PLAY_STOP;
                    }
                    if ((CSS_CAPTAIN_RECORD(rec3)->frame >> 16) != 0) {
                        CSS_CAPTAIN_RECORD(rec3)->playMode = UI_PLAY_BACKWARD;
                    } else {
                        CSS_CAPTAIN_RECORD(rec3)->playMode = UI_PLAY_STOP;
                    }
                }
            }
        }
    } else {
        for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
            if ((CSS_CAPTAIN_RECORD(i + 47)->frame >> 16) <= 5) {
                CSS_CAPTAIN_RECORD(i + 47)->playMode = UI_PLAY_STOP;
            }
        }
    }

    for (i = 0; i < 4; i++) {
        if (CHAR_SELECT_BYTE(0x78 + i) != 0 && CSS_CAPTAIN_SCENE_PHASE <= 1) {
            if (CHAR_SELECT_BYTE(0x74 + i) != 0) {
                load_Icon(item, 155 + i, 1, 0x1A, i + 4);
            } else {
                load_Icon(item, 155 + i, 1, 0x1A, i);
            }
            CSS_SCENE_RECORD_AT(i, 43)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 39)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 155)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 43)->anchorSub = lbl_800FDE60[charSelectStruct.cursorPos[i]];
            CSS_SCENE_RECORD_AT(i, 39)->anchorSub = lbl_800FDE60[charSelectStruct.cursorPos[i]];
            CSS_SCENE_RECORD_AT(i, 155)->anchorSub = lbl_800FDE60[charSelectStruct.cursorPos[i]];
            if ((CSS_SCENE_RECORD_AT(i, 155)->frame >> 16) < 12) {
                CSS_SCENE_RECORD_AT(i, 155)->playMode = UI_PLAY_FORWARD;
            } else {
                CSS_SCENE_RECORD_AT(i, 155)->playMode = UI_PLAY_STOP;
                CSS_SCENE_RECORD_AT(i, 155)->frame = 12 << 16;
            }
        } else {
            CSS_SCENE_RECORD_AT(i, 43)->flags &= ~UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 39)->flags &= ~UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 155)->flags &= ~UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 155)->frame = 0;
        }
    }

    for (i = 0; i < 4; i++) {
        if (CHAR_SELECT_BYTE(0x78 + i) != 0) {
            CHAR_SELECT_BYTE(0x78 + i)--;
        }
    }
    return;

remove:
    CHAR_SELECT_BYTE(0x8F) = 0;
    CHAR_SELECT_BYTE(0x7C) = 2;
    removeGraphicsElementFromScene(item);
    removeCurrentDrawingItem();
}

void fn_80051D00(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s32 i;
    s32 j;
    s32 icon;
    s8 team;

    if (charSelectStruct._8E == 1) {
        return;
    }

    addGraphicsElementToScene(item, lbl_800FCA60);
    if (charSelectStruct._8F == 1) {
        CSS_CAPTAIN_RECORD(2)->elementIndex = 0x14;
    }
    CSS_CAPTAIN_RECORD(1)->frame = 50 << 16;

    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        if (characterIconsOnCSS[i] == (u8)CHAR_ID_NONE) {
            CSS_SCENE_RECORD_AT(47, i)->flags &= ~UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(3, i)->flags &= ~UI_FLAG_VISIBLE;
        } else {
            icon = characterIconsOnCSS[i];
            if (charSelectStruct.slotUnavailable[i] != 0) {
                icon = 0x36;
            }
            load_Icon(item, 47 + i, 1, 0x19, icon);
            CSS_SCENE_RECORD_AT(47, i)->anchorSub = lbl_800FDE60[i];
            if (charSelectStruct._8F == 1) {
                for (j = 0; j < 12; j++) {
                    if (lbl_800E854C[j] == icon) {
                        CSS_SCENE_RECORD_AT(47, i)->frame = 5 << 16;
                        CSS_SCENE_RECORD_AT(47, i)->playMode = 0;
                        break;
                    }
                }
            }
            if (icon < NUM_CHOOSABLE_CHARACTERS) {
                if (g_d_GameSettings.exhibitionMatchInd == 0) {
                    if (g_Challenge.charIsSuperstar[icon] != 0) {
                        CSS_SCENE_RECORD_AT(83, i)->flags |= UI_FLAG_VISIBLE;
                    }
                } else if (superstarUnlocked[icon] != 0) {
                    CSS_SCENE_RECORD_AT(83, i)->flags |= UI_FLAG_VISIBLE;
                }
            }
        }
        CSS_SCENE_RECORD_AT(119, i)->flags &= ~UI_FLAG_VISIBLE;
        CSS_SCENE_RECORD_AT(119, i)->anchorSub = lbl_800FDE60[i];
        if (charSelectStruct.slotTeam[i] >= 0) {
            CSS_SCENE_RECORD_AT(47, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(47, i)->playMode = 0;
            CSS_SCENE_RECORD_AT(3, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(3, i)->playMode = 0;
            CSS_SCENE_RECORD_AT(119, i)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(119, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(119, i)->playMode = 0;
            team = charSelectStruct.slotTeam[i];
            if (charSelectStruct.markerVariant[team] != 0) {
                load_Icon(item, 119 + i, 1, 0x1A, team + 4);
            } else {
                load_Icon(item, 119 + i, 1, 0x1A, team);
            }
        }
    }

    for (i = 0; i < 4; i++) {
        CSS_SCENE_RECORD_AT(43, i)->frame = i << 16;
        if (charSelectStruct.markerVariant[i] != 0) {
            load_Icon(item, 155 + i, 1, 0x1A, i + 4);
        } else {
            load_Icon(item, 155 + i, 1, 0x1A, i);
        }
    }

    CHAR_SELECT_BYTE(0x7C) = 0;
    CHAR_SELECT_BYTE(0x92) = 0;
    CSS_CAPTAIN_SCENE_PHASE = 0;
    currentDrawingItem->func = fn_8005138C;
}

void fn_80052188(void) {
    CHAR_SELECT_BYTE(0x8E) = 0;
    CHAR_SELECT_BYTE(0x8F) = 0;
    CHAR_SELECT_BYTE(0x90) = 0;
    CHAR_SELECT_BYTE(0x7C) = 0;
    CHAR_SELECT_BYTE(0x7D) = 0;
    CHAR_SELECT_BYTE(0x7E) = 0;
}
