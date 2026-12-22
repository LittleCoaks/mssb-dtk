#define TEAM_MANAGEMENT_LOCAL_VIEW
#include "main/team_management/team_management.h"
#include "main/challenge/unlocks.h"
#include "main/team_management/File_0x80047ce0.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "game/UnknownHomes_Game.h"
#include "menus/system/yd_step.h"
#include "main/frontend/mb_subfunc.h"
#include "main/frontend/set_menu_number.h"
#include "main/frontend/process_code_update.h"
#include "main/team_management/File_0x80047fe4.h"

#include "main/team_management/orderchange.h"
#include "main/team_management/roster_copy.h"
#include "Dolphin/pad.h"
#include "Dolphin/stl.h"
#include "musyx/musyx.h"
#include "menus/system/menu_screen.h"
#include "main/mcard/mcard_message_box.h"
#include "main/frontend/menu_header.h"

extern struct {
    /* 0x0000 */ controllerInputStruct playerInputs[4];
    /* 0x0018 */ u8 swapSlots[2][2];
    /* 0x001C */ u8 _001C[0xCF38 - 0x1C];
    /* 0xCF38 */ E(u16, TEAM_MANAGEMENT_PROCESS) teamManagementProcessID;
    /* 0xCF3A */ s8 teamThatPaused;
    /* 0xCF3B */ u8 playerWhoPaused;
    /* 0xCF3C */ u8 charSelectedToBeSwapped[2];
    /* 0xCF3E */ u8 charSelectedToBeSwappedCharID[2];
    /* 0xCF40 */ u8 editingCpuTeam;
    /* 0xCF41 */ u8 unkCF41;
    /* 0xCF42 */ u8 onMainPauseMenu;
    /* 0xCF43 */ u8 onePlayerEditingTeam;
    /* 0xCF44 */ u8 _CF44;
    /* 0xCF45 */ u8 removeSceneRequested;
    /* 0xCF46 */ s8 teamManagement_cursorPos[2];
    /* 0xCF48 */ s8 teamManagement_prevCursorPos[2];
    /* 0xCF4A */ u8 onFieldingAlignmentScreen2[2];
    /* 0xCF4C */ u8 prevOnFieldingAlignmentScreen2[2];
    /* 0xCF4E */ u8 teamConfirmed[2];
    /* 0xCF50 */ u8 waitingForOtherTeam[2];
    /* 0xCF52 */ E(u8, ROSTER_VIEW) rosterView[2];
    /* 0xCF54 */ E(u8, ROSTER_VIEW) prevRosterView[2];
    /* 0xCF56 */ u8 swapCompleted[2];
    /* 0xCF58 */ u8 stanceChangeRequested[2];
    /* 0xCF5A */ u8 _CF5A[0xCF5F - 0xCF5A];
    /* 0xCF5F */ u8 loadMatchRelInd;
    /* 0xCF60 */ u8 _CF60;
    /* 0xCF61 */ u8 zMenuOpen[2];
    /* 0xCF63 */ u8 zMenuPageLoaded[2];
    /* 0xCF65 */ u8 zMenuActive[2];
    /* 0xCF67 */ E(u8, Z_MENU_PAGE) zMenuPage[2];
    /* 0xCF69 */ u8 _CF69[0xCF6B - 0xCF69];
    /* 0xCF6B */ u8 scoutFlagHelpCloseRequested;
    /* 0xCF6C */ u8 _CF6C[0xCF70 - 0xCF6C];
    /* 0xCF70 */ u8 scoutFlagHelpOpen;
    /* 0xCF71 */ u8 starMenuOpen;
    /* 0xCF72 */ u8 starMenuActive;
    /* 0xCF73 */ u8 starMenuStepStarted;
    /* 0xCF74 */ E(u8, STAR_MENU_DRAW_STEP) starMenuDrawStep;
    /* 0xCF75 */ u8 starMenuCursorPos;
    /* 0xCF76 */ u8 starMenuPrevCursorPos;
    /* 0xCF77 */ u8 _CF77;
    /* 0xCF78 */ E(s16, CHAR_ID) starMenuCharID;
    /* 0xCF7A */ u8 _CF7A[0xCF7D - 0xCF7A];
    /* 0xCF7D */ E(u8, SCOUT_FLAG_MENU_STATE) scoutFlagMenuState;
    /* 0xCF7E */ u8 _CF7E[0xCF92 - 0xCF7E];
    /* 0xCF92 */ E(u8, CHECK_STARS_SCENE) challengeCheckStarsMenuSceneLoadingNumber;
    /* 0xCF93 */ u8 _CF93[0xCF9E - 0xCF93];
    /* 0xCF9E */ u8 inProgress_superStarAPlayer[2];
    /* 0xCFA0 */ u8 _CFA0;
    /* 0xCFA1 */ u8 challengeLoadingNormalMatchInd;
    /* 0xCFA2 */ E(u8, TEAM_MENU_TYPE) teamMenuType[4];
} g_TeamManagement;

extern GameSetUpStep gameSetUpStep;

extern u8 menuFxVolumes[0x10];
/* .sbss is laid out in reverse declaration order. The first two are read only
 * by menus.rel; docs/splits.md, "Fifth pass", says why they are here. */
u8 startupCardCheckDone;
u8 lbl_803CBCD8[8];
s8 swapLineupSlot[TEAMS_PER_GAME][4];
u8 swapRosterSlot[4];
u8 startMatchConfirmStep;
u8 lbl_803CBCC8;
/* Commons. Other files own the last three, but mwld counts them in the first
 * one's slot: 0x140 + 0x3C + 0x48 + 0xB40 + 0x5C = 0xD60 (docs/splits.md,
 * "Fifth pass"). */
CharacterStats swapCharacterStats[TEAMS_PER_GAME];
MatchInfo_s g_MatchInfo;
s8 lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM][4];
CharacterStats inMemRoster[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
MessageBoxOwner cardCheck;

// The linker lays out a file's commons in first-use order, and swapCharacterStats
// comes first. This unreferenced leaf uses it before any function uses
// inMemRoster; mwld dead-strips it.
static CharacterStats* teamManagement_firstCommon(void) { return swapCharacterStats; }

extern u8 swapHighChemTeammates[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
extern u8 swapCharIsStarred[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

u8 teamManagement_swapCharacters(u8 charSelected, u8 team);

static inline void teamManagement_setRosterView(u8 team, u8 view) {
    g_TeamManagement.prevRosterView[team] = g_TeamManagement.rosterView[team];
    if (g_d_GameSettings._06 != 2) {
        if (view == ROSTER_VIEW_DEFENSIVE_ALIGNMENT) {
            g_TeamManagement.onFieldingAlignmentScreen2[team]++;
            if ((s8)g_TeamManagement.onFieldingAlignmentScreen2[team] > 1) {
                g_TeamManagement.onFieldingAlignmentScreen2[team] = 1;
            }
        } else {
            g_TeamManagement.onFieldingAlignmentScreen2[team]--;
            if ((s8)g_TeamManagement.onFieldingAlignmentScreen2[team] < 0) {
                g_TeamManagement.onFieldingAlignmentScreen2[team] = 0;
            }
        }
        if (g_TeamManagement.rosterView[team] != view) {
            g_TeamManagement.rosterView[team] = view;
        }
        updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_CHANGE_ROSTER_VIEW);
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
    } else {
        sndFXStartEx(0x1BA, menuFxVolumes[3], 0x3F, 0);
    }
}

void teamManagement_takeInputs(s32 playerIndex) {
    s32 team;
    s32 i;
    s8 slot;
    controllerInputStruct input;

    if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
        return;
    }

    if (g_d_GameSettings._06 != 2) {
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME) {
            if (playerIndex > 1) {
                return;
            }
            team = playerIndex;
        } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
            if (playerIndex != 0) {
                return;
            }
            if (g_TeamManagement.onePlayerEditingTeam == 0) {
                team = 0;
            } else {
                team = 1;
            }
        }
    } else {
        team = playerIndex;
    }

    memset(&input, 0, sizeof(input));
    input.currentHeldInput = g_TeamManagement.teamThatPaused == -1
                                 ? Static_Stats_Tables.controllerInputs[playerIndex].currentHeldInput
                                 : g_TeamManagement.playerInputs[playerIndex].currentHeldInput;
    input.newInput = g_TeamManagement.teamThatPaused == -1 ? Static_Stats_Tables.controllerInputs[playerIndex].newInput
                                                          : g_TeamManagement.playerInputs[playerIndex].newInput;
    input.processedInput = g_TeamManagement.teamThatPaused == -1
                               ? Static_Stats_Tables.controllerInputs[playerIndex].processedInput
                               : g_TeamManagement.playerInputs[playerIndex].processedInput;
    if (g_TeamManagement.teamConfirmed[team] != 0) {
        input.currentHeldInput &= PAD_BUTTON_B;
        input.newInput &= PAD_BUTTON_B;
        input.processedInput &= PAD_BUTTON_B;
    }

    if (input.newInput & PAD_TRIGGER_Z) {
        if (g_TeamManagement.zMenuOpen[team] != 0) {
            g_TeamManagement.zMenuOpen[team] = 0;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            return;
        }
        if (g_TeamManagement.teamManagement_cursorPos[team] != 0) {
            g_TeamManagement.zMenuOpen[team] = 1;
            g_TeamManagement.zMenuActive[team] = 1;
            g_TeamManagement.zMenuPage[team] = Z_MENU_PAGE_MAIN;
            sndFXStartEx(0x1BF, menuFxVolumes[8], 0x3F, 0);
        }
        return;
    }

    if (input.processedInput & PAD_BUTTON_UP) {
        if (g_TeamManagement.zMenuOpen[team] != 0) {
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_TeamManagement.scoutFlagHelpOpen != 0) {
            return;
        }
        if (g_TeamManagement.teamConfirmed[team] != 0) {
            return;
        }
        swapPosMenu_up_downPress(0, team);
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
        return;
    }

    if (input.processedInput & PAD_BUTTON_DOWN) {
        if (g_TeamManagement.zMenuOpen[team] != 0) {
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_TeamManagement.scoutFlagHelpOpen != 0) {
            return;
        }
        if (g_TeamManagement.teamConfirmed[team] != 0) {
            return;
        }
        swapPosMenu_up_downPress(1, team);
        sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
        return;
    }

    if (input.processedInput & PAD_BUTTON_LEFT) {
        if (g_TeamManagement.zMenuOpen[team] != 0) {
            if (g_TeamManagement.zMenuPage[team] != Z_MENU_PAGE_STAR_MOVES) {
                return;
            }
            g_TeamManagement.zMenuPage[team] = Z_MENU_PAGE_MAIN;
            g_TeamManagement.zMenuPageLoaded[team] = 0;
            sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_TeamManagement.scoutFlagHelpOpen != 0) {
            return;
        }
        if (g_TeamManagement.teamConfirmed[team] != 0) {
            return;
        }
        swapPosMenu_left_rightPress(0, team);
        return;
    }

    if (input.processedInput & PAD_BUTTON_RIGHT) {
        if (g_TeamManagement.zMenuOpen[team] != 0) {
            if (g_TeamManagement.zMenuPage[team] != Z_MENU_PAGE_MAIN) {
                return;
            }
            g_TeamManagement.zMenuPage[team] = Z_MENU_PAGE_STAR_MOVES;
            g_TeamManagement.zMenuPageLoaded[team] = 0;
            sndFXStartEx(0x1B7, menuFxVolumes[0], 0x3F, 0);
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_TeamManagement.scoutFlagHelpOpen != 0) {
            return;
        }
        if (g_TeamManagement.teamConfirmed[team] != 0) {
            return;
        }
        swapPosMenu_left_rightPress(1, team);
        return;
    }

    if (input.newInput & PAD_TRIGGER_R) {
        if (g_TeamManagement.zMenuOpen[team] != 0) {
            g_TeamManagement.zMenuOpen[team] = 0;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            return;
        }
        if (g_TeamManagement.teamMenuType[team] == TEAM_MENU_TYPE_BATTER_SWAP) {
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_TeamManagement.scoutFlagHelpOpen != 0) {
            return;
        }
        if (g_d_GameSettings._06 == 2) {
            return;
        }
        if (g_TeamManagement.rosterView[team] == ROSTER_VIEW_DEFENSIVE_ALIGNMENT) {
            return;
        }
        teamManagement_setRosterView(team, ROSTER_VIEW_DEFENSIVE_ALIGNMENT);
        return;
    }

    if (input.newInput & PAD_TRIGGER_L) {
        if (g_TeamManagement.zMenuOpen[team] != 0) {
            g_TeamManagement.zMenuOpen[team] = 0;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            return;
        }
        if (g_TeamManagement.teamMenuType[team] == TEAM_MENU_TYPE_BATTER_SWAP) {
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_TeamManagement.scoutFlagHelpOpen != 0) {
            return;
        }
        if (g_d_GameSettings._06 == 2) {
            return;
        }
        if (g_TeamManagement.rosterView[team] == ROSTER_VIEW_BATTING_ORDER) {
            return;
        }
        teamManagement_setRosterView(team, ROSTER_VIEW_BATTING_ORDER);
        return;
    }

    if (input.newInput & PAD_BUTTON_X) {
        if (g_TeamManagement.zMenuOpen[team] != 0) {
            g_TeamManagement.zMenuOpen[team] = 0;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            return;
        }
        if (g_TeamManagement.teamManagement_cursorPos[team] == 0) {
            return;
        }
        if (g_TeamManagement.teamMenuType[team] == TEAM_MENU_TYPE_BATTER_SWAP) {
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_TeamManagement.scoutFlagHelpOpen != 0) {
            return;
        }
        if (g_d_GameSettings._06 == 2) {
            return;
        }
        if (g_TeamManagement.teamConfirmed[team] != 0) {
            return;
        }
        g_TeamManagement.stanceChangeRequested[team] = 1;
        return;
    }

    if (input.newInput & PAD_BUTTON_Y) {
        if (g_TeamManagement.zMenuOpen[team] != 0) {
            g_TeamManagement.zMenuOpen[team] = 0;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            return;
        }
        slot = g_TeamManagement.teamManagement_cursorPos[team];
        if (slot != 0 && g_d_GameSettings._06 != 2) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                if (g_TeamManagement.starMenuOpen == 0) {
                    g_TeamManagement.starMenuCharID =
                        inMemRoster[0][g_TeamManagement.teamManagement_cursorPos[0] - 1].stats.CharID;
                    g_TeamManagement.starMenuOpen = 1;
                    g_TeamManagement.starMenuActive = 1;
                    g_TeamManagement.starMenuPrevCursorPos = 0;
                    g_TeamManagement.starMenuCursorPos = 0;
                    g_TeamManagement.starMenuDrawStep = STAR_MENU_DRAW_STEP_OPEN;
                    g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_STAR_MENU_UNUSED;
                    sndFXStartEx(0x1BF, menuFxVolumes[8], 0x3F, 0);
                }
            } else if (superstarUnlocked[inMemRoster[team][slot - 1].stats.CharID] != 0 &&
                       g_TeamManagement.inProgress_superStarAPlayer[team] == 0) {
                g_TeamManagement.inProgress_superStarAPlayer[team] = 1;
                sndFXStartEx(0x1BF, menuFxVolumes[8], 0x3F, 0);
            }
        }
        return;
    }

    if (input.newInput & PAD_BUTTON_A) {
        if (g_TeamManagement.zMenuOpen[team] != 0) {
            g_TeamManagement.zMenuOpen[team] = 0;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            return;
        }
        if (g_TeamManagement.teamConfirmed[team] != 0) {
            return;
        }
        if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
            return;
        }
        if (g_d_GameSettings._06 == 2) {
            if (g_TeamManagement.teamManagement_cursorPos[team] != 0 && g_TeamManagement.teamMenuType[team] == TEAM_MENU_TYPE_BATTER_SWAP) {
                sndFXStartEx(0x1BA, menuFxVolumes[3], 0x3F, 0);
                return;
            }
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_TeamManagement.scoutFlagHelpOpen != 0 &&
            superstarUnlocked[0xE4] == 0) {
            g_TeamManagement.scoutFlagHelpOpen = 0;
            g_TeamManagement.scoutFlagHelpCloseRequested = 1;
            updateCharacterSelectProcessCode(0, 0x46);
            sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
            return;
        }

        if (g_TeamManagement.teamManagement_cursorPos[team] == 0) {
            if (g_TeamManagement.teamConfirmed[0] != 0 && g_TeamManagement.teamConfirmed[1] != 0) {
                g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_1;
            }
            if (g_TeamManagement.teamManagement_cursorPos[team] != 0) {
                sndFXStartEx(0x1BA, menuFxVolumes[3], 0x3F, 0);
                return;
            }
            if (g_d_GameSettings._06 == 2) {
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_EXIT);
                g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_1;
            } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_TM_EXIT);
                g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_1;
            } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && g_TeamManagement.teamConfirmed[0] == 0) {
                if (g_d_GameSettings._06 == 2) {
                    g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_2;
                    updateCharacterSelectProcessCode(team, 0x33);
                } else {
                    g_TeamManagement.editingCpuTeam = 1;
                    g_TeamManagement.charSelectedToBeSwapped[team] = 0;
                    g_TeamManagement.onePlayerEditingTeam = 1;
                    g_TeamManagement.teamConfirmed[0] = 1;
                    updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_1P_TO_CPU_TEAM);
                }
                g_TeamManagement.teamConfirmed[0] = 1;
            } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && g_TeamManagement.teamConfirmed[1] == 0) {
                g_TeamManagement.teamConfirmed[1] = 1;
                if (g_TeamManagement.teamConfirmed[0] != 0 && g_TeamManagement.teamConfirmed[1] != 0) {
                    updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_TM_EXIT);
                    updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_TM_EXIT);
                    g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_1;
                }
            } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME) {
                g_TeamManagement.teamConfirmed[team] = 1;
                if (g_TeamManagement.teamConfirmed[0] != 0 && g_TeamManagement.teamConfirmed[1] != 0) {
                    if (g_TeamManagement.waitingForOtherTeam[team ^ 1] != 0) {
                        g_TeamManagement.teamConfirmed[team] = 0;
                        return;
                    }
                    updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_TM_EXIT);
                    updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_TM_EXIT);
                    g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_1;
                } else {
                    g_TeamManagement.waitingForOtherTeam[team] = 1;
                    updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_WAIT_FOR_OTHER_TEAM);
                }
            }
        } else if (g_TeamManagement.charSelectedToBeSwapped[team] == 0) {
            g_TeamManagement.teamManagement_prevCursorPos[team] = g_TeamManagement.teamManagement_cursorPos[team];
            g_TeamManagement.charSelectedToBeSwappedCharID[team] =
                teamManagement_swapCharacters(g_TeamManagement.charSelectedToBeSwapped[team], team);
            g_TeamManagement.charSelectedToBeSwapped[team] = 1;
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_CURSOR_MOVE);
            lbl_803CBCC8 = 1;
        } else {
            g_TeamManagement.teamManagement_prevCursorPos[team] = g_TeamManagement.teamManagement_cursorPos[team];
            g_TeamManagement.charSelectedToBeSwappedCharID[team] =
                teamManagement_swapCharacters(g_TeamManagement.charSelectedToBeSwapped[team], team);
            g_TeamManagement.charSelectedToBeSwapped[team] = 0;
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_CURSOR_MOVE);
            g_TeamManagement.swapCompleted[team] = 1;
        }
        sndFXStartEx(0x1B8, menuFxVolumes[1], 0x3F, 0);
        return;
    }

    if (input.newInput & PAD_BUTTON_B) {
        if (g_TeamManagement.zMenuOpen[team] != 0) {
            g_TeamManagement.zMenuOpen[team] = 0;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_TeamManagement.scoutFlagHelpOpen != 0) {
            g_TeamManagement.scoutFlagHelpOpen = 0;
            g_TeamManagement.scoutFlagHelpCloseRequested = 1;
            updateCharacterSelectProcessCode(0, 0x46);
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
            return;
        }
        if (g_TeamManagement.charSelectedToBeSwapped[team] != 0) {
            g_TeamManagement.teamConfirmed[team] = 0;
            g_TeamManagement.charSelectedToBeSwapped[team] = 0;
            if (g_TeamManagement.teamManagement_cursorPos[team] != g_TeamManagement.teamManagement_prevCursorPos[team]) {
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_CANCEL_SWAP);
            } else {
                g_TeamManagement.charSelectedToBeSwappedCharID[team] = (u8)CHAR_ID_NONE;
            }
        } else if (g_TeamManagement.teamManagement_cursorPos[team] == 0) {
            if (g_TeamManagement.charSelectedToBeSwapped[team] != 0) {
                g_TeamManagement.charSelectedToBeSwapped[team] = 0;
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_CURSOR_MOVE);
            } else if (g_TeamManagement.teamManagement_cursorPos[team] != 0) {
                g_TeamManagement.prevOnFieldingAlignmentScreen2[team] = g_TeamManagement.onFieldingAlignmentScreen2[team];
                g_TeamManagement.teamManagement_cursorPos[team] = 0;
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_CHANGE_ROSTER_VIEW);
            } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && g_TeamManagement.onePlayerEditingTeam != 0) {
                g_TeamManagement.teamConfirmed[0] = 0;
                g_TeamManagement.onFieldingAlignmentScreen2[g_TeamManagement.onePlayerEditingTeam] = 0;
                g_TeamManagement.teamManagement_cursorPos[g_TeamManagement.onePlayerEditingTeam] = 0;
                g_TeamManagement.onePlayerEditingTeam = 0;
                g_TeamManagement.editingCpuTeam = 0;
                g_TeamManagement.onFieldingAlignmentScreen2[g_TeamManagement.onePlayerEditingTeam] = 0;
                g_TeamManagement.teamManagement_cursorPos[g_TeamManagement.onePlayerEditingTeam] = 0;
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_1P_TO_OWN_TEAM);
            } else if (g_TeamManagement.teamConfirmed[team] != 0) {
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_CANCEL_CONFIRM);
                g_TeamManagement.teamConfirmed[team] = 0;
                g_TeamManagement.waitingForOtherTeam[team] = 0;
            } else {
                for (i = 0; i < 2; i++) {
                    g_TeamManagement.onFieldingAlignmentScreen2[i] = 0;
                    g_TeamManagement.teamManagement_cursorPos[i] = 0;
                }
                g_TeamManagement.onePlayerEditingTeam = 0;
                if (g_d_GameSettings._06 != 2) {
                    updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_TM_RETURN_TO_CSS);
                    updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_TM_RETURN_TO_CSS);
                    g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_RETURN_TO_CSS_1;
                } else {
                    updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_EXIT);
                    g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_1;
                }
            }
        } else {
            if (g_TeamManagement.teamManagement_cursorPos[team] != 0) {
                g_TeamManagement.teamManagement_prevCursorPos[team] = g_TeamManagement.teamManagement_cursorPos[team];
                g_TeamManagement.teamManagement_cursorPos[team] = 0;
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_TM_CURSOR_TO_CONFIRM);
            } else if (g_TeamManagement.editingCpuTeam != 0) {
                g_TeamManagement.editingCpuTeam = 0;
                g_TeamManagement.teamManagement_cursorPos[team] = 0;
                g_TeamManagement.teamConfirmed[team] = 0;
            } else if (g_d_GameSettings._06 == 2) {
                g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_2;
                updateCharacterSelectProcessCode(0, 0x33);
            } else {
                g_TeamManagement.teamConfirmed[team] = 0;
                g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_RETURN_TO_CSS_1;
                updateCharacterSelectProcessCode(team, 0x33);
            }
        }
        sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, 0);
        return;
    }
}

extern menuControlStruct* menuControlVariables;

u8 teamManagement_swapCharacters(u8 charSelected, u8 team) {
    s32 i;
    u8 old;

    if (charSelected == 0) {
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (i == g_TeamManagement.teamManagement_cursorPos[team] - 1) {
                swapRosterSlot[team] = i;
                copyCharacterStats(&swapCharacterStats[team], &inMemRoster[team][swapRosterSlot[team]]);
                swapLineupSlot[team][2] = lineUpInfoStruct[team][swapRosterSlot[team]][2];
                memcpy(swapHighChemTeammates[team], Static_Stats_Tables.highChemTeammates[team][swapRosterSlot[team]], 9);
                memcpy(swapCharIsStarred[team], Static_Stats_Tables.charIsStarred[team], 9);
            }
        }
    } else {
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            if (i == g_TeamManagement.teamManagement_cursorPos[team] - 1) {
                if (g_TeamManagement.rosterView[team] == ROSTER_VIEW_BATTING_ORDER) {
                    copyCharacterStats(&inMemRoster[team][swapRosterSlot[team]], &inMemRoster[team][i]);
                    lineUpInfoStruct[team][swapRosterSlot[team]][2] = lineUpInfoStruct[team][i][2];
                    memcpy(Static_Stats_Tables.highChemTeammates[team][swapRosterSlot[team]],
                           Static_Stats_Tables.highChemTeammates[team][i], 9);
                    copyCharacterStats(&inMemRoster[team][i], &swapCharacterStats[team]);
                    lineUpInfoStruct[team][i][2] = swapLineupSlot[team][2];
                    old = swapHighChemTeammates[team][i];
                    swapHighChemTeammates[team][i] = swapHighChemTeammates[team][swapRosterSlot[team]];
                    swapHighChemTeammates[team][swapRosterSlot[team]] = old;
                    memcpy(Static_Stats_Tables.highChemTeammates[team][i], swapHighChemTeammates[team], 9);
                    old = swapCharIsStarred[team][i];
                    swapCharIsStarred[team][i] = swapCharIsStarred[team][swapRosterSlot[team]];
                    swapCharIsStarred[team][swapRosterSlot[team]] = old;
                    memcpy(Static_Stats_Tables.charIsStarred[team], swapCharIsStarred[team], 9);
                    g_TeamManagement.swapSlots[team][0] = swapRosterSlot[team];
                    g_TeamManagement.swapSlots[team][1] = i;
                } else {
                    g_TeamManagement.swapSlots[team][0] = swapRosterSlot[team];
                    lineUpInfoStruct[team][swapRosterSlot[team]][2] = lineUpInfoStruct[team][i][2];
                    g_TeamManagement.swapSlots[team][1] = i;
                    lineUpInfoStruct[team][i][2] = swapLineupSlot[team][2];
                }
            }
        }
    }
    return swapRosterSlot[team];
}


void initTeamManagementScreen(void) {
    s32 i;
    E(u8, TEAM_MENU_TYPE) menuType;

    Static_Stats_Tables.unk4720[0] = 0;
    Static_Stats_Tables.unk4720[1] = 0;
    for (i = 0; i < 2; i++) {
        g_TeamManagement.rosterView[i] =
            g_d_GameSettings._06 == 2 ? ROSTER_VIEW_DEFENSIVE_ALIGNMENT : ROSTER_VIEW_BATTING_ORDER;
    }

    g_TeamManagement.charSelectedToBeSwappedCharID[0] = g_TeamManagement.charSelectedToBeSwappedCharID[1] = (u8)CHAR_ID_NONE;
    g_TeamManagement.charSelectedToBeSwapped[0] = g_TeamManagement.charSelectedToBeSwapped[1] = 0;
    g_TeamManagement.unkCF41 = g_TeamManagement.editingCpuTeam = 0;
    g_TeamManagement.onePlayerEditingTeam = 0;
    g_TeamManagement.teamManagement_cursorPos[0] = g_TeamManagement.teamManagement_cursorPos[1] =
        g_TeamManagement.teamManagement_prevCursorPos[0] = g_TeamManagement.teamManagement_prevCursorPos[1] = 0;
    g_TeamManagement.onFieldingAlignmentScreen2[0] = g_TeamManagement.onFieldingAlignmentScreen2[1] =
        g_TeamManagement.prevOnFieldingAlignmentScreen2[0] = g_TeamManagement.prevOnFieldingAlignmentScreen2[1] = 0;
    g_TeamManagement.rosterView[0] = g_TeamManagement.rosterView[1] =
        g_TeamManagement.prevRosterView[0] = g_TeamManagement.prevRosterView[1] = ROSTER_VIEW_BATTING_ORDER;
    g_TeamManagement.teamConfirmed[0] = g_TeamManagement.teamConfirmed[1] = 0;
    g_TeamManagement.swapCompleted[0] = g_TeamManagement.swapCompleted[1] = 0;
    g_TeamManagement.stanceChangeRequested[0] = g_TeamManagement.stanceChangeRequested[1] = 0;

    Static_Stats_Tables._4705[0] = 1;
    gameSetUpStep.portCaptainSlot[0] = 0;
    gameSetUpStep.portCaptainSlot[1] = 1;

    if (g_d_GameSettings._06 != 2) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE && menuControlVariables->previousScreen == MENU_SCREEN_CHARACTER_SELECT) {
            assignBattingOrder(0);
            assignBattingOrder(1);
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_Challenge.resumeSavedTeams == 0) {
            fillChallengeOpponentRoster();
            assignFieldingPositions(1);
            assignBattingOrder(1);
        }

        g_TeamManagement.teamMenuType[1] = TEAM_MENU_TYPE_FIELDER_SWAP;
        g_TeamManagement.teamMenuType[g_TeamManagement.playerWhoPaused] = TEAM_MENU_TYPE_FIELDER_SWAP;
        g_MatchInfo.menuBackgroundChanged = 1;
        g_MatchInfo.prevMenuBackground = g_MatchInfo.menuBackground;
        g_MatchInfo.menuBackground = 1;
    } else if (g_TeamManagement.teamMenuType[g_TeamManagement.playerWhoPaused] == TEAM_MENU_TYPE_FIELDER_SWAP) {
        g_TeamManagement.rosterView[0] = g_TeamManagement.rosterView[1] = ROSTER_VIEW_DEFENSIVE_ALIGNMENT;
    } else {
        g_TeamManagement.rosterView[0] = g_TeamManagement.rosterView[1] = ROSTER_VIEW_BATTING_ORDER;
    }
    SetMenuNumber();

    if (g_d_GameSettings._06 != 2 && menuControlVariables->previousScreen != MENU_SCREEN_CHARACTER_SELECT &&
        g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        g_TeamManagement.onePlayerEditingTeam = 1;
        g_TeamManagement.teamConfirmed[0] = 1;
        updateCharacterSelectProcessCode(0, 0x39);
        updateCharacterSelectProcessCode(1, 0x39);
        g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_LOAD;
        return;
    }

    menuType = g_TeamManagement.teamMenuType[g_TeamManagement.playerWhoPaused];

    if (menuType != TEAM_MENU_TYPE_SCOUT_FLAGS && menuType != TEAM_MENU_TYPE_STAR_MISSIONS) {
        updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_TM_LOAD);
        if (g_d_GameSettings._06 != 2) {
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_TM_LOAD);
        } else if (g_d_GameSettings._06 == 2) {
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_TM_LOAD);
        }
        g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_LOAD;
    } else if (menuType == TEAM_MENU_TYPE_SCOUT_FLAGS) {
        g_TeamManagement.scoutFlagMenuState = SCOUT_FLAG_MENU_STATE_OPEN;
        g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_SCOUT_FLAGS_MENU;
    } else {
        g_TeamManagement.challengeCheckStarsMenuSceneLoadingNumber = CHECK_STARS_SCENE_LOAD;
        g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_CHALLENGE_STARS_MENU;
    }
}

#include "main/frontend/File_0x8004ca6c.h"
#include "main/frontend/File_0x8004cc18.h"
#include "main/ui/File_0x800204cc.h"
#include "main/sound/File_0x80021410.h"
#include "main/ui/File_0x80035ca4.h"
#include "main/system/scene_task_list.h"
#include "main/sound/File_0x80062a50.h"


/* File_0x80047fe4.c's own view of g_TeamManagement is merged into the
 * declaration at the top of this file. */

extern MenuNumber menuNumber;
extern u8 lbl_803CBD24[8];
extern menuControlStruct *menuControlVariables;
extern void teamManagement_takeInputs(s32 player);
extern void messageBox_init(void);

void updateTeamManagementProcess(void) {
    s32 i;

    switch (g_TeamManagement.teamManagementProcessID) {
    case TEAM_MANAGEMENT_PROCESS_INITIALIZE:
        initTeamManagementScreen();
        break;

    case TEAM_MANAGEMENT_PROCESS_LOAD:
        g_TeamManagement.teamManagement_cursorPos[1] = 0;
        g_TeamManagement.teamManagement_cursorPos[0] = 0;
        g_TeamManagement.onFieldingAlignmentScreen2[1] = 0;
        g_TeamManagement.onFieldingAlignmentScreen2[0] = 0;
        g_TeamManagement.teamManagementProcessID++;
        break;

    case TEAM_MANAGEMENT_PROCESS_ON_SCREEN:
        i = 0;
        do {
            teamManagement_takeInputs(i);
            i++;
        } while (i < 2);
        break;

    case TEAM_MANAGEMENT_PROCESS_STAR_MENU_UNUSED:
        starMenuCursor();
        break;

    case TEAM_MANAGEMENT_PROCESS_SCOUT_FLAGS_MENU: {
        controllerInputStruct input;

        memset(&input, 0, sizeof(input));
        if (gameSetUpStep.currentCharacterSelectProcess[0] != 0) {
            break;
        }
        input.currentHeldInput = g_TeamManagement.playerInputs[Static_Stats_Tables.playerNumberByPort[0]].currentHeldInput;
        input.newInput = g_TeamManagement.playerInputs[Static_Stats_Tables.playerNumberByPort[0]].newInput;
        input.processedInput = g_TeamManagement.playerInputs[Static_Stats_Tables.playerNumberByPort[0]].processedInput;
        if (input.newInput & PAD_BUTTON_B) {
            g_TeamManagement.scoutFlagMenuState = SCOUT_FLAG_MENU_STATE_CLOSE;
            sndFXStartEx(0x1B9, menuFxVolumes[2], 0x3F, SND_STUDIO_DEFAULT);
            g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_2;
        }
        break;
    }

    case TEAM_MANAGEMENT_PROCESS_CHALLENGE_STARS_MENU:
        challengeStarMenu();
        break;

    case 6:
        switch (startMatchConfirmStep) {
        case 0:
            insertSceneTask(messageBox_init, 0x3000);
            startMatchConfirmStep++;
            break;

        case 1:
            switch (messageBox_handleInput(Static_Stats_Tables.controllerInputs[Static_Stats_Tables.playerNumberByPort[lbl_803CBD24[4]]].newInput)) {
            case 0:
                break;

            case 1:
                messageBox_close();
                break;

            case 3:
                assignBattingOrder(0);
                assignBattingOrder(1);
                selectRandomStadium();
                menuNumber.removeNow = 1;
                changeScene(SCENE_TRANSITION_LOADING_OUT, 6);
                lbl_803CBD24[4] = 0;
                startMatchConfirmStep = 0;
                g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_2;
                break;

            case 2:
                messageBox_close();
                break;

            case 4:
                lbl_803CBD24[4] = 0;
                startMatchConfirmStep = 0;
                g_TeamManagement.loadMatchRelInd = 0;
                g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_ON_SCREEN;
                break;
            }
            break;
        }
        break;

    case TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_2: {
        if (g_TeamManagement.loadMatchRelInd != 0) {
            Static_Stats_Tables._48AD = 1;
            gameSetUpStep.screen = 0;
            memset(&gameSetUpStep.stepFlags[0][0], 0, 6);
            g_TeamManagement.waitingForOtherTeam[1] = 0;
            g_TeamManagement.waitingForOtherTeam[0] = 0;
            g_TeamManagement.teamConfirmed[1] = 0;
            g_TeamManagement.teamConfirmed[0] = 0;
            stopMenuMusic();
            maybeLoadsGameSoundFiles();
            unregisterObjectByID(0xF);
            unregisterObjectByID(0x12);
            unregisterObjectByID(0x9);
            unregisterObjectByID(0x6);
            Static_Stats_Tables._48AF[0] = 1;
            Static_Stats_Tables._48AF[2] = 1;
            g_TeamManagement.loadMatchRelInd = 0;
            menuControlVariables->previousScreen = menuControlVariables->currentScreen;
            menuControlVariables->previousState = menuControlVariables->currentState;
            menuControlVariables->currentScreen = MENU_SCREEN_EXIT;
            menuControlVariables->currentState = 0;
        } else {
            if (menuNumber.closing != 0) {
                break;
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                if (g_TeamManagement.teamMenuType[g_TeamManagement.playerWhoPaused] != TEAM_MENU_TYPE_SCOUT_FLAGS &&
                    g_TeamManagement.teamMenuType[g_TeamManagement.playerWhoPaused] != TEAM_MENU_TYPE_STAR_MISSIONS) {
                    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                        g_Challenge.savedLineup[i].charID = inMemRoster[0][i].stats.CharID;
                        g_Challenge.savedLineup[i].battingOrder = lineUpInfoStruct[0][i][1];
                        g_Challenge.savedLineup[i].fieldingPosition = lineUpInfoStruct[0][i][2];
                        g_Challenge.savedLineup[i].handedness =
                            inMemRoster[0][i].stats.BattingStance + (inMemRoster[0][i].stats.FieldingArm << 1);
                    }
                    g_TeamManagement.challengeLoadingNormalMatchInd = 0;
                }
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_d_GameSettings._06 == 2 &&
                g_TeamManagement.teamMenuType[g_TeamManagement.playerWhoPaused] == TEAM_MENU_TYPE_SCOUT_FLAGS &&
                g_TeamManagement.scoutFlagMenuState != 0) {
                break;
            }

            g_TeamManagement.editingCpuTeam = 0;
            g_TeamManagement.charSelectedToBeSwapped[1] = 0;
            g_TeamManagement.charSelectedToBeSwapped[0] = 0;
            g_TeamManagement.waitingForOtherTeam[1] = 0;
            g_TeamManagement.waitingForOtherTeam[0] = 0;
            g_TeamManagement.teamConfirmed[1] = 0;
            g_TeamManagement.teamConfirmed[0] = 0;
            setCaptainLocInRoster();

            if (g_d_GameSettings._06 != 2 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                menuControlVariables->previousScreen = menuControlVariables->currentScreen;
                menuControlVariables->previousState = menuControlVariables->currentState;
                menuControlVariables->currentScreen = MENU_SCREEN_GAME_SETTINGS;
                menuControlVariables->currentState = 0;
            } else if (g_d_GameSettings._06 == 2) {
                if (g_TeamManagement.teamMenuType[g_TeamManagement.playerWhoPaused] != TEAM_MENU_TYPE_SCOUT_FLAGS && g_TeamManagement.teamMenuType[g_TeamManagement.playerWhoPaused] != TEAM_MENU_TYPE_STAR_MISSIONS) {
                    if (gameSetUpStep.preventCursorMovement[0] != 0) {
                        break;
                    }
                    if (gameSetUpStep.preventCursorMovement[1] != 0) {
                        break;
                    }
                }
                g_TeamManagement.onMainPauseMenu = 1;
                g_TeamManagement.editingCpuTeam = 0;
            } else {
                menuControlVariables->previousScreen = menuControlVariables->currentScreen;
                menuControlVariables->previousState = menuControlVariables->currentState;
                menuControlVariables->currentScreen = MENU_SCREEN_STADIUM_SELECT;
                menuControlVariables->currentState = 0;
            }
        }

        if (g_TeamManagement.teamMenuType[g_TeamManagement.playerWhoPaused] != TEAM_MENU_TYPE_SCOUT_FLAGS &&
            g_TeamManagement.teamMenuType[g_TeamManagement.playerWhoPaused] != TEAM_MENU_TYPE_STAR_MISSIONS) {
            g_TeamManagement.removeSceneRequested = 1;
        }
        g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_INITIALIZE;
        removeCurrentDrawingItem();
        break;
    }

    case TEAM_MANAGEMENT_PROCESS_RETURN_TO_CSS_1:
        if (gameSetUpStep.preventCursorMovement[0] != 0) {
            break;
        }
        if (gameSetUpStep.preventCursorMovement[1] != 0) {
            break;
        }
        memset(Static_Stats_Tables.charIsStarred, 0, 0x12);
        g_TeamManagement.teamConfirmed[1] = 0;
        g_TeamManagement.teamConfirmed[0] = 0;
        g_TeamManagement.removeSceneRequested = 1;
        g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_RETURN_TO_CSS_2;
        break;

    case TEAM_MANAGEMENT_PROCESS_RETURN_TO_CSS_2:
        g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_INITIALIZE;
        g_TeamManagement.zMenuOpen[1] = 0;
        g_TeamManagement.zMenuOpen[0] = 0;
        g_TeamManagement.waitingForOtherTeam[1] = 0;
        g_TeamManagement.waitingForOtherTeam[0] = 0;
        g_TeamManagement.teamConfirmed[1] = 0;
        g_TeamManagement.teamConfirmed[0] = 0;
        g_MatchInfo.menuBackgroundChanged = 1;
        g_MatchInfo.prevMenuBackground = g_MatchInfo.menuBackground;
        g_MatchInfo.menuBackground = 0;
        menuControlVariables->previousScreen = menuControlVariables->currentScreen;
        menuControlVariables->previousState = menuControlVariables->currentState;
        menuControlVariables->currentScreen = MENU_SCREEN_CHARACTER_SELECT;
        menuControlVariables->currentState = 0;
        removeCurrentDrawingItem();
        break;

    case TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_1:
        if (gameSetUpStep.preventCursorMovement[0] == 0 && gameSetUpStep.preventCursorMovement[1] == 0) {
            g_TeamManagement.teamManagementProcessID = TEAM_MANAGEMENT_PROCESS_UNLOAD_MENU_2;
        }
        break;

    default:
        break;
    }
}

