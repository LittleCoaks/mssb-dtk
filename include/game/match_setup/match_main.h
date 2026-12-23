#ifndef __GAME_MATCH_SETUP_MATCH_MAIN_H_
#define __GAME_MATCH_SETUP_MATCH_MAIN_H_

#include "mssbTypes.h"
#include "game/camera/cutscene_state.h"

void resetCount(void);
void configureTeamsForGame_Unused(int battingTeamIsHome, int homeTeamInd, int team0, int team1);
void SetGameStatus(int status);
void exitToMenuControl(void);
void initGameState(void);
void simulate1FrameOfTheGame(void);
void initMatchAndStartSimulation(void);
void initMatchSettingsAndStartLoad(void);
void gameSimulationFunction(void);

extern CutsceneState cutsceneStateStorage;

#endif // !__GAME_MATCH_SETUP_MATCH_MAIN_H_
