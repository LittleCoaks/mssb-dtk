#include "menus/challenge/challenge_results.h"
#include "main/challenge/unlocks.h"
#include "menus/challenge/challenge_map_actors.h"
#include "menus/system/menu_work_buffer.h"

#include "game/challenge/challenge_state.h"
#include "main/challenge/challenge_progress.h"
#include "static/UnknownHomes_Static.h"
#include "menus/challenge/challenge_tables.h"
#include "menus/challenge/challenge_work.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/rand.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_challenge_results
#include "header_rep_data.h"

/* Byte at ChallengeState offset `off` + idx * 10 (a table of 10-byte records). */

static inline void restoreScoutFlags(void) {
    ChallengeTrackingStruct *record;
    s32 character;

    for (character = 0; character < NUM_CHOOSABLE_CHARACTERS; character++) {
        record = &challengeState->characters[character];
        record->scoutFlagsAchieved = record->savedScoutFlagsAchieved;
    }
}

static inline void restoreMissionProgress(void) {
    s32 mission;
    s32 character;
    ChallengeTrackingStruct *record;

    for (character = 0; character < NUM_CHOOSABLE_CHARACTERS; character++) {
        record = &challengeState->characters[character];
        for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
            record->inGameMissionTracker[mission].starMissionStatus = record->saveFileMissionTracker[mission].starMissionStatus;
            record->inGameMissionTracker[mission].shownOnPauseMenu = record->saveFileMissionTracker[mission].shownOnPauseMenu;
        }
    }
}

static inline void saveScoutFlags(void) {
    ChallengeTrackingStruct *record;
    s32 character;

    for (character = 0; character < NUM_CHOOSABLE_CHARACTERS; character++) {
        record = &challengeState->characters[character];
        record->savedScoutFlagsAchieved = record->scoutFlagsAchieved;
    }
}

static inline void saveMissionProgress(void) {
    s32 mission;
    s32 character;
    ChallengeTrackingStruct *record;

    for (character = 0; character < NUM_CHOOSABLE_CHARACTERS; character++) {
        record = &challengeState->characters[character];
        for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
            record->saveFileMissionTracker[mission].starMissionStatus = record->inGameMissionTracker[mission].starMissionStatus;
            record->saveFileMissionTracker[mission].shownOnPauseMenu = record->inGameMissionTracker[mission].shownOnPauseMenu;
        }
    }
}

// .text:0x0004D67C size:0x2E4 mapped:0x8068C710
void challenge_prepareMinigame(void) {
    s32 pick;

    menuWork->eventResult = CHALLENGE_RESULT_NONE;

    pick = mapActor_getNearbyHost(MAP_ACTOR_PLAYER);
    // Here opponentCaptain holds a map host actor (MAP_ACTOR_HOST_FIRST to MAP_ACTOR_HOST_LAST), not a captain.
    challengeState->opponentCaptain = pick;
    challengeState->minigameOpponent = pick - MAP_ACTOR_HOST_FIRST;

    saveScoutFlags();
    saveMissionProgress();
}

// .text:0x0004D378 size:0x304 mapped:0x8068C40C
void challenge_prepareToyField(void) {
    menuWork->eventResult = CHALLENGE_RESULT_NONE;

    challengeState->opponentCaptain = challengeState->mapNodes[challengeState->currentNode].captain;
    challengeState->opponentCaptainCharID = challengeCaptainCharIDs[challengeState->opponentCaptain];

    challenge_buildRecruitMask();

    saveScoutFlags();
    saveMissionProgress();
}

// .text:0x0004D194 size:0x1E4 mapped:0x8068C228
void challenge_setCaptainMatchSettings(void) {
    GameInitVariables *settings = &g_d_GameSettings;
    ChallengeState *challenge = challengeState;

    settings->exhibitionMatchInd = FALSE;
    settings->bJMatchInd = FALSE;
    settings->miniGameStadiumIndicator = 0;
    settings->challengeDifficulty = challenge->difficulty;

    if (challenge->finalBowserMatch == 1) {
        settings->home_AwaySetting = 0;
        settings->StadiumID = STADIUM_ID_BOWSERS_CASTLE;
    } else {
        settings->StadiumID = challengeCaptainStadiums[challenge->opponentCaptain];
        settings->home_AwaySetting = 0;
    }

    settings->bJMatchRelated = challengeState->bowserJrCounter;

    challenge_activateShopItems();
}

// .text:0x0004CEE0 size:0x2B4 mapped:0x8068BF74
void challenge_setBowserJrMatchSettings(void) {
    GameInitVariables *settings = &g_d_GameSettings;
    s32 r;
    s32 sign;
    u8 a;

    settings->exhibitionMatchInd = FALSE;
    settings->bJMatchInd = TRUE;

    r = rand();
    sign = (u32)r >> 31;
    settings->home_AwaySetting = ((r & 1) ^ sign) - sign;

    settings->bJMatchRelated = challengeState->bowserJrCounter;
    settings->challengeDifficulty = challengeState->difficulty;

    challenge_activateShopItems();

    a = challengeState->mapNodes[challengeState->currentNode].area;
    if (a >= 6) {
        // BUG: a is 6 or more here but is compared with 0-3, so only each last branch is reachable.
        if (challengeState->targetNode == 3) {
            if (a == 0) {
                settings->StadiumID = STADIUM_ID_MARIO_STADIUM;
                settings->miniGameStadiumIndicator = 0;
            } else if (a == 1) {
                settings->StadiumID = STADIUM_ID_BOWSERS_CASTLE;
                settings->miniGameStadiumIndicator = 0;
            } else {
                settings->StadiumID = STADIUM_ID_PEACH_GARDEN;
                settings->miniGameStadiumIndicator = 0;
            }
        } else if (a == 2) {
            settings->StadiumID = STADIUM_ID_WARIO_PALACE;
            settings->miniGameStadiumIndicator = 0;
        } else if (a == 3) {
            settings->StadiumID = STADIUM_ID_YOHSI_PARK;
            settings->miniGameStadiumIndicator = 0;
        } else {
            settings->StadiumID = STADIUM_ID_DK_JUNGLE;
            settings->miniGameStadiumIndicator = 0;
        }
    } else {
        settings->StadiumID = challengeCaptainStadiums[a];
        settings->miniGameStadiumIndicator = 0;
    }
}

// .text:0x0004CD30 size:0x1B0 mapped:0x8068BDC4
void challenge_setBowserJrMinigameSettings(void) {
    GameInitVariables *settings = &g_d_GameSettings;

    settings->GameModeSelected = GAME_TYPE_MINIGAMES;
    settings->exhibitionMatchInd = FALSE;
    settings->minigameID = 6;
    settings->humanMinigameSlot = 0;
    settings->humanMinigameCharID = challengeState->captainCharID;
    settings->challengeDifficulty = challengeState->difficulty;
    settings->bJMatchInd = TRUE;
    settings->bJMatchRelated = challengeState->bowserJrCounter;

    challenge_activateShopItems();
}

// .text:0x0004CB94 size:0x19C mapped:0x8068BC28
void challenge_setBowserJrToyFieldSettings(void) {
    GameInitVariables *settings = &g_d_GameSettings;

    settings->GameModeSelected = GAME_TYPE_TOY_FIELD;
    settings->exhibitionMatchInd = FALSE;
    settings->humanMinigameCharID = challengeState->captainCharID;
    settings->bJMatchInd = TRUE;
    settings->bJMatchRelated = challengeState->bowserJrCounter;

    challenge_activateShopItems();
}

// .text:0x0004C9C4 size:0x1D0 mapped:0x8068BA58
void challenge_setMinigameSettings(void) {
    ChallengeState *challenge = challengeState;

    g_d_GameSettings.GameModeSelected = GAME_TYPE_MINIGAMES;
    g_d_GameSettings.exhibitionMatchInd = FALSE;
    g_d_GameSettings.minigameID = challengeMinigameIds[challenge->minigameOpponent];
    g_d_GameSettings.humanMinigameSlot = 0;
    g_d_GameSettings.humanMinigameCharID = challenge->captainCharID;
    g_d_GameSettings.challengeDifficulty = challenge->difficulty;
    g_d_GameSettings.bJMatchRelated = challenge->bowserJrCounter;
    g_d_GameSettings.minigameDifficulty = menuWork->talkFacing;

    challenge_activateShopItems();
}

// .text:0x0004C81C size:0x1A8 mapped:0x8068B8B0
void challenge_setToyFieldSettings(void) {
    GameInitVariables *settings = &g_d_GameSettings;

    settings->GameModeSelected = GAME_TYPE_TOY_FIELD;
    settings->exhibitionMatchInd = FALSE;
    settings->humanMinigameCharID = challengeState->captainCharID;
    settings->bJMatchInd = FALSE;
    settings->home_AwaySetting = 0;
    settings->challengeDifficulty = challengeState->difficulty;
    settings->bJMatchRelated = challengeState->bowserJrCounter;

    challenge_activateShopItems();
}

// .text:0x0004C6A8 size:0x174 mapped:0x8068B73C
void challenge_activateShopItems(void) {
    s32 item;
    GameInitVariables *settings = &g_d_GameSettings;

    for (item = 0; item < CHALLENGE_SHOP_ITEM_COUNT; item++) {
        settings->challengeShopItemActive[item] = FALSE;
    }
    for (item = 0; item < CHALLENGE_SHOP_ITEM_COUNT; item++) {
        if (challengeShopItemIsEquippable[item] == 0 && challengeState->itemOwned[item] != 0) {
            settings->challengeShopItemActive[item] = TRUE;
        }
    }
    if (challengeState->currentShopItem != CHALLENGE_SHOP_ITEM_NONE) {
        settings->challengeShopItemActive[challengeState->currentShopItem] = TRUE;
    }
}

// Without this the compiler inlines it into challenge_prepareToyField.
#pragma dont_inline on
// .text:0x0004C3EC size:0x2BC mapped:0x8068B480
void challenge_buildRecruitMask(void) {
    BOOL rosterUsed[6];
    u8 *recruits = challengeRecruitMask;
    ChallengeTrackingStruct *record;
    s32 team;
    s32 slot;
    s32 i;

    for (team = 0; team < 6; team++) {
        rosterUsed[team] = FALSE;
    }
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        recruits[i] = 0;
    }

    for (team = 0; team < 6; team++) {
        if (rosterUsed[team]) {
            for (slot = 0; slot < PLAYERS_PER_TEAM; slot++) {
                recruits[Static_Stats_Tables.challengeRosters[team].charID[slot]] = 1;
            }
        }
    }

    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        record = &challengeState->characters[i];
        if (record->variantClassification <= CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT &&
            (s8)record->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
            recruits[i] = 1;
        }
    }
}
#pragma dont_inline reset

// .text:0x0004C3D8 size:0x14 mapped:0x8068B46C
s16 challenge_getStartNode(s32 index) {
    return challengeMapStartNodes[index];
}

// .text:0x0004C3C4 size:0x14 mapped:0x8068B458
s16 challenge_getOpponentNode(s32 index) {
    return challengeMapOpponentNodes[index];
}

// .text:0x0004C36C size:0x58 mapped:0x8068B400
void challenge_markCleared(void) {
    s32 captain;
    s32 difficulty;

    challengeState->_4424 = TRUE;
    challengeState->_4425 = TRUE;
    challengeState->inProgress = FALSE;

    captain = challengeState->captain;
    difficulty = challengeState->difficulty;
    superstarFlagsPtr->challengeCleared[captain][difficulty] = TRUE;

    challengeState->fileCleared = TRUE;
}

// .text:0x0004C314 size:0x58 mapped:0x8068B3A8
void challenge_updateBowserUnlocked(void) {
    BOOL allSet = TRUE;
    s32 captain;
    s32 difficulty;

    for (captain = 0; captain < CHALLENGE_CAPTAIN_BOWSER; captain++) {
        for (difficulty = 0; difficulty < CHALLENGE_HARDEST_DIFFICULTY; difficulty++) {
            if (superstarFlagsPtr->challengeCleared[captain][difficulty] == 0) {
                allSet = FALSE;
            }
        }
    }
    superstarFlagsPtr->bowserUnlocked = allSet;
}

// .text:0x0004B2D0 size:0x1044 mapped:0x8068A364
void challenge_readEventResult(void) {
    u8 result;
    s16 kind;
    u8 homeAway;
    u8 winner;
    GameInitVariables *settings = &g_d_GameSettings;

    menuWork->eventResult = CHALLENGE_RESULT_LOSS;
    homeAway = settings->home_AwaySetting;
    winner = StatsScreenScores.winnerSlot;
    challengeState->bowserJrCounter = settings->bJMatchRelated;
    if (homeAway == 0 && winner == 0) {
        result = CHALLENGE_RESULT_WIN;
    } else if (homeAway == 1 && winner == 0) {
        result = CHALLENGE_RESULT_WIN;
    } else if (homeAway == 0 && winner == 1) {
        result = CHALLENGE_RESULT_LOSS;
    } else if (homeAway == 1 && winner == 1) {
        result = CHALLENGE_RESULT_LOSS;
    } else {
        result = CHALLENGE_RESULT_DRAW;
    }
    kind = menuControlPtr->sceneMode;
    if (kind == CHALLENGE_SCENE_MATCH) {
        if (settings->quitFromPause != 0) {
            menuWork->eventResult = CHALLENGE_RESULT_LOSS;
            menuWork->resultKind = CHALLENGE_RESULT_KIND_MATCH_LOSS;
            menuWork->growthKind = CHALLENGE_GROWTH_NONE;
            restoreScoutFlags();
            restoreMissionProgress();
        } else {
            if (result == CHALLENGE_RESULT_WIN) {
                menuWork->eventResult = CHALLENGE_RESULT_WIN;
                menuWork->resultKind = CHALLENGE_RESULT_KIND_MATCH_WIN;
                menuWork->growthKind = CHALLENGE_GROWTH_JOINED_AND_STARS;
            } else if (result == CHALLENGE_RESULT_LOSS) {
                menuWork->eventResult = CHALLENGE_RESULT_LOSS;
                menuWork->resultKind = CHALLENGE_RESULT_KIND_MATCH_LOSS;
                menuWork->growthKind = CHALLENGE_GROWTH_JOINED_AND_STARS;
            } else {
                menuWork->eventResult = CHALLENGE_RESULT_DRAW;
                menuWork->resultKind = CHALLENGE_RESULT_KIND_MATCH_DRAW;
                menuWork->growthKind = CHALLENGE_GROWTH_JOINED_AND_STARS;
            }
            challengeState->gamesPlayed++;
        }
    } else if (kind == CHALLENGE_SCENE_MINIGAME) {
        if (settings->quitFromPause != 0) {
            menuWork->eventResult = CHALLENGE_RESULT_LOSS;
            menuWork->resultKind = CHALLENGE_RESULT_KIND_MINIGAME_LOSS;
            restoreScoutFlags();
            restoreMissionProgress();
            menuWork->growthKind = CHALLENGE_GROWTH_NONE;
        } else if (challengeState->minigameOpponent == 0 || challengeState->minigameOpponent == 3) {
            if (settings->minigameResultRank == 1) {
                menuWork->eventResult = CHALLENGE_RESULT_WIN;
                menuWork->resultKind = CHALLENGE_RESULT_KIND_MINIGAME_WIN;
                menuWork->growthKind = CHALLENGE_GROWTH_STARS;
            } else {
                menuWork->eventResult = CHALLENGE_RESULT_LOSS;
                menuWork->resultKind = CHALLENGE_RESULT_KIND_MINIGAME_LOSS;
                menuWork->growthKind = CHALLENGE_GROWTH_STARS;
            }
        } else {
            if (settings->minigameResultRank == 1) {
                menuWork->eventResult = CHALLENGE_RESULT_WIN;
                menuWork->resultKind = CHALLENGE_RESULT_KIND_MINIGAME_WIN;
                menuWork->growthKind = CHALLENGE_GROWTH_STARS;
            } else if (settings->minigameResultRank == 0) {
                menuWork->eventResult = CHALLENGE_RESULT_DRAW;
                menuWork->resultKind = CHALLENGE_RESULT_KIND_MINIGAME_DRAW;
                menuWork->growthKind = CHALLENGE_GROWTH_STARS;
            } else {
                menuWork->eventResult = CHALLENGE_RESULT_LOSS;
                menuWork->resultKind = CHALLENGE_RESULT_KIND_MINIGAME_LOSS;
                menuWork->growthKind = CHALLENGE_GROWTH_STARS;
            }
        }
    } else if (kind == CHALLENGE_SCENE_BOWSERJR) {
        if (settings->quitFromPause != 0) {
            menuWork->eventResult = CHALLENGE_RESULT_LOSS;
            menuWork->resultKind = CHALLENGE_RESULT_KIND_BOWSERJR_LOSS;
            restoreScoutFlags();
            restoreMissionProgress();
            menuWork->growthKind = CHALLENGE_GROWTH_NONE;
        } else {
            if (result == CHALLENGE_RESULT_WIN) {
                menuWork->eventResult = CHALLENGE_RESULT_WIN;
                menuWork->resultKind = CHALLENGE_RESULT_KIND_BOWSERJR_WIN;
                menuWork->growthKind = CHALLENGE_GROWTH_JOINED_AND_STARS;
            } else if (result == CHALLENGE_RESULT_LOSS) {
                menuWork->eventResult = CHALLENGE_RESULT_LOSS;
                menuWork->resultKind = CHALLENGE_RESULT_KIND_BOWSERJR_LOSS;
                menuWork->growthKind = CHALLENGE_GROWTH_STARS;
            } else if (result == CHALLENGE_RESULT_DRAW) {
                menuWork->eventResult = CHALLENGE_RESULT_DRAW;
                menuWork->resultKind = CHALLENGE_RESULT_KIND_BOWSERJR_DRAW;
                menuWork->growthKind = CHALLENGE_GROWTH_STARS;
            }
            challengeState->gamesPlayed++;
        }
    } else {
        if (settings->quitFromPause != 0) {
            menuWork->eventResult = CHALLENGE_RESULT_LOSS;
            menuWork->resultKind = CHALLENGE_RESULT_KIND_TOY_FIELD_LOSS;
            restoreScoutFlags();
            restoreMissionProgress();
            menuWork->growthKind = CHALLENGE_GROWTH_NONE;
        } else if (settings->minigameResultRank == 1) {
            menuWork->eventResult = CHALLENGE_RESULT_WIN;
            menuWork->growthKind = CHALLENGE_GROWTH_STARS;
            menuWork->resultKind = CHALLENGE_RESULT_KIND_TOY_FIELD_WIN;
        } else if (settings->minigameResultRank == 0) {
            menuWork->eventResult = CHALLENGE_RESULT_DRAW;
            menuWork->growthKind = CHALLENGE_GROWTH_STARS;
            menuWork->resultKind = CHALLENGE_RESULT_KIND_TOY_FIELD_DRAW;
        } else {
            menuWork->eventResult = CHALLENGE_RESULT_LOSS;
            menuWork->growthKind = CHALLENGE_GROWTH_STARS;
            menuWork->resultKind = CHALLENGE_RESULT_KIND_TOY_FIELD_LOSS;
        }
    }
    if (menuWork->eventResult == CHALLENGE_RESULT_LOSS || menuWork->eventResult == CHALLENGE_RESULT_DRAW) {
        challengeState->lostOrDrew = TRUE;
    }
}

static inline void adjustChallengeCoins(s32 delta) {
    challengeState->previousCoins = challengeState->coins;
    challengeState->coins += delta;
    if (challengeState->coins > CHALLENGE_MAX_COINS) {
        challengeState->coins = CHALLENGE_MAX_COINS;
    }
    if (challengeState->coins < 0) {
        challengeState->coins = 0;
    }
}

// .text:0x0004B1AC size:0x124 mapped:0x8068A240
void challenge_applyBowserJrResult(void) {
    s32 delta;

    challenge_readEventResult();
    if (menuWork->eventResult == CHALLENGE_RESULT_WIN) {
        menuWork->coinDeltaBowserJrWin = 0;
        menuWork->coinDeltaTotal = 0;
    } else if (menuWork->eventResult == CHALLENGE_RESULT_LOSS) {
        if (challengeState->coins == 1) {
            delta = -1;
        } else {
            delta = -challengeState->coins / 2;
        }
        adjustChallengeCoins(delta);
        menuWork->coinDeltaBowserJrLoss = delta;
        menuWork->coinDeltaTotal = delta;
    } else if (menuWork->eventResult == CHALLENGE_RESULT_DRAW) {
        menuWork->coinDeltaDraw = 0;
        menuWork->coinDeltaTotal = 0;
    }

    challenge_leftoverTeammatesJoinBowserJr();
}
