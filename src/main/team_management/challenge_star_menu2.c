#include "main/team_management/challenge_star_menu2.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "game/challenge/star_mission_data.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034e20.h"
#include "main/system/sub.h"

#define SCENE_RECORD(scene, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i)].object)
#define SCENE_RECORD_IN(scene, base, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (base) + (i)].object)

void checkStarsMenu_moveInStarList(MenuScene* scene) {
    u8 requirementRow;
    u16 textID;

    if (g_TeamManagement.challengeCheckStarsMenuLoadingInd == 0) {
        requirementRow = characterStaticIndexes[g_TeamManagement.playerIndexNoVariants].requirementRow;

        if (isStarMissionComplete(g_TeamManagement.playerIndexNoVariants, g_TeamManagement.checkStarsMenuStarIndex)) {
            SCENE_RECORD(scene, 35)->flags |= UI_FLAG_VISIBLE;
            SCENE_RECORD(scene, 35)->frame = 0;
            SCENE_RECORD(scene, 35)->playMode = UI_PLAY_FORWARD;

            SCENE_RECORD_IN(scene, 0x31, g_TeamManagement.checkStarsMenuStarIndex)->flags |= UI_FLAG_VISIBLE;
            SCENE_RECORD_IN(scene, 0x31, g_TeamManagement.checkStarsMenuStarIndex)->frame = 0;
            SCENE_RECORD_IN(scene, 0x31, g_TeamManagement.checkStarsMenuStarIndex)->playMode = UI_PLAY_FORWARD;

            SCENE_RECORD_IN(scene, 0x45, g_TeamManagement.checkStarsMenuStarIndex)->frame = 0x10000;
        } else {
            SCENE_RECORD(scene, 35)->flags &= ~UI_FLAG_VISIBLE;
            SCENE_RECORD_IN(scene, 0x31, g_TeamManagement.checkStarsMenuStarIndex)->flags &= ~UI_FLAG_VISIBLE;
            SCENE_RECORD_IN(scene, 0x45, g_TeamManagement.checkStarsMenuStarIndex)->frame = 0;
        }

        SCENE_RECORD_IN(scene, 0x45, g_TeamManagement.checkStarsMenuStarIndex)->flags |= UI_FLAG_VISIBLE;
        SCENE_RECORD_IN(scene, 0x45, g_TeamManagement.checkStarsMenuStarIndex)->playMode = UI_PLAY_FORWARD;

        if (isStarMissionComplete(g_TeamManagement.playerIndexNoVariants, g_TeamManagement.checkStarsMenuPrevStarIndex)) {
            SCENE_RECORD_IN(scene, 0x31, g_TeamManagement.checkStarsMenuPrevStarIndex)->flags &= ~UI_FLAG_VISIBLE;
            SCENE_RECORD_IN(scene, 0x27, g_TeamManagement.checkStarsMenuPrevStarIndex)->frame = 0;
        } else {
            SCENE_RECORD_IN(scene, 0x27, g_TeamManagement.checkStarsMenuPrevStarIndex)->frame = 0;
        }

        SCENE_RECORD_IN(scene, 0x45, g_TeamManagement.checkStarsMenuPrevStarIndex)->flags &= ~UI_FLAG_VISIBLE;
        SCENE_RECORD_IN(scene, 0x45, g_TeamManagement.checkStarsMenuPrevStarIndex)->playMode = UI_PLAY_FORWARD;

        if ((s8)g_Challenge.characters[g_TeamManagement.playerIndexNoVariants].inGameMissionTracker[g_TeamManagement.checkStarsMenuStarIndex].shownOnPauseMenu != 0) {
            textID = starMissionDisplayRules[requirementRow][g_TeamManagement.checkStarsMenuStarIndex].textID;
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
        g_TeamManagement.challengeCheckStarsMenuLoadingInd = 0;
        g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber = CHECK_STARS_SCENE_NONE;
    }
}
