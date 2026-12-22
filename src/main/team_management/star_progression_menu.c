#define TEAM_MANAGEMENT_LOCAL_VIEW

#include "main/team_management/star_progression_menu.h"
#include "main/challenge/challenge_progress.h"

#include "main/system/sub.h"
#include "game/UnknownHomes_Game.h"
#include "game/character_stats.h"
#include "game/challenge/challenge_state.h"
#include "game/challenge/star_mission_data.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"

// The team-management state this unit touches; see TEAM_MANAGEMENT_LOCAL_VIEW
// for why the full-size type is not used.
extern struct {
    /* 0x0000 */ u8 _0000[0xCF7A];
    /* 0xCF7A */ u8 textBlocks[3];
    /* 0xCF7D */ u8 _CF7D[0xCF92 - 0xCF7D];
    /* 0xCF92 */ E(u8, CHECK_STARS_SCENE) challengeCheckStarsMenuSceneLoadingNumber;
    /* 0xCF93 */ u8 _CF93[0xCF96 - 0xCF93];
    /* 0xCF96 */ s8 checkStarsMenuCharIndex;
    /* 0xCF97 */ u8 _CF97[0xCF9A - 0xCF97];
    /* 0xCF9A */ u8 numberOfChallengeStarsForPlayer;
    /* 0xCF9B */ u8 _CF9B;
    /* 0xCF9C */ s16 playerIndexNoVariants;
} g_TeamManagement;

#define REC(scene, k) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (k)].object)
#define REC_IN(scene, base, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (base) + (i)].object)

void drawStarProgressionMenu(MenuScene* scene) {
    E(s16, CHAR_ID) charID;
    s16 requirementRow;
    s32 variantClass;
    s16 starClass;
    E(u8, CHARACTER_CLASS) charClass;
    u16 descTextID;
    s32 i;

    charID = inMemRoster[0][g_TeamManagement.checkStarsMenuCharIndex].stats.CharID;
    g_TeamManagement.playerIndexNoVariants = characterStaticIndexes[charID].trackerIdx;
    requirementRow = characterStaticIndexes[charID].requirementRow;

    variantClass = g_Challenge.characters[g_TeamManagement.playerIndexNoVariants].variantClassification;
    charClass = Static_Stats_Tables.characterStats[charID / 9][charID % 9].stats.CharacterClass;

    starClass = variantClass;
    switch (variantClass) {
    case CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_CAPTAIN:
        g_TeamManagement.numberOfChallengeStarsForPlayer = 10;
        starClass = 3;
        break;
    case CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_CAPTAIN:
        g_TeamManagement.numberOfChallengeStarsForPlayer = 8;
        starClass = 2;
        break;
    case CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN:
        g_TeamManagement.numberOfChallengeStarsForPlayer = 6;
        starClass = 1;
        break;
    case CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT:
        g_TeamManagement.numberOfChallengeStarsForPlayer = 4;
        starClass = 0;
        break;
    }

    REC(scene, 0x1F)->frame = starClass << 16;
    REC(scene, 0x20)->playMode = UI_PLAY_FORWARD;
    REC(scene, 0x24)->frame = charClass << 16;
    REC(scene, 0x25)->frame = charID << 16;
    REC(scene, 0x26)->frame = (4 - determineIfMissionDescriptionIsShown(charID)) << 16;

    if ((s8)g_Challenge.characters[g_TeamManagement.playerIndexNoVariants].inGameMissionTracker[0].shownOnPauseMenu != 0) {
        descTextID = starMissionDisplayRules[requirementRow][0].textID;
    } else if (starMissionDisplayRules[requirementRow][0].minScoutRow <= g_Challenge.difficulty) {
        descTextID = TEXT_MENUS_STAR_MISSION_HIDDEN;
    } else {
        descTextID = TEXT_MENUS_STAR_MISSION_NEEDS_DIFFICULTY;
    }

    if (g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber == CHECK_STARS_SCENE_LOAD) {
        g_TeamManagement.textBlocks[0] = text_initializeNewChannel((UnkText988Arg*)scene, 0x4F, 0, TEXT_BANK_MENUS, charID + TEXT_MENUS_CHARACTER_NAME_BASE, 0);
        g_TeamManagement.textBlocks[1] = text_initializeNewChannel((UnkText988Arg*)scene, 0x50, 1, TEXT_BANK_MENUS,
            starRankTextIDs[characterStaticIndexes[charID].requirementRow] + challenge_getStarRank(g_TeamManagement.playerIndexNoVariants), 0);
        g_TeamManagement.textBlocks[2] = text_initializeNewChannel((UnkText988Arg*)scene, 0x51, 0, TEXT_BANK_MENUS, descTextID, 0);
        screenTextArray.blocks[g_TeamManagement.textBlocks[2]].justify = 1;
    } else {
        text_setPtrToWhereCharsAreStored(g_TeamManagement.textBlocks[0], TEXT_BANK_MENUS, charID + TEXT_MENUS_CHARACTER_NAME_BASE);
        text_setPtrToWhereCharsAreStored(g_TeamManagement.textBlocks[1], TEXT_BANK_MENUS,
            starRankTextIDs[characterStaticIndexes[charID].requirementRow] + challenge_getStarRank(g_TeamManagement.playerIndexNoVariants));
        text_setPtrToWhereCharsAreStored(g_TeamManagement.textBlocks[2], TEXT_BANK_MENUS, descTextID);
    }

    for (i = 0; i < g_TeamManagement.numberOfChallengeStarsForPlayer; i++) {
        if (isStarMissionComplete(g_TeamManagement.playerIndexNoVariants, i)) {
            REC_IN(scene, 0x3B, i)->flags |= UI_FLAG_VISIBLE;
            REC_IN(scene, 0x3B, i)->playMode = UI_PLAY_FORWARD;
        } else {
            REC_IN(scene, 0x3B, i)->flags &= ~UI_FLAG_VISIBLE;
        }
        REC_IN(scene, 0x45, i)->flags &= ~UI_FLAG_VISIBLE;
        REC_IN(scene, 0x31, i)->flags &= ~UI_FLAG_VISIBLE;
        REC_IN(scene, 0x45, i)->frame = 0;
    }
}
