#ifndef __FRONTEND_STAT_RATING_H_
#define __FRONTEND_STAT_RATING_H_

#include "mssbTypes.h"
#include "game/minigame/minigame_framework.h"

u8 getGrandPrixRank(s16 value);
int calcGrandPrixTotal(MiniGrandPrixScoreInput* input);
int sumGrandPrixPoints(s16* parts);
void calcGrandPrixPoints(s16* parts, MiniGrandPrixScoreInput* input);
void initGrandPrixScoreInput(MiniGrandPrixScoreInput* input);

extern s16 minigameScoreCaps[8];

#endif // !__FRONTEND_STAT_RATING_H_
