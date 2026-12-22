#ifndef __GAME_MINIGAME_TOY_FIELD_H_
#define __GAME_MINIGAME_TOY_FIELD_H_

#include "mssbTypes.h"

void toyField_updateAllPanelsBonus(void);
void toyField_applySlotEvent(void);
void toyFieldPickEventTargets(void);
void toyField_startSlotMachine(void);
void toyFieldUpdateCoins(void);
void toyFieldSpawnCoins(int count, int type);
void toyField_processBallResult(void);
void toyFieldApplyBallResult(void);
void processToyFieldBallState(void);
void toyFieldPostMenuInput(void);
void toyFieldPostMenu(void);
void toyFieldPauseMenuInput(void);
void toyFieldPause(void);
void toyFieldWaitForPause(void);
void toyFieldCheckForPause(void);
void toyField_endOfGame(void);
void toyFieldInningTransition(void);
void toyFieldFinishTurn(void);
void toyFieldLiveBallOutcome(void);
void toyFieldLiveBall(void);
void toyFieldAtBatOutcome(void);
void toyField_resetPlayStructs(void);
void toyFieldAtBat(void);
void toyFieldAwardPoints(int type);
void minigameCalculateRankings(void);
void toyFieldEndTurn(void);
void toyField_prepareNextPitch(void);
void initializeMinigameData(void);
void toyFieldAssignTurnRoles(void);
void toyFieldTransitionPrepareNextPlay(void);
void toyFieldTransitionToMinigameStart(void);
void toyFieldGameStartMovie(void);
void toyFieldSetupOpponents(void);
void toyFieldApplyGameSettings(void);
void toyFieldWaitForCharacterLoad(void);
void toyFieldInit(void);
void toyfieldSimulation(void);

extern u8 minigamePauseMenuActions[20];
extern u8 postMinigameMenuActions[16];
extern u8 mapping_minigame_Stadium[8];
extern u8 lbl_3_data_18918[8];
extern u8 minigameParticipantCounts[36];
extern u8 minigameChallengeOpponentCounts[8];
extern u8 minigameChallengeOpponentPools[44];
extern u8 minigameChallengeAIStrength[8];
extern s16 toyField_reelSymbols[3][7];
extern s16 toyField_coinLifetimeFrames[4];
extern s16 minigameTuningConstants[10];

#endif // !__GAME_MINIGAME_TOY_FIELD_H_
