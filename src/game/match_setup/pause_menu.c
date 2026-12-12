#define TEAM_MANAGEMENT_LOCAL_VIEW
#define SQRT2_LINKAGE static
#include "game/match_setup/pause_menu.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/animation/scene_effects.h"
#include "game/baserunning/runner.h"
#include "game/fielding/fielder.h"
#include "game/match_setup/match_main.h"
#include "game/match_setup/match_end.h"
#include "game/pitching/pitcher.h"
#include "game/character_stats.h"
#include "game/camera/camera.h"
#include "Unknown/File_0x8001c588.h"
#include "Unknown/File_0x800203e0.h"
#include "Unknown/File_0x8004cc18.h"
#include "Unknown/File_0x80035838.h"
#include "game/batting/batter.h"
#include "musyx/musyx.h"
#include "Unknown/File_0x800204cc.h"
#define REP_HEADER_DATA_FN getRepHeaderData_pauseMenu
#include "header_rep_data.h"
#include "HugeAnimStruct.h"

extern struct {
    /* 0x0000 */ controllerInputStruct playerInputs[4];
    /* 0x0018 */ u8 _0018[0xCF42 - 0x18];
    /* 0xCF42 */ u8 onMainPauseMenu;
    /* 0xCF43 */ u8 _CF43[0xCFA2 - 0xCF43];
    /* 0xCFA2 */ E(u8, TEAM_MENU_TYPE) teamMenuType[4];
} g_TeamManagement;

extern u8 animRelated[0x124];
extern u8 highLevelSimulationFlag[4];
extern s8 lineUpInfoStruct[2][9][4];
extern u8 CommonUIFiles_pauseMenu[0x3E0];
extern u8 lbl_800EFBA4[];
extern u8 lbl_3_data_F918[];
extern u8 challengeTransitionPortraitIDs[];
extern u8 lbl_8037169C[];
void fn_3_AE900(void);
void fn_3_ADEDC(void);
void fn_3_5B408(void);
void initFielders(void);
void setPitcherStatsToInMemPitcher(int arg0);
void fn_80035B50(int arg0);
extern CharacterStats inMemRoster[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
extern void QueueTextToDisplay(int code, int arg1);
extern void fn_3_FBD70(void);
extern void fn_3_FBD58(void);

void loadPauseMenu(void);
void fn_3_AE334(void);
void fn_3_ADA3C(void);
void positionSwap(void);
void controlOptionsMenu(void);
void positionSwapScreenInputs(void);
BOOL championshipScreenGraphics(void);
void fn_3_AEC50(void);

// Applies each human team's auto-run and auto-fielding options to the game logic.
static inline void pauseMenu_applyTeamControlOptions(int i) {
    if (g_GameLogic.teamIsCPU[i] == FALSE) {
        if (inningSetting.controlOptions[g_GameLogic.teams[i]].autoRunning != FALSE) {
            g_GameLogic.autoRunningInd[g_GameLogic.homeTeamInd ^ i] = TRUE;
        } else {
            g_GameLogic.autoRunningInd[g_GameLogic.homeTeamInd ^ i] = FALSE;
        }
        if (inningSetting.controlOptions[g_GameLogic.teams[i]].autoFielding != FALSE) {
            g_GameLogic.teamAIInd[g_GameLogic.homeTeamInd ^ i] = TRUE;
            g_GameLogic.autoFielding[g_GameLogic.homeTeamInd ^ i] = TRUE;
        } else {
            g_GameLogic.teamAIInd[g_GameLogic.homeTeamInd ^ i] = FALSE;
            g_GameLogic.autoFielding[g_GameLogic.homeTeamInd ^ i] = FALSE;
        }
    }
}

// Plays the pause menu's sound effect `sfx` with the table's per-entry volume byte.
static inline void pauseMenu_playSound(int sfx, int tableIndex) {
    sndFXStartEx(sfx, lbl_800EFBA4[tableIndex], 0x3F, 0);
}

// Injects `value` as the pause menu's simulated button input and restarts the input delay.
static inline void pauseMenu_setStickMode(int value) {
    pauseControl._004[0] = value;
    pauseControl._004[1] = value;
    pauseControl._004[2] = value;
    pauseControl._206 = 0xD;
}

void setPausedTo0AndOtherStateVars(void) {
    pauseControl.isPaused = 0;
    pauseControl._1D6 = 0;
    pauseControl._1D7 = 0;
}

void fn_3_AFD80(int arg0) {
    pauseControl._1D1 = arg0;
    pauseControl.state = 0;
    pauseControl.counter = 0;
    pauseControl._00E = 0;
    pauseControl._010 = 0;
}

BOOL fn_3_AFD48(int arg0) {
    if (pauseControl._206 <= 0) {
        pauseControl._004[0] = arg0;
        pauseControl._004[1] = arg0;
        pauseControl._004[2] = arg0;
        pauseControl._206 = 0xD;
        return TRUE;
    }
    return FALSE;
}

void match_checkForPause(void) {
    if (hugeAnimStruct.loadSlots[0].state != FALSE) {
        return;
    }
    if (hugeAnimStruct.loadSlots[1].state != FALSE) {
        return;
    }
    if (hugeAnimStruct.loadSlots[2].state != FALSE) {
        return;
    }
    if (g_d_GameSettings.exhibitionMatchInd == FALSE && animRelated[0xB3] != FALSE) {
        return;
    }
    if (g_Pitcher.pitchTotalTimeCounter > 0) {
        return;
    }
    if (pauseControl.isPaused != FALSE) {
        return;
    }
    if (g_Pitcher.pitcherActionState == PITCHER_ACTION_STATE_WINDUP) {
        return;
    }

    pauseControl._201 = 0;
    if (pauseControl._202[g_GameLogic.teamFielding] != 0) {
        pauseControl._1D8 = 0;
        pauseControl._202[g_GameLogic.teamFielding] = 0;
        pauseControl._204[g_GameLogic.teamFielding] = 0;
    } else if (pauseControl._202[g_GameLogic.teamBatting] != 0) {
        pauseControl._1D8 = 1;
        pauseControl._202[g_GameLogic.teamBatting] = 0;
        pauseControl._204[g_GameLogic.teamBatting] = 0;
    } else if (g_GameLogic.teamIsCPU[g_GameLogic.teamFielding] == 0 &&
               (g_Controls[g_GameLogic.teams[g_GameLogic.teamFielding]].newButtonInput & INPUT_BUTTON_START))
    {
        pauseControl._1D8 = 0;
    } else if (g_GameLogic.teamIsCPU[g_GameLogic.teamBatting] == 0 &&
               (g_Controls[g_GameLogic.teams[g_GameLogic.teamBatting]].newButtonInput & INPUT_BUTTON_START))
    {
        pauseControl._1D8 = 1;
    } else {
        return;
    }
    pauseControl.isPaused = TRUE;
    fn_3_AFD80(0);
    QueueTextToDisplay(0xE, 0);
    sound_crowd_EffectsStruct._2A = TRUE;
    sound_crowd_EffectsStruct._24 = 0x3B;
}

void transitionToPauseScreen(void) {
    if (pauseControl.counter < 0x7FFE) {
        pauseControl.counter = pauseControl.counter + 1;
    } else {
        pauseControl.counter = 0x7FFF;
    }

    highLevelSimulationFlag[0] = TRUE;
    if (pauseControl.counter > 0x3C) {
        if (pauseControl._1D8 == FALSE) {
            if (g_d_GameSettings.exhibitionMatchInd == FALSE) {
                pauseControl._1D0 = 2;
            } else {
                pauseControl._1D0 = 0;
            }
        } else {
            if (g_d_GameSettings.exhibitionMatchInd == FALSE) {
                pauseControl._1D0 = 3;
            } else {
                pauseControl._1D0 = 1;
            }
        }
        pauseControl._1D1 = 1;
        pauseControl.state = 0;
        pauseControl.counter = 0;
        pauseControl._00E = 0;
        pauseControl._010 = 0;
        SetGameStatus(GAME_STATUS_PAUSED);
        pauseAnimations();
        pauseStateOnStadiums();
    } else {
        atBat_Fielders();
        running_main();
    }
}

void fn_3_AF5A4(void) {
    if (pauseControl.counter < 0x7FFE) {
        pauseControl.counter = pauseControl.counter + 1;
    } else {
        pauseControl.counter = 0x7FFF;
    }
    if (pauseControl._12 < 0x7FFE) {
        pauseControl._12 = pauseControl._12 + 1;
    } else {
        pauseControl._12 = 0x7FFF;
    }

    highLevelSimulationFlag[0] = TRUE;
    if (pauseControl._201 != FALSE) {
        pauseControl._004[0] = 0;
        pauseControl._004[1] = 0;
        pauseControl._004[2] = 0;
        pauseControl._206 = pauseControl._206 - 1;
        if (pauseControl._206 < 0) {
            pauseControl._206 = 0xC;
        }
    } else {
        pauseControl._004[0] = g_Controls[g_GameLogic.teams[pauseControl.port]].buttonInput;
        pauseControl._004[1] = g_Controls[g_GameLogic.teams[pauseControl.port]].newButtonInput;
        pauseControl._004[2] = g_Controls[g_GameLogic.teams[pauseControl.port]]._08;
    }

    switch (pauseControl._1D1) {
    case 0:
        break;
    case 1:
        loadPauseMenu();
        break;
    case 2:
        fn_3_AE334();
        break;
    case 3:
        fn_3_ADA3C();
        break;
    case 4:
    case 7:
    case 8:
        positionSwap();
        break;
    case 5:
        pauseMenuControl(0);
        break;
    case 6:
        howToPlayScreen();
        break;
    case 9:
        fn_3_AEC50();
        break;
    case 10:
        fn_3_AE770();
        break;
    case 11:
    case 14:
    case 15:
        positionSwap();
        break;
    case 12:
        pauseMenuControl(1);
        break;
    case 13:
        howToPlayScreen();
        break;
    }
}

// Pairs the next pitcher and fielder lineup entries with their actor loads.
void fn_3_AF428(void) {
    if (pauseControl.pendingPitcher >= 0) {
        if (pauseControl.loadedPitcher == pauseControl.pendingPitcher) {
            pauseControl.pendingPitcher = -1;
        } else if (pauseControl.loadingPitcher < 0) {
            pauseControl.loadingPitcher = pauseControl.pendingPitcher;
            animRelated[0x9C] = 0;
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0] =
                lineUpInfoStruct[pauseControl.port][pauseControl.pendingPitcher][0];
            loadPitcherActor();
        } else if (loadPitcherActor() != 0) {
            pauseControl.loadedPitcher = pauseControl.loadingPitcher;
            pauseControl.pendingPitcher = -1;
            pauseControl.loadingPitcher = -1;
        }
    } else if (pauseControl.pendingCatcher >= 0) {
        if (pauseControl.loadedCatcher == pauseControl.loadingCatcher) {
            pauseControl.pendingCatcher = -1;
            pauseControl.loadingCatcher = -1;
        } else if (pauseControl.loadingCatcher < 0) {
            pauseControl.loadingCatcher = pauseControl.pendingCatcher;
            highLevelSimulationFlag[3] = 0;
        } else if (loadFielderActors(
                       inMemRoster[pauseControl.port][lineUpInfoStruct[pauseControl.port][pauseControl.pendingCatcher][0]]
                           .stats.CharID)) {
            pauseControl.loadedCatcher = pauseControl.loadingCatcher;
            pauseControl.pendingCatcher = -1;
            pauseControl.loadingCatcher = -1;
        }
    }
}

void loadPauseMenu(void) {
    if (pauseControl.counter <= 1) {
        if (pauseControl._1D8 == FALSE) {
            pauseControl.port = g_GameLogic.teamFielding;
            if (g_GameLogic._131[g_GameLogic.teamFielding] < 0xFE) {
                g_GameLogic._131[g_GameLogic.teamFielding]++;
            } else {
                g_GameLogic._131[g_GameLogic.teamFielding] = 0xFF;
            }
            if (g_GameLogic._131[g_GameLogic.teamFielding + 2] < 0xFE) {
                g_GameLogic._131[g_GameLogic.teamFielding + 2]++;
            } else {
                g_GameLogic._131[g_GameLogic.teamFielding + 2] = 0xFF;
            }
        } else {
            pauseControl.port = g_GameLogic.teamBatting;
            if (g_GameLogic._131[g_GameLogic.teamBatting] < 0xFE) {
                g_GameLogic._131[g_GameLogic.teamBatting]++;
            } else {
                g_GameLogic._131[g_GameLogic.teamBatting] = 0xFF;
            }
            if (g_GameLogic._131[g_GameLogic.teamBatting + 2] < 0xFE) {
                g_GameLogic._131[g_GameLogic.teamBatting + 2]++;
            } else {
                g_GameLogic._131[g_GameLogic.teamBatting + 2] = 0xFF;
            }
        }

        fn_3_AEFF8();

        pauseControl.cursor = 0;
        pauseControl._206 = 0xD;
        pauseControl._201 = FALSE;
        pauseControl._207 = 0;
        pauseControl._208 = 0;
        if (g_GameLogic.teamIsCPU[pauseControl.port] != FALSE) {
            pauseControl._201 = TRUE;
        }

        pauseControl._1DB = 0;
        pauseControl._1DC = 0;
        if (g_GameLogic.playBatterWalkupAnimation != FALSE) {
            g_GameLogic.playBatterWalkupAnimation = 2;
        }
        pauseMenuCameraAngle();
    } else {
        if (diskReadRelated(CommonUIFiles_pauseMenu + 0x20, 0x13) != 0) {
            if (pauseControl._1D8 == FALSE) {
                pauseControl._1D1 = 2;
                pauseControl.state = 0;
                pauseControl.counter = 0;
                pauseControl._00E = 0;
                pauseControl._010 = 0;
            } else {
                pauseControl._1D1 = 9;
                pauseControl.state = 0;
                pauseControl.counter = 0;
                pauseControl._00E = 0;
                pauseControl._010 = 0;
            }
        }
    }
}

void fn_3_AEFF8(void) {
    int i;

    pauseControl.pendingPitcher = -1;
    pauseControl.loadingPitcher = -1;
    pauseControl.pendingCatcher = -1;
    pauseControl.loadingCatcher = -1;
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        if (lineUpInfoStruct[pauseControl.port][i][2] == FIELDING_POSITION_PITCHER) {
            pauseControl.loadedPitcher = i;
        }
        if (lineUpInfoStruct[pauseControl.port][i][2] == FIELDING_POSITION_CATCHER) {
            pauseControl.loadedCatcher = i;
        }
    }
}

void fn_3_AEC50(void) {
    BOOL flag;
    s32 i;
    int result;

    flag = FALSE;
    if (g_d_GameSettings.exhibitionMatchInd == FALSE) {
        flag = TRUE;
    }
    switch (pauseControl.state) {
    case 0:
        pauseControl._12 = 0;
        pauseControl.state = 1;
        if (sound_crowd_EffectsStruct._2A != FALSE) {
            sound_crowd_EffectsStruct._2A = 2;
            sound_crowd_EffectsStruct._24 = 0x78;
        }
        break;
    case 1:
        if (pauseControl._12 > 0x14) {
            pauseControl.state = 2;
        }
        break;
    case 2:
        fn_3_AE900();
        pauseControl._12 = 0;
        break;
    case 3:
        if (pauseControl._12 == 1) {
            changeScene(3, 6);
            sound_crowd_EffectsStruct._2A = 1;
            sound_crowd_EffectsStruct._24 = 5;
        }
        if (lbl_8037169C[0x13] != FALSE) {
            pauseControl.state = 4;
        }
        break;
    case 4:
        switch (lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 9]) {
        case 0:
            fn_3_AFD80(0xA);
            break;
        }
        pauseControl._1D9 = 2;
        break;
    case 5:
        if (pauseControl._12 > 0x14) {
            pauseControl.state = 6;
        }
        break;
    case 6:
        result = lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 9];
        switch (result) {
        case 3:
            fn_3_AFD80(0xB);
            break;
        case 5:
            pauseControl._220 = 0;
            fn_3_AFD80(0xD);
            break;
        case 4:
            fn_3_AFD80(0xC);
            break;
        case 1:
            fn_3_AFD80(0xE);
            break;
        case 2:
            fn_3_AFD80(0xF);
            break;
        }
        break;
    case 7:
        result = exitMenu_main((u16)pauseControl._004[1]);
        switch (result) {
        case 1:
            g_GameLogic.framesInGameStatus_copy = 0;
            pauseControl.state = 8;
            break;
        case 2:
            pauseControl.state = 2;
            break;
        }
        break;
    case 8:
        if (g_GameLogic.framesInGameStatus_copy > 0x2D) {
            if (g_d_GameSettings.exhibitionMatchInd == FALSE) {
                if (g_d_GameSettings.bJMatchInd == 1) {
                    challenge_setTransitionScreenCharacterPortrait(0xC, challengeTransitionPortraitIDs[g_Challenge.captain]);
                } else {
                    challenge_setTransitionScreenCharacterPortrait(0xC, challengeTransitionPortraitIDs[g_Challenge.opponentCaptain]);
                }
            } else {
                changeScene(4, 6);
            }
        }
        if (lbl_8037169C[0x13] != FALSE) {
            g_GameLogic.framesOfExitingToMenu = TRUE;
            pauseControl._1D9 = 2;
            g_d_GameSettings._13 = TRUE;
            fn_80035B50(0x13);
            fn_8004CC18();
        }
        break;
    }
}

void fn_3_AE900(void) {
    int flag;
    int i;

    flag = FALSE;
    if (g_d_GameSettings.exhibitionMatchInd == FALSE) {
        flag = TRUE;
    }
    if (pauseControl._004[1] & INPUT_BUTTON_START) {
        for (i = 1; i < 7; i++) {
            if (lbl_3_data_F918[(flag << 4) + i + 8] == 0) {
                pauseControl.cursor = i - 1;
                break;
            }
        }
        pauseControl.state = 3;
        pauseMenu_playSound(0x1B8, 1);
        return;
    }

    if (pauseControl._004[1] & INPUT_BUTTON_A) {
        switch (lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 9]) {
        case 6:
            fn_3_5B408();
            pauseControl.state = 7;
            pauseMenu_playSound(0x1B8, 1);
            break;
        case 1:
            pauseControl._1D9 = 1;
            pauseControl._12 = 0;
            pauseControl.state = 5;
            break;
        case 2:
            pauseControl._1D9 = 1;
            pauseControl._12 = 0;
            pauseControl.state = 5;
            break;
        case 3:
            pauseControl._1D9 = 1;
            pauseControl._12 = 0;
            pauseControl.state = 5;
            break;
        case 4:
            pauseControl._1D9 = 1;
            pauseControl.state = 5;
            break;
        case 5:
            pauseControl._1D9 = 1;
            pauseControl.state = 5;
            break;
        default:
            pauseControl.state = 3;
            break;
        }
        pauseMenu_playSound(0x1B8, 1);
        return;
    }

    if (pauseControl._004[1] & INPUT_BUTTON_B) {
        if (lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 9] != 0) {
            for (i = 1; i < 7; i++) {
                if (lbl_3_data_F918[(flag << 4) + i + 8] == 0) {
                    pauseControl.cursor = i - 1;
                    break;
                }
            }
        } else {
            pauseControl.state = 3;
        }
        pauseMenu_playSound(0x1B9, 2);
        return;
    }

    if (pauseControl._004[2] & INPUT_BUTTON_UP) {
        if (pauseControl.cursor == 0) {
            pauseControl.cursor = lbl_3_data_F918[(flag << 4) + 8] - 1;
        } else {
            pauseControl.cursor = pauseControl.cursor - 1;
        }
        pauseMenu_playSound(0x1B7, 0);
        return;
    }

    if (pauseControl._004[2] & INPUT_BUTTON_DOWN) {
        pauseControl.cursor = pauseControl.cursor + 1;
        if (pauseControl.cursor >= lbl_3_data_F918[(flag << 4) + 8]) {
            pauseControl.cursor = 0;
        }
        pauseMenu_playSound(0x1B7, 0);
    }
}

void fn_3_AE770(void) {
    int i;

    if (pauseControl.counter <= 1) {
        highLevelSimulationFlag[2] = FALSE;
        fn_80035B50(0x13);
    }
    resetPitcherValuesBetweenBatters(TRUE);
    setBatterContactConstants();
    for (i = 0; i < TEAMS_PER_GAME; i++) {
        pauseMenu_applyTeamControlOptions(i);
    }
    fn_3_FBD70();
    fn_3_FBD58();
    hugeAnimStruct._307E = TRUE;
    g_GameLogic.pre_PostMiniGameInd = TRUE;
    changeScene(1, 6);
    SetGameStatus(GAME_STATUS_DEFAULT);
}

void fn_3_AE334(void) {
    BOOL flag;
    s32 i;
    int result;

    flag = FALSE;
    if (g_d_GameSettings.exhibitionMatchInd == FALSE) {
        flag = TRUE;
    }
    switch (pauseControl.state) {
    case 0:
        for (i = 0; i < PLAYERS_PER_TEAM; i++) {
            pauseControl.fieldingPositions[i] = lineUpInfoStruct[pauseControl.port][i][2];
        }
        pauseControl._12 = 0;
        pauseControl.state = 1;
        pauseControl.lineupChanged = FALSE;
        if (sound_crowd_EffectsStruct._2A != FALSE) {
            sound_crowd_EffectsStruct._2A = 2;
            sound_crowd_EffectsStruct._24 = 0x78;
        }
        break;
    case 1:
        if (pauseControl._12 > 0x14) {
            pauseControl.state = 2;
        }
        break;
    case 2:
        fn_3_ADEDC();
        pauseControl._12 = 0;
        break;
    case 3:
        if (pauseControl._12 == 1) {
            changeScene(3, 6);
            sound_crowd_EffectsStruct._2A = 1;
            sound_crowd_EffectsStruct._24 = 5;
        }
        if (lbl_8037169C[0x13] != FALSE) {
            pauseControl.state = 4;
        }
        break;
    case 4:
        switch (lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 1]) {
        case 0:
            fn_3_AFD80(3);
            break;
        }
        pauseControl._1D9 = 2;
        break;
    case 5:
        if (pauseControl._12 > 0x14) {
            pauseControl.state = 6;
        }
        break;
    case 6:
        result = lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 1];
        switch (result) {
        case 3:
            fn_3_AFD80(4);
            break;
        case 5:
            pauseControl._220 = TRUE;
            fn_3_AFD80(6);
            break;
        case 4:
            fn_3_AFD80(5);
            break;
        case 1:
            fn_3_AFD80(7);
            break;
        case 2:
            fn_3_AFD80(8);
            break;
        }
        break;
    case 7:
        result = exitMenu_main((u16)pauseControl._004[1]);
        switch (result) {
        case 1:
            g_GameLogic.framesInGameStatus_copy = 0;
            pauseControl.state = 8;
            break;
        case 2:
            pauseControl.state = 2;
            break;
        }
        break;
    case 8:
        if (g_GameLogic.framesInGameStatus_copy > 0x2D) {
            if (g_d_GameSettings.exhibitionMatchInd == FALSE) {
                if (g_d_GameSettings.bJMatchInd == 1) {
                    challenge_setTransitionScreenCharacterPortrait(0xC, challengeTransitionPortraitIDs[g_Challenge.captain]);
                } else {
                    challenge_setTransitionScreenCharacterPortrait(0xC, challengeTransitionPortraitIDs[g_Challenge.opponentCaptain]);
                }
            } else {
                changeScene(4, 6);
            }
        }
        if (lbl_8037169C[0x13] != FALSE) {
            g_GameLogic.framesOfExitingToMenu = TRUE;
            pauseControl._1D9 = 2;
            g_d_GameSettings._13 = TRUE;
            fn_80035B50(0x13);
            fn_8004CC18();
        }
        break;
    }
}

void fn_3_ADEDC(void) {
    int flag;
    int i;

    flag = FALSE;
    if (g_d_GameSettings.exhibitionMatchInd == FALSE) {
        flag = TRUE;
    }
    if (pauseControl._201 != FALSE) {
        if (pauseControl._204[g_GameLogic.teamFielding] != FALSE) {
            if (lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 1] == 0) {
                if (pauseControl._206 <= 0) {
                    pauseMenu_setStickMode(INPUT_BUTTON_A);
                }
            } else {
                if (pauseControl._206 <= 0) {
                    pauseMenu_setStickMode(INPUT_BUTTON_UP);
                }
            }
        } else {
            if (lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 1] == 3) {
                if (pauseControl._206 <= 0) {
                    pauseMenu_setStickMode(INPUT_BUTTON_A);
                }
            } else {
                if (pauseControl._206 <= 0) {
                    pauseMenu_setStickMode(INPUT_BUTTON_DOWN);
                }
            }
        }
    }

    if (pauseControl._004[1] & INPUT_BUTTON_START) {
        for (i = 1; i < 7; i++) {
            if (lbl_3_data_F918[(flag << 4) + i] == 0) {
                pauseControl.cursor = i - 1;
                break;
            }
        }
        pauseControl.state = 3;
        pauseMenu_playSound(0x1B8, 1);
        return;
    }

    if (pauseControl._004[1] & INPUT_BUTTON_A) {
        switch (lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 1]) {
        case 6:
            fn_3_5B408();
            pauseControl.state = 7;
            break;
        case 1:
            pauseControl._1D9 = 1;
            pauseControl._12 = 0;
            pauseControl.state = 5;
            break;
        case 2:
            pauseControl._1D9 = 1;
            pauseControl._12 = 0;
            pauseControl.state = 5;
            break;
        case 4:
            pauseControl._1D9 = 1;
            pauseControl._12 = 0;
            pauseControl.state = 5;
            break;
        case 3:
            pauseControl._1D9 = 1;
            pauseControl._12 = 0;
            pauseControl.state = 5;
            break;
        case 5:
            pauseControl._1D9 = 1;
            pauseControl._12 = 0;
            pauseControl.state = 5;
            break;
        default:
            pauseControl.state = 3;
            break;
        }
        pauseMenu_playSound(0x1B8, 1);
        return;
    }

    if (pauseControl._004[1] & INPUT_BUTTON_B) {
        if (lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 1] != 0) {
            for (i = 1; i < 7; i++) {
                if (lbl_3_data_F918[(flag << 4) + i] == 0) {
                    pauseControl.cursor = i - 1;
                    break;
                }
            }
        } else {
            pauseControl.state = 3;
        }
        pauseMenu_playSound(0x1B9, 2);
        return;
    }

    if (pauseControl._004[2] & INPUT_BUTTON_UP) {
        if (pauseControl.cursor == 0) {
            pauseControl.cursor = lbl_3_data_F918[(flag << 4)] - 1;
        } else {
            pauseControl.cursor = pauseControl.cursor - 1;
        }
        pauseMenu_playSound(0x1B7, 0);
        return;
    }

    if (pauseControl._004[2] & INPUT_BUTTON_DOWN) {
        pauseControl.cursor = pauseControl.cursor + 1;
        if (pauseControl.cursor >= lbl_3_data_F918[(flag << 4)]) {
            pauseControl.cursor = 0;
        }
        pauseMenu_playSound(0x1B7, 0);
    }
}

void fn_3_ADA3C(void) {
    int i;

    if (pauseControl.state == 0) {
        fn_80035B50(0x13);
        fn_3_AD2A0();
        animRelated[0x9B] = 0;
        pauseControl.state = pauseControl.state + 1;
    } else if (pauseControl.state == 1) {
        if (pauseControl.lineupChanged == FALSE) {
            pauseControl.state = pauseControl.state + 1;
        } else if (championshipScreenGraphics() != FALSE) {
            pauseControl.state = pauseControl.state + 1;
        }
    } else if (pauseControl.state == 2) {
        fn_3_AF428();
        if (pauseControl.pendingPitcher >= 0 || pauseControl.loadingPitcher >= 0 ||
            pauseControl.pendingCatcher >= 0 || pauseControl.loadingCatcher >= 0) {
            return;
        }
        pauseControl.state++;
    } else {
        resetPitcherValuesBetweenBatters(TRUE);
        setBatterContactConstants();
        fn_3_FBD70();
        fn_3_FBD58();
        hugeAnimStruct._307E = TRUE;
        g_GameLogic.pre_PostMiniGameInd = TRUE;
        for (i = 0; i < TEAMS_PER_GAME; i++) {
            pauseMenu_applyTeamControlOptions(i);
        }
        changeScene(1, 6);
        if (g_GameLogic.playOverInd != FALSE) {
            SetGameStatus(GAME_STATUS_STAR_CHANCE_VS);
        } else {
            SetGameStatus(GAME_STATUS_DEFAULT);
        }
    }
}

void positionSwap(void) {
    switch (pauseControl.state) {
    case 0:
        pauseControl._12 = 0;
        g_TeamManagement.teamMenuType[pauseControl.port] =
            pauseControl._1D1 == 4 ? TEAM_MENU_TYPE_FIELDER_SWAP : TEAM_MENU_TYPE_BATTER_SWAP;
        if (pauseControl._1D1 == 0xE || pauseControl._1D1 == 7) {
            g_TeamManagement.teamMenuType[pauseControl.port] = TEAM_MENU_TYPE_SCOUT_FLAGS;
        } else if (pauseControl._1D1 == 0xF || pauseControl._1D1 == 8) {
            g_TeamManagement.teamMenuType[pauseControl.port] = TEAM_MENU_TYPE_STAR_MISSIONS;
        }
        pauseControl.state = 2;
        break;
    case 1:
        break;
    case 2:
        pauseControl._12 = 0;
        pauseControl.state = 3;
        break;
    case 3:
        if (pauseControl._12 > 0x14) {
            pauseControl.state = 4;
        }
        break;
    case 4:
        positionSwapScreenInputs();
        break;
    case 5:
        pauseControl._12 = 0;
        pauseControl.state = 6;
        break;
    case 6:
        if (pauseControl._12 > 0x14) {
            if (pauseControl._1D1 == 0xB || pauseControl._1D1 == 0xE || pauseControl._1D1 == 0xF) {
                fn_3_AFD80(9);
            } else {
                fn_3_AFD80(2);
            }
        }
        break;
    }
}

void positionSwapScreenInputs(void) {
    u16 buttons;
    int step;
    int i;
    int found;
    int action;

    if (pauseControl._201 != FALSE) {
        buttons = 0;
        if (pauseControl._206 <= 0) {
            step = pauseControl._207;
            switch (step) {
            case 0:
                buttons = INPUT_BUTTON_DOWN;
                if (++pauseControl._208 >= 3) {
                    pauseControl._208 = 0;
                    pauseControl._207 = step + 1;
                }
                break;
            case 1:
                pauseControl._208 = 0;
                pauseControl._207 = step + 1;
                buttons = INPUT_BUTTON_A;
                break;
            case 2:
                if (++pauseControl._208 >= 2) {
                    pauseControl._208 = 0;
                    pauseControl._207 = step + 1;
                }
                break;
            case 3:
                found = g_GameLogic.teamFielding;
                for (i = 1; i < 10; i++) {
                    if (pauseControl.swapEntries[found][i].empty == 0) {
                        action = pauseControl.swapEntries[found][i].action;
                        break;
                    }
                }
                if (pauseControl._208 == 0) {
                    if (action == 1) {
                        buttons = INPUT_BUTTON_DOWN;
                        pauseControl._207++;
                    } else if (action == 3 || action == 5 || action == 7) {
                        buttons = INPUT_BUTTON_UP;
                        if (action == 5) {
                            pauseControl._207++;
                        }
                    } else if (action == 2 || action == 8) {
                        buttons = INPUT_BUTTON_RIGHT;
                        if (action == 2) {
                            pauseControl._207++;
                        }
                    } else {
                        buttons = INPUT_BUTTON_LEFT;
                        if (action == 4) {
                            pauseControl._207++;
                        }
                    }
                    pauseControl._208 = pauseControl._208 + 1;
                } else {
                    buttons = INPUT_BUTTON_UP;
                    if (action == 3) {
                        buttons = INPUT_BUTTON_RIGHT;
                    }
                    pauseControl._207++;
                }
                break;
            case 4:
                pauseControl._208 = 0;
                pauseControl._207 = step + 1;
                buttons = INPUT_BUTTON_A;
                break;
            case 5:
                if (++pauseControl._208 >= 2) {
                    pauseControl._208 = 0;
                    pauseControl._207 = step + 1;
                    buttons = INPUT_BUTTON_B;
                }
                break;
            case 6:
                if (++pauseControl._208 >= 2) {
                    buttons = INPUT_BUTTON_A;
                    pauseControl._204[g_GameLogic.teamFielding] = 1;
                }
                break;
            }
        }
        for (i = 0; i < 4; i++) {
            if (i == pauseControl.port) {
                g_TeamManagement.playerInputs[i].currentHeldInput = buttons;
                g_TeamManagement.playerInputs[i].newInput = buttons;
                g_TeamManagement.playerInputs[i].processedInput = buttons;
            } else {
                g_TeamManagement.playerInputs[i].currentHeldInput = 0;
                g_TeamManagement.playerInputs[i].newInput = 0;
                g_TeamManagement.playerInputs[i].processedInput = 0;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (i == pauseControl.port) {
                g_TeamManagement.playerInputs[i].currentHeldInput = g_Controls[g_GameLogic.teams[pauseControl.port]].buttonInput;
                g_TeamManagement.playerInputs[i].newInput = g_Controls[g_GameLogic.teams[pauseControl.port]].newButtonInput;
                g_TeamManagement.playerInputs[i].processedInput = g_Controls[g_GameLogic.teams[pauseControl.port]]._08;
            } else {
                g_TeamManagement.playerInputs[i].currentHeldInput = 0;
                g_TeamManagement.playerInputs[i].newInput = 0;
                g_TeamManagement.playerInputs[i].processedInput = 0;
            }
        }
    }

    if (pauseControl._1D1 == 4 || pauseControl._1D1 == 0xB || pauseControl._1D1 == 0xE ||
        pauseControl._1D1 == 7 || pauseControl._1D1 == 8 || pauseControl._1D1 == 0xF) {
        if (g_TeamManagement.onMainPauseMenu != 0) {
            pauseControl.state = 5;
            if (pauseControl._1D1 == 4) {
                for (i = 0; i < PLAYERS_PER_TEAM; i++) {
                    if (pauseControl.fieldingPositions[i] != lineUpInfoStruct[pauseControl.port][i][2]) {
                        if (lineUpInfoStruct[pauseControl.port][i][2] == FIELDING_POSITION_PITCHER) {
                            pauseControl.pendingPitcher = i;
                        } else if (lineUpInfoStruct[pauseControl.port][i][2] == FIELDING_POSITION_CATCHER) {
                            pauseControl.pendingCatcher = i;
                        }
                        pauseControl.fieldingPositions[i] = lineUpInfoStruct[pauseControl.port][i][2];
                    }
                }
            }
        }
    }
}

// Copy defensive assignments back to the lineup and update the pitcher slot.
void fn_3_AD2A0(void) {
    int pitcherId;
    int i;
    int j;

    pitcherId = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0];
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        for (j = 1; j <= PLAYERS_PER_TEAM; j++) {
            if (i == g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][j][0]) {
                if (g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][j][1] !=
                    pauseControl.fieldingPositions[i]) {
                    pauseControl.lineupChanged = TRUE;
                }
                g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][j][1] =
                    pauseControl.fieldingPositions[i];
                if (pauseControl.fieldingPositions[i] == FIELDING_POSITION_PITCHER) {
                    g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0] = i;
                    if (pitcherId !=
                        g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]) {
                        g_GameLogic.playOverInd = TRUE;
                    }
                }
            }
        }
    }
    initFielders();
    setPitcherStatsToInMemPitcher(g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]);
}

void pauseMenuControl(int side) {
    switch (pauseControl.state) {
    case 0:
        pauseControl._23F[pauseControl.port] = 0;
        if (g_GameLogic.teamIsCPU[pauseControl.port ^ 1] == FALSE) {
            pauseControl._23F[pauseControl.port ^ 1] = 1;
        } else {
            pauseControl._23F[pauseControl.port ^ 1] = 0xFF;
        }
        pauseControl.state = 1;
        break;
    case 1:
        pauseControl._12 = 0;
        pauseControl.state = 2;
        break;
    case 2:
        if (pauseControl._12 > 0x14) {
            pauseControl.state = 3;
        }
        break;
    case 3:
        controlOptionsMenu();
        break;
    case 4:
        pauseControl._12 = 0;
        pauseControl.state = 5;
        break;
    case 5:
        if (pauseControl._12 > 0x14) {
            pauseControl.state = 6;
        }
        break;
    case 6:
        if (side == 0) {
            fn_3_AFD80(2);
        } else {
            fn_3_AFD80(9);
        }
        break;
    }
}

// Toggles one of the per-team control options from the directional input on a side's menu row.
void controlOptionsMenu(void) {
    int i;
    InputStruct* input;

    for (i = 0; i < 2; i++) {
        input = &g_Controls[g_GameLogic.teams[i]];
        if (g_GameLogic.teamIsCPU[i] != 0) {
            continue;
        }
        if (input->newButtonInput & INPUT_BUTTON_A) {
            if (pauseControl._23F[i] == 0) {
                pauseMenu_playSound(0x1B8, 1);
                pauseControl.state = 4;
            }
        } else if (input->_08 & INPUT_BUTTON_UP) {
            if (pauseControl._23F[i] == 0) {
                pauseControl._23F[i] = 4;
            } else if (pauseControl._23F[i] == 1) {
                if (i == pauseControl.port) {
                    pauseControl._23F[i] = 0;
                } else {
                    pauseControl._23F[i] = 4;
                }
            } else {
                pauseControl._23F[i]--;
            }
            pauseMenu_playSound(0x1B7, 0);
        } else if (input->_08 & INPUT_BUTTON_DOWN) {
            if (pauseControl._23F[i] == 4) {
                if (i == pauseControl.port) {
                    pauseControl._23F[i] = 0;
                } else {
                    pauseControl._23F[i] = 1;
                }
            } else {
                pauseControl._23F[i]++;
            }
            pauseMenu_playSound(0x1B7, 0);
        } else if (input->_08 & INPUT_BUTTON_RIGHT) {
            if (pauseControl._23F[i] == 0) {
                continue;
            }
            switch (pauseControl._23F[i]) {
            case 1:
                if (!inningSetting.controlOptions[g_GameLogic.teams[i]].easyBatting) {
                    inningSetting.controlOptions[g_GameLogic.teams[i]].easyBatting = TRUE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 2:
                if (!inningSetting.controlOptions[g_GameLogic.teams[i]].autoFielding) {
                    inningSetting.controlOptions[g_GameLogic.teams[i]].autoFielding = TRUE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 3:
                if (!inningSetting.controlOptions[g_GameLogic.teams[i]].autoRunning) {
                    inningSetting.controlOptions[g_GameLogic.teams[i]].autoRunning = TRUE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 4:
                if (inningSetting.controlOptions[g_GameLogic.teams[i]].dropSpot == TRUE) {
                    inningSetting.controlOptions[g_GameLogic.teams[i]].dropSpot = FALSE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            }
        } else if (input->_08 & INPUT_BUTTON_LEFT) {
            if (pauseControl._23F[i] == 0) {
                continue;
            }
            switch (pauseControl._23F[i]) {
            case 1:
                if (inningSetting.controlOptions[g_GameLogic.teams[i]].easyBatting) {
                    inningSetting.controlOptions[g_GameLogic.teams[i]].easyBatting = FALSE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 2:
                if (inningSetting.controlOptions[g_GameLogic.teams[i]].autoFielding) {
                    inningSetting.controlOptions[g_GameLogic.teams[i]].autoFielding = FALSE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 3:
                if (inningSetting.controlOptions[g_GameLogic.teams[i]].autoRunning) {
                    inningSetting.controlOptions[g_GameLogic.teams[i]].autoRunning = FALSE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 4:
                if (!inningSetting.controlOptions[g_GameLogic.teams[i]].dropSpot) {
                    inningSetting.controlOptions[g_GameLogic.teams[i]].dropSpot = TRUE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            }
        }
    }
}

void howToPlayScreen(void) {
    switch (pauseControl.state) {
    case 0:
        pauseControl._12 = 0;
        pauseControl._221 = TRUE;
        pauseControl._222 = 3;
        pauseControl.state = 2;
        break;
    case 1:
        break;
    case 2:
        pauseControl._12 = 0;
        pauseControl.state = 3;
        break;
    case 3:
        changeScene(1, 6);
        if (pauseControl._12 > 0x14) {
            pauseControl.state = 4;
        }
        break;
    case 4:
        fn_3_AC9F8();
        pauseControl._12 = 0;
        break;
    case 5:
        if (pauseControl._12 > 0x14 && animRelated[0xC3] == FALSE) {
            pauseControl.state = 6;
        }
        break;
    case 6:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            pauseControl.state = 0;
            SetGameStatus(GAME_STATUS_PAUSED);
        } else {
            if (pauseControl._1D8 == FALSE) {
                fn_3_AFD80(2);
            } else {
                fn_3_AFD80(9);
            }
        }
        break;
    }
}

void fn_3_AC9F8(void) {
    if (animRelated[0xC3] == FALSE) {
        if (pauseControl._004[1] & INPUT_BUTTON_B) {
            pauseControl.state = 5;
            pauseMenu_playSound(0x1B9, 2);
        } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
            if ((pauseControl._004[2] & INPUT_BUTTON_LEFT) && pauseControl._221 != 0) {
                pauseControl._221--;
                pauseMenu_playSound(0x1B7, 0);
            } else if ((pauseControl._004[2] & INPUT_BUTTON_RIGHT) && pauseControl._221 < pauseControl._222 - 1) {
                pauseControl._221++;
                pauseMenu_playSound(0x1B7, 0);
            }
        }
    }
}

// Pause menu data tables.
u8 lbl_3_data_F510[40] = {
    0x02, 0x05, 0x04, 0x03, 0x08, 0x03, 0x04, 0x05, 0x02, 0x06, 0x00, 0x01,
    0x08, 0x06, 0x07, 0x01, 0x02, 0x00, 0x07, 0x04, 0x04, 0x03, 0x01, 0x02, 0x05, 0x01, 0x02, 0x04,
    0x06, 0x08, 0x07, 0x06, 0x08, 0x05, 0x03, 0x03, 0x05, 0x07, 0x04, 0x06,
};

u8 CommonUIFiles_pauseMenu[992] = {
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x13, 0x76, 0x4C, 0x1A, 0x63, 0x50, 0x00, 0x00, 0x07, 0xDB, 0x48,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x03, 0xE3, 0xDC, 0x1A, 0x6B, 0x30, 0x00, 0x00, 0x02, 0x14, 0x20,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x02, 0xEC, 0x10, 0x1A, 0x6D, 0x48, 0x00, 0x00, 0x01, 0x31, 0x08,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x0E, 0x72, 0xC0, 0x1A, 0x6E, 0x80, 0x00, 0x00, 0x06, 0x07, 0x68,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x04, 0x94, 0x04, 0x1A, 0x74, 0x88, 0x00, 0x00, 0x02, 0x0E, 0x34,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x07, 0x6A, 0xE0, 0x18, 0xED, 0x70, 0x00, 0x00, 0x03, 0x6B, 0xC8,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x10, 0xFD, 0x70, 0x1A, 0x76, 0x98, 0x00, 0x00, 0x05, 0xE2, 0x84,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x0D, 0xB7, 0x38, 0x1A, 0x7C, 0x80, 0x00, 0x00, 0x04, 0x9A, 0xB4,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x0E, 0x98, 0x64, 0x1A, 0x81, 0x20, 0x00, 0x00, 0x05, 0x9D, 0xC0,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x0B, 0x77, 0x18, 0x1A, 0x86, 0xC0, 0x00, 0x00, 0x05, 0x02, 0x88,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x0D, 0x87, 0xFC, 0x1A, 0x8B, 0xC8, 0x00, 0x00, 0x04, 0x7B, 0xC4,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x0D, 0x64, 0x3C, 0x1A, 0x90, 0x48, 0x00, 0x00, 0x04, 0xE3, 0xAC,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x0D, 0x5C, 0x7C, 0x1A, 0x95, 0x30, 0x00, 0x00, 0x04, 0x8D, 0x9C,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x0B, 0x76, 0x7C, 0x1A, 0x99, 0xC0, 0x00, 0x00, 0x04, 0x75, 0x18,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x04, 0x41, 0xF8, 0x1A, 0x9E, 0x38, 0x00, 0x00, 0x01, 0xAA, 0x84,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x10, 0x65, 0x68, 0x1A, 0x9F, 0xE8, 0x00, 0x00, 0x06, 0x8C, 0x10,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x10, 0xE5, 0xA0, 0x0E, 0x97, 0xA8, 0x00, 0x00, 0x09, 0xBC, 0xAC,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xA1, 0x68, 0x00, 0x00, 0x00, 0xD6, 0xC4,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xA2, 0x40, 0x00, 0x00, 0x00, 0xC9, 0x44,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xA3, 0x10, 0x00, 0x00, 0x00, 0xE7, 0x00,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xA3, 0xF8, 0x00, 0x00, 0x00, 0xD6, 0x4C,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xA4, 0xD0, 0x00, 0x00, 0x00, 0xC9, 0x00,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xA5, 0xA0, 0x00, 0x00, 0x00, 0xCF, 0xFC,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xA6, 0x70, 0x00, 0x00, 0x00, 0xD7, 0x20,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xA7, 0x48, 0x00, 0x00, 0x00, 0xD6, 0xCC,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xA8, 0x20, 0x00, 0x00, 0x00, 0xD2, 0x1C,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xA8, 0xF8, 0x00, 0x00, 0x00, 0xD0, 0xBC,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xA9, 0xD0, 0x00, 0x00, 0x00, 0xB5, 0x44,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x69, 0x80, 0x0E, 0xAA, 0x88, 0x00, 0x00, 0x00, 0xC4, 0xF8,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x0A, 0xDF, 0xFC, 0x18, 0xAE, 0xE8, 0x00, 0x00, 0x04, 0xBA, 0xB0,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x37, 0xCF, 0x5C, 0x18, 0xB3, 0xA8, 0x00, 0x00, 0x20, 0x8A, 0xF0,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x00, 0xA8, 0x20, 0x18, 0xED, 0x38, 0x00, 0x00, 0x00, 0x37, 0x58,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x11, 0xEC, 0x24, 0x18, 0xF0, 0xE0, 0x00, 0x00, 0x0D, 0x88, 0x18,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0x93, 0xE8, 0x19, 0x1B, 0x88, 0x00, 0x00, 0x00, 0x89, 0xD8,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x06, 0xC8, 0x50, 0x06, 0xC9, 0x60, 0x00, 0x00, 0x02, 0xC8, 0x84,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x05, 0xB1, 0x78, 0x06, 0xCC, 0x30, 0x00, 0x00, 0x03, 0x55, 0x5C,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x1E, 0xB1, 0x74, 0x18, 0xD4, 0x38, 0x00, 0x00, 0x0F, 0xB2, 0x20,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x01, 0xED, 0x60, 0x1A, 0xA6, 0x78, 0x00, 0x00, 0x00, 0xCF, 0xF0,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x00, 0xBF, 0x30, 0x1A, 0xA7, 0x48, 0x00, 0x00, 0x00, 0x26, 0xE0,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x00, 0x34, 0x98, 0x1A, 0xA7, 0x70, 0x00, 0x00, 0x00, 0x0E, 0x28,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x00, 0xBD, 0xE0, 0x1A, 0xA7, 0x80, 0x00, 0x00, 0x00, 0x24, 0xF4,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x00, 0x60, 0x88, 0x1A, 0xA7, 0xA8, 0x00, 0x00, 0x00, 0x12, 0x90,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x00, 0x49, 0xF0, 0x1A, 0xA7, 0xC0, 0x00, 0x00, 0x00, 0x18, 0xF4,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x00, 0x5E, 0xCC, 0x1A, 0xA7, 0xE0, 0x00, 0x00, 0x00, 0x1D, 0x38,
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x00, 0x26, 0x70, 0x1A, 0xA8, 0x00, 0x00, 0x00, 0x00, 0x0B, 0xE8,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xA8, 0x10, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xAA, 0x98, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xAD, 0x20, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xAF, 0xA8, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xB2, 0x30, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xB4, 0xB8, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xB7, 0x40, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xB9, 0xC8, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xBC, 0x50, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xBE, 0xD8, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xC1, 0x60, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xC3, 0xE8, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xC6, 0x70, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xC8, 0xF8, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xCB, 0x80, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xCE, 0x08, 0x00, 0x00, 0x02, 0x82, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x82, 0x40, 0x1A, 0xD0, 0x90, 0x00, 0x00, 0x02, 0x82, 0x40,
};

u8 lbl_3_data_F918[32] = {
    0x05, 0x00, 0x03, 0x04, 0x05, 0x06, 0x00, 0x00, 0x04, 0x00, 0x04, 0x05, 0x06, 0x00, 0x00, 0x00,
    0x07, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x06, 0x00, 0x01, 0x02, 0x04, 0x05, 0x06, 0x00,
};
