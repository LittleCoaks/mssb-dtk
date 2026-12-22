#ifndef __MENUS_STADIUM_SELECT_STADIUM_SELECT_H_
#define __MENUS_STADIUM_SELECT_STADIUM_SELECT_H_

#include "mssbTypes.h"
#include "main/text/text.h"

// The stadium cursor slots. cursorToStadIDMapping has one entry per slot.
#define STADIUM_SELECT_CURSOR_COUNT 6
// Challenge difficulties, and the cursor moves of one roulette spin.
#define CHALLENGE_DIFFICULTY_COUNT 4
#define STADIUM_ROULETTE_CURSOR_MOVES 6
// gameSetUpStep.stepFlags rows of the stadium screen animations, and of its exit animation.
// game_setup_screen.c (lines 210-573) uses row 8 for its own steps, so this row is shared with it.
#define STADIUM_SELECT_STEP_ROW 7
#define STADIUM_SELECT_LEAVE_STEP_ROW 8

extern u8 cursorToStadIDMapping[STADIUM_SELECT_CURSOR_COUNT];

s32 setElementIndexOnLastFrame(UnkText988Arg* arg0, s32 indexOffset, s32 arg2, u16* arg3, u16 arg4);
void stadiumSelectControls(u8 idx);
void selectStadiumScreen(void);
void copyTeam0RosterToInMemRoster(void);
void stadiumSelect_resetForMainMenu(void);
void stadiumSelect_initCaptainGridCursors(void);

#endif // !__MENUS_STADIUM_SELECT_STADIUM_SELECT_H_
