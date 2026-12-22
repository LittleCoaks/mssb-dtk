#ifndef __GAME_PRACTICE_PRACTICE_MENU_H_
#define __GAME_PRACTICE_PRACTICE_MENU_H_

#include "mssbTypes.h"

void practice_finishLoading(void);
void practiceSetupRunnerStatus(void);
void practice_exitToMenu(void);
void setTutorialState(int state);
void updatePracticeTransitionState(int state);
void switchSecondaryGameMode(int mode);
BOOL practice_loadCharacterVoices(void);
void practice_initMenuState(void);
void practice_loadCharacter(int team, int slot, int character, int flags);
void practice_loadCharacterData(void);
void loadPracticeScreen(void);
void practiceSimulation(void);
void practiceMenu_updateCharacterSelect(void);
void practiceMenu_characterSelectStateHandling(void);
void practice_subMenu_handleInput(void);
void practice_subMenu_stateHandling(void);
void practice_mainMenu_handleInput(void);
void practice_mainMenu_stateHandling(void);
void unused_practiceMenu_updateMusic(void);
void practiceMenu_setScreen(int screen);
void practiceMenu(void);

// g_Practice.returnToPracticeMenuState while the menu music comes back after a return to the menu.
typedef enum _RETURN_TO_MENU_MUSIC_STATE {
    RETURN_TO_MENU_MUSIC_STATE_FADE_START = 1, // set the stadium reverb and start the crowd music fade
    RETURN_TO_MENU_MUSIC_STATE_FADING = 2,     // one frame later; the fade is running
    RETURN_TO_MENU_MUSIC_STATE_START_MENU_MUSIC = 3, // the default case: start the menu music and clear the state
} RETURN_TO_MENU_MUSIC_STATE;


#endif
