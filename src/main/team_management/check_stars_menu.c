#include "main/team_management/check_stars_menu.h"
#include "main/team_management/team_state.h"
#include "main/text/text.h"
#include "main/ui/ui_records.h"
#include "main/system/scene_task_list.h"
#include "main/ui/spani_default.h"
#include "main/team_management/star_progression_menu.h"
#include "main/team_management/check_stars_exit_view.h"
#include "main/team_management/check_stars_move.h"
#include "main/team_management/orderchange.h"
#include "main/system/sub.h"
#include "main/challenge/challenge_progress.h"
#include "main/team_management/star_menu.h"

// Records 3 onward are the character list, one per roster slot.
#define CHAR_LIST_RECORD(scene, slot) ((UIRecord*)graphicsRelatedArray[(scene)->firstHandle + REC_CHAR_LIST + (slot)].object)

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
            UI_RECORD(scene, REC_CHAR_PANEL)->playMode = UI_PLAY_FORWARD;
            UI_RECORD(scene, REC_STAR_DETAIL_PANEL)->playMode = UI_PLAY_FORWARD;
            UI_RECORD(scene, REC_CHAR_LIST)->playMode = UI_PLAY_FORWARD;
            challengeDrawStarsOnMissionMenu();
            drawStarProgressionMenu(scene);
            if (isStarMissionComplete(g_TeamManagement.playerIndexNoVariants, g_TeamManagement.checkStarsMenuStarIndex) != 0) {
                UI_RECORD(scene, REC_STAR_DETAIL_COMPLETE)->flags |= UI_FLAG_VISIBLE;
                UI_RECORD(scene, REC_STAR_DETAIL_COMPLETE)->frame = 0;
                UI_RECORD(scene, REC_STAR_DETAIL_COMPLETE)->playMode = UI_PLAY_FORWARD;
                UI_RECORD(scene, REC_STAR_CURSOR)->frame = UI_FRAME(1);
            }
            g_TeamManagement.challengeCheckStarsMenuLoadingInd = TRUE;
        }
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd != FALSE) {
            int n = 0;

            n += stopUIRecordAtFrame(scene, REC_CHAR_PANEL, 0x0A) != FALSE;
            if (n == 1) {
                g_TeamManagement.challengeCheckStarsMenuLoadingInd = FALSE;
                g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber = CHECK_STARS_SCENE_NONE;
            }
        }
        break;

    case CHECK_STARS_SCENE_EXIT:
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd == FALSE) {
            UI_RECORD(scene, REC_CHAR_PANEL)->playMode = UI_PLAY_BACKWARD;
            UI_RECORD(scene, REC_STAR_DETAIL_PANEL)->playMode = UI_PLAY_BACKWARD;
            g_TeamManagement.challengeCheckStarsMenuLoadingInd = TRUE;
        }
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd != FALSE) {
            int n = 0;

            n += stopUIRecordAtFrame(scene, REC_CHAR_PANEL, 0) != FALSE;
            n += stopUIRecordAtFrame(scene, REC_STAR_DETAIL_PANEL, 0) != FALSE;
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
            CHAR_LIST_RECORD(scene, g_TeamManagement.checkStarsMenuPrevCharIndex)->frame = UI_FRAME(10);
            CHAR_LIST_RECORD(scene, g_TeamManagement.checkStarsMenuPrevCharIndex)->playMode = UI_PLAY_BACKWARD;
            drawStarProgressionMenu(scene);
            if (isStarMissionComplete(g_TeamManagement.playerIndexNoVariants, g_TeamManagement.checkStarsMenuStarIndex) != 0) {
                UI_RECORD(scene, REC_STAR_DETAIL_COMPLETE)->flags |= UI_FLAG_VISIBLE;
                UI_RECORD(scene, REC_STAR_DETAIL_COMPLETE)->frame = 0;
                UI_RECORD(scene, REC_STAR_DETAIL_COMPLETE)->playMode = UI_PLAY_FORWARD;
                UI_RECORD(scene, REC_STAR_CURSOR)->frame = UI_FRAME(1);
            } else {
                UI_RECORD(scene, REC_STAR_DETAIL_COMPLETE)->flags &= ~UI_FLAG_VISIBLE;
                UI_RECORD(scene, REC_STAR_CURSOR)->frame = 0;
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
            UI_RECORD(scene, REC_CHAR_PANEL)->playMode = UI_PLAY_FORWARD;
            UI_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            UI_RECORD(scene, REC_STAR_CURSOR)->flags |= UI_FLAG_VISIBLE;
            UI_RECORD(scene, REC_STAR_CURSOR)->playMode = UI_PLAY_FORWARD;
            g_TeamManagement.challengeCheckStarsMenuLoadingInd = TRUE;
        }
        if (g_TeamManagement.challengeCheckStarsMenuLoadingInd != FALSE) {
            int n = 0;

            n += stopUIRecordAtFrame(scene, REC_CHAR_PANEL, 0x14) != FALSE;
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
