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

#endif // !__GAME_MINIGAME_TOY_FIELD_H_
