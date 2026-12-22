#ifndef __FRONTEND_GAME_SETTINGS_SCREEN_H_
#define __FRONTEND_GAME_SETTINGS_SCREEN_H_

#include "mssbTypes.h"
#include "Dolphin/pad.h"

/* Rows of the game settings page. */
typedef enum _GAME_SETTING {
    GAME_SETTING_START = 0,         // the button that starts the match; it has no value
    GAME_SETTING_BATTING_ORDER = 1, // copied to g_d_GameSettings.home_AwaySetting
    GAME_SETTING_STAR_SKILLS = 2,
    GAME_SETTING_INNINGS = 3,       // innings = value * 2 + 1
    GAME_SETTING_MERCY = 4,         // mercy rule at 10 runs
    GAME_SETTING_COUNT = 5,
} GAME_SETTING;

/* Rows of each player's list on the controls page. */
typedef enum _CONTROL_OPTION {
    CONTROL_OPTION_EASY_BATTING = 0,
    CONTROL_OPTION_AUTO_FIELDING = 1,
    CONTROL_OPTION_AUTO_RUNNING = 2,
    CONTROL_OPTION_DROP_SPOT = 3,
    CONTROL_OPTION_COUNT = 4,
} CONTROL_OPTION;

// The number of values each row cycles through (limit in gameSettingsLeftRightPressed).
#define INNINGS_CHOICES 5 // innings 1, 3, 5, 7 and 9: value * 2 + 1
#define TOGGLE_CHOICES 2  // batting order (home or away), star skills and mercy
// Runs ahead that end the game when mercy is on (inningSetting.runsNeededForMercy).
#define MERCY_RUNS_NEEDED 10

/* GameSettingsScreenState.page */
typedef enum _GAME_SETTINGS_PAGE {
    GAME_SETTINGS_PAGE_SETTINGS = 0,
    GAME_SETTINGS_PAGE_CONTROLS = 1,
} GAME_SETTINGS_PAGE;

/* Process codes of this screen, passed to updateCharacterSelectProcessCode. */
typedef enum _GAME_SETTINGS_PROCESS {
    GAME_SETTINGS_PROCESS_OPEN = 0x29,
    GAME_SETTINGS_PROCESS_EXIT = 0x2A,
    GAME_SETTINGS_PROCESS_TO_CONTROLS = 0x2B,
    GAME_SETTINGS_PROCESS_TO_SETTINGS = 0x2C,
    GAME_SETTINGS_PROCESS_CHANGE = 0x30, // the cursor or a value changed
    GAME_SETTINGS_PROCESS_START_MATCH = 0x31,
} GAME_SETTINGS_PROCESS;

/* GameSettingsScreenState.step: the state machine of updateGameSettingsScreen. */
typedef enum _GAME_SETTINGS_STEP {
    GAME_SETTINGS_STEP_STADIUM_SELECT = 0,   // runs stadiumSelect; the exit and the sky load return here
    GAME_SETTINGS_STEP_WAIT_PROCESS = 1,     // waits for the set-up process of port 0 to finish
    GAME_SETTINGS_STEP_SETTINGS_INPUT = 2,   // reads the settings page (and the controls page's back button)
    GAME_SETTINGS_STEP_CONTROLS_INPUT = 3,   // runs controlOptionsScreen for each port
    GAME_SETTINGS_STEP_LOAD_SKY = 4,         // loads the sky only
    GAME_SETTINGS_STEP_EXIT = 5,             // exitGameSettings
} GAME_SETTINGS_STEP;

/* GameSettingsScreenState.exitStep: exitGameSettings runs from BEGIN; the challenge path starts at APPLY. */
typedef enum _GAME_SETTINGS_EXIT_STEP {
    GAME_SETTINGS_EXIT_BEGIN = 0,
    GAME_SETTINGS_EXIT_APPLY = 1,
} GAME_SETTINGS_EXIT_STEP;

typedef struct GameSettingsScreenState {
    /* 0x00 */ u8 _00[0x2C];
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ u8 _2F;
    /* 0x30 */ E(u16, GAME_SETTINGS_STEP) step;
    /* 0x32 */ u8 unk32;
    /* 0x33 */ u8 _33;
    /* 0x34 */ u8 startMatch;      // leave for the match, not back to the previous screen
    /* 0x35 */ E(u8, GAME_SETTINGS_EXIT_STEP) exitStep;
    /* 0x36 */ E(u8, GAME_SETTINGS_PAGE) page;
    /* 0x37 */ u8 direction[4];    // per port: the last press, 0 left, 1 right
    /* 0x3B */ s8 value[GAME_SETTING_COUNT];
    /* 0x40 */ s8 prevValue[GAME_SETTING_COUNT];
    /* 0x45 */ s8 control[PAD_MAX_CONTROLLERS][CONTROL_OPTION_COUNT];
    /* 0x55 */ s8 prevControl[PAD_MAX_CONTROLLERS][CONTROL_OPTION_COUNT];
    /* 0x65 */ s8 cursor[4];       // per port; the settings page uses [0]
    /* 0x69 */ s8 prevCursor[4];
    /* 0x6D */ u8 _6D[3];
} GameSettingsScreenState; // size 0x70

extern GameSettingsScreenState gameSettings;

void gameSettingsScreen(void);

#endif // !__FRONTEND_GAME_SETTINGS_SCREEN_H_
