#ifndef __GAME_MATCH_SETUP_MATCH_LOADING_H_
#define __GAME_MATCH_SETUP_MATCH_LOADING_H_

#include "mssbTypes.h"

typedef struct {
    /* 0x0 */ u32 _0;
    /* 0x4 */ u32 _4;
    /* 0x8 */ u32 _8;
    /* 0xC */ u32 _C;
} MatchFileDescriptor; // size: 0x10

extern MatchFileDescriptor sequencedSongsFileDescriptor[];
extern MatchFileDescriptor sequencedSongsPracticeFileDescriptor;
extern MatchFileDescriptor CommonUIFiles_inGame[0x3E];

void QueueTextToDisplay(int arg0);
void initializeSomethingDuringTransition(void);
void toyFieldCharacterFile_onLoaded(int arg0, int arg1, int arg2);
int updateToyFieldCharacterLoad(void);
void loadToyFieldCharacterFiles(void);
int reloadFieldModelsStep(int arg0);
void loadPracticeFiles(void);
void loadMinigameFiles(void);
void loadMatchFiles(void);

#endif // !__GAME_MATCH_SETUP_MATCH_LOADING_H_
