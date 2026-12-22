#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_practiceSimulation
#include "game/practice/practice_menu.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/practice/guided_practice.h"
#include "game/practice/batting_fielding_practice.h"
#include "game/practice/practice_scene.h"
#include "game/match_setup/roster_init.h"
#include "game/match_setup/pause_menu.h"
#include "game/sound/m_sound.h"
#include "static/UnknownHomes_Static.h"
#include "stl/stdlib.h"
#include "Dolphin/stl.h"
#include "musyx/musyx.h"
#include "main/ui/File_0x800204cc.h"
#include "main/model/File_0x80014f40.h"
#include "main/system/scene_task_list.h"
#include "main/sound/File_0x80062a94.h"
#include "main/text/text.h"
#include "HugeAnimStruct.h"
#include "game/practice/pitching_practice.h"
#include "main/model/File_0x8001594c.h"
#include "game/animation/defence_animation.h"
#include "game/sound/sound_bank_loading.h"
#include "game/fielding/fielder.h"
#include "main/graphics/File_0x80052f98.h"
#include "game/stadium/stadium_draw.h"
#include "game/practice/baserunning_practice.h"
#include "game/practice/free_fielding_practice.h"
#include "main/model/File_0x80014d4c.h"
#include "main/file/dvdsys.h"
#include "game/match_setup/match_main.h"
#include "game/math/saturating_increment.h"
#include "game/hud/match_hud_state.h"
#include "main/system/system_state.h"
#include "main/file/dvd_cancel.h"

// CharStaticIndex rows as bytes: indexing the struct compiles to different code.
extern u8 characterStaticIndexes[];
extern u8 lineUpInfoStruct[2][9][4];
extern void releaseAnimObject(int character);
extern void relocateTextBank(void* arg);

#define CHAR_STATIC_TRACKER_IDX(charID) characterStaticIndexes[(charID) * 6 + 1]
#define CHAR_STATIC_ROW(charID) characterStaticIndexes[(charID) * 6 + 2]
#define CHAR_STATS(charID) (((CharacterStats*)&Static_Stats_Tables)[(charID)])

// .text:0x000B482C size:0x1A8
void practiceSimulation(void) {
    g_Practice.skipPracticeFrameInd = FALSE;
    if (g_Practice.pauseMenuActive != 0) {
        practice_updatePauseMenu();
        adjustBallSoundEffectBasedOnHeight();
        return;
    }

    SATURATING_INCREMENT_U16(g_Practice.framesInCurrTransitionState);
    SATURATING_INCREMENT_U16(g_Practice.framesSincePracticeMenuDefaultTransition);
    SATURATING_INCREMENT_U16(g_Practice.totalFrames);

    switch (g_GameLogic.secondaryGameMode) {
    case SECONDARY_GAME_MODE_LOAD_PRACTICE_SCREEN:
        loadPracticeScreen();
        break;
    case SECONDARY_GAME_MODE_PRACTICE_MENU:
        practiceMenu();
        break;
    case SECONDARY_GAME_MODE_PRACTICE_PITCHING:
        pitchingPracticeControl();
        break;
    case SECONDARY_GAME_MODE_PRACTICE_BATTING:
        battingPracticeControl();
        break;
    case SECONDARY_GAME_MODE_PRACTICE_FIELDING:
        fieldingPracticeControl();
        break;
    case SECONDARY_GAME_MODE_PRACTICE_BASERUNNING:
        baseRunningPracticeControl();
        break;
    case SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING:
    case SECONDARY_GAME_MODE_FREE_FIELDING:
        freeFieldingPracticeControl();
        break;
    case SECONDARY_GAME_MODE_RETURN_TO_MENU:
        practice_exitToMenu();
        break;
    }

    adjustBallSoundEffectBasedOnHeight();
    if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
        if (MATCH_HUD_S16(MATCH_HUD_LOAD_BATTER_CHAR) >= 0 && preloadBatterSecondaryModel(MATCH_HUD_S16(MATCH_HUD_LOAD_BATTER_CHAR))) {
            MATCH_HUD_S16(MATCH_HUD_LOAD_BATTER_CHAR) = -1;
        }
        if (MATCH_HUD_S16(MATCH_HUD_LOAD_NEXT_BATTER_CHAR) >= 0 && preloadBatterAnimBank(MATCH_HUD_S16(MATCH_HUD_LOAD_NEXT_BATTER_CHAR))) {
            MATCH_HUD_S16(MATCH_HUD_LOAD_NEXT_BATTER_CHAR) = -1;
        }
    }
}

static inline void practiceResetForMenu(void) {
    int row;
    int col;
    insertSceneTask(initCameraTask, 2);
    insertSceneTask(drawStadium, 4);
    hugeAnimStruct._307E = FALSE;
    g_Practice.practiceTypeCursor = PRACTICE_TYPE_PITCHING;
    g_Practice.baserunningActiveRunners[0] = FALSE;
    g_Practice.baserunningActiveRunners[1] = FALSE;
    g_Practice.baserunningActiveRunners[2] = FALSE;
    g_Practice._1A6 = FALSE;
    g_Practice._1A8 = FALSE;
    g_Practice._1A9 = FALSE;
    g_Practice.pauseMenuActive = FALSE;
    g_Practice.pitcherAIInd = FALSE;
    g_Practice.batterAIInd = FALSE;
    g_Practice.freePracticeInd_writeOnly = FALSE;
    g_Practice.freeFieldingInd_writeOnly = FALSE;
    g_Practice.instructionNumber = -1;
    g_Practice.skipHandoverFadeInd = FALSE;
    g_Practice.guidedMessageActive = FALSE;
    g_Practice.guidedMessageSceneStarted = FALSE;
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            g_Practice.levelCompleted[row][col] = lbl_80354768.levelCompleted[row][col];
        }
    }
}

// gameStatusStep while loadPracticeScreen runs.
typedef enum _LOAD_PRACTICE_SCREEN_STEP {
    LOAD_PRACTICE_SCREEN_STEP_SET_PLAYERS,      // set the player ports, teams and captains
    LOAD_PRACTICE_SCREEN_STEP_START_TEXT_LOAD,  // start the practice text bank transfer
    LOAD_PRACTICE_SCREEN_STEP_WAIT_TEXT_LOAD,   // wait for the text bank, then relocate it
    LOAD_PRACTICE_SCREEN_STEP_WAIT_SOUND_LOAD,  // wait for the character sound bank
} LOAD_PRACTICE_SCREEN_STEP;

// .text:0x000B43E8 size:0x444
void loadPracticeScreen(void) {
    u8 team;

    switch (g_GameLogic.gameStatusStep) {
    case LOAD_PRACTICE_SCREEN_STEP_SET_PLAYERS:
        practice_loadCharacterData();
        team = g_System.titlePort;
        g_Practice.playerPort = team;
        g_Practice.playerPortByte = team;
        g_GameLogic.homeTeamInd = 0;
        g_GameLogic.teamBatting = 1;
        g_GameLogic.teamFielding = 0;
        g_GameLogic.battingTeamIsHome = 1;
        g_GameLogic.fieldingTeamIsHome = 0;
        g_GameLogic.teamPort[0] = team;
        g_GameLogic.teamPort[1] = team;
        g_GameLogic.Team_CaptainRosterLoc[0] = 0;
        g_GameLogic.Team_CaptainRosterLoc[1] = 0;
        g_GameLogic.gameStatusStep++;
        break;
    case LOAD_PRACTICE_SCREEN_STEP_START_TEXT_LOAD:
        screenTextArray.textBanks[TEXT_BANK_PRACTICE] = (TextBank*)ARAMTransfer(PracticeScreenFiles, 0, 1, 0);
        g_GameLogic.gameStatusStep++;
        break;
    case LOAD_PRACTICE_SCREEN_STEP_WAIT_TEXT_LOAD:
        if (g_DiskLoader.loadStatus.bytes[1] == TRUE) {
            relocateTextBank(screenTextArray.textBanks[TEXT_BANK_PRACTICE]);
            sound_crowd_EffectsStruct.characterBankLoadStep = 0;
            g_GameLogic.gameStatusStep++;
            setTextSkipPorts(g_Practice.playerPortByte, -1, -1, -1);
        }
        break;
    case LOAD_PRACTICE_SCREEN_STEP_WAIT_SOUND_LOAD:
        if (soundBank_loadCharacterStep(0)) {
            sound_crowd_EffectsStruct.characterBankLoadStep = 0;
            g_GameLogic.gameStatusStep++;
        }
        break;
    default:
        g_Practice.menuGraphicsLoaded = FALSE;
        HUGE_ANIM_FLAG(0x2D77) = FALSE;
        HUGE_ANIM_FLAG(0x2D7B) = FALSE;
        HUGE_ANIM_FLAG(0x2D7C) = FALSE;
        loadLineupCharacters(g_GameLogic.teamFielding);
        g_Practice.lakituTextIndex = -1;
        g_Practice.returnToPracticeMenuState = RETURN_TO_MENU_MUSIC_STATE_FADE_START;
        g_Practice.loadedVoiceCharID1 = CHAR_ID_NONE;
        g_Practice.loadedVoiceCharID2 = CHAR_ID_NONE;
        g_Practice.progressNeedsSave = FALSE;
        g_Practice.showMenuIntro = TRUE;
        SetGameStatus(GAME_STATUS_GAME_START_MOVIE);
        switchSecondaryGameMode(SECONDARY_GAME_MODE_PRACTICE_MENU);
        practiceMenu_setScreen(PRACTICE_MENU_SCREEN_TYPE_SELECT);
        practiceResetForMenu();
        break;
    }
}

void practice_loadCharacterData(void) {
    int slot, team;

    g_GameLogic.battingOrderAndPositionMapping[0][0][0] = practiceLineupCharIDs[0];
    g_GameLogic.battingOrderAndPositionMapping[1][0][0] = practiceLineupCharIDs[0];
    for (team = 0; team < TEAMS_PER_GAME; team++) {
        for (slot = 0; slot < PLAYERS_PER_TEAM; slot++) {
            g_GameLogic.battingOrderAndPositionMapping[team][slot + 1][0] = practiceLineupCharIDs[9 + slot];
            g_GameLogic.battingOrderAndPositionMapping[team][slot + 1][1] = practiceLineupCharIDs[9 + slot];
            lineUpInfoStruct[team][slot][0] = slot;
            lineUpInfoStruct[team][slot][1] = slot;
            lineUpInfoStruct[team][slot][2] = slot;
        }
    }
    for (team = 0; team < TEAMS_PER_GAME; team++) {
        for (slot = 0; slot < PLAYERS_PER_TEAM; slot++) {
            int character = g_GameLogic.battingOrderAndPositionMapping[team][slot + 1][0];
            memcpy(&inMemRoster[team][slot], &CHAR_STATS(character), sizeof(CharacterStats));
        }
    }
}

void practice_loadCharacter(int team, int slot, int character, int handedness) {
    if (team == 0 && slot == 0) {
        g_GameLogic.battingOrderAndPositionMapping[team][0][0] = slot;
    }
    g_GameLogic.battingOrderAndPositionMapping[team][slot + 1][0] = slot;
    g_GameLogic.battingOrderAndPositionMapping[team][slot + 1][1] = slot;
    lineUpInfoStruct[team][slot][0] = slot;
    lineUpInfoStruct[team][slot][1] = slot;
    lineUpInfoStruct[team][slot][2] = slot;
    if (slot >= 0 && slot <= PLAYERS_PER_TEAM - 1) {
        releaseAnimObject(slot);
    }
    memcpy(&inMemRoster[team][slot], &CHAR_STATS(character), sizeof(CharacterStats));
    if (handedness >= 0) {
        if (handedness == 0 || handedness == 1) {
            inMemRoster[team][slot].stats.FieldingArm = 0;
        } else {
            inMemRoster[team][slot].stats.FieldingArm = 1;
        }
        if (handedness == 0 || handedness == 2) {
            inMemRoster[team][slot].stats.BattingStance = BATTING_HAND_RIGHT;
        } else {
            inMemRoster[team][slot].stats.BattingStance = BATTING_HAND_LEFT;
        }
    }
}

void practice_initMenuState(void) {
    int row;
    int col;
    insertSceneTask(initCameraTask, 2);
    insertSceneTask(drawStadium, 4);
    hugeAnimStruct._307E = FALSE;
    g_Practice.practiceTypeCursor = PRACTICE_TYPE_PITCHING;
    g_Practice.baserunningActiveRunners[0] = FALSE;
    g_Practice.baserunningActiveRunners[1] = FALSE;
    g_Practice.baserunningActiveRunners[2] = FALSE;
    g_Practice._1A6 = FALSE;
    g_Practice._1A8 = FALSE;
    g_Practice._1A9 = FALSE;
    g_Practice.pauseMenuActive = FALSE;
    g_Practice.pitcherAIInd = FALSE;
    g_Practice.batterAIInd = FALSE;
    g_Practice.freePracticeInd_writeOnly = FALSE;
    g_Practice.freeFieldingInd_writeOnly = FALSE;
    g_Practice.instructionNumber = -1;
    g_Practice.skipHandoverFadeInd = FALSE;
    g_Practice.guidedMessageActive = FALSE;
    g_Practice.guidedMessageSceneStarted = FALSE;
    for (row = 0; row < (int)ARRAY_COUNT(g_Practice.levelCompleted); row++) {
        for (col = 0; col < (int)ARRAY_COUNT(g_Practice.levelCompleted[0]); col++) {
            g_Practice.levelCompleted[row][col] = lbl_80354768.levelCompleted[row][col];
        }
    }
}

BOOL practice_loadCharacterVoices(void) {
    int primary = 0;
    int secondary = -1;
    s16 previous;

    if (!g_Practice.characterLoadStarted) {
        g_Practice.characterLoadStarted = TRUE;
        g_Practice.voiceCharIDToLoad1 = -1;
        g_Practice.voiceCharIDToLoad2 = -1;
        switch (g_Practice.selectedPracticeType) {
        case PRACTICE_TYPE_BATTING:
            secondary = 1;
            break;
        case PRACTICE_TYPE_FIELDING:
            secondary = 1;
            break;
        case PRACTICE_TYPE_BASERUNNING:
            return TRUE;
        case PRACTICE_TYPE_FREEPLAY:
            primary = g_Minigame.selectSlots[g_Practice.playerPort].charID;
            break;
        case PRACTICE_TYPE_PITCHING:
            break;
        }
        if (primary == 0) primary = -1;
        if (secondary == 0) secondary = -1;
        if (primary < 0) {
            primary = secondary;
            secondary = -1;
        }
        if (primary < 0) return TRUE;
        if (secondary >= 0 && CHAR_STATIC_ROW(primary) == CHAR_STATIC_ROW(secondary)) {
            secondary = -1;
        }
        if (secondary < 0) {
            if ((g_Practice.loadedVoiceCharID1 >= 0 && CHAR_STATIC_ROW(g_Practice.loadedVoiceCharID1) == CHAR_STATIC_ROW(primary)) ||
                (g_Practice.loadedVoiceCharID2 >= 0 && CHAR_STATIC_ROW(g_Practice.loadedVoiceCharID2) == CHAR_STATIC_ROW(primary))) {
                return TRUE;
            }
            previous = g_Practice.loadedVoiceCharID2;
            if (previous >= 0) {
                soundBank_unloadCharacter(CHAR_STATIC_TRACKER_IDX(previous));
                g_Practice.loadedVoiceCharID2 = CHAR_STATIC_TRACKER_IDX(primary);
            } else if (g_Practice.loadedVoiceCharID1 < 0) {
                g_Practice.loadedVoiceCharID1 = CHAR_STATIC_TRACKER_IDX(primary);
            } else {
                g_Practice.loadedVoiceCharID2 = CHAR_STATIC_TRACKER_IDX(primary);
            }
            g_Practice.voiceCharIDToLoad1 = CHAR_STATIC_TRACKER_IDX(primary);
        } else if (g_Practice.loadedVoiceCharID1 >= 0) {
            do {
                previous = g_Practice.loadedVoiceCharID1;
                if (CHAR_STATIC_TRACKER_IDX(previous) != CHAR_STATIC_TRACKER_IDX(secondary)) {
                    if (CHAR_STATIC_TRACKER_IDX(previous) == CHAR_STATIC_TRACKER_IDX(primary)) {
                        primary = secondary;
                    } else {
                        soundBank_unloadCharacter(CHAR_STATIC_TRACKER_IDX(previous));
                        soundBank_unloadCharacter(CHAR_STATIC_TRACKER_IDX(g_Practice.loadedVoiceCharID2));
                        g_Practice.voiceCharIDToLoad1 = CHAR_STATIC_TRACKER_IDX(primary);
                        g_Practice.voiceCharIDToLoad2 = CHAR_STATIC_TRACKER_IDX(secondary);
                        g_Practice.loadedVoiceCharID1 = CHAR_STATIC_TRACKER_IDX(primary);
                        g_Practice.loadedVoiceCharID2 = CHAR_STATIC_TRACKER_IDX(secondary);
                        break;
                    }
                }
                previous = g_Practice.loadedVoiceCharID2;
                if (CHAR_STATIC_TRACKER_IDX(previous) != CHAR_STATIC_TRACKER_IDX(primary)) {
                    soundBank_unloadCharacter(CHAR_STATIC_TRACKER_IDX(previous));
                    g_Practice.voiceCharIDToLoad1 = CHAR_STATIC_TRACKER_IDX(primary);
                    g_Practice.loadedVoiceCharID2 = CHAR_STATIC_TRACKER_IDX(primary);
                }
            } while (0);
        }
    }
    if (g_Practice.voiceCharIDToLoad1 >= 0 && !soundBank_loadTwoCharactersStep(g_Practice.voiceCharIDToLoad1, g_Practice.voiceCharIDToLoad2)) return FALSE;
    return TRUE;
}

void switchSecondaryGameMode(int mode) {
    g_GameLogic.secondaryGameMode = mode;
    g_Practice.totalFrames = 0;
    g_Practice.framesInCurrTransitionState = 0;
    g_Practice.practiceState = PRACTICE_STATE_0;
}

void updatePracticeTransitionState(int state) {
    g_Practice.practiceState = state;
    g_Practice.framesInCurrTransitionState = 0;
}

void setTutorialState(int state) {
    g_Practice.practiceState = PRACTICE_STATE_0;
    g_Practice.tutorialState = state;
    g_Practice.framesSincePracticeMenuDefaultTransition = 0;
}

void practice_exitToMenu(void) {
    g_GameLogic.framesOfExitingToMenu = TRUE;
}

void practiceSetupRunnerStatus(void) {
    int i;
    for (i = 0; i < HUGE_ANIM_RUNNER_COUNT; i++) {
        InMemRunnerType* runner = &g_Runners[i];
        if (g_Practice.baserunningActiveRunners[i] != 0) {
            if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BASERUNNING) {
                initializeInMemRunner(i - 1, i);
            }
            runner->runnerStatus = RUNNER_STATUS_ON_FIELD;
        } else {
            runner->runnerStatus = RUNNER_STATUS_NONE;
            runner->rosterID = -1;
        }
    }
}

void practice_finishLoading(void) {
    g_GameLogic.freeFieldingPracticeInd = FALSE;
    g_Practice.instructionNumber = -1;
    g_Practice.skipHandoverFadeInd = FALSE;
    hugeAnimStruct._307E = TRUE;
    hugeAnimStruct.drawMode = HUGE_ANIM_DRAW_SCENE;
    fn_3_6AEC0();
    sound_initMatchSound();
    resetInMemFielders();
}
