#ifndef __MENUS_RECORDS_RECORDS_SCREEN_H_
#define __MENUS_RECORDS_RECORDS_SCREEN_H_

#include "mssbTypes.h"
#include "menus/challenge/challenge_window_ui.h"
#include "menus/system/menu_work_buffer.h"
#include "menus/challenge/challenge_map_actors.h"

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
void records_updateGrandPrixRoot(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixPoints(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixPlace(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixMinigameResult(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixRowScore(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixRow(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixContentRoot(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixTotalLabel(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixTotalScore(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixGrade(TextScene *scene, MenuEntry *entry);
void fn_2_60968(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixGradeLabel(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixPortrait(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixPortraitRoot(TextScene *scene, MenuEntry *entry);
void records_updateGrandPrixPanel(TextScene *scene, MenuEntry *entry);
void records_updateSuperstarGridNotSuperstarPlate(TextScene *scene, MenuEntry *entry);
void records_updateSuperstarGridStar(TextScene *scene, MenuEntry *entry);
void records_updateSuperstarGridPortrait(TextScene *scene, MenuEntry *entry);
void records_updateSuperstarGridCell(TextScene *scene, MenuEntry *entry);
void records_updateSuperstarGridRoot(TextScene *scene, MenuEntry *entry);
void records_updateTrophyNotWon(TextScene *scene, MenuEntry *entry);
void records_updateTrophyWon(TextScene *scene, MenuEntry *entry);
void records_updateTrophyLabel(TextScene *scene, MenuEntry *entry);
void records_updateTrophyRoot(TextScene *scene, MenuEntry *entry);
void records_updateMinigameLockedNotice(TextScene *scene, MenuEntry *entry);
void records_updateRankingGrade(TextScene *scene, MenuEntry *entry);
void records_updateRankingGradeRoot(TextScene *scene, MenuEntry *entry);
void records_updateRankingGradeLabel(TextScene *scene, MenuEntry *entry);
void records_updateRankingMaxPoints(TextScene *scene, MenuEntry *entry);
void records_updateRankingScoreDigit(TextScene *scene, MenuEntry *entry);
void records_updateRankingCoin(TextScene *scene, MenuEntry *entry);
void records_updateRankingCoinRoot(TextScene *scene, MenuEntry *entry);
void records_updateRankingPlace(TextScene *scene, MenuEntry *entry);
void records_updateRankingStar(TextScene *scene, MenuEntry *entry);
void records_updateRankingUnit(TextScene *scene, MenuEntry *entry);
void records_updateRankingEmerald(TextScene *scene, MenuEntry *entry);
void records_updateRankingEmeraldRoot(TextScene *scene, MenuEntry *entry);
void records_updateRankingTimesSign(TextScene *scene, MenuEntry *entry);
void records_updateRankingPortrait(TextScene *scene, MenuEntry *entry);
void records_updateRankingPortraitRoot(TextScene *scene, MenuEntry *entry);
void records_updateRankingPortraitPlate(TextScene *scene, MenuEntry *entry);
void records_updateRankingRowRoot(TextScene *scene, MenuEntry *entry);
void records_updateRankingRoot(TextScene *scene, MenuEntry *entry);
void records_updateMinigameTab(TextScene *scene, MenuEntry *entry);
void records_updateMinigameTabRoot(TextScene *scene, MenuEntry *entry);
void records_updateMinigameTabArrows(TextScene *scene, MenuEntry *entry);
void records_updateMvpProfileText(TextScene *scene, MenuEntry *entry);
void records_updateMvpProfilePanel(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridNotMvpPlate(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridCursor(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridAward(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridPortrait(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridCell(TextScene *scene, MenuEntry *entry);
void records_updateMvpGridRoot(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridCursor(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridNotFirstPlate(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridStar(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridMedal(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridPortrait(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridCell(TextScene *scene, MenuEntry *entry);
void records_updateMedalGridRoot(TextScene *scene, MenuEntry *entry);
void records_updatePageSelectOption(TextScene *scene, MenuEntry *entry);
void records_updatePageSelectPanel(TextScene *scene, MenuEntry *entry);
void records_updateSinglePageFrame(TextScene *scene, MenuEntry *entry);
void records_updatePairedPageFrame(TextScene *scene, MenuEntry *entry);
void records_updatePageTitle(TextScene *scene, MenuEntry *entry);
void records_updateTitleRoot(TextScene *scene, MenuEntry *entry);
void records_updateMenuOption(TextScene *scene, MenuEntry *entry);
void records_updateMenuPanel(TextScene *scene, MenuEntry *entry);
void records_updateStaticRecord(TextScene *scene, MenuEntry *entry);
void records_hideLayoutRecord(TextScene *scene, MenuEntry *entry);
void records_debugMenuTask(void);
void records_loadSelectedGrandPrixRecord(void);
void challengeMap_playCaptainStepSound(MapActor *slot);
void challengeMap_resetBowserJr(void);

extern s16 recordsGridToRecordsCharacter[36];
extern s16 growthGridToRecordsCharacter[36];

#endif // !__MENUS_RECORDS_RECORDS_SCREEN_H_
