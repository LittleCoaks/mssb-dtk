#include "main/frontend/game_settings_related.h"
#include "main/frontend/game_settings_screen.h"
#include "main/ui/File_0x80035838.h"
#include "main/frontend/start_game.h"
#include "main/frontend/control_options_screen.h"
#include "main/frontend/game_settings_input.h"
#include "main/frontend/stadium_select_dol.h"
#include "main/frontend/game_set_up_step.h"
#include "main/file/assets.h"
#include "main/frontend/game_settings_values.h"


u32 skyPanoramaFileDescriptor[4] = {ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS};


void updateGameSettingsScreen(void) {
    GameSettingsScreenState* settings = &gameSettings;
    int i;

    switch (settings->step) {
    case GAME_SETTINGS_STEP_STADIUM_SELECT:
        stadiumSelect();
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
