#ifndef __MENUS_CHALLENGE_CHALLENGE_WINDOWS_H_
#define __MENUS_CHALLENGE_CHALLENGE_WINDOWS_H_

#include "mssbTypes.h"
#include "main/file/disk_read.h"

// ChallengeTask.arg of menuMessage_hideBubblesTask: which window's bubble it hides.
typedef enum HideBubblesTarget {
    HIDE_BUBBLES_FIRST_WINDOW = 0,
    HIDE_BUBBLES_SECOND_WINDOW = 1,
    HIDE_BUBBLES_BOTH_WINDOWS = 2,
} HideBubblesTarget;

void challenge_endingTextTask(void);
void challenge_useUpShopItemTask(void);
void menuMessage_showPortraitTask(void);
void menuMessage_hidePortraitTask(void);
void menuMessage_hideBubblesTask(void);
void menuMessage_closeWindowsTask(void);
void menuMessage_showBubblesTask(void);
void menuMessage_openWindowsTask(void);
void challenge_shortDelayTask(void);
void challenge_showNewStarsNoticeTask(void);
void challenge_recordDifficultyCleared(void);
void challenge_showDifficultyUnlockedTask(void);
void challenge_textPrompt2Task(void);
void menuMessage_yesNoTask(void);
void challenge_textPromptTask(void);

extern AssetLoadInstructions challengeDialogueTextFileDescriptor;

#endif // !__MENUS_CHALLENGE_CHALLENGE_WINDOWS_H_
