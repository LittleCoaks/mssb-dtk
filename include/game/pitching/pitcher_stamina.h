#ifndef __GAME_PITCHING_PITCHER_STAMINA_H_
#define __GAME_PITCHING_PITCHER_STAMINA_H_

#include "mssbTypes.h"

BOOL pitcherRelief_pickReliever(void);
void pitcherRelief_updateLineup(void);
void cpuCheckPitcherRelief(void);
void trackLastPitchInfo(void);
void updateHighUrgencySituationTracker(void);

#endif // !__GAME_PITCHING_PITCHER_STAMINA_H_
