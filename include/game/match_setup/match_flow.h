#ifndef __GAME_MATCH_SETUP_MATCH_FLOW_H_
#define __GAME_MATCH_SETUP_MATCH_FLOW_H_

#include "mssbTypes.h"

// g_Stats.replayPending. A replay is asked for at the end of a play (REQUESTED), then queued once the play's
// transition has started (QUEUED). replay_state.c sets PLAYING when the replay starts. Skipping sets SKIP_FADE_OUT,
// and the camera script's CAM_CMD_END sets END_FADE_OUT during a replay. 0xFF is set right before a replay loop
// restarts. It is set to PLAYING soon after, so it has no name here.
typedef enum _REPLAY_PENDING_STATE {
    REPLAY_PENDING_NONE = 0, // no replay is pending
    REPLAY_PENDING_REQUESTED = 1,

    REPLAY_PENDING_QUEUED = 2,
    REPLAY_PENDING_PLAYING = 3,
    REPLAY_PENDING_SKIP_FADE_OUT = 4,
    REPLAY_PENDING_END_FADE_OUT = 5,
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
void resetInningState(void);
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
void resetPlayStateForPitch(void);
void initNewInning(void);
void gameStartMovie_update(void);
void loadGame_update(void);
void initializeGame(void);
void baseballMatchSimulation(void);

#endif // !__GAME_MATCH_SETUP_MATCH_FLOW_H_
