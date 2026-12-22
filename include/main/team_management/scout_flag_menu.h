#ifndef __TEAM_MANAGEMENT_SCOUT_FLAG_MENU_H_
#define __TEAM_MANAGEMENT_SCOUT_FLAG_MENU_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

extern UIRecordDescriptor scoutFlagMenuUIRecords[];
void scoutFlagMenu_update(void);

void scoutFlagMenu(void);
void scoutFlagHelp_open(void);
extern UIRecordDescriptor scoutFlagHelpUIRecords[];

#endif // !__TEAM_MANAGEMENT_SCOUT_FLAG_MENU_H_
