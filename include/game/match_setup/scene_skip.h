#ifndef __GAME_MATCH_SETUP_SCENE_SKIP_H_
#define __GAME_MATCH_SETUP_SCENE_SKIP_H_

#include "mssbTypes.h"

// player is a team, or a character slot in minigames; a higher strength (0-4) rumbles for longer.
void rumblePlayer(int player, int strength);
BOOL checkForButtonPressToSkip(int inputKind, int mask);
BOOL isSkipButtonPressedForPlayer(int player, int inputKind, int mask);

#endif // !__GAME_MATCH_SETUP_SCENE_SKIP_H_
