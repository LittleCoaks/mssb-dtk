#ifndef __TEAM_MANAGEMENT_TEAM_MANAGEMENT_LOAD_H_
#define __TEAM_MANAGEMENT_TEAM_MANAGEMENT_LOAD_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

void teamManagementGraphics_initialLoad(void);
extern UIRecordDescriptor teamManagementUIRecords[];
extern UIRecordDescriptor teamManagementInGameUIRecords[];

/* The number of a record of the two tables that comes after the star moves page. The demos have more records on that
 * page: four in teamManagementUIRecords and two in teamManagementInGameUIRecords. */
#define TEAM_RECORD(record) ((record) + DEMO_VALUE(4, 0))
#define TEAM_INGAME_RECORD(record) ((record) + DEMO_VALUE(2, 0))

#endif // !__TEAM_MANAGEMENT_TEAM_MANAGEMENT_LOAD_H_
