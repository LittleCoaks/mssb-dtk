#include "menus/challenge/challenge_player_growth.h"
#include "main/system/scene_task_list.h"
#include "menus/system/menu_work_buffer.h"
#define SQRT2_LINKAGE static
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/star_mission_data.h"
#include "main/ui/File_0x800204cc.h"
#include "main/challenge/challenge_progress.h"
#include "menus/challenge/challenge_character_progress.h"
#include "menus/character_select/character_select_overlay.h"
#include "menus/challenge/challenge_work.h"
#include "main/frontend/menu_header.h"
#include "menus/challenge/challenge_tables.h"

void mapObject_setState(s32 slot, u8 value);
s32 playMenuSound(s32 value);
void challenge_setCoinResultLines(void);
s16 starMenuLastCells[][2] = { { 3, 0 }, { 2, 1 }, { 3, 1 }, { 4, 1 } };
extern u8 menuFxVolumes[];
s32 sndFXStartEx(u16 soundId, u8 volume, u8 pan, u8 studio);

extern s16 recordsGridToRecordsCharacter[];
extern s16 growthGridToRecordsCharacter[];
extern E(u8, CHAR_ID) recordsCharacterToCharID[];
extern SceneChangeState sceneTransition;
void initMenuHeaderScene(void);


static inline void setStarListFlag(s32 row) {
    if (challengeState->isEndingScene == 0) largeMenuTable->flags[row][MAP_GROUP_STAR_LIST] = TRUE;
    else largeMenuTable->flags[row][ENDING_GROUP_STAR_LIST] = TRUE;
}

static inline void finishCancelledItem(ChallengeTask *item) {
    if (menuWork->skipEvent == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
    }
}

static inline u16 pressedButtons(void) {
    return g_PadInput[menuWork->activePort].trg;
}

static inline u16 repeatButtons(void) {
    return g_PadInput[menuWork->activePort].rep;
}

static inline void setMenu(s32 menu) {
    menuNumber.screen = menu;
    menuNumber.prevLabel = menuNumber.label;
    menuNumber.label = menuHeaderScreens[menu].label;
}

static inline void updateRecordGridCursor(void) {
    u16 pad = repeatButtons();

    if (pad & INPUT_BUTTON_LEFT) {
        menuWork->gridColumn--;
        if (menuWork->gridColumn == 0 && (menuWork->gridRow == 0 || menuWork->gridRow == 5)) {
            menuWork->gridColumn = 4;
        } else if (menuWork->gridColumn < 0) {
            menuWork->gridColumn = 5;
        }
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    } else if (pad & INPUT_BUTTON_RIGHT) {
        menuWork->gridColumn++;
        if (menuWork->gridColumn == 5 && (menuWork->gridRow == 0 || menuWork->gridRow == 5)) {
            menuWork->gridColumn = 1;
        } else if (menuWork->gridColumn > 5) {
            menuWork->gridColumn = 0;
        }
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    }
    pad = repeatButtons();
    if (pad & INPUT_BUTTON_UP) {
        menuWork->gridRow--;
        if (menuWork->gridRow == 0 && (menuWork->gridColumn == 0 || menuWork->gridColumn == 5)) {
            menuWork->gridRow = 4;
        } else if (menuWork->gridRow < 0) {
            menuWork->gridRow = 5;
        }
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    } else if (pad & INPUT_BUTTON_DOWN) {
        menuWork->gridRow++;
        if (menuWork->gridRow == 5 && (menuWork->gridColumn == 0 || menuWork->gridColumn == 5)) {
            menuWork->gridRow = 1;
        } else if (menuWork->gridRow > 5) {
            menuWork->gridRow = 0;
        }
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    }
    menuWork->gridCharacter = recordsGridToRecordsCharacter[menuWork->gridColumn + menuWork->gridRow * 6];
}

// .text:0x0003BC24 size:0x164 mapped:0x8067ACB8
void challenge_openSecretMapTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    switch (item->phase) {
    case 0:
        challengeState->secretMapUsed = TRUE;
        item->timer = 60;
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) {
            mapObject_placeOnMap(MAP_OBJECT_WARP_A);
            mapObject_setState(MAP_OBJECT_WARP_A, MAP_OBJECT_STATE_WARP_APPEAR);
            mapObject_placeOnMap(MAP_OBJECT_WARP_B);
            mapObject_setState(MAP_OBJECT_WARP_B, MAP_OBJECT_STATE_SHOW);
            mapObject_placeOnMap(MAP_OBJECT_27);
            mapObject_setState(MAP_OBJECT_27, MAP_OBJECT_STATE_LOOP_ANIM);
            playMenuSound(0x42);
            item->timer = 180;
            item->phase = 2;
        }
        break;
    case 2:
        if (item->timer-- == 0) item->phase = 3;
        break;
    case 3:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }
    finishCancelledItem(item);
}

// .text:0x0003BA40 size:0x1E4 mapped:0x8067AAD4
void challenge_showCoinResultsTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    s32 i;
    switch (item->phase) {
    case 0:
        item->timer = 60;
        challenge_setCoinResultLines();
        for (i = 0; i < 5; i++) SHOW_GROUP(31 + i) = TRUE;
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) item->phase = 2;
        break;
    case 2:
        if (pressedButtons() &
            (INPUT_BUTTON_A | INPUT_BUTTON_B)) {
            item->timer = 50;
            for (i = 0; i < 5; i++) HIDE_GROUP(31 + i) = TRUE;
            item->phase = 3;
        }
        break;
    case 3:
        if (item->timer-- == 0) item->phase = 4;
        break;
    case 4:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }
    finishCancelledItem(item);
}

// .text:0x0003AF08 size:0xB38 mapped:0x80679F9C
void challenge_playerGrowthTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    s32 i, count;
    u16 buttons;
    switch (item->phase) {
    case 0:
        for (i = 0; i < CHALLENGE_SHOP_ITEM_COUNT; i++) {
        }
        count = 0;
        for (i = 0; i < CHALLENGE_SHOP_ITEM_COUNT; i++) {
            if (challengeState->itemOwned[i] == TRUE && challengeShopItemIsEquippable[i] == 0)
                menuWork->itemList[count++] = TRUE;
        }
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
        item->phase = 1;
        break;
    case 1:
        if (sceneTransition.covered) item->phase = 2;
        break;
    case 2:
        menuWork->page = 6;
        challengeState->screenMode = 2;
        menuWork->gridCharacter = 0;
        menuWork->gridColumn = 1;
        menuWork->gridRow = 0;
        SHOW_GROUP(US_JP(49, 48)) = TRUE;
        SHOW_GROUP(MAP_GROUP_GROWTH_PAGE_ARROWS) = TRUE;
        menuNumber.unk3 = challengeState->difficulty;
        insertSceneTask(initMenuHeaderScene, 0);
        menuNumber.screen = MENU_HEADER_CHALLENGE_PLAYER_GROWTH;
        setMenu(MENU_HEADER_CHALLENGE_PLAYER_GROWTH);
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        item->phase = 3;
        break;
    case 3:
        item->timer--;
        if (sceneTransition.done) item->phase = 4;
        break;
    case 4:
        item->timer = 40;
        SHOW_GROUP(MAP_GROUP_PLAYER_GROWTH) = TRUE;
        item->phase = 5;
        break;
    case 5:
        if (item->timer-- <= 0) item->phase = 6;
        break;
    case 6:
        updateRecordGridCursor();
        buttons = pressedButtons();
        if (buttons & INPUT_TRIGGER_L) {
            menuWork->page = 1;
            largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][MAP_GROUP_GROWTH_PAGE_ARROWS] = TRUE;
            HIDE_GROUP(MAP_GROUP_PLAYER_GROWTH) = TRUE;
            sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
            item->timer = 50;
            item->phase = 7;
        } else if (buttons & INPUT_TRIGGER_R) {
            menuWork->page = 1;
            largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][MAP_GROUP_GROWTH_PAGE_ARROWS] = TRUE;
            HIDE_GROUP(MAP_GROUP_PLAYER_GROWTH) = TRUE;
            sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
            item->timer = 50;
            item->phase = 7;
        } else if (buttons & INPUT_BUTTON_A) {
            if (challenge_isCharRecruited(recordsCharacterToCharID[menuWork->gridCharacter]) == TRUE) {
                menuWork->previousStarIndex = 0;
                menuWork->starIndex = 0;
                menuWork->starColumn = 0;
                menuWork->starRow = 0;
                menuWork->starMenuSize = starRecordMenuSizes[challenge_getVariantClass(recordsCharacterToCharID[menuWork->gridCharacter])];
                sndFXStartEx(0x1BF, menuFxVolumes[8], 0x3F, 0);
                item->phase = 8;
            } else {
                sndFXStartEx(0x1BA, menuFxVolumes[3], 0x3F, 0);
            }
        } else if (buttons & INPUT_BUTTON_B) {
            HIDE_GROUP(MAP_GROUP_PLAYER_GROWTH) = TRUE;
            item->timer = 40;
            item->phase = 14;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
        }
        break;
    case 7:
        if (item->timer-- == 0) item->phase = 10;
        break;
    case 8: {
        ChallengeTask *child = (ChallengeTask *)insertSceneTask(challenge_starMissionListTask, 2);
        child->phase = 0;
        item->childResult = 0;
        item->phase = 9;
        break;
    }
    case 9:
        if (item->childResult == 1) item->phase = 6;
        break;
    case 10:
        item->timer = 30;
        setMenu(MENU_HEADER_CHALLENGE_ITEM_HISTORY);
        SHOW_GROUP(MAP_GROUP_ITEM_HISTORY) = TRUE;
        item->phase = 11;
        break;
    case 11:
        if (item->timer-- <= 0) item->phase = 12;
        break;
    case 12:
        buttons = pressedButtons();
        if (buttons & INPUT_TRIGGER_L) {
            menuWork->page = 6;
            largeMenuTable->flags[MENU_REQUEST_PAGE_LEFT][MAP_GROUP_GROWTH_PAGE_ARROWS] = TRUE;
            HIDE_GROUP(MAP_GROUP_ITEM_HISTORY) = TRUE;
            sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
            item->timer = 30;
            setMenu(MENU_HEADER_CHALLENGE_PLAYER_GROWTH);
            item->phase = 13;
        } else if (buttons & INPUT_TRIGGER_R) {
            menuWork->page = 6;
            largeMenuTable->flags[MENU_REQUEST_PAGE_RIGHT][MAP_GROUP_GROWTH_PAGE_ARROWS] = TRUE;
            HIDE_GROUP(MAP_GROUP_ITEM_HISTORY) = TRUE;
            sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
            item->timer = 30;
            setMenu(MENU_HEADER_CHALLENGE_PLAYER_GROWTH);
            item->phase = 13;
        } else if (buttons & INPUT_BUTTON_B) {
            HIDE_GROUP(MAP_GROUP_ITEM_HISTORY) = TRUE;
            item->timer = 30;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            item->phase = 14;
        }
        break;
    case 13:
        if (item->timer-- == 0) item->phase = 4;
        break;
    case 14:
        if (item->timer-- == 0) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            item->phase = 15;
        }
        break;
    case 15:
        if (sceneTransition.covered) item->phase = 16;
        break;
    case 16:
        challengeState->screenMode = 0;
        menuNumber.removeNow = TRUE;
        HIDE_GROUP(US_JP(49, 48)) = TRUE;
        HIDE_GROUP(MAP_GROUP_GROWTH_PAGE_ARROWS) = TRUE;
        item->timer = 50;
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        item->phase = 17;
        break;
    case 17:
        item->timer--;
        if (sceneTransition.done) item->phase = 18;
        break;
    case 18:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }
    finishCancelledItem(item);
}

// .text:0x0003A8FC size:0x60C mapped:0x80679990
void challenge_starMissionListTask(void) {
    ChallengeTask *item = (ChallengeTask *)currentDrawingItem;
    u16 buttons;
    switch (item->phase) {
    case 0:
        setStarListFlag(MENU_REQUEST_SHOW);
        item->timer = 12;
        item->phase = 1;
        break;
    case 1:
        if (item->timer-- == 0) item->phase = 2;
        break;
    case 2:
        buttons = repeatButtons();
        if (buttons & INPUT_BUTTON_LEFT) {
            menuWork->previousStarIndex = menuWork->starIndex;
            menuWork->starColumn--;
            if (menuWork->starColumn < 0)
                menuWork->starColumn = starMenuLastCells[menuWork->starMenuSize][0];
            sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
        } else if (buttons & INPUT_BUTTON_RIGHT) {
            menuWork->previousStarIndex = menuWork->starIndex;
            menuWork->starColumn++;
            if (menuWork->starColumn > starMenuLastCells[menuWork->starMenuSize][0])
                menuWork->starColumn = 0;
            sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
        }
        buttons = repeatButtons();
        if (buttons & INPUT_BUTTON_UP) {
            if (starMenuLastCells[menuWork->starMenuSize][1] != 0) {
                menuWork->previousStarIndex = menuWork->starIndex;
                menuWork->starRow--;
                if (menuWork->starRow < 0)
                    menuWork->starRow = starMenuLastCells[menuWork->starMenuSize][1];
                sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
            }
        } else if (buttons & INPUT_BUTTON_DOWN) {
            if (starMenuLastCells[menuWork->starMenuSize][1] != 0) {
                menuWork->previousStarIndex = menuWork->starIndex;
                menuWork->starRow++;
                if (menuWork->starRow > starMenuLastCells[menuWork->starMenuSize][1])
                    menuWork->starRow = 0;
                sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
            }
        }
        menuWork->starIndex = menuWork->starColumn + menuWork->starRow *
            (starMenuLastCells[menuWork->starMenuSize][0] + 1);
        buttons = repeatButtons();
        if ((buttons & INPUT_BUTTON_UP) || (buttons & INPUT_BUTTON_DOWN)) {
            if (starMenuLastCells[menuWork->starMenuSize][1] != 0) {
                setStarListFlag(MENU_REQUEST_RELOAD);
                item->phase = 3;
                break;
            }
        } else if ((buttons & INPUT_BUTTON_LEFT) || (buttons & INPUT_BUTTON_RIGHT)) {
            setStarListFlag(MENU_REQUEST_RELOAD);
            item->phase = 3;
            break;
        }
        buttons = pressedButtons();
        if (buttons & INPUT_BUTTON_A) {
            setStarListFlag(MENU_REQUEST_HIDE);
            item->timer = 12;
            sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
            item->phase = 4;
        } else if (buttons & INPUT_BUTTON_B) {
            setStarListFlag(MENU_REQUEST_HIDE);
            item->timer = 12;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            item->phase = 4;
        }
        break;
    case 3:
        item->phase = 2;
        break;
    case 4:
        if (item->timer-- == 0) item->phase = 5;
        break;
    case 5:
        item->parent->childResult = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }
    finishCancelledItem(item);
}

// .text:0x000399C0 size:0xF3C mapped:0x80678A54
void challenge_showPostGameGrowthTask(void) {
    ChallengeTask *cur = (ChallengeTask *)currentDrawingItem;
    GameInitVariables *settings = &g_d_GameSettings;
    ChallengeTask *child;
    s32 i;

    switch (cur->phase) {
    case 0:
        challenge_findNewSuperstars();
        challenge_findNewlyEarnedStars();
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            if ((s8)challengeState->recruitedChar[i] == TRUE) {
                menuWork->someoneJoined = TRUE;
            }
            if (challengeState->starEarned[i] == TRUE) {
                menuWork->someoneEarnedStar = TRUE;
            }
        }
        if (menuWork->growthKind == CHALLENGE_GROWTH_NONE) {
            cur->phase = 17;
        } else {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            cur->phase = 1;
        }
        break;
    case 1:
        if (sceneTransition.covered) {
            cur->phase = 2;
        }
        break;
    case 2:
        challengeState->screenMode = 2;
        menuWork->growthPage = FALSE;
        menuWork->gridCharacter = 0;
        menuWork->gridColumn = 1;
        menuWork->gridRow = 0;
        if (challengeState->isEndingScene == 0) {
            SHOW_GROUP(US_JP(55, 54)) = TRUE;
            SHOW_GROUP(US_JP(56, 55)) = TRUE;
        } else {
            SHOW_GROUP(8) = TRUE;
            SHOW_GROUP(9) = TRUE;
        }
        if (menuWork->growthKind == CHALLENGE_GROWTH_JOINED_AND_STARS) {
            menuWork->growthPage = FALSE;
        } else {
            menuWork->growthPage = TRUE;
        }
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        cur->phase = 3;
        break;
    case 3:
        cur->timer--;
        if (sceneTransition.done) {
            cur->phase = 4;
        }
        break;
    case 4:
        cur->timer = 40;
        if (menuWork->growthKind == CHALLENGE_GROWTH_JOINED_AND_STARS) {
            menuNumber.unk3 = challengeState->difficulty;
            insertSceneTask(initMenuHeaderScene, 0);
            if (menuWork->someoneJoined == TRUE) {
                if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
                    if (settings->someChallengeModeFlag == TRUE) {
                        setMenu(MENU_HEADER_CHALLENGE_ALL_JOINED_MERCY);
                    } else {
                        setMenu(MENU_HEADER_CHALLENGE_PLAYERS_JOINED);
                    }
                }
                playMenuSound(57);
            } else if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
                setMenu(MENU_HEADER_CHALLENGE_NONE_JOINED);
            } else if (menuWork->eventResult == CHALLENGE_RESULT_LOSS) {
                setMenu(MENU_HEADER_CHALLENGE_GAME_LOST);
            } else {
                setMenu(MENU_HEADER_CHALLENGE_GAME_LOST);
            }
            menuWork->growthPage = FALSE;
        } else {
            menuNumber.unk3 = challengeState->difficulty;
            insertSceneTask(initMenuHeaderScene, 0);
            if (menuWork->someoneEarnedStar == TRUE) {
                setMenu(43);
                playMenuSound(63);
            } else {
                setMenu(44);
            }
            if (challengeState->isEndingScene == 0) {
                SHOW_GROUP(US_JP(59, 58)) = TRUE;
                largeMenuTable->flags[MENU_REQUEST_RELOAD][US_JP(56, 55)] = TRUE;
            } else {
                SHOW_GROUP(12) = TRUE;
                largeMenuTable->flags[MENU_REQUEST_RELOAD][9] = TRUE;
            }
            menuWork->growthPage = TRUE;
        }
        if (challengeState->isEndingScene == 0) {
            SHOW_GROUP(US_JP(58, 57)) = TRUE;
        } else {
            SHOW_GROUP(11) = TRUE;
        }
        cur->phase = 5;
        break;
    case 5:
        if (cur->timer-- <= 0) {
            if (menuWork->growthKind == CHALLENGE_GROWTH_JOINED_AND_STARS) {
                cur->phase = 6;
            } else {
                cur->phase = 8;
            }
        }
        break;
    case 6:
        if (pressedButtons() & INPUT_BUTTON_A) {
            cur->timer = 10;
            sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
            cur->phase = 7;
        }
        break;
    case 7:
        if (cur->timer-- == 0) {
            menuWork->growthPage = TRUE;
            if (menuWork->someoneEarnedStar == TRUE) {
                setMenu(43);
                playMenuSound(63);
            } else {
                setMenu(44);
            }
            if (challengeState->isEndingScene == 0) {
                SHOW_GROUP(US_JP(59, 58)) = TRUE;
                largeMenuTable->flags[MENU_REQUEST_RELOAD][US_JP(56, 55)] = TRUE;
                largeMenuTable->flags[MENU_REQUEST_RELOAD][US_JP(58, 57)] = TRUE;
            } else {
                SHOW_GROUP(12) = TRUE;
                largeMenuTable->flags[MENU_REQUEST_RELOAD][9] = TRUE;
                largeMenuTable->flags[MENU_REQUEST_RELOAD][11] = TRUE;
            }
            cur->phase = 8;
        }
        break;
    case 8:
        if (repeatButtons() & INPUT_BUTTON_LEFT) {
            menuWork->gridColumn--;
            if (menuWork->gridColumn == 0 && menuWork->gridRow == 0) {
                menuWork->gridColumn = 5;
            } else if (menuWork->gridColumn == 0 && menuWork->gridRow == 5) {
                menuWork->gridColumn = 4;
            } else if (menuWork->gridColumn < 0) {
                menuWork->gridColumn = 5;
            }
            sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
        } else if (repeatButtons() & INPUT_BUTTON_RIGHT) {
            menuWork->gridColumn++;
            if (menuWork->gridColumn == 6 && menuWork->gridRow == 0) {
                menuWork->gridColumn = 1;
            } else if (menuWork->gridColumn == 5 && menuWork->gridRow == 5) {
                menuWork->gridColumn = 1;
            } else if (menuWork->gridColumn > 5) {
                menuWork->gridColumn = 0;
            }
            sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
        }
        if (repeatButtons() & INPUT_BUTTON_UP) {
            menuWork->gridRow--;
            if (menuWork->gridRow == 0 && menuWork->gridColumn == 0) {
                menuWork->gridRow = 4;
            } else if (menuWork->gridRow < 0 && menuWork->gridColumn == 5) {
                menuWork->gridRow = 4;
            } else if (menuWork->gridRow < 0) {
                menuWork->gridRow = 5;
            }
            sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
        } else if (repeatButtons() & INPUT_BUTTON_DOWN) {
            menuWork->gridRow++;
            if (menuWork->gridRow == 5 && menuWork->gridColumn == 0) {
                menuWork->gridRow = 1;
            } else if (menuWork->gridRow == 5 && menuWork->gridColumn == 5) {
                menuWork->gridRow = 0;
            } else if (menuWork->gridRow > 5) {
                menuWork->gridRow = 0;
            }
            sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
        }
        menuWork->gridCharacter = growthGridToRecordsCharacter[menuWork->gridColumn + menuWork->gridRow * 6];
        if ((repeatButtons() & INPUT_BUTTON_UP) || (repeatButtons() & INPUT_BUTTON_DOWN) ||
            (repeatButtons() & INPUT_BUTTON_LEFT) || (repeatButtons() & INPUT_BUTTON_RIGHT)) {
            if (challengeState->isEndingScene == 0) {
                largeMenuTable->flags[MENU_REQUEST_REFRESH][US_JP(59, 58)] = TRUE;
            } else {
                largeMenuTable->flags[MENU_REQUEST_REFRESH][12] = TRUE;
            }
            cur->phase = 9;
        } else if (pressedButtons() & INPUT_BUTTON_A) {
            if (menuWork->gridRow == 0 && menuWork->gridColumn == 5) {
                sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
                cur->phase = 12;
            } else if (challenge_isCharRecruited(recordsCharacterToCharID[menuWork->gridCharacter]) == TRUE) {
                menuWork->previousStarIndex = 0;
                menuWork->starIndex = 0;
                menuWork->starColumn = 0;
                menuWork->starRow = 0;
                menuWork->starMenuSize = starRecordMenuSizes[challenge_getVariantClass(recordsCharacterToCharID[menuWork->gridCharacter])];
                sndFXStartEx(0x1BF, menuFxVolumes[8], 0x3F, 0);
                cur->phase = 10;
            } else {
                sndFXStartEx(0x1BA, menuFxVolumes[3], 0x3F, 0);
            }
        } else if ((pressedButtons() & INPUT_BUTTON_B) && (menuWork->gridRow != 0 || menuWork->gridColumn != 5)) {
            menuWork->gridRow = 0;
            menuWork->gridColumn = 5;
            menuWork->gridCharacter = growthGridToRecordsCharacter[menuWork->gridColumn + menuWork->gridRow * 6];
            if (challengeState->isEndingScene == 0) {
                largeMenuTable->flags[MENU_REQUEST_REFRESH][US_JP(59, 58)] = TRUE;
            } else {
                largeMenuTable->flags[MENU_REQUEST_REFRESH][12] = TRUE;
            }
            cur->phase = 9;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
        }
        break;
    case 9:
        cur->phase = 8;
        break;
    case 10:
        child = (ChallengeTask *)insertSceneTask(challenge_starMissionListTask, 2);
        child->phase = 0;
        cur->childResult = 0;
        cur->phase = 11;
        break;
    case 11:
        if (cur->childResult == 1) {
            cur->phase = 8;
        }
        break;
    case 12:
        if (challengeState->isEndingScene == 0) {
            HIDE_GROUP(US_JP(59, 58)) = TRUE;
            HIDE_GROUP(US_JP(58, 57)) = TRUE;
            cur->timer = 40;
            cur->phase = 13;
        } else {
            cur->timer = 10;
            cur->phase = 18;
        }
        break;
    case 13:
        if (cur->timer-- == 0) {
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            cur->phase = 14;
        }
        break;
    case 14:
        if (sceneTransition.covered) {
            cur->phase = 15;
        }
        break;
    case 15:
        menuNumber.removeNow = TRUE;
        challengeState->screenMode = 0;
        if (challengeState->isEndingScene == 0) {
            HIDE_GROUP(US_JP(55, 54)) = TRUE;
            HIDE_GROUP(US_JP(56, 55)) = TRUE;
            cur->timer = 50;
        } else {
            cur->timer = 1;
        }
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        mapActor_setState(MAP_ACTOR_PLAYER, MAP_ACTOR_STATE_STAND_CHECK_CONTACT);
        cur->phase = 16;
        break;
    case 16:
        cur->timer--;
        if (sceneTransition.done) {
            cur->phase = 17;
        }
        break;
    case 17:
        cur->parent->childResult = 1;
        removeCurrentDrawingItem();
        cur->phase = 0;
        break;
    case 18:
        if (cur->timer-- == 0) {
            cur->phase = 17;
        }
        break;
    }
    finishCancelledItem(cur);
}
