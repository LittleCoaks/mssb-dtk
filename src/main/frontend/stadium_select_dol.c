#include "main/frontend/stadium_select_dol.h"
#include "main/ui/scene_transition.h"
#include "main/frontend/game_settings_init.h"
#include "main/frontend/menu_numbers.h"
#include "main/frontend/game_settings_screen.h"
#include "main/frontend/process_code_update.h"
#include "main/frontend/start_game.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/team_management.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "main/frontend/game_set_up_step.h"


#if VERSION >= VERSION_JP // in the demos this is in game_settings_update.c
void stadiumSelect(void) {
    if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && sceneTransition.done == 0) {
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
    }
    g_MatchInfo.menuBackgroundChangeRequested = 1;
    g_MatchInfo.prevMenuBackground = g_MatchInfo.menuBackground;
    g_MatchInfo.menuBackground = 3;
    initGameSettingsScreenState();
    memset(&gameSetupScreenState, 0, sizeof(gameSetupScreenState));
    updateMenuNumbers();
    updateCharacterSelectProcessCode(0, GAME_SETTINGS_PROCESS_OPEN);
}
#endif
