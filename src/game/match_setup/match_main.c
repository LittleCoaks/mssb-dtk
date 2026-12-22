#define SQRT2_LINKAGE static
#include "game/match_setup/match_main.h"
#include "game/match_setup/match_flow.h"
#include "game/match_setup/match_end.h"
#include "game/challenge/scout_state.h"
#include "mem.h"
#include "Dolphin/rand.h"
#include "game/replay/replay_inputs.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/animation/animation_dispatch.h"
#include "game/animation/scene_effects.h"
#include "game/ball/ball_physics.h"
#include "game/baserunning/play_result_tracking.h"
#include "game/baserunning/runner.h"
#include "game/batting/at_bat_results.h"
#include "game/batting/batter.h"
#include "game/camera/camera.h"
#include "game/fielding/fielder.h"
#include "game/match_setup/ai_defaults.h"
#include "game/match_setup/controller_input.h"
#include "game/replay/replay_state.h"
#include "game/stats/result_stats.h"
#include "game/match_setup/roster_init.h"
#include "game/stats/stat_tracking.h"
#include "game/match_setup/transition_init.h"
#include "game/match_setup/versus_screens.h"
#include "game/math/game_math.h"
#include "game/pitching/pitcher.h"
#include "game/pitching/pitcher_stamina.h"
#include "game/sound/m_sound.h"
#include "game/stadium/stadium_framework.h"
#include "musyx/musyx.h"
#include "main/effects/hand_foot_effects.h"
#include "main/challenge/challenge_progress.h"
#include "main/model/File_0x8001e460.h"
#include "main/model/File_0x8001f228.h"
#include "main/ui/File_0x800204cc.h"
#include "main/ui/File_0x80035838.h"
#include "main/sound/File_0x80062a50.h"
#include "main/file/dvd_cancel.h"
#include "main/system/scene_task_list.h"
#include "main/ui/File_0x800203e0.h"
#include "main/model/File_0x80014d4c.h"
#include "main/model/File_0x80014e50.h"
#include "main/model/File_0x80014f40.h"
#include "game/match_setup/pause_menu.h"
#define REP_HEADER_DATA_FN getRepHeaderData_matchMain
#include "header_rep_data.h"
#include "game/stadium/stadium_draw.h"
#include "HugeAnimStruct.h"

extern u8 lbl_80366158[0x30];
extern SimulationControl g_SimulationControl;
extern u8 highLevelSimulationFlag[4];
extern u8 animRelated[0x124];
u8 lbl_3_common_bss_134C4[0x284];
void* lbl_3_common_bss_1323C[1];

extern void unkPauseSimulationCheck(void);
extern void soundBank_unloadMinigamePlayers(void);
extern void sound_stopAllForExit(void);
extern void unregisterMatchHudObjects(void);
extern void toyFieldInit(void);
extern void minigames_init(void);
extern void clearScoutState(void);
extern void practice_postGraphicsUpdate(void);
extern void fn_3_59C2C(void);
extern void fn_3_59F40(void);
extern void fn_3_5A28C(void);
extern void UpdateRandomInts(void);
extern void practiceSimulation(void);
extern void toyfieldSimulation(void);
extern void minigameSimulation(void);
extern void graphicsFunction_minigames(void);

// .text:0x0005B0C4 size:0x15C mapped:0x8069A158
void gameSimulationFunction(void) {
    g_d_GameSettings.FrameCountWhileNotAtMainMenu++;
    lbl_80366158[0x28] = 0;
    lbl_80366158[0x28] = 0;
    unkPauseSimulationCheck();
    if (g_SimulationControl.holdInd != 0) {
        if (g_SimulationControl.holdFrames == 0) {
            g_SimulationControl.holdInd = 0;
        } else {
            g_SimulationControl.holdFrames--;
            highLevelSimulationFlag[0] = 1;
            goto graphics;
        }
    }
    if (g_GameLogic.PauseSimulationFrameCount != 0) {
        g_GameLogic.PauseSimulationFrameCount--;
        if (g_GameLogic.PauseSimulationFrameCount != 0) {
            lbl_80366158[0x28] = 1;
        } else {
            lbl_80366158[0x28] = 0;
        }
    }
    if (lbl_80366158[0x28] == 0) {
        FrameCountOfEntireGame.frameCount++;
        simulate1FrameOfTheGame();
    }
graphics:
    if (g_d_GameSettings.minigamesEnabled) {
        graphicsFunction_minigames();
    } else {
        graphicsFunction_nonMiniGame();
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            practice_postGraphicsUpdate();
        }
    }
    cameraControl();
    soundControl();
    FrameCountOfEntireGame.ballRandomInt1 = g_Ball.StaticRandomInt1;
    FrameCountOfEntireGame.ballRandomInt2 = g_Ball.StaticRandomInt2;
    FrameCountOfEntireGame._04++;
}

// .text:0x0005AE9C size:0x228 mapped:0x80699F30
void transferSomeValuesOnMatchLoad(void) {
    changeScene(SCENE_TRANSITION_RANDOM_OUT, 0);
    g_GameLogic.framesOfExitingToMenu = 0;
    g_SimulationControl.loadStep = 0;
    g_SimulationControl.demoExitLoadCancelled = 0;
    hugeAnimStruct._307E = 0;
    g_d_GameSettings.minigamesEnabled = 0;
    g_d_GameSettings._13 = 0;
    g_d_GameSettings.someChallengeModeFlag = 0;
    hugeAnimStruct._307A = 0;
    hugeAnimStruct.actorTables[3] = NULL;
    hugeAnimStruct._307C = 0;
    hugeAnimStruct._307D = 0;
    animRelated[0xA4] = 0;
    g_d_GameSettings._55 = 0;
    g_d_GameSettings.challengeMinigame_baseCoinsEarned = 0;
    g_d_GameSettings.bJMatchRelated = 0;
    hugeAnimStruct.loadSlots[0].index = -1;
    hugeAnimStruct.loadSlots[1].index = -1;
    hugeAnimStruct.loadSlots[2].index = -1;
    g_GameLogic.teamPort[0] = g_d_GameSettings.PlayerPorts[0];
    g_GameLogic.teamPort[1] = g_d_GameSettings.PlayerPorts[1] % 4;
    g_GameLogic.logo[0].ID = Static_Stats_Tables.teamName[g_d_GameSettings.home_AwaySetting];
    g_GameLogic.logo[1].ID = Static_Stats_Tables.teamName[g_d_GameSettings.home_AwaySetting ^ 1];
    g_GameLogic.logo[0].variationID = g_GameLogic.logo[0].ID % 4;
    g_GameLogic.logo[1].variationID = g_GameLogic.logo[1].ID % 4;
    g_GameLogic.logo[0].captain = g_GameLogic.logo[0].ID / 4;
    g_GameLogic.logo[1].captain = g_GameLogic.logo[1].ID / 4;
    g_Scores.mercyThreshold = inningSetting.runsNeededForMercy;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD ||
        g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        g_d_GameSettings.minigamesEnabled = 1;
    }
    memset(&g_Minigame, 0, sizeof(g_Minigame));
    g_Minigame.GameMode_MiniGame = 0;
    sndVolume(0x7F, 0xA, 0xFF);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD ||
        g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        HUGE_ANIM_FLAG(0x2D7D) = 0;
        animRelated[0xD7] = 0;
        currentDrawingItem->func = fn_3_59F40;
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        currentDrawingItem->func = fn_3_59C2C;
    } else {
        currentDrawingItem->func = fn_3_5A28C;
    }
}

// .text:0x0005AE0C size:0x90 mapped:0x80699EA0
void initMatchAndStartSimulation(void) {
    resetInputTrackers();
    g_SimulationControl.demoExitInd = 0;
    g_SimulationControl._07 = 0;
    gameInitRelated();
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        toyFieldInit();
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        minigames_init();
    }
    g_Minigame._19AB = 0;
    fn_3_6C150();
    sound_initMatchSound();
    currentDrawingItem->func = gameSimulationFunction;
}

// .text:0x0005ACA0 size:0x16C mapped:0x80699D34
void simulate1FrameOfTheGame(void) {
    if (g_GameLogic.framesOfExitingToMenu != 0) {
        exitToMenuControl();
        return;
    }
    if (g_GameLogic.framesInGameStatus < 0xFFFE) {
        g_GameLogic.framesInGameStatus++;
    } else {
        g_GameLogic.framesInGameStatus = 0xFFFF;
    }
    if (g_GameLogic.framesInGameStatus_copy < 0xFFFE) {
        g_GameLogic.framesInGameStatus_copy++;
    } else {
        g_GameLogic.framesInGameStatus_copy = 0xFFFF;
    }
    UpdateRandomInts();
    UpdateControllerInputs();
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD &&
        g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES) {
        ReplayRelatedCopying_storeDataBeforePlay();
    }
    updateGameStateFromAnimations();
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        practiceSimulation();
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        toyfieldSimulation();
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        minigameSimulation();
    } else if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_NONE) {
        baseballMatchSimulation();
    }
    if (g_d_GameSettings.minigamesEnabled) {
        minigameAnimations();
    } else {
        matchAnimations();
    }
    spriteAnimations();
    if (hugeAnimStruct._3088 != 0) {
        hazardSimulationRelated();
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO && lbl_80366158[0x2A] == 0) {
        lbl_80366158[0x2A] = 1;
    }
}

// .text:0x0005A87C size:0x424 mapped:0x80699910
void gameInitRelated(void) {
    int home;
    u32 mode;
    int i;

    lbl_80366158[0x28] = 0;
    FrameCountOfEntireGame.frameCount = 0;
    FrameCountOfEntireGame._04 = 0;
    g_SimulationControl.randomCounter = g_d_GameSettings.FrameCountWhileNotAtMainMenu;
    g_SimulationControl.holdInd = 0;
    g_SimulationControl.holdFrames = 4;
    g_d_GameSettings.humanTeamNumber = 0;
    g_GameLogic.gameStatusStep = 0;
    g_GameLogic.EventTriggers_EndOfGame = 0;
    g_GameLogic.exitingToMenu = 0;
    g_GameLogic.sceneID = SCENE_ID_0;
    g_GameLogic.EventTriggers_GameHasStarted = 0;
    g_GameLogic._124 = 0;
    g_GameLogic.playersResetPending = 1;
    g_GameLogic.playersJustReset = 1;
    g_GameLogic.winType = WIN_TYPE_0;
    g_GameLogic.pausesThisHalfInning[0] = 0;
    g_GameLogic.pausesThisHalfInning[1] = 0;
    g_GameLogic.pausesThisAtBat[0] = 0;
    g_GameLogic.pausesThisAtBat[1] = 0;
    g_GameLogic.framesInAtBatScene = -1;
    g_GameLogic.framesInLiveBallScene = -1;
    g_GameLogic.playOverFadeOutStarted = -1;
    g_GameLogic.PauseSimulationFrameCount = 0;
    g_Practice.practiceLevel = 0;
    lbl_3_common_bss_1323C[0] = lbl_3_common_bss_134C4;
    g_GameLogic.secondaryGameMode = SECONDARY_GAME_MODE_NONE;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        g_GameLogic.secondaryGameMode = SECONDARY_GAME_MODE_LOAD_PRACTICE_SCREEN;
    }
    fn_3_1CCC8();
    mode = g_d_GameSettings.GameModeSelected;
    g_Scores.inningLimit = inningSetting.inningCount;
    g_Scores.maxNumberOfExtraInnings = inningSetting.inningCount + 3;
    if (mode == GAME_TYPE_DEMO) {
        g_Scores.maxNumberOfExtraInnings = 5;
        g_Scores.inningLimit = 5;
    }
    for (i = 0; i < TEAMS_PER_GAME; i++) {
        g_GameLogic.teamIsCPU[i] = 0;
        g_GameLogic.pitcherAIInd[i] = 0;
        g_GameLogic.batterAIInd[i] = 0;
        g_GameLogic.teamAIInd[i] = 0;
        g_GameLogic.autoFielding[i] = 0;
        g_GameLogic.autoRunningInd[i] = 0;
    }
    home = g_d_GameSettings.home_AwaySetting;
    g_GameLogic.AIDifficulty0Special3Weak[0] = inningSetting.aiDifficulty;
    g_GameLogic.AIDifficulty0Special3Weak[1] = inningSetting.aiDifficulty;
    configureTeamsForGame_Unused(0, home, g_d_GameSettings.maybeHomeAway[g_d_GameSettings.home_AwaySetting],
                                 g_d_GameSettings.maybeHomeAway[g_d_GameSettings.home_AwaySetting ^ 1]);
    if (mode == GAME_TYPE_PRACTICE) {
        g_GameLogic.AIDifficulty0Special3Weak[home] = 1;
        g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamInd ^ 1] = 1;
    } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
        g_GameLogic.teamIsCPU[1] = 1;
        g_GameLogic.pitcherAIInd[home ^ 1] = 1;
        g_GameLogic.batterAIInd[g_GameLogic.homeTeamInd ^ 1] = 1;
        scoutState.humanTeam = 0;
        g_GameLogic.teamAIInd[g_GameLogic.homeTeamInd ^ 1] = 1;
        g_GameLogic.autoFielding[g_GameLogic.homeTeamInd ^ 1] = 1;
        g_GameLogic.autoRunningInd[g_GameLogic.homeTeamInd ^ 1] = 1;
        g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamInd] = 1;
    } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_CPU_VS_1_PLAYER) {
        g_GameLogic.teamIsCPU[0] = 1;
        g_GameLogic.pitcherAIInd[home] = 1;
        g_GameLogic.batterAIInd[g_GameLogic.homeTeamInd] = 1;
        scoutState.humanTeam = 1;
        g_GameLogic.teamAIInd[g_GameLogic.homeTeamInd] = 1;
        g_GameLogic.autoFielding[g_GameLogic.homeTeamInd] = 1;
        g_GameLogic.autoRunningInd[g_GameLogic.homeTeamInd] = 1;
        g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamInd ^ 1] = 1;
    } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_CPU_VS_CPU) {
        g_GameLogic.teamIsCPU[1] = 1;
        g_GameLogic.teamIsCPU[0] = 1;
        g_GameLogic.pitcherAIInd[1] = 1;
        g_GameLogic.pitcherAIInd[0] = 1;
        g_GameLogic.batterAIInd[1] = 1;
        g_GameLogic.batterAIInd[0] = 1;
        g_GameLogic.teamAIInd[1] = 1;
        g_GameLogic.teamAIInd[0] = 1;
        g_GameLogic.autoFielding[1] = 1;
        g_GameLogic.autoFielding[0] = 1;
        g_GameLogic.autoRunningInd[1] = 1;
        g_GameLogic.autoRunningInd[0] = 1;
    } else {
        g_GameLogic.AIDifficulty0Special3Weak[0] = 1;
        g_GameLogic.AIDifficulty0Special3Weak[1] = 1;
    }
    for (i = 0; i < TEAMS_PER_GAME; i++) {
        if (g_GameLogic.teamIsCPU[i] == 0) {
            if (inningSetting.controlOptions[g_GameLogic.teamPort[i]]._0 != 0) {
                g_GameLogic.batterAIInd[g_GameLogic.homeTeamInd ^ i] = 1;
            }
            if (inningSetting.controlOptions[g_GameLogic.teamPort[i]]._1 != 0) {
                g_GameLogic.pitcherAIInd[g_GameLogic.homeTeamInd ^ i] = 1;
            }
            if (inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoRunning != 0) {
                g_GameLogic.autoRunningInd[g_GameLogic.homeTeamInd ^ i] = 1;
            }
            if (inningSetting.controlOptions[g_GameLogic.teamPort[i]].autoFielding != 0) {
                g_GameLogic.teamAIInd[g_GameLogic.homeTeamInd ^ i] = 1;
                g_GameLogic.autoFielding[g_GameLogic.homeTeamInd ^ i] = 1;
            }
        }
    }
    clearScoutState();
    initializeGame();
}

// .text:0x0005A6FC size:0x180 mapped:0x80699790
void exitToMenuControl(void) {
    switch (g_GameLogic.framesOfExitingToMenu) {
    case 1:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_d_GameSettings.bJMatchInd == 1) {
            g_d_GameSettings.home_AwaySetting ^= 1;
        }
        pauseAnimations();
        animRelated[0x96] = 1;
        if (g_d_GameSettings.minigamesEnabled) {
            soundBank_unloadMinigamePlayers();
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
                cleanupMinigameResources();
            }
        } else {
            cleanupMinigameResources();
        }
        setNullPtrForStadiumObjs();
        contactWord_removeSceneElement();
        unregisterMatchHudObjects();
        resetGameStadiumStateOnExit();
        sound_resetVolume();
        transitionToReplay();
        g_GameLogic.framesOfExitingToMenu++;
        g_d_GameSettings._55 = 1;
        break;
    case 2:
        g_GameLogic.framesOfExitingToMenu++;
        break;
    case 0x1D:
        sound_stopAllForExit();
        g_GameLogic.framesOfExitingToMenu++;
        break;
    case 0x1E:
        if (g_GameLogic.exitingToMenu != 0) {
            lbl_80366158[0x1C] = 2;
        } else {
            lbl_80366158[0x1C] = 1;
        }
        g_d_GameSettings.minigamesEnabled = 0;
        break;
    default:
        g_GameLogic.framesOfExitingToMenu++;
        break;
    }
}

// .text:0x0005A6D4 size:0x28 mapped:0x80699768
void SetGameStatus(int status) {
    g_GameLogic.gameStatus_prev = g_GameLogic.gameStatus;
    g_GameLogic.framesInGameStatus = 0;
    g_GameLogic.gameStatus = status;
    g_GameLogic.framesInGameStatus_copy = 0;
    g_GameLogic.gameStatusStep = 0;
}

// .text:0x0005A6A0 size:0x34 mapped:0x80699734
void configureTeamsForGame_Unused(int arg0, int arg1, int arg2, int arg3) {
    g_GameLogic.battingTeamIsHome = arg0;
    g_GameLogic.fieldingTeamIsHome = arg0 ^ 1;
    g_GameLogic.homeTeamInd = arg1;
    g_GameLogic.teamBatting = arg1 ^ arg0;
    g_GameLogic.teamFielding = g_GameLogic.teamBatting ^ 1;
    g_GameLogic._1C[0] = arg2;
    g_GameLogic._1C[1] = arg3;
}

// .text:0x0005A684 size:0x1C mapped:0x80699718
void resetCount(void) {
    g_BallsStrikesOuts.strikes = 0;
    g_BallsStrikesOuts.balls = 0;
    g_BallsStrikesOuts.outs = 0;
    g_BallsStrikesOuts.forcedOutToEndInningInd = 0;
}
