# main/main/team_management/scout_flag_menu  (.text 100.00%, 2/2 functions matched)
Status: complete

## Open questions
- `teamName[1]` (0x470E in Static_Stats_Tables) is used as `(x % 4) << 16` for the frame of the opponent-captain record. The codegen matches; the field name is a guess from the header and was not renamed.
- `scoutFlagMenuUIRecords` is declared `UIRecordDescriptor scoutFlagMenuUIRecords[]` in this file's header. The name comes from symbols.txt; the real name is unknown.
- scoutFlagMenu_update was placed in this unit by the default gap rule (docs/splits.md). Nothing in it contradicts that: it is scoutFlagMenu's per-frame callback (scoutFlagMenu stores it in currentDrawingItem->func) and uses the same g_TeamManagement scout-flag fields and flag-record layout. A real name for it needs evidence beyond that.
- Sound id 0x1B1 (vol 0x7F, pan 0x3F) has no name; team_management_screens.c uses the same call.
