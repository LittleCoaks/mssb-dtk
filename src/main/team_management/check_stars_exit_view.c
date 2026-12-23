#include "main/team_management/check_stars_exit_view.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "game/challenge/star_mission_data.h"
#include "main/text/text.h"
#include "main/ui/ui_records.h"
#include "main/team_management/orderchange.h"
#include "main/system/sub.h"

void checkStarsMenu_exitCharView(MenuScene* scene) {
    s16 requirementRow;
    s16 textID;
    int i;
    int starIndex;

    if (g_TeamManagement.challengeCheckStarsMenuLoadingInd == 0) {
        requirementRow = characterStaticIndexes[g_TeamManagement.playerIndexNoVariants].requirementRow;

        UI_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
        UI_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;

        for (i = 0; i < g_TeamManagement.numberOfChallengeStarsForPlayer; i++) {
            UI_RECORD_AT(scene, 0x31, i)->flags &= ~UI_FLAG_VISIBLE;
            UI_RECORD_AT(scene, 0x45, i)->frame = 0;
            UI_RECORD_AT(scene, 0x45, i)->flags &= ~UI_FLAG_VISIBLE;
        }

        UI_RECORD(scene, 35)->flags &= ~UI_FLAG_VISIBLE;
        if (isStarMissionComplete(g_TeamManagement.playerIndexNoVariants, g_TeamManagement.checkStarsMenuStarIndex)) {
            UI_RECORD(scene, 35)->flags |= UI_FLAG_VISIBLE;
            UI_RECORD(scene, 35)->frame = 0;
            UI_RECORD(scene, 35)->playMode = UI_PLAY_FORWARD;

            UI_RECORD_AT(scene, 0x31, g_TeamManagement.checkStarsMenuStarIndex)->flags |= UI_FLAG_VISIBLE;
            UI_RECORD_AT(scene, 0x31, g_TeamManagement.checkStarsMenuStarIndex)->frame = 0;
            UI_RECORD_AT(scene, 0x31, g_TeamManagement.checkStarsMenuStarIndex)->playMode = UI_PLAY_FORWARD;

            UI_RECORD_AT(scene, 0x45, g_TeamManagement.checkStarsMenuStarIndex)->frame = UI_FRAME(1);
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
        BOOL reset = stopUIRecordAtFrame(scene, 1, 10) != FALSE;
        if (reset == TRUE) {
            g_TeamManagement.challengeCheckStarsMenuLoadingInd = 0;
            g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber = CHECK_STARS_SCENE_NONE;
        }
    }
}
