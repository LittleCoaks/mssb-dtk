#ifndef __GAME_MATCH_SETUP_VERSUS_SCREENS_H_
#define __GAME_MATCH_SETUP_VERSUS_SCREENS_H_

#include "mssbTypes.h"

void whiteScreen_fadeOut(void);
void whiteScreen_hold(void);
BOOL chooseVsScreenSituation(void);
BOOL isCaptainFielderAnimFinished(void);
BOOL isActorAnimFinished(int index);
void resetSomethingRelatedToVersus(void);
void fn_3_22944(void);
void resetVsSituations(void);
BOOL vsScreen_isHumanTrailing(void);
int vsScreen_getTyingRunThreat(void);
void versusScreen_seemsToDoNothing(void);
void championshipScreen(void);
void fn_3_230D4(void);
void starChanceVsScreenProcess(void);
void homeRunTrot(void);
void homeRunEnd(void);
void postReplayBatterCelebration(void);
void vsScreen_advanceAndFadeOut(void);
void vsScreen_finish(void);
void cutscene_moveActorsToTargets(void);

#endif // !__GAME_MATCH_SETUP_VERSUS_SCREENS_H_
