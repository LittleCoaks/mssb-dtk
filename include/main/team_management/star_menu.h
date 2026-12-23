#ifndef __TEAM_MANAGEMENT_STAR_MENU_H_
#define __TEAM_MANAGEMENT_STAR_MENU_H_

#include "mssbTypes.h"
#include "main/ui/ui_records.h"

void starMenu(void);
extern UIRecordDescriptor starMissionMenuUIRecords[];
// Its rows.
enum {
    REC_CHAR_PANEL = 1,            // parent of the character list and the rows after it
    REC_CHAR_LIST = 3,             // nine rows, one per roster slot
    REC_STAR_DETAIL_PANEL = 30,    // group for the star's details
    REC_STAR_LIST = 31,            // frame: the star class (0 to 3), which sets 4, 6, 8 or 10 stars
    REC_STAR_DETAIL_COMPLETE = 35, // visible while the star is complete
    REC_CHAR_CLASS = 36,           // frame: the character's class
    REC_CHAR_PORTRAIT = 37,        // frame: the character ID
    REC_STAR_ICON = 39,            // ten rows, one per star
    REC_STAR_CURSOR_DONE = 49,     // ten rows, one per star: complete mark on the star under the cursor
    REC_STAR_DONE = 59,            // ten rows, one per star: complete mark in the list
    REC_STAR_CURSOR = 69,          // ten rows, one per star: highlight on the star under the cursor
};

#endif // !__TEAM_MANAGEMENT_STAR_MENU_H_
