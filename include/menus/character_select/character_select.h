#ifndef __MENUS_CHARACTER_SELECT_CHARACTER_SELECT_H_
#define __MENUS_CHARACTER_SELECT_CHARACTER_SELECT_H_

#include "mssbTypes.h"

void css_updateStartMatchConfirm(void);
#if VERSION >= VERSION_JP // not in the demos
s32 css_challengeLineupPositionsValid(void);
#endif
void css_markLockedCharacters(void);
E(u8, BOOL) closeZMenu(u8 port);
void css_updateLineupEditor(u8 team);
void css_removeCharacterAtCursor(u8 team, s32 charID);
void css_randomFillOrClearRoster(u8 port);
void css_startCpuTeamSelect(void);
void css_confirmTeam(u8 port);
s32 fn_2_57E8(s32 unused, s32 value);
void css_moveLineupCursor(u8 port, u16 held, u16 pressed, u16 repeat);
void css_rosterFromLineup(void);
void css_setLineupCursorDone(u8 port);
s32 css_getCaptainID(u8 port);
void css_leaveScreen(void);
void cssChangeScreens(void);
void cssSelectCPUDifficulty(void);
void characterSelectScreenControlable(void);
void css_loadMarioOpponentRoster(void);
void css_loadChallengeSavedLineup(void);
void css_loadChallengeOpponentRoster(void);
void css_loadScreen(void);
void cssResetRosterStruct(void);
void css_hideCaptainModels(void);
void css_initCursorsAndGrid(void);
void css_reload(void);
s32 css_getLastLineupIndex(s32 team);
s32 css_getTeamLineupIndex(s32 team, s32 index);
void css_moveDifficultyCursor(void);
void fn_2_893C(void);
void copyInfoToInMemRoster(void);
void css_updateCaptainFilledRoster(u16 team);
void css_calcDebugRosterColors(void);
void css_fillRosterWithCaptain(u16 team);
s32 css_pickOtherPresetLineup(s8 port);
void css_cycleSlotVariant(s32 row, s32 slot, u8 team, u8 idx);
void css_fillEmptySlotWithMario(u8 arg0, u8 arg1);
void css_checkPresetsAgainstCaptain(void);
s32 css_teamsShareCharacter(void);
s32 css_teamsShareCharacterNotEmpty(void);
void css_checkPresetsAgainstTeams(void);
void cssSortCaptainChemistryOrder(u8 port);
void css_sortBothChemistryOrders(void);
void css_resetLineupOrder(void);
void css_clearCpuRoster(void);
void css_loadCpuPresetRoster(void);
void css_loadPresetRosters(void);
void css_applyChallengeOpponentPreset(void);
s8 css_findVariantGroupOnRoster(s32 id);
void css_releaseCharacter(u8 team, s16 charID);
void css_takeSlotCharacter(u8 idx, u8 port);
void css_fillSlotRandomly(u8 slot, u8 team);
void css_applyRosterSlot(u8 slot, u8 team);
void css_initScreen(void);
void css_moveToNextEmptySlot(u8 port);
void characterSelectBPress(s32 team);
void characterSelectAPress(int port);
void css_moveGridCursorsOffTaken(void);
void css_setLeavingScreen(void);
void css_returnToCaptainSelect(s32 port);
s32 characterSelectABDirectionInputs(u8 team, u16 held, u16 pressed, u16 repeat);
void css_randomFillByClass(u8 port);
void css_randomFillAny(u8 port);
void css_randomFillByChemistry(u8 port);
void cssRandomFillRoster(u8 port);
void characterSelectControls(u16 team);
void teamSelectScreenMain(void);

extern E(s16, CHAR_ID) demoRostersWarioDK[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
extern E(s16, CHAR_ID) demoRostersMarioWario[TEAMS_PER_GAME * PLAYERS_PER_TEAM];

#endif // !__MENUS_CHARACTER_SELECT_CHARACTER_SELECT_H_
