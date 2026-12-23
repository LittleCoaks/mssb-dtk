#include "main/frontend/game_settings_input.h"
#include "menus/system/menu_sounds.h"
#include "main/frontend/game_settings_screen.h"
#include "main/frontend/game_settings_values.h"
#include "main/frontend/process_code_update.h"
#include "main/sound/menu_music.h"
#include "main/sound/sound_setup.h"
#include "main/ui/scene_transition.h"
#include "main/team_management/orderchange.h"
#include "game/math/vec_math.h"
#include "main/frontend/start_game.h"
#include "main/system/input_types.h"
#include "main/system/rel_loader.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/roster_data.h"
#include "musyx/musyx.h"
#include "main/frontend/menu_header.h"
#include "main/frontend/game_set_up_step.h"
#include "main/frontend/menu_numbers.h"

/* Byte view of gameSettings, whose fields past 0x33 are not yet named. */

u32 lbl_803CBCF0;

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

        gameSettings.prevCursor[0] = gameSettings.cursor[0];
        cursor = gameSettings.cursor[0];
        mode = gameSettings.page;
        if (mode == GAME_SETTINGS_PAGE_SETTINGS) {
            limit = GAME_SETTING_COUNT;
        } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
            limit = CONTROL_OPTION_COUNT;
        } else {
            limit = 2;
        }

        if (inputs.processedInput & INPUT_BUTTON_UP) {
            cursor--;
            if (cursor < 0) {
                if (mode == GAME_SETTINGS_PAGE_SETTINGS) {
                    cursor = GAME_SETTING_MERCY;
                } else {
                    cursor = CONTROL_OPTION_DROP_SPOT;
                }
            }
            updateCharacterSelectProcessCode(0, GAME_SETTINGS_PROCESS_CHANGE);
            playMenuInputSound(0x8);
        } else if (inputs.processedInput & INPUT_BUTTON_DOWN) {
            cursor++;
            if (cursor == limit) {
                cursor = 0;
            }
            updateCharacterSelectProcessCode(0, GAME_SETTINGS_PROCESS_CHANGE);
            playMenuInputSound(0x4);
        }
        gameSettings.cursor[0] = cursor;
    } else if (inputs.processedInput & INPUT_BUTTON_LEFT) {
        gameSettingsLeftRightPressed(0, 0);
    } else if (inputs.processedInput & INPUT_BUTTON_RIGHT) {
        gameSettingsLeftRightPressed(1, 0);
    } else if (inputs.newInput & INPUT_TRIGGER_R) {
        if (g_d_GameSettings.activeRel == ACTIVE_REL_GAME) {
            return;
        }

        gameSettings.page = GAME_SETTINGS_PAGE_CONTROLS;
        gameSettings.step = GAME_SETTINGS_STEP_CONTROLS_INPUT;
        gameSettings.prevCursor[0] = gameSettings.cursor[0];
        gameSettings.cursor[0] = 0;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            menuNumber.screen = MENU_HEADER_CHALLENGE_CONTROL_SETTINGS;
            menuNumber.prevLabel = menuNumber.label;
            menuNumber.label = menuHeaderScreens[MENU_HEADER_CHALLENGE_CONTROL_SETTINGS].label;
        } else {
            menuNumber.screen = MENU_HEADER_CONTROL_SETTINGS;
            menuNumber.prevLabel = menuNumber.label;
            menuNumber.label = menuHeaderScreens[MENU_HEADER_CONTROL_SETTINGS].label;
        }

        updateCharacterSelectProcessCode(0, GAME_SETTINGS_PROCESS_TO_CONTROLS);
#if VERSION >= VERSION_JP // the demos have no sound for the R trigger
        sndFXStartEx(MENU_SFX_CURSOR, menuFxVolumes[0], SOUND_PAN_CENTER, 0);
#endif
    } else if (inputs.newInput & INPUT_BUTTON_A) {
        if (gameSettings.cursor[0] != 0) {
            return;
        }

        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            updateCharacterSelectProcessCode(0, GAME_SETTINGS_PROCESS_START_MATCH);
            gameSettings.exitStep = GAME_SETTINGS_EXIT_BEGIN;
        } else {
            Static_Stats_Tables._48B0 = 1;
            gameSetupScreenState.removeRequested = TRUE;
            stopMenuMusic();
            popAllButCommonSoundGroup();
            gameSettings.exitStep = GAME_SETTINGS_EXIT_APPLY;
        }
        changeScene(SCENE_TRANSITION_TO_MATCH, 6);
        gameSettings.step = GAME_SETTINGS_STEP_EXIT;
        gameSettings.startMatch = 1;
        playMenuInputSound(0x100);
    } else if (inputs.newInput & INPUT_BUTTON_B) {
        if (gameSettings.cursor[0] != 0) {
            gameSettings.prevCursor[0] = gameSettings.cursor[0];
            gameSettings.cursor[0] = 0;
            updateCharacterSelectProcessCode(0, GAME_SETTINGS_PROCESS_CHANGE);
        } else {
            lbl_803CBCF0 = 0;
            updateCharacterSelectProcessCode(0, GAME_SETTINGS_PROCESS_EXIT);
            gameSettings.step = GAME_SETTINGS_STEP_EXIT;
            gameSettings.startMatch = 0;
            gameSettings.exitStep = GAME_SETTINGS_EXIT_APPLY;
        }
        playMenuInputSound(0x200);
    }
}
