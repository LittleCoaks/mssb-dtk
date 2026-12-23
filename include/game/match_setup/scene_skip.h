#ifndef __GAME_MATCH_SETUP_SCENE_SKIP_H_
#define __GAME_MATCH_SETUP_SCENE_SKIP_H_

#include "mssbTypes.h"

// inputKind for isSkipButtonPressedForPlayer and checkForButtonPressToSkip: which pad field the mask is read from.
typedef enum _SKIP_INPUT_KIND {
    SKIP_INPUT_HELD = 0,    // buttonInput
    SKIP_INPUT_PRESSED = 1, // newButtonInput
    SKIP_INPUT_REPEAT = 2,  // repeatButtonInput, and any other value
} SKIP_INPUT_KIND;

// player is a team, or a character slot in minigames; a higher strength (0-4) rumbles for longer.
void rumblePlayer(int player, int strength);
#if VERSION >= VERSION_JP // in the demos the caller looks up the team's controller port
#define TEAM_RUMBLE_PLAYER(team) (team)
#else
#define TEAM_RUMBLE_PLAYER(team) g_GameLogic.teamPort[team]
#endif
BOOL checkForButtonPressToSkip(int inputKind, int mask);
BOOL isSkipButtonPressedForPlayer(int player, int inputKind, int mask);

#endif // !__GAME_MATCH_SETUP_SCENE_SKIP_H_
