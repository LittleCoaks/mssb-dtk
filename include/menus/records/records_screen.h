#ifndef __MENUS_RECORDS_RECORDS_SCREEN_H_
#define __MENUS_RECORDS_RECORDS_SCREEN_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"
#include "menus/system/menu_work_buffer.h"
#include "menus/character_select/character_select_overlay.h"

void records_trophyDebugMenuTask(void);
void records_mvpDebugMenuTask(void);
void records_mvpPageTask(void);
void records_updateUITask(void);
void records_openUI(void);
void records_minigamePageTask(void);
void records_grandPrixMedalPageTask(void);
void records_toyFieldPageTask(void);
void records_superstarPageTask(void);
void records_trophyPageTask(void);
void records_menuTask(void);
void recordsScreen(void);
void records_copyRankings(void);
void records_refreshTrophies(void);
void records_loadTextTask(void);
void records_close(void);
void records_updateGrandPrixWindow(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixPoints(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixPlace(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixMinigameResult(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixRowScore(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixRow(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixPanel(TextScene *scene, MenuEntry *entry);
void fn_2_60394(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixTotalScore(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixGrade(TextScene *scene, MenuEntry *entry);
void fn_2_60968(TextScene *scene, MenuEntry *entry);
void fn_2_60AF0(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixPortrait(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixPortraitFrame(TextScene *scene, MenuEntry *entry);
void fn_2_60F7C(TextScene *scene, MenuEntry *entry);
void records_updateSuperstarGridUnearnedMark(TextScene *scene, MenuEntry *entry);
void records_updateSuperstarGridStar(TextScene *scene, MenuEntry *entry);
void records_updateSuperstarGridPortrait(TextScene *scene, MenuEntry *entry);
void records_updateSuperstarGridCell(TextScene *scene, MenuEntry *entry);
void records_updateSuperstarGridPanel(TextScene *scene, MenuEntry *entry);
void records_updateTrophyNotWon(TextScene *scene, MenuEntry *entry);
void records_updateTrophyWon(TextScene *scene, MenuEntry *entry);
void records_updateTrophyLabel(TextScene *scene, MenuEntry *entry);
void records_updateTrophyPanel(TextScene *scene, MenuEntry *entry);
void records_updateMinigameLockedNotice(TextScene *scene, MenuEntry *entry);
void records_updateRankingGrade(TextScene *scene, MenuEntry *entry);
void records_updateRankingGradeLabel(TextScene *scene, MenuEntry *entry);
void fn_2_627F4(TextScene *scene, MenuEntry *entry);
void records_updateRankingHitPower(TextScene *scene, MenuEntry *entry);
void records_updateRankingScoreDigit(TextScene *scene, MenuEntry *entry);
void fn_2_63570(TextScene *scene, MenuEntry *entry);
void fn_2_636A4(TextScene *scene, MenuEntry *entry);
void records_updateRankingPlace(TextScene *scene, MenuEntry *entry);
void fn_2_63A64(TextScene *scene, MenuEntry *entry);
void fn_2_63BEC(TextScene *scene, MenuEntry *entry);
void fn_2_63DBC(TextScene *scene, MenuEntry *entry);
void fn_2_63F58(TextScene *scene, MenuEntry *entry);
void fn_2_64128(TextScene *scene, MenuEntry *entry);
void records_updateRankingPortrait(TextScene *scene, MenuEntry *entry);
void records_updateRankingPortraitFrame(TextScene *scene, MenuEntry *entry);
void fn_2_646FC(TextScene *scene, MenuEntry *entry);
void records_updateRankingRowPanel(TextScene *scene, MenuEntry *entry);
void records_updateRankingPanel(TextScene *scene, MenuEntry *entry);
void records_updateMinigameTab(TextScene *scene, MenuEntry *entry);
void records_updateMinigameTabPanel(TextScene *scene, MenuEntry *entry);
void fn_2_65258(TextScene *scene, MenuEntry *entry);
void records_updateMvpProfileText(TextScene *scene, MenuEntry *entry);
void records_updateMvpProfilePanel(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridUnearnedMark(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridCursor(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridAward(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridPortrait(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridCell(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridPanel(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridCursor(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridUnearnedMark(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridStar(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridMedal(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridPortrait(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridCell(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridPanel(TextScene *scene, MenuEntry *entry);
void records_updatePageSelectOption(TextScene *scene, MenuEntry *entry);
void records_updatePageSelectPanel(TextScene *scene, MenuEntry *entry);
void records_updateSinglePageFrame(TextScene *scene, MenuEntry *entry);
void records_updatePairedPageFrame(TextScene *scene, MenuEntry *entry);
void records_updatePageTitle(TextScene *scene, MenuEntry *entry);
void records_updateTitleBar(TextScene *scene, MenuEntry *entry);
void records_updateMenuOption(TextScene *scene, MenuEntry *entry);
void records_updateMenuPanel(TextScene *scene, MenuEntry *entry);
void records_updateStaticRecord(TextScene *scene, MenuEntry *entry);
void records_hideLayoutRecord(TextScene *scene, MenuEntry *entry);
void challengeMap_playCaptainStepSound(CssSlot *slot);
void challengeMap_resetSecondActorSlot(void);

#endif // !__MENUS_RECORDS_RECORDS_SCREEN_H_
