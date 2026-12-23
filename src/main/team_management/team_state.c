#define TEAM_MANAGEMENT_LOCAL_VIEW
#include "main/team_management/team_state.h"

struct {
    TeamManagementState_s state;
    u8 unused[0x24C98 - sizeof(TeamManagementState_s)];
} g_TeamManagement;
