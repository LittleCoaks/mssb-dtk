#define TEAM_MANAGEMENT_LOCAL_VIEW
#include "main/team_management/challenge_star_menu1.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "game/challenge/star_mission_data.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034e20.h"
#include "main/team_management/orderchange.h"
#include "main/system/sub.h"

// The team-management state this unit touches; see TEAM_MANAGEMENT_LOCAL_VIEW
// for why the full-size type is not used.
extern struct {
    /* 0x0000 */ u8 _0000[0xCF7A];
    /* 0xCF7A */ u8 textBlocks[3];
    /* 0xCF7D */ u8 _CF7D[0xCF92 - 0xCF7D];
    /* 0xCF92 */ u8 challengeCheckStarsMenuSceneLoadingNumber;
    /* 0xCF93 */ u8 challengeCheckStarsMenuLoadingInd;
    /* 0xCF94 */ u8 _CF94[0xCF98 - 0xCF94];
    /* 0xCF98 */ s8 checkStarsMenuStarIndex;
    /* 0xCF99 */ u8 _CF99[0xCF9A - 0xCF99];
    /* 0xCF9A */ u8 numberOfChallengeStarsForPlayer;
    /* 0xCF9B */ u8 _CF9B;
    /* 0xCF9C */ s16 playerIndexNoVariants;
} g_TeamManagement;

#define SCENE_RECORD(scene, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i)].object)
#define SCENE_RECORD_IN(scene, base, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (base) + (i)].object)

void someChallengeStarFunction(MenuScene* scene) {
    s16 requirementRow;
    s16 textID;
    int i;
    int starIndex;

    if (g_TeamManagement.challengeCheckStarsMenuLoadingInd == 0) {
        requirementRow = characterStaticIndexes[g_TeamManagement.playerIndexNoVariants].requirementRow;

        SCENE_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
        SCENE_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;

        for (i = 0; i < g_TeamManagement.numberOfChallengeStarsForPlayer; i++) {
            SCENE_RECORD_IN(scene, 0x31, i)->flags &= ~UI_FLAG_VISIBLE;
            SCENE_RECORD_IN(scene, 0x45, i)->frame = 0;
            SCENE_RECORD_IN(scene, 0x45, i)->flags &= ~UI_FLAG_VISIBLE;
        }

        SCENE_RECORD(scene, 35)->flags &= ~UI_FLAG_VISIBLE;
        if (isStarMissionComplete(g_TeamManagement.playerIndexNoVariants, g_TeamManagement.checkStarsMenuStarIndex)) {
            SCENE_RECORD(scene, 35)->flags |= UI_FLAG_VISIBLE;
            SCENE_RECORD(scene, 35)->frame = 0;
            SCENE_RECORD(scene, 35)->playMode = UI_PLAY_FORWARD;

            SCENE_RECORD_IN(scene, 0x31, g_TeamManagement.checkStarsMenuStarIndex)->flags |= UI_FLAG_VISIBLE;
            SCENE_RECORD_IN(scene, 0x31, g_TeamManagement.checkStarsMenuStarIndex)->frame = 0;
            SCENE_RECORD_IN(scene, 0x31, g_TeamManagement.checkStarsMenuStarIndex)->playMode = UI_PLAY_FORWARD;

            SCENE_RECORD_IN(scene, 0x45, g_TeamManagement.checkStarsMenuStarIndex)->frame = 0x10000;
        }

        starIndex = g_TeamManagement.checkStarsMenuStarIndex;
        if ((s8)g_Challenge.characters[g_TeamManagement.playerIndexNoVariants].inGameMissionTracker[starIndex].shownOnPauseMenu != 0) {
            textID = starMissionDisplayRules[requirementRow][starIndex].textID;
        } else if (isStarMissionComplete(g_TeamManagement.playerIndexNoVariants, g_TeamManagement.checkStarsMenuStarIndex)) {
            textID = starMissionDisplayRules[requirementRow][g_TeamManagement.checkStarsMenuStarIndex].textID;
        } else {
            if (starMissionDisplayRules[requirementRow][g_TeamManagement.checkStarsMenuStarIndex].minScoutRow <= g_Challenge.difficulty) {
                textID = TEXT_MENUS_STAR_MISSION_HIDDEN;
            } else {
                textID = TEXT_MENUS_STAR_MISSION_NEEDS_DIFFICULTY;
            }
        }

        text_setPtrToWhereCharsAreStored(g_TeamManagement.textBlocks[2], TEXT_BANK_MENUS, textID);
        g_TeamManagement.challengeCheckStarsMenuLoadingInd = 1;
    }

    if (g_TeamManagement.challengeCheckStarsMenuLoadingInd != 0) {
        BOOL reset = maybeCheckAndResetGrapicsElement(scene, 1, 10) != FALSE;
        if (reset == TRUE) {
            g_TeamManagement.challengeCheckStarsMenuLoadingInd = 0;
            g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber = CHECK_STARS_SCENE_NONE;
        }
    }
}
