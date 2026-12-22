#ifndef __GAME_STADIUM_STADIUM_SCOREBOARD_DIGITS_H_
#define __GAME_STADIUM_STADIUM_SCOREBOARD_DIGITS_H_

#include "mssbTypes.h"

void scoreboardDigits_drawDigit(int digit, f32 x, f32 y);
void scoreboardDigits_setupGX(void);
void scoreboardDigits_drawNumber(u8 position);
void scoreboardDigits_draw(void);
void scoreboardDigits_updateValues(void);
void scoreboardDigits_update(void);
void scoreboardDigits_setTexture(void* texture, int subTexture);
void scoreboardDigits_stop(void);
void scoreboardDigits_start(void* texture, int subTexture);

#endif // !__GAME_STADIUM_STADIUM_SCOREBOARD_DIGITS_H_
