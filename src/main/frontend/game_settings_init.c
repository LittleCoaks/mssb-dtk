#include "main/frontend/game_settings_init.h"
#include "mssbTypes.h"
#include "main/system/rel_loader.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/roster_data.h"
#include "game/challenge/challenge_state.h"
#include "main/frontend/game_settings_screen.h"

#if VERSION >= VERSION_JP // in the demos this is in game_settings_update.c
u8 lbl_803C5EF8[0xC];


void initGameSettingsScreenState(void) {
    int i;

    for (i = 0; i < 4; i++) {
        lbl_803C5EF8[i] = 0;
        lbl_803C5EF8[i + 4] = 0;
    }
    gameSettings.unk2E = 0;

    if (Static_Stats_Tables.gameSettingsInitialized == FALSE) {
        gameSettings.value[GAME_SETTING_START] = 0;
        gameSettings.prevValue[GAME_SETTING_START] = 0;
        gameSettings.value[GAME_SETTING_BATTING_ORDER] = 1;
        gameSettings.value[GAME_SETTING_STAR_SKILLS] = 1;
        gameSettings.value[GAME_SETTING_INNINGS] = 2;
        gameSettings.value[GAME_SETTING_MERCY] = FALSE;
        gameSettings.prevValue[GAME_SETTING_BATTING_ORDER] = 1;
        gameSettings.prevValue[GAME_SETTING_STAR_SKILLS] = 1;
        gameSettings.prevValue[GAME_SETTING_INNINGS] = 2;
        gameSettings.prevValue[GAME_SETTING_MERCY] = 0;
        for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
            gameSettings.control[i][CONTROL_OPTION_EASY_BATTING] = FALSE;
            gameSettings.control[i][CONTROL_OPTION_AUTO_FIELDING] = FALSE;
            gameSettings.control[i][CONTROL_OPTION_AUTO_RUNNING] = FALSE;
            gameSettings.control[i][CONTROL_OPTION_DROP_SPOT] = TRUE;
            gameSettings.prevControl[i][CONTROL_OPTION_EASY_BATTING] = FALSE;
            gameSettings.prevControl[i][CONTROL_OPTION_AUTO_FIELDING] = FALSE;
            gameSettings.prevControl[i][CONTROL_OPTION_AUTO_RUNNING] = FALSE;
            gameSettings.prevControl[i][CONTROL_OPTION_DROP_SPOT] = TRUE;
        }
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

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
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

        gameSettings.value[GAME_SETTING_BATTING_ORDER] = 0;
        gameSettings.value[GAME_SETTING_MERCY] = TRUE;
        gameSettings.value[GAME_SETTING_STAR_SKILLS] = 1;
        gameSettings.value[GAME_SETTING_BATTING_ORDER] = 0;
        gameSettings.prevValue[GAME_SETTING_BATTING_ORDER] = 0;
        gameSettings.prevValue[GAME_SETTING_MERCY] = 1;
        gameSettings.value[GAME_SETTING_MERCY] = TRUE;

        if (g_Challenge.captainCharID != CHAR_ID_BOWSER) {
            if ((int)g_Challenge.opponentCaptainCharID == CHAR_ID_BOWSER) {
                gameSettings.value[GAME_SETTING_INNINGS] = challengeInnings[g_d_GameSettings.challengeDifficulty].finalBossInningLimit / 2;
            } else if ((int)g_Challenge.opponentCaptainCharID != CHAR_ID_BOWSER && g_Challenge.captainCharID != CHAR_ID_BOWSER) {
                gameSettings.value[GAME_SETTING_INNINGS] = challengeInnings[g_d_GameSettings.challengeDifficulty].inningLimit / 2;
            }
        } else {
            if (g_Challenge.currentNode == 0x2A) {
                gameSettings.value[GAME_SETTING_INNINGS] = challengeInnings[g_d_GameSettings.challengeDifficulty].finalBossInningLimit / 2;
            } else {
                gameSettings.value[GAME_SETTING_INNINGS] = challengeInnings[g_d_GameSettings.challengeDifficulty].inningLimit / 2;
            }
        }
    }

    if (g_d_GameSettings.activeRel == ACTIVE_REL_GAME) {
        gameSettings.page = GAME_SETTINGS_PAGE_CONTROLS;
        for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
            gameSettings.prevCursor[i] = 0;
            gameSettings.cursor[i] = 0;
        }
        gameSettings.step = GAME_SETTINGS_STEP_CONTROLS_INPUT;
    } else {
        gameSettings.prevCursor[0] = 0;
        gameSettings.cursor[0] = 0;
        gameSettings.page = GAME_SETTINGS_PAGE_SETTINGS;
        gameSettings.step = GAME_SETTINGS_STEP_WAIT_PROCESS;
    }
}
#endif
