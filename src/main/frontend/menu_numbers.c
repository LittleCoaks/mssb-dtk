#include "main/frontend/menu_numbers.h"
#include "main/frontend/game_setup_screen.h"
#include "main/system/scene_task_list.h"
#include "main/system/rel_loader.h"
#include "main/team_management/character_tables.h"
#include "main/frontend/menu_header.h"


#define SET_MENU(id)                   \
    menuNumber.screen = (id);              \
    menuNumber.prevLabel = menuNumber.label;     \
    menuNumber.label = menuHeaderScreens[(id)].label

void updateMenuNumbers(void) {
    if (g_d_GameSettings.activeRel == ACTIVE_REL_GAME) {
        insertSceneTask(initMenuHeaderScene, 0);
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            SET_MENU(MENU_HEADER_CHALLENGE_CONTROL_SETTINGS);
        } else {
            SET_MENU(MENU_HEADER_CONTROL_SETTINGS);
        }
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        SET_MENU(MENU_HEADER_CHALLENGE_GAME_SETTINGS);
    } else {
        SET_MENU(MENU_HEADER_GAME_SETTINGS);
    }
    insertSceneTask(gameSetup_init, 0x3000);
}
