#include "menus/captain_select/teamselect.h"
#include "main/challenge/unlocks.h"
#include "menus/system/yd_step.h"
#include "game/challenge/challenge_state.h"
#include "main/frontend/mb_subfunc.h"
#include "Dolphin/os.h"
#include "menus/captain_select/captain_model_load.h"
#include "main/frontend/process_code_update.h"
#include "main/ui/File_0x800204cc.h"
#include "main/sound/File_0x80021410.h"
#include "main/ui/File_0x80035ca4.h"
#include "main/sound/File_0x80062a50.h"
#include "main/frontend/process_code.h"
#include "main/frontend/File_0x8004cc18.h"
#include "menus/system/menu_screen.h"
#define REP_HEADER_DATA_FN getRepHeaderData_menus_teamselect
#include "header_rep_data.h"
#include "menus/system/debug_menu_text.h"
#include "game/match_setup/match_loading.h"
#include "static/UnknownHomes_Static.h"
#include "main/system/memory_stack.h"
#include "main/sound/File_0x800628d4.h"
#include "menus/captain_select/captain_select.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "menus/character_select/css_work.h"
#include "menus/captain_select/captain_state.h"

extern MenuCursors menuCursors;
#define HUGE_ANIM_OBJECT_T CharacterModel
#define HUGE_ANIM_RECORD_T HandItemSet
#include "HugeAnimStruct.h"
#include "main/file/assets.h"
#include "menus/system/menu_work_buffer.h"

CapSelectState capSelectState;
CaptainLoadFlags captainLoadFlags;
/* After the two commons above, so that its copies come first in the symbol
 * table (reverse definition order) and captainLoadFlags keeps its own size. */
#include "menus/character_select/css_globals.h"
#include "main/mcard/mcard_message_box.h"
#include "menus/challenge/challenge_work.h"
#include "menus/system/menu_utils.h"
static u8 lbl_2_bss_AE4[0x73C];
static u16 captainSelectFrameCounter;

// menuControlVariables->currentState on the captain select screen.
enum {
    CAPTAIN_SELECT_STATE_INIT,
    CAPTAIN_SELECT_STATE_START_SCREEN,
    CAPTAIN_SELECT_STATE_INPUT,
    CAPTAIN_SELECT_STATE_CAPTAINS_LOCKED = 4, // both captains are locked: starts the exit
    CAPTAIN_SELECT_STATE_LEAVE_WAIT = 5,      // waits for the grid to close
    CAPTAIN_SELECT_STATE_LEAVE = 6,           // leaves for the next screen
    CAPTAIN_SELECT_STATE_CANCEL_WAIT = 8,     // B: waits for the grid to close
    CAPTAIN_SELECT_STATE_CANCEL = 9,          // B: goes back to the previous screen
    CAPTAIN_SELECT_STATE_MESSAGE_OPEN = 10,
    CAPTAIN_SELECT_STATE_MESSAGE = 11,
};
extern menuControlStruct* menuControlVariables;
extern u8 captainIDOrderedOnCapSS[NUM_CAPTAINS];
extern GameSetUpStep gameSetUpStep;
void challengeCaptainGrid_initValues(s32 port, s32 team, s32 challengeCaptain);
void challengeCaptainGrid_setCursor(s32 team, s32 selection);
extern u8 lbl_803CBBC4[8];
void startTeamPanelTasks(void);
void captainSelect_initOverlay(void);
void captainGrid_initValues(s32 port0, s32 port1, s32 port2, s32 port3, s32 active);
void captainGrid_setSlotTeam(s32 port, s32 characterID, s32 add);
extern u8 lbl_803CBCD8[0x8];
extern u8 lbl_803CBD24[0xC];
DebugMenuText debugMenuText_teamSelect = {
    { "BAT FIRST", "BAT LAST" },
    "FL",
    "PC",
    { "RR", "RL", "LR", "LL" },
    { "OFF", "ON" },
    { "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET" },
    { "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>" },
    { 0x0000FF0F, 0x0000880F, 0x00000FFF, 0x0000088F, 0x0000F0FF, 0x0000808F, 0x0000F00F, 0x0000800F },
    { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 },
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7, 0, 0, 0 },
};

/* Unreferenced; the same 0x28 bytes follow the debug table in stadium_select.c. */
u8 lbl_2_data_188C[0x28] = {
    2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
    4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
};

/* Unreferenced copy of the 16 common menu texture files (MenuCommonTexFiles_* in docs/file_descriptor_tables.md). */
MatchFileDescriptor MenuCommonTexFiles_teamSelect[16] = {
    { ASSET_TEX_SKY_AND_STADIUM_BACKGROUND_PANORAMAS },
    { ASSET_TEX_HELP_TEXT_PAGES },
    { ASSET_TEX_OPTIONS_SCREEN_TEXT },
    { ASSET_TEX_TEAM_NAME_LOGOS_ALL_CAPTAINS },
    { ASSET_TEX_TEAM_NAME_LOGOS_MARIO },
    { ASSET_TEX_TEAM_NAME_LOGOS_LUIGI },
    { ASSET_TEX_TEAM_NAME_LOGOS_PEACH },
    { ASSET_TEX_TEAM_NAME_LOGOS_DAISY },
    { ASSET_TEX_TEAM_NAME_LOGOS_YOSHI },
    { ASSET_TEX_TEAM_NAME_LOGOS_BIRDO },
    { ASSET_TEX_TEAM_NAME_LOGOS_WARIO },
    { ASSET_TEX_TEAM_NAME_LOGOS_WALUIGI },
    { ASSET_TEX_TEAM_NAME_LOGOS_DONKEY_KONG },
    { ASSET_TEX_TEAM_NAME_LOGOS_DIDDY_KONG },
    { ASSET_TEX_TEAM_NAME_LOGOS_BOWSER },
    { ASSET_TEX_TEAM_NAME_LOGOS_BOWSER_JR },
};

void captainSelect_startScreenTasks(void);
void copyTeam0RosterToInMemRoster(void);
BOOL challengeCaptainGrid_close(s32 direction);
BOOL captainGrid_close(s32 direction);
void clearModelState(void);
void fn_80021AC0(s32 port, s32 state);
void fn_80021AC4(void);
void freeUIContainer(s32 id);
void messageBox_init(void);
s32 messageBox_handleInput(u16 input);

static inline void initCaptainGridCursors(void) {
    s8 controllers[4];
    memset(controllers, 2, sizeof(controllers));
    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
        controllers[Static_Stats_Tables.playerNumberByPort[0]] = 1;
        if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
            controllers[1] = 2;
        } else {
            controllers[0] = 2;
        }
    } else {
        controllers[Static_Stats_Tables.playerNumberByPort[1]] = 1;
        controllers[Static_Stats_Tables.playerNumberByPort[0]] = 1;
    }
    captainGrid_initValues(controllers[0], controllers[1], controllers[2], controllers[3], 1);
}

void captainSelectScreen_manager(void) {
    s32 team;
    s32 player;
    s32 transition;

    switch (menuControlVariables->currentState) {
    case CAPTAIN_SELECT_STATE_INIT:
        if (menuControlVariables->previousScreen == MENU_SCREEN_STADIUM_SELECT &&
            g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && gameSetUpStep.preventCursorMovement[0] != 0) {
            break;
        }
        captainSelect_initState();
        menuControlVariables->currentState++;
    case CAPTAIN_SELECT_STATE_START_SCREEN:
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_INPUT;
        captainSelect_initScreen();
        captainSelect_startScreenTasks();
        if (menuControlVariables->previousScreen == MENU_SCREEN_MAIN_MENU ||
            (menuControlVariables->previousScreen == MENU_SCREEN_STADIUM_SELECT && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE)) {
            onlySetPort1ToActiveOnInitialCapSSLoad();
        }
        changeScene(SCENE_TRANSITION_FADE_IN, MENU_SCENE_DURATION);
        break;
    case CAPTAIN_SELECT_STATE_INPUT:
        captainSelect_updateCursors();
        checkForNewPlayer();
        captainSelect_checkCaptainsLocked();
        break;
    case CAPTAIN_SELECT_STATE_CAPTAINS_LOCKED:
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            if (capSelectState.modelAnimSettled[0] == 0 || capSelectState.modelAnimSettled[1] == 0 ||
                gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
                break;
            }
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CAP_DONE);
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CAP_DONE);
        } else {
            if (capSelectState.modelAnimSettled[0] == 0) {
                break;
            }
            captainLoadFlags.leaving = TRUE;
            lbl_803CBCD8[STADIUM_SELECT_REMOVE_CAPTAIN_OVERLAY] = 1;
            Static_Stats_Tables._48AF[2] = 1;
            changeScene(SCENE_TRANSITION_FADE_OUT, MENU_SCENE_DURATION);
        }
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_LEAVE_WAIT;
        break;
    case CAPTAIN_SELECT_STATE_LEAVE_WAIT:
        if (captainLoadFlags.loading != 0) {
            break;
        }
        if (g_TeamManagement.loadMatchRelInd != 0) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                transition = challengeCaptainGrid_close(0);
            } else {
                transition = captainGrid_close(0);
            }
            if (transition == 0) {
                break;
            }
        } else {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                transition = challengeCaptainGrid_close(1);
            } else {
                transition = captainGrid_close(2);
            }
            if (transition == 0) {
                break;
            }
        }
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_LEAVE;
    case CAPTAIN_SELECT_STATE_LEAVE:
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE && noActiveProcessInd() == 0) {
            break;
        }
        if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
            break;
        }
        if (g_TeamManagement.loadMatchRelInd != 0) {
            clearModelState();
            Static_Stats_Tables._48AD = 1;
            gameSetUpStep.screen = 0;
            memset(&gameSetUpStep.stepFlags[0][0], 0, 6);
            Static_Stats_Tables._4744[0x11] = 3;
            stopMenuMusic();
            popAllButCommonSoundGroup();
            unregisterUIContainer(MENU_UI_TAG_TEAM_LOGOS);
            unregisterUIContainer(MENU_UI_TAG_OPTIONS_TEXT);
            unregisterUIContainer(MENU_UI_TAG_HELP_TEXT);
            unregisterUIContainer(MENU_UI_TAG_BACKGROUND);
            Static_Stats_Tables._48AF[0] = 1;
            Static_Stats_Tables._48AF[2] = 1;
            menuNumber.removeNow = 1;
            g_TeamManagement.loadMatchRelInd = 0;
            changeScreenVariables(MENU_SCREEN_EXIT);
        } else {
            Static_Stats_Tables._48AD = 1;
            gameSetUpStep.screen = 0;
            memset(&gameSetUpStep.stepFlags[0][0], 0, 6);
            Static_Stats_Tables._4744[0x11] = 3;
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                Static_Stats_Tables.sceneAlive = 0;
                setMemoryStackLo(Static_Stats_Tables._46E8[0]);
                clearModelState();
                for (team = 0; team < TEAMS_PER_GAME; team++) {
                    for (player = 0; player < PLAYERS_PER_TEAM; player++) {
                        if (player == 0) {
                            cursorPositions.roster.rosterCharID[team][player] = Static_Stats_Tables.captainSelectedID[team];
                        } else {
                            cursorPositions.roster.rosterCharID[team][player] = CHAR_ID_NONE;
                        }
                    }
                }
                fn_80021AC0(0, 0);
                fn_80021AC0(1, 0);
                setPortOfEachPlayer();
                changeScreenVariables(MENU_SCREEN_CHARACTER_SELECT);
            } else {
                Static_Stats_Tables._48AF[0] = 1;
                setPortOfEachPlayer();
                if (hugeAnimStruct.poolObjects[0].charId != Static_Stats_Tables.captainSelectedID[0]) {
                    capSelectState.modelLoadRequested[0] = 1;
                }
                copyTeam0RosterToInMemRoster();
                changeScene(SCENE_TRANSITION_RANDOM_OUT, MENU_SCENE_DURATION);
                menuNumber.removeNow = 1;
                Static_Stats_Tables._48AF[3] = 1;
                Static_Stats_Tables._48AF[0] = 1;
                setMemoryStackLo(Static_Stats_Tables._46E8[0]);
                clearModelState();
                stopMenuMusic();
                freeUIContainer(MENU_UI_TAG_TEAM_LOGOS);
                freeUIContainer(MENU_UI_TAG_OPTIONS_TEXT);
                freeUIContainer(MENU_UI_TAG_HELP_TEXT);
                freeUIContainer(MENU_UI_TAG_BACKGROUND);
                setMemoryStackRange((s32)Static_Stats_Tables._46E8[2], (s32)Static_Stats_Tables._46E8[3]);
                popAllButCommonSoundGroup();
                freeMemoryBlock(audioFileDescriptors.files[0x25]);
                g_MenuControl.sceneMode = CHALLENGE_SCENE_NEW;
                g_MenuControl.sceneState = 0;
                changeScreenVariables(MENU_SCREEN_CHALLENGE);
            }
        }
        break;
    case CAPTAIN_SELECT_STATE_CANCEL_WAIT:
        if (captainLoadFlags.loading != 0) {
            break;
        }
        capSelectState.modelAnimSettled[0] = 1;
        capSelectState.modelAnimSettled[1] = 1;
        if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
            break;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            transition = challengeCaptainGrid_close(0);
        } else {
            transition = captainGrid_close(0);
        }
        if (transition == 0) {
            break;
        }
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_CANCEL;
    case CAPTAIN_SELECT_STATE_CANCEL:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            if (cardCheck.cardDeclined != 0) {
                menuNumber.removeNow = 1;
            }
            lbl_803CBCD8[STADIUM_SELECT_REMOVE_CAPTAIN_OVERLAY] = 1;
            Static_Stats_Tables._48AF[2] = 1;
            setMemoryStackLo(Static_Stats_Tables._46E8[0]);
            changeScreenVariables(MENU_SCREEN_STADIUM_SELECT);
        } else {
            menuNumber.removeNow = 1;
            fn_80021AC4();
            Static_Stats_Tables._48AD = 1;
            Static_Stats_Tables._4744[0x11] = 3;
            gameSetUpStep.screen = 0;
            gameSetUpStep.portCaptainSlot[1] = 0;
            gameSetUpStep.portCaptainSlot[0] = 0;
            Static_Stats_Tables.sceneAlive = 0xFF;
            Static_Stats_Tables._48AF[0] = 1;
            Static_Stats_Tables._48AF[2] = 1;
            memset(&gameSetUpStep.stepFlags[0][0], 0, 6);
            menuNumber.removeNow = 1;
            setMemoryStackLo(Static_Stats_Tables._46E8[0]);
            g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
            changeScreenVariables(MENU_SCREEN_MAIN_MENU);
        }
        break;
    case CAPTAIN_SELECT_STATE_MESSAGE_OPEN:
        insertSceneTask(messageBox_init, 0x3000);
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_MESSAGE;
        break;
    case CAPTAIN_SELECT_STATE_MESSAGE:
        switch (messageBox_handleInput(Static_Stats_Tables.controllerInputs[Static_Stats_Tables.playerNumberByPort[lbl_803CBD24[4]]].newInput)) {
        case MESSAGE_BOX_NO_INPUT:
            break;
        case MESSAGE_BOX_CONFIRMED:
            messageBox_close();
            break;
        case MESSAGE_BOX_CLOSED_YES:
            setPortOfEachPlayer();
            capSelectState.modelAnimSettled[0] = 1;
            capSelectState.modelAnimSettled[1] = 1;
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CAP_DONE);
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CAP_DONE);
            captainLoadFlags.leaving = TRUE;
            lbl_803CBD24[4] = 0;
            capSelectState.modelAnimSettled[1] = 1;
            capSelectState.modelAnimSettled[0] = 1;
            changeScene(SCENE_TRANSITION_LOADING_OUT, MENU_SCENE_DURATION);
            menuControlVariables->currentState = CAPTAIN_SELECT_STATE_LEAVE_WAIT;
            break;
        case MESSAGE_BOX_DECLINED:
            messageBox_close();
            break;
        case MESSAGE_BOX_CLOSED_NO:
            lbl_803CBD24[4] = 0;
            menuControlVariables->currentState = CAPTAIN_SELECT_STATE_INPUT;
            g_TeamManagement.loadMatchRelInd = 0;
            break;
        }
        break;
    }
}

void captainSelect_initScreen(void) {
    if (menuControlVariables->previousScreen == MENU_SCREEN_MAIN_MENU) {
        menuCursors.captain[0] = 0;
        menuCursors.captain[1] = 1;
    }
    Static_Stats_Tables._48AD = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
        capSelectState.modelSlotCount = 1;
    } else {
        capSelectState.modelSlotCount = 2;
    }
    gameSetUpStep.screen = 1;
    Static_Stats_Tables._4744[0x11] = 0;
    captainSelect_saveMemoryStackRange();
    captainSelectLoadScreen();
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        captainSelect_loadChallengeCaptainRoster();
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        challengeCaptainGrid_initValues(Static_Stats_Tables.playerNumberByPort[0], 0, superstarUnlocked[UNLOCK_CHALLENGE_BOWSER]);
        challengeCaptainGrid_setCursor(0, menuCursors.captain[0]);
    }
    Static_Stats_Tables._4700[1] = 1;
}

void captainSelect_countFrames(void) {
    s32 count;
    s32 cursor;
    s32 i;

    if (capSelectState.debugCameraMenu != 0) {
        return;
    }
    if (capSelectState._20 == 1 || g_MatchInfo.player2Ind2 == 0) {
        if (captainSelectFrameCounter == 60000) {
            captainSelectFrameCounter = 0;
        }
        captainSelectFrameCounter++;
    }
    count = 12;
    cursor = 4;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        count = 6;
    }
    for (i = 0; i < (u8)count; i++) {
        cursor++;
        if (cursor == 21) {
            cursor = 5;
        }
    }
}

void captainSelect_updateCursors(void) {
    s32 previous[2];
    s32 slot;

    previous[0] = menuCursors.captain[0];
    previous[1] = menuCursors.captain[1];
    captainSelect_handleInputs(0);
    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME) {
        captainSelect_handleInputs(1);
    }
    for (slot = 0; slot < 2; slot++) {
        while (captainSelect_requestModelLoadWhenCursorRests(menuCursors.captain[slot], previous[slot], slot, 1) == 0 &&
               capSelectState.captainLocked[slot] != 0) {
            previous[slot] = menuCursors.captain[slot];
        }
    }
}

void captainSelect_checkCaptainsLocked(void) {
    if (capSelectState.playCaptainVoice[0] != 0) {
        capSelectState.playCaptainVoice[0] = 0;
        playPlayerSelectedSound(Static_Stats_Tables.captainSelectedID[0]);
    }
    if (capSelectState.playCaptainVoice[1] != 0) {
        capSelectState.playCaptainVoice[1] = 0;
        playPlayerSelectedSound(Static_Stats_Tables.captainSelectedID[1]);
    }
    if (capSelectState.captainLocked[0] != 0 && capSelectState.captainLocked[1] != 0) {
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            captainLoadFlags.leaving = TRUE;
        }
        menuControlVariables->currentState = CAPTAIN_SELECT_STATE_CAPTAINS_LOCKED;
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
            capSelectState.captainLocked[1] = 0;
            capSelectState.playCaptainVoice[1] = 0;
        }
    }
}

void captainSelect_resetModelLoadState(void) {
    memset(&capSelectState.modelLoadRequested[0], 0, capSelectState.modelSlotCount);
    memset(&capSelectState.modelLoadDelay[0], 0, capSelectState.modelSlotCount);
    memset(&capSelectState._23[0], -1, 2);
    capSelectState.modelLoadDone = 0;
    capSelectState.initialModelsLoaded = 0;
    capSelectState.modelLoadBusy = 0;
    capSelectState.modelLoaderIdle = 0;
    capSelectState._20 = 0;
    capSelectState._21[0] = -1;
    capSelectState._21[1] = -1;
    capSelectState._0C = -1;
    capSelectState.modelSlotCount = 0;
}

void captainSelect_saveMemoryStackRange(void) {
    Static_Stats_Tables._46E8[0] = g_MemoryStack.lo;
    Static_Stats_Tables._46E8[1] = g_MemoryStack.hi;
}

void saveMenuMemoryStackRange(void) {
    Static_Stats_Tables._46E8[2] = g_MemoryStack.lo;
    Static_Stats_Tables._46E8[3] = g_MemoryStack.hi;
}

void captainSelect_initState(void) {
    memset(Static_Stats_Tables.charOnCharacterGridSelected, 0, 54);
    Static_Stats_Tables.startingChemStars[1] = 0;
    Static_Stats_Tables.startingChemStars[0] = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        g_MatchInfo.menuBackgroundChangeRequested = 1;
        g_MatchInfo.prevMenuBackground = g_MatchInfo.menuBackground;
        g_MatchInfo.menuBackground = 5;
    }
    if (menuControlVariables->previousScreen == MENU_SCREEN_MAIN_MENU ||
        (menuControlVariables->previousScreen == MENU_SCREEN_STADIUM_SELECT && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE)) {
        captainSelect_resetModelLoadState();
        Static_Stats_Tables.sceneAlive = 0xFF;
        Static_Stats_Tables.captainSelectedID[1] = CHAR_ID_NONE;
        Static_Stats_Tables.captainSelectedID[0] = CHAR_ID_NONE;
        onlySetPort1ToActiveOnInitialCapSSLoad();
        switch (capSelectState._20) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            Static_Stats_Tables.player2Ind = 0;
            g_d_GameSettings.p2_CPU_match_code = P2_CPU_CODE_1_PLAYER_GAME;
            g_MatchInfo.player2Ind2 = 0;
            break;
        }
        memset(&capSelectState, 0, sizeof(CapSelectState));
        cursorPositions.cursor[1] = 0;
        cursorPositions.cursor[0] = 0;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CAP_LOAD);
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CAP_LOAD);
        } else {
            startTeamPanelTasks();
            insertSceneTask(captainSelect_initOverlay, 0x3000);
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CAP_LOAD);
            lbl_803CBBC4[CHALLENGE_SELECT_STATE_INDEX] = CHALLENGE_CAPTAIN_SHOW;
        }
        gameSetUpStep.portCaptainSlot[0] = 0;
        gameSetUpStep.portCaptainSlot[1] = 1;
        menuCursors.captain[0] = 0;
        menuCursors.captain[1] = 1;
        captainSelect_setShowModelOnLoad(0, 1);
        captainSelect_setShowModelOnLoad(1, 0);
        initCaptainGridCursors();
    } else {
        s32 slot;
        s32 cursor;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE &&
            g_d_GameSettings.p2_CPU_match_code != P2_CPU_CODE_1_PLAYER_GAME) {
            capSelectState.captainLocked[0] = 0;
            capSelectState.playCaptainVoice[0] = 0;
            capSelectState.captainLocked[1] = 0;
            capSelectState.playCaptainVoice[1] = 0;
        }
        for (slot = 0; slot < 2; slot++) {
            for (cursor = 0; cursor < NUM_CAPTAINS; cursor++) {
                if (Static_Stats_Tables.captainSelectedID[slot] == mapCaptainCursorPositionToCharID[cursor]) {
                    menuCursors.captain[slot] = cursor;
                    break;
                }
            }
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                s32 previous = CHAR_ID_NONE;
                while (captainSelect_requestModelLoadWhenCursorRests(menuCursors.captain[slot], previous, slot, 1) == 0) {
                    previous = menuCursors.captain[slot];
                }
            }
        }
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            initCaptainGridCursors();
        }
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME &&
            g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            capSelectState.captainLocked[0] = 1;
            capSelectState.playCaptainVoice[0] = 1;
            gameSetUpStep.portCaptainSlot[0] = 1;
            captainGrid_setSlotTeam(Static_Stats_Tables.playerNumberByPort[0], Static_Stats_Tables.captainSelectedID[0], 1);
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            capSelectState.captainLocked[0] = 0;
            capSelectState.playCaptainVoice[0] = 0;
            gameSetUpStep.portCaptainSlot[0] = 0;
        }
        updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CAP_RETURN);
        updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CAP_RETURN);
    }
    captainLoadFlags.leaving = FALSE;
    Static_Stats_Tables.sceneAlive = 0xFF;
}

void captainSelect_loadChallengeCaptainRoster(void) {
    s32 captain;
    s32 i;
    u8* choices = challengeCaptainCharIDArray[superstarUnlocked[UNLOCK_CHALLENGE_BOWSER]];
    s32 selected = choices[menuCursors.captain[0]];

    for (i = 0; i < CHALLENGE_CAPTAIN_COUNT; i++) {
        if (captainIDOrderedOnCapSS[i] == selected) {
            captain = i;
            break;
        }
    }
    if (i == CHALLENGE_CAPTAIN_COUNT) {
        OSPanic("teamselect.c", 0x459, " Captain Not Found ");
    }
    for (i = 0; i < PLAYERS_PER_TEAM; i++) {
        cursorPositions.roster.rosterCharID[0][i] = Static_Stats_Tables.challengeRosters[captain].charID[i];
        g_Challenge.savedLineup[i].fieldingPosition = i;
        cursorPositions.roster.positionSwapMapping[0][i] = i;
    }
    teamLogoDetermination(0);
}
