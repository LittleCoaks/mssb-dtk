#ifndef __FRONTEND_GAME_SET_UP_STEP_H_
#define __FRONTEND_GAME_SET_UP_STEP_H_

#include "mssbTypes.h"
#include "main/frontend/process_code_update.h"

/* One per-port step byte of gameSetUpStep's 14 x 6 step table
 * (gameSetUpStep[1 + 6 * row + port]; updateCharacterSelectProcessCode
 * clears every row). Each process starts its animation and locks the
 * cursor (START), waits for it (PLAYING), then unlocks the cursor (DONE).
 * Row 2 (gameSetUpStep[0xD + port]) is the captain-select and
 * character-select action step (css_updateTeamPanels and its handlers), row 9
 * (gameSetUpStep[0x37 + port]) the team-management one (GameSetUpStep,
 * frontend/game_set_up_step.h). */
typedef enum _SET_UP_STEP {
    /* 0 */ SET_UP_STEP_START,
    /* 1 */ SET_UP_STEP_PLAYING, // after makeCursorUnmovable
    /* 2 */ SET_UP_STEP_DONE,    // after makeCursorMovable
} SET_UP_STEP;

/* Values of gameSetUpStep.screen. Set by the captain, character and stadium select screens. */
typedef enum _SET_UP_SCREEN {
    SET_UP_SCREEN_NONE,                 /* 0: no set-up screen is open (the menus left it) */
    SET_UP_SCREEN_CAPTAIN_SELECT,       /* 1 */
    SET_UP_SCREEN_CHARACTER_SELECT,     /* 2 */
    SET_UP_SCREEN_STADIUM_SELECT_BACK,  /* 3: stadium select is leaving for the screen before it */
    SET_UP_SCREEN_STADIUM_SELECT,       /* 4: stadium select is open */
} SET_UP_SCREEN;

/* gameSetUpStep (DOL, 0x64 bytes): per-port state of the set-up screens
 * (captain select, character select, stadium select, team management).
 * The CHAR_SELECT_PROCESS enum is in process_code_update.h. */
typedef struct GameSetUpStep {
    /* 0x00 */ E(u8, SET_UP_SCREEN) screen;
    /* 0x01 */ E(u8, SET_UP_STEP) stepFlags[14][6]; // [row][port]; cleared by updateCharacterSelectProcessCode
    /* 0x55 */ u8 preventCursorMovement[4];          // makeCursorUnmovable / makeCursorMovable
    /* 0x59 */ u8 portCaptainSlot[4];                // team slot this port controls
    /* 0x5D */ E(u8, CHAR_SELECT_PROCESS) currentCharacterSelectProcess[4];
    /* 0x61 */ u8 _61[3];
} GameSetUpStep; // size: 0x64
extern GameSetUpStep gameSetUpStep;

#endif // !__FRONTEND_GAME_SET_UP_STEP_H_
