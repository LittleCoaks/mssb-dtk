#include "main/frontend/game_settings_values.h"
#include "main/frontend/game_settings_screen.h"
#include "main/frontend/process_code_update.h"
#include "main/team_management/orderchange.h"
#include "static/UnknownHomes_Static.h"

// The number of values each row cycles through (limit in gameSettingsLeftRightPressed).
#define INNINGS_CHOICES 5 // innings 1, 3, 5, 7 and 9: value * 2 + 1
#define TOGGLE_CHOICES 2  // batting order (home or away), star skills and mercy

/* Byte at offset off of gameSettings, whose fields past 0x33 are not yet named. */

// Common .bss owned by this TU (0x803C5F04): the first unit after
// File_0x80049878.c that uses it, and its main reader before character_select.c.
// Its slot is its own size, so it is the only common of its object.
GameSettingsScreenState gameSettings;

void gameSettings_noOp(void) {
    int i;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        return;
    }
    if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
        return;
    }
    for (i = 0; i < (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD ? 4 : 2); i++) {
    }
}

// direction is 0 for left and 1 for right. The two-value rows shown as on then off (star skills and
// mercy) step the other way, so each branch jumps into the other for them.
void gameSettingsLeftRightPressed(u8 direction, int portArg) {
    s8 row;
    s32 limit = 0;
    int port = portArg & 0xFF;

    gameSettings.prevCursor[port] = gameSettings.cursor[port];
    // The original reads the cursor unsigned here, and the (u8) cast is needed to match.
    row = (u8)gameSettings.cursor[port];
    if (row == GAME_SETTING_START && gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
        return;
    }
    gameSettings.direction[port] = direction;
    if (direction == 0) {
        if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
            if (row == GAME_SETTING_STAR_SKILLS || row == GAME_SETTING_MERCY) {
                goto inc;
            }
        dec:
            gameSettings.prevValue[row] = gameSettings.value[row];
            gameSettings.value[row]--;
            switch (row) {
            case GAME_SETTING_INNINGS:
                limit = INNINGS_CHOICES;
                break;
            case GAME_SETTING_BATTING_ORDER:
            case GAME_SETTING_STAR_SKILLS:
            case GAME_SETTING_MERCY:
                limit = TOGGLE_CHOICES;
                break;
            }
            if (gameSettings.value[row] < 0) {
                gameSettings.value[row] = limit - 1;
            }
            if (gameSettings.prevValue[row] != gameSettings.value[row]) {
                updateCharacterSelectProcessCode((u8)portArg, GAME_SETTINGS_PROCESS_CHANGE);
                playMenuInputSound(0x2);
            }
        } else {
            gameSettings.prevControl[port][row] = gameSettings.control[port][row];
            switch (row) {
            case CONTROL_OPTION_EASY_BATTING:
                if (gameSettings.control[port][CONTROL_OPTION_EASY_BATTING] != 0) {
                    gameSettings.control[port][CONTROL_OPTION_EASY_BATTING] = 0;
                }
                break;
            case CONTROL_OPTION_AUTO_FIELDING:
                if (gameSettings.control[port][CONTROL_OPTION_AUTO_FIELDING] != 0) {
                    gameSettings.control[port][CONTROL_OPTION_AUTO_FIELDING] = 0;
                }
                break;
            case CONTROL_OPTION_AUTO_RUNNING:
                if (gameSettings.control[port][CONTROL_OPTION_AUTO_RUNNING] != 0) {
                    gameSettings.control[port][CONTROL_OPTION_AUTO_RUNNING] = 0;
                }
                break;
            case CONTROL_OPTION_DROP_SPOT:
                if (gameSettings.control[port][CONTROL_OPTION_DROP_SPOT] == 0) {
                    gameSettings.control[port][CONTROL_OPTION_DROP_SPOT] = 1;
                }
                break;
            }
            if (gameSettings.prevControl[port][row] != gameSettings.control[port][row]) {
                updateCharacterSelectProcessCode((u8)portArg, GAME_SETTINGS_PROCESS_CHANGE);
                playMenuInputSound(0x2);
            }
        }
    } else {
        if (gameSettings.page == GAME_SETTINGS_PAGE_SETTINGS) {
            if (row == GAME_SETTING_STAR_SKILLS || row == GAME_SETTING_MERCY) {
                goto dec;
            }
        inc:
            gameSettings.prevValue[row] = gameSettings.value[row];
            gameSettings.value[row]++;
            switch (row) {
            case GAME_SETTING_INNINGS:
                limit = INNINGS_CHOICES;
                break;
            case GAME_SETTING_BATTING_ORDER:
            case GAME_SETTING_STAR_SKILLS:
            case GAME_SETTING_MERCY:
                limit = TOGGLE_CHOICES;
                break;
            }
            if (gameSettings.value[row] == limit) {
                gameSettings.value[row] = 0;
            }
            if (gameSettings.prevValue[row] != gameSettings.value[row]) {
                updateCharacterSelectProcessCode((u8)portArg, GAME_SETTINGS_PROCESS_CHANGE);
                playMenuInputSound(0x2);
            }
        } else {
            gameSettings.prevControl[port][row] = gameSettings.control[port][row];
            switch (row) {
            case CONTROL_OPTION_EASY_BATTING:
                if (gameSettings.control[port][CONTROL_OPTION_EASY_BATTING] == 0) {
                    gameSettings.control[port][CONTROL_OPTION_EASY_BATTING] = 1;
                }
                break;
            case CONTROL_OPTION_AUTO_FIELDING:
                if (gameSettings.control[port][CONTROL_OPTION_AUTO_FIELDING] == 0) {
                    gameSettings.control[port][CONTROL_OPTION_AUTO_FIELDING] = 1;
                }
                break;
            case CONTROL_OPTION_AUTO_RUNNING:
                if (gameSettings.control[port][CONTROL_OPTION_AUTO_RUNNING] == 0) {
                    gameSettings.control[port][CONTROL_OPTION_AUTO_RUNNING] = 1;
                }
                break;
            case CONTROL_OPTION_DROP_SPOT:
                if (gameSettings.control[port][CONTROL_OPTION_DROP_SPOT] != 0) {
                    gameSettings.control[port][CONTROL_OPTION_DROP_SPOT] = 0;
                }
                break;
            }
            if (gameSettings.prevControl[port][row] != gameSettings.control[port][row]) {
                updateCharacterSelectProcessCode((u8)portArg, GAME_SETTINGS_PROCESS_CHANGE);
                playMenuInputSound(0x2);
            }
        }
    }
}

void resetGameSettingsToDefaults(void) {
    int i;

    gameSettings.value[GAME_SETTING_START] = 0;
    gameSettings.prevValue[GAME_SETTING_START] = 0;
    gameSettings.value[GAME_SETTING_BATTING_ORDER] = 1;
    gameSettings.value[GAME_SETTING_STAR_SKILLS] = 1;
    gameSettings.value[GAME_SETTING_INNINGS] = 2;
    gameSettings.value[GAME_SETTING_MERCY] = 0;
    gameSettings.prevValue[GAME_SETTING_BATTING_ORDER] = 1;
    gameSettings.prevValue[GAME_SETTING_STAR_SKILLS] = 1;
    gameSettings.prevValue[GAME_SETTING_INNINGS] = 2;
    gameSettings.prevValue[GAME_SETTING_MERCY] = 0;
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        gameSettings.control[i][CONTROL_OPTION_EASY_BATTING] = 0;
        gameSettings.control[i][CONTROL_OPTION_AUTO_FIELDING] = 0;
        gameSettings.control[i][CONTROL_OPTION_AUTO_RUNNING] = 0;
        gameSettings.control[i][CONTROL_OPTION_DROP_SPOT] = 1;
        gameSettings.prevControl[i][CONTROL_OPTION_EASY_BATTING] = 0;
        gameSettings.prevControl[i][CONTROL_OPTION_AUTO_FIELDING] = 0;
        gameSettings.prevControl[i][CONTROL_OPTION_AUTO_RUNNING] = 0;
        gameSettings.prevControl[i][CONTROL_OPTION_DROP_SPOT] = 1;
    }
}
