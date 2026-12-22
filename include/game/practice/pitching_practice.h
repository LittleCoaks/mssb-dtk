#ifndef __GAME_PRACTICE_PITCHING_PRACTICE_H_
#define __GAME_PRACTICE_PITCHING_PRACTICE_H_

#include "mssbTypes.h"

void pitchingPracticeCountAttempt(void);
void pitchingPractice_runFrame(void);
void pitchingPracticeBeginPlay(void);
void pitchingPracticePrepareNextPlay(void);
BOOL pitchingPracticeUpdateCompletion(void);
void pitchingPractice_BaseballControl(void);
void pitchingPracticeSetup(void);
void pitchingPractice_disableBatter(void);
void pitchingPracticeControl(void);
void practice_endPlay(void);
void practiceRunning_checkPlayEnd(void);
void practiceRunning_runFrame(void);
void baserunningPracticeBeginPlay(void);
void baserunningPracticePrepareNextPlay(void);

#endif // !__GAME_PRACTICE_PITCHING_PRACTICE_H_
