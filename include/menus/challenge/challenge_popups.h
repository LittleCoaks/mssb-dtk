#ifndef __MENUS_CHALLENGE_CHALLENGE_POPUPS_H_
#define __MENUS_CHALLENGE_CHALLENGE_POPUPS_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"

void coinResult_updateLineLabel(TextScene *scene, MenuEntry *entry);
void coinResult_updateTotalLabel(TextScene *scene, MenuEntry *entry);
void coinResult_updateTitle(TextScene *scene, MenuEntry *entry);
void coinResult_updateCoin(TextScene *scene, MenuEntry *entry);
void coinResult_updateTotalLine(TextScene *scene, MenuEntry *entry);
void coinResult_updateWindow(TextScene *scene, MenuEntry *entry);
void coinResult_updateRoot(TextScene *scene, MenuEntry *entry);
void difficultyUnlockPopup_updateDifficultyIcon(TextScene *scene, MenuEntry *entry);
void difficultyUnlockPopup_updateNewMark(TextScene *scene, MenuEntry *entry);
void difficultyUnlockPopup_updateText(TextScene *scene, MenuEntry *entry);
void difficultyUnlockPopup_updateWindow(TextScene *scene, MenuEntry *entry);
void difficultyUnlockPopup_updateRoot(TextScene *scene, MenuEntry *entry);
void challengeSavePrompt_updateText(TextScene *scene, MenuEntry *entry);
void challengeSavePrompt_updateAnswers(TextScene *scene, MenuEntry *entry);
void challengeSavePrompt_updateWindow(TextScene *scene, MenuEntry *entry);
void challengeSavePrompt_updateRoot(TextScene *scene, MenuEntry *entry);
void challengePauseMenu_updateOption(TextScene *scene, MenuEntry *entry);
void challengePauseMenu_updateWindow(TextScene *scene, MenuEntry *entry);

#endif // !__MENUS_CHALLENGE_CHALLENGE_POPUPS_H_
