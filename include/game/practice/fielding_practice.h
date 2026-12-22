#ifndef __GAME_PRACTICE_FIELDING_PRACTICE_H_
#define __GAME_PRACTICE_FIELDING_PRACTICE_H_

#include "mssbTypes.h"

void fieldingPracticeResetTutorialState(void);
void fieldingPracticeControl(void);
void fieldingPracticeSetup(void);
void fieldingPracticeRunFrame(void);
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

#endif // !__GAME_PRACTICE_FIELDING_PRACTICE_H_
