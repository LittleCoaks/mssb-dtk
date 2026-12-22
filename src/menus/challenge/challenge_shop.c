#include "menus/challenge/challenge_shop.h"
#include "main/system/scene_task_list.h"
#include "menus/challenge/challenge_work.h"
#include "static/UnknownHomes_Static.h"
#define SQRT2_LINKAGE static
#include "game/UnknownHomes_Game.h"
#include "menus/challenge/challenge_tables.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_text_3C03C
#include "header_rep_data.h"

typedef enum ShopSlotState {
    SHOP_SLOT_AVAILABLE,
    SHOP_SLOT_PURCHASED,
    SHOP_SLOT_LOCKED,
} ShopSlotState;

extern MenuWorkBuffer *menuWork;
extern ChallengeState *challengeState;
extern LargeMenuTable *largeMenuTable;
extern SmallMenuTable *smallMenuTable;
extern s16 challengeEndingOverlayCloseFrames[][6];
extern u8 lbl_800EFBA4[];

void menuCamera_setEyeFollowsSlot(s32 arg);
void menuCamera_setFollowSlot(s32 arg);
void menuCamera_setSpringPreset(s32 arg);
void menuCamera_setPreset(u8 value);
void challenge_listNewStarItems(void);
void challengeMapActor_setState(s32 index, u8 state);
s32 playMenuSound(s32 arg);
void challenge_buildEndingTeamLists(void);
void challenge_listNewSuperstars(void);
void challenge_applyNewSuperstars(void);
int challenge_countRecruitedCharacters(void);
int challenge_isCharRecruited(int charID);
void playStream(u8 streamId);
void challenge_backupOwnedItems(void);
void challenge_backupStarMissions(void);
void challenge_showMissionsByStarCount(void);
void challenge_checkShopPurchaseMissions(void);
void challenge_checkStarItemMissions(void);
void menuMessage_start(s32 arg);
void menuMessage_setScript(s16 arg0, s16 arg1);
void challenge_addCoins(s32 delta);
void menuList_moveCursor(s16 *a, s16 *b, s16 c, s32 d, s32 e);
void mapEvent_countCoinsDown(void);
void menuMessage_closeWindowsTask(void);
void sndFXStartEx(s32 fid, u8 vol, u8 pan, u8 studio);

static inline u16 pressedButtons(void) {
    return g_PadInput[menuWork->activePort].trg;
}

static inline void endIfSkipped(ChallengeTask *item) {
    if (menuWork->skipEvent == 1) {
        ((ChallengeTask *)currentDrawingItem)->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
    }
}

static inline void setNextAreaIfOpen(s16 area, s32 node) {
    ChallengeMapNode *nodes = (ChallengeMapNode *)challengeState->_40EE;

    if (area == nodes[node].area && nodes[node].state == 1) {
        menuWork->nextArea = area;
    }
}

#define CHALLENGE_FLAG(k) (challengeState->itemOwned[k])

#define CHALLENGE_FLAGS_ALL_SET() \
    (CHALLENGE_FLAG(0) && CHALLENGE_FLAG(1) && CHALLENGE_FLAG(2) && CHALLENGE_FLAG(3) && \
           CHALLENGE_FLAG(4) && CHALLENGE_FLAG(5) && CHALLENGE_FLAG(6) && CHALLENGE_FLAG(7) && \
           CHALLENGE_FLAG(8) && CHALLENGE_FLAG(9) && CHALLENGE_FLAG(10) && CHALLENGE_FLAG(11) && \
           CHALLENGE_FLAG(12) && CHALLENGE_FLAG(13) && CHALLENGE_FLAG(14) && CHALLENGE_FLAG(15) && \
           CHALLENGE_FLAG(16) && CHALLENGE_FLAG(17) && CHALLENGE_FLAG(18))

static inline void setIfNotRecruited(s32 index, s32 charID) {
    if (challenge_isCharRecruited(charID) == 0) {
        menuWork->shopSlots[index] = SHOP_SLOT_LOCKED;
    }
}

static inline void showSlotMessage(void) {
    s16 slot = menuWork->shopSelected;

    if (menuWork->shopSlots[slot] == SHOP_SLOT_LOCKED) {
        menuMessage_setScript(0x26C, 0);
    } else {
        menuMessage_setScript(slot + 0x26D, 0);
    }
}

static inline u16 repeatButtons(void) {
    return g_PadInput[menuWork->activePort].rep;
}

void challenge_waitForAOrBTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    s8 phase = item->phase;

    switch (phase) {
    case 0:
        item->timer = 0x14;
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) {
            item->phase = 2;
        }
        break;
    case 2:
        if (pressedButtons() & (INPUT_BUTTON_A | INPUT_BUTTON_B)) {
            item->timer = 0x32;
            item->phase = 3;
        }
        break;
    case 3:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }

    endIfSkipped(item);
}

void challenge_showFirstClearNoticeTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    s8 phase = item->phase;

    switch (phase) {
    case 0:
        SHOW_GROUP(ENDING_GROUP_FIRST_CLEAR_NOTICE) = 1;
        item->timer = 0x10;
        playMenuSound(0x38);
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) {
            item->phase = 2;
        }
        break;
    case 2:
        if (pressedButtons() & (INPUT_BUTTON_A | INPUT_BUTTON_B)) {
            HIDE_GROUP(ENDING_GROUP_FIRST_CLEAR_NOTICE) = 1;
            item->timer = 0x10;
            item->phase = 3;
        }
        break;
    case 3:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }

    endIfSkipped(item);
}

void challenge_showHardestClearNoticeTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    s8 phase = item->phase;

    switch (phase) {
    case 0:
        SHOW_GROUP(ENDING_GROUP_HARDEST_CLEAR_NOTICE) = 1;
        item->timer = 0x10;
        playMenuSound(0x38);
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) {
            item->phase = 2;
        }
        break;
    case 2:
        if (pressedButtons() & (INPUT_BUTTON_A | INPUT_BUTTON_B)) {
            HIDE_GROUP(ENDING_GROUP_HARDEST_CLEAR_NOTICE) = 1;
            item->timer = 0x10;
            item->phase = 3;
        }
        break;
    case 3:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }

    endIfSkipped(item);
}

void challenge_showCaptainUnlockedTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    u8 *settings = (u8 *)&g_d_GameSettings;
    s8 phase = item->phase;

    switch (phase) {
    case 0: {
        u8 *flag = settings + challengeCaptainUnlockIndex[challengeState->captain];

        if (*(flag += OFFSET_OF(GameInitVariables, characterUnlocked)) == 0) {
            *flag = 1;
            SHOW_GROUP(ENDING_GROUP_CAPTAIN_UNLOCKED) = 1;
            item->timer = 0x10;
            playMenuSound(0x38);
            item->phase = 1;
        } else {
            item->phase = 3;
        }
        break;
    }
    case 1:
        if (item->timer-- == 0) {
            item->phase = 2;
        }
        break;
    case 2:
        if (pressedButtons() & (INPUT_BUTTON_A | INPUT_BUTTON_B)) {
            HIDE_GROUP(ENDING_GROUP_CAPTAIN_UNLOCKED) = 1;
            item->timer = 0x10;
            item->phase = 3;
        }
        break;
    case 3:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }

    endIfSkipped(item);
}

void challenge_showEndingTeamTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    s8 phase = item->phase;

    switch (phase) {
    case 0:
        challenge_buildEndingTeamLists();
        SHOW_GROUP(ENDING_GROUP_TEAM) = 1;
        item->timer = 0x12C;
        item->phase = 1;
        break;
    case 1:
        if (item->timer == 0x118) {
            playMenuSound(0x44);
        }
        if (item->timer-- == 0) {
            item->timer = 0x64;
            item->phase = 2;
        }
        break;
    case 2:
        if (item->timer-- == 0) {
            largeMenuTable->flags[MENU_REQUEST_REFRESH][ENDING_GROUP_TEAM] = 1;
            smallMenuTable->flags[MENU_REQUEST_SHOW][1] = 1;
            item->timer = challengeEndingOverlayCloseFrames[challengeState->difficulty][challengeState->captain];
            item->phase = 3;
        }
        break;
    case 3:
        if (item->timer == 0x32) {
            playMenuSound(challengeCaptainWinVoices[challengeState->captain]);
        }
        if (item->timer == 0x32) {
            playStream(0xC);
        }
        if (item->timer-- == 0) {
            item->timer = 0xB4;
            item->phase = 4;
        }
        break;
    case 4:
        if (item->timer-- == 0) {
            item->timer = 0x32;
            item->phase = 5;
        }
        break;
    case 5:
        if (item->timer-- == 0) {
            item->phase = 6;
        }
        break;
    case 6:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }

    endIfSkipped(item);
}

void challenge_showNewSuperstarsTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    s8 phase = item->phase;

    switch (phase) {
    case 0:
        challenge_listNewSuperstars();
        menuWork->newSuperstarSelected = 0;
        item->timer = 1;
        if (menuWork->newSuperstarCount == 0) {
            item->phase = 6;
        } else {
            item->phase = 1;
        }
        break;
    case 1:
        if (item->timer-- == 0) {
            item->phase = 2;
        }
        break;
    case 2:
        if ((s8)challengeState->_44F3[0x44F4 - 0x44F3] != 0) {
            SHOW_GROUP(ENDING_GROUP_NEW_SUPERSTAR) = 1;
        } else {
            SHOW_GROUP(MAP_GROUP_NEW_SUPERSTAR) = 1;
        }
        item->timer = 0xC;
        playMenuSound(0x38);
        item->phase = 3;
        break;
    case 3:
        if (item->timer-- == 0) {
            item->phase = 4;
        }
        break;
    case 4:
        if (pressedButtons() & (INPUT_BUTTON_A | INPUT_BUTTON_B)) {
            if ((s8)challengeState->_44F3[0x44F4 - 0x44F3] != 0) {
                HIDE_GROUP(ENDING_GROUP_NEW_SUPERSTAR) = 1;
            } else {
                HIDE_GROUP(MAP_GROUP_NEW_SUPERSTAR) = 1;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            item->timer = 0xC;
            item->phase = 5;
        }
        break;
    case 5:
        menuWork->newSuperstarSelected++;
        if (menuWork->newSuperstarCount <= menuWork->newSuperstarSelected) {
            item->phase = 6;
        } else {
            item->phase = 2;
        }
        break;
    case 6:
        challenge_applyNewSuperstars();
        ((ChallengeTask *)currentDrawingItem)->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }

    endIfSkipped(item);
}

void challengeShop_task(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;

    switch (item->phase) {
    case 0:
        challenge_backupOwnedItems();
        challenge_backupStarMissions();
        challengeShop_updateSlots();
        menuWork->shopSelected = CHALLENGE_SHOP_ITEM_NICE_BAT;
        menuWork->shopScroll = 0;
        menuWork->shopCursorRow = 0;
        menuWork->shopItemCount = CHALLENGE_SHOP_ITEM_COUNT;
        item->timer = 0x12;
        SHOW_GROUP(MAP_GROUP_SHOP) = 1;
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) {
            showSlotMessage();
            item->phase = 2;
        }
        break;
    case 2:
        if (repeatButtons() == INPUT_BUTTON_UP || repeatButtons() == INPUT_BUTTON_DOWN) {
            largeMenuTable->flags[MENU_REQUEST_REFRESH][MAP_GROUP_SHOP] = 1;
            menuList_moveCursor(&menuWork->shopCursorRow, &menuWork->shopScroll, menuWork->shopItemCount, 6, 9);
            menuWork->shopSelected = menuWork->shopCursorRow + menuWork->shopScroll;
            showSlotMessage();
            item->phase = 3;
        } else {
            u16 buttons;

            menuWork->shopSelected = menuWork->shopCursorRow + menuWork->shopScroll;
            buttons = pressedButtons();
            if (buttons & INPUT_BUTTON_A) {
                s16 slot = menuWork->shopSelected;

                if (menuWork->shopSlots[slot] == SHOP_SLOT_LOCKED) {
                    menuMessage_setScript(0x267, 0);
                    sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                } else if (menuWork->shopSlots[slot] == SHOP_SLOT_PURCHASED) {
                    menuMessage_setScript(0x269, 0);
                    sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                } else if (menuWork->shopSlots[slot] == SHOP_SLOT_AVAILABLE &&
                           challengeShopItemPrices[slot][challengeState->difficulty] >
                               challengeState->coins) {
                    menuMessage_setScript(0x268, 0);
                    sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                } else if (challengeState->currentShopItem == slot && challengeShopItemIsEquippable[slot] == 1) {
                    menuMessage_setScript(0x269, 0);
                    sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                } else {
                    item->phase = 7;
                }
            } else if (buttons & INPUT_BUTTON_B) {
                sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
                HIDE_GROUP(MAP_GROUP_SHOP) = 1;
                item->phase = 9;
            }
        }
        break;
    case 7:
        if (challengeState->currentShopItem == -1 || challengeShopItemIsEquippable[menuWork->shopSelected] == 0) {
            menuMessage_start(0x264);
        } else {
            menuMessage_start(0x265);
        }
        item->childResult = 0;
        item->phase = 8;
        break;
    case 8:
        if (item->childResult == 1 && menuWork->choice == 0) {
            largeMenuTable->flags[MENU_REQUEST_RELOAD][MAP_GROUP_SHOP] = 1;
            menuMessage_setScript(0x26A, 0);
            if (challengeShopItemIsEquippable[menuWork->shopSelected] == 1) {
                largeMenuTable->flags[MENU_REQUEST_RELOAD][MAP_GROUP_HUD_HELD_ITEM] = 1;
                challengeState->_4446[4] = 1;
                challengeState->currentShopItem = menuWork->shopSelected;
            }
            challengeState->itemOwned[menuWork->shopSelected] = 1;
            challengeShop_updateSlots();
            if (menuWork->shopSelected == CHALLENGE_SHOP_ITEM_SECRET_MAP) {
                menuWork->secretMapBought = 1;
            }
            menuWork->boughtShopItem = 1;
            menuWork->lastBoughtItem = menuWork->shopSelected;
            menuWork->playingSound = playMenuSound(0xC);
            item->timer = 0x10;
            item->phase = 4;
        } else if (item->childResult == 1 && menuWork->choice == 1) {
            showSlotMessage();
            item->phase = 2;
        }
        break;
    case 3:
        item->phase = 2;
        break;
    case 4:
        if (item->timer-- == 0) {
            item->phase = 5;
        }
        break;
    case 5:
        challenge_addCoins(-challengeShopItemPrices[menuWork->shopSelected][challengeState->difficulty]);
        if (*(s16 *)challengeState->_43BE > 0) {
            ChallengeTask *node = (ChallengeTask *)insertSceneTask(mapEvent_countCoinsDown, 2);

            node->phase = 0;
            item->childResult = 0;
        } else {
            item->childResult = 1;
        }
        item->phase = 6;
        break;
    case 6:
        if (item->childResult == 1) {
            if (challengeShopItemIsEquippable[menuWork->shopSelected] == 1) {
                challengeState->previousShopItem = challengeState->currentShopItem;
            }
            item->phase = 2;
        }
        break;
    case 9:
        challenge_checkStarItemMissions();
        challenge_checkShopPurchaseMissions();
        challenge_showMissionsByStarCount();
        menuMessage_start(0x26B);
        item->childResult = 0;
        item->phase = 0xA;
        break;
    case 10:
        if (item->childResult == 1) {
            ChallengeTask *node;

            HIDE_GROUP(MAP_GROUP_WINDOW_0) = 1;
            HIDE_GROUP(MAP_GROUP_WINDOW_0_ARROW) = 1;
            HIDE_GROUP(MAP_GROUP_WINDOW_0_PORTRAIT) = 1;
            menuWork->accentKind[0] = 0;
            menuWork->windowVisible[0] = 0;
            HIDE_GROUP(MAP_GROUP_CHOICES) = 1;
            HIDE_GROUP(MAP_GROUP_WINDOW_0_TEXT) = 1;
            HIDE_GROUP(MAP_GROUP_WINDOW_1_TEXT) = 1;
            node = (ChallengeTask *)insertSceneTask(menuMessage_closeWindowsTask, 2);
            node->phase = 0;
            item->childResult = 0;
            item->phase = 0xB;
        }
        break;
    case 11:
        if (item->childResult == 1) {
            ChallengeTask *node = (ChallengeTask *)insertSceneTask(challengeShop_showNewStarItemsTask, 2);

            node->phase = 0;
            item->childResult = 0;
            item->phase = 0xC;
        }
        break;
    case 12:
        if (item->childResult == 1) {
            item->parent->childResult = 1;
            removeCurrentDrawingItem();
            item->phase = 0;
        }
        break;
    }

    endIfSkipped(item);
}

void challengeShop_updateSlots(void) {
    s32 i;

    for (i = 0; i < CHALLENGE_SHOP_ITEM_COUNT; i++) {
        menuWork->shopSlots[i] = SHOP_SLOT_AVAILABLE;
    }

    challenge_countRecruitedCharacters();

    for (i = 0; i < CHALLENGE_SHOP_ITEM_COUNT; i++) {
        if (challengeShopItemIsEquippable[i] == 1) {
            if (i == CHALLENGE_SHOP_ITEM_BUDDY_EMBLEM && challengeState->_4423[0x442C - 0x4423] == 0) {
                menuWork->shopSlots[i] = SHOP_SLOT_LOCKED;
            } else if (i == CHALLENGE_SHOP_ITEM_SUPERSTAR && !CHALLENGE_FLAGS_ALL_SET()) {
                menuWork->shopSlots[i] = SHOP_SLOT_LOCKED;
            }
        } else if (challengeShopItemIsEquippable[i] == 0 && challengeState->itemOwned[i] == 1) {
            menuWork->shopSlots[i] = SHOP_SLOT_PURCHASED;
        } else if (challengeShopItemIsEquippable[i] == 0 && challengeState->itemOwned[i] == 0) {
            switch (i) {
            case CHALLENGE_SHOP_ITEM_RED_FIREBALL:
                setIfNotRecruited(i, CHAR_ID_MARIO);
                break;
            case CHALLENGE_SHOP_ITEM_LOVELY_HEART:
                setIfNotRecruited(i, CHAR_ID_PEACH);
                break;
            case CHALLENGE_SHOP_ITEM_GNARLY_GARLIC:
                setIfNotRecruited(i, CHAR_ID_WARIO);
                break;
            case CHALLENGE_SHOP_ITEM_EGG:
                setIfNotRecruited(i, CHAR_ID_YOSHI);
                break;
            case CHALLENGE_SHOP_ITEM_KING_BANANA:
                setIfNotRecruited(i, CHAR_ID_DK);
                break;
            case CHALLENGE_SHOP_ITEM_BULLET_BILL:
                setIfNotRecruited(i, CHAR_ID_BOWSER);
                break;
            case CHALLENGE_SHOP_ITEM_GREEN_FIREBALL:
                setIfNotRecruited(i, CHAR_ID_LUIGI);
                break;
            case CHALLENGE_SHOP_ITEM_PRETTY_FLOWERS:
                setIfNotRecruited(i, CHAR_ID_DAISY);
                break;
            case CHALLENGE_SHOP_ITEM_WHISKERED_EGGPLANT:
                setIfNotRecruited(i, CHAR_ID_WALUIGI);
                break;
            case CHALLENGE_SHOP_ITEM_PINK_EGG:
                setIfNotRecruited(i, CHAR_ID_BIRDO);
                break;
            case CHALLENGE_SHOP_ITEM_CHIMP_BANANA:
                setIfNotRecruited(i, CHAR_ID_DIDDY);
                break;
            case CHALLENGE_SHOP_ITEM_JR_MASK:
                setIfNotRecruited(i, CHAR_ID_BOWSERJR);
                break;
            case CHALLENGE_SHOP_ITEM_SECRET_MAP:
                if (challengeState->_4423[0x4428 - 0x4423] != 0x1F) {
                    menuWork->shopSlots[i] = SHOP_SLOT_LOCKED;
                }
                break;
            }
        }
    }
}

void challengeShop_showNewStarItemsTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    s8 phase = item->phase;

    switch (phase) {
    case 0:
        menuWork->newStarItemIndex = 0;
        challenge_listNewStarItems();
        if (menuWork->newStarItemCount > 0) {
            item->timer = 1;
            item->phase = 1;
        } else {
            item->phase = 7;
        }
        break;
    case 1:
        if (item->timer-- == 0) {
            item->phase = 2;
        }
        break;
    case 2:
        SHOW_GROUP(MAP_GROUP_NEW_STAR_ITEM) = 1;
        playMenuSound(0x38);
        item->timer = 0xA;
        item->phase = 3;
        break;
    case 3:
        if (item->timer-- == 0) {
            item->phase = 4;
        }
        break;
    case 4: {
        u16 buttons = pressedButtons();

        if (buttons & INPUT_BUTTON_A) {
            HIDE_GROUP(MAP_GROUP_NEW_STAR_ITEM) = 1;
            item->timer = 0xA;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            item->phase = 5;
        } else if (buttons & INPUT_BUTTON_B) {
            HIDE_GROUP(MAP_GROUP_NEW_STAR_ITEM) = 1;
            item->timer = 0xA;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            item->phase = 5;
        }
        break;
    }
    case 5:
        if (item->timer-- == 0) {
            menuWork->newStarItemIndex++;
            if (menuWork->newStarItemIndex == menuWork->newStarItemCount) {
                item->phase = 7;
            } else {
                item->phase = 2;
            }
        }
        break;
    case 6:
        break;
    case 7:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }

    endIfSkipped(item);
}

void challenge_meetMinigameOpponentTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    s8 phase = item->phase;

    switch (phase) {
    case 0:
        item->timer = 1;
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) {
            ChallengeState *challenge = challengeState;
            s32 opponent = challenge->_4420[0];

            if (challenge->_4423[0x4431 - 0x4423 + opponent] == 0) {
                challenge->_4423[0x4431 - 0x4423 + opponent] = 1;
                item->timer = 0x3C;
                challengeMapActor_setState(challengeState->opponentCaptain, 0xF);
                item->phase = 2;
            } else {
                item->phase = 3;
            }
        }
        break;
    case 2:
        if (item->timer-- == 0) {
            item->phase = 3;
        }
        break;
    case 3:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }

    endIfSkipped(item);
}

void challenge_panToNextAreaTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    s8 phase = item->phase;

    switch (phase) {
    case 0:
        item->timer = 1;
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) {
            s16 area = challengeAreaOrder[challengeState->captain][challengeState->stage + 1];
            s32 k;

            menuWork->nextArea = -1;
            if (challengeAreaOrder[challengeState->captain][challengeState->stage] != 5) {
                for (k = 0; k < CHALLENGE_MAP_NODE_COUNT; k++) {
                    setNextAreaIfOpen(area, k);
                }
            }

            if (menuWork->nextArea != -1) {
                menuCamera_setPreset(0xB);
                menuCamera_setFollowSlot(menuWork->nextArea + 7);
                menuCamera_setEyeFollowsSlot(1);
                menuCamera_setSpringPreset(1);
                item->timer = 0x3C;
                item->phase = 2;
            } else {
                item->phase = 3;
            }
        }
        break;
    case 2:
        if (item->timer-- == 0) {
            item->phase = 3;
        }
        break;
    case 3:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }

    endIfSkipped(item);
}

void challenge_panToPlayerTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    s8 phase = item->phase;

    switch (phase) {
    case 0:
        item->timer = 1;
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) {
            menuCamera_setPreset(0xB);
            menuCamera_setFollowSlot(0);
            menuCamera_setEyeFollowsSlot(1);
            menuCamera_setSpringPreset(1);
            item->timer = 0x14;
            item->phase = 2;
        }
        break;
    case 2:
        if (item->timer-- == 0) {
            item->phase = 3;
        }
        break;
    case 3:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }

    endIfSkipped(item);
}
