#ifndef __GAME_MATCH_SETUP_MATCH_FLOW_H_
#define __GAME_MATCH_SETUP_MATCH_FLOW_H_

#include "mssbTypes.h"

// g_Stats.replayPending. A replay is asked for at the end of a play (REQUESTED), then queued once the play's
// transition has started (QUEUED). camera_script.c sets it to 5, which is not named here.
typedef enum _REPLAY_PENDING_STATE {
    REPLAY_PENDING_REQUESTED = 1,
    REPLAY_PENDING_QUEUED = 2,
} REPLAY_PENDING_STATE;

void demo_checkForExit(void);
int evaluateInningCondition(int inning);
void scoreAllActiveRunners(void);
void transitionToLiveBallWithoutContact(int isSteal);
void processScoreChanges(int ignoreOuts);
void loadRunnersThenStartPlay(void);
void endOfMatch(void);
void challenge_onGameEnd(void);
void endOfGameCheck(int afterRunScored);
void inningImportanceAI(void);
void switchHalfInning(void);
void inningChange(void);
void goToInningTransitionOrEndOfGame(void);
void settingGameStatus(void);
int handleABEndEvent(void);
void handleDeadBall(void);
void endPlayAndPickNextStatus(void);
void checkIfPlayOver(void);
void switchFromAtBatToLiveBall(void);
void simulateLiveBallCore(void);
void endBatterTransition(void);
void atBatScreen(void);
void newPitch(void);
void matchTransitionPrepareNextAB(void);
void practiceNewBatter(void);
void initNewInning(void);
void gameStartMovie_update(void);
void matchStartFadeIn(void);
void initializeGame(void);
void baseballMatchSimulation(void);

#endif // !__GAME_MATCH_SETUP_MATCH_FLOW_H_
