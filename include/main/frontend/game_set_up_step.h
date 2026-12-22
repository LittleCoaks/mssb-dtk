#ifndef __FRONTEND_GAME_SET_UP_STEP_H_
#define __FRONTEND_GAME_SET_UP_STEP_H_

#include "mssbTypes.h"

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
 * The SET_UP_STEP and CHAR_SELECT_PROCESS enums are in
 * static/UnknownHomes_Static.h. */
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
