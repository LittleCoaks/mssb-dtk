#include "main/frontend/File_0x80049878.h"
#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "main/frontend/game_settings_screen.h"

u8 lbl_803C5EF8[0xC];

#define GS ((u8 *)&gameSettings)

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
    GS[0x2E] = 0;

    if (Static_Stats_Tables.gameSettingsInitialized == FALSE) {
        GS[0x3B] = 0;
        GS[0x40] = 0;
        GS[0x3C] = 1;
        GS[0x3D] = 1;
        GS[0x3E] = 2;
        GS[0x3F] = FALSE;
        GS[0x41] = 1;
        GS[0x42] = 1;
        GS[0x43] = 2;
        GS[0x44] = 0;
        GS[0x45] = 0;
        GS[0x46] = 0;
        GS[0x47] = 0;
        GS[0x48] = 1;
        GS[0x55] = 0;
        GS[0x56] = 0;
        GS[0x57] = 0;
        GS[0x58] = 1;
        GS[0x49] = 0;
        GS[0x4A] = 0;
        GS[0x4B] = 0;
        GS[0x4C] = 1;
        GS[0x59] = 0;
        GS[0x5A] = 0;
        GS[0x5B] = 0;
        GS[0x5C] = 1;
        GS[0x4D] = 0;
        GS[0x4E] = 0;
        GS[0x4F] = 0;
        GS[0x50] = 1;
        GS[0x5D] = 0;
        GS[0x5E] = 0;
        GS[0x5F] = 0;
        GS[0x60] = 1;
        GS[0x51] = 0;
        GS[0x52] = 0;
        GS[0x53] = 0;
        GS[0x54] = 1;
        GS[0x61] = 0;
        GS[0x62] = 0;
        GS[0x63] = 0;
        GS[0x64] = 1;
        Static_Stats_Tables.gameSettingsInitialized = TRUE;
    } else {
        for (i = 0; i < ARRAY_COUNT(g_d_GameSettings.PlayerPorts); i++) {
            if (g_d_GameSettings.PlayerPorts[i] < ARRAY_COUNT(inningSetting.controlOptions)) {
                GS[0x45 + 4 * i] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].easyBatting;
                GS[0x46 + 4 * i] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoFielding;
                GS[0x47 + 4 * i] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoRunning;
                GS[0x48 + 4 * i] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].dropSpot;
            } else {
                GS[0x45 + 4 * i] = inningSetting.controlOptions[i].easyBatting;
                GS[0x46 + 4 * i] = inningSetting.controlOptions[i].autoFielding;
                GS[0x47 + 4 * i] = inningSetting.controlOptions[i].autoRunning;
                GS[0x48 + 4 * i] = inningSetting.controlOptions[i].dropSpot;
            }
        }

        GS[0x3C] = g_d_GameSettings.home_AwaySetting;
        GS[0x3D] = inningSetting.starSkillsSetting;
        ((s8 *)&gameSettings)[0x3E] = inningSetting.inningCount / 2;
        if (inningSetting.runsNeededForMercy == 10) {
            GS[0x3F] = TRUE;
        } else {
            GS[0x3F] = FALSE;
        }
        inningSetting._pad_6[0] = 0;
    }

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        for (i = 0; i < ARRAY_COUNT(g_d_GameSettings.PlayerPorts); i++) {
            if (g_d_GameSettings.PlayerPorts[i] < ARRAY_COUNT(inningSetting.controlOptions)) {
                GS[0x45 + 4 * i] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].easyBatting;
                GS[0x46 + 4 * i] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoFielding;
                GS[0x47 + 4 * i] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoRunning;
                GS[0x48 + 4 * i] = inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].dropSpot;
            } else {
                GS[0x45 + 4 * i] = inningSetting.controlOptions[i].easyBatting;
                GS[0x46 + 4 * i] = inningSetting.controlOptions[i].autoFielding;
                GS[0x47 + 4 * i] = inningSetting.controlOptions[i].autoRunning;
                GS[0x48 + 4 * i] = inningSetting.controlOptions[i].dropSpot;
            }
        }

        GS[0x3C] = 0;
        GS[0x3F] = TRUE;
        GS[0x3D] = 1;
        GS[0x3C] = 0;
        GS[0x41] = 0;
        GS[0x44] = 1;
        GS[0x3F] = TRUE;

        if (g_Challenge.captainCharID != CHAR_ID_BOWSER) {
            if ((int)g_Challenge.opponentCaptainCharID == CHAR_ID_BOWSER) {
                ((s8 *)&gameSettings)[0x3E] = challengeInnings[g_d_GameSettings.challengeDifficulty].finalBossInningLimit / 2;
            } else if ((int)g_Challenge.opponentCaptainCharID != CHAR_ID_BOWSER && g_Challenge.captainCharID != CHAR_ID_BOWSER) {
                ((s8 *)&gameSettings)[0x3E] = challengeInnings[g_d_GameSettings.challengeDifficulty].inningLimit / 2;
            }
        } else {
            if (g_Challenge._16C2 == 0x2A) {
                ((s8 *)&gameSettings)[0x3E] = challengeInnings[g_d_GameSettings.challengeDifficulty].finalBossInningLimit / 2;
            } else {
                ((s8 *)&gameSettings)[0x3E] = challengeInnings[g_d_GameSettings.challengeDifficulty].inningLimit / 2;
            }
        }
    }

    if (g_d_GameSettings._06 == 2) {
        GS[0x36] = 1;
        GS[0x69] = 0;
        GS[0x65] = 0;
        GS[0x6A] = 0;
        GS[0x66] = 0;
        GS[0x6B] = 0;
        GS[0x67] = 0;
        GS[0x6C] = 0;
        GS[0x68] = 0;
        gameSettings.step = 3;
    } else {
        GS[0x69] = 0;
        GS[0x65] = 0;
        GS[0x36] = 0;
        gameSettings.step = 1;
    }
}
