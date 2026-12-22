#include "main/team_management/create_team_management_ingame.h"
#include "main/team_management/File_0x80047fe4.h"
#include "main/system/scene_task_list.h"
#include "static/UnknownHomes_Static.h"

void createTeamManagementScreen_inGame(u32 priority, s8 team, u8 player) {
    insertSceneTask(updateTeamManagementProcess, priority);
    g_TeamManagement.teamManagementProcessID = 0;
    g_TeamManagement.teamThatPaused = team;
    g_TeamManagement.onMainPauseMenu = 0;
    if (g_d_GameSettings._06 != 2) {
        g_TeamManagement.playerWhoPaused = 0;
    } else {
        g_TeamManagement.playerWhoPaused = player;
    }
}
