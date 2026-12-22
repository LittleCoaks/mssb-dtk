#ifndef __GAME_PRACTICE_BATTING_PRACTICE_H_
#define __GAME_PRACTICE_BATTING_PRACTICE_H_

#include "mssbTypes.h"

void battingPracticeControl(void);
void battingPracticeResetTutorialState(void);
void battingPracticeSetup(void);
void battingPracticeRunFrame(void);
BOOL battingPracticeUpdateCompletion(void);
void battingPracticePrepareNextPlay(void);
void battingPracticeBeginPlay(void);
void battingPracticeAtBat(void);
void battingPracticeLiveBall(void);
void battingPracticeCountSuccess(void);
void battingPracticeCheckPlayEnd(void);
void battingPracticeEndPlay(void);

#endif // !__GAME_PRACTICE_BATTING_PRACTICE_H_
