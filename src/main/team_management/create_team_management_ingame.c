#include "main/team_management/create_team_management_ingame.h"
#include "main/team_management/team_management.h"
#include "main/system/scene_task_list.h"
#include "main/system/rel_loader.h"
#include "main/team_management/character_tables.h"
#include "main/team_management/team_state.h"

void createTeamManagementScreen_inGame(u32 priority, s8 team, u8 player) {
    insertSceneTask(updateTeamManagementProcess, priority);
    g_TeamManagement.teamManagementProcessID = 0;
    g_TeamManagement.teamThatPaused = team;
    g_TeamManagement.onMainPauseMenu = 0;
    if (g_d_GameSettings.activeRel != ACTIVE_REL_GAME) {
        g_TeamManagement.playerWhoPaused = 0;
    } else {
        g_TeamManagement.playerWhoPaused = player;
    }
}
