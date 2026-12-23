#ifndef __GAME_PRACTICE_GUIDED_PRACTICE_H_
#define __GAME_PRACTICE_GUIDED_PRACTICE_H_

#include "mssbTypes.h"
#include "main/system/video_rate.h"

// Number of practice types on the type select row (practiceMenu_types). The table has 8 slots, and the first 5 are used.
#define PRACTICE_MENU_TYPE_COUNT 5
// Guided message sets are indexed practice type * 4 + practice level.
#define GUIDED_MESSAGE_SETS_PER_TYPE 4
// Runner slots per baserunning practice level in baserunningPractice_activeRunners.
#define BASERUNNING_PRACTICE_RUNNER_COUNT 4

// The four pitching practice levels, by g_Practice.practiceLevel.
typedef enum _PITCHING_PRACTICE_LEVEL {
    PITCHING_PRACTICE_LEVEL_ANY = 0,
    PITCHING_PRACTICE_LEVEL_CHARGE = 1,
    PITCHING_PRACTICE_LEVEL_CHANGE_UP = 2,
    PITCHING_PRACTICE_LEVEL_STAR = 3,
} PITCHING_PRACTICE_LEVEL;

/* PauseControl.practiceHelpState */
typedef enum _PRACTICE_HELP_STATE {
    PRACTICE_HELP_STATE_OPEN = 0,
    PRACTICE_HELP_STATE_LOAD = 1,
    PRACTICE_HELP_STATE_WAIT_FOR_LIST = 2, // until the options have folded away
    PRACTICE_HELP_STATE_START_APPEAR = 3,
    PRACTICE_HELP_STATE_APPEAR = 4,
    PRACTICE_HELP_STATE_INPUT = 5,
    PRACTICE_HELP_STATE_START_LEAVE = 6,
    PRACTICE_HELP_STATE_LEAVE = 7
} PRACTICE_HELP_STATE;

/* The rows of pauseOptionSets that practice uses. */
typedef enum _PRACTICE_OPTION_SET {
    PRACTICE_OPTION_SET_PAUSE = 4,
    PRACTICE_OPTION_SET_PAUSE_LAST_LEVEL = 5, // without "next level"
    PRACTICE_OPTION_SET_PAUSE_FREEPLAY = 6,
    PRACTICE_OPTION_SET_COMPLETION = 7,
    PRACTICE_OPTION_SET_COMPLETION_LAST_LEVEL = 8
} PRACTICE_OPTION_SET;

// The part of the save mirror that records which practice levels are done.
typedef struct PracticeProgressView {
    /* 0x0000 */ u8 _00[0xCF4E];
    /* 0xCF4E */ u8 levelCompleted[4][4]; // [selectedPracticeType][practiceLevel]
} PracticeProgressView;
// Same address as save.h g_SaveMirror (SaveMirror); this module reads it as PracticeProgressView.
extern PracticeProgressView g_SaveMirror;

typedef struct _PracticeSubMenu {
    /*0x0*/ u8 count;
    /*0x1*/ u8 levels[4]; // practiceLevel of each entry
} PracticeSubMenu; // size: 0x5

extern PracticeSubMenu practice_subMenus[5]; // by practice type
extern u8 practiceLineupCharIDs[28]; // [0..8] and [18..26] team 1, [9..17] team 0
extern u8 practiceMenu_types[8]; // PRACTICE_TYPE of each entry on the type screen. 8 slots, the first PRACTICE_MENU_TYPE_COUNT are used.
extern u8 practiceMenu_baserunningPreviewChars[4];
extern s16 practiceGoalHud_entries[4][4][4][2];
extern s16 practiceGuidedMessage_textIds[16][2][3];
extern u8 PracticeScreenFiles[32];
extern u8 baserunningPractice_activeRunners[4 * BASERUNNING_PRACTICE_RUNNER_COUNT]; // [practiceLevel * BASERUNNING_PRACTICE_RUNNER_COUNT + runner], 4 levels
extern s16 practicePitchDelayFrames[VIDEO_RATES][2]; // [0] free practice, [1] batting practice level 4
extern s16 battingPractice_resultDelayFrames[VIDEO_RATES];
extern u8 guidedPracticeThresholds[][4];
extern s16 hitVarsForFieldingPractice[][3];
extern s16 hitVarsForFieldingPractice_level1[][3];
extern s16 hitVarsForFieldingPractice_level2[][3];
extern s16 hitVarsForFieldingPractice_level3[][3];
/* Indexes into fieldingPractice_frameThresholds. Index 7 is not read anywhere. */
typedef enum _FIELDING_PRACTICE_FRAME_THRESHOLD {
    FIELDING_PRACTICE_THRESHOLD_SET_HIT_VARIABLES = 0, // frames after the play starts before the hit variables are set
    FIELDING_PRACTICE_THRESHOLD_THROW_END = 1,         // THROW level: frames after a throw before the play ends
    FIELDING_PRACTICE_THRESHOLD_GET_OUT_END = 2,       // GET_OUT level: frames before the play ends
    FIELDING_PRACTICE_THRESHOLD_SPRINT_END = 3,        // SPRINT level: frames after a throw before the play ends
    FIELDING_PRACTICE_THRESHOLD_SPRINT_TIMEOUT = 4,    // SPRINT level: frames since the hit before the play times out
    FIELDING_PRACTICE_THRESHOLD_DIVE_END = 5,          // DIVE level: frames after a throw before the play ends
    FIELDING_PRACTICE_THRESHOLD_DIVE_TIMEOUT = 6,      // DIVE level: frames since the ball hit the ground or was caught
} FIELDING_PRACTICE_FRAME_THRESHOLD;
extern s16 fieldingPractice_frameThresholds[VIDEO_RATES][7];
extern void* practice_instructions_pitchingPtrs[4];
extern void* practice_instructions_battingPtrs[4];
extern void* practice_instructions_fieldingPtrs[4];
extern void* practice_instructions_baserunningPtrs[4];
#if VERSION >= VERSION_EU
extern void* practice_instructions_pitchingPtrs_50hz[4];
extern void* practice_instructions_battingPtrs_50hz[4];
extern void* practice_instructions_fieldingPtrs_50hz[4];
extern void* practice_instructions_baserunningPtrs_50hz[4];
#endif

void practice_resetInstructionState(void);
void practiceResetInputs(void);
void practiceResetPauseMenuState(void);
void practice_updateCompletionMenu(void);
void practiceMenuLogic(void);
BOOL practice_checkForPause(void);
void practiceOpenPauseMenu(void);
void practice_updatePauseMenu(void);
void practicePauseMenuControl(void);
void practicePause_updateInfoPages(void);
void practice_giveAndDemonstrateInstructions(void);
int setUpPlayerTryingSkill(void);
void playPracticeCPUInputs(void);
void practiceStartGuidedMessage(int arg0, int arg1);
BOOL practice_updateGuidedMessage(void);
void transitionToPlayerControl(void);

#endif // !__GAME_PRACTICE_GUIDED_PRACTICE_H_
