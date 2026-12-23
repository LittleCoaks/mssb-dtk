#include "main/frontend/game_settings_update.h"
#include "main/frontend/game_settings_screen.h"
#include "main/ui/spani_default.h"
#include "main/frontend/start_game.h"
#include "main/frontend/control_options_screen.h"
#include "main/frontend/game_settings_input.h"
#include "main/frontend/stadium_select_dol.h"
#include "main/frontend/game_set_up_step.h"
#include "main/file/assets.h"
#include "main/frontend/game_settings_values.h"
#if VERSION < VERSION_JP
#include "main/frontend/game_settings_init.h"
#include "main/frontend/menu_numbers.h"
#include "main/frontend/process_code_update.h"
#include "main/system/rel_loader.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/roster_data.h"
#include "main/team_management/team_management.h"
#include "main/ui/scene_transition.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#endif


u32 skyPanoramaFileDescriptor[4] = {ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS};


void updateGameSettingsScreen(void) {
    GameSettingsScreenState* settings = &gameSettings;
    int i;

    switch (settings->step) {
    case GAME_SETTINGS_STEP_STADIUM_SELECT:
#if VERSION >= VERSION_JP
        stadiumSelect();
#else // in the demos stadiumSelect and initGameSettingsScreenState are written out here
        if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
            break;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && sceneTransition.done == 0) {
            changeScene(SCENE_TRANSITION_FADE_IN, 6);
        }
        g_MatchInfo.menuBackgroundChangeRequested = 1;
        g_MatchInfo.prevMenuBackground = g_MatchInfo.menuBackground;
        g_MatchInfo.menuBackground = 3;
        for (i = 0; i < 4; i++) {
            lbl_803C5EF8[i] = 0;
            lbl_803C5EF8[i + 4] = 0;
        }
        gameSettings.unk2E = 0;

        if (Static_Stats_Tables.gameSettingsInitialized == FALSE) {
            resetGameSettingsToDefaults();
            Static_Stats_Tables.gameSettingsInitialized = TRUE;
        } else {
            for (i = 0; i < ARRAY_COUNT(g_d_GameSettings.PlayerPorts); i++) {
                if (g_d_GameSettings.PlayerPorts[i] < ARRAY_COUNT(inningSetting.controlOptions)) {
                    gameSettings.control[i][CONTROL_OPTION_EASY_BATTING] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].easyBatting;
                    gameSettings.control[i][CONTROL_OPTION_AUTO_FIELDING] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoFielding;
                    gameSettings.control[i][CONTROL_OPTION_AUTO_RUNNING] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoRunning;
                    gameSettings.control[i][CONTROL_OPTION_DROP_SPOT] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].dropSpot;
                } else {
                    gameSettings.control[i][CONTROL_OPTION_EASY_BATTING] = inningSetting.controlOptions[i].easyBatting;
                    gameSettings.control[i][CONTROL_OPTION_AUTO_FIELDING] = inningSetting.controlOptions[i].autoFielding;
                    gameSettings.control[i][CONTROL_OPTION_AUTO_RUNNING] = inningSetting.controlOptions[i].autoRunning;
                    gameSettings.control[i][CONTROL_OPTION_DROP_SPOT] = inningSetting.controlOptions[i].dropSpot;
                }
            }
            gameSettings.value[GAME_SETTING_BATTING_ORDER] = g_d_GameSettings.home_AwaySetting;
            gameSettings.value[GAME_SETTING_STAR_SKILLS] = inningSetting.starSkillsSetting;
            gameSettings.value[GAME_SETTING_INNINGS] = inningSetting.inningCount / 2;
            if (inningSetting.runsNeededForMercy == MERCY_RUNS_NEEDED) {
                gameSettings.value[GAME_SETTING_MERCY] = TRUE;
            } else {
                gameSettings.value[GAME_SETTING_MERCY] = FALSE;
            }
            inningSetting._pad_6[0] = 0;
        }

        if (g_d_GameSettings.activeRel == ACTIVE_REL_GAME) {
            gameSettings.page = GAME_SETTINGS_PAGE_CONTROLS;
            for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
                gameSettings.prevCursor[i] = 0;
                gameSettings.cursor[i] = 0;
            }
            settings->step = GAME_SETTINGS_STEP_CONTROLS_INPUT;
        } else {
            gameSettings.prevCursor[0] = 0;
            gameSettings.cursor[0] = 0;
            gameSettings.page = GAME_SETTINGS_PAGE_SETTINGS;
            settings->step = GAME_SETTINGS_STEP_WAIT_PROCESS;
        }
        memset(&gameSetupScreenState, 0, sizeof(gameSetupScreenState));
        updateMenuNumbers();
        updateCharacterSelectProcessCode(0, GAME_SETTINGS_PROCESS_OPEN);
#endif
        break;
    case GAME_SETTINGS_STEP_WAIT_PROCESS:
        if (gameSetUpStep.currentCharacterSelectProcess[0] == 0) {
            settings->step++;
        }
        break;
    case GAME_SETTINGS_STEP_SETTINGS_INPUT:
        for (i = 0; i < 2; i++) {
            gameSettingsControllerInputs(i);
        }
        break;
    case GAME_SETTINGS_STEP_CONTROLS_INPUT:
        for (i = 0; i < 2; i++) {
            controlOptionsScreen(i);
        }
        break;
    case GAME_SETTINGS_STEP_LOAD_SKY:
        if (loadUIContainer(skyPanoramaFileDescriptor, 6) != 0) {
            gameSettings.unk32 = 1;
            settings->step = GAME_SETTINGS_STEP_STADIUM_SELECT;
        }
        break;
    case GAME_SETTINGS_STEP_EXIT:
        exitGameSettings();
        break;
    }
    gameSettings_noOp();
}
