#ifndef __GAME_MATCH_SETUP_MATCH_END_H_
#define __GAME_MATCH_SETUP_MATCH_END_H_

#include "mssbTypes.h"

/* Challenge situations omit the batter nibble used by g_RunningLogic. */
#define CHALLENGE_RUNNER_ON_FIRST  0x001
#define CHALLENGE_RUNNER_ON_SECOND 0x010
#define CHALLENGE_RUNNER_ON_THIRD  0x100

typedef struct {
    s16 score;
    s16 outs;
    s16 runnerFlags;
    s16 currentBatter;
} ChallengeSituation;

extern ChallengeSituation challengeMatchSituations[2][4][2];
extern s16 challengeAIDifficulty[4];

typedef struct {
    u32 _0;
    u32 _4;
    u32 _8;
    u32 _C;
} MatchEndFile;

int endGame_memoryCardSaveStep(int caller);
void endGame_resetSaveStage(void);
int exitMenu_main(u16 buttons);
void exitMenu_resetFrame(void);
void awardChallengeCoins(void);
void startChallengeModeMatch(void);
void endOfGame_menuControl(void);
void matchEndGameScreenFunction(void);

#endif // !__GAME_MATCH_SETUP_MATCH_END_H_
