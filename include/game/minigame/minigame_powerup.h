#ifndef __GAME_MINIGAME_MINIGAME_POWERUP_H_
#define __GAME_MINIGAME_MINIGAME_POWERUP_H_

// The item record that Star Dash, Chain Chomp Sprint and the pitching machine share.

#include "mssbTypes.h"
#include "game/math/vectors.h"

/* Shared by Star Dash, Chain Chomp Sprint and the pitching machine. */
typedef struct _MinigamePowerupStruct {
    /*0x000*/ VecXYZ pos;
    /*0x00C*/ VecXYZ velocity;
    /*0x018*/ f32 basePathPos; // Chain Chomp Sprint: same units as fractionalBasesRan
    /*0x01C*/ s16 timer;
    /*0x01E*/ E(u8, BOOL) activeInd; // Star Dash stores an SD_POWERUP here
    /*0x01F*/ u8 pad;
} MinigamePowerupStruct; // size: 0x20

#endif // !__GAME_MINIGAME_MINIGAME_POWERUP_H_
