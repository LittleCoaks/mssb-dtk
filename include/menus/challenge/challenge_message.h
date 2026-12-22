#ifndef __MENUS_CHALLENGE_CHALLENGE_MESSAGE_H_
#define __MENUS_CHALLENGE_CHALLENGE_MESSAGE_H_

#include "mssbTypes.h"

void fn_2_4D960(void);
void fn_2_4DC24(void);
void challenge_prepareBowserJrMatch(void);
void challenge_prepareCaptainMatch(void);
void startSaveOptionsCardTask(void);
void restoreMenuHeapMarks(void);
void saveMenuHeapMarks(void);
void removeSceneElements(void *node);
void addSceneElements(void *node, const void *descriptors);
void freeMenuFont(void);
void freeChallengeCaptainFiles(void);
void freeChallengeTextures(void);
void freeStadiumPreviews(void);
void freeMenuBars(void);
void freeChallengeMapTextures(void);
BOOL loadMenuFont(void);
BOOL loadChallengeCaptainFiles(void);
BOOL loadChallengeTextures(void);
BOOL loadStadiumPreviews(void);
BOOL loadMenuBars(void);
BOOL loadChallengeMapTextures(void);
s16 menuMessage_step(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_MESSAGE_H_
