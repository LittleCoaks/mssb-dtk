#ifndef __GAME_MATCH_SETUP_CHARACTER_CONSTANTS_H_
#define __GAME_MATCH_SETUP_CHARACTER_CONSTANTS_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

// Defined in character_constants.c.
extern BatterReachStruct BatterHitbox[NUM_CHOOSABLE_CHARACTERS];
extern u8 ChargePowerConstants[NUM_CHOOSABLE_CHARACTERS][2]; // charge frames: {fully charged, power starts to drop}

#endif // !__GAME_MATCH_SETUP_CHARACTER_CONSTANTS_H_
