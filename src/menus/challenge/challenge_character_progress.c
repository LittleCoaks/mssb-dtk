#include "menus/challenge/challenge_character_progress.h"
#include "game/challenge/star_mission_data.h"
#include "main/challenge/challenge_progress.h"
#include "main/effects/dust.h"
#include "menus/challenge/challenge_work.h"
#include "menus/challenge/challenge_tables.h"
#include "menus/system/menu_work_buffer.h"

extern u8 challengeCaptainCharIDs[CHALLENGE_CAPTAIN_COUNT];
extern ParticleBurstParams *challengeParticleBurst;
void *memcpy(void *dst, const void *src, u32 n);

// .text:0x00046C2C size:0x5C mapped:0x80685CC0
void challenge_spawnParticleBurst(s32 unused, Vec *pos) {
    Vec v;
    v.x = pos->x;
    v.y = pos->y;
    v.z = pos->z;
    challengeParticleBurst->texture = effectTexture;
    spawnParticleRing(&v, challengeParticleBurst);
}

// .text:0x00046C24 size:0x8 mapped:0x80685CB8
BOOL fn_2_46C24(void) {
    return FALSE;
}

// .text:0x00046ADC size:0x148 mapped:0x80685B70
void challenge_initCharacterTrackers(void) {
    s32 i;
    s32 k;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *c = &challengeState->characters[i];
        ScoutFlagTable *table = &scoutFlagTables[i];
        c->scoutFlagPointer = table;
        c->challengeCaptain = c->scoutFlagPointer->challengeCaptain;
        c->variantClassification = c->scoutFlagPointer->variantClassification;
        c->savedScoutFlagsAchieved = 0;
        c->scoutFlagsAchieved = 0;
        c->minigamesWonBits = 0;
        for (k = 0; k < STAR_MISSIONS_PER_CHARACTER; k++) {
            c->inGameMissionTracker[k].starMissionStatus =
                c->saveFileMissionTracker[k].starMissionStatus = STAR_MISSION_TRACKING_NOT_COMPLETED;
            c->inGameMissionTracker[k].shownOnPauseMenu =
                c->saveFileMissionTracker[k].shownOnPauseMenu = FALSE;
        }
        if ((s8)c->challengeCaptain == challengeState->captain &&
            (s8)c->variantClassification <= CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT) {
            c->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_RECRUITED;
        } else {
            c->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED;
        }
    }
}

// .text:0x000468DC size:0x200 mapped:0x80685970
void challenge_linkScoutFlagTables(void) {
    s32 i;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *c = &challengeState->characters[i];
        ScoutFlagTable *table = &scoutFlagTables[i];
        c->scoutFlagPointer = table;
        c->challengeCaptain = c->scoutFlagPointer->challengeCaptain;
        c->variantClassification = c->scoutFlagPointer->variantClassification;
    }
}

// .text:0x000467FC size:0xE0 mapped:0x80685890
void challenge_resetRecruits(void) {
    ChallengeTrackingStruct *c;
    s32 i;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        c = &challengeState->characters[i];
        if ((s8)c->challengeCaptain == challengeState->captain &&
            (s8)c->variantClassification <= CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT) {
            c->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_RECRUITED;
        } else {
            c->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED;
        }
    }
}

// .text:0x000466AC size:0x150 mapped:0x80685740
void challenge_initShownMissions(void) {
    int i;
    s32 k;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *c = &challengeState->characters[i];
        for (k = 0; k < STAR_MISSIONS_PER_CHARACTER; k++) {
            u8 row = characterStaticIndexes[i].requirementRow;
            s32 requirementType = starMissionRequirementsTable[row][k].type;
            StarMissionDisplayRule *rule = &starMissionDisplayRules[row][k];
            s32 mode = rule->mode;
            s32 minStars = rule->minStars;
            s32 minScoutRow = rule->minScoutRow;
            starMissionTrackingPair *pair = &c->inGameMissionTracker[k];

            if (mode == STAR_MISSION_SHOW_ALWAYS) {
                pair->shownOnPauseMenu = TRUE;
            }
            if (mode == STAR_MISSION_SHOW_STAR_COUNT) {
                if (countStarMissionsCompleted(i) >= minStars && challengeState->difficulty >= minScoutRow) {
                    pair->shownOnPauseMenu = TRUE;
                } else {
                    pair->shownOnPauseMenu = FALSE;
                }
            }
            if (mode == STAR_MISSION_SHOW_CAPTAIN) {
                if (challengeState->captain == minStars && challengeState->difficulty >= minScoutRow) {
                    pair->shownOnPauseMenu = TRUE;
                }
            }
            if (requirementType != STAR_MISSION_TYPE_NONE && pair->starMissionStatus < STAR_MISSION_TRACKING_NOT_COMPLETED) {
                pair->shownOnPauseMenu = TRUE;
            }
        }
    }
}

// .text:0x0004668C size:0x20 mapped:0x80685720
void challenge_setRecruited(s32 charID) {
    ChallengeTrackingStruct *c = &challengeState->characters[charID];
    c->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_RECRUITED;
}

// .text:0x00046418 size:0x274 mapped:0x806854AC
void challenge_restoreCarryOver(void) {
    s32 i;
    memcpy(challengeState, &challengeState->carriedCharacters,
           sizeof(challengeState->characters));
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        challengeState->characters[i].savedScoutFlagsAchieved = 0;
        challengeState->characters[i].scoutFlagsAchieved = 0;
        challengeState->characters[i].minigamesWonBits = 0;
        challengeState->characters[i].recruitmentStatus = CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED;
    }
    challengeState->secretMapUsed = challengeState->carriedSecretMapUsed;
}

// .text:0x000460F8 size:0x320 mapped:0x8068518C
void challenge_saveCarryOver(void) {
    s32 i;
    s32 k;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        challengeState->characters[i].savedScoutFlagsAchieved = 0;
        challengeState->characters[i].scoutFlagsAchieved = 0;
        challengeState->characters[i].minigamesWonBits = 0;
        challengeState->characters[i].recruitmentStatus = CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED;
    }
    memcpy(&challengeState->carriedCharacters, challengeState,
           sizeof(challengeState->characters));
    challengeState->carriedSecretMapUsed = challengeState->secretMapUsed;
    for (k = 0; k < (s32)sizeof(challengeState->itemOwned); k++) {
        if (challengeState->carriedItems[k] == 0) {
            challengeState->carriedItems[k] = challengeState->itemOwned[k];
        }
    }
}

// .text:0x000460F4 size:0x4 mapped:0x80685188
void fn_2_460F4(void) {
    return;
}

// .text:0x000460F0 size:0x4 mapped:0x80685184
void fn_2_460F0(void) {
    return;
}

// .text:0x000460EC size:0x4 mapped:0x80685180
void fn_2_460EC(void) {
    return;
}

// .text:0x00045FDC size:0x110 mapped:0x80685070
void challenge_backupScoutFlags(void) {
    s32 i;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *c = &challengeState->characters[i];
        c->savedScoutFlagsAchieved = c->scoutFlagsAchieved;
    }
}

// .text:0x00045E48 size:0x194 mapped:0x80684EDC
void challenge_backupStarMissions(void) {
    s32 k;
    s32 i;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *c = &challengeState->characters[i];
        for (k = 0; k < STAR_MISSIONS_PER_CHARACTER; k++) {
            c->saveFileMissionTracker[k].starMissionStatus = c->inGameMissionTracker[k].starMissionStatus;
            c->saveFileMissionTracker[k].shownOnPauseMenu = c->inGameMissionTracker[k].shownOnPauseMenu;
        }
    }
}

// .text:0x00045D38 size:0x110 mapped:0x80684DCC
void challenge_restoreScoutFlags(void) {
    s32 i;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *c = &challengeState->characters[i];
        c->scoutFlagsAchieved = c->savedScoutFlagsAchieved;
    }
}

// .text:0x00045BA4 size:0x194 mapped:0x80684C38
void challenge_restoreStarMissions(void) {
    s32 k;
    s32 i;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *c = &challengeState->characters[i];
        for (k = 0; k < STAR_MISSIONS_PER_CHARACTER; k++) {
            c->inGameMissionTracker[k].starMissionStatus = c->saveFileMissionTracker[k].starMissionStatus;
            c->inGameMissionTracker[k].shownOnPauseMenu = c->saveFileMissionTracker[k].shownOnPauseMenu;
        }
    }
}

// .text:0x00045A84 size:0x120 mapped:0x80684B18
BOOL challenge_findNewlyEarnedStars(void) {
    s32 i;
    s32 k;
    BOOL found = FALSE;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *c = &challengeState->characters[i];
        for (k = 0; k < STAR_MISSIONS_PER_CHARACTER; k++) {
            if (c->saveFileMissionTracker[k].starMissionStatus >= STAR_MISSION_TRACKING_NOT_COMPLETED &&
                c->inGameMissionTracker[k].starMissionStatus < STAR_MISSION_TRACKING_NOT_COMPLETED) {
                found = TRUE;
                challengeState->starEarned[i] = TRUE;
            }
        }
    }
    return found == TRUE;
}

// .text:0x00045978 size:0x10C mapped:0x80684A0C
void challenge_commitCharacterProgress(void) {
    s32 i;
    s32 k;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        ChallengeTrackingStruct *c = &challengeState->characters[i];
        c->savedScoutFlagsAchieved = c->scoutFlagsAchieved;
        for (k = 0; k < STAR_MISSIONS_PER_CHARACTER; k++) {
            c->saveFileMissionTracker[k].starMissionStatus = c->inGameMissionTracker[k].starMissionStatus;
            c->saveFileMissionTracker[k].shownOnPauseMenu = c->inGameMissionTracker[k].shownOnPauseMenu;
        }
        challengeState->recruitedChar[i] = FALSE;
        challengeState->newSuperstar[i] = FALSE;
        challengeState->starEarned[i] = FALSE;
    }
}

// .text:0x00045938 size:0x40 mapped:0x806849CC
BOOL challenge_isMapCaptainUnrecruited(s32 node) {
    ChallengeState *state = challengeState;
    u8 captain = state->mapNodes[node].captain;
    ChallengeTrackingStruct *c = &state->characters[challengeCaptainCharIDs[captain]];
    return (s8)c->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED;
}

// .text:0x00045810 size:0x128 mapped:0x806848A4
void challenge_clearSuperstars(void) {
    s32 i;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        challengeState->charIsSuperstar[i] = FALSE;
    }
}

static inline s32 countCharacterMissions(s32 charID) {
    CharStaticIndex *entry = &characterStaticIndexes[charID];
    if (entry->hasOwnStarMissions == TRUE) {
        u8 row = entry->requirementRow;
        StarMissionRequirement *req = starMissionRequirementsTable[row];
        s32 count = 0;
        s32 k;
        for (k = 0; k < STAR_MISSIONS_PER_CHARACTER; k++, req++) {
            if (req->type != STAR_MISSION_TYPE_NONE) {
                count++;
            }
        }
        entry->requirementRow = row;
        return count;
    }
    return 0;
}

// .text:0x000454E8 size:0x328 mapped:0x8068457C
void challenge_updateSuperstars(void) {
    s32 i;
    s32 n;
    challenge_clearSuperstars();
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        s32 earned = countStarMissionsCompleted(i);
        s32 count = countCharacterMissions(i);
        if (earned == count && count != 0) {
            challengeState->charIsSuperstar[i] = TRUE;
            for (n = 0; n < NUM_CHOOSABLE_CHARACTERS; n++) {
                CharStaticIndex *entry = &characterStaticIndexes[n];
                if (entry->trackerIdx == i) {
                    challengeState->charIsSuperstar[n] = TRUE;
                }
            }
        }
    }
}

// .text:0x00045354 size:0x194 mapped:0x806843E8
void challenge_listNewSuperstars(void) {
    s32 i;
    menuWork->newSuperstarCount = 0;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        menuWork->newSuperstars[i] = CHAR_ID_NONE;
    }
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        if ((s8)challengeState->newSuperstar[i] == TRUE) {
            menuWork->newSuperstars[menuWork->newSuperstarCount] = i;
            menuWork->newSuperstarCount++;
        }
    }
}

// .text:0x00045204 size:0x150 mapped:0x80684298
void challenge_findNewSuperstars(void) {
    s32 i;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        s32 earned = countStarMissionsCompleted(i);
        s32 count = countCharacterMissions(i);
        if (earned == count && count != 0 && !challengeState->charIsSuperstar[i]) {
            challengeState->newSuperstar[i] = TRUE;
        }
    }
}

// .text:0x000450E4 size:0x120 mapped:0x80684178
void challenge_applyNewSuperstars(void) {
    s32 charID;
    s32 i;
    s32 n;
    for (i = 0; i < menuWork->newSuperstarCount; i++) {
        charID = menuWork->newSuperstars[i];
        challengeState->charIsSuperstar[charID] = TRUE;
        for (n = 0; n < NUM_CHOOSABLE_CHARACTERS; n++) {
            s32 base = characterStaticIndexes[n].trackerIdx;
            if (base == charID) {
                challengeState->charIsSuperstar[n] = TRUE;
            }
        }
    }
}

// .text:0x00044F64 size:0x180 mapped:0x80683FF8
void challenge_unlockSuperstars(void) {
    s32 i;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        superstarFlagsPtr->starUnlocked[i] |= challengeState->charIsSuperstar[i];
    }
}

// .text:0x00044F34 size:0x30 mapped:0x80683FC8
BOOL challenge_isPrimaryVariant(s32 charID) {
    ChallengeTrackingStruct *c = &challengeState->characters[charID];
    return c->variantClassification <= CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT;
}

// .text:0x00044F14 size:0x20 mapped:0x80683FA8
s32 challenge_getVariantClass(s32 charID) {
    ChallengeTrackingStruct *c = &challengeState->characters[charID];
    return c->variantClassification;
}
