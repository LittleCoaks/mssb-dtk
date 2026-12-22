#ifndef __MENUS_CHALLENGE_CHALLENGE_RESULTS_H_
#define __MENUS_CHALLENGE_CHALLENGE_RESULTS_H_

#include "mssbTypes.h"

void challenge_applyBowserJrResult(void);
void challenge_readEventResult(void);
void challenge_updateAllCaptainsCleared(void);
void challenge_markCleared(void);
s16 challenge_getOpponentNode(s32 index);
s16 challenge_getStartNode(s32 index);
void challenge_buildRecruitMask(void);
void challenge_activateShopItems(void);
void challenge_setToyFieldSettings(void);
void challenge_setMinigameSettings(void);
void challenge_setBowserJrToyFieldSettings(void);
void challenge_setBowserJrMinigameSettings(void);
void challenge_setBowserJrMatchSettings(void);
void challenge_setCaptainMatchSettings(void);
void challenge_prepareToyField(void);
void challenge_prepareMinigame(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_RESULTS_H_
