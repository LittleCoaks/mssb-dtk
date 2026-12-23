#ifndef __MENUS_CHALLENGE_CHALLENGE_CHARACTER_PROGRESS_H_
#define __MENUS_CHALLENGE_CHALLENGE_CHARACTER_PROGRESS_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

s32 challenge_getVariantClass(s32 charID);
BOOL challenge_isPrimaryVariant(s32 charID);
void challenge_unlockSuperstars(void);
void challenge_applyNewSuperstars(void);
void challenge_findNewSuperstars(void);
void challenge_listNewSuperstars(void);
void challenge_updateSuperstars(void);
void challenge_clearSuperstars(void);
BOOL challenge_isMapCaptainUnrecruited(s32 charIdx);
void challenge_commitCharacterProgress(void);
BOOL challenge_findNewlyEarnedStars(void);
void challenge_restoreStarMissions(void);
void challenge_restoreScoutFlags(void);
void challenge_backupStarMissions(void);
void challenge_backupScoutFlags(void);
void fn_2_460EC(s32 team);
void fn_2_460F0(void);
void fn_2_460F4(void);
void challenge_saveCarryOver(void);
void challenge_restoreCarryOver(void);
void challenge_setRecruited(s32 charID);
void challenge_initShownMissions(void);
void challenge_resetRecruits(void);
void challenge_linkScoutFlagTables(void);
void challenge_initCharacterTrackers(void);
BOOL fn_2_46C24(void);
void challenge_spawnParticleBurst(s32 unused, Vec *pos);

#endif // !__MENUS_CHALLENGE_CHALLENGE_CHARACTER_PROGRESS_H_
