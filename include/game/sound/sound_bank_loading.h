#ifndef __GAME_SOUND_SOUND_BANK_LOADING_H_
#define __GAME_SOUND_SOUND_BANK_LOADING_H_

#include "mssbTypes.h"
#include "main/system/scene_task_list.h"

void fn_3_90754(u8 *base, u8 a, u8 b);
int soundBank_pushMinigameGroup(void);
int soundBank_pushStadiumGroup(void);
void soundBank_unloadMatchGroups(void);
BOOL soundBank_loadMatchGroupsStep(void);
void soundBank_unloadCharacterSelectGroup(void);
BOOL soundBank_loadCharacterSelectGroupStep(void);
void soundBank_unloadStadium(void);
BOOL soundBank_loadStadiumStep(void);
void soundBank_unloadCharacter(int charID);
BOOL soundBank_loadTwoCharactersStep(int first, int second);
BOOL soundBank_loadCharacterStep(int arg);
void soundBank_unloadMinigamePlayers(void);
BOOL soundBank_loadMinigamePlayersStep(void);
int soundBank_pushCharacterGroup(void);
int soundBank_pushPracticeGroups(void);
int soundBank_pushMatchGroups(void);

#endif // !__GAME_SOUND_SOUND_BANK_LOADING_H_
