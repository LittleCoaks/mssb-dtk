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

/* PauseControl.state means something else in every menu, so each has its own list. */

/* The list of options in a match (PAUSE_SCREEN_FIELDING_MENU and PAUSE_SCREEN_BATTING_MENU). */
typedef enum PAUSE_MENU_STATE {
    PAUSE_MENU_STATE_OPEN = 0,
    PAUSE_MENU_STATE_APPEAR = 1,
    PAUSE_MENU_STATE_CHOOSE = 2,
    PAUSE_MENU_STATE_RESUME_FADE = 3,
    PAUSE_MENU_STATE_RESUME = 4,
    PAUSE_MENU_STATE_LEAVE_FOR_SCREEN = 5,
    PAUSE_MENU_STATE_OPEN_SCREEN = 6,
    PAUSE_MENU_STATE_QUIT_PROMPT = 7,
    PAUSE_MENU_STATE_QUIT = 8
} PAUSE_MENU_STATE;

/* The lineup, scout flag and star mission screens. */
typedef enum PAUSE_LINEUP_STATE {
    PAUSE_LINEUP_STATE_OPEN = 0,
    PAUSE_LINEUP_STATE_START_APPEAR = 2,
    PAUSE_LINEUP_STATE_APPEAR = 3,
    PAUSE_LINEUP_STATE_INPUT = 4,
    PAUSE_LINEUP_STATE_START_LEAVE = 5,
    PAUSE_LINEUP_STATE_LEAVE = 6
} PAUSE_LINEUP_STATE;

/* The control options screen. */
typedef enum PAUSE_CONTROLS_STATE {
    PAUSE_CONTROLS_STATE_OPEN = 0,
    PAUSE_CONTROLS_STATE_START_APPEAR = 1,
    PAUSE_CONTROLS_STATE_APPEAR = 2,
    PAUSE_CONTROLS_STATE_INPUT = 3,
    PAUSE_CONTROLS_STATE_START_LEAVE = 4,
    PAUSE_CONTROLS_STATE_LEAVE = 5,
    PAUSE_CONTROLS_STATE_DONE = 6
} PAUSE_CONTROLS_STATE;

/* The how to play screen. */
typedef enum PAUSE_HELP_STATE {
    PAUSE_HELP_STATE_OPEN = 0,
    PAUSE_HELP_STATE_START_APPEAR = 2,
    PAUSE_HELP_STATE_APPEAR = 3,
    PAUSE_HELP_STATE_INPUT = 4,
    PAUSE_HELP_STATE_LEAVE = 5,
    PAUSE_HELP_STATE_DONE = 6
} PAUSE_HELP_STATE;

/* Reloading models after a lineup change (PAUSE_SCREEN_FIELDING_RESUME). */
typedef enum RESUME_LINEUP_STATE {
    RESUME_LINEUP_STATE_APPLY = 0,
    RESUME_LINEUP_STATE_LOAD_FIELDERS = 1,
    RESUME_LINEUP_STATE_LOAD_BATTERY = 2,
    RESUME_LINEUP_STATE_DONE = 3
} RESUME_LINEUP_STATE;

// pauseControl.state in minigamePause and postMinigame
typedef enum _MINIGAME_PAUSE_STATE {
    MINIGAME_PAUSE_STATE_INIT = 0,
    MINIGAME_PAUSE_STATE_OPENING = 1,
    MINIGAME_PAUSE_STATE_OPEN_WAIT = 2,
    MINIGAME_PAUSE_STATE_MENU = 3,
    MINIGAME_PAUSE_STATE_RESUME = 4,
    MINIGAME_PAUSE_STATE_RESUME_WAIT = 5,
    MINIGAME_PAUSE_STATE_EXIT_FADE = 6,
    MINIGAME_PAUSE_STATE_EXIT = 7, // minigame select from the pause menu, any choice from the post-game menu
    MINIGAME_PAUSE_STATE_QUIT_PROMPT = 8,
    MINIGAME_PAUSE_STATE_QUIT = 9,
    MINIGAME_PAUSE_STATE_HELP_BANNER = 10,
    MINIGAME_PAUSE_STATE_HELP_PAGES = 11,
    MINIGAME_PAUSE_STATE_RETRY_FADE = 12,
    MINIGAME_PAUSE_STATE_RETRY = 13
} MINIGAME_PAUSE_STATE;

// pauseControl.state in toyFieldPause and toyFieldPostMenu
typedef enum _TOY_FIELD_PAUSE_STATE {
    TOY_FIELD_PAUSE_STATE_INIT = 0,
    TOY_FIELD_PAUSE_STATE_OPENING = 1,
    TOY_FIELD_PAUSE_STATE_OPEN_WAIT = 2,
    TOY_FIELD_PAUSE_STATE_MENU = 3,
    TOY_FIELD_PAUSE_STATE_RESUME = 4,
    TOY_FIELD_PAUSE_STATE_RESUME_WAIT = 5,
    TOY_FIELD_PAUSE_STATE_POST_FADE = 4, // post-game menu only
    TOY_FIELD_PAUSE_STATE_POST_EXIT = 5, // post-game menu only
    TOY_FIELD_PAUSE_STATE_HOW_TO_PLAY = 6,
    TOY_FIELD_PAUSE_STATE_HOW_TO_PLAY_WAIT = 7,
    TOY_FIELD_PAUSE_STATE_HELP_PAGES = 8,
    TOY_FIELD_PAUSE_STATE_QUIT_PROMPT = 9,
    TOY_FIELD_PAUSE_STATE_QUIT = 10
} TOY_FIELD_PAUSE_STATE;

/* The menu after a minigame (minigame_framework.c). */
typedef enum POST_MINIGAME_STATE {
    POST_MINIGAME_STATE_CHOOSE = 3,
    POST_MINIGAME_STATE_LEAVE_FADE = 6,
    POST_MINIGAME_STATE_LEAVE = 7,
    POST_MINIGAME_STATE_QUIT_PROMPT = 8,
    POST_MINIGAME_STATE_QUIT = 9
} POST_MINIGAME_STATE;

/* The menu after a Toy Field game (toy_field.c). */
typedef enum POST_TOY_FIELD_STATE {
    POST_TOY_FIELD_STATE_CHOOSE = 3,
    POST_TOY_FIELD_STATE_LEAVE_FADE = 4,
    POST_TOY_FIELD_STATE_LEAVE = 5,
    POST_TOY_FIELD_STATE_QUIT_PROMPT = 9,
    POST_TOY_FIELD_STATE_QUIT = 10
} POST_TOY_FIELD_STATE;

/* The pause menu of practice (guided_practice.c). */
typedef enum PRACTICE_PAUSE_STATE {
    PRACTICE_PAUSE_STATE_OPEN = 0,
    PRACTICE_PAUSE_STATE_APPEAR = 1,
    PRACTICE_PAUSE_STATE_CHOOSE = 2,
    PRACTICE_PAUSE_STATE_HELP = 3,
    PRACTICE_PAUSE_STATE_START_RESUME = 4,
    PRACTICE_PAUSE_STATE_RESUME = 5,
    PRACTICE_PAUSE_STATE_PRACTICE_MENU_FADE = 6,
    PRACTICE_PAUSE_STATE_PRACTICE_MENU = 7,
    PRACTICE_PAUSE_STATE_LESSON_MENU_FADE = 8,
    PRACTICE_PAUSE_STATE_LESSON_MENU = 9,
    PRACTICE_PAUSE_STATE_NEXT_LEVEL_FADE = 10,
    PRACTICE_PAUSE_STATE_NEXT_LEVEL = 11,
    PRACTICE_PAUSE_STATE_QUIT_PROMPT = 12,
    PRACTICE_PAUSE_STATE_QUIT = 13
} PRACTICE_PAUSE_STATE;

/* The menu after a practice lesson (guided_practice.c). */
typedef enum PRACTICE_COMPLETION_STATE {
    PRACTICE_COMPLETION_STATE_OPEN = 0,
    PRACTICE_COMPLETION_STATE_APPEAR = 1,
    PRACTICE_COMPLETION_STATE_CHOOSE = 2,
    PRACTICE_COMPLETION_STATE_RETRY_FADE = 4,
    PRACTICE_COMPLETION_STATE_RETRY = 5,
    PRACTICE_COMPLETION_STATE_PRACTICE_MENU_FADE = 6,
    PRACTICE_COMPLETION_STATE_PRACTICE_MENU = 7,
    PRACTICE_COMPLETION_STATE_NEXT_LEVEL_FADE = 10,
    PRACTICE_COMPLETION_STATE_NEXT_LEVEL = 11,
    PRACTICE_COMPLETION_STATE_QUIT_PROMPT = 12,
    PRACTICE_COMPLETION_STATE_QUIT = 13
} PRACTICE_COMPLETION_STATE;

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

/* Sound effects of the match menus (the pause menu and the end-of-game scoreboard), played by sndFXStartEx. */
#define PAUSE_SFX_MOVE 0x1B7    // cursor moves and option toggles, menuFxVolumes[0]
#define PAUSE_SFX_CONFIRM 0x1B8 // selecting an option, menuFxVolumes[1]
#define PAUSE_SFX_BACK 0x1B9    // B, going back, menuFxVolumes[2]

/* PauseControl.optionSet: the row of pauseOptionSets that the match pause menu draws. */
typedef enum PAUSE_OPTION_SET {
    PAUSE_OPTION_SET_EXHIBITION_FIELDING = 0,
    PAUSE_OPTION_SET_EXHIBITION_BATTING = 1,
    PAUSE_OPTION_SET_CHALLENGE_FIELDING = 2,
    PAUSE_OPTION_SET_CHALLENGE_BATTING = 3
} PAUSE_OPTION_SET;

/* PauseControl.controlOptionRow: the row the cursor is on in the controls menu, one per team. */
typedef enum CONTROL_OPTION_ROW {
    CONTROL_OPTION_ROW_NONE = 0,
    CONTROL_OPTION_ROW_EASY_BATTING = 1,
    CONTROL_OPTION_ROW_AUTO_FIELDING = 2,
    CONTROL_OPTION_ROW_AUTO_RUNNING = 3,
    CONTROL_OPTION_ROW_DROP_SPOT = 4,
    CONTROL_OPTION_ROW_CPU_TEAM = 0xFF, // the other team is a CPU, so it has no row
} CONTROL_OPTION_ROW;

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
    /* 0x20A */ u8 lineupCopy[2][PLAYERS_PER_TEAM];
    /* 0x21C */ u8 _21C;
    /* 0x21D */ u8 _21D;
    /* 0x21E */ u8 _21E[0x220 - 0x21E];
    /* 0x220 */ u8 helpTopic; // 0 = batting, 1 = fielding, 2 = toy field
    /* 0x221 */ u8 helpPage;
    /* 0x222 */ u8 helpPageCount;
    /* 0x223 */ u8 _223[0x23F - 0x223];
    /* 0x23F */ E(u8, CONTROL_OPTION_ROW) controlOptionRow[2]; // selected row per team, 0xFF = CPU team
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
