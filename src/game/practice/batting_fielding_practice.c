#define SQRT2_LINKAGE static
#include "game/practice/batting_fielding_practice.h"
#include "game/UnknownHomes_Game.h"
#include "game/match_setup/match_main.h"
#include "game/match_setup/match_flow.h"
#include "game/match_setup/roster_init.h"
#include "game/ball/ball_physics.h"
#include "game/match_setup/at_bat_setup.h"
#include "game/match_setup/match_loading.h"
#include "game/match_setup/transition_init.h"
#include "game/animation/animation_dispatch.h"
#include "game/fielding/fielder.h"
#include "game/baserunning/runner.h"
#include "game/batting/batter.h"
#include "game/pitching/pitcher.h"
#include "game/pitching/pitcher_stamina.h"
#include "game/practice/guided_practice.h"
#include "main/ui/File_0x800204cc.h"
#define REP_HEADER_DATA_FN getRepHeaderData_battingFieldingPractice
#include "header_rep_data.h"

#include "HugeAnimStruct.h"
#include "game/math/game_math.h"
#include "game/practice/practice_menu.h"
#include "game/practice/player_control_transition.h"
#include "game/match_setup/match_transitions.h"
#include "game/math/saturating_increment.h"
#include "game/hud/match_hud_state.h"
#include "main/system/video_rate.h"

// g_Practice.fieldingPlayStatus: whether a fielding practice play is pending, ended, or timed out.
typedef enum _FIELDING_PLAY_STATUS {
    FIELDING_PLAY_PENDING = 0,
    FIELDING_PLAY_ENDED = 1,
    FIELDING_PLAY_TIMED_OUT = 2,
} FIELDING_PLAY_STATUS;

// The batting goal of each guided batting level (g_Practice.practiceLevel), named by what counts toward it.
typedef enum _BATTING_PRACTICE_GOAL {
    BATTING_PRACTICE_GOAL_NON_BUNT = 0,
    BATTING_PRACTICE_GOAL_CHARGE_OR_MOONSHOT = 1,
    BATTING_PRACTICE_GOAL_BUNT = 2,
    BATTING_PRACTICE_GOAL_STAR_NO_MOONSHOT = 3,
} BATTING_PRACTICE_GOAL;

// Common .bss owned by this TU (0x34EF4-0x350E4): the first practice unit
// after pause_menu.c and the main reader there.
PracticeStruct g_Practice;

extern u8 highLevelSimulationFlag[4];

extern void releaseAnimObject(int index);

void fieldingPracticeControl(void) {
    switch (g_Practice.tutorialState) {
    case TUTORIAL_STATE_LOADING:
        fieldingPracticeSetup();
        break;
    case TUTORIAL_STATE_DEMONSTRATION:
        fieldingPracticeRunFrame();
        break;
    case TUTORIAL_STATE_HANDING_OVER:
        if (setUpPlayerTryingSkill() == 0) {
            fieldingPracticeRunFrame();
        } else {
            practiceStartGuidedMessage(g_Practice.practiceLevel + PRACTICE_TYPE_FIELDING * GUIDED_MESSAGE_SETS_PER_TYPE, 0);
            SetGameStatus(GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY);
        }
        break;
    case TUTORIAL_STATE_PLAYER_CONTROL:
        fieldingPracticeRunFrame();
        break;
    }
}

void fieldingPracticeResetTutorialState(void) {
    g_Practice._1DD = 0;
    g_Practice._1DE = 0;
    g_Practice._1DF = 0;
    g_Practice._1E0 = 0;
    g_Practice._1E2 = 0;
    g_Practice.unused_playCounts[0] = 0;
    setTutorialState(TUTORIAL_STATE_LOADING);
}

void fieldingPracticeSetup(void) {
    int i;

    switch (g_Practice.practiceState) {
    case PRACTICE_STATE_0:
        hugeAnimStruct._307D = 0;
        setPitcherStatsToInMemPitcher(0);
        running_resetRunners();
        i = 0;
        do {
            setFielderValues(i, i);
            i++;
        } while (i < PLAYERS_PER_TEAM);
        setInMemBatterConstants(0);
        initializeInMemRunner(0, 0);
        g_GameLogic.currentBatterPerTeam[0] = 1;
        g_GameLogic.currentBatterPerTeam[1] = 1;
        g_MatchHudState[MATCH_HUD_ACTOR_LOAD_STEP] = 0;
        g_MatchHudState[MATCH_HUD_PITCHER_LOAD_STEP] = 0;
        highLevelSimulationFlag[2] = 0;
        g_Practice.pitcherAIInd = TRUE;
        g_Practice.batterAIInd = 1;
        g_Practice.characterLoadStarted = FALSE;
        releaseAnimObject(ACTOR_SLOT_BATTER);
        updatePracticeTransitionState(PRACTICE_STATE_1);
        break;
    case PRACTICE_STATE_1:
        if (loadRunnerActors() != 0) {
            updatePracticeTransitionState(PRACTICE_STATE_2);
        }
        break;
    case PRACTICE_STATE_2:
        if (loadPitcherActor() != 0) {
            updatePracticeTransitionState(PRACTICE_STATE_3);
        }
        break;
    case PRACTICE_STATE_3:
        if (loadBatterActor() != 0) {
            updatePracticeTransitionState(PRACTICE_STATE_4);
        }
        break;
    case PRACTICE_STATE_4:
        if (practice_loadCharacterVoices() != 0) {
            updatePracticeTransitionState(PRACTICE_STATE_7);
        }
        break;
    case PRACTICE_STATE_5:
    case PRACTICE_STATE_6:
        break;
    case PRACTICE_STATE_7:
        practice_finishLoading();
        practice_resetInstructionState();
        g_Practice.commandList = practice_instructions_fieldingPtrs[g_Practice.practiceLevel];
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        SetGameStatus(GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY);
        setTutorialState(TUTORIAL_STATE_DEMONSTRATION);
        break;
    }
}

void fieldingPracticeRunFrame(void) {
    g_GameLogic.hudElementLoadingInd = 0;
    g_GameLogic.hudHiddenBetweenPlays = 0;
    SATURATING_INCREMENT(g_Ball.totalFramesAtPlay);
    if (g_Practice.completionMenuActive != 0) {
        practice_updateCompletionMenu();
        return;
    }
    if (practice_updateGuidedMessage() != 0) {
        return;
    }
    if (g_Practice.instructionNumber >= 0) {
        practice_giveAndDemonstrateInstructions();
        if (g_Practice.skipPracticeFrameInd != 0) {
            return;
        }
        if (g_Practice.tutorialState == TUTORIAL_STATE_HANDING_OVER) {
            return;
        }
    } else if (fieldingPracticeUpdateCompletion()) {
        return;
    }

    SATURATING_INCREMENT_U16(g_Practice.frames_sinceMovedToFromMenu);

    switch (g_GameLogic.gameStatus) {
    case GAME_STATUS_DEFAULT:
        fieldingPracticeBeginPlay();
        break;
    case GAME_STATUS_AT_BAT:
        fieldingPracticeAtBat();
        break;
    case GAME_STATUS_LIVE_BALL:
        fieldingPracticeLiveBall();
        break;
    case GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY:
        fieldingPracticePrepareNextPlay();
        break;
    default:
        break;
    }

    g_BallsStrikesOuts.strikes = 0;
    g_BallsStrikesOuts.balls = 0;
    g_BallsStrikesOuts.outs = 0;
}

BOOL fieldingPracticeUpdateCompletion(void) {
    if (g_Practice.pauseMenuLoading != 0) {
        return FALSE;
    }
    if (g_Practice.goalReachedInd == 0) {
        return FALSE;
    }
    if (g_HudEventQueue.currentEvent != HUD_BANNER_NONE) {
        return FALSE;
    }
    g_Practice.frames_sincePracticeCompleted++;
    if (g_Practice.frames_sincePracticeCompleted > 0x96) {
        if (g_Practice.levelCompleted[g_Practice.selectedPracticeType][g_Practice.practiceLevel] == 0) {
            g_Practice.progressNeedsSave = TRUE;
            g_Practice.levelCompleted[g_Practice.selectedPracticeType][g_Practice.practiceLevel] = 1;
            lbl_80354768.levelCompleted[g_Practice.selectedPracticeType][g_Practice.practiceLevel] = 1;
        }
        g_Practice.completionMenuActive = TRUE;
        practiceResetPauseMenuState();
        practiceStartGuidedMessage(g_Practice.practiceLevel + PRACTICE_TYPE_FIELDING * GUIDED_MESSAGE_SETS_PER_TYPE, 1);
        return TRUE;
    }
    return FALSE;
}

void fieldingPracticePrepareNextPlay(void) {
    resetBallValuesBetweenBatters();
    resetPitcherValuesBetweenBatters(0);
    setBatterContactConstants();
    running_initRunner();
    initializeMiniGameCharacters();
    betweenABSetPitcherBatter();
    clearHudPopupQueue();
    clearVsMatchupFlag();
    g_BallsStrikesOuts.strikes = 0;
    g_BallsStrikesOuts.balls = 0;
    g_GameLogic.gameStatusStep = 1;
    g_GameLogic.playersResetPending = 1;
    g_GameLogic.playersJustReset = 1;
    fieldingPracticeBeginPlay();
    resetAndRunAnimations(0);
}

void fieldingPracticeBeginPlay(void) {
    practiceNewBatter();
    fieldingPracticeSetPitcherConstants();
    g_BallsStrikesOuts.storedOuts = g_BallsStrikesOuts.outs;
    g_BallsStrikesOuts.runnerIndexForEachOutThisPitch[0] = -1;
    g_BallsStrikesOuts.runnerIndexForEachOutThisPitch[1] = -1;
    g_BallsStrikesOuts.runnerIndexForEachOutThisPitch[2] = -1;
    g_BallsStrikesOuts.GameControls_StrikeBallBitVector = g_BallsStrikesOuts.balls + (g_BallsStrikesOuts.strikes << 4);
    g_BallsStrikesOuts.howRunnerReachedBase = 0;
    g_Ball.totalFramesAtPlay = 0;
    g_FieldingLogic.playOverInd = 0;
    g_FieldingLogic.framesSincePlayEnded = 0;
    g_FieldingLogic.unused_always0__ = 0;
    g_FieldingLogic.hasProcessedFoulBall = 0;
    g_FieldingLogic.canEndPlayOnLooseBallInd = 0;
    g_FieldingLogic.always0_suppressErrorInd = 0;
    g_RunningLogic.predictedHomeRunInd = 0;
    g_GameLogic.playersResetPending = 0;
    g_GameLogic.playersJustReset = 0;
    g_Practice.hitVariablesSetIndicator = FALSE;
    g_Practice.fieldingPlayStatus = FIELDING_PLAY_PENDING;
    g_Practice.fieldingSprintMaxed = FALSE;
    g_BallsStrikesOuts.outs = 0;
    g_Practice.frames_sincePlayStart = 0;
    changeScene(SCENE_TRANSITION_FADE_IN, 6);
    SetGameStatus(GAME_STATUS_AT_BAT);
    resetPlayHudFlags();
}

void fieldingPracticeAtBat(void) {
    if (g_Practice.instructionNumber < 0) {
        if (practice_checkForPause() != 0) {
            return;
        }
    }
    if (g_Practice.hitVariablesSetIndicator == 0) {
        fieldingPractice_setHitVariables();
    }
    atBat_Pitcher();
    atBat_batter();
    running_main();
    atBat_Fielders();
}

void fieldingPracticeLiveBall(void) {
    if (g_Practice.instructionNumber < 0) {
        if (practice_checkForPause() != 0) {
            return;
        }
    }
    ballPhysics();
    fielderMainFunction();
    running_main();
    fieldingPracticeCheckPlayEnd();
}

void fieldingPracticeCheckPlayEnd(void) {
    s16 playEndFrame;

    playEndFrame = 7;
    if (g_Practice.instructionNumber >= 0) {
        if (g_Practice.allowPlayToEndIndicator != 0) {
            playEndFrame = 60;
        } else {
            g_FieldingLogic.playOverCounter = 0;
            return;
        }
    } else if (g_Practice.fieldingPlayStatus != FIELDING_PLAY_TIMED_OUT) {
        if (g_Practice.practiceLevel == FIELDING_PRACTICE_LEVEL_THROW) {
            if (g_Ball.numThrowsDuringPlay != 0) {
                playEndFrame = fieldingPractice_frameThresholds[VIDEO_RATE][FIELDING_PRACTICE_THRESHOLD_THROW_END];
                if (g_Practice.fieldingPlayStatus == FIELDING_PLAY_PENDING) {
                    g_Practice.fieldingPlayStatus = FIELDING_PLAY_ENDED;
                    g_Practice.goalProgress++;
                }
            }
        } else if (g_Practice.practiceLevel == FIELDING_PRACTICE_LEVEL_GET_OUT) {
            if (g_BallsStrikesOuts.outs != 0 || g_Practice.fieldingPlayStatus == FIELDING_PLAY_ENDED) {
                playEndFrame = fieldingPractice_frameThresholds[VIDEO_RATE][FIELDING_PRACTICE_THRESHOLD_GET_OUT_END];
                if (g_Practice.fieldingPlayStatus == FIELDING_PLAY_PENDING) {
                    g_Practice.fieldingPlayStatus = FIELDING_PLAY_ENDED;
                    g_Practice.goalProgress++;
                }
            }
            if (g_Runners[0].currentBase >= 1) {
                if (g_Ball.AtBat_ContactResult != BALL_RESULT_TYPE_IN_AIR) {
                    playEndFrame = fieldingPractice_frameThresholds[VIDEO_RATE][FIELDING_PRACTICE_THRESHOLD_GET_OUT_END];
                    if (g_Practice.fieldingPlayStatus == FIELDING_PLAY_PENDING) {
                        g_Practice.fieldingPlayStatus = FIELDING_PLAY_ENDED;
                    }
                }
            }
        } else if (g_Practice.practiceLevel == FIELDING_PRACTICE_LEVEL_SPRINT) {
            if (g_Ball.numberOfThrowsDuringPlay != 0) {
                playEndFrame = fieldingPractice_frameThresholds[VIDEO_RATE][FIELDING_PRACTICE_THRESHOLD_SPRINT_END];
                if (g_Practice.fieldingPlayStatus == FIELDING_PLAY_PENDING) {
                    if (g_Practice.fieldingSprintMaxed != 0) {
                        g_Practice.goalProgress++;
                    }
                    g_Practice.fieldingPlayStatus = FIELDING_PLAY_ENDED;
                }
            } else if (g_Ball.framesSinceHit >= fieldingPractice_frameThresholds[VIDEO_RATE][FIELDING_PRACTICE_THRESHOLD_SPRINT_TIMEOUT]) {
                g_Practice.fieldingPlayStatus = FIELDING_PLAY_TIMED_OUT;
            }
        } else if (g_Practice.practiceLevel == FIELDING_PRACTICE_LEVEL_DIVE) {
            if (g_Ball.numberOfThrowsDuringPlay != 0) {
                playEndFrame = fieldingPractice_frameThresholds[VIDEO_RATE][FIELDING_PRACTICE_THRESHOLD_DIVE_END];
                if (g_Practice.fieldingPlayStatus == FIELDING_PLAY_PENDING) {
                    if (g_FieldingLogic.fielderActionBeingProcessed == FIELDER_ACTION_DIVE) {
                        g_Practice.goalProgress++;
                    }
                    g_Practice.fieldingPlayStatus = FIELDING_PLAY_ENDED;
                }
            } else if (g_Ball.framesSinceBallHitGroundOrWasCaught >= fieldingPractice_frameThresholds[VIDEO_RATE][FIELDING_PRACTICE_THRESHOLD_DIVE_TIMEOUT]) {
                g_Practice.fieldingPlayStatus = FIELDING_PLAY_TIMED_OUT;
            }
        }
        if (g_Practice.goalProgress >= guidedPracticeThresholds[g_Practice.selectedPracticeType][g_Practice.practiceLevel]) {
            g_Practice.goalReachedInd = TRUE;
        }
        if (g_Practice.fieldingPlayStatus == FIELDING_PLAY_PENDING) {
            return;
        }
    }

    SATURATING_INCREMENT(g_FieldingLogic.playOverCounter);
    if (g_Practice.goalReachedInd != 0) {
        return;
    }
    if (g_FieldingLogic.playOverCounter >= playEndFrame) {
        fieldingPracticeEndPlay();
    } else if (g_FieldingLogic.playOverCounter == playEndFrame - 6) {
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
    }
}

void fieldingPracticeEndPlay(void) {
    g_Practice.allowPlayToEndIndicator = FALSE;
    g_GameLogic.playersResetPending = 1;
    g_GameLogic.playersJustReset = 1;
    g_GameLogic.hudHiddenBetweenPlays = 1;
    trackLastPitchInfo();
    SetGameStatus(GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY);
}

void fieldingPracticeSetPitcherConstants(void) {
    g_Pitcher.handedness = g_Fielders[FIELDING_POSITION_PITCHER].throwingHandedness;
    g_Pitcher.curveBallSpeed = 0x7D;
    g_Pitcher.fastBallSpeed = 0x91;
    g_Pitcher.cursedBallStat = 0x64;
}

void fn_3_B0D78(void) {
}

void fieldingPracticeAISwingDecision(void) {
    if (g_Practice.aiBuntIndicator != 0) {
        return;
    }
    if (g_Pitcher.framesUntilUnhittable + 1 != swingTimingFrames[VIDEO_RATE][0][1]) {
        return;
    }
    g_AiLogic.batterAISwingInd = 1;
}

int batterAI_buntForPractice(void) {
    if (g_Practice.aiBuntIndicator == 0) {
        return 0;
    }
    return g_Ball.pitchHangtimeCounter > 0;
}

void fieldingPractice_setHitVariables(void) {
    int idx;

    if (g_Practice.hitVariablesSetIndicator != 0) {
        return;
    }
    g_Practice.frames_sincePlayStart++;
    if (g_Practice.frames_sincePlayStart < fieldingPractice_frameThresholds[VIDEO_RATE][FIELDING_PRACTICE_THRESHOLD_SET_HIT_VARIABLES]) {
        return;
    }
    if (g_Practice.practiceLevel == FIELDING_PRACTICE_LEVEL_THROW) {
        idx = RandomInt_Sim(10);
        g_Ball.Hit_HorizontalPower = hitVarsForFieldingPractice[idx][0];
        g_Ball.Hit_VerticalAngle = hitVarsForFieldingPractice[idx][1];
        g_Ball.Hit_HorizontalAngle = hitVarsForFieldingPractice[idx][2];
    } else if (g_Practice.practiceLevel == FIELDING_PRACTICE_LEVEL_GET_OUT) {
        idx = RandomInt_Sim(10);
        g_Ball.Hit_HorizontalPower = hitVarsForFieldingPractice_level1[idx][0];
        g_Ball.Hit_VerticalAngle = hitVarsForFieldingPractice_level1[idx][1];
        g_Ball.Hit_HorizontalAngle = hitVarsForFieldingPractice_level1[idx][2];
    } else if (g_Practice.practiceLevel == FIELDING_PRACTICE_LEVEL_SPRINT) {
        idx = RandomInt_Sim(10);
        g_Ball.Hit_HorizontalPower = hitVarsForFieldingPractice_level2[idx][0];
        g_Ball.Hit_VerticalAngle = hitVarsForFieldingPractice_level2[idx][1];
        g_Ball.Hit_HorizontalAngle = hitVarsForFieldingPractice_level2[idx][2];
    } else if (g_Practice.practiceLevel == FIELDING_PRACTICE_LEVEL_DIVE) {
        idx = RandomInt_Sim(10);
        g_Ball.Hit_HorizontalPower = hitVarsForFieldingPractice_level3[idx][0];
        g_Ball.Hit_VerticalAngle = hitVarsForFieldingPractice_level3[idx][1];
        g_Ball.Hit_HorizontalAngle = hitVarsForFieldingPractice_level3[idx][2];
    }
    g_Practice.hitVariablesSetIndicator = TRUE;
    SATURATING_INCREMENT(g_Practice.unused_playCounts[0]);
}

void battingPracticeControl(void) {
    switch (g_Practice.tutorialState) {
    case TUTORIAL_STATE_LOADING:
        battingPracticeSetup();
        break;
    case TUTORIAL_STATE_DEMONSTRATION:
        battingPracticeRunFrame();
        break;
    case TUTORIAL_STATE_HANDING_OVER:
        if (setUpPlayerTryingSkill() == 0) {
            battingPracticeRunFrame();
        } else {
            practiceStartGuidedMessage(g_Practice.practiceLevel + PRACTICE_TYPE_BATTING * GUIDED_MESSAGE_SETS_PER_TYPE, 0);
            SetGameStatus(GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY);
        }
        break;
    case TUTORIAL_STATE_PLAYER_CONTROL:
        battingPracticeRunFrame();
        break;
    }
    g_GameLogic.TeamStars[1] = MAX_TEAM_STARS;
    g_GameLogic.TeamStars[0] = MAX_TEAM_STARS;
}

void battingPracticeResetTutorialState(void) {
    setTutorialState(TUTORIAL_STATE_LOADING);
}

void battingPracticeSetup(void) {
    switch (g_Practice.practiceState) {
    case PRACTICE_STATE_0:
        hugeAnimStruct._307D = 0;
        running_resetRunners();
        if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FREEPLAY) {
            practice_loadCharacter(1, 0, g_Minigame.selectSlots[g_Practice.playerPort].charID,
                                   g_Minigame.battingHandedness[g_Practice.playerPort]);
            setInMemBatterConstants(0);
            initializeInMemRunner(0, 0);
        } else {
            setPitcherStatsToInMemPitcher(0);
            setFielderValues(0, 0);
            setInMemBatterConstants(0);
            initializeInMemRunner(0, 0);
        }
        g_GameLogic.currentBatterPerTeam[0] = 1;
        g_GameLogic.currentBatterPerTeam[1] = 1;
        g_MatchHudState[MATCH_HUD_ACTOR_LOAD_STEP] = 0;
        g_MatchHudState[MATCH_HUD_PITCHER_LOAD_STEP] = 0;
        highLevelSimulationFlag[2] = 0;
        g_Practice.characterLoadStarted = FALSE;
        releaseAnimObject(ACTOR_SLOT_BATTER);
        updatePracticeTransitionState(PRACTICE_STATE_1);
        break;
    case PRACTICE_STATE_1:
        if (loadRunnerActors() != 0) {
            updatePracticeTransitionState(PRACTICE_STATE_2);
        }
        break;
    case PRACTICE_STATE_2:
        if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FREEPLAY) {
            updatePracticeTransitionState(PRACTICE_STATE_3);
        } else if (loadPitcherActor() != 0) {
            updatePracticeTransitionState(PRACTICE_STATE_3);
        }
        break;
    case PRACTICE_STATE_3:
        if (loadBatterActor() != 0) {
            updatePracticeTransitionState(PRACTICE_STATE_4);
        }
        break;
    case PRACTICE_STATE_4:
        if (practice_loadCharacterVoices() != 0) {
            updatePracticeTransitionState(PRACTICE_STATE_7);
        }
        break;
    case PRACTICE_STATE_5:
    case PRACTICE_STATE_6:
        break;
    case PRACTICE_STATE_7:
        practice_finishLoading();
        if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FREEPLAY) {
            transitionToPlayerControl();
            setTutorialState(TUTORIAL_STATE_PLAYER_CONTROL);
        } else {
            practice_resetInstructionState();
            g_Practice.commandList = practice_instructions_battingPtrs[g_Practice.practiceLevel];
            setTutorialState(TUTORIAL_STATE_DEMONSTRATION);
        }
        changeScene(SCENE_TRANSITION_FADE_IN, 6);
        SetGameStatus(GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY);
        break;
    }
}

void battingPracticeRunFrame(void) {
    g_GameLogic.hudElementLoadingInd = 0;
    if (g_Practice.completionMenuActive != 0) {
        practice_updateCompletionMenu();
        return;
    }
    if (practice_updateGuidedMessage() != 0) {
        return;
    }
    if (g_Practice.instructionNumber >= 0) {
        practice_giveAndDemonstrateInstructions();
        if (g_Practice.skipPracticeFrameInd != 0) {
            return;
        }
        if (g_Practice.tutorialState == TUTORIAL_STATE_HANDING_OVER) {
            return;
        }
    } else if (battingPracticeUpdateCompletion()) {
        return;
    }

    SATURATING_INCREMENT(g_Ball.totalFramesAtPlay);
    SATURATING_INCREMENT_U16(g_Practice.frames_sinceMovedToFromMenu);

    switch (g_GameLogic.gameStatus) {
    case GAME_STATUS_DEFAULT:
        battingPracticeBeginPlay();
        break;
    case GAME_STATUS_AT_BAT:
        battingPracticeAtBat();
        break;
    case GAME_STATUS_LIVE_BALL:
        battingPracticeLiveBall();
        break;
    case GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY:
        battingPracticePrepareNextPlay();
        break;
    default:
        break;
    }

    g_BallsStrikesOuts.strikes = 0;
    g_BallsStrikesOuts.balls = 0;
    g_BallsStrikesOuts.outs = 0;
}

BOOL battingPracticeUpdateCompletion(void) {
    if (g_Practice.pauseMenuLoading != 0) {
        return FALSE;
    }
    if (g_Practice.goalReachedInd == 0) {
        return FALSE;
    }
    if (g_HudEventQueue.currentEvent != HUD_BANNER_NONE) {
        return FALSE;
    }
    g_Practice.frames_sincePracticeCompleted++;
    if (g_Practice.frames_sincePracticeCompleted > 0x96) {
        if (g_Practice.levelCompleted[g_Practice.selectedPracticeType][g_Practice.practiceLevel] == 0) {
            g_Practice.progressNeedsSave = TRUE;
            g_Practice.levelCompleted[g_Practice.selectedPracticeType][g_Practice.practiceLevel] = 1;
            lbl_80354768.levelCompleted[g_Practice.selectedPracticeType][g_Practice.practiceLevel] = 1;
        }
        g_Practice.completionMenuActive = TRUE;
        practiceResetPauseMenuState();
        practiceStartGuidedMessage(g_Practice.practiceLevel + PRACTICE_TYPE_BATTING * GUIDED_MESSAGE_SETS_PER_TYPE, 1);
        return TRUE;
    }
    return FALSE;
}

void battingPracticePrepareNextPlay(void) {
    resetBallValuesBetweenBatters();
    resetPitcherValuesBetweenBatters(0);
    setBatterContactConstants();
    running_initRunner();
    initializeMiniGameCharacters();
    betweenABSetPitcherBatter();
    clearHudPopupQueue();
    clearVsMatchupFlag();
    g_BallsStrikesOuts.strikes = 0;
    g_BallsStrikesOuts.balls = 0;
    g_GameLogic.gameStatusStep = 1;
    g_GameLogic.playersResetPending = 1;
    g_GameLogic.playersJustReset = 1;
    battingPracticeBeginPlay();
    resetAndRunAnimations(0);
}

void battingPracticeBeginPlay(void) {
    practiceNewBatter();
    if (g_Practice.practiceLevel == PRACTICE_LEVEL_FREE_BATTING) {
        g_Pitcher.windupCountdownUntilBallReleased = practicePitchDelayFrames[VIDEO_RATE][1];
    }
    g_BallsStrikesOuts.storedOuts = g_BallsStrikesOuts.outs;
    g_BallsStrikesOuts.runnerIndexForEachOutThisPitch[0] = -1;
    g_BallsStrikesOuts.runnerIndexForEachOutThisPitch[1] = -1;
    g_BallsStrikesOuts.runnerIndexForEachOutThisPitch[2] = -1;
    g_BallsStrikesOuts.GameControls_StrikeBallBitVector = g_BallsStrikesOuts.balls + (g_BallsStrikesOuts.strikes << 4);
    g_BallsStrikesOuts.howRunnerReachedBase = 0;
    g_Ball.totalFramesAtPlay = 0;
    g_FieldingLogic.playOverInd = 0;
    g_FieldingLogic.framesSincePlayEnded = 0;
    g_FieldingLogic.unused_always0__ = 0;
    g_FieldingLogic.hasProcessedFoulBall = 0;
    g_FieldingLogic.canEndPlayOnLooseBallInd = 0;
    g_FieldingLogic.always0_suppressErrorInd = 0;
    g_RunningLogic.predictedHomeRunInd = 0;
    if (g_GameLogic.playersResetPending != 0) {
        g_GameLogic.playersJustReset = 1;
        g_GameLogic.hudElementLoadingInd = 1;
    } else {
        g_GameLogic.playersJustReset = 0;
    }
    g_GameLogic.playersResetPending = 0;
    g_GameLogic.playersJustReset = 0;
    g_Practice.attemptJudgedInd = FALSE;
    g_Practice.homeRunWaitSkipped = FALSE;
    changeScene(SCENE_TRANSITION_FADE_IN, 6);
    SetGameStatus(GAME_STATUS_AT_BAT);
    resetPlayHudFlags();
    if (sound_crowd_EffectsStruct.musicFadeState != 0) {
        sound_crowd_EffectsStruct.musicFadeState = 2;
        sound_crowd_EffectsStruct.musicFadeFrames = 0x78;
    }
}

void battingPracticeAtBat(void) {
    if (g_Practice.instructionNumber < 0) {
        if (practice_checkForPause() != 0) {
            return;
        }
    }
    atBat_Pitcher();
    atBat_batter();
    running_main();
    atBat_Fielders();
}

void battingPracticeLiveBall(void) {
    ballPhysics();
    fielderMainFunction();
    if (g_Ball.framesSinceHit == 0x3C) {
        g_Fielders[FIELDING_POSITION_PITCHER].pos.x = g_Pitcher.pitcherCoord.x;
        g_Fielders[FIELDING_POSITION_PITCHER].pos.z = g_Pitcher.pitcherCoord.z;
    }
    battingPracticeCheckPlayEnd();
    if (g_Practice.instructionNumber < 0) {
        if (g_Practice.attemptJudgedInd == 0) {
            battingPracticeCountSuccess();
        }
    }
}

void battingPracticeCountSuccess(void) {
    if (g_Practice.selectedPracticeType == PRACTICE_TYPE_FREEPLAY) {
        return;
    }
    if (g_Practice.attemptJudgedInd != 0) {
        return;
    }
    if (g_Ball.deadBallReason != DEAD_BALL_REASON_NONE) {
        if (g_Ball.framesOnGroundUntilPickedUp == 0 && g_Practice.homeRunWaitSkipped == 0) {
            if (g_Ball.matchFramesAndBallAngle.ballOverWallFrames < battingPractice_resultDelayFrames[VIDEO_RATE]) {
                return;
            }
        }
    } else {
        if (g_Ball.framesSinceBallHitGroundOrWasCaught < battingPractice_resultDelayFrames[VIDEO_RATE]) {
            return;
        }
    }

    switch (g_Practice.practiceLevel) {
    case BATTING_PRACTICE_GOAL_NON_BUNT:
        if (g_Batter.hitGeneralType != BAT_CONTACT_TYPE_BUNT) {
            g_Practice.goalProgress++;
        }
        break;
    case BATTING_PRACTICE_GOAL_CHARGE_OR_MOONSHOT:
        if (g_Batter.hitGeneralType == BAT_CONTACT_TYPE_CHARGE || (g_Batter.hitGeneralType == BAT_CONTACT_TYPE_STAR && g_Batter.moonShotInd != 0)) {
            g_Practice.goalProgress++;
        }
        break;
    case BATTING_PRACTICE_GOAL_BUNT:
        if (g_Batter.hitGeneralType == BAT_CONTACT_TYPE_BUNT) {
            g_Practice.goalProgress++;
        }
        break;
    case BATTING_PRACTICE_GOAL_STAR_NO_MOONSHOT:
        if (g_Batter.hitGeneralType == BAT_CONTACT_TYPE_STAR) {
            if (g_Batter.moonShotInd == 0) {
                g_Practice.goalProgress++;
            }
        }
        break;
    }
    if (g_Practice.goalProgress >= guidedPracticeThresholds[g_Practice.selectedPracticeType][g_Practice.practiceLevel]) {
        g_Practice.goalReachedInd = TRUE;
    }
    g_Practice.attemptJudgedInd = TRUE;
}

void battingPracticeCheckPlayEnd(void) {
    InputStruct *controls;
    s16 frames;

    controls = &g_Controls[g_Practice.playerPort];
    frames = 120;
    if (g_Practice.instructionNumber >= 0) {
        if (g_Practice.allowPlayToEndIndicator != 0) {
            frames = 60;
        } else {
            g_FieldingLogic.playOverCounter = 0;
            return;
        }
    } else {
        if (g_Ball.AtBat_ContactResult == BALL_RESULT_TYPE_IN_AIR) {
            g_FieldingLogic.playOverCounter = 0;
            return;
        }
        if (g_Practice.goalReachedInd != 0) {
            g_FieldingLogic.playOverCounter = 0;
            return;
        }
        if (g_Ball.deadBallReason == DEAD_BALL_REASON_HOME_RUN) {
            if (g_Practice.homeRunWaitSkipped == 0) {
                if ((controls->newButtonInput & (INPUT_BUTTON_A | INPUT_BUTTON_START)) != 0) {
                    g_Practice.homeRunWaitSkipped = TRUE;
                }
                frames = 300;
            } else {
                frames = 45;
            }
            sound_crowd_EffectsStruct.musicFadeState = 1;
            sound_crowd_EffectsStruct.musicFadeFrames = 0x1E;
        } else if (g_Ball.framesSinceHit > 0xB4) {
            frames = 120;
        }
    }

    SATURATING_INCREMENT(g_FieldingLogic.playOverCounter);
    if (g_GameLogic.framePlayEnd > frames) {
        if (g_FieldingLogic.playOverCounter > frames - 0x5A) {
            g_FieldingLogic.playOverCounter = 0;
            g_FieldingLogic.framesSincePlayEnded = 0;
        }
    }
    if (g_FieldingLogic.playOverCounter >= frames) {
        battingPracticeEndPlay();
    } else if (g_FieldingLogic.playOverCounter >= frames - 6) {
        changeScene(SCENE_TRANSITION_FADE_OUT, 6);
    } else if (g_FieldingLogic.playOverCounter == frames - 0x1E) {
        g_FieldingLogic.playOverInd = 1;
        g_FieldingLogic.framesSincePlayEnded = 1;
    }
    g_GameLogic.framePlayEnd = frames;
    g_GameLogic.CountdownUntilFade = frames - g_FieldingLogic.playOverCounter;
}

void battingPracticeEndPlay(void) {
    g_Practice.allowPlayToEndIndicator = FALSE;
    g_GameLogic.playersResetPending = 1;
    g_GameLogic.playersJustReset = 1;
    trackLastPitchInfo();
    SetGameStatus(GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY);
}
