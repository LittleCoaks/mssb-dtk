#ifndef __MENUS_RECORDS_RECORDS_SCREEN_H_
#define __MENUS_RECORDS_RECORDS_SCREEN_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"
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
void records_updateGrandPrixWindow(TextScene *scene, TextHandleRec *rec);
void records_updateGrandPrixPoints(TextScene *scene, TextHandleRec *rec);
void records_updateGrandPrixPlace(TextScene *scene, TextHandleRec *rec);
void records_updateGrandPrixMinigameResult(TextScene *scene, TextHandleRec *rec);
void records_updateGrandPrixRowScore(TextScene *scene, TextHandleRec *rec);
void records_updateGrandPrixRow(TextScene *scene, TextHandleRec *rec);
void records_updateGrandPrixPanel(TextScene *scene, TextHandleRec *rec);
void fn_2_60394(TextScene *scene, TextHandleRec *rec);
void records_updateGrandPrixTotalScore(TextScene *scene, TextHandleRec *rec);
void records_updateGrandPrixGrade(TextScene *scene, TextHandleRec *rec);
void fn_2_60968(TextScene *scene, TextHandleRec *rec);
void fn_2_60AF0(TextScene *scene, TextHandleRec *rec);
void records_updateGrandPrixPortrait(TextScene *scene, TextHandleRec *rec);
void records_updateGrandPrixPortraitFrame(TextScene *scene, TextHandleRec *rec);
void fn_2_60F7C(TextScene *scene, TextHandleRec *rec);
void records_updateSuperstarGridUnearnedMark(TextScene *scene, TextHandleRec *rec);
void records_updateSuperstarGridStar(TextScene *scene, TextHandleRec *rec);
void records_updateSuperstarGridPortrait(TextScene *scene, TextHandleRec *rec);
void records_updateSuperstarGridCell(TextScene *scene, TextHandleRec *rec);
void records_updateSuperstarGridPanel(TextScene *scene, TextHandleRec *rec);
void records_updateTrophyNotWon(TextScene *scene, TextHandleRec *rec);
void records_updateTrophyWon(TextScene *scene, TextHandleRec *rec);
void records_updateTrophyLabel(TextScene *scene, TextHandleRec *rec);
void records_updateTrophyPanel(TextScene *scene, TextHandleRec *rec);
void records_updateMinigameLockedNotice(TextScene *scene, TextHandleRec *rec);
void records_updateRankingGrade(TextScene *scene, TextHandleRec *rec);
void records_updateRankingGradeLabel(TextScene *scene, TextHandleRec *rec);
void fn_2_627F4(TextScene *scene, TextHandleRec *rec);
void records_updateRankingHitPower(TextScene *scene, TextHandleRec *rec);
void records_updateRankingScoreDigit(TextScene *scene, TextHandleRec *rec);
void fn_2_63570(TextScene *scene, TextHandleRec *rec);
void fn_2_636A4(TextScene *scene, TextHandleRec *rec);
void records_updateRankingPlace(TextScene *scene, TextHandleRec *rec);
void fn_2_63A64(TextScene *scene, TextHandleRec *rec);
void fn_2_63BEC(TextScene *scene, TextHandleRec *rec);
void fn_2_63DBC(TextScene *scene, TextHandleRec *rec);
void fn_2_63F58(TextScene *scene, TextHandleRec *rec);
void fn_2_64128(TextScene *scene, TextHandleRec *rec);
void records_updateRankingPortrait(TextScene *scene, TextHandleRec *rec);
void records_updateRankingPortraitFrame(TextScene *scene, TextHandleRec *rec);
void fn_2_646FC(TextScene *scene, TextHandleRec *rec);
void records_updateRankingRowPanel(TextScene *scene, TextHandleRec *rec);
void records_updateRankingPanel(TextScene *scene, TextHandleRec *rec);
void records_updateMinigameTab(TextScene *scene, TextHandleRec *rec);
void records_updateMinigameTabPanel(TextScene *scene, TextHandleRec *rec);
void fn_2_65258(TextScene *scene, TextHandleRec *rec);
void records_updateMvpProfileText(TextScene *scene, TextHandleRec *rec);
void records_updateMvpProfilePanel(TextScene *scene, TextHandleRec *rec);
void records_updateMvpGridUnearnedMark(TextScene *scene, TextHandleRec *rec);
void records_updateMvpGridCursor(TextScene *scene, TextHandleRec *rec);
void records_updateMvpGridAward(TextScene *scene, TextHandleRec *rec);
void records_updateMvpGridPortrait(TextScene *scene, TextHandleRec *rec);
void records_updateMvpGridCell(TextScene *scene, TextHandleRec *rec);
void records_updateMvpGridPanel(TextScene *scene, TextHandleRec *rec);
void records_updateMedalGridCursor(TextScene *scene, TextHandleRec *rec);
void records_updateMedalGridUnearnedMark(TextScene *scene, TextHandleRec *rec);
void records_updateMedalGridStar(TextScene *scene, TextHandleRec *rec);
void records_updateMedalGridMedal(TextScene *scene, TextHandleRec *rec);
void records_updateMedalGridPortrait(TextScene *scene, TextHandleRec *rec);
void records_updateMedalGridCell(TextScene *scene, TextHandleRec *rec);
void records_updateMedalGridPanel(TextScene *scene, TextHandleRec *rec);
void records_updatePageSelectOption(TextScene *scene, TextHandleRec *rec);
void records_updatePageSelectPanel(TextScene *scene, TextHandleRec *rec);
void records_updateSinglePageFrame(TextScene *scene, TextHandleRec *rec);
void records_updatePairedPageFrame(TextScene *scene, TextHandleRec *rec);
void records_updatePageTitle(TextScene *scene, TextHandleRec *rec);
void records_updateTitleBar(TextScene *scene, TextHandleRec *rec);
void records_updateMenuOption(TextScene *scene, TextHandleRec *rec);
void records_updateMenuPanel(TextScene *scene, TextHandleRec *rec);
void records_updateStaticRecord(TextScene *scene, TextHandleRec *rec);
void records_hideLayoutRecord(TextScene *scene, TextHandleRec *rec);
void challengeMap_playCaptainStepSound(CssSlot *slot);
void challengeMap_resetSecondActorSlot(void);

#endif // !__MENUS_RECORDS_RECORDS_SCREEN_H_
