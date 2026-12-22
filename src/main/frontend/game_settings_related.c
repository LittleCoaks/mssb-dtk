#include "main/frontend/game_settings_related.h"
#include "main/frontend/game_settings_screen.h"
#include "main/ui/File_0x80035838.h"
#include "main/frontend/start_game.h"
#include "main/frontend/control_options_screen.h"
#include "main/frontend/game_settings_input.h"
#include "main/frontend/stadium_select_dol.h"
#include "main/frontend/game_set_up_step.h"
#include "main/file/assets.h"

extern GameSetUpStep gameSetUpStep;

u32 skyPanoramaFileDescriptor[4] = {ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS};

void gameSettings_noOp(void);

void updateGameSettingsScreen(void) {
    GameSettingsScreenState* settings = &gameSettings;
    int i;

    switch (settings->step) {
    case 0:
        stadiumSelect();
        break;
    case 1:
        if (gameSetUpStep.currentCharacterSelectProcess[0] == 0) {
            settings->step++;
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            gameSettingsControllerInputs(i);
        }
        break;
    case 3:
        for (i = 0; i < 2; i++) {
            controlOptionsScreen(i);
        }
        break;
    case 4:
        if (loadUIContainer(skyPanoramaFileDescriptor, 6) != 0) {
            gameSettings.unk32 = 1;
            settings->step = 0;
        }
        break;
    case 5:
        exitGameSettings();
        break;
    }
    gameSettings_noOp();
}
