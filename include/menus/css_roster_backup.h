#ifndef __MENUS_CSS_ROSTER_BACKUP_H_
#define __MENUS_CSS_ROSTER_BACKUP_H_

#include "game/character_stats.h"
#include "menus/css_work.h"
#include "static/UnknownHomes_Static.h"

/* Tentative definitions, on purpose without extern: include this only in a
 * file built with -common on. character_select.c in menus.rel uses all three.
 * team_management.c in the DOL uses none of them, so mwld strips its copies,
 * but they still count in the inflated size of lbl_803C5144
 * (docs/common_bss.md). MWCC lists unused commons in reverse definition
 * order, which gives menus.rel's address order. */

/* css_backupRosterStats copies inMemRoster here. The last 4 bytes have no
 * known use: the slot in menus.rel and the DOL's inflation both count them. */
typedef struct {
    /* 0x000 */ CharacterStats stats[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
    /* 0xB40 */ u8 _B40[4];
} CssRosterBackup; // size: 0xB44

CharacterGridCursors menuCursors;
CssRosterBackup lbl_2_bss_E8CC;
LineUpInfo lbl_2_bss_DCE8[TEAMS_PER_GAME][PLAYERS_PER_TEAM]; // backup of lineUpInfoStruct

#endif
