#include "main/team_management/check_stars_menu.h"
#include "static/UnknownHomes_Static.h"
#include "main/text/text.h"
#include "main/ui/File_0x80034e20.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x80034cec.h"
#include "main/team_management/star_progression_menu.h"
#include "main/team_management/challenge_star_menu1.h"
#include "main/team_management/challenge_star_menu2.h"
#include "main/team_management/orderchange.h"
#include "main/system/sub.h"
#include "main/challenge/challenge_progress.h"

#define SCENE_RECORD(scene, i) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + (i)].object)
// Records 3 onward are the character list, one per roster slot.
#define CHAR_LIST_RECORD(scene, slot) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + 3 + (slot)].object)

static inline void freeTextBlocks(void) {
    int i;

    for (i = 0; i < 3; i++) {
        text_freeBlock(g_TeamManagement.textBlocks[i]);
    }
}

void challengeCheckStarsMenuLoading(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;

    switch (g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber) {
    case CHECK_STARS_SCENE_LOAD:
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd == FALSE) {
            SCENE_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            SCENE_RECORD(scene, 30)->playMode = UI_PLAY_FORWARD;
            SCENE_RECORD(scene, 3)->playMode = UI_PLAY_FORWARD;
            challengeDrawStarsOnMissionMenu();
            drawStarProgressionMenu(scene);
            if (isStarMissionComplete(g_TeamManagement.playerIndexNoVariants, g_TeamManagement.checkStarsMenuStarIndex) != 0) {
                SCENE_RECORD(scene, 35)->flags |= UI_FLAG_VISIBLE;
                SCENE_RECORD(scene, 35)->frame = 0;
                SCENE_RECORD(scene, 35)->playMode = UI_PLAY_FORWARD;
                SCENE_RECORD(scene, 69)->frame = 0x10000;
            }
            g_TeamManagement.challengeCheckStarsMenuLoadingInd = TRUE;
        }
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd != FALSE) {
            int n = 0;

            n += stopUIRecordAtFrame(scene, 1, 0x0A) != FALSE;
            if (n == 1) {
                g_TeamManagement.challengeCheckStarsMenuLoadingInd = FALSE;
                g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber = CHECK_STARS_SCENE_NONE;
            }
        }
        break;

    case CHECK_STARS_SCENE_EXIT:
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd == FALSE) {
            SCENE_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
            SCENE_RECORD(scene, 30)->playMode = UI_PLAY_BACKWARD;
            g_TeamManagement.challengeCheckStarsMenuLoadingInd = TRUE;
        }
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd != FALSE) {
            int n = 0;

            n += stopUIRecordAtFrame(scene, 1, 0) != FALSE;
            n += stopUIRecordAtFrame(scene, 0x1E, 0) != FALSE;
            if (n == 2) {
                g_TeamManagement.checkStarsMenuRemoveRequested = TRUE;
                g_TeamManagement.challengeCheckStarsMenuLoadingInd = FALSE;
                g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber = CHECK_STARS_SCENE_NONE;
                freeTextBlocks();
                detachSceneText(scene);
            }
        }
        break;

    case CHECK_STARS_SCENE_MOVE_IN_CHAR_LIST:
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd == FALSE) {
            CHAR_LIST_RECORD(scene, g_TeamManagement.checkStarsMenuCharIndex)->frame = 0;
            CHAR_LIST_RECORD(scene, g_TeamManagement.checkStarsMenuCharIndex)->playMode = UI_PLAY_FORWARD;
            CHAR_LIST_RECORD(scene, g_TeamManagement.checkStarsMenuPrevCharIndex)->frame = 0x000A0000;
            CHAR_LIST_RECORD(scene, g_TeamManagement.checkStarsMenuPrevCharIndex)->playMode = UI_PLAY_BACKWARD;
            drawStarProgressionMenu(scene);
            if (isStarMissionComplete(g_TeamManagement.playerIndexNoVariants, g_TeamManagement.checkStarsMenuStarIndex) != 0) {
                SCENE_RECORD(scene, 35)->flags |= UI_FLAG_VISIBLE;
                SCENE_RECORD(scene, 35)->frame = 0;
                SCENE_RECORD(scene, 35)->playMode = UI_PLAY_FORWARD;
                SCENE_RECORD(scene, 69)->frame = 0x10000;
            } else {
                SCENE_RECORD(scene, 35)->flags &= ~UI_FLAG_VISIBLE;
                SCENE_RECORD(scene, 69)->frame = 0;
            }
            g_TeamManagement.challengeCheckStarsMenuLoadingInd = TRUE;
        }
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd != FALSE) {
            g_TeamManagement.challengeCheckStarsMenuLoadingInd = FALSE;
            g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber = CHECK_STARS_SCENE_NONE;
        }
        break;

    case CHECK_STARS_SCENE_MOVE_IN_STAR_LIST:
        checkStarsMenu_moveInStarList(scene);
        break;

    case CHECK_STARS_SCENE_EXIT_CHAR_VIEW:
        checkStarsMenu_exitCharView(scene);
        break;

    case CHECK_STARS_SCENE_LOAD_CHAR_VIEW:
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd == FALSE) {
            SCENE_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
            SCENE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            SCENE_RECORD(scene, 69)->flags |= UI_FLAG_VISIBLE;
            SCENE_RECORD(scene, 69)->playMode = UI_PLAY_FORWARD;
            g_TeamManagement.challengeCheckStarsMenuLoadingInd = TRUE;
        }
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd != FALSE) {
            int n = 0;

            n += stopUIRecordAtFrame(scene, 1, 0x14) != FALSE;
            if (n == 1) {
                g_TeamManagement.challengeCheckStarsMenuLoadingInd = FALSE;
                g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber = CHECK_STARS_SCENE_NONE;
            }
        }
        break;

    default:
        break;
    }

    if (g_TeamManagement.checkStarsMenuRemoveRequested != FALSE) {
        g_TeamManagement.checkStarsMenuRemoveRequested = FALSE;
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
    }
}
