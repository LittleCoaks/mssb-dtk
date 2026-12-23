#ifndef __GAME_MATCH_SETUP_MATCH_LOADING_H_
#define __GAME_MATCH_SETUP_MATCH_LOADING_H_

#include "mssbTypes.h"

// Tags of the UI containers a match loads (loadUIContainer). The menus have their own, MENU_UI_TAG_*.
enum {
    MATCH_UI_TAG_TEXT = 2,        // the HUD's text and numbers, and the result graphics
    MATCH_UI_TAG_STAT_BOOK = 0xC, // loaded after the match
    MATCH_UI_TAG_LOGO_TEAM_0 = 0xF,
    MATCH_UI_TAG_LOGO_TEAM_1 = 0x10
};

typedef struct {
    /* 0x0 */ u32 _0;
    /* 0x4 */ u32 flagsAndSize;
    /* 0x8 */ u32 diskLocation;
    /* 0xC */ u32 _C;
} MatchFileDescriptor; // size: 0x10

extern MatchFileDescriptor sequencedSongsFileDescriptor[];
extern MatchFileDescriptor sequencedSongsPracticeFileDescriptor;
extern MatchFileDescriptor CommonUIFiles_inGame[0x3E];

void QueueTextToDisplay(int banner, int unused);
void clearHudPopupQueue(void);
void toyFieldCharacterFile_onLoaded(int file, int dest, int player);
int updateToyFieldCharacterLoad(void);
void loadToyFieldCharacterFiles(void);
int reloadFieldModelsStep(int frame);
void loadPracticeFiles(void);
void loadMinigameFiles(void);
void loadMatchFiles(void);

#endif // !__GAME_MATCH_SETUP_MATCH_LOADING_H_
