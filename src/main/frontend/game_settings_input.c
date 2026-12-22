#include "main/frontend/game_settings_input.h"
#include "main/frontend/game_settings_screen.h"
#include "main/frontend/game_settings_values.h"
#include "main/frontend/process_code_update.h"
#include "main/sound/File_0x80062a50.h"
#include "main/sound/File_0x80021410.h"
#include "main/ui/File_0x800204cc.h"
#include "main/team_management/orderchange.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "musyx/musyx.h"
#include "main/frontend/menu_header.h"

typedef struct MenuLabel {
    /* 0x0 */ u8 _0[8];
    /* 0x8 */ u16 label;
    /* 0xA */ u8 _A[6];
} MenuLabel;

/* Byte view of gameSettings, whose fields past 0x33 are not yet named. */
#define GS ((u8 *)&gameSettings)

extern GameSetUpStep gameSetUpStep;
u32 lbl_803CBCF0;
extern u8 menuNumber[0x28];
extern u8 menuFxVolumes[];
extern MenuLabel menuHeaderScreens[];

void gameSettingsControllerInputs(u8 port) {
    s32 limit;
    s32 cursor;
    controllerInputStruct inputs;
    int i;
    u8 mode;
    u8 isMine = FALSE;

    if (gameSetUpStep.currentCharacterSelectProcess[0] != 0 || gameSetUpStep.currentCharacterSelectProcess[1] != 0) {
        return;
    }

    for (i = 0; i < ARRAY_COUNT(g_d_GameSettings.PlayerPorts); i++) {
        if (g_d_GameSettings.PlayerPorts[i] == Static_Stats_Tables.playerNumberByPort[port]) {
            isMine = TRUE;
        }
    }
    if (!isMine) {
        return;
    }

    inputs.currentHeldInput = Static_Stats_Tables.controllerInputs[port].currentHeldInput;
    inputs.newInput = Static_Stats_Tables.controllerInputs[port].newInput;
    inputs.processedInput = Static_Stats_Tables.controllerInputs[port].processedInput;
    if ((inputs.processedInput & INPUT_BUTTON_UP) || (inputs.processedInput & INPUT_BUTTON_DOWN)) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            return;
        }

        GS[0x69] = GS[0x65];
        cursor = ((s8 *)&gameSettings)[0x65];
        mode = GS[0x36];
        if (mode == 0) {
            limit = 5;
        } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
            limit = 4;
        } else {
            limit = 2;
        }

        if (inputs.processedInput & INPUT_BUTTON_UP) {
            cursor--;
            if (cursor < 0) {
                if (mode == 0) {
                    cursor = 4;
                } else {
                    cursor = 3;
                }
            }
            updateCharacterSelectProcessCode(0, 0x30);
            playMenuInputSound(0x8);
        } else if (inputs.processedInput & INPUT_BUTTON_DOWN) {
            cursor++;
            if (cursor == limit) {
                cursor = 0;
            }
            updateCharacterSelectProcessCode(0, 0x30);
            playMenuInputSound(0x4);
        }
        GS[0x65] = cursor;
    } else if (inputs.processedInput & INPUT_BUTTON_LEFT) {
        gameSettingsLeftRightPressed(0, 0);
    } else if (inputs.processedInput & INPUT_BUTTON_RIGHT) {
        gameSettingsLeftRightPressed(1, 0);
    } else if (inputs.newInput & INPUT_TRIGGER_R) {
        if (g_d_GameSettings._06 == 2) {
            return;
        }

        GS[0x36] = 1;
        gameSettings.step = 3;
        GS[0x69] = GS[0x65];
        GS[0x65] = 0;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            menuNumber[0] = MENU_HEADER_CHALLENGE_CONTROL_SETTINGS;
            menuNumber[9] = menuNumber[8];
            menuNumber[8] = menuHeaderScreens[MENU_HEADER_CHALLENGE_CONTROL_SETTINGS].label;
        } else {
            menuNumber[0] = MENU_HEADER_CONTROL_SETTINGS;
            menuNumber[9] = menuNumber[8];
            menuNumber[8] = menuHeaderScreens[MENU_HEADER_CONTROL_SETTINGS].label;
        }

        updateCharacterSelectProcessCode(0, 0x2B);
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    } else if (inputs.newInput & INPUT_BUTTON_A) {
        if ((s8)GS[0x65] != 0) {
            return;
        }

        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            updateCharacterSelectProcessCode(0, 0x31);
            GS[0x35] = 0;
        } else {
            ((u8 *)&Static_Stats_Tables)[0x48B0] = 1;
            gameSetupScreenState.removeRequested = TRUE;
            stopMenuMusic();
            maybeLoadsGameSoundFiles();
            GS[0x35] = 1;
        }
        changeScene(SCENE_TRANSITION_LOADING_OUT, 6);
        gameSettings.step = 5;
        GS[0x34] = 1;
        playMenuInputSound(0x100);
    } else if (inputs.newInput & INPUT_BUTTON_B) {
        if ((s8)GS[0x65] != 0) {
            GS[0x69] = GS[0x65];
            GS[0x65] = 0;
            updateCharacterSelectProcessCode(0, 0x30);
        } else {
            lbl_803CBCF0 = 0;
            updateCharacterSelectProcessCode(0, 0x2A);
            gameSettings.step = 5;
            GS[0x34] = 0;
            GS[0x35] = 1;
        }
        playMenuInputSound(0x200);
    }
}
