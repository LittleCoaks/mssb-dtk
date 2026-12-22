#include "menus/challenge/challenge_star_missions.h"
#include "menus/challenge/rep_08E8.h"
#include "game/match_setup/match_loading.h"
#include "main/graphics/graphic.h"
#include "main/effects/dust.h"
#include "game/challenge/challenge_state.h"
#include "game/challenge/star_mission_data.h"
#include "main/challenge/challenge_progress.h"
#include "static/UnknownHomes_Static.h"
#include "main/file/assets.h"
#include "menus/challenge/challenge_work.h"
#include "menus/system/menu_work_buffer.h"

extern u8 challengeCaptainCharIDs[];

extern u8 CharacterHandFiles[];
extern u8 HandPoseEventSetFiles[];

Vec menuActorScale = {0.8f, 0.8f, 0.8f};
Vec menuActorScaleUnbounded = {0.8f, 0.8f, 0.8f};

/*
 * A partial copy of CharacterCaptainSelectModelFiles (captain_model_load.c),
 * indexed by CHAR_ID: slots 24-26, 29-47 and 52-53 hold Mario's model, and the
 * four Dry Bones slots share the gray one. rep_08E8.c reads it.
 */
MatchFileDescriptor CharacterCaptainSelectModelFiles_text42BE8[NUM_CHOOSABLE_CHARACTERS] = {
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_LUIGI},
    {ASSET_PROP_CAPTAIN_SELECT_DONKEY_KONG},
    {ASSET_PROP_CAPTAIN_SELECT_DIDDY_KONG},
    {ASSET_PROP_CAPTAIN_SELECT_PEACH},
    {ASSET_PROP_CAPTAIN_SELECT_DAISY},
    {ASSET_PROP_CAPTAIN_SELECT_YOSHI},
    {ASSET_PROP_CAPTAIN_SELECT_BABY_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_BABY_LUIGI},
    {ASSET_PROP_CAPTAIN_SELECT_BOWSER},
    {ASSET_PROP_CAPTAIN_SELECT_WARIO},
    {ASSET_PROP_CAPTAIN_SELECT_WALUIGI},
    {ASSET_PROP_CAPTAIN_SELECT_KOOPA_TROOPA_GREEN},
    {ASSET_PROP_CAPTAIN_SELECT_TOAD_RED},
    {ASSET_PROP_CAPTAIN_SELECT_BOO},
    {ASSET_PROP_CAPTAIN_SELECT_TOADETTE},
    {ASSET_PROP_CAPTAIN_SELECT_SHY_GUY_RED},
    {ASSET_PROP_CAPTAIN_SELECT_BIRDO},
    {ASSET_PROP_CAPTAIN_SELECT_MONTY_MOLE},
    {ASSET_PROP_CAPTAIN_SELECT_BOWSER_JR},
    {ASSET_PROP_CAPTAIN_SELECT_PARATROOPA_RED},
    {ASSET_PROP_CAPTAIN_SELECT_PIANTA_BLUE},
    {ASSET_PROP_CAPTAIN_SELECT_PIANTA_RED},
    {ASSET_PROP_CAPTAIN_SELECT_PIANTA_YELLOW},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_HAMMER_BRO},
    {ASSET_PROP_CAPTAIN_SELECT_TOADSWORTH},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_DRY_BONES_GRAY},
    {ASSET_PROP_CAPTAIN_SELECT_DRY_BONES_GRAY},
    {ASSET_PROP_CAPTAIN_SELECT_DRY_BONES_GRAY},
    {ASSET_PROP_CAPTAIN_SELECT_DRY_BONES_GRAY},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
    {ASSET_PROP_CAPTAIN_SELECT_MARIO},
};

/* Unreferenced; model.c and challenge_map_models.c have the same pair of pointers. */
void *characterHandFiles_starMissions = CharacterHandFiles;
void *handPoseFiles_starMissions = HandPoseEventSetFiles;

DrawCallbackNode menuDebugGridCallbacks[2] = {{2, drawMenuDebugGrid}, {2, drawMenuDebugGrid}};
u16 fontGlyphWidths[2] = {22, 11};

MatchFileDescriptor challengeMapTexturesFileDescriptorChallengeScript =
    {ASSET_TEX_CHALLENGE_MODE_MAP_AND_SPEECH_BUBBLES};

MatchFileDescriptor menuBarsFileDescriptor =
    {ASSET_TEX_MENU_BARS_AND_CURSORS};

MatchFileDescriptor stadiumPreviewsFileDescriptor =
    {ASSET_STADIUM_PREVIEWS};

MatchFileDescriptor ChallengeTexFiles[7] = {
    {ASSET_TEX_CHALLENGE_MODE_BACKGROUNDS_STADIUM_BOWSER_FLAG},
    {ASSET_TEX_CAPTAIN_ARTWORK_MARIO},
    {ASSET_TEX_CAPTAIN_ARTWORK_PEACH},
    {ASSET_TEX_CAPTAIN_ARTWORK_WARIO},
    {ASSET_TEX_CAPTAIN_ARTWORK_DONKEY_KONG},
    {ASSET_TEX_CAPTAIN_ARTWORK_YOSHI},
    {ASSET_TEX_CAPTAIN_ARTWORK_BOWSER},
};

MatchFileDescriptor menuFontFileDescriptor =
    {ASSET_TEX_MENU_FONT_NINTENDO_LOGO_AND_FRAMES};


Vec menuPreviewRotation = {0.0f, 0.0f, 0.0f};
Vec menuPreviewPrevPos = {0.0f, 0.0f, 0.0f};
Vec menuPreviewStickRotation = {0.0f, 0.0f, 0.0f};
Vec menuPreviewStickPrevPos = {0.0f, 0.0f, 0.0f};
DrawCallbackNode menuActorTableDrawCallback = {2, drawMenuActorTable};
ParticleBurstParams challengeParticleBurstParams = {
    NULL, 4, 20, 80000, 30000,
    78000, 60, 10, 109000, 101000, 0, 60, 0xC35000, 0, 0, 0,
    0xFFFFFF00, 0, 75000, 0
};
ParticleBurstParams *challengeParticleBurst = &challengeParticleBurstParams;

// Number of saved lineup slots whose charID equals the argument.
static inline s32 savedLineupCountOf(s32 charID) {
    s32 count = 0;
    s32 k;
    for (k = 0; k < (s32)ARRAY_COUNT(challengeState->savedLineup); k++) {
        if (challengeState->savedLineup[k].charID == charID) {
            count++;
        }
    }
    return count;
}

#define STAR_SCRATCH_SENTINEL 0x2710
// The slot of endingLargeCharacters that Petey always takes.
#define ENDING_PETEY_SLOT 2

int countCharacterStarMissions(int charIdx) {
    CharStaticIndex *cs = &characterStaticIndexes[charIdx];
    if (cs->hasOwnStarMissions == TRUE) {
        u8 row;
        u8 *rowPtr = &cs->requirementRow;
        StarMissionRequirement *req;
        s32 count = 0;
        s32 j;

        row = *rowPtr;
        req = starMissionRequirementsTable[row];
        for (j = 0; j < STAR_MISSIONS_PER_CHARACTER; j++, req++) {
            if (req->type != STAR_MISSION_TYPE_NONE) {
                count++;
            }
        }
        *rowPtr = row; /* the original writes the row back unchanged */
        return count;
    }
    return 0;
}

void challenge_buildEndingTeamLists(void) {
    s16 charID;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    s32 appended;
    ChallengeTrackingStruct *character;

    // endingRecruits: every candidate character, STAR_SCRATCH_SENTINEL for an empty slot.
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        menuWork->endingRecruits[i] = STAR_SCRATCH_SENTINEL;
    }
    for (i = 0; i < ENDING_TEAM_SLOT_COUNT; i++) {
        menuWork->endingFlyers[i] = CHAR_ID_NONE;
        menuWork->endingLargeCharacters[i] = CHAR_ID_NONE;
    }
    // Recruited characters other than the captain's character.
    n = challenge_countRecruitedCharacters();
    k = 0;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        character = &challengeState->characters[i];
        if ((s32)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED &&
            i != challengeCaptainCharIDs[challengeState->captain]) {
            menuWork->endingRecruits[k] = i;
            k++;
        }
    }
    // Saved lineup characters that are secondary variants, while there is room.
    appended = 0;
    for (j = 0; j < (s32)ARRAY_COUNT(challengeState->savedLineup); j++) {
        if (n + appended < 0x20) {
            charID = challengeState->savedLineup[j].charID;
            character = &challengeState->characters[charID];
            if (character->variantClassification == CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT) {
                menuWork->endingRecruits[k] = charID;
                k++;
                appended++;
            }
        }
    }
    // The largest characters (CHARACTER_SIZE_CLASS_LARGEST) move to endingLargeCharacters.
    m = 0;
    for (i = 0; i < k; i++) {
        if (menuWork->endingRecruits[i] != STAR_SCRATCH_SENTINEL && (s32)challengeState->characters[menuWork->endingRecruits[i]].scoutFlagPointer->sizeClass == CHARACTER_SIZE_CLASS_LARGEST) {
            menuWork->endingLargeCharacters[m] = menuWork->endingRecruits[i];
            m++;
            menuWork->endingRecruits[i] = STAR_SCRATCH_SENTINEL;
        }
    }
    // With at least 10 recruits, the flying characters move to endingFlyers.
    if (n >= 10) {
        m = 0;
        for (i = 0; i < k; i++) {
            if (menuWork->endingRecruits[i] != STAR_SCRATCH_SENTINEL && (s32)challengeState->characters[menuWork->endingRecruits[i]].scoutFlagPointer->flies == 1) {
                menuWork->endingFlyers[m] = menuWork->endingRecruits[i];
                m++;
                menuWork->endingRecruits[i] = STAR_SCRATCH_SENTINEL;
            }
        }
    }
    // Sort pairs (sizeClass, charID); slot 0 is the insertion sort's scratch slot.
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS + 1; i++) {
        menuWork->sortEntries[i].key = STAR_SCRATCH_SENTINEL;
        menuWork->sortEntries[i].value = STAR_SCRATCH_SENTINEL;
    }
    for (i = 0; i < k + 1; i++) {
        if (menuWork->endingRecruits[i] != STAR_SCRATCH_SENTINEL) {
            menuWork->sortEntries[i + 1].key = (s8)challengeState->characters[menuWork->endingRecruits[i]].scoutFlagPointer->sizeClass;
            menuWork->sortEntries[i + 1].value = menuWork->endingRecruits[i];
        } else {
            menuWork->sortEntries[i + 1].key = STAR_SCRATCH_SENTINEL;
            menuWork->sortEntries[i + 1].value = STAR_SCRATCH_SENTINEL;
        }
    }
    sortEntriesByKey(menuWork->sortEntries);
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        menuWork->endingRecruits[i] = CHAR_ID_NONE;
    }
    // endingRecruits = the sorted characters.
    k = 0;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        if (menuWork->sortEntries[i + 1].value != STAR_SCRATCH_SENTINEL) {
            menuWork->endingRecruits[k] = menuWork->sortEntries[i + 1].value;
            k++;
        }
    }
    // Petey always takes ENDING_PETEY_SLOT of endingLargeCharacters.
    for (i = 0; i < ENDING_TEAM_SLOT_COUNT; i++) {
        if (menuWork->endingLargeCharacters[i] == CHAR_ID_PETEY) {
            s16 tmp = menuWork->endingLargeCharacters[ENDING_PETEY_SLOT];
            menuWork->endingLargeCharacters[ENDING_PETEY_SLOT] = menuWork->endingLargeCharacters[i];
            menuWork->endingLargeCharacters[i] = tmp;
        }
    }
}

void sortEntriesByKey(SortEntry *entries) {
    s32 i;
    for (i = 1; i <= NUM_CHOOSABLE_CHARACTERS; i++) {
        SortEntry tmp = entries[i];
        s32 j = i - 1;
        entries[0] = tmp;
        while (tmp.key < entries[j].key) {
            entries[j + 1] = entries[j];
            j--;
        }
        entries[j + 1] = tmp;
    }
}

BOOL challenge_lineupHasFiveToads(void) {
    s32 count = 0;
    s32 k;
    for (k = 0; k < (s32)ARRAY_COUNT(challengeState->savedLineup); k++) {
        s32 id = challengeState->savedLineup[k].charID;
        if (id == CHAR_ID_TOAD_RED || (u32)(id - CHAR_ID_TOAD_BLUE) <= CHAR_ID_TOAD_GREEN - CHAR_ID_TOAD_BLUE || id == CHAR_ID_TOAD_PURPLE) {
            count++;
        }
    }
    return (count >= 5) ? TRUE : FALSE;
}

BOOL challenge_lineupHasMarioAndLuigi(void) {
    s32 k;
    s32 count = 0;

    for (k = 0; k < (s32)ARRAY_COUNT(challengeState->savedLineup); k++) {
        s32 id = challengeState->savedLineup[k].charID;
        if (id == CHAR_ID_MARIO || id == CHAR_ID_LUIGI) {
            count++;
        }
    }
    return (count == 2) ? TRUE : FALSE;
}

BOOL challenge_isInSavedLineup(int charID) {
    return (savedLineupCountOf(charID) != 0) ? TRUE : FALSE;
}

void challenge_checkPlayedWithoutKoopaGreen(void) {
    s32 count = 0;
    s32 k;
    for (k = 0; k < (s32)ARRAY_COUNT(challengeState->savedLineup); k++) {
        if (challengeState->savedLineup[k].charID == CHAR_ID_KOOPA_GREEN) {
            count++;
        }
    }
    if (count == 0) {
        challengeState->playedWithoutKoopaGreen = 1;
    }
}

void challenge_checkStarItemMissions(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s16, STAR_MISSION_TYPE) type;
    s16 entry;
    s16 minLevel;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &challengeState->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    entry = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].target;
                    minLevel = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[0];
                    if (type != STAR_MISSION_TYPE_NONE &&
                        character->inGameMissionTracker[mission].starMissionStatus == STAR_MISSION_TRACKING_NOT_COMPLETED &&
                        type == STAR_MISSION_TYPE_GET_STAR_ITEM && challengeState->itemOwned[entry] == TRUE &&
                        challengeState->difficulty >= minLevel) {
                        character->inGameMissionTracker[mission].starMissionStatus = STAR_MISSION_TRACKING_COMPLETED_SAVED;
                    }
                }
            }
        }
    }
}

void challenge_checkShopPurchaseMissions(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s16, STAR_MISSION_TYPE) type;
    s16 minLevel;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &challengeState->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    minLevel = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[0];
                    if (type != STAR_MISSION_TYPE_NONE &&
                        character->inGameMissionTracker[mission].starMissionStatus == STAR_MISSION_TRACKING_NOT_COMPLETED &&
                        type == STAR_MISSION_TYPE_SHOP_PURCHASE && menuWork->boughtShopItem == TRUE &&
                        challengeState->difficulty >= minLevel) {
                        character->inGameMissionTracker[mission].starMissionStatus = STAR_MISSION_TRACKING_COMPLETED_SAVED;
                    }
                }
            }
        }
    }
    menuWork->boughtShopItem = FALSE;
}

void challenge_checkClearMissions(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s32, STAR_MISSION_TYPE) type;
    s32 target;
    E(s32, CHALLENGE_CAPTAIN) requiredCaptain;
    s32 minLevel;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &challengeState->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    target = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].target;
                    requiredCaptain = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].flags;
                    minLevel = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[0];
                    if (type == STAR_MISSION_TYPE_NONE ||
                        character->inGameMissionTracker[mission].starMissionStatus != STAR_MISSION_TRACKING_NOT_COMPLETED) {
                        continue;
                    }
                    switch (type) {
                    case STAR_MISSION_TYPE_CLEAR_WITH_CAPTAIN:
                        if (challengeState->captain == requiredCaptain && challengeState->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case STAR_MISSION_TYPE_CLEAR_CHALLENGE:
                        if (challengeState->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case STAR_MISSION_TYPE_CLEAR_CHALLENGE_2:
                        if (challengeState->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case STAR_MISSION_TYPE_ALWAYS_USE_KOOPA_GREEN:
                        if ((s8)challengeState->playedWithoutKoopaGreen == 0) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case STAR_MISSION_TYPE_CLEAR_WITH_FIVE_TOADS:
                        if (challenge_lineupHasFiveToads() == TRUE && challengeState->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case STAR_MISSION_TYPE_CLEAR_WITHOUT_LOSS:
                        if (challengeState->captain == target && (s8)challengeState->lostOrDrew == 0 &&
                            challengeState->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case STAR_MISSION_TYPE_CLEAR_WITH_MARIO_AND_LUIGI:
                        if (challenge_lineupHasMarioAndLuigi() == TRUE && challengeState->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case STAR_MISSION_TYPE_CLEAR_IN_LINEUP:
                        if (challenge_isInSavedLineup(charID) == TRUE && challengeState->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case STAR_MISSION_TYPE_CLEAR_IN_LINEUP_2:
                        if (challenge_isInSavedLineup(charID) == TRUE && challengeState->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    }
                }
            }
        }
    }
}

void challenge_checkEventResultMissions(void) {
    GameInitVariables *settings = &g_d_GameSettings;
    ChallengeTrackingStruct *character;
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s32, STAR_MISSION_TYPE) type;
    s32 k;
    s32 target;
    s32 count;
    s32 minLevel;
    E(s32, CHAR_ID) player;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &challengeState->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    target = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].target;
                    minLevel = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[0];
                    if (type == STAR_MISSION_TYPE_NONE ||
                        character->inGameMissionTracker[mission].starMissionStatus != STAR_MISSION_TRACKING_NOT_COMPLETED) {
                        continue;
                    }
                    if (menuControlPtr->sceneMode == CHALLENGE_SCENE_MATCH) {
                        switch (type) {
                        case STAR_MISSION_TYPE_BEAT_CAPTAIN:
                            if (menuWork->eventResult == CHALLENGE_RESULT_WIN && challengeState->opponentCaptain == target &&
                                challengeState->difficulty >= minLevel) {
                                count = 0;
                                for (k = 0; k < (s32)ARRAY_COUNT(challengeState->savedLineup); k++) {
                                    if (challengeState->savedLineup[k].charID == charID) {
                                        count++;
                                    }
                                }
                                if (count > 0) {
                                    character->inGameMissionTracker[mission].starMissionStatus =
                                        STAR_MISSION_TRACKING_COMPLETED_SAVED;
                                }
                            }
                            break;
                        case STAR_MISSION_TYPE_ALWAYS_USE_KOOPA_GREEN:
                            count = 0;
                            for (k = 0; k < (s32)ARRAY_COUNT(challengeState->savedLineup); k++) {
                                if (challengeState->savedLineup[k].charID == CHAR_ID_KOOPA_GREEN &&
                                    challengeState->difficulty >= minLevel) {
                                    count++;
                                }
                            }
                            if (count == 0) {
                                challengeState->playedWithoutKoopaGreen = TRUE;
                            }
                            break;
                        }
                    } else if (menuControlPtr->sceneMode == CHALLENGE_SCENE_MINIGAME) {
                        player = settings->_36;
                        if (type == STAR_MISSION_TYPE_WIN_ALL_MINIGAMES && menuWork->eventResult == CHALLENGE_RESULT_WIN && player == charID &&
                            challengeState->difficulty >= minLevel) {
                            if (!(character->minigamesWonBits & (1 << challengeState->minigameOpponent))) {
                                character->minigamesWonBits |= 1 << challengeState->minigameOpponent;
                            }
                            if (character->minigamesWonBits == CHALLENGE_ALL_MINIGAME_OPPONENTS) {
                                character->inGameMissionTracker[mission].starMissionStatus =
                                    STAR_MISSION_TRACKING_COMPLETED_SAVED;
                            }
                        }
                    } else if (menuControlPtr->sceneMode == CHALLENGE_SCENE_BOWSERJR) {
                        if (type == STAR_MISSION_TYPE_BEAT_BOWSERJR && menuWork->eventResult == CHALLENGE_RESULT_WIN &&
                            challengeState->difficulty >= minLevel &&
                            challenge_isCharRecruited(CHAR_ID_BOWSERJR) == FALSE) {
                            count = 0;
                            for (k = 0; k < (s32)ARRAY_COUNT(challengeState->savedLineup); k++) {
                                if (challengeState->savedLineup[k].charID == charID) {
                                    count++;
                                }
                            }
                            if (count > 0) {
                                character->inGameMissionTracker[mission].starMissionStatus =
                                    STAR_MISSION_TRACKING_COMPLETED_SAVED;
                            }
                        }
                    }
                    if (type == STAR_MISSION_TYPE_RECRUIT_CHARACTERS && challenge_hasRecruitedEnoughNonBowserCharacters() == TRUE &&
                        challengeState->difficulty >= minLevel &&
                        target == challengeState->captain) {
                        character->inGameMissionTracker[mission].starMissionStatus = STAR_MISSION_TRACKING_COMPLETED_SAVED;
                    }
                }
            }
        }
    }
}

void challenge_checkCoinMissions(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s32, STAR_MISSION_TYPE) type;
    s32 target;
    s32 minLevel;
    s32 coins;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &challengeState->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    target = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].target;
                    minLevel = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[0];
                    coins = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[1];
                    if (type != STAR_MISSION_TYPE_NONE &&
                        character->inGameMissionTracker[mission].starMissionStatus == STAR_MISSION_TRACKING_NOT_COMPLETED &&
                        type == STAR_MISSION_TYPE_COLLECT_COINS && challengeState->captain == target &&
                        challengeState->coins >= coins * 100 && challengeState->difficulty >= minLevel) {
                        character->inGameMissionTracker[mission].starMissionStatus = STAR_MISSION_TRACKING_COMPLETED_SAVED;
                    }
                }
            }
        }
    }
}

void challenge_showMissionsByStarCount(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s32, STAR_MISSION_TYPE) type;
    s32 mode;
    s32 minStars;
    s32 minLevel;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &challengeState->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    mode = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].mode;
                    minStars = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minStars;
                    minLevel = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minScoutRow;
                    if (type != STAR_MISSION_TYPE_NONE && character->inGameMissionTracker[mission].starMissionStatus < STAR_MISSION_TRACKING_NOT_COMPLETED) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                    if (mode == STAR_MISSION_SHOW_STAR_COUNT && countStarMissionsCompleted(charID) >= minStars && challengeState->difficulty >= minLevel) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                }
            }
        }
    }
}

static inline StarMissionRequirement *missionRequirementsForRow(u8 row) {
    return starMissionRequirementsTable[row];
}

static inline StarMissionDisplayRule *missionDisplayRule(E(int, CHAR_ID) charID, s32 mission) {
    return &starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission];
}

void challenge_showDifficultyAndLineupMissions(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s16, STAR_MISSION_TYPE) type;
    s16 mode;
    s16 minStars;
    s16 minLevel;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &challengeState->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    StarMissionDisplayRule *rule;

                    type = missionRequirementsForRow(characterStaticIndexes[charID].requirementRow)[mission].type;
                    rule = missionDisplayRule(charID, mission);
                    minStars = rule->minStars;
                    minLevel = rule->minScoutRow;
                    mode = rule->mode;
                    if (mode != STAR_MISSION_SHOW_UNUSED && (s8)character->inGameMissionTracker[mission].shownOnPauseMenu == FALSE) {
                        switch (mode) {
                        case STAR_MISSION_SHOW_DIFFICULTY:
                            if (challengeState->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_IN_LINEUP:
                            if (challenge_isInSavedLineup(minStars) == TRUE && challengeState->difficulty >= minLevel) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        }
                    }
                    if (type != STAR_MISSION_TYPE_NONE && character->inGameMissionTracker[mission].starMissionStatus < STAR_MISSION_TRACKING_NOT_COMPLETED) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                }
            }
        }
    }
}

// Same rule as challenge_showMissionsByStarCount; only missions not shown yet are tested.
void challenge_showMissionsByStarCountSkipShown(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    s16 mode;
    E(s16, STAR_MISSION_TYPE) type;
    s16 minStars;
    s16 minLevel;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &challengeState->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    mode = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].mode;
                    minStars = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minStars;
                    minLevel = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minScoutRow;
                    if (mode != STAR_MISSION_SHOW_UNUSED && (s8)character->inGameMissionTracker[mission].shownOnPauseMenu == FALSE &&
                        mode == STAR_MISSION_SHOW_STAR_COUNT && countStarMissionsCompleted(charID) >= minStars && challengeState->difficulty >= minLevel) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                    if (type != STAR_MISSION_TYPE_NONE && character->inGameMissionTracker[mission].starMissionStatus < STAR_MISSION_TRACKING_NOT_COMPLETED) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                }
            }
        }
    }
}

void challenge_showSecretMapMissions(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    s32 minStars;
    E(s32, STAR_MISSION_TYPE) type;
    s32 mode;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &challengeState->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    mode = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].mode;
                    minStars = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minStars;
                    if (mode != STAR_MISSION_SHOW_UNUSED && (s8)character->inGameMissionTracker[mission].shownOnPauseMenu == FALSE &&
                        mode == STAR_MISSION_SHOW_SECRET_MAP && challengeState->difficulty >= minStars &&
                        challengeState->secretMapUsed == TRUE) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                    if (type != STAR_MISSION_TYPE_NONE && character->inGameMissionTracker[mission].starMissionStatus < STAR_MISSION_TRACKING_NOT_COMPLETED) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                }
            }
        }
    }
}

void challenge_showRecruitAndCaptainMissions(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    s16 mode;
    E(s16, STAR_MISSION_TYPE) type;
    s16 minStars;
    s16 minLevel;
    s16 difficulty;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &challengeState->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    mode = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].mode;
                    minStars = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minStars;
                    minLevel = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minScoutRow;
                    difficulty = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission]._8;
                    if (mode != STAR_MISSION_SHOW_UNUSED && (s8)character->inGameMissionTracker[mission].shownOnPauseMenu == FALSE) {
                        switch (mode) {
                        case STAR_MISSION_SHOW_STAR_COUNT:
                            if (countStarMissionsCompleted(charID) >= minStars && challengeState->difficulty >= minLevel) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_RECRUITED:
                            if (challenge_isCharRecruited(minStars) == TRUE && challengeState->difficulty >= minLevel) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_ANY_CAPTAIN_BEATEN:
                            if (challengeState->captainsBeatenBits != 0 && challengeState->captain == minStars &&
                                challengeState->difficulty >= minLevel) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_CAPTAIN_BEATEN:
                            if ((challengeState->captainsBeatenBits & (1 << minLevel)) &&
                                challengeState->captain == minStars &&
                                challengeState->difficulty >= difficulty) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_IN_LINEUP_VS_CAPTAIN:
                            if (challenge_isInSavedLineup(minStars) == TRUE && challengeState->opponentCaptain == minLevel &&
                                challengeState->difficulty >= difficulty) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        }
                    }
                    if (type != STAR_MISSION_TYPE_NONE && character->inGameMissionTracker[mission].starMissionStatus < STAR_MISSION_TRACKING_NOT_COMPLETED) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                }
            }
        }
    }
}

// .text:0x00042708 size:0x4E0 mapped:0x8068179C
void challenge_showMinigameAndCoinMissions(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    BOOL recruited;
    s16 mode;
    E(s16, STAR_MISSION_TYPE) type;
    s16 minStars;
    s16 minScoutRow;
    s16 difficulty;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < (s32)ARRAY_COUNT(characterStaticIndexes); charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &challengeState->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    mode = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].mode;
                    minStars = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minStars;
                    minScoutRow = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minScoutRow;
                    difficulty = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission]._8;
                    if (mode != STAR_MISSION_SHOW_UNUSED && (s8)character->inGameMissionTracker[mission].shownOnPauseMenu == FALSE) {
                        switch (mode) {
                        case STAR_MISSION_SHOW_STAR_COUNT:
                            if (countStarMissionsCompleted(charID) >= minStars &&
                                challengeState->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_0:
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(0)) && challengeState->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_1:
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(1)) && challengeState->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_2:
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(2)) && challengeState->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_3:
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(3)) && challengeState->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_4:
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(4)) && challengeState->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_0_WITH_CAPTAIN:
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(0)) && challengeState->captain == minStars &&
                                challengeState->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_1_WITH_CAPTAIN:
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(1)) && challengeState->captain == minStars &&
                                challengeState->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_2_WITH_CAPTAIN:
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(2)) && challengeState->captain == minStars &&
                                challengeState->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_3_WITH_CAPTAIN:
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(3)) && challengeState->captain == minStars &&
                                challengeState->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_4_WITH_CAPTAIN:
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(4)) && challengeState->captain == minStars &&
                                challengeState->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_0_RECRUITED:
                            recruited = challenge_isCharRecruited(charID);
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(0)) && recruited == TRUE &&
                                challengeState->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_1_RECRUITED:
                            recruited = challenge_isCharRecruited(charID);
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(1)) && recruited == TRUE &&
                                challengeState->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_2_RECRUITED:
                            recruited = challenge_isCharRecruited(charID);
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(2)) && recruited == TRUE &&
                                challengeState->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_3_RECRUITED:
                            recruited = challenge_isCharRecruited(charID);
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(3)) && recruited == TRUE &&
                                challengeState->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_MINIGAME_4_RECRUITED:
                            recruited = challenge_isCharRecruited(charID);
                            if ((challengeState->minigameOpponentsBeatenBits & MINIGAME_OPPONENT_BIT(4)) && recruited == TRUE &&
                                challengeState->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case STAR_MISSION_SHOW_COINS_WITH_CAPTAIN:
                            if (challengeState->captain == minStars && challengeState->coins >= minScoutRow &&
                                challengeState->difficulty >= difficulty) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        }
                    }
                    if (type != STAR_MISSION_TYPE_NONE && character->inGameMissionTracker[mission].starMissionStatus < STAR_MISSION_TRACKING_NOT_COMPLETED) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                }
            }
        }
    }
}
