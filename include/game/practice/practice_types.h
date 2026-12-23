#ifndef __GAME_PRACTICE_PRACTICE_TYPES_H_
#define __GAME_PRACTICE_PRACTICE_TYPES_H_

// Practice state: PracticeStruct (g_Practice) and its enums.

#include "mssbTypes.h"
#include "main/system/input_types.h"

typedef enum _PRACTICE_TYPE {
    PRACTICE_TYPE_PITCHING,
    PRACTICE_TYPE_BATTING,
    PRACTICE_TYPE_FIELDING,
    PRACTICE_TYPE_BASERUNNING,
    PRACTICE_TYPE_FREEPLAY
} PRACTICE_TYPE;

// practiceLevel: 0 to 3 are the guided levels of the selected practice type, and 4 to 7 are the free play modes.
typedef enum _PRACTICE_LEVEL {
    PRACTICE_LEVEL_LAST_GUIDED = 3,
    PRACTICE_LEVEL_FREE_BATTING = 4,
    PRACTICE_LEVEL_FREE_PITCHING = 5,
    PRACTICE_LEVEL_FREE_BAT_AND_RUNNING = 6,
    PRACTICE_LEVEL_FREE_FIELDING = 7
} PRACTICE_LEVEL;

// Guided levels of fielding practice, named by what counts toward the goal.
typedef enum _FIELDING_PRACTICE_LEVEL {
    FIELDING_PRACTICE_LEVEL_THROW,
    FIELDING_PRACTICE_LEVEL_GET_OUT,
    FIELDING_PRACTICE_LEVEL_SPRINT,
    FIELDING_PRACTICE_LEVEL_DIVE
} FIELDING_PRACTICE_LEVEL;

typedef enum _PRACTICE_MENU_SCREEN {
    PRACTICE_MENU_SCREEN_TYPE_SELECT,
    PRACTICE_MENU_SCREEN_PITCHING,
    PRACTICE_MENU_SCREEN_BATTING,
    PRACTICE_MENU_SCREEN_FIELDING,
    PRACTICE_MENU_SCREEN_BASERUNNING,
    PRACTICE_MENU_SCREEN_FREEPLAY,
    PRACTICE_MENU_SCREEN_CHARACTER_SELECT
} PRACTICE_MENU_SCREEN;

typedef enum _PRACTICE_STATE {
    PRACTICE_STATE_0,
    PRACTICE_STATE_1,
    PRACTICE_STATE_2,
    PRACTICE_STATE_3,
    PRACTICE_STATE_4,
    PRACTICE_STATE_5,
    PRACTICE_STATE_6,
    PRACTICE_STATE_7,
    PRACTICE_STATE_8
    /*
        0_switchToTopMenu4/switchToSubMenu+loadfield,goTo1/newAB?=0,
        1_/checkSomething,delay,goTo2=1,
        2_changeScene,goTo3/subMenuControl=2,
        3_delay30Frames,goTo4/switchToField,goTo4=3,
        4_mainMenuControl/loadPracticeOnField=4,
        5_checkSomething,goTo6/returnToTopMenu,goTo6=5,
        6_setPracticeConsts,goTo0/returnToTopMenu2,goTo7=6,
        7_exitToMenuQuestion/returnToTopMenu3,goTo0=7,
        8_exitToMainMenu=8
    */
} PRACTICE_STATE;

typedef enum _TUTORIAL_STATE {
    TUTORIAL_STATE_LOADING,
    TUTORIAL_STATE_DEMONSTRATION,
    TUTORIAL_STATE_HANDING_OVER,
    TUTORIAL_STATE_PLAYER_CONTROL,
} TUTORIAL_STATE;

typedef struct _PracticeStruct {
    /*0x000*/ InputStruct inputs[2];
    /*0x020*/ void* commandList; // s16 script for the current level
    /*0x024*/ int playerPort;
    artificial_padding(0x24, 0x140, int);
    /*0x140*/ u16 totalFrames;
    /*0x142*/ u16 framesInCurrTransitionState;
    /*0x144*/ u16 framesSincePracticeMenuDefaultTransition;
    /*0x146*/ u16 practiceMenu_framesOnCurrMenuScreen;
    /*0x148*/ u16 frames_sinceMovedToFromMenu;
    /*0x14A*/ frame_t _14A;
    /*0x14C*/ frame_t frames_sinceTimeCalled;
    /*0x14E*/ frame_t frames_onPauseScreen;
    /*0x150*/ frame_t frames_onPauseScreen2; // used For Allowing Cursor To Move
    /*0x152*/ frame_t frames_sincePlayStart; // counts to 60 (fieldingPractice_frameThresholds[0]) then the hit variables are set
    /*0x154*/ frame_t _154;
    /*0x156*/ frame_t _156;
    /*0x158*/ frame_t _158;
    /*0x15A*/ frame_t loadedVoiceCharID1;
    /*0x15C*/ frame_t loadedVoiceCharID2;
    /*0x15E*/ frame_t voiceCharIDToLoad1;
    /*0x160*/ frame_t voiceCharIDToLoad2;
    /*0x162*/ frame_t framesOnAllInstructions;
    /*0x164*/ frame_t _164;
    /*0x166*/ frame_t framesOnCurrInstruction;
    /*0x168*/ frame_t laukituTextChannelIndex;
    /*0x16A*/ frame_t lakituTextIndex;
    /*0x16C*/ frame_t lakituTextIndex_stored;
    /*0x16E*/ frame_t diagramTextChannelIndex;
    /*0x170*/ frame_t diagramTitleTextIndex;
    /*0x172*/ frame_t diagramTitleTextIndex_stored;
    /*0x174*/ frame_t cpuCommandDuration;
    /*0x176*/ frame_t scriptPauseFrames; // script opcode 2: frames left with the game frozen
    /*0x178*/ u16 cpu_heldButtons[TEAMS_PER_GAME]; // per team: buttons the script is holding
    /*0x17C*/ frame_t cpu_inputDuration[TEAMS_PER_GAME]; // per team: frames left to hold
    /*0x180*/ frame_t practice_hitHorizontalPower;
    /*0x182*/ frame_t practice_hitVerticalAngle;
    /*0x184*/ frame_t practice_hitHorizontalAngle;
    /*0x186*/ frame_t frames_sincePracticeCompleted; // counts once the goal is reached; the completion menu opens at 150
    /*0x188*/ frame_t frames_onGuidedMessage;
    /*0x18A*/ s16 unused_playCounts[4];
    /*0x192*/ u8 playerPortByte; // byte copy of playerPort (controller port)
    /*0x193*/ E(u8, PRACTICE_TYPE) selectedPracticeType;
    /*0x194*/ u8 practiceLevel; // PRACTICE_LEVEL, or the guided level of selectedPracticeType
    /*0x195*/ E(u8, PRACTICE_STATE) practiceState;
    /*0x196*/ E(u8, TUTORIAL_STATE) tutorialState;
    /*0x197*/ u8 _197;
    /*0x198*/ E(u8, PRACTICE_MENU_SCREEN) practiceMenuScreen;
    /*0x199*/ E(u8, PRACTICE_TYPE) practiceTypeCursor; // highlighted entry on the type-select screen
    /*0x19A*/ u8 subMenuCursor;
    /*0x19B*/ u8 _19B;
    /*0x19C*/ u8 menuGraphicsLoaded; // loadLineupCharacters finished for the current practice menu screen
    /*0x19D*/ u8 subMenuGraphicsLoaded; // second load pass on the sub-menu screens finished
    /*0x19E*/ u8 pauseMenuLoading; // START was pressed; the menu opens after 60 frames
    /*0x19F*/ u8 pauseMenuActive;
    /*0x1A0*/ u8 _1A0;
    /*0x1A1*/ u8 pitcherAIInd;
    /*0x1A2*/ u8 batterAIInd;
    /*0x1A3*/ u8 freePracticeInd_writeOnly;
    /*0x1A4*/ u8 freeFieldingInd_writeOnly;
    /*0x1A5*/ u8 _1A5;
    /*0x1A6*/ u8 _1A6;
    /*0x1A7*/ u8 _1A7;
    /*0x1A8*/ u8 _1A8;
    /*0x1A9*/ u8 _1A9;
    /*0x1AA*/ u8 skipHandoverFadeInd; // give control at once, without the wait and fade
    /*0x1AB*/ u8 baserunningActiveRunners[4]; // g_Runners[0..3] enabled in baserunning practice
    /*0x1AF*/ E(u8, RETURN_TO_MENU_MUSIC_STATE) returnToPracticeMenuState;
    /*0x1B0*/ u8 homeRunWaitSkipped; // A/Start pressed during the home run wait
    /*0x1B1*/ u8 progressNeedsSave; // a level was newly completed; memory card write pending
    /*0x1B2*/ u8 levelCompleted[4][4]; // [selectedPracticeType][practiceLevel]
    /*0x1C2*/ s8 instructionNumber;
    /*0x1C3*/ u8 skipPracticeFrameInd; // the script is paused or waiting for A
    /*0x1C4*/ u8 practice_runner_countInputForMashing;
    /*0x1C5*/ u8 practice_fielding_enableSprinting;
    /*0x1C6*/ E(u8, SCRIPTED_SWING_MODE) scriptedSwingMode; // set by script opcode 0x33: 0 off, 1..3 forced swing variants (batter.c)
    /*0x1C7*/ u8 completionMenuActive;
    /*0x1C8*/ u8 goalReachedInd; // goalProgress reached guidedPracticeThresholds
    /*0x1C9*/ u8 attemptJudgedInd; // this play already counted toward goalProgress
    /*0x1CA*/ u8 goalProgress; // successful attempts
    /*0x1CB*/ u8 fieldingSprintMaxed;
    /*0x1CC*/ u8 currentMessageDoneTyping;
    /*0x1CD*/ u8 commandIndex;
    /*0x1CE*/ u8 allInstructionsComplete;
    /*0x1CF*/ u8 instructionComplete_readyToAdvance;
    /*0x1D0*/ u8 allowPlayToEndIndicator;
    /*0x1D1*/ u8 diagramElement; // script opcode 0x42; index into practiceInstruction_diagramElements
    /*0x1D2*/ u8 diagramPanelShown; // script opcodes 0x48 (hide) / 0x49 (show)
    /*0x1D3*/ u8 diagramFrame; // script opcode 0x43
    /*0x1D4*/ u8 guidedMessageActive;
    /*0x1D5*/ u8 guidedMessageSceneStarted;
    /*0x1D6*/ u8 guidedMessageSet; // practice type * 4 + level
    /*0x1D7*/ u8 guidedMessageVariant; // 0 shown before the attempt, 1 shown on completion
    /*0x1D8*/ u8 guidedMessageIndex;
    /*0x1D9*/ u8 characterLoadStarted;
    /*0x1DA*/ u8 showMenuIntro; // set when the practice menu is entered from a fresh load; plays the intro animation
    /*0x1DB*/ u8 pitchingPracticeBatterEnabled; // gates atBat_batter in pitching practice (never set non-zero)
    artificial_padding(0x1db, 0x1dd, u8);
    /*0x1DD*/ u8 _1DD;
    /*0x1DE*/ u8 _1DE;
    /*0x1DF*/ u8 _1DF;
    /*0x1E0*/ u8 _1E0;
    /*0x1E1*/ u8 hitVariablesSetIndicator;
    /*0x1E2*/ u8 _1E2;
    /*0x1E3*/ u8 aiBuntIndicator;
    /*0x1E4*/ u8 fieldingPlayStatus; // 0 pending, 1 ended, 2 timed out
    /*0x1E5*/ u8 _1E5; // only written, by fn_3_B777C
    /*0x1E6*/ u8 _1E6;
    /*0x1E7*/ u8 _1E7; // 0x1E7-0x1EB: only written, by baserunningPracticeResetTutorialState
    /*0x1E8*/ u8 _1E8;
    /*0x1E9*/ u8 _1E9;
    /*0x1EA*/ u8 _1EA;
    /*0x1EB*/ u8 _1EB;
    /*0x1EC*/ u8 always0_pitcherMayWindUpInd; // while 0 the pitcher never starts his windup in baserunning practice
    /*0x1ED*/ u8 _1ED;
    /*0x1EE*/ u8 baserunningPracticeBuntInd;
    /*0x1EF*/ u8 rosterID;
} PracticeStruct;          // size: 0x1f0

#endif // !__GAME_PRACTICE_PRACTICE_TYPES_H_
