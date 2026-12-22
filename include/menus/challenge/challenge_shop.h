#ifndef __MENUS_CHALLENGE_CHALLENGE_SHOP_H_
#define __MENUS_CHALLENGE_CHALLENGE_SHOP_H_

#include "mssbTypes.h"

typedef enum ShopSlotState {
    SHOP_SLOT_AVAILABLE,
    SHOP_SLOT_PURCHASED,
    SHOP_SLOT_LOCKED,
} ShopSlotState;

void challenge_panToPlayerTask(void);
void challenge_panToNextAreaTask(void);
void challenge_meetMinigameOpponentTask(void);
void challengeShop_showNewStarItemsTask(void);
void challengeShop_updateSlots(void);
void challengeShop_task(void);
void challenge_showNewSuperstarsTask(void);
void challenge_showEndingTeamTask(void);
void challenge_showCaptainUnlockedTask(void);
void challenge_showHardestClearNoticeTask(void);
void challenge_showFirstClearNoticeTask(void);
void challenge_waitForAOrBTask(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_SHOP_H_
