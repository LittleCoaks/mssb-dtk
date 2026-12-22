#include "main/frontend/control_options_screen.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "main/frontend/game_settings_screen.h"
#include "main/frontend/game_settings_values.h"
#include "main/frontend/process_code_update.h"
#include "main/team_management/orderchange.h"
#include "musyx/musyx.h"
#include "main/frontend/menu_header.h"

typedef struct MenuLabel {
    /* 0x0 */ u8 _0[8];
    /* 0x8 */ u16 label;
    /* 0xA */ u8 _A[6];
} MenuLabel;

/* Byte at offset off of gameSettings, whose fields past 0x33 are not yet named. */
#define GS(off) gameSettings.unk33[(off) - 0x33]

extern u8 menuNumber[0x28];
extern MenuLabel menuHeaderScreens[];
extern u8 menuFxVolumes[];
extern GameSetUpStep gameSetUpStep;

/* Moves the port's cursor (gameSettings + 0x65) up or down the settings list, keeping the old row at + 0x69. */
static inline void moveOptionsCursor(controllerInputStruct *in, u8 idx) {
    s32 value;
    s32 limit;

    value = (s8)GS(0x65 + idx);
    GS(0x69 + idx) = GS(0x65 + idx);

    if (GS(0x36) == 0) {
        limit = 5;
    } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
        limit = 4;
    } else {
        limit = 2;
    }

    if (in->processedInput & INPUT_BUTTON_UP) {
        value--;
        if (value < 0) {
            if (GS(0x36) == 0) {
                value = 4;
            } else {
                value = 3;
            }
        }
        updateCharacterSelectProcessCode(idx, 0x30);
        playMenuInputSound(0x8);
    } else if (in->processedInput & INPUT_BUTTON_DOWN) {
        value++;
        if (value == limit) {
            value = 0;
        }
        updateCharacterSelectProcessCode(idx, 0x30);
        playMenuInputSound(0x4);
    }

    GS(0x65 + idx) = value;
}

void controlOptionsScreen(u8 port) {
    u8 found = FALSE;
    s8 idx;
    controllerInputStruct inputs;
    controllerInputStruct *in;

    if (g_d_GameSettings.PlayerPorts[port] == Static_Stats_Tables.playerNumberByPort[port]) {
        idx = port;
        found = TRUE;
    }

    if (!found) {
        return;
    }

    if (gameSetUpStep.currentCharacterSelectProcess[0] != 0 || gameSetUpStep.currentCharacterSelectProcess[1] != 0) {
        return;
    }

    in = &inputs;
    in->currentHeldInput = 0;
    in->newInput = 0;
    in->processedInput = 0;
    in->currentHeldInput = Static_Stats_Tables.controllerInputs[idx].currentHeldInput;
    in->newInput = Static_Stats_Tables.controllerInputs[idx].newInput;
    in->processedInput = Static_Stats_Tables.controllerInputs[idx].processedInput;

    if ((inputs.processedInput & INPUT_BUTTON_UP) || (inputs.processedInput & INPUT_BUTTON_DOWN)) {
        moveOptionsCursor(&inputs, idx);
    } else if (inputs.processedInput & INPUT_BUTTON_LEFT) {
        gameSettingsLeftRightPressed(0, (u8)idx);
    } else if (inputs.processedInput & INPUT_BUTTON_RIGHT) {
        gameSettingsLeftRightPressed(1, (u8)idx);
    } else if ((inputs.newInput & INPUT_TRIGGER_L) || (inputs.newInput & INPUT_BUTTON_B)) {
        if (g_d_GameSettings._06 != 2 && GS(0x36) == 1) {
            GS(0x36) = 0;
            gameSettings.step = 2;

            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                menuNumber[0] = MENU_HEADER_CHALLENGE_GAME_SETTINGS;
                menuNumber[9] = menuNumber[8];
                menuNumber[8] = menuHeaderScreens[MENU_HEADER_CHALLENGE_GAME_SETTINGS].label;
            } else {
                menuNumber[0] = MENU_HEADER_GAME_SETTINGS;
                menuNumber[9] = menuNumber[8];
                menuNumber[8] = menuHeaderScreens[MENU_HEADER_GAME_SETTINGS].label;
            }

            updateCharacterSelectProcessCode(0, 0x2C);
            if (inputs.newInput & INPUT_BUTTON_B) {
                playMenuInputSound(0x200);
            } else {
                sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
            }
        }
    }
}
