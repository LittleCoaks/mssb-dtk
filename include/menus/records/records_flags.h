#ifndef __MENUS_RECORDS_RECORDS_FLAGS_H_
#define __MENUS_RECORDS_RECORDS_FLAGS_H_

#include "mssbTypes.h"

// Trophies on the Records trophy page. records_refreshTrophies fills one per Challenge difficulty
// (UnlockFlags.challengeCleared[captain][difficulty]).
#define RECORDS_TROPHY_COUNT 4

extern u8 recordsTrophyWon[RECORDS_TROPHY_COUNT];
extern s8 trophyModelLayout;

#endif // !__MENUS_RECORDS_RECORDS_FLAGS_H_
