#ifndef __FRONTEND_START_GAME_H_
#define __FRONTEND_START_GAME_H_

#include "mssbTypes.h"

/* ---- gameSetupScreenState (0x16 bytes; stadiumSelect clears all of it) ------------- */
typedef struct {
    /* 0x00 */ s16 selected[4];                 // gameSetup_init copies gameSettings.selected here
    /* 0x08 */ u8 _08[0x15 - 0x08];
    /* 0x15 */ E(u8, BOOL) removeRequested;     // the game setup screen removes itself and clears this
} GameSetupScreenState; // size: 0x16

extern GameSetupScreenState gameSetupScreenState;

void exitGameSettings(void);

#endif // !__FRONTEND_START_GAME_H_
