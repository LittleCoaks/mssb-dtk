#ifndef __MENUS_CHALLENGE_CHALLENGE_STAR_MISSIONS_H_
#define __MENUS_CHALLENGE_CHALLENGE_STAR_MISSIONS_H_

#include "mssbTypes.h"

// Element of the saved-lineup style sort in sortEntriesByKey.
typedef struct _SortEntry {
    /*0x0*/ s32 key;
    /*0x4*/ s32 value;
} SortEntry; // size: 0x8

void challenge_showMinigameAndCoinMissions(void);
void challenge_showRecruitAndCaptainMissions(void);
void challenge_showSecretMapMissions(void);
void challenge_showMissionsByStarCountSkipShown(void);
void challenge_showDifficultyAndLineupMissions(void);
void challenge_showMissionsByStarCount(void);
void challenge_checkCoinMissions(void);
void challenge_checkEventResultMissions(void);
void challenge_checkClearMissions(void);
void challenge_checkShopPurchaseMissions(void);
void challenge_checkStarItemMissions(void);
void challenge_checkPlayedWithoutKoopaGreen(void);
BOOL challenge_isInSavedLineup(int charID);
BOOL challenge_lineupHasMarioAndLuigi(void);
BOOL challenge_lineupHasFiveToads(void);
void sortEntriesByKey(SortEntry *entries);
void challenge_buildEndingTeamLists(void);
int countCharacterStarMissions(int charIdx);

#endif // !__MENUS_CHALLENGE_CHALLENGE_STAR_MISSIONS_H_
