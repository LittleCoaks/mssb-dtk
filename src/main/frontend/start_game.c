#include "main/frontend/start_game.h"
#include "main/frontend/game_settings_screen.h"
#include "main/frontend/cursor_lock.h"
#include "main/sound/menu_music.h"
#include "main/ui/spani_default.h"
#include "main/challenge/cap_application.h"
#include "main/ui/scene_transition.h"
#include "main/system/scene_task_list.h"
#include "main/sound/sound_setup.h"
#include "main/team_management/orderchange.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/roster_data.h"
#include "main/team_management/team_management.h"
#include "main/team_management/team_state.h"
#include "Dolphin/os.h"
#include "menus/system/menu_screen.h"
#include "main/frontend/menu_header.h"
#include "main/frontend/game_set_up_step.h"
#include "main/frontend/menu_numbers.h"

GameSetupScreenState gameSetupScreenState;

/* Byte view of gameSettings, whose fields past 0x33 are not yet named. */

void exitGameSettings(void) {
    int i;

    switch (gameSettings.exitStep) {
    case GAME_SETTINGS_EXIT_BEGIN:
        gameSetupScreenState.removeRequested = TRUE;
        Static_Stats_Tables.removeMenuBackground = 1;
        menuNumber.removeNow = 1;
        stopMenuMusic();
        popAllButCommonSoundGroup();
        gameSettings.exitStep++;
        break;
    case GAME_SETTINGS_EXIT_APPLY:
        if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
            if (gameSetUpStep.currentCharacterSelectProcess[0] == GAME_SETTINGS_PROCESS_START_MATCH && gameSetUpStep.currentCharacterSelectProcess[1] != 0) {
                makeCursorMovable(1);
            }
            return;
        }

        for (i = 0; i < ARRAY_COUNT(g_d_GameSettings.PlayerPorts); i++) {
            if (g_d_GameSettings.PlayerPorts[i] < ARRAY_COUNT(inningSetting.controlOptions)) {
                inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].easyBatting = gameSettings.control[i][CONTROL_OPTION_EASY_BATTING];
                inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoFielding = gameSettings.control[i][CONTROL_OPTION_AUTO_FIELDING];
                inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoRunning = gameSettings.control[i][CONTROL_OPTION_AUTO_RUNNING];
                inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].dropSpot = gameSettings.control[i][CONTROL_OPTION_DROP_SPOT];
            } else {
                inningSetting.controlOptions[i].easyBatting = gameSettings.control[i][CONTROL_OPTION_EASY_BATTING];
                inningSetting.controlOptions[i].autoFielding = gameSettings.control[i][CONTROL_OPTION_AUTO_FIELDING];
                inningSetting.controlOptions[i].autoRunning = gameSettings.control[i][CONTROL_OPTION_AUTO_RUNNING];
                inningSetting.controlOptions[i].dropSpot = gameSettings.control[i][CONTROL_OPTION_DROP_SPOT];
            }
        }

        g_d_GameSettings.home_AwaySetting = gameSettings.value[GAME_SETTING_BATTING_ORDER];
        inningSetting.starSkillsSetting = gameSettings.value[GAME_SETTING_STAR_SKILLS];
        inningSetting.inningCount = gameSettings.value[GAME_SETTING_INNINGS] * 2 + 1;
        if (gameSettings.value[GAME_SETTING_MERCY]) {
            inningSetting.runsNeededForMercy = MERCY_RUNS_NEEDED;
        } else {
            inningSetting.runsNeededForMercy = 0;
        }

        inningSetting._pad_6[0] = 0;
        if (gameSettings.startMatch == 1) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                unregisterUIContainer(0xF);
                unregisterUIContainer(0x12);
                unregisterUIContainer(0x9);
                unregisterUIContainer(0x6);
                g_MatchInfo._06[9] = 0;
                OSReport("Goto Game ..... option end \n");
                changeMenuScreen(MENU_SCREEN_EXIT);
            } else {
                transferStatsToInMemRoster(0);
                capApplicationFunction();
                unregisterUIContainer(0xF);
                unregisterUIContainer(0x9);
                unregisterUIContainer(0x6);
                popAllButCommonSoundGroup();
                g_TeamManagement.editingCpuTeam = 0;
                g_MatchInfo._06[9] = 0;
                changeScene(SCENE_TRANSITION_TO_MATCH, 6);
                g_MatchInfo.challengeHeaderStarted = 0;
                Static_Stats_Tables.removeMenuBackground = 1;
                menuNumber.removeNow = 1;
                changeMenuScreen(MENU_SCREEN_EXIT);
            }
        } else {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                g_MatchInfo.menuBackgroundChangeRequested = 1;
                g_MatchInfo.prevMenuBackground = g_MatchInfo.menuBackground;
                g_MatchInfo.menuBackground = 2;
                menuNumber.screen = MENU_HEADER_STADIUM_SELECT;
                menuNumber.prevLabel = menuNumber.label;
                menuNumber.label = menuHeaderScreens[MENU_HEADER_STADIUM_SELECT].label;
                changeMenuScreen(MENU_SCREEN_STADIUM_SELECT);
            } else {
#if VERSION >= VERSION_JP // the demos also take down the menu background here
                gameSettings.unk32 = 0;
                gameSetupScreenState.removeRequested = TRUE;
#else
                gameSetupScreenState.removeRequested = TRUE;
                Static_Stats_Tables.removeMenuBackground = 1;
                gameSettings.unk32 = 0;
#endif
                changeMenuScreen(MENU_SCREEN_TEAM_MANAGEMENT);
            }
        }

        gameSettings.exitStep = GAME_SETTINGS_EXIT_BEGIN;
        gameSettings.step = GAME_SETTINGS_STEP_STADIUM_SELECT;
        removeCurrentDrawingItem();
        break;
    }
}
