#ifndef __FRONTEND_PROCESS_CODE_UPDATE_H_
#define __FRONTEND_PROCESS_CODE_UPDATE_H_

#include "mssbTypes.h"

/* Per-port process codes passed to updateCharacterSelectProcessCode and
 * dispatched on via gameSetUpStep[0x5D + i]: by css_updateTeamPanels (team_select_ui.c)
 * for captain select (gameSetUpStep[0] == 1) and character select
 * (gameSetUpStep[0] == 2), and by teamManagementGraphics_steadyState for
 * team management. The value space is shared by all of these screens (and
 * by other menus, e.g. game settings and the options screen, whose codes
 * are left as literals). 0x0C (only toggles a slot highlight), 0x39
 * (initTeamManagementScreen, 1P game not entered from screen 0xA) and 0x46
 * (scoutFlagHelpOpen dismissed) are also left as literals. */
typedef enum _CHAR_SELECT_PROCESS {
    /* Captain select */
    /* 0x01 */ CHAR_SELECT_PROCESS_CAP_LOAD = 0x01,                // screen entry, or P2 joins
    /* 0x02 */ CHAR_SELECT_PROCESS_CAP_EXIT = 0x02,                // B back to the previous screen
    /* 0x03 */ CHAR_SELECT_PROCESS_CAP_CURSOR_MOVE = 0x03,
    /* 0x04 */ CHAR_SELECT_PROCESS_CAP_CANCEL = 0x04,              // captain deselected
    /* 0x05 */ CHAR_SELECT_PROCESS_CAP_CANCEL_P1_LOCKED = 0x05,    // deselected while P1's captain stays locked
    /* 0x06 */ CHAR_SELECT_PROCESS_CAP_1P_CHOOSE_CPU = 0x06,       // 1P game: P1 now picks the CPU captain
    /* 0x07 */ CHAR_SELECT_PROCESS_CAP_DONE = 0x07,                // both captains chosen, leaving
    /* 0x08 */ CHAR_SELECT_PROCESS_CAP_RETURN = 0x08,              // back from character select
    /* Character select */
    /* 0x09 */ CHAR_SELECT_PROCESS_CSS_LOAD = 0x09,
    /* 0x0A */ CHAR_SELECT_PROCESS_CSS_LOAD_FROM_CAPTAIN_SELECT = 0x0A, // or challenge mode not from screen 0xB
    /* 0x0B */ CHAR_SELECT_PROCESS_CSS_EXIT = 0x0B,                // backing out of the screen
    /* 0x0C */ CHAR_SELECT_PROCESS_CSS_SHOW_LINEUP_CURSOR = 0x0C,  // showLineupCursor
    /* 0x0D */ CHAR_SELECT_PROCESS_CSS_TOGGLE_GRID = 0x0D,         // onto or off the character grid
    /* 0x0E */ CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE = 0x0E,
    /* 0x0F */ CHAR_SELECT_PROCESS_CSS_SELECT_CHARACTER = 0x0F,    // css_startSelectCharacterAnim
    /* 0x10 */ CHAR_SELECT_PROCESS_CSS_REMOVE_CHARACTER = 0x10,
    /* 0x11 */ CHAR_SELECT_PROCESS_CSS_READY = 0x11,               // css_startReadyAnim
    /* 0x12 */ CHAR_SELECT_PROCESS_CSS_UNREADY = 0x12,             // css_startUnreadyAnim
    /* 0x13 */ CHAR_SELECT_PROCESS_CSS_LEAVE = 0x13,               // both ports: leaving forward to the match
    /* 0x14 */ CHAR_SELECT_PROCESS_CSS_ROSTER_COMPLETE = 0x14,     // all 9 filled, cursor jumps to DONE
    /* 0x15 */ CHAR_SELECT_PROCESS_CSS_CURSOR_BACK_FROM_DONE = 0x15, // B on DONE/random: back into the lineup
    /* 0x16 */ CHAR_SELECT_PROCESS_CSS_RANDOM_FILL = 0x16,         // css_startRandomFillAnim
    /* 0x17 */ CHAR_SELECT_PROCESS_CSS_CURSOR_TO_DONE = 0x17,      // css_setLineupCursorDone
    /* 0x18 */ CHAR_SELECT_PROCESS_CSS_CURSOR_DONE_RANDOM_SWITCH = 0x18, // cursor between DONE (9) and random (10)
    /* 0x19 */ CHAR_SELECT_PROCESS_CSS_CLEAR_ROSTER = 0x19,        // then cssRandomFillRoster
    /* 0x1A */ CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_ENTER = 0x1A,   // R: fielding-position editor
    /* 0x1B */ CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_EXIT = 0x1B,
    /* 0x1C */ CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_PICK = 0x1C,    // A: swap source chosen, or the swap made
    /* 0x1D */ CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_CANCEL = 0x1D,  // B: swap source dropped
    /* 0x1E */ CHAR_SELECT_PROCESS_CPU_DIFFICULTY_OPEN = 0x1E,
    /* 0x1F */ CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CANCEL = 0x1F,
    /* 0x20 */ CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CURSOR_MOVE = 0x20,
    /* 0x21 */ CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CONFIRM = 0x21,
    /* Stadium select */
    /* 0x24 */ CHAR_SELECT_PROCESS_STADIUM_EXIT = 0x24,           // B back to the previous screen
    /* 0x25 */ CHAR_SELECT_PROCESS_STADIUM_CONFIRM = 0x25,        // stadium chosen, on to the game settings
    /* 0x26 */ CHAR_SELECT_PROCESS_STADIUM_RETURN = 0x26,         // back from the game settings
    /* 0x27 */ CHAR_SELECT_PROCESS_STADIUM_ENTER = 0x27,
    /* 0x28 */ CHAR_SELECT_PROCESS_STADIUM_CURSOR_MOVE = 0x28,
    /* 0x31 */ CHAR_SELECT_PROCESS_STADIUM_LEAVE = 0x31,          // game settings confirmed
    /* Team management */
    /* 0x38 */ CHAR_SELECT_PROCESS_TM_LOAD = 0x38,             // initTeamManagementScreen
    /* 0x39 */ CHAR_SELECT_PROCESS_TM_START_RETURN_ENTRY = 0x39, // not in game: teamManagement_startReturnEntry
    /* 0x3A */ CHAR_SELECT_PROCESS_TM_RETURN_TO_CSS = 0x3A,    // B on the confirm row
    /* 0x3B */ CHAR_SELECT_PROCESS_TM_CURSOR_MOVE = 0x3B,      // cursor moved or player picked for a swap
    /* 0x3C */ CHAR_SELECT_PROCESS_TM_CHANGE_ROSTER_VIEW = 0x3C, // L/R
    /* 0x3D */ CHAR_SELECT_PROCESS_TM_CURSOR_ENTER_ROSTER = 0x3D, // off the confirm row into the roster
    /* 0x3E */ CHAR_SELECT_PROCESS_TM_CURSOR_TO_CONFIRM = 0x3E, // cursor onto the confirm row (position 0)
    /* 0x3F */ CHAR_SELECT_PROCESS_TM_1P_TO_CPU_TEAM = 0x3F,   // 1P game: own team confirmed, edit the CPU team
    /* 0x40 */ CHAR_SELECT_PROCESS_TM_1P_TO_OWN_TEAM = 0x40,   // 1P game: B back from the CPU team
    /* 0x41 */ CHAR_SELECT_PROCESS_TM_WAIT_FOR_OTHER_TEAM = 0x41, // 2P game: confirmed first
    /* 0x42 */ CHAR_SELECT_PROCESS_TM_CANCEL_CONFIRM = 0x42,
    /* 0x43 */ CHAR_SELECT_PROCESS_TM_EXIT = 0x43,
    /* 0x44 */ CHAR_SELECT_PROCESS_TM_CANCEL_SWAP = 0x44,
    /* 0x45 */ CHAR_SELECT_PROCESS_TM_SHOW_SCOUT_FLAGS = 0x45, // challenge, 1P: after both entry animations
    /* 0x46 */ CHAR_SELECT_PROCESS_TM_SHOW_SCOUT_FLAG_PANEL = 0x46, // scout flag help closed: record 0x1D2 shows
    /* Main menu (mainMenu_updateButtonScene) */
    /* 0x54 */ CHAR_SELECT_PROCESS_MAIN_MENU_OPEN = 0x54,
    /* 0x55 */ CHAR_SELECT_PROCESS_MAIN_MENU_NO_ANIM = 0x55,   // never sent
    /* 0x56 */ CHAR_SELECT_PROCESS_MAIN_MENU_CURSOR_MOVE = 0x56,
    /* 0x57 */ CHAR_SELECT_PROCESS_MAIN_MENU_IDLE = 0x57,      // the selected button loops
    /* 0x58 */ CHAR_SELECT_PROCESS_MAIN_MENU_CONFIRM = 0x58,
} CHAR_SELECT_PROCESS;

void updateCharacterSelectProcessCode(int port, u8 process);

#endif // !__FRONTEND_PROCESS_CODE_UPDATE_H_
