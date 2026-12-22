#ifndef __GAME_PRACTICE_GUIDED_PRACTICE_H_
#define __GAME_PRACTICE_GUIDED_PRACTICE_H_

#include "mssbTypes.h"

// The part of the save mirror that records which practice levels are done.
typedef struct PracticeProgressView {
    /* 0x0000 */ u8 _00[0xCF4E];
    /* 0xCF4E */ u8 levelCompleted[4][4]; // [selectedPracticeType][practiceLevel]
} PracticeProgressView;
extern PracticeProgressView lbl_80354768;

extern u8 practiceLineupCharIDs[28]; // [0..8] and [18..26] team 1, [9..17] team 0
extern u8 baserunningPractice_activeRunners[16]; // [practiceLevel * 4 + runner]
extern s16 practicePitchDelayFrames[2]; // [0] free practice, [1] batting practice level 4
extern s16 battingPractice_resultDelayFrames[];
extern u8 guidedPracticeThresholds[][4];
extern s16 hitVarsForFieldingPractice[][3];
extern s16 hitVarsForFieldingPractice_level1[][3];
extern s16 hitVarsForFieldingPractice_level2[][3];
extern s16 hitVarsForFieldingPractice_level3[][3];
extern s16 fieldingPractice_frameThresholds[];
extern void* practice_instructions_pitchingPtrs[4];
extern void* practice_instructions_battingPtrs[4];
extern void* practice_instructions_fieldingPtrs[4];
extern void* practice_instructions_baserunningPtrs[4];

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

#endif // !__GAME_PRACTICE_GUIDED_PRACTICE_H_
