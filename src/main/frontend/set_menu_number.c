#include "main/frontend/set_menu_number.h"
#include "main/challenge/unlocks.h"
#include "main/system/rel_loader.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/team_state.h"
#include "main/team_management/star_menu.h"
#include "main/team_management/scout_flag_menu.h"
#include "main/team_management/team_management_load.h"
#include "main/system/scene_task_list.h"
#include "main/frontend/menu_header.h"
#include "main/frontend/menu_numbers.h"


#define SET_MENU(id)                                              \
    menuNumber.screen = (id);                                         \
    menuNumber.prevLabel = menuNumber.label;                                \
    menuNumber.label = menuHeaderScreens[(id)].label

void SetMenuNumber(void) {
    int i;
    s16 menu;
    u8 found = FALSE;
    u8 code;

    if (g_d_GameSettings.activeRel != ACTIVE_REL_GAME) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            menu = MENU_HEADER_CHALLENGE_BATTING_ORDER;
        } else {
            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                if (superstarUnlocked[i] != 0) {
                    found = TRUE;
                    break;
                }
            }
            if (found) {
                menu = MENU_HEADER_BATTING_ORDER_SUPERSTARS;
            } else {
                menu = MENU_HEADER_BATTING_ORDER;
            }
        }
        SET_MENU(menu);
    }

    code = g_TeamManagement.teamMenuType[g_TeamManagement.playerWhoPaused];
    if (code != TEAM_MENU_TYPE_SCOUT_FLAGS && code != TEAM_MENU_TYPE_STAR_MISSIONS) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE &&
            g_TeamManagement.scoutFlagHelpOpen != 0 &&
            superstarUnlocked[0xE4] == 0) {
            insertSceneTask(scoutFlagHelp_open, 0x3000);
        }
        insertSceneTask(teamManagementGraphics_initialLoad, 0x3000);
    } else {
        if (code == TEAM_MENU_TYPE_SCOUT_FLAGS) {
            insertSceneTask(scoutFlagMenu, 0x3000);
        } else {
            insertSceneTask(starMenu, 0x3000);
        }
    }
}
