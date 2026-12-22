#include "main/frontend/start_game.h"
#include "main/frontend/game_settings_screen.h"
#include "main/frontend/cursor_lock.h"
#include "main/sound/File_0x80062a50.h"
#include "main/ui/File_0x80035ca4.h"
#include "main/challenge/cap_application.h"
#include "main/ui/File_0x800204cc.h"
#include "main/system/scene_task_list.h"
#include "main/sound/File_0x80021410.h"
#include "main/team_management/orderchange.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/os.h"
#include "menus/system/menu_screen.h"
#include "main/frontend/menu_header.h"

typedef struct MenuLabel {
    /* 0x0 */ u8 _0[8];
    /* 0x8 */ u16 label;
    /* 0xA */ u8 _A[6];
} MenuLabel;

extern u8 menuNumber[0x28];
extern MenuLabel menuHeaderScreens[];
GameSetupScreenState gameSetupScreenState;
extern GameSetUpStep gameSetUpStep;

/* Byte view of gameSettings, whose fields past 0x33 are not yet named. */
#define GS ((u8 *)&gameSettings)

void exitGameSettings(void) {
    int i;

    switch (GS[0x35]) {
    case 0:
        gameSetupScreenState.removeRequested = TRUE;
        Static_Stats_Tables._48AF[0] = 1;
        menuNumber[0x26] = 1;
        stopMenuMusic();
        maybeLoadsGameSoundFiles();
        GS[0x35]++;
        break;
    case 1:
        if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
            if (gameSetUpStep.currentCharacterSelectProcess[0] == 0x31 && gameSetUpStep.currentCharacterSelectProcess[1] != 0) {
                makeCursorMovable(1);
            }
            return;
        }

        for (i = 0; i < ARRAY_COUNT(g_d_GameSettings.PlayerPorts); i++) {
            if (g_d_GameSettings.PlayerPorts[i] < ARRAY_COUNT(inningSetting.controlOptions)) {
                inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].easyBatting = GS[0x45 + 4 * i];
                inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoFielding = GS[0x46 + 4 * i];
                inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].autoRunning = GS[0x47 + 4 * i];
                inningSetting.controlOptions[g_d_GameSettings.PlayerPorts[i]].dropSpot = GS[0x48 + 4 * i];
            } else {
                inningSetting.controlOptions[i].easyBatting = GS[0x45 + 4 * i];
                inningSetting.controlOptions[i].autoFielding = GS[0x46 + 4 * i];
                inningSetting.controlOptions[i].autoRunning = GS[0x47 + 4 * i];
                inningSetting.controlOptions[i].dropSpot = GS[0x48 + 4 * i];
            }
        }

        g_d_GameSettings.home_AwaySetting = ((s8 *)&gameSettings)[0x3C];
        inningSetting.starSkillsSetting = ((s8 *)&gameSettings)[0x3D];
        inningSetting.inningCount = ((s8 *)&gameSettings)[0x3E] * 2 + 1;
        if (((s8 *)&gameSettings)[0x3F]) {
            inningSetting.runsNeededForMercy = 10;
        } else {
            inningSetting.runsNeededForMercy = 0;
        }

        inningSetting._pad_6[0] = 0;
        if (GS[0x34] == 1) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                unregisterObjectByID(0xF);
                unregisterObjectByID(0x12);
                unregisterObjectByID(0x9);
                unregisterObjectByID(0x6);
                ((u8 *)&g_MatchInfo)[0xF] = 0;
                OSReport("Goto Game ..... option end \n");
                changeMenuScreen(MENU_SCREEN_EXIT);
            } else {
                transferStatsToInMemRoster(0);
                capApplicationFunction();
                unregisterObjectByID(0xF);
                unregisterObjectByID(0x9);
                unregisterObjectByID(0x6);
                maybeLoadsGameSoundFiles();
                g_TeamManagement.editingCpuTeam = 0;
                ((u8 *)&g_MatchInfo)[0xF] = 0;
                changeScene(SCENE_TRANSITION_LOADING_OUT, 6);
                ((u8 *)&g_MatchInfo)[0x11] = 0;
                Static_Stats_Tables._48AF[0] = 1;
                menuNumber[0x26] = 1;
                changeMenuScreen(MENU_SCREEN_EXIT);
            }
        } else {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                g_MatchInfo.menuBackgroundChanged = 1;
                g_MatchInfo.prevMenuBackground = g_MatchInfo.menuBackground;
                g_MatchInfo.menuBackground = 2;
                menuNumber[0x00] = MENU_HEADER_STADIUM_SELECT;
                menuNumber[0x09] = menuNumber[0x08];
                menuNumber[0x08] = menuHeaderScreens[MENU_HEADER_STADIUM_SELECT].label;
                changeMenuScreen(MENU_SCREEN_STADIUM_SELECT);
            } else {
                gameSettings.unk32 = 0;
                gameSetupScreenState.removeRequested = TRUE;
                changeMenuScreen(MENU_SCREEN_TEAM_MANAGEMENT);
            }
        }

        GS[0x35] = 0;
        gameSettings.step = 0;
        removeCurrentDrawingItem();
        break;
    }
}
