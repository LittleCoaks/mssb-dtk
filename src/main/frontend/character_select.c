#include "main/frontend/File_0x8004ca6c.h"
#include "menus/system/menu_sounds.h"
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
#include "main/sound/File_0x80021410.h"

// 0x8004C9FC-0x80052188: the character-select (CSS) translation unit, one unit by
// its .data/.sdata order (docs/splits.md, 2026-11-21): the former
// File_0x8004ca6c ... File_0x80050fe8 sources in address order, plus unowned
// functions that have no C yet.

MessageBoxState messageBox;
CharSelectState charSelectStruct;
extern u8 captainCharIDs[NUM_CAPTAINS];
s32 getUIPartColor(void *scene, s32 a, s32 b, s32 c);

UIRecordDescriptor charGridUIRecords[160] = {
    { 0, 6, { 0.0f, 0.0f }, 0xFFFFFFFF, 2, 7, UI_NO_PARENT, 9, 0.0f, 0, 1, 0 },
    { 0, 15, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 9, 0.0f, 0, 1, 0 },
    { 0, 19, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 9, 0.0f, 0, 1, 0 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 35 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 32 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 29 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 26 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 23 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 20 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 17 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 14 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 11 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 8 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 5 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 2 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 34 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 31 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 28 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 25 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 22 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 19 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 16 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 13 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 10 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 7 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 4 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 1 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 33 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 30 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 27 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 24 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 21 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 18 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 15 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 12 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 9 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 6 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 3 },
    { 0, 17, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 23, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 23, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 23, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 23, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 22, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 22, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 22, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 22, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 35 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 32 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 29 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 26 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 23 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 20 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 17 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 14 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 11 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 8 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 5 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 2 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 34 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 31 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 28 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 25 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 22 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 19 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 16 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 13 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 10 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 7 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 4 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 1 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 33 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 30 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 27 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 24 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 21 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 18 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 15 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 12 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 9 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 6 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 3 },
    { 0, 18, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 35 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 32 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 29 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 26 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 23 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 20 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 17 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 14 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 11 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 8 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 5 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 2 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 34 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 31 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 28 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 25 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 22 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 19 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 16 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 13 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 10 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 7 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 4 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 1 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 33 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 30 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 27 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 24 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 21 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 18 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 15 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 12 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 9 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 6 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 3 },
    { 0, 24, { 0.0f, 0.0f }, 0xFFFFFFFF, 3, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 21, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};
u8 charGridAnchors[CHAR_SELECT_GRID_SLOTS] = {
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
u8 charGridNearestColumns[CHAR_SELECT_GRID_COLUMNS][CHAR_SELECT_GRID_COLUMNS] = {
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
UIRecordDescriptor captainGridUIRecords[52] = {
    { 0, 6, { 0.0f, 0.0f }, 0xFFFFFFFF, 2, 6, UI_NO_PARENT, 9, 0.0f, 0, 1, 0 },
    { 0, 15, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, UI_NO_PARENT, 9, 0.0f, 0, 1, 0 },
    { 0, 9, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, UI_NO_PARENT, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 14, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 14, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 14, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 14, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 13, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 13, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 13, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 13, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 6, 2, 9, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};
u8 captainGridAnchors[NUM_CAPTAINS] = {
    11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0,
};
u8 mapCaptainCursorPositionToCharID[NUM_CAPTAINS] = {
    0x00, 0x01, 0x04, 0x06, 0x02, 0x09, 0x05, 0x11, 0x0B, 0x03, 0x0A, 0x13,
};
u8 captainGridNearestColumns[CAPTAINS_PER_PAGE][CAPTAINS_PER_PAGE] = {
    { 0, 1, 2, 3, 4, 5 },
    { 1, 0, 2, 3, 4, 5 },
    { 2, 1, 3, 0, 4, 5 },
    { 3, 2, 4, 1, 5, 0 },
    { 4, 3, 5, 2, 1, 0 },
    { 5, 4, 3, 2, 1, 0 },
};
UIRecordDescriptor challengeCaptainGridUIRecords[25] = {
    { 0, 6, { 0.0f, 0.0f }, 0xFFFFFFFF, 2, 6, UI_NO_PARENT, 9, 0.0f, 0, 1, 0 },
    { 0, 16, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 9, 0.0f, 0, 1, 0 },
    { 0, 9, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 7, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 14, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 13, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 8, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 6, 2, 9, 0.0f, 0, 1, 0 },
    { 0, 12, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 7, 2, 9, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};
u8 challengeCaptainGridAnchors[NUM_CAPTAINS] = {
    4, 3, 2, 1, 0, 0,
    5, 4, 3, 2, 1, 0,
};
u8 challengeCaptainCharIDArray[NUM_CAPTAINS] = {
    0x00, 0x04, 0x0A, 0x06, 0x02, 0x36,
    0x00, 0x04, 0x0A, 0x06, 0x02, 0x09,
};
u8 variantCharIDs[CSS_VARIANT_GROUPS][CSS_VARIANTS_PER_GROUP] = {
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
UIRecordDescriptor messageBoxUIRecords[10] = {
    { 0, US_JP(209, 207), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(223, 220), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 195, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(226, 223), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(202, 201), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(204, 203), { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 1, 1, 0.0f, 0, 1, 0 },
    { 0, US_JP(211, 209), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 2, UI_NO_PARENT, 1, 0.0f, 0, 1, 0 },
    { 0, 188, { 0.0f, 0.0f }, 0xFFFFFFFF, 1, 2, 6, 1, 0.0f, 0, 1, 0 },
    { 1, US_JP(212, 210), { 0.0f, 0.0f }, 0xFFFFFFFF, 0, 2, 1, 1, 0.0f, 0, 1, 0 },
    { UI_DESC_END },
};
#if VERSION >= VERSION_US
u16 messageBoxLayoutElements[11][3] = {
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
u8 messageBoxLayoutAnchors[11 * 2] = {
    2, 3, 0, 1, 2, 3, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
};
#else
u16 messageBoxLayoutElements[10][3] = {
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
u8 messageBoxLayoutAnchors[10 * 2] = {
    2, 3, 0, 1, 2, 3, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
};
#endif

u16 challengeCaptainGridElements[2] = { 0xB, 0xA };
#if VERSION >= VERSION_US
s32 messageBoxAutoConfirmTimer = -1;
s32 messageBoxAutoConfirmFrames = -1;

void messageBox_resetAutoConfirm(void) {
    messageBoxAutoConfirmTimer = messageBoxAutoConfirmFrames;
}

void messageBox_setAutoConfirm(s32 frames) {
    messageBoxAutoConfirmFrames = frames;
    messageBoxAutoConfirmTimer = frames;
}
#endif

void messageBox_setText(s32 bankIndex, s32 stringIndex) {
    text_setPtrToWhereCharsAreStored(messageBox.textChannel, bankIndex, stringIndex);
}

void messageBox_setSubstrings(s16 text0, s16 text1, s16 text2, s16 text3) {
    messageBox.hasSubstrings = 1;
    messageBox.substrings[0] = text0;
    messageBox.substrings[1] = text1;
    messageBox.substrings[2] = text2;
    messageBox.substrings[3] = text3;
}

int messageBox_handleInput(u16 input) {
    if (messageBox.state == MESSAGE_BOX_STATE_CLOSED) {
        if (messageBox.cursor == 0) {
            return MESSAGE_BOX_INPUT_CLOSED_FIRST;
        }
        return MESSAGE_BOX_INPUT_CLOSED_SECOND;
    }
    if (messageBox.state == MESSAGE_BOX_STATE_WAIT_INPUT) {
#if VERSION >= VERSION_US
        int quiet;

        if (input != 0) {
            messageBoxAutoConfirmTimer = messageBoxAutoConfirmFrames;
        }
        if (messageBoxAutoConfirmTimer > 0) {
            messageBoxAutoConfirmTimer--;
        }
        quiet = messageBoxAutoConfirmTimer == 0;
        if (quiet) {
            input |= INPUT_BUTTON_A;
        }
        if (input & INPUT_BUTTON_A) {
            if (!quiet) {
                sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
            }
            if (messageBox.cursor == 0) {
                return MESSAGE_BOX_INPUT_PICK_FIRST;
            }
            return MESSAGE_BOX_INPUT_PICK_SECOND;
        }
#else
        if (input & INPUT_BUTTON_A) {
            sndFXStartEx(MENU_SFX_CONFIRM, menuFxVolumes[1], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
            return messageBox.cursor == 0 ? 1 : 2;
        }
#endif
        if (input & INPUT_BUTTON_B) {
            sndFXStartEx(MENU_SFX_CANCEL, menuFxVolumes[2], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
            if (messageBox.cursor == 0) {
                messageBox.cursor = 1;
            } else {
                return MESSAGE_BOX_INPUT_PICK_SECOND;
            }
        } else if ((input & INPUT_BUTTON_LEFT) && messageBox.cursor == 1) {
            messageBox.cursor = 0;
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
        } else if (input & INPUT_BUTTON_RIGHT) {
            if (messageBox.cursor == 0) {
                messageBox.cursor = 1;
                sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
            }
        }
    }
    return MESSAGE_BOX_INPUT_NONE;
}

void messageBox_forceClosed(void) {
    messageBox.state = MESSAGE_BOX_STATE_CLOSED;
}

void messageBox_close(void) {
    if (messageBox.state != MESSAGE_BOX_STATE_CLOSED) {
        messageBox.state = MESSAGE_BOX_STATE_CLOSING;
    }
}

void messageBox_open(u8 layout, u8 hasBackground, u8 cursor, int textBank, u16 textIndex) {
    int i;

    if (messageBox.isOpen != 0) {
        return;
    }
    messageBox.layout = layout;
    messageBox.cursor = cursor;
    messageBox.state = MESSAGE_BOX_STATE_SETUP;
    messageBox.hasBackground = hasBackground;
#if VERSION >= VERSION_US
    messageBox.altChoiceElement = 0;
#endif
    for (i = 0; i < 4; i++) {
        messageBox.values[i] = 0;
        messageBox.substrings[i] = -1;
    }
    messageBox.hasValues = 0;
    messageBox.hasSubstrings = 0;
    if (textBank >= 0) {
        messageBox.textBank = textBank;
        messageBox.textIndex = textIndex;
    } else {
        messageBox.textBank = -1;
    }
}

#define CSS_TEXT_SCENE_RECORD(n) ((UIRecord *)graphicsRelatedArray[((MenuScene *)item)->firstHandle + (n)].object)
/* Record `base + off` of the scene, with the index added in that order. */
#define CSS_SCENE_RECORD_AT(base, off) ((UIRecord *)graphicsRelatedArray[((MenuScene *)item)->firstHandle + (base) + (off)].object)

void messageBox_draw(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    int flags;
    s32 frame;

    if (messageBox.state == MESSAGE_BOX_STATE_SETUP) {
        messageBox.state = MESSAGE_BOX_STATE_OPENING;
        if (messageBox.textBank >= 0) {
            u16 block;

            messageBox.textChannel = text_initializeNewChannel((UnkText988Arg *)item, 8, messageBoxLayoutElements[messageBox.layout][2],
                                                           messageBox.textBank, messageBox.textIndex, 0);
            block = messageBox.textChannel;
            screenTextArray.blocks[block].justify = 1;
            screenTextArray.blocks[block].verticalAlign = 1;
            if (messageBox.hasValues != 0) {
                ((void (*)(s32, s16, s16, s16, s16))text_setInsertedValues)(
                    block, messageBox.values[0], messageBox.values[1], messageBox.values[2], messageBox.values[3]);
            }
            if (messageBox.hasSubstrings != 0) {
                text_setSubstringIndices(messageBox.textChannel, messageBox.substrings[0], messageBox.substrings[1],
                                         messageBox.substrings[2], messageBox.substrings[3]);
            }
        }
    } else if (messageBox.state == MESSAGE_BOX_STATE_OPENING) {
        flags = 0;
        if (messageBox.layout == 7 || US_JP(messageBox.layout == 8, FALSE) || messageBox.layout == US_JP(10, 9)) {
            frame = CSS_TEXT_SCENE_RECORD(1)->frame >> 16;
            if (frame >= 3) {
                flags |= 1;
            }
        } else {
            frame = CSS_TEXT_SCENE_RECORD(3)->frame >> 16;
            if (messageBox.cursor == 0) {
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
            messageBox.state = MESSAGE_BOX_STATE_WAIT_INPUT;
        }
    } else if (messageBox.state == MESSAGE_BOX_STATE_WAIT_INPUT) {
        if (messageBox.layout != 7 && US_JP(messageBox.layout != 8, TRUE) && messageBox.layout != US_JP(10, 9)) {
            frame = CSS_TEXT_SCENE_RECORD(3)->frame >> 16;
            if (messageBox.cursor == 0) {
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
    } else if (messageBox.state == MESSAGE_BOX_STATE_CLOSING) {
        if (messageBox.hasBackground != 0) {
            CSS_TEXT_SCENE_RECORD(0)->playMode = UI_PLAY_BACKWARD;
        }
        CSS_TEXT_SCENE_RECORD(1)->playMode = UI_PLAY_BACKWARD;
        if (messageBox.layout == 7 || US_JP(messageBox.layout == 8, FALSE) || messageBox.layout == US_JP(10, 9) ||
            messageBox.layout == US_JP(9, 8)) {
            flags = 0;
            frame = CSS_TEXT_SCENE_RECORD(1)->frame >> 16;
            if (frame <= 0) {
                flags |= 1;
            }
        } else {
            flags = 0;
            frame = CSS_TEXT_SCENE_RECORD(3)->frame >> 16;
            if (messageBox.cursor == 0) {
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
    } else if (messageBox.state == MESSAGE_BOX_STATE_CLOSED) {
        goto remove;
    }

    if (messageBox.waitingStyle != 0) {
        CSS_TEXT_SCENE_RECORD(6)->flags |= UI_FLAG_VISIBLE;
        CSS_TEXT_SCENE_RECORD(6)->playMode = UI_PLAY_FORWARD;
    } else {
        CSS_TEXT_SCENE_RECORD(6)->flags &= ~UI_FLAG_VISIBLE;
    }
    return;

remove:
    if (messageBox.textBank >= 0) {
        text_freeBlock(messageBox.textChannel);
        detachSceneText(item);
    }
    messageBox.state = MESSAGE_BOX_STATE_CLOSED;
    messageBox.isOpen = 0;
    removeGraphicsElementFromScene(item);
    removeCurrentDrawingItem();
    g_System.resetAllowed = 1;
}

#define CSS_TEXT_LAYOUT_ELEMENTS messageBoxLayoutElements
#define CSS_TEXT_LAYOUT_ANCHORS  messageBoxLayoutAnchors

void messageBox_init(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    if (messageBox.isOpen != 0) {
        removeCurrentDrawingItem();
        return;
    }

    messageBox.isOpen = 1;
    addGraphicsElementToScene(item, messageBoxUIRecords);
    if (messageBox.hasBackground == 0) {
        CSS_TEXT_SCENE_RECORD(0)->flags &= ~UI_FLAG_VISIBLE;
    }

    CSS_TEXT_SCENE_RECORD(1)->elementIndex = CSS_TEXT_LAYOUT_ELEMENTS[messageBox.layout][0];
    CSS_TEXT_SCENE_RECORD(2)->elementIndex = CSS_TEXT_LAYOUT_ELEMENTS[messageBox.layout][1];
    CSS_TEXT_SCENE_RECORD(8)->frame = CSS_TEXT_LAYOUT_ELEMENTS[messageBox.layout][2] << 16;
    CSS_TEXT_SCENE_RECORD(2)->anchorSub = CSS_TEXT_LAYOUT_ANCHORS[messageBox.layout * 2];
    CSS_TEXT_SCENE_RECORD(3)->anchorSub = CSS_TEXT_LAYOUT_ANCHORS[messageBox.layout * 2 + 1];
    CSS_TEXT_SCENE_RECORD(8)->anchorSub = CSS_TEXT_LAYOUT_ANCHORS[messageBox.layout * 2];

#if VERSION >= VERSION_US
    if (messageBox.altChoiceElement == 1) {
        CSS_TEXT_SCENE_RECORD(3)->elementIndex = 0xE3;
    }
#endif
#if VERSION >= VERSION_EU
    if (messageBox.altChoiceElement == 2) {
        CSS_TEXT_SCENE_RECORD(3)->elementIndex = 0xE4;
    }
#endif
    if (messageBox.cursor == 1) {
        CSS_TEXT_SCENE_RECORD(3)->frame = 15 << 16;
        CSS_TEXT_SCENE_RECORD(3)->playMode = 4;
    }
    if (messageBox.layout == 7 || messageBox.layout == US_JP(10, 9)) {
        CSS_TEXT_SCENE_RECORD(3)->flags &= ~UI_FLAG_VISIBLE;
    }

    if (messageBox.layout != US_JP(9, 8)) {
        CSS_TEXT_SCENE_RECORD(4)->flags &= ~UI_FLAG_VISIBLE;
        CSS_TEXT_SCENE_RECORD(5)->flags &= ~UI_FLAG_VISIBLE;
    } else {
        overrideUIPartTexture(item, 4, 1, US_JP(0xCD, 0xCC), messageBox.cursor);
        CSS_TEXT_SCENE_RECORD(3)->flags &= ~UI_FLAG_VISIBLE;
    }

    if (messageBox.layout != US_JP(10, 9)) {
        CSS_TEXT_SCENE_RECORD(6)->flags &= ~UI_FLAG_VISIBLE;
        messageBox.waitingStyle = 0;
    } else {
        messageBox.waitingStyle = 1;
    }

    if (messageBox.waitingStyle != 0) {
        sndFXStartEx(0x1C2, menuFxVolumes[11], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
    } else if (messageBox.layout == 0 || (u8)(messageBox.layout - 1) <= 4 ||
               messageBox.layout == 6) {
        sndFXStartEx(MENU_SFX_OPEN, menuFxVolumes[8], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
    }

    ((u16 *)((u8 *)item + 0x18))[0] = 0;
    ((u16 *)((u8 *)item + 0x18))[1] = 0;
    currentDrawingItem->func = messageBox_draw;
}


void challengeCaptainGrid_setCursor(s32 isCharID, s32 value) {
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
                ids = challengeCaptainCharIDArray + charSelectStruct.captainPage * CAPTAINS_PER_PAGE;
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

void challengeCaptainGrid_setSlotTeam(int team, int charID, BOOL add) {
    int i;
    u8* ids;
    int id = characterStaticIndexes[charID].trackerIdx;

    ids = challengeCaptainCharIDArray + charSelectStruct.captainPage * CAPTAINS_PER_PAGE;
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

/* The same as cursorPos[0]; the cast stops the compiler from reusing the stored value, as in the original. */
#define CHALLENGE_CURSOR (*(s16 *)&charSelectStruct.cursorPos[0])

int challengeCaptainSelect_returnsCharID(u16 currentHeldInput, u16 newInput, u16 processedInput) {
    s32 slots[CHAR_SELECT_GRID_SLOTS];
    s32 n;
    s32 i;
    s32 rem;

    n = 5;
    if (charSelectStruct.captainPage != 0) {
        n = CAPTAINS_PER_PAGE;
    }

    charSelectStruct.cursorTimer[0] = 3;
    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        slots[i] = -1;
    }

    if (charSelectStruct.randomTimer[0] >= 0) {
        charSelectStruct.randomTimer[0]--;
        if (charSelectStruct.randomTimer[0] & 1) {
            rem = rand() % n;
            for (i = 0; i < NUM_CAPTAINS; i++) {
                if (slots[i] < 0) {
                    if (rem == 0) {
                        charSelectStruct.cursorPos[0] = i;
                        break;
                    }
                    rem--;
                }
            }
        }
    } else if ((newInput & INPUT_TRIGGER_R) && charSelectStruct.randomTimer[0] == -1) {
        charSelectStruct.randomTimer[0] = 0x1E;
    } else if (processedInput & INPUT_BUTTON_RIGHT) {
        do {
            if (CHALLENGE_CURSOR == n - 1) {
                CHALLENGE_CURSOR = 0;
            } else {
                CHALLENGE_CURSOR++;
            }
        } while (slots[CHALLENGE_CURSOR] >= 0);
        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
    } else if (processedInput & INPUT_BUTTON_LEFT) {
        do {
            if (CHALLENGE_CURSOR == 0) {
                CHALLENGE_CURSOR = n - 1;
            } else {
                CHALLENGE_CURSOR--;
            }
        } while (slots[CHALLENGE_CURSOR] >= 0);
        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
    }

    charSelectStruct.selectedCharID[0] = (challengeCaptainCharIDArray + charSelectStruct.captainPage * CAPTAINS_PER_PAGE)[charSelectStruct.cursorPos[0]];

    if (newInput & INPUT_TRIGGER_L) {
        for (i = 0; i < CSS_VARIANT_GROUPS; i++) {
            if (charSelectStruct.selectedCharID[0] == variantCharIDs[i][0]) {
                charSelectStruct.variantIndex[i]++;
                if (charSelectStruct.variantIndex[i] >= CSS_VARIANTS_PER_GROUP) {
                    charSelectStruct.variantIndex[i] = 0;
                } else if (variantCharIDs[i][charSelectStruct.variantIndex[i]] == (u8)CHAR_ID_NONE) {
                    charSelectStruct.variantIndex[i] = 0;
                }
                sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
            }
        }
    }

    for (i = 0; i < CSS_VARIANT_GROUPS; i++) {
        if (charSelectStruct.selectedCharID[0] == variantCharIDs[i][0]) {
            charSelectStruct.selectedCharID[0] = variantCharIDs[i][charSelectStruct.variantIndex[i]];
        }
    }

    return charSelectStruct.selectedCharID[0];
}


BOOL challengeCaptainGrid_close(BOOL immediately) {
    if (charSelectStruct.gridClose[GRID_CHALLENGE_CAPTAINS] == GRID_CLOSE_NONE) {
        if (immediately != 0) {
            charSelectStruct.gridClose[GRID_CHALLENGE_CAPTAINS] = GRID_CLOSE_NOW;
        } else {
            charSelectStruct.gridClose[GRID_CHALLENGE_CAPTAINS] = GRID_CLOSE_ANIMATE;
        }
    }

    if (charSelectStruct.gridClose[GRID_CHALLENGE_CAPTAINS] == GRID_CLOSE_DONE) {
        charSelectStruct.gridClose[GRID_CHALLENGE_CAPTAINS] = GRID_CLOSE_NONE;
        return TRUE;
    }
    return FALSE;
}

void challengeCaptainGrid_initValues(u8 port, BOOL allowRandom, u8 page) {
    s32 i;

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        charSelectStruct.cursorTimer[i] = 0;
        charSelectStruct.cursorPos[i] = -1;
        if (allowRandom != 0) {
            charSelectStruct.randomTimer[i] = -1;
        } else {
            charSelectStruct.randomTimer[i] = -2;
        }
    }

    for (i = 0; i < CSS_VARIANT_GROUPS; i++) {
        charSelectStruct.variantIndex[i] = 0;
    }

    charSelectStruct.cursorPos[0] = 0;
    charSelectStruct.activePort = port;
    charSelectStruct.captainPage = page;

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (charSelectStruct.cursorPos[i] >= 0) {
            charSelectStruct.selectedCharID[i] =
                (challengeCaptainCharIDArray + charSelectStruct.captainPage * CAPTAINS_PER_PAGE)[charSelectStruct.cursorPos[i]];
        }
    }

    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        charSelectStruct.slotTeam[i] = -1;
    }
}

typedef enum _CSS_GRID_PHASE {
    CSS_GRID_PHASE_OPENING,   // the open animation plays
    CSS_GRID_PHASE_OPEN,      // open, waiting for a close request
    CSS_GRID_PHASE_CLOSING,   // the close animation plays, then the scene is removed
    CSS_GRID_PHASE_CROSS_OUT, // closing while the other grid opens
} CSS_GRID_PHASE;

#define CSS_CAPTAIN_SCENE_PHASE (*(u16 *)((u8 *)item + 0x1C))
#define CSS_CAPTAIN_RECORD(n)   CSS_TEXT_SCENE_RECORD(n)

void challengeCaptainGrid_update(void) {
    DrawingSceneStruct *item;
    s32 i;
    s32 k;
    s32 frame;
    s32 loopCount;
    u8 *table;
    u32 color;

    item = currentDrawingItem;
    // The cast matters: without it the compiler moves this store.
    *(u8 *)&charSelectStruct.gridFlags[GRID_FLAG_READY] = 0;
    frame = CSS_CAPTAIN_RECORD(2)->frame >> 16;

    if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_OPENING) {
        if (frame == 30) {
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_STOP;
            CSS_CAPTAIN_SCENE_PHASE = CSS_GRID_PHASE_OPEN;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_OPEN) {
        charSelectStruct.gridFlags[GRID_FLAG_READY] = 1;
        if (charSelectStruct.gridClose[GRID_CHALLENGE_CAPTAINS] == GRID_CLOSE_NOW) {
            goto remove;
        }
        if (charSelectStruct.gridClose[GRID_CHALLENGE_CAPTAINS] == GRID_CLOSE_ANIMATE) {
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_SCENE_PHASE = CSS_GRID_PHASE_CLOSING;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_CLOSING) {
        if (frame <= 5) {
            goto remove;
        }
    }

    if (CSS_CAPTAIN_SCENE_PHASE != CSS_GRID_PHASE_CROSS_OUT) {
        for (i = 0; i < 6; i++) {
            s32 r11;
            s32 r3;
            s32 r17;
            if (charSelectStruct.captainPage == 0 && i == CAPTAINS_PER_PAGE - 1) {
                break;
            }
            r11 = i + 11;
            r3 = i + 3;
            r17 = i + 17;
            if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_OPENING) {
                if ((CSS_CAPTAIN_RECORD(r11)->frame >> 16) >= 5) {
                    CSS_CAPTAIN_RECORD(r11)->playMode = UI_PLAY_STOP;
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
                    for (k = 0; k < PAD_MAX_CONTROLLERS; k++) {
                        if (charSelectStruct.cursorTimer[charSelectStruct.activePort] != 0 && charSelectStruct.cursorPos[k] == i) {
                            CSS_SCENE_RECORD_AT(k, 23)->frame = 0;
                        }
                    }
                }
                overrideUIPartTexture(item, r17, 1, 0x1A, charSelectStruct.slotTeam[i]);
            } else {
                if ((CSS_CAPTAIN_RECORD(r17)->frame >> 16) > 12) {
                    CSS_CAPTAIN_RECORD(r17)->playMode = UI_PLAY_BACKWARD;
                } else {
                    CSS_CAPTAIN_RECORD(r17)->flags &= ~UI_FLAG_VISIBLE;
                }
                for (k = 0; k < PAD_MAX_CONTROLLERS; k++) {
                    if (charSelectStruct.cursorTimer[charSelectStruct.activePort] != 0 &&
                        charSelectStruct.cursorPos[charSelectStruct.activePort] == i) {
                        if ((CSS_CAPTAIN_RECORD(r11)->frame >> 16) < 15) {
                            CSS_CAPTAIN_RECORD(r11)->playMode = UI_PLAY_FORWARD;
                        } else if ((CSS_CAPTAIN_RECORD(r11)->frame >> 16) > 15) {
                            CSS_CAPTAIN_RECORD(r11)->playMode = UI_PLAY_BACKWARD;
                        } else {
                            CSS_CAPTAIN_RECORD(r11)->playMode = UI_PLAY_STOP;
                        }
                        if ((CSS_CAPTAIN_RECORD(r3)->frame >> 16) < 10) {
                            CSS_CAPTAIN_RECORD(r3)->playMode = UI_PLAY_FORWARD;
                        } else {
                            CSS_CAPTAIN_RECORD(r3)->playMode = UI_PLAY_STOP;
                        }
                        CSS_CAPTAIN_RECORD(r3)->rgba = 0xFFFFFF00 | (CSS_CAPTAIN_RECORD(r3)->rgba & 0xFF);
                        break;
                    }
                }
                if (k >= 4) {
                    if ((CSS_CAPTAIN_RECORD(r11)->frame >> 16) > 5) {
                        CSS_CAPTAIN_RECORD(r11)->playMode = UI_PLAY_BACKWARD;
                    } else {
                        CSS_CAPTAIN_RECORD(r11)->playMode = UI_PLAY_STOP;
                    }
                    if ((CSS_CAPTAIN_RECORD(r3)->frame >> 16) != 0) {
                        CSS_CAPTAIN_RECORD(r3)->playMode = UI_PLAY_BACKWARD;
                    } else {
                        CSS_CAPTAIN_RECORD(r3)->playMode = UI_PLAY_STOP;
                    }
                }
            }
        }
    }

    if (charSelectStruct.cursorTimer[charSelectStruct.activePort] != 0 && CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_OPEN) {
        table = challengeCaptainGridAnchors;
        CSS_CAPTAIN_RECORD(10)->flags |= UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(9)->flags |= UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(23)->flags |= UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(10)->anchorSub = (table + charSelectStruct.captainPage * CAPTAINS_PER_PAGE)[charSelectStruct.cursorPos[charSelectStruct.activePort]];
        CSS_CAPTAIN_RECORD(9)->anchorSub = (table + charSelectStruct.captainPage * CAPTAINS_PER_PAGE)[charSelectStruct.cursorPos[charSelectStruct.activePort]];
        CSS_CAPTAIN_RECORD(23)->anchorSub = (table + charSelectStruct.captainPage * CAPTAINS_PER_PAGE)[charSelectStruct.cursorPos[charSelectStruct.activePort]];
        if ((CSS_CAPTAIN_RECORD(23)->frame >> 16) < 12) {
            CSS_CAPTAIN_RECORD(23)->playMode = UI_PLAY_FORWARD;
        } else {
            CSS_CAPTAIN_RECORD(23)->playMode = UI_PLAY_STOP;
            CSS_CAPTAIN_RECORD(23)->frame = 12 << 16;
        }
    } else {
        CSS_CAPTAIN_RECORD(10)->flags &= ~UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(9)->flags &= ~UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(23)->flags &= ~UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(23)->frame = 0;
    }

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (charSelectStruct.cursorTimer[i] != 0) {
            charSelectStruct.cursorTimer[i]--;
        }
    }
    return;

remove:
    charSelectStruct.gridClose[GRID_CHALLENGE_CAPTAINS] = GRID_CLOSE_DONE;
    removeGraphicsElementFromScene(item);
    removeCurrentDrawingItem();
}

void challengeCaptainGrid_init(void) {
    DrawingSceneStruct *item;
    s32 mode = charSelectStruct.captainPage;
    s32 i;

    challengeCaptainGridUIRecords[2].elementIndex = challengeCaptainGridElements[mode];
    addGraphicsElementToScene(item = currentDrawingItem, challengeCaptainGridUIRecords);
    for (i = 0; i < 6; i++) {
        if (i == 5 && mode == 0) {
            continue;
        }
        overrideUIPartTexture(item, 11 + i, 1, 0x19, (challengeCaptainCharIDArray + mode * CAPTAINS_PER_PAGE)[i]);
        CSS_SCENE_RECORD_AT(11, i)->anchorSub = (challengeCaptainGridAnchors + mode * CAPTAINS_PER_PAGE)[i];
        CSS_SCENE_RECORD_AT(17, i)->flags &= ~UI_FLAG_VISIBLE;
        CSS_SCENE_RECORD_AT(17, i)->anchorSub = (challengeCaptainGridAnchors + mode * CAPTAINS_PER_PAGE)[i];
        overrideUIPartTexture(item, 17 + i, 1, 0x1A, charSelectStruct.activePort);
        CSS_SCENE_RECORD_AT(3, i)->anchorSub = (challengeCaptainGridAnchors + mode * CAPTAINS_PER_PAGE)[i];
    }
    CSS_CAPTAIN_RECORD(10)->frame = charSelectStruct.activePort << 16;
    overrideUIPartTexture(item, 23, 1, 0x1A, charSelectStruct.activePort);
    if (mode == 0) {
        CSS_CAPTAIN_RECORD(8)->flags &= ~UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(16)->flags &= ~UI_FLAG_VISIBLE;
        CSS_CAPTAIN_RECORD(22)->flags &= ~UI_FLAG_VISIBLE;
    }
    charSelectStruct.gridClose[GRID_CHALLENGE_CAPTAINS] = GRID_CLOSE_NONE;
    charSelectStruct.gridFlags[GRID_FLAG_READY] = 0;
    CSS_CAPTAIN_SCENE_PHASE = CSS_GRID_PHASE_OPENING;
    currentDrawingItem->func = challengeCaptainGrid_update;
}

void captainGrid_setCursors(BOOL isCharID, int port0, int port1, int port2, int port3) {
    int values[4];
    int i;
    int charID;
    int slot;

    values[0] = port0;
    values[1] = port1;
    values[2] = port2;
    values[3] = port3;
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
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

void captainGrid_setSlotTeam(int team, int charID, BOOL add) {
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
    s32 taken[NUM_CAPTAINS];
    s32 count;
    s32 i;
    s32 k;
    s32 r;
    s32 row;
    s32 col;

    charSelectStruct.cursorTimer[player] = 3;
    for (i = 0, count = NUM_CAPTAINS; i < NUM_CAPTAINS; i++) {
        taken[i] = -1;
        if (charSelectStruct.slotTeam[i] >= 0) {
            count--;
            taken[i] = 0;
        } else {
            for (k = 0; k < PAD_MAX_CONTROLLERS; k++) {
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
            for (i = 0; i < NUM_CAPTAINS; i++) {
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
        col = charSelectStruct.cursorPos[player] % CAPTAINS_PER_PAGE;
        row = charSelectStruct.cursorPos[player] / CAPTAINS_PER_PAGE * CAPTAINS_PER_PAGE;
        for (i = 0; i < CAPTAINS_PER_PAGE; i++) {
            col++;
            if (col >= CAPTAINS_PER_PAGE) {
                col = 0;
            }
            if (taken[col + row] < 0) {
                break;
            }
        }
        charSelectStruct.cursorPos[player] = col + row;
        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
    } else if (repeat & INPUT_BUTTON_LEFT) {
        col = charSelectStruct.cursorPos[player] % CAPTAINS_PER_PAGE;
        row = charSelectStruct.cursorPos[player] / CAPTAINS_PER_PAGE * CAPTAINS_PER_PAGE;
        for (i = 0; i < CAPTAINS_PER_PAGE; i++) {
            col--;
            if (col < 0) {
                col = CAPTAINS_PER_PAGE - 1;
            }
            if (taken[col + row] < 0) {
                break;
            }
        }
        charSelectStruct.cursorPos[player] = col + row;
        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
    } else if (repeat & INPUT_BUTTON_DOWN) {
        row = (charSelectStruct.cursorPos[player] / CAPTAINS_PER_PAGE + 1) % CAPTAIN_GRID_ROWS;
        col = charSelectStruct.cursorPos[player] % CAPTAINS_PER_PAGE;
        // BUG: k < 12 runs past the six-wide row of captainGridNearestColumns into the next row (original code).
        for (k = 0; k < 12; k++) {
            if (taken[row * CAPTAINS_PER_PAGE + captainGridNearestColumns[col][k]] < 0) {
                break;
            }
        }
        if (k < 12) {
            charSelectStruct.cursorPos[player] = row * CAPTAINS_PER_PAGE + captainGridNearestColumns[col][k];
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
        }
    } else if (repeat & INPUT_BUTTON_UP) {
        row = charSelectStruct.cursorPos[player] / CAPTAINS_PER_PAGE;
        col = charSelectStruct.cursorPos[player] % CAPTAINS_PER_PAGE;
        if (--row < 0) {
            row = CAPTAIN_GRID_ROWS - 1;
        }
        // BUG: k < 12 runs past the six-wide row of captainGridNearestColumns into the next row (original code).
        for (k = 0; k < 12; k++) {
            if (taken[row * CAPTAINS_PER_PAGE + captainGridNearestColumns[col][k]] < 0) {
                break;
            }
        }
        if (k < 12) {
            charSelectStruct.cursorPos[player] = row * CAPTAINS_PER_PAGE + captainGridNearestColumns[col][k];
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
        }
    }
    charSelectStruct.selectedCharID[player] = mapCaptainCursorPositionToCharID[charSelectStruct.cursorPos[player]];
    if (pressed & INPUT_TRIGGER_L) {
        for (i = 0; i < CSS_VARIANT_GROUPS; i++) {
            if (charSelectStruct.selectedCharID[player] == variantCharIDs[i][0]) {
                charSelectStruct.variantIndex[i]++;
                if (charSelectStruct.variantIndex[i] >= CSS_VARIANTS_PER_GROUP) {
                    charSelectStruct.variantIndex[i] = 0;
                } else if (variantCharIDs[i][charSelectStruct.variantIndex[i]] == (u8)CHAR_ID_NONE) {
                    charSelectStruct.variantIndex[i] = 0;
                }
                sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
            }
        }
    }
    for (i = 0; i < CSS_VARIANT_GROUPS; i++) {
        if (charSelectStruct.selectedCharID[player] == variantCharIDs[i][0]) {
            charSelectStruct.selectedCharID[player] = variantCharIDs[i][charSelectStruct.variantIndex[i]];
        }
    }
    return charSelectStruct.selectedCharID[player];
}

BOOL captainGrid_close(s32 arg) {

    if (charSelectStruct.gridClose[GRID_CAPTAINS] == GRID_CLOSE_NONE) {
        if (arg == 2) {
            charSelectStruct.gridClose[GRID_CAPTAINS] = GRID_CLOSE_CROSS;
            charSelectStruct.charGridFromCaptains = 1;
        } else if (arg != 0) {
            charSelectStruct.gridClose[GRID_CAPTAINS] = GRID_CLOSE_NOW;
        } else {
            charSelectStruct.gridClose[GRID_CAPTAINS] = GRID_CLOSE_ANIMATE;
        }
    }

    if (charSelectStruct.gridClose[GRID_CAPTAINS] == GRID_CLOSE_DONE) {
        charSelectStruct.gridClose[GRID_CAPTAINS] = GRID_CLOSE_NONE;
        return TRUE;
    }
    return FALSE;
}

void captainGrid_initValues(s32 cursor0, s32 cursor1, s32 cursor2, s32 cursor3, s32 allowRandom) {
    s32 i;

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        charSelectStruct.cursorTimer[i] = 0;
        charSelectStruct.cursorPos[i] = -1;
        if (allowRandom) {
            charSelectStruct.randomTimer[i] = -1;
        } else {
            charSelectStruct.randomTimer[i] = -2;
        }
    }

    for (i = 0; i < CSS_VARIANT_GROUPS; i++) {
        charSelectStruct.variantIndex[i] = 0;
    }

    if (cursor0) {
        charSelectStruct.cursorPos[0] = 0;
    }
    if (cursor1) {
        charSelectStruct.cursorPos[1] = 1;
    }
    if (cursor2) {
        charSelectStruct.cursorPos[2] = 1;
    }
    if (cursor3) {
        charSelectStruct.cursorPos[3] = 1;
    }

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (charSelectStruct.cursorPos[i] >= 0) {
            charSelectStruct.selectedCharID[i] = mapCaptainCursorPositionToCharID[charSelectStruct.cursorPos[i]];
        }
    }

    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        charSelectStruct.slotTeam[i] = -1;
    }
}

void captainGrid_update(void) {
    DrawingSceneStruct *item;
    s32 i;
    s32 k;
    s32 frame;
    s32 done;

    item = currentDrawingItem;
    // The cast matters: without it the compiler moves this store.
    *(u8 *)&charSelectStruct.gridFlags[GRID_FLAG_READY] = 0;
    frame = CSS_CAPTAIN_RECORD(2)->frame >> 16;

    if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_OPENING) {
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
            CSS_CAPTAIN_SCENE_PHASE = CSS_GRID_PHASE_OPEN;
            charSelectStruct.captainGridFromCharacters = 0;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_OPEN) {
        charSelectStruct.gridFlags[GRID_FLAG_READY] = 1;
        if (charSelectStruct.gridClose[GRID_CAPTAINS] == GRID_CLOSE_NOW) {
            goto remove;
        }
        if (charSelectStruct.gridClose[GRID_CAPTAINS] == GRID_CLOSE_ANIMATE) {
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_SCENE_PHASE = CSS_GRID_PHASE_CLOSING;
        } else if (charSelectStruct.gridClose[GRID_CAPTAINS] == GRID_CLOSE_CROSS) {
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_FORWARD;
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_FORWARD;
            CSS_CAPTAIN_SCENE_PHASE = CSS_GRID_PHASE_CROSS_OUT;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_CLOSING) {
        if (frame <= 5) {
            goto remove;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_CROSS_OUT) {
        charSelectStruct.gridClose[GRID_CAPTAINS] = GRID_CLOSE_DONE;
        if (charSelectStruct.captainGridActive == 2) {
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
            charSelectStruct.captainGridActive = 2;
        }
    }

    if (CSS_CAPTAIN_SCENE_PHASE != CSS_GRID_PHASE_CROSS_OUT) {
        for (i = 0; i < NUM_CAPTAINS; i++) {
            s32 rec23 = i + 23;
            s32 rec3 = i + 3;
            s32 rec35 = i + 35;
            if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_OPENING) {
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
                    for (k = 0; k < PAD_MAX_CONTROLLERS; k++) {
                        if (charSelectStruct.cursorTimer[k] != 0 && charSelectStruct.cursorPos[k] == i) {
                            CSS_SCENE_RECORD_AT(k, 47)->frame = 0;
                        }
                    }
                }
                if (charSelectStruct.markerVariant[charSelectStruct.slotTeam[i]] != 0) {
                    overrideUIPartTexture(item, rec35, 1, 0x1A, (s8)charSelectStruct.slotTeam[i] + 4);
                } else {
                    overrideUIPartTexture(item, rec35, 1, 0x1A, charSelectStruct.slotTeam[i]);
                }
            } else {
                if ((CSS_CAPTAIN_RECORD(rec35)->frame >> 16) > 12) {
                    CSS_CAPTAIN_RECORD(rec35)->playMode = UI_PLAY_BACKWARD;
                } else {
                    CSS_CAPTAIN_RECORD(rec35)->flags &= ~UI_FLAG_VISIBLE;
                }
                for (k = 0; k < PAD_MAX_CONTROLLERS; k++) {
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

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (charSelectStruct.cursorTimer[i] != 0 && CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_OPEN) {
            if (charSelectStruct.markerVariant[i] != 0) {
                overrideUIPartTexture(item, 47 + i, 1, 0x1A, i + 4);
            } else {
                overrideUIPartTexture(item, 47 + i, 1, 0x1A, i);
            }
            CSS_SCENE_RECORD_AT(i, 19)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 15)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 47)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 19)->anchorSub = captainGridAnchors[charSelectStruct.cursorPos[i]];
            CSS_SCENE_RECORD_AT(i, 15)->anchorSub = captainGridAnchors[charSelectStruct.cursorPos[i]];
            CSS_SCENE_RECORD_AT(i, 47)->anchorSub = captainGridAnchors[charSelectStruct.cursorPos[i]];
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

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (charSelectStruct.cursorTimer[i] != 0) {
            charSelectStruct.cursorTimer[i]--;
        }
    }
    return;

remove:
    charSelectStruct.gridClose[GRID_CAPTAINS] = GRID_CLOSE_DONE;
    charSelectStruct.captainGridActive = 0;
    removeGraphicsElementFromScene(item);
    removeCurrentDrawingItem();
}

void captainGrid_init(void) {
    DrawingSceneStruct *item;
    s32 i;
    s32 j;
    s8 team;

    addGraphicsElementToScene(item = currentDrawingItem, captainGridUIRecords);
    if (charSelectStruct.captainGridFromCharacters != 0) {
        CSS_CAPTAIN_RECORD(2)->frame = 55 << 16;
        CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_BACKWARD;
    }
    if (charSelectStruct.captainGridFromCharacters != 0) {
        CSS_CAPTAIN_RECORD(1)->frame = 50 << 16;
        CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_BACKWARD;
    } else {
        CSS_CAPTAIN_RECORD(1)->frame = 0;
        CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_FORWARD;
    }

    for (i = 0; i < NUM_CAPTAINS; i++) {
        overrideUIPartTexture(item, 23 + i, 1, 0x19, mapCaptainCursorPositionToCharID[i]);
        CSS_SCENE_RECORD_AT(23, i)->anchorSub = captainGridAnchors[i];
        if (charSelectStruct.captainGridFromCharacters != 0) {
            for (j = 0; j < NUM_CAPTAINS; j++) {
                if (captainCharIDs[j] == mapCaptainCursorPositionToCharID[i]) {
                    CSS_SCENE_RECORD_AT(23, i)->frame = 5 << 16;
                    CSS_SCENE_RECORD_AT(23, i)->playMode = UI_PLAY_STOP;
                    break;
                }
            }
        }
        CSS_SCENE_RECORD_AT(35, i)->flags &= ~UI_FLAG_VISIBLE;
        CSS_SCENE_RECORD_AT(35, i)->anchorSub = captainGridAnchors[i];
        CSS_SCENE_RECORD_AT(3, i)->anchorSub = captainGridAnchors[i];
        if (charSelectStruct.slotTeam[i] >= 0) {
            CSS_SCENE_RECORD_AT(23, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(23, i)->playMode = UI_PLAY_STOP;
            CSS_SCENE_RECORD_AT(3, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(3, i)->playMode = UI_PLAY_STOP;
            CSS_SCENE_RECORD_AT(35, i)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(35, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(35, i)->playMode = UI_PLAY_STOP;
            team = charSelectStruct.slotTeam[i];
            if (charSelectStruct.markerVariant[team] != 0) {
                overrideUIPartTexture(item, 35 + i, 1, 0x1A, team + 4);
            } else {
                overrideUIPartTexture(item, 35 + i, 1, 0x1A, team);
            }
        }
    }

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        CSS_SCENE_RECORD_AT(19, i)->frame = i << 16;
        if (charSelectStruct.markerVariant[i] != 0) {
            overrideUIPartTexture(item, 47 + i, 1, 0x1A, i + 4);
        } else {
            overrideUIPartTexture(item, 47 + i, 1, 0x1A, i);
        }
    }

    charSelectStruct.gridClose[GRID_CAPTAINS] = GRID_CLOSE_NONE;
    charSelectStruct.gridFlags[GRID_FLAG_READY] = 0;
    CSS_CAPTAIN_SCENE_PHASE = CSS_GRID_PHASE_OPENING;
    charSelectStruct.captainGridActive = 1;
    currentDrawingItem->func = captainGrid_update;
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

int charGrid_separateCursors(int portA, int portB) {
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

    // BUG: count is 0 when every neighbor is taken, which divides by zero. The
    // checks above also let the cursor wrap to the next or previous row.
    cur = candidates[rand() % count];
    charSelectStruct.cursorPos[portB] = cur;
    return characterIconsOnCSS[cur];
}

void charGrid_setCursors(BOOL valuesAreCharIDs, int cursor0, int cursor1, int cursor2, int cursor3, BOOL excludeAllCursors) {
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

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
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

        for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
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

        for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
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

void charGrid_setSlotTeam(int team, int charID, BOOL add) {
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
        col = charSelectStruct.cursorPos[player] % CHAR_SELECT_GRID_COLUMNS;
        j = charSelectStruct.cursorPos[player] / CHAR_SELECT_GRID_COLUMNS * CHAR_SELECT_GRID_COLUMNS;
        for (i = 0; i < CHAR_SELECT_GRID_COLUMNS; i++) {
            col++;
            if (col >= CHAR_SELECT_GRID_COLUMNS) {
                col = 0;
            }
            if (taken[col + j] < 0) {
                sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
                break;
            }
        }
        charSelectStruct.cursorPos[player] = col + j;
    } else if (repeat & INPUT_BUTTON_LEFT) {
        col = charSelectStruct.cursorPos[player] % CHAR_SELECT_GRID_COLUMNS;
        j = charSelectStruct.cursorPos[player] / CHAR_SELECT_GRID_COLUMNS * CHAR_SELECT_GRID_COLUMNS;
        for (i = 0; i < CHAR_SELECT_GRID_COLUMNS; i++) {
            col--;
            if (col < 0) {
                col = CHAR_SELECT_GRID_COLUMNS - 1;
            }
            if (taken[col + j] < 0) {
                sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
                break;
            }
        }
        charSelectStruct.cursorPos[player] = col + j;
    } else if (repeat & INPUT_BUTTON_DOWN) {
        j = (charSelectStruct.cursorPos[player] / CHAR_SELECT_GRID_COLUMNS + 1) % CHAR_SELECT_GRID_ROWS;
        col = charSelectStruct.cursorPos[player] % CHAR_SELECT_GRID_COLUMNS;
        for (k = 0; k < CHAR_SELECT_GRID_COLUMNS; k++) {
            if (taken[j * CHAR_SELECT_GRID_COLUMNS + charGridNearestColumns[col][k]] < 0) {
                break;
            }
        }
        if (k < CHAR_SELECT_GRID_COLUMNS) {
            charSelectStruct.cursorPos[player] = j * CHAR_SELECT_GRID_COLUMNS + charGridNearestColumns[col][k];
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
        }
    } else if (repeat & INPUT_BUTTON_UP) {
        j = charSelectStruct.cursorPos[player] / CHAR_SELECT_GRID_COLUMNS;
        col = charSelectStruct.cursorPos[player] % CHAR_SELECT_GRID_COLUMNS;
        if (--j < 0) {
            j = CHAR_SELECT_GRID_ROWS - 1;
        }
        for (k = 0; k < CHAR_SELECT_GRID_COLUMNS; k++) {
            if (taken[j * CHAR_SELECT_GRID_COLUMNS + charGridNearestColumns[col][k]] < 0) {
                break;
            }
        }
        if (k < CHAR_SELECT_GRID_COLUMNS) {
            charSelectStruct.cursorPos[player] = j * CHAR_SELECT_GRID_COLUMNS + charGridNearestColumns[col][k];
            sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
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
        for (i = 0; i < CSS_VARIANT_GROUPS; i++) {
            if (charSelectStruct.selectedCharID[player] == variantCharIDs[i][0]) {
                charSelectStruct.variantIndex[i]++;
                if (charSelectStruct.variantIndex[i] >= CSS_VARIANTS_PER_GROUP) {
                    charSelectStruct.variantIndex[i] = 0;
                } else if (variantCharIDs[i][charSelectStruct.variantIndex[i]] == (u8)CHAR_ID_NONE) {
                    charSelectStruct.variantIndex[i] = 0;
                }
                sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, SND_STUDIO_DEFAULT);
            }
        }
    }
    for (i = 0; i < CSS_VARIANT_GROUPS; i++) {
        if (charSelectStruct.selectedCharID[player] == variantCharIDs[i][0]) {
            charSelectStruct.selectedCharID[player] = variantCharIDs[i][charSelectStruct.variantIndex[i]];
        }
    }
    return charSelectStruct.selectedCharID[player];
}

s32 charGrid_close(s32 arg) {
    if (charSelectStruct.gridClose[GRID_CHARACTERS] == GRID_CLOSE_NONE) {
        if (arg == 2) {
            charSelectStruct.gridClose[GRID_CHARACTERS] = GRID_CLOSE_CROSS;
            charSelectStruct.captainGridFromCharacters = 1;
        } else if (arg != 0) {
            charSelectStruct.gridClose[GRID_CHARACTERS] = GRID_CLOSE_NOW;
        } else {
            charSelectStruct.gridClose[GRID_CHARACTERS] = GRID_CLOSE_ANIMATE;
        }
    }

    if (charSelectStruct.gridClose[GRID_CHARACTERS] == GRID_CLOSE_DONE) {
        charSelectStruct.gridClose[GRID_CHARACTERS] = GRID_CLOSE_NONE;
        return TRUE;
    }
    return FALSE;
}

/* cursor0-3: 0 no cursor, 1 a player's, 2 a computer player's. */
void charGrid_initValues(s32 cursor0, s32 cursor1, s32 cursor2, s32 cursor3, s32 allowRandom, s32 hideLocked) {
    s32 i;

    charSelectStruct.gridFlags[GRID_FLAG_HIDE_LOCKED] = hideLocked;

    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        charSelectStruct.slotUnavailable[i] = 0;
    }

    if (hideLocked != 0) {
        for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
            if (characterIconsOnCSS[i] != 0xFF && !isCharacterUnlocked(characterIconsOnCSS[i])) {
                charSelectStruct.slotUnavailable[i] = 1;
            }
        }
    }

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        charSelectStruct.cursorTimer[i] = 0;
        charSelectStruct.cursorPos[i] = -1;
        charSelectStruct.markerVariant[i] = 0;
        if (allowRandom != 0) {
            charSelectStruct.randomTimer[i] = -1;
        } else {
            charSelectStruct.randomTimer[i] = -2;
        }
    }

    for (i = 0; i < CSS_VARIANT_GROUPS; i++) {
        charSelectStruct.variantIndex[i] = 0;
    }

    if (cursor0 != 0) {
        charSelectStruct.cursorPos[0] = 0;
        if (cursor0 == 2) {
            charSelectStruct.markerVariant[0] = 1;
        }
    }
    if (cursor1 != 0) {
        charSelectStruct.cursorPos[1] = 1;
        if (cursor1 == 2) {
            charSelectStruct.markerVariant[1] = 1;
        }
    }
    if (cursor2 != 0) {
        charSelectStruct.cursorPos[2] = 3;
        if (cursor2 == 2) {
            charSelectStruct.markerVariant[2] = 1;
        }
    }
    if (cursor3 != 0) {
        charSelectStruct.cursorPos[3] = 4;
        if (cursor3 == 2) {
            charSelectStruct.markerVariant[3] = 1;
        }
    }

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (charSelectStruct.cursorPos[i] >= 0) {
            charSelectStruct.selectedCharID[i] = characterIconsOnCSS[charSelectStruct.cursorPos[i]];
        }
    }

    for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
        charSelectStruct.slotTeam[i] = -1;
    }
}

void charGrid_update(void) {
    DrawingSceneStruct *item;
    s32 i;
    s32 k;
    s32 frame;

    item = currentDrawingItem;
    // The cast matters: without it the compiler moves this store.
    *(u8 *)&charSelectStruct.gridFlags[GRID_FLAG_READY] = 0;
    frame = CSS_CAPTAIN_RECORD(2)->frame >> 16;

    if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_OPENING) {
        if (frame >= 20) {
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_STOP;
            CSS_CAPTAIN_SCENE_PHASE = CSS_GRID_PHASE_OPEN;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_OPEN) {
        charSelectStruct.gridFlags[GRID_FLAG_READY] = 1;
        if (charSelectStruct.gridClose[GRID_CHARACTERS] == GRID_CLOSE_NOW) {
            goto remove;
        }
        if (charSelectStruct.gridClose[GRID_CHARACTERS] == GRID_CLOSE_ANIMATE) {
            CSS_CAPTAIN_RECORD(2)->elementIndex = 0x13;
            CSS_CAPTAIN_RECORD(2)->frame = 20 << 16;
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_FORWARD;
            CSS_CAPTAIN_SCENE_PHASE = CSS_GRID_PHASE_CLOSING;
        } else if (charSelectStruct.gridClose[GRID_CHARACTERS] == GRID_CLOSE_CROSS) {
            CSS_CAPTAIN_RECORD(2)->elementIndex = 0x14;
            CSS_CAPTAIN_RECORD(2)->frame = 20 << 16;
            CSS_CAPTAIN_RECORD(2)->playMode = UI_PLAY_BACKWARD;
            CSS_CAPTAIN_SCENE_PHASE = CSS_GRID_PHASE_CROSS_OUT;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_CLOSING) {
        if (frame <= 0) {
            goto remove;
        }
    } else if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_CROSS_OUT) {
        if ((CSS_CAPTAIN_RECORD(1)->frame >> 16) >= 50) {
            CSS_CAPTAIN_RECORD(1)->playMode = UI_PLAY_STOP;
        }
        if ((CSS_CAPTAIN_RECORD(2)->frame >> 16) == 0) {
            charSelectStruct.gridClose[GRID_CHARACTERS] = GRID_CLOSE_DONE;
        }
        if (charSelectStruct.captainGridActive != 0) {
            goto remove;
        }
    }

    if (CSS_CAPTAIN_SCENE_PHASE != CSS_GRID_PHASE_CROSS_OUT) {
        for (i = 0; i < CHAR_SELECT_GRID_SLOTS; i++) {
            s32 rec47 = i + 47;
            s32 rec3 = i + 3;
            s32 rec119 = i + 119;
            if (characterIconsOnCSS[i] == 0xFF) {
                continue;
            }
            if (CSS_CAPTAIN_SCENE_PHASE == CSS_GRID_PHASE_OPENING) {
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
                    for (k = 0; k < PAD_MAX_CONTROLLERS; k++) {
                        if (charSelectStruct.cursorTimer[k] != 0 && charSelectStruct.cursorPos[k] == i) {
                            CSS_SCENE_RECORD_AT(k, 155)->frame = 0;
                        }
                    }
                }
                if (charSelectStruct.markerVariant[charSelectStruct.slotTeam[i]] != 0) {
                    overrideUIPartTexture(item, rec119, 1, 0x1A, (s8)charSelectStruct.slotTeam[i] + 4);
                } else {
                    overrideUIPartTexture(item, rec119, 1, 0x1A, charSelectStruct.slotTeam[i]);
                }
            } else {
                if ((CSS_CAPTAIN_RECORD(rec119)->frame >> 16) > 12) {
                    CSS_CAPTAIN_RECORD(rec119)->playMode = UI_PLAY_BACKWARD;
                } else {
                    CSS_CAPTAIN_RECORD(rec119)->flags &= ~UI_FLAG_VISIBLE;
                }
                for (k = 0; k < PAD_MAX_CONTROLLERS; k++) {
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
                if (k >= PAD_MAX_CONTROLLERS) {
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

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (charSelectStruct.cursorTimer[i] != 0 && CSS_CAPTAIN_SCENE_PHASE <= CSS_GRID_PHASE_OPEN) {
            if (charSelectStruct.markerVariant[i] != 0) {
                overrideUIPartTexture(item, 155 + i, 1, 0x1A, i + 4);
            } else {
                overrideUIPartTexture(item, 155 + i, 1, 0x1A, i);
            }
            CSS_SCENE_RECORD_AT(i, 43)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 39)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 155)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(i, 43)->anchorSub = charGridAnchors[charSelectStruct.cursorPos[i]];
            CSS_SCENE_RECORD_AT(i, 39)->anchorSub = charGridAnchors[charSelectStruct.cursorPos[i]];
            CSS_SCENE_RECORD_AT(i, 155)->anchorSub = charGridAnchors[charSelectStruct.cursorPos[i]];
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

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (charSelectStruct.cursorTimer[i] != 0) {
            charSelectStruct.cursorTimer[i]--;
        }
    }
    return;

remove:
    charSelectStruct.charGridFromCaptains = 0;
    charSelectStruct.gridClose[GRID_CHARACTERS] = GRID_CLOSE_DONE;
    removeGraphicsElementFromScene(item);
    removeCurrentDrawingItem();
}

void charGrid_init(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s32 i;
    s32 j;
    s32 icon;
    s8 team;

    if (charSelectStruct.captainGridActive == 1) {
        return;
    }

    addGraphicsElementToScene(item, charGridUIRecords);
    if (charSelectStruct.charGridFromCaptains == 1) {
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
            overrideUIPartTexture(item, 47 + i, 1, 0x19, icon);
            CSS_SCENE_RECORD_AT(47, i)->anchorSub = charGridAnchors[i];
            if (charSelectStruct.charGridFromCaptains == 1) {
                for (j = 0; j < NUM_CAPTAINS; j++) {
                    if (captainCharIDs[j] == icon) {
                        CSS_SCENE_RECORD_AT(47, i)->frame = 5 << 16;
                        CSS_SCENE_RECORD_AT(47, i)->playMode = UI_PLAY_STOP;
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
        CSS_SCENE_RECORD_AT(119, i)->anchorSub = charGridAnchors[i];
        if (charSelectStruct.slotTeam[i] >= 0) {
            CSS_SCENE_RECORD_AT(47, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(47, i)->playMode = UI_PLAY_STOP;
            CSS_SCENE_RECORD_AT(3, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(3, i)->playMode = UI_PLAY_STOP;
            CSS_SCENE_RECORD_AT(119, i)->flags |= UI_FLAG_VISIBLE;
            CSS_SCENE_RECORD_AT(119, i)->frame = 25 << 16;
            CSS_SCENE_RECORD_AT(119, i)->playMode = UI_PLAY_STOP;
            team = charSelectStruct.slotTeam[i];
            if (charSelectStruct.markerVariant[team] != 0) {
                overrideUIPartTexture(item, 119 + i, 1, 0x1A, team + 4);
            } else {
                overrideUIPartTexture(item, 119 + i, 1, 0x1A, team);
            }
        }
    }

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        CSS_SCENE_RECORD_AT(43, i)->frame = i << 16;
        if (charSelectStruct.markerVariant[i] != 0) {
            overrideUIPartTexture(item, 155 + i, 1, 0x1A, i + 4);
        } else {
            overrideUIPartTexture(item, 155 + i, 1, 0x1A, i);
        }
    }

    charSelectStruct.gridClose[GRID_CHARACTERS] = GRID_CLOSE_NONE;
    charSelectStruct.gridFlags[GRID_FLAG_READY] = 0;
    CSS_CAPTAIN_SCENE_PHASE = CSS_GRID_PHASE_OPENING;
    currentDrawingItem->func = charGrid_update;
}

void resetCharGridTransitions(void) {
    charSelectStruct.captainGridActive = 0;
    charSelectStruct.charGridFromCaptains = 0;
    charSelectStruct.captainGridFromCharacters = 0;
    charSelectStruct.gridClose[GRID_CHARACTERS] = GRID_CLOSE_NONE;
    charSelectStruct.gridClose[GRID_CAPTAINS] = GRID_CLOSE_NONE;
    charSelectStruct.gridClose[GRID_CHALLENGE_CAPTAINS] = GRID_CLOSE_NONE;
}
