#ifndef __GAME_PRACTICE_BATTING_FIELDING_PRACTICE_H_
#define __GAME_PRACTICE_BATTING_FIELDING_PRACTICE_H_

#include "mssbTypes.h"

void fieldingPracticeResetTutorialState(void);
void fieldingPracticeControl(void);
void fieldingPracticeSetup(void);
void fieldingPracticeInitialization(void);
BOOL fieldingPracticeUpdateCompletion(void);
void fieldingPracticePrepareNextPlay(void);
void fieldingPracticeBeginPlay(void);
void fieldingPracticeAtBat(void);
void fieldingPracticeLiveBall(void);
void fieldingPracticeCheckPlayEnd(void);
void fieldingPracticeEndPlay(void);
void fieldingPracticeSetPitcherConstants(void);
void fn_3_B0D78(void);
void fieldingPracticeAISwingDecision(void);
int batterAI_buntForPractice(void);
void fieldingPractice_setHitVariables(void);
void battingPracticeControl(void);
void battingPracticeResetTutorialState(void);
void battingPracticeSetup(void);
void battingPracticeRunFrame(void);
BOOL battingPracticeUpdateCompletion(void);
void battingPracticePrepareNextPlay(void);
void battingPracticeBeginPlay(void);
void battingPracticeAtBat(void);
void battingPracticeLiveBall(void);
void battingPracticeCountAttempt(void);
void battingPracticeCheckPlayEnd(void);
void battingPracticeEndPlay(void);

#endif // !__GAME_PRACTICE_BATTING_FIELDING_PRACTICE_H_
