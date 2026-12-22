#include "main/frontend/File_0x80049878.h"
#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "main/frontend/game_settings_screen.h"

u8 lbl_803C5EF8[0xC];


void initGameSettingsScreenState(void) {
    int i;

    lbl_803C5EF8[0] = 0;
    lbl_803C5EF8[4] = 0;
    lbl_803C5EF8[1] = 0;
    lbl_803C5EF8[5] = 0;
    lbl_803C5EF8[2] = 0;
    lbl_803C5EF8[6] = 0;
    lbl_803C5EF8[3] = 0;
    lbl_803C5EF8[7] = 0;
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
        gameSettings.control[0][CONTROL_OPTION_EASY_BATTING] = 0;
        gameSettings.control[0][CONTROL_OPTION_AUTO_FIELDING] = 0;
        gameSettings.control[0][CONTROL_OPTION_AUTO_RUNNING] = 0;
        gameSettings.control[0][CONTROL_OPTION_DROP_SPOT] = 1;
        gameSettings.prevControl[0][CONTROL_OPTION_EASY_BATTING] = 0;
        gameSettings.prevControl[0][CONTROL_OPTION_AUTO_FIELDING] = 0;
        gameSettings.prevControl[0][CONTROL_OPTION_AUTO_RUNNING] = 0;
        gameSettings.prevControl[0][CONTROL_OPTION_DROP_SPOT] = 1;
        gameSettings.control[1][CONTROL_OPTION_EASY_BATTING] = 0;
        gameSettings.control[1][CONTROL_OPTION_AUTO_FIELDING] = 0;
        gameSettings.control[1][CONTROL_OPTION_AUTO_RUNNING] = 0;
        gameSettings.control[1][CONTROL_OPTION_DROP_SPOT] = 1;
        gameSettings.prevControl[1][CONTROL_OPTION_EASY_BATTING] = 0;
        gameSettings.prevControl[1][CONTROL_OPTION_AUTO_FIELDING] = 0;
        gameSettings.prevControl[1][CONTROL_OPTION_AUTO_RUNNING] = 0;
        gameSettings.prevControl[1][CONTROL_OPTION_DROP_SPOT] = 1;
        gameSettings.control[2][CONTROL_OPTION_EASY_BATTING] = 0;
        gameSettings.control[2][CONTROL_OPTION_AUTO_FIELDING] = 0;
        gameSettings.control[2][CONTROL_OPTION_AUTO_RUNNING] = 0;
        gameSettings.control[2][CONTROL_OPTION_DROP_SPOT] = 1;
        gameSettings.prevControl[2][CONTROL_OPTION_EASY_BATTING] = 0;
        gameSettings.prevControl[2][CONTROL_OPTION_AUTO_FIELDING] = 0;
        gameSettings.prevControl[2][CONTROL_OPTION_AUTO_RUNNING] = 0;
        gameSettings.prevControl[2][CONTROL_OPTION_DROP_SPOT] = 1;
        gameSettings.control[3][CONTROL_OPTION_EASY_BATTING] = 0;
        gameSettings.control[3][CONTROL_OPTION_AUTO_FIELDING] = 0;
        gameSettings.control[3][CONTROL_OPTION_AUTO_RUNNING] = 0;
        gameSettings.control[3][CONTROL_OPTION_DROP_SPOT] = 1;
        gameSettings.prevControl[3][CONTROL_OPTION_EASY_BATTING] = 0;
        gameSettings.prevControl[3][CONTROL_OPTION_AUTO_FIELDING] = 0;
        gameSettings.prevControl[3][CONTROL_OPTION_AUTO_RUNNING] = 0;
        gameSettings.prevControl[3][CONTROL_OPTION_DROP_SPOT] = 1;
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
        if (inningSetting.runsNeededForMercy == 10) {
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
            if (g_Challenge._16C2 == 0x2A) {
                gameSettings.value[GAME_SETTING_INNINGS] = challengeInnings[g_d_GameSettings.challengeDifficulty].finalBossInningLimit / 2;
            } else {
                gameSettings.value[GAME_SETTING_INNINGS] = challengeInnings[g_d_GameSettings.challengeDifficulty].inningLimit / 2;
            }
        }
    }

    if (g_d_GameSettings._06 == 2) {
        gameSettings.page = 1;
        gameSettings.prevCursor[0] = 0;
        gameSettings.cursor[0] = 0;
        gameSettings.prevCursor[1] = 0;
        gameSettings.cursor[1] = 0;
        gameSettings.prevCursor[2] = 0;
        gameSettings.cursor[2] = 0;
        gameSettings.prevCursor[3] = 0;
        gameSettings.cursor[3] = 0;
        gameSettings.step = 3;
    } else {
        gameSettings.prevCursor[0] = 0;
        gameSettings.cursor[0] = 0;
        gameSettings.page = 0;
        gameSettings.step = 1;
    }
}
