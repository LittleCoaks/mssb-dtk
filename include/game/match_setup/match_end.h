#ifndef __GAME_MATCH_SETUP_MATCH_END_H_
#define __GAME_MATCH_SETUP_MATCH_END_H_

#include "mssbTypes.h"

// gameStatusStep values while gameStatus is GAME_STATUS_MVP_END_GAME. matchEndGameScreenFunction runs the
// steps; the stat book scenes (stat_book.c) react to some of them.
typedef enum _MVP_END_GAME_STEP {
    MVP_END_GAME_STEP_INIT = 0,               // resets the screen and awards challenge coins
    MVP_END_GAME_STEP_LOAD_UI = 1,            // loads the end-game UI files
    MVP_END_GAME_STEP_LOAD_MVP_CHARACTER = 2, // loads the MVP character
    MVP_END_GAME_STEP_START = 3,              // fades in and starts the end-game scene (sets the scoreboard inning)
    MVP_END_GAME_STEP_MVP_BANNER = 4,         // shows the MVP banner (frame 1), then waits 180 frames
    MVP_END_GAME_STEP_MESSAGE_BOX = 5,        // "MVP recorded" message box (frame 1)
    MVP_END_GAME_STEP_SAVE_CARD = 6,          // memory card save for the MVP
    MVP_END_GAME_STEP_SCOREBOARD = 7,         // the banner is gone: the scoreboard menu runs (endOfGame_menuControl)
    MVP_END_GAME_STEP_STAT_BOOK_CLOSE = 8,    // the stat book closes, then the menu goes back to the scoreboard side
    MVP_END_GAME_STEP_FADE_OUT = 9,           // the player chose to continue: fade out
    MVP_END_GAME_STEP_DONE = 10,              // stops the music, the scenes remove themselves
    MVP_END_GAME_STEP_EXIT = 11,              // championship game, or exit to the menu
} MVP_END_GAME_STEP;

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
// What exitMenu_main returns once the exit prompt is answered. 0 means still waiting.
typedef enum _EXIT_MENU_RESULT {
    EXIT_MENU_RESULT_WAITING = 0,
    EXIT_MENU_RESULT_QUIT = 1,   // the prompt said yes: pauseMenu_update goes to the quit state
    EXIT_MENU_RESULT_CANCEL = 2, // the prompt said no: pauseMenu_update goes back to the menu
} EXIT_MENU_RESULT;

int exitMenu_main(u16 buttons);
void exitMenu_resetFrame(void);
void awardChallengeCoins(void);
void startChallengeModeMatch(void);
void endOfGame_menuControl(void);
void matchEndGameScreenFunction(void);

#endif // !__GAME_MATCH_SETUP_MATCH_END_H_
