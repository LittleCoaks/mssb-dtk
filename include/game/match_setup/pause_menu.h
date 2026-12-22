#ifndef __GAME_MATCH_SETUP_PAUSE_MENU_H_
#define __GAME_MATCH_SETUP_PAUSE_MENU_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

/* PauseControl.screen. 2-8 belong to the fielding team's menu, 9-15 to the batting team's. */
typedef enum PAUSE_SCREEN {
    PAUSE_SCREEN_OPENING = 0,
    PAUSE_SCREEN_LOADING = 1,
    PAUSE_SCREEN_FIELDING_MENU = 2,
    PAUSE_SCREEN_FIELDING_RESUME = 3,
    PAUSE_SCREEN_FIELDER_SWAP = 4,
    PAUSE_SCREEN_FIELDING_CONTROLS = 5,
    PAUSE_SCREEN_FIELDING_HOW_TO_PLAY = 6,
    PAUSE_SCREEN_FIELDING_SCOUT_FLAGS = 7,
    PAUSE_SCREEN_FIELDING_STAR_MISSIONS = 8,
    PAUSE_SCREEN_BATTING_MENU = 9,
    PAUSE_SCREEN_BATTING_RESUME = 10,
    PAUSE_SCREEN_BATTER_SWAP = 11,
    PAUSE_SCREEN_BATTING_CONTROLS = 12,
    PAUSE_SCREEN_BATTING_HOW_TO_PLAY = 13,
    PAUSE_SCREEN_BATTING_SCOUT_FLAGS = 14,
    PAUSE_SCREEN_BATTING_STAR_MISSIONS = 15
} PAUSE_SCREEN;

/* Option ids in pauseMenuOptions. */
typedef enum PAUSE_OPTION {
    PAUSE_OPTION_RESUME = 0,
    PAUSE_OPTION_SCOUT_FLAGS = 1,
    PAUSE_OPTION_STAR_MISSIONS = 2,
    PAUSE_OPTION_LINEUP = 3,
    PAUSE_OPTION_CONTROLS = 4,
    PAUSE_OPTION_HOW_TO_PLAY = 5,
    PAUSE_OPTION_QUIT = 6
} PAUSE_OPTION;

/* PauseControl.optionListExit: how the drawn list of options should leave the screen. */
typedef enum OPTION_LIST_EXIT {
    OPTION_LIST_EXIT_NONE = 0,
    OPTION_LIST_EXIT_ANIMATE = 1, // fold away
    OPTION_LIST_EXIT_NOW = 2,
    OPTION_LIST_EXIT_DONE = 3 // set by the list once it is gone
} OPTION_LIST_EXIT;

/* Index of PauseControl.input. */
typedef enum PAUSE_INPUT {
    PAUSE_INPUT_HELD = 0,
    PAUSE_INPUT_NEW = 1,
    PAUSE_INPUT_REPEAT = 2
} PAUSE_INPUT;

typedef struct PauseLineupEntry {
    /* 0x0 */ s16 rosterID;
    /* 0x2 */ s16 currentRosterID;
    /* 0x4 */ E(s16, FIELDING_POSITION) position;
    /* 0x6 */ E(s16, FIELDING_POSITION) currentPosition;
} PauseLineupEntry;

// Shared state block of the in-match pause menu.
typedef struct PauseControl {
    /* 0x000 */ s32 port;
    /* 0x004 */ u16 input[3]; // held, newly pressed and auto-repeated buttons (simulated while cpuInControl)
    /* 0x00A */ s16 menuFrames; // minigame and practice menus: frames since the menu opened
    /* 0x00C */ s16 counter;
    /* 0x00E */ s16 _00E;
    /* 0x010 */ s16 _010;
    /* 0x012 */ s16 stateFrames; // frames in the current state
    /* 0x014 */ PauseLineupEntry cpuLineup[2][10]; // per team, [0] = the pitcher; filled by pitcher_stamina.c
    /* 0x0B4 */ u8 _0B4[0x168 - 0xB4];
    /* 0x168 */ s16 battingOrderCopy[2][20];
    /* 0x1B8 */ u8 _1B8[0x1D0 - 0x1B8];
    /* 0x1D0 */ u8 optionSet; // row of pauseOptionSets
    /* 0x1D1 */ E(u8, PAUSE_SCREEN) screen;
    /* 0x1D2 */ u8 state;
    /* 0x1D3 */ u8 practiceHelpState;
    /* 0x1D4 */ u8 minigameHelpState;
    /* 0x1D5 */ u8 isPaused;
    /* 0x1D6 */ u8 _1D6;
    /* 0x1D7 */ u8 _1D7;
    /* 0x1D8 */ u8 side; // who opened the menu: 0 = fielding team, 1 = batting team. On the results screen, the team shown
    /* 0x1D9 */ E(u8, OPTION_LIST_EXIT) optionListExit;
    /* 0x1DA */ s8 cursor;
    /* 0x1DB */ u8 _1DB;
    /* 0x1DC */ u8 _1DC;
    /* 0x1DD */ u8 _1DD[0x201 - 0x1DD];
    /* 0x201 */ E(u8, BOOL) cpuInControl; // the CPU opened the menu to change its pitcher
    /* 0x202 */ E(u8, BOOL) cpuPitcherChangePending[2]; // per team, set by pitcher_stamina.c
    /* 0x204 */ E(u8, BOOL) cpuPitcherChangeDone[2];
    /* 0x206 */ s8 cpuInputDelay; // frames until the next simulated button
    /* 0x207 */ u8 cpuSwapStep;
    /* 0x208 */ u8 cpuSwapStepCount; // buttons sent in this step
    /* 0x209 */ u8 _209;
    /* 0x20A */ u8 lineupCopy[2][9];
    /* 0x21C */ u8 _21C;
    /* 0x21D */ u8 _21D;
    /* 0x21E */ u8 _21E[0x220 - 0x21E];
    /* 0x220 */ u8 helpTopic; // 0 = batting, 1 = fielding, 2 = toy field
    /* 0x221 */ u8 helpPage;
    /* 0x222 */ u8 helpPageCount;
    /* 0x223 */ u8 _223[0x23F - 0x223];
    /* 0x23F */ u8 controlOptionRow[2]; // selected row per team, 0xFF = CPU team
    /* 0x241 */ u8 _241;
    /* 0x242 */ E(s16, FIELDING_POSITION) fieldingPositions[9];
    /* 0x254 */ s16 pendingPitcher;
    /* 0x256 */ s16 pendingCatcher;
    /* 0x258 */ s16 loadingPitcher;
    /* 0x25A */ s16 loadingCatcher;
    /* 0x25C */ s16 loadedPitcher;
    /* 0x25E */ s16 loadedCatcher;
    /* 0x260 */ E(u8, BOOL) lineupChanged;
    /* 0x261 */ u8 _261[0x264 - 0x261];
} PauseControl;

extern PauseControl pauseControl;

void setPausedTo0AndOtherStateVars(void);
void pauseMenu_setScreen(int screen);
BOOL pauseMenu_simulateButton(int button);
void pauseMenu_update(void);
void pauseMenu_loadChangedPitcherAndCatcher(void);
void pauseMenu_initPitcherCatcherSlots(void);
void pauseMenu_resumeMatch(void);
void pauseMenu_applyFieldingPositions(void);
void pauseMenuControl(int side);
void howToPlay_handleInput(void);
void howToPlayScreen(void);
void match_checkForPause(void);
void transitionToPauseScreen(void);

#endif // !__GAME_MATCH_SETUP_PAUSE_MENU_H_
