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
#include "main/model/File_0x8001c588.h"
#include "main/ui/File_0x800203e0.h"
#include "main/frontend/File_0x8004cc18.h"
#include "main/ui/File_0x80035838.h"
#include "game/batting/batter.h"
#include "musyx/musyx.h"
#include "main/ui/File_0x800204cc.h"
#define REP_HEADER_DATA_FN getRepHeaderData_pauseMenu
#include "header_rep_data.h"
#include "HugeAnimStruct.h"
#include "main/file/assets.h"

extern struct {
    /* 0x0000 */ controllerInputStruct playerInputs[4];
    /* 0x0018 */ u8 _0018[0xCF42 - 0x18];
    /* 0xCF42 */ u8 onMainPauseMenu;
    /* 0xCF43 */ u8 _CF43[0xCFA2 - 0xCF43];
    /* 0xCFA2 */ E(u8, TEAM_MENU_TYPE) teamMenuType[4];
} g_TeamManagement;

// Common .bss owned by this TU (0x34C90-0x34EF4): the pause menu is the main
// user of the block, between m_sound.c's commons and g_Practice's.
PauseControl pauseControl;

extern u8 animRelated[0x124];
extern u8 highLevelSimulationFlag[4];
extern s8 lineUpInfoStruct[2][9][4];
extern u8 CommonUIFiles_pauseMenu[0x3E0];
extern u8 menuFxVolumes[];
extern u8 lbl_3_data_F918[];
extern u8 challengeTransitionPortraitIDs[];
extern u8 lbl_8037169C[];
void fn_3_AE900(void);
void fn_3_ADEDC(void);
void exitMenu_resetFrame(void);
void initFielders(void);
void setPitcherStatsToInMemPitcher(int arg0);
void fn_80035B50(int arg0);
extern CharacterStats inMemRoster[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
extern void QueueTextToDisplay(int code, int arg1);
extern void camScript_stop(void);
extern void camScript_releaseFov(void);

void loadPauseMenu(void);
void fn_3_AE334(void);
void pauseMenu_resumeAfterLineupChange(void);
void positionSwap(void);
void controlOptionsMenu(void);
void positionSwapScreenInputs(void);
BOOL championshipScreenGraphics(void);
void fn_3_AEC50(void);

// Applies each human team's auto-run and auto-fielding options to the game logic.
static inline void pauseMenu_applyTeamControlOptions(int i) {
    if (g_GameLogic.teamIsCPU[i] == FALSE) {
        if (inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoRunning != FALSE) {
            g_GameLogic.autoRunningInd[g_GameLogic.homeTeamInd ^ i] = TRUE;
        } else {
            g_GameLogic.autoRunningInd[g_GameLogic.homeTeamInd ^ i] = FALSE;
        }
        if (inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoFielding != FALSE) {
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
    sndFXStartEx(sfx, menuFxVolumes[tableIndex], 0x3F, 0);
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

void pauseMenu_setScreen(int arg0) {
    pauseControl._1D1 = arg0;
    pauseControl.state = 0;
    pauseControl.counter = 0;
    pauseControl._00E = 0;
    pauseControl._010 = 0;
}

BOOL pauseMenu_simulateButton(int arg0) {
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
               (g_Controls[g_GameLogic.teamPort[g_GameLogic.teamFielding]].newButtonInput & INPUT_BUTTON_START))
    {
        pauseControl._1D8 = 0;
    } else if (g_GameLogic.teamIsCPU[g_GameLogic.teamBatting] == 0 &&
               (g_Controls[g_GameLogic.teamPort[g_GameLogic.teamBatting]].newButtonInput & INPUT_BUTTON_START))
    {
        pauseControl._1D8 = 1;
    } else {
        return;
    }
    pauseControl.isPaused = TRUE;
    pauseMenu_setScreen(0);
    QueueTextToDisplay(0xE, 0);
    sound_crowd_EffectsStruct.musicFadeState = TRUE;
    sound_crowd_EffectsStruct.musicFadeFrames = 0x3B;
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

void pauseMenu_update(void) {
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
        pauseControl._004[0] = g_Controls[g_GameLogic.teamPort[pauseControl.port]].buttonInput;
        pauseControl._004[1] = g_Controls[g_GameLogic.teamPort[pauseControl.port]].newButtonInput;
        pauseControl._004[2] = g_Controls[g_GameLogic.teamPort[pauseControl.port]].repeatButtonInput;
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
        pauseMenu_resumeAfterLineupChange();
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
        pauseMenu_resumeMatch();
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
void pauseMenu_loadChangedPitcherAndCatcher(void) {
    if (pauseControl.pendingPitcher >= 0) {
        if (pauseControl.loadedPitcher == pauseControl.pendingPitcher) {
            pauseControl.pendingPitcher = -1;
        } else if (pauseControl.loadingPitcher < 0) {
            pauseControl.loadingPitcher = pauseControl.pendingPitcher;
            animRelated[0x9C] = 0;
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0] =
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
            if (g_GameLogic.pausesThisHalfInning[g_GameLogic.teamFielding] < 0xFE) {
                g_GameLogic.pausesThisHalfInning[g_GameLogic.teamFielding]++;
            } else {
                g_GameLogic.pausesThisHalfInning[g_GameLogic.teamFielding] = 0xFF;
            }
            if (g_GameLogic.pausesThisAtBat[g_GameLogic.teamFielding] < 0xFE) {
                g_GameLogic.pausesThisAtBat[g_GameLogic.teamFielding]++;
            } else {
                g_GameLogic.pausesThisAtBat[g_GameLogic.teamFielding] = 0xFF;
            }
        } else {
            pauseControl.port = g_GameLogic.teamBatting;
            if (g_GameLogic.pausesThisHalfInning[g_GameLogic.teamBatting] < 0xFE) {
                g_GameLogic.pausesThisHalfInning[g_GameLogic.teamBatting]++;
            } else {
                g_GameLogic.pausesThisHalfInning[g_GameLogic.teamBatting] = 0xFF;
            }
            if (g_GameLogic.pausesThisAtBat[g_GameLogic.teamBatting] < 0xFE) {
                g_GameLogic.pausesThisAtBat[g_GameLogic.teamBatting]++;
            } else {
                g_GameLogic.pausesThisAtBat[g_GameLogic.teamBatting] = 0xFF;
            }
        }

        pauseMenu_initPitcherCatcherSlots();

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

void pauseMenu_initPitcherCatcherSlots(void) {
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
        if (sound_crowd_EffectsStruct.musicFadeState != FALSE) {
            sound_crowd_EffectsStruct.musicFadeState = 2;
            sound_crowd_EffectsStruct.musicFadeFrames = 0x78;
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
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            sound_crowd_EffectsStruct.musicFadeState = 1;
            sound_crowd_EffectsStruct.musicFadeFrames = 5;
        }
        if (lbl_8037169C[0x13] != FALSE) {
            pauseControl.state = 4;
        }
        break;
    case 4:
        switch (lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 9]) {
        case 0:
            pauseMenu_setScreen(0xA);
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
            pauseMenu_setScreen(0xB);
            break;
        case 5:
            pauseControl._220 = 0;
            pauseMenu_setScreen(0xD);
            break;
        case 4:
            pauseMenu_setScreen(0xC);
            break;
        case 1:
            pauseMenu_setScreen(0xE);
            break;
        case 2:
            pauseMenu_setScreen(0xF);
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
                    challenge_setTransitionScreenCharacterPortrait(SCENE_TRANSITION_PORTRAIT_OUT, challengeTransitionPortraitIDs[g_Challenge.captain]);
                } else {
                    challenge_setTransitionScreenCharacterPortrait(SCENE_TRANSITION_PORTRAIT_OUT, challengeTransitionPortraitIDs[g_Challenge.opponentCaptain]);
                }
            } else {
                changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
            }
        }
        if (lbl_8037169C[0x13] != FALSE) {
            g_GameLogic.framesOfExitingToMenu = TRUE;
            pauseControl._1D9 = 2;
            g_d_GameSettings._13 = TRUE;
            fn_80035B50(0x13);
            messageBox_forceClosed();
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
            exitMenu_resetFrame();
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

void pauseMenu_resumeMatch(void) {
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
    camScript_stop();
    camScript_releaseFov();
    hugeAnimStruct._307E = TRUE;
    g_GameLogic.playersResetPending = TRUE;
    changeScene(SCENE_TRANSITION_FADE_IN, 6);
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
        if (sound_crowd_EffectsStruct.musicFadeState != FALSE) {
            sound_crowd_EffectsStruct.musicFadeState = 2;
            sound_crowd_EffectsStruct.musicFadeFrames = 0x78;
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
            changeScene(SCENE_TRANSITION_FADE_OUT, 6);
            sound_crowd_EffectsStruct.musicFadeState = 1;
            sound_crowd_EffectsStruct.musicFadeFrames = 5;
        }
        if (lbl_8037169C[0x13] != FALSE) {
            pauseControl.state = 4;
        }
        break;
    case 4:
        switch (lbl_3_data_F918[(flag << 4) + pauseControl.cursor + 1]) {
        case 0:
            pauseMenu_setScreen(3);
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
            pauseMenu_setScreen(4);
            break;
        case 5:
            pauseControl._220 = TRUE;
            pauseMenu_setScreen(6);
            break;
        case 4:
            pauseMenu_setScreen(5);
            break;
        case 1:
            pauseMenu_setScreen(7);
            break;
        case 2:
            pauseMenu_setScreen(8);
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
                    challenge_setTransitionScreenCharacterPortrait(SCENE_TRANSITION_PORTRAIT_OUT, challengeTransitionPortraitIDs[g_Challenge.captain]);
                } else {
                    challenge_setTransitionScreenCharacterPortrait(SCENE_TRANSITION_PORTRAIT_OUT, challengeTransitionPortraitIDs[g_Challenge.opponentCaptain]);
                }
            } else {
                changeScene(SCENE_TRANSITION_RANDOM_OUT, 6);
            }
        }
        if (lbl_8037169C[0x13] != FALSE) {
            g_GameLogic.framesOfExitingToMenu = TRUE;
            pauseControl._1D9 = 2;
            g_d_GameSettings._13 = TRUE;
            fn_80035B50(0x13);
            messageBox_forceClosed();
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
            exitMenu_resetFrame();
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

void pauseMenu_resumeAfterLineupChange(void) {
    int i;

    if (pauseControl.state == 0) {
        fn_80035B50(0x13);
        pauseMenu_applyFieldingPositions();
        animRelated[0x9B] = 0;
        pauseControl.state = pauseControl.state + 1;
    } else if (pauseControl.state == 1) {
        if (pauseControl.lineupChanged == FALSE) {
            pauseControl.state = pauseControl.state + 1;
        } else if (championshipScreenGraphics() != FALSE) {
            pauseControl.state = pauseControl.state + 1;
        }
    } else if (pauseControl.state == 2) {
        pauseMenu_loadChangedPitcherAndCatcher();
        if (pauseControl.pendingPitcher >= 0 || pauseControl.loadingPitcher >= 0 ||
            pauseControl.pendingCatcher >= 0 || pauseControl.loadingCatcher >= 0) {
            return;
        }
        pauseControl.state++;
    } else {
        resetPitcherValuesBetweenBatters(TRUE);
        setBatterContactConstants();
        camScript_stop();
        camScript_releaseFov();
        hugeAnimStruct._307E = TRUE;
        g_GameLogic.playersResetPending = TRUE;
        for (i = 0; i < TEAMS_PER_GAME; i++) {
            pauseMenu_applyTeamControlOptions(i);
        }
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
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
                pauseMenu_setScreen(9);
            } else {
                pauseMenu_setScreen(2);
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
                g_TeamManagement.playerInputs[i].currentHeldInput = g_Controls[g_GameLogic.teamPort[pauseControl.port]].buttonInput;
                g_TeamManagement.playerInputs[i].newInput = g_Controls[g_GameLogic.teamPort[pauseControl.port]].newButtonInput;
                g_TeamManagement.playerInputs[i].processedInput = g_Controls[g_GameLogic.teamPort[pauseControl.port]].repeatButtonInput;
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
void pauseMenu_applyFieldingPositions(void) {
    int pitcherId;
    int i;
    int j;

    pitcherId = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0];
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        for (j = 1; j <= PLAYERS_PER_TEAM; j++) {
            if (i == g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][j][0]) {
                if (g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][j][1] !=
                    pauseControl.fieldingPositions[i]) {
                    pauseControl.lineupChanged = TRUE;
                }
                g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][j][1] =
                    pauseControl.fieldingPositions[i];
                if (pauseControl.fieldingPositions[i] == FIELDING_POSITION_PITCHER) {
                    g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0] = i;
                    if (pitcherId !=
                        g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0]) {
                        g_GameLogic.playOverInd = TRUE;
                    }
                }
            }
        }
    }
    initFielders();
    setPitcherStatsToInMemPitcher(g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.fieldingTeamIsHome][0][0]);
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
            pauseMenu_setScreen(2);
        } else {
            pauseMenu_setScreen(9);
        }
        break;
    }
}

// Toggles one of the per-team control options from the directional input on a side's menu row.
void controlOptionsMenu(void) {
    int i;
    InputStruct* input;

    for (i = 0; i < 2; i++) {
        input = &g_Controls[g_GameLogic.teamPort[i]];
        if (g_GameLogic.teamIsCPU[i] != 0) {
            continue;
        }
        if (input->newButtonInput & INPUT_BUTTON_A) {
            if (pauseControl._23F[i] == 0) {
                pauseMenu_playSound(0x1B8, 1);
                pauseControl.state = 4;
            }
        } else if (input->repeatButtonInput & INPUT_BUTTON_UP) {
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
        } else if (input->repeatButtonInput & INPUT_BUTTON_DOWN) {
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
        } else if (input->repeatButtonInput & INPUT_BUTTON_RIGHT) {
            if (pauseControl._23F[i] == 0) {
                continue;
            }
            switch (pauseControl._23F[i]) {
            case 1:
                if (!inningSetting.controlOptions[g_GameLogic.teamPort[i]].easyBatting) {
                    inningSetting.controlOptions[g_GameLogic.teamPort[i]].easyBatting = TRUE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 2:
                if (!inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoFielding) {
                    inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoFielding = TRUE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 3:
                if (!inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoRunning) {
                    inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoRunning = TRUE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 4:
                if (inningSetting.controlOptions[g_GameLogic.teamPort[i]].dropSpot == TRUE) {
                    inningSetting.controlOptions[g_GameLogic.teamPort[i]].dropSpot = FALSE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            }
        } else if (input->repeatButtonInput & INPUT_BUTTON_LEFT) {
            if (pauseControl._23F[i] == 0) {
                continue;
            }
            switch (pauseControl._23F[i]) {
            case 1:
                if (inningSetting.controlOptions[g_GameLogic.teamPort[i]].easyBatting) {
                    inningSetting.controlOptions[g_GameLogic.teamPort[i]].easyBatting = FALSE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 2:
                if (inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoFielding) {
                    inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoFielding = FALSE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 3:
                if (inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoRunning) {
                    inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoRunning = FALSE;
                    pauseMenu_playSound(0x1B7, 0);
                }
                break;
            case 4:
                if (!inningSetting.controlOptions[g_GameLogic.teamPort[i]].dropSpot) {
                    inningSetting.controlOptions[g_GameLogic.teamPort[i]].dropSpot = TRUE;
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
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        if (pauseControl._12 > 0x14) {
            pauseControl.state = 4;
        }
        break;
    case 4:
        howToPlay_handleInput();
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
                pauseMenu_setScreen(2);
            } else {
                pauseMenu_setScreen(9);
            }
        }
        break;
    }
}

void howToPlay_handleInput(void) {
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
    ASSET_BYTES(ASSET_TEX_IN_GAME_HUD_TEXT_COUNTS_TEAM_NAMES_RESULTS),
    ASSET_BYTES(ASSET_TEX_HUD_FRAMES),
    ASSET_BYTES(ASSET_TEX_CONTROLS_SCREEN),
    ASSET_BYTES(ASSET_TEX_RESULTS_AND_RANKING_SCREENS),
    ASSET_BYTES(ASSET_TEX_PLAY_CALL_TEXT_DOUBLE_LIGHTNING),
    ASSET_BYTES(ASSET_TEX_MENU_BARS_AND_CURSORS),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_BATTING_MARIO),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_PITCHING_BOWSER),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_3),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_4),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_5),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_6),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_7),
    ASSET_BYTES(ASSET_TEX_HELP_SCREENS_8),
    ASSET_BYTES(ASSET_TEX_PRACTICE_ICONS_BALL_BAT_GOOD_JOB),
    ASSET_BYTES(ASSET_TEX_TEXT_GLYPH_SHEETS),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_ALL_CAPTAINS),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_MARIO),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_LUIGI),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_PEACH),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_DAISY),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_YOSHI),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_BIRDO),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_WARIO),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_WALUIGI),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_DONKEY_KONG),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_DIDDY_KONG),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_BOWSER),
    ASSET_BYTES(ASSET_TEX_TEAM_NAME_LOGOS_BOWSER_JR),
    ASSET_BYTES(ASSET_TEX_HELP_TEXT_PAGES),
    ASSET_BYTES(ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS),
    ASSET_BYTES(ASSET_TEX_RECORDS_BOOK),
    ASSET_BYTES(ASSET_STADIUM_PREVIEWS),
    ASSET_BYTES(ASSET_TEX_OPTIONS_SCREEN_TEXT),
    ASSET_BYTES(ASSET_TEX_TITLE_SCREEN_LOGO_AND_ARTWORK),
    ASSET_BYTES(ASSET_TEX_TITLE_SCREEN_MARIO_AND_DK_ARTWORK),
    ASSET_BYTES(ASSET_TEX_MENU_SCREEN_BACKGROUNDS_TEAM_SETUP),
    ASSET_BYTES(ASSET_TEX_CHARACTER_PORTRAITS_DOTTED),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_1),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_2),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_3),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_4),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_5),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_6),
    ASSET_BYTES(ASSET_TEX_BLANK_TEXTURE_7),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_WELCOME_TO_MARIO_SUPERSTAR_BASEBALL),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_WHAT_S_A_STAR_CHANCE),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_STAR_CHANCE),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_WHAT_S_CHEMISTRY),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_WATCH_YOUR_STAMINA),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_THE_BLOCKS),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_WATCH_OUT_FOR_BARRELS),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_CAREFUL_WHEN_YOU_CROSS_THE_RIVER),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_A_KLAPTRAP),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_STAY_AWAY_FROM_CHAIN_CHOMPS),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_FORECAST_SANDSTORMS),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_TEAM_STARS_ARE_HIDDEN_IN_THE_SAND),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_PIRANHA_PLANT_INFESTATION),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_HIT_THE_BALL_ONTO_THE_STAR_PIRANHA_PLANT),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_THWOMPS_CAN_BE_A_PAIN),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_DON_T_GET_BURNT),
    ASSET_BYTES(ASSET_TEX_LOADING_TIP_AIM_FOR_THE_STAR_PANEL),
};

u8 lbl_3_data_F918[32] = {
    0x05, 0x00, 0x03, 0x04, 0x05, 0x06, 0x00, 0x00, 0x04, 0x00, 0x04, 0x05, 0x06, 0x00, 0x00, 0x00,
    0x07, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x06, 0x00, 0x01, 0x02, 0x04, 0x05, 0x06, 0x00,
};
